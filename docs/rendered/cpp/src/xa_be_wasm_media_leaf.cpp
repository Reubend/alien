// [Alien pure view (cpp) | 153 fns, 0 structs | 2 effectful]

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
template <typename M> inline auto al_map_keys(const M& m) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; }) {
    std::vector<typename DM::key_type> out; out.reserve(m.size());
    for (const auto& kv : m) out.push_back(kv.first);
    return out;
  } else { (void)m; return std::vector<AlVal>{}; }
}
[[noreturn]] inline AlVal al_big_int(const char* s) { throw std::overflow_error(std::string("Alien integer literal ") + s + " exceeds the C++20 view's 64-bit range"); }
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}
inline AlVal al_print(const AlVal&) { return nullptr; }
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }
inline std::string al_read_file(const std::string&) { return {}; }
inline std::vector<std::string> al_sys_argv() { return {}; }

[[nodiscard]] AlVal xa_be_wasm_diet_blks_call_p(auto blks, auto bi, auto nb, auto callee);
[[nodiscard]] AlVal xa_be_wasm_diet_insts_call_p(auto insts, auto i, auto ni, auto callee);
[[nodiscard]] AlVal xa_be_wasm_dm_eq_br(auto blk, auto lhs, auto imm, auto uc);
[[nodiscard]] AlVal xa_be_wasm_ovf_fast(auto ins, auto kind, auto fx, auto mc, auto acc);
[[nodiscard]] AlVal xa_be_wasm_vlh_keep_inv(auto hps, auto args, auto inv);
[[nodiscard]] AlVal xa_be_wasm_vlh_add_keys(auto ks, auto m);
[[nodiscard]] AlVal xa_be_wasm_vlh_guard_specs(auto specs, auto iv_op, auto fx, auto mc, auto acc);

/// Emit a 0xFD-prefixed SIMD128 memory instruction with `(align, offset)` memarg.
// local
[[nodiscard]] AlVal xa_r4w_vmem(auto sub, auto align, auto off, auto acc) {
  return xa_obj_wasm_uleb(off, xa_obj_wasm_uleb(align, xa_obj_wasm_simd(sub, acc)));
}

/// Emit `v128.load align=0 offset=off`.
// local
[[nodiscard]] AlVal xa_r4w_vld(auto off, auto acc) {
  return xa_r4w_vmem(int64_t{0}, int64_t{0}, off, acc);
}

/// Emit `v128.store align=0 offset=off`.
// local
[[nodiscard]] AlVal xa_r4w_vst(auto off, auto acc) {
  return xa_r4w_vmem(int64_t{11}, int64_t{0}, off, acc);
}

/// Emit `i8x16.shuffle` with 16 lane-index immediate bytes.
// local
[[nodiscard]] AlVal xa_r4w_shuf(auto lanes, auto acc) {
  return xa_obj_wasm_simd_bytes(int64_t{13}, lanes, acc);
}

/// Emit `v128.const` with 16 raw immediate bytes.
// local
[[nodiscard]] AlVal xa_r4w_vconst(auto bs, auto acc) {
  return xa_obj_wasm_simd_bytes(int64_t{12}, bs, acc);
}

/// Emit `v128.const` all-zero vector.
// local
[[nodiscard]] AlVal xa_r4w_vzero(auto acc) {
  return xa_r4w_vconst(
    sexp(
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0}
    ),
    acc
  );
}

/// Emit `local.set dst (i32.wrap_i64 (local.get src))`.
// local
[[nodiscard]] AlVal xa_r4w_wrap(auto src, auto dst, auto acc) {
  return xa_be_wasm_asm(acc, lget(src), op(int64_t{167}), lset(dst));
}

/// Emit `local.set loc (i32.add (local.get loc) (i32.const imm))`.
// local
[[nodiscard]] AlVal xa_r4w_add32(auto loc, auto imm, auto acc) {
  return xa_be_wasm_asm(acc, lget(loc), i32(imm), op(int64_t{106}), lset(loc));
}

/// Emit `if ((local.tee loc (i32.sub (local.get loc) step)) > 0) br_if 0`.
// local
[[nodiscard]] AlVal xa_r4w_loop_dec(auto loc, auto step, auto acc) {
  return xa_be_wasm_asm(
    acc,
    lget(loc),
    i32(step),
    op(int64_t{107}),
    ltee(loc),
    i32(int64_t{0}),
    op(int64_t{74}),
    xa_obj_wasm_br_if(int64_t{0})
  );
}

/// Emit a list of `n` repeated valtype bytes onto `acc`.
// local
[[nodiscard]] AlVal xa_r4w_rep(auto n, auto vt, auto acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    return xa_r4w_rep(al_fx_sub(n, int64_t{1}), vt, al_cons(vt, acc));
  }
}

/// Emit one 16B/iter SIMD128 byte-op loop for `rt_r4_byte_op_hw` (locals: 6=dp, 7=ap, 8=bp, 9=rem, 11=va, 12=vb, 13=vone).
// local
[[nodiscard]] AlVal xa_r4w_byte_op_loop(auto kind, auto acc) {
  const auto a0 = xa_be_wasm_asm(
    acc,
    xa_obj_wasm_loop(int64_t{64}),
    lget(int64_t{6}),
    lget(int64_t{7}),
    xa_r4w_vld(int64_t{0}),
    lget(int64_t{8}),
    xa_r4w_vld(int64_t{0})
  );
  const auto a1 = [&]() -> AlVal {
    if (kind == int64_t{0}) {
      return xa_obj_wasm_simd(int64_t{110}, a0);
    } else if (kind == int64_t{1}) {
      return xa_obj_wasm_simd(int64_t{113}, a0);
    } else if (kind == int64_t{2}) {
      return xa_be_wasm_asm(
        a0,
        lset(int64_t{12}),
        lset(int64_t{11}),
        lget(int64_t{11}),
        lget(int64_t{12}),
        xa_obj_wasm_simd(int64_t{123}),
        lget(int64_t{11}),
        lget(int64_t{12}),
        xa_obj_wasm_simd(int64_t{81}),
        lget(int64_t{13}),
        xa_obj_wasm_simd(int64_t{78}),
        xa_obj_wasm_simd(int64_t{113})
      );
    } else if (kind == int64_t{3}) {
      return xa_be_wasm_asm(
        a0,
        lset(int64_t{12}),
        lset(int64_t{11}),
        lget(int64_t{11}),
        lget(int64_t{12}),
        xa_obj_wasm_simd(int64_t{121}),
        lget(int64_t{11}),
        lget(int64_t{12}),
        xa_obj_wasm_simd(int64_t{119}),
        xa_obj_wasm_simd(int64_t{113})
      );
    } else if (kind == int64_t{4}) {
      return xa_obj_wasm_simd(int64_t{119}, a0);
    } else {
      return xa_obj_wasm_simd(int64_t{121}, a0);
    }
  }();
  return xa_be_wasm_asm(
    a1,
    xa_r4w_vst(int64_t{0}),
    xa_r4w_add32(int64_t{6}, int64_t{16}),
    xa_r4w_add32(int64_t{7}, int64_t{16}),
    xa_r4w_add32(int64_t{8}, int64_t{16}),
    xa_r4w_loop_dec(int64_t{9}, int64_t{16}),
    end()
  );
}

/// Emit `rt_r4_byte_op_hw(op, dst, a, b, cnt16, mode) -> 0` using 16B/iter SIMD128 ops 0..5.
// local
[[nodiscard]] AlVal xa_r4w_byte_op_rec() {
  const auto body = xa_be_wasm_asm(
    nullptr,
    xa_r4w_wrap(int64_t{1}, int64_t{6}),
    xa_r4w_wrap(int64_t{2}, int64_t{7}),
    xa_r4w_wrap(int64_t{3}, int64_t{8}),
    xa_r4w_wrap(int64_t{4}, int64_t{9}),
    xa_r4w_wrap(int64_t{0}, int64_t{10}),
    lget(int64_t{10}),
    op(int64_t{69}),
    if_(int64_t{64}),
    xa_r4w_byte_op_loop(int64_t{0}),
    else_(),
    lget(int64_t{10}),
    i32(int64_t{1}),
    op(int64_t{70}),
    if_(int64_t{64}),
    xa_r4w_byte_op_loop(int64_t{1}),
    else_(),
    lget(int64_t{10}),
    i32(int64_t{2}),
    op(int64_t{70}),
    if_(int64_t{64}),
    i32(int64_t{1}),
    xa_obj_wasm_simd(int64_t{15}),
    lset(int64_t{13}),
    xa_r4w_byte_op_loop(int64_t{2}),
    else_(),
    lget(int64_t{10}),
    i32(int64_t{3}),
    op(int64_t{70}),
    if_(int64_t{64}),
    xa_r4w_byte_op_loop(int64_t{3}),
    else_(),
    lget(int64_t{10}),
    i32(int64_t{4}),
    op(int64_t{70}),
    if_(int64_t{64}),
    xa_r4w_byte_op_loop(int64_t{4}),
    else_(),
    xa_r4w_byte_op_loop(int64_t{5}),
    end(),
    end(),
    end(),
    end(),
    end(),
    i64(int64_t{0})
  );
  return al_list(
    "rt_r4_byte_op_hw",
    xa_r4w_rep(int64_t{6}, int64_t{126}, nullptr),
    al_list(int64_t{126}),
    al_list(
      int64_t{127},
      int64_t{127},
      int64_t{127},
      int64_t{127},
      int64_t{127},
      int64_t{123},
      int64_t{123},
      int64_t{123}
    ),
    body
  );
}

/// Pack one 3-bit swizzle lane `k` (0..3) from local 7 (`perm`) into locals 9 (`idx4`) and 10 (`or4`).
// local
[[nodiscard]] AlVal xa_r4w_swizzle_lane(auto k, auto acc) {
  const auto sh = al_fx_mul(k, int64_t{3});
  const auto bsh = al_fx_mul(k, int64_t{8});
  return xa_be_wasm_asm(
    acc,
    lget(int64_t{7}),
    i32(sh),
    op(int64_t{118}),
    i32(int64_t{7}),
    op(int64_t{113}),
    ltee(int64_t{11}),
    i32(int64_t{4}),
    op(int64_t{72}),
    if_(int64_t{127}),
    lget(int64_t{11}),
    else_(),
    i32(int64_t{255}),
    end(),
    i32(bsh),
    op(int64_t{116}),
    lget(int64_t{9}),
    op(int64_t{114}),
    lset(int64_t{9}),
    lget(int64_t{11}),
    i32(int64_t{5}),
    op(int64_t{70}),
    if_(int64_t{64}),
    lget(int64_t{10}),
    i32(int64_t{255}),
    i32(bsh),
    op(int64_t{116}),
    op(int64_t{114}),
    lset(int64_t{10}),
    end()
  );
}

/// Emit `rt_r4_swizzle4_hw(dst, src, perm, cnt_px4, mode) -> 0` using `i8x16.swizzle` + `v128.or` at 4 px/iter.
// local
[[nodiscard]] AlVal xa_r4w_swizzle4_rec() {
  const auto body = xa_be_wasm_asm(
    nullptr,
    xa_r4w_wrap(int64_t{0}, int64_t{5}),
    xa_r4w_wrap(int64_t{1}, int64_t{6}),
    xa_r4w_wrap(int64_t{2}, int64_t{7}),
    xa_r4w_wrap(int64_t{3}, int64_t{8}),
    xa_r4w_swizzle_lane(int64_t{0}),
    xa_r4w_swizzle_lane(int64_t{1}),
    xa_r4w_swizzle_lane(int64_t{2}),
    xa_r4w_swizzle_lane(int64_t{3}),
    lget(int64_t{9}),
    xa_obj_wasm_simd(int64_t{17}),
    xa_r4w_vconst(
      sexp(
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{4},
        int64_t{4},
        int64_t{4},
        int64_t{4},
        int64_t{8},
        int64_t{8},
        int64_t{8},
        int64_t{8},
        int64_t{12},
        int64_t{12},
        int64_t{12},
        int64_t{12}
      )
    ),
    xa_obj_wasm_simd(int64_t{112}),
    lset(int64_t{12}),
    lget(int64_t{10}),
    xa_obj_wasm_simd(int64_t{17}),
    lset(int64_t{13}),
    xa_obj_wasm_loop(int64_t{64}),
    lget(int64_t{5}),
    lget(int64_t{6}),
    xa_r4w_vld(int64_t{0}),
    lget(int64_t{12}),
    xa_obj_wasm_simd(int64_t{14}),
    lget(int64_t{13}),
    xa_obj_wasm_simd(int64_t{80}),
    xa_r4w_vst(int64_t{0}),
    xa_r4w_add32(int64_t{5}, int64_t{16}),
    xa_r4w_add32(int64_t{6}, int64_t{16}),
    xa_r4w_loop_dec(int64_t{8}, int64_t{4}),
    end(),
    i64(int64_t{0})
  );
  return al_list(
    "rt_r4_swizzle4_hw",
    xa_r4w_rep(int64_t{5}, int64_t{126}, nullptr),
    al_list(int64_t{126}),
    al_list(
      int64_t{127},
      int64_t{127},
      int64_t{127},
      int64_t{127},
      int64_t{127},
      int64_t{127},
      int64_t{127},
      int64_t{123},
      int64_t{123}
    ),
    body
  );
}

/// Emit the 2-channel 16-pixel deinterleave loop onto `acc` (6=d0, 7=d1, 10=sp, 11=rem, 14=v0, 15=v1).
// local
[[nodiscard]] AlVal xa_r4w_deint2_loop(auto acc) {
  return xa_be_wasm_asm(
    acc,
    xa_obj_wasm_loop(int64_t{64}),
    lget(int64_t{10}),
    xa_r4w_vld(int64_t{0}),
    lset(int64_t{14}),
    lget(int64_t{10}),
    xa_r4w_vld(int64_t{16}),
    lset(int64_t{15}),
    lget(int64_t{6}),
    lget(int64_t{14}),
    lget(int64_t{15}),
    xa_r4w_shuf(
      sexp(
        int64_t{0},
        int64_t{2},
        int64_t{4},
        int64_t{6},
        int64_t{8},
        int64_t{10},
        int64_t{12},
        int64_t{14},
        int64_t{16},
        int64_t{18},
        int64_t{20},
        int64_t{22},
        int64_t{24},
        int64_t{26},
        int64_t{28},
        int64_t{30}
      )
    ),
    xa_r4w_vst(int64_t{0}),
    lget(int64_t{7}),
    lget(int64_t{14}),
    lget(int64_t{15}),
    xa_r4w_shuf(
      sexp(
        int64_t{1},
        int64_t{3},
        int64_t{5},
        int64_t{7},
        int64_t{9},
        int64_t{11},
        int64_t{13},
        int64_t{15},
        int64_t{17},
        int64_t{19},
        int64_t{21},
        int64_t{23},
        int64_t{25},
        int64_t{27},
        int64_t{29},
        int64_t{31}
      )
    ),
    xa_r4w_vst(int64_t{0}),
    xa_r4w_add32(int64_t{6}, int64_t{16}),
    xa_r4w_add32(int64_t{7}, int64_t{16}),
    xa_r4w_add32(int64_t{10}, int64_t{32}),
    xa_r4w_loop_dec(int64_t{11}, int64_t{16}),
    end()
  );
}

/// Emit the 3-channel 16-pixel deinterleave loop onto `acc` (6..8=d0..d2, 10=sp, 11=rem, 14..16=v0..v2).
// local
[[nodiscard]] AlVal xa_r4w_deint3_loop(auto acc) {
  return xa_be_wasm_asm(
    acc,
    xa_obj_wasm_loop(int64_t{64}),
    lget(int64_t{10}),
    xa_r4w_vld(int64_t{0}),
    lset(int64_t{14}),
    lget(int64_t{10}),
    xa_r4w_vld(int64_t{16}),
    lset(int64_t{15}),
    lget(int64_t{10}),
    xa_r4w_vld(int64_t{32}),
    lset(int64_t{16}),
    lget(int64_t{6}),
    lget(int64_t{14}),
    lget(int64_t{15}),
    xa_r4w_shuf(
      sexp(
        int64_t{0},
        int64_t{3},
        int64_t{6},
        int64_t{9},
        int64_t{12},
        int64_t{15},
        int64_t{18},
        int64_t{21},
        int64_t{24},
        int64_t{27},
        int64_t{30},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0}
      )
    ),
    lget(int64_t{16}),
    xa_r4w_shuf(
      sexp(
        int64_t{0},
        int64_t{1},
        int64_t{2},
        int64_t{3},
        int64_t{4},
        int64_t{5},
        int64_t{6},
        int64_t{7},
        int64_t{8},
        int64_t{9},
        int64_t{10},
        int64_t{17},
        int64_t{20},
        int64_t{23},
        int64_t{26},
        int64_t{29}
      )
    ),
    xa_r4w_vst(int64_t{0}),
    lget(int64_t{7}),
    lget(int64_t{14}),
    lget(int64_t{15}),
    xa_r4w_shuf(
      sexp(
        int64_t{1},
        int64_t{4},
        int64_t{7},
        int64_t{10},
        int64_t{13},
        int64_t{16},
        int64_t{19},
        int64_t{22},
        int64_t{25},
        int64_t{28},
        int64_t{31},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0}
      )
    ),
    lget(int64_t{16}),
    xa_r4w_shuf(
      sexp(
        int64_t{0},
        int64_t{1},
        int64_t{2},
        int64_t{3},
        int64_t{4},
        int64_t{5},
        int64_t{6},
        int64_t{7},
        int64_t{8},
        int64_t{9},
        int64_t{10},
        int64_t{18},
        int64_t{21},
        int64_t{24},
        int64_t{27},
        int64_t{30}
      )
    ),
    xa_r4w_vst(int64_t{0}),
    lget(int64_t{8}),
    lget(int64_t{14}),
    lget(int64_t{15}),
    xa_r4w_shuf(
      sexp(
        int64_t{2},
        int64_t{5},
        int64_t{8},
        int64_t{11},
        int64_t{14},
        int64_t{17},
        int64_t{20},
        int64_t{23},
        int64_t{26},
        int64_t{29},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0}
      )
    ),
    lget(int64_t{16}),
    xa_r4w_shuf(
      sexp(
        int64_t{0},
        int64_t{1},
        int64_t{2},
        int64_t{3},
        int64_t{4},
        int64_t{5},
        int64_t{6},
        int64_t{7},
        int64_t{8},
        int64_t{9},
        int64_t{16},
        int64_t{19},
        int64_t{22},
        int64_t{25},
        int64_t{28},
        int64_t{31}
      )
    ),
    xa_r4w_vst(int64_t{0}),
    xa_r4w_add32(int64_t{6}, int64_t{16}),
    xa_r4w_add32(int64_t{7}, int64_t{16}),
    xa_r4w_add32(int64_t{8}, int64_t{16}),
    xa_r4w_add32(int64_t{10}, int64_t{48}),
    xa_r4w_loop_dec(int64_t{11}, int64_t{16}),
    end()
  );
}

/// Emit the 4-channel 16-pixel deinterleave loop onto `acc` (6..9=d0..d3, 10=sp, 11=rem, 14..21=v0..v3,t0..t3).
// local
[[nodiscard]] AlVal xa_r4w_deint4_loop(auto acc) {
  const auto lo8 = sexp(
    int64_t{0},
    int64_t{1},
    int64_t{2},
    int64_t{3},
    int64_t{4},
    int64_t{5},
    int64_t{6},
    int64_t{7},
    int64_t{16},
    int64_t{17},
    int64_t{18},
    int64_t{19},
    int64_t{20},
    int64_t{21},
    int64_t{22},
    int64_t{23}
  );
  const auto hi8 = sexp(
    int64_t{8},
    int64_t{9},
    int64_t{10},
    int64_t{11},
    int64_t{12},
    int64_t{13},
    int64_t{14},
    int64_t{15},
    int64_t{24},
    int64_t{25},
    int64_t{26},
    int64_t{27},
    int64_t{28},
    int64_t{29},
    int64_t{30},
    int64_t{31}
  );
  const auto g01 = sexp(
    int64_t{0},
    int64_t{4},
    int64_t{8},
    int64_t{12},
    int64_t{16},
    int64_t{20},
    int64_t{24},
    int64_t{28},
    int64_t{1},
    int64_t{5},
    int64_t{9},
    int64_t{13},
    int64_t{17},
    int64_t{21},
    int64_t{25},
    int64_t{29}
  );
  const auto g23 = sexp(
    int64_t{2},
    int64_t{6},
    int64_t{10},
    int64_t{14},
    int64_t{18},
    int64_t{22},
    int64_t{26},
    int64_t{30},
    int64_t{3},
    int64_t{7},
    int64_t{11},
    int64_t{15},
    int64_t{19},
    int64_t{23},
    int64_t{27},
    int64_t{31}
  );
  return xa_be_wasm_asm(
    acc,
    xa_obj_wasm_loop(int64_t{64}),
    lget(int64_t{10}),
    xa_r4w_vld(int64_t{0}),
    lset(int64_t{14}),
    lget(int64_t{10}),
    xa_r4w_vld(int64_t{16}),
    lset(int64_t{15}),
    lget(int64_t{10}),
    xa_r4w_vld(int64_t{32}),
    lset(int64_t{16}),
    lget(int64_t{10}),
    xa_r4w_vld(int64_t{48}),
    lset(int64_t{17}),
    lget(int64_t{14}),
    lget(int64_t{15}),
    xa_r4w_shuf(g01),
    lset(int64_t{18}),
    lget(int64_t{16}),
    lget(int64_t{17}),
    xa_r4w_shuf(g01),
    lset(int64_t{19}),
    lget(int64_t{14}),
    lget(int64_t{15}),
    xa_r4w_shuf(g23),
    lset(int64_t{20}),
    lget(int64_t{16}),
    lget(int64_t{17}),
    xa_r4w_shuf(g23),
    lset(int64_t{21}),
    lget(int64_t{6}),
    lget(int64_t{18}),
    lget(int64_t{19}),
    xa_r4w_shuf(lo8),
    xa_r4w_vst(int64_t{0}),
    lget(int64_t{7}),
    lget(int64_t{18}),
    lget(int64_t{19}),
    xa_r4w_shuf(hi8),
    xa_r4w_vst(int64_t{0}),
    lget(int64_t{8}),
    lget(int64_t{20}),
    lget(int64_t{21}),
    xa_r4w_shuf(lo8),
    xa_r4w_vst(int64_t{0}),
    lget(int64_t{9}),
    lget(int64_t{20}),
    lget(int64_t{21}),
    xa_r4w_shuf(hi8),
    xa_r4w_vst(int64_t{0}),
    xa_r4w_add32(int64_t{6}, int64_t{16}),
    xa_r4w_add32(int64_t{7}, int64_t{16}),
    xa_r4w_add32(int64_t{8}, int64_t{16}),
    xa_r4w_add32(int64_t{9}, int64_t{16}),
    xa_r4w_add32(int64_t{10}, int64_t{64}),
    xa_r4w_loop_dec(int64_t{11}, int64_t{16}),
    end()
  );
}

/// Emit `rt_r4_deinterleave_hw(dst, dstr, src, ch, cnt16, mode) -> 0` using `i8x16.shuffle` at 16 px/iter.
// local
[[nodiscard]] AlVal xa_r4w_deinterleave_rec() {
  const auto body = xa_be_wasm_asm(
    nullptr,
    xa_r4w_wrap(int64_t{0}, int64_t{6}),
    xa_r4w_wrap(int64_t{1}, int64_t{13}),
    xa_r4w_wrap(int64_t{2}, int64_t{10}),
    xa_r4w_wrap(int64_t{3}, int64_t{12}),
    xa_r4w_wrap(int64_t{4}, int64_t{11}),
    lget(int64_t{6}),
    lget(int64_t{13}),
    op(int64_t{106}),
    ltee(int64_t{7}),
    lget(int64_t{13}),
    op(int64_t{106}),
    ltee(int64_t{8}),
    lget(int64_t{13}),
    op(int64_t{106}),
    lset(int64_t{9}),
    lget(int64_t{12}),
    i32(int64_t{2}),
    op(int64_t{70}),
    if_(int64_t{64}),
    xa_r4w_deint2_loop(),
    else_(),
    lget(int64_t{12}),
    i32(int64_t{3}),
    op(int64_t{70}),
    if_(int64_t{64}),
    xa_r4w_deint3_loop(),
    else_(),
    xa_r4w_deint4_loop(),
    end(),
    end(),
    i64(int64_t{0})
  );
  return al_list(
    "rt_r4_deinterleave_hw",
    xa_r4w_rep(int64_t{6}, int64_t{126}, nullptr),
    al_list(int64_t{126}),
    xa_r4w_rep(int64_t{8}, int64_t{127}, xa_r4w_rep(int64_t{8}, int64_t{123}, nullptr)),
    body
  );
}

/// Emit the 2-channel 16-pixel interleave loop onto `acc` (6=dp, 7=s0, 8=s1, 11=rem, 14=c0, 15=c1).
// local
[[nodiscard]] AlVal xa_r4w_int2_loop(auto acc) {
  return xa_be_wasm_asm(
    acc,
    xa_obj_wasm_loop(int64_t{64}),
    lget(int64_t{7}),
    xa_r4w_vld(int64_t{0}),
    lset(int64_t{14}),
    lget(int64_t{8}),
    xa_r4w_vld(int64_t{0}),
    lset(int64_t{15}),
    lget(int64_t{6}),
    lget(int64_t{14}),
    lget(int64_t{15}),
    xa_r4w_shuf(
      sexp(
        int64_t{0},
        int64_t{16},
        int64_t{1},
        int64_t{17},
        int64_t{2},
        int64_t{18},
        int64_t{3},
        int64_t{19},
        int64_t{4},
        int64_t{20},
        int64_t{5},
        int64_t{21},
        int64_t{6},
        int64_t{22},
        int64_t{7},
        int64_t{23}
      )
    ),
    xa_r4w_vst(int64_t{0}),
    lget(int64_t{6}),
    lget(int64_t{14}),
    lget(int64_t{15}),
    xa_r4w_shuf(
      sexp(
        int64_t{8},
        int64_t{24},
        int64_t{9},
        int64_t{25},
        int64_t{10},
        int64_t{26},
        int64_t{11},
        int64_t{27},
        int64_t{12},
        int64_t{28},
        int64_t{13},
        int64_t{29},
        int64_t{14},
        int64_t{30},
        int64_t{15},
        int64_t{31}
      )
    ),
    xa_r4w_vst(int64_t{16}),
    xa_r4w_add32(int64_t{6}, int64_t{32}),
    xa_r4w_add32(int64_t{7}, int64_t{16}),
    xa_r4w_add32(int64_t{8}, int64_t{16}),
    xa_r4w_loop_dec(int64_t{11}, int64_t{16}),
    end()
  );
}

/// Emit the 3-channel 16-pixel interleave loop onto `acc` (6=dp, 7..9=s0..s2, 11=rem, 14..16=c0..c2).
// local
[[nodiscard]] AlVal xa_r4w_int3_loop(auto acc) {
  return xa_be_wasm_asm(
    acc,
    xa_obj_wasm_loop(int64_t{64}),
    lget(int64_t{7}),
    xa_r4w_vld(int64_t{0}),
    lset(int64_t{14}),
    lget(int64_t{8}),
    xa_r4w_vld(int64_t{0}),
    lset(int64_t{15}),
    lget(int64_t{9}),
    xa_r4w_vld(int64_t{0}),
    lset(int64_t{16}),
    lget(int64_t{6}),
    lget(int64_t{14}),
    lget(int64_t{15}),
    xa_r4w_shuf(
      sexp(
        int64_t{0},
        int64_t{16},
        int64_t{0},
        int64_t{1},
        int64_t{17},
        int64_t{0},
        int64_t{2},
        int64_t{18},
        int64_t{0},
        int64_t{3},
        int64_t{19},
        int64_t{0},
        int64_t{4},
        int64_t{20},
        int64_t{0},
        int64_t{5}
      )
    ),
    lget(int64_t{16}),
    xa_r4w_shuf(
      sexp(
        int64_t{0},
        int64_t{1},
        int64_t{16},
        int64_t{3},
        int64_t{4},
        int64_t{17},
        int64_t{6},
        int64_t{7},
        int64_t{18},
        int64_t{9},
        int64_t{10},
        int64_t{19},
        int64_t{12},
        int64_t{13},
        int64_t{20},
        int64_t{15}
      )
    ),
    xa_r4w_vst(int64_t{0}),
    lget(int64_t{6}),
    lget(int64_t{14}),
    lget(int64_t{15}),
    xa_r4w_shuf(
      sexp(
        int64_t{21},
        int64_t{0},
        int64_t{6},
        int64_t{22},
        int64_t{0},
        int64_t{7},
        int64_t{23},
        int64_t{0},
        int64_t{8},
        int64_t{24},
        int64_t{0},
        int64_t{9},
        int64_t{25},
        int64_t{0},
        int64_t{10},
        int64_t{26}
      )
    ),
    lget(int64_t{16}),
    xa_r4w_shuf(
      sexp(
        int64_t{0},
        int64_t{21},
        int64_t{2},
        int64_t{3},
        int64_t{22},
        int64_t{5},
        int64_t{6},
        int64_t{23},
        int64_t{8},
        int64_t{9},
        int64_t{24},
        int64_t{11},
        int64_t{12},
        int64_t{25},
        int64_t{14},
        int64_t{15}
      )
    ),
    xa_r4w_vst(int64_t{16}),
    lget(int64_t{6}),
    lget(int64_t{14}),
    lget(int64_t{15}),
    xa_r4w_shuf(
      sexp(
        int64_t{0},
        int64_t{11},
        int64_t{27},
        int64_t{0},
        int64_t{12},
        int64_t{28},
        int64_t{0},
        int64_t{13},
        int64_t{29},
        int64_t{0},
        int64_t{14},
        int64_t{30},
        int64_t{0},
        int64_t{15},
        int64_t{31},
        int64_t{0}
      )
    ),
    lget(int64_t{16}),
    xa_r4w_shuf(
      sexp(
        int64_t{26},
        int64_t{1},
        int64_t{2},
        int64_t{27},
        int64_t{4},
        int64_t{5},
        int64_t{28},
        int64_t{7},
        int64_t{8},
        int64_t{29},
        int64_t{10},
        int64_t{11},
        int64_t{30},
        int64_t{13},
        int64_t{14},
        int64_t{31}
      )
    ),
    xa_r4w_vst(int64_t{32}),
    xa_r4w_add32(int64_t{6}, int64_t{48}),
    xa_r4w_add32(int64_t{7}, int64_t{16}),
    xa_r4w_add32(int64_t{8}, int64_t{16}),
    xa_r4w_add32(int64_t{9}, int64_t{16}),
    xa_r4w_loop_dec(int64_t{11}, int64_t{16}),
    end()
  );
}

/// Emit the 4-channel 16-pixel interleave loop onto `acc` (6=dp, 7..10=s0..s3, 11=rem, 14..21=c0..c3,t0..t3).
// local
[[nodiscard]] AlVal xa_r4w_int4_loop(auto acc) {
  const auto z0 = sexp(
    int64_t{0},
    int64_t{16},
    int64_t{1},
    int64_t{17},
    int64_t{2},
    int64_t{18},
    int64_t{3},
    int64_t{19},
    int64_t{4},
    int64_t{20},
    int64_t{5},
    int64_t{21},
    int64_t{6},
    int64_t{22},
    int64_t{7},
    int64_t{23}
  );
  const auto z1 = sexp(
    int64_t{8},
    int64_t{24},
    int64_t{9},
    int64_t{25},
    int64_t{10},
    int64_t{26},
    int64_t{11},
    int64_t{27},
    int64_t{12},
    int64_t{28},
    int64_t{13},
    int64_t{29},
    int64_t{14},
    int64_t{30},
    int64_t{15},
    int64_t{31}
  );
  const auto w0 = sexp(
    int64_t{0},
    int64_t{1},
    int64_t{16},
    int64_t{17},
    int64_t{2},
    int64_t{3},
    int64_t{18},
    int64_t{19},
    int64_t{4},
    int64_t{5},
    int64_t{20},
    int64_t{21},
    int64_t{6},
    int64_t{7},
    int64_t{22},
    int64_t{23}
  );
  const auto w1 = sexp(
    int64_t{8},
    int64_t{9},
    int64_t{24},
    int64_t{25},
    int64_t{10},
    int64_t{11},
    int64_t{26},
    int64_t{27},
    int64_t{12},
    int64_t{13},
    int64_t{28},
    int64_t{29},
    int64_t{14},
    int64_t{15},
    int64_t{30},
    int64_t{31}
  );
  return xa_be_wasm_asm(
    acc,
    xa_obj_wasm_loop(int64_t{64}),
    lget(int64_t{7}),
    xa_r4w_vld(int64_t{0}),
    lset(int64_t{14}),
    lget(int64_t{8}),
    xa_r4w_vld(int64_t{0}),
    lset(int64_t{15}),
    lget(int64_t{9}),
    xa_r4w_vld(int64_t{0}),
    lset(int64_t{16}),
    lget(int64_t{10}),
    xa_r4w_vld(int64_t{0}),
    lset(int64_t{17}),
    lget(int64_t{14}),
    lget(int64_t{15}),
    xa_r4w_shuf(z0),
    lset(int64_t{18}),
    lget(int64_t{14}),
    lget(int64_t{15}),
    xa_r4w_shuf(z1),
    lset(int64_t{19}),
    lget(int64_t{16}),
    lget(int64_t{17}),
    xa_r4w_shuf(z0),
    lset(int64_t{20}),
    lget(int64_t{16}),
    lget(int64_t{17}),
    xa_r4w_shuf(z1),
    lset(int64_t{21}),
    lget(int64_t{6}),
    lget(int64_t{18}),
    lget(int64_t{20}),
    xa_r4w_shuf(w0),
    xa_r4w_vst(int64_t{0}),
    lget(int64_t{6}),
    lget(int64_t{18}),
    lget(int64_t{20}),
    xa_r4w_shuf(w1),
    xa_r4w_vst(int64_t{16}),
    lget(int64_t{6}),
    lget(int64_t{19}),
    lget(int64_t{21}),
    xa_r4w_shuf(w0),
    xa_r4w_vst(int64_t{32}),
    lget(int64_t{6}),
    lget(int64_t{19}),
    lget(int64_t{21}),
    xa_r4w_shuf(w1),
    xa_r4w_vst(int64_t{48}),
    xa_r4w_add32(int64_t{6}, int64_t{64}),
    xa_r4w_add32(int64_t{7}, int64_t{16}),
    xa_r4w_add32(int64_t{8}, int64_t{16}),
    xa_r4w_add32(int64_t{9}, int64_t{16}),
    xa_r4w_add32(int64_t{10}, int64_t{16}),
    xa_r4w_loop_dec(int64_t{11}, int64_t{16}),
    end()
  );
}

/// Emit `rt_r4_interleave_hw(dst, src, sstr, ch, cnt16, mode) -> 0` using `i8x16.shuffle` at 16 px/iter.
// local
[[nodiscard]] AlVal xa_r4w_interleave_rec() {
  const auto body = xa_be_wasm_asm(
    nullptr,
    xa_r4w_wrap(int64_t{0}, int64_t{6}),
    xa_r4w_wrap(int64_t{1}, int64_t{7}),
    xa_r4w_wrap(int64_t{2}, int64_t{13}),
    xa_r4w_wrap(int64_t{3}, int64_t{12}),
    xa_r4w_wrap(int64_t{4}, int64_t{11}),
    lget(int64_t{7}),
    lget(int64_t{13}),
    op(int64_t{106}),
    ltee(int64_t{8}),
    lget(int64_t{13}),
    op(int64_t{106}),
    ltee(int64_t{9}),
    lget(int64_t{13}),
    op(int64_t{106}),
    lset(int64_t{10}),
    lget(int64_t{12}),
    i32(int64_t{2}),
    op(int64_t{70}),
    if_(int64_t{64}),
    xa_r4w_int2_loop(),
    else_(),
    lget(int64_t{12}),
    i32(int64_t{3}),
    op(int64_t{70}),
    if_(int64_t{64}),
    xa_r4w_int3_loop(),
    else_(),
    xa_r4w_int4_loop(),
    end(),
    end(),
    i64(int64_t{0})
  );
  return al_list(
    "rt_r4_interleave_hw",
    xa_r4w_rep(int64_t{6}, int64_t{126}, nullptr),
    al_list(int64_t{126}),
    xa_r4w_rep(int64_t{8}, int64_t{127}, xa_r4w_rep(int64_t{8}, int64_t{123}, nullptr)),
    body
  );
}

/// Emit the 7-stride 16B lane loader for `rt_r4_macc_u8_hw` (12=cur_p, 13=stk, 23=v, 27=t0, 28=t1).
// local
[[nodiscard]] AlVal xa_r4w_macc_load(auto acc) {
  return xa_be_wasm_asm(
    acc,
    lget(int64_t{13}),
    i32(int64_t{1}),
    op(int64_t{70}),
    if_(int64_t{64}),
    lget(int64_t{12}),
    xa_r4w_vld(int64_t{0}),
    lset(int64_t{23}),
    xa_r4w_add32(int64_t{12}, int64_t{16}),
    else_(),
    lget(int64_t{13}),
    i32(int64_t{-4}),
    op(int64_t{70}),
    if_(int64_t{64}),
    lget(int64_t{12}),
    xa_r4w_vld(int64_t{0}),
    ltee(int64_t{27}),
    lget(int64_t{27}),
    xa_r4w_shuf(
      sexp(
        int64_t{0},
        int64_t{0},
        int64_t{2},
        int64_t{2},
        int64_t{4},
        int64_t{4},
        int64_t{6},
        int64_t{6},
        int64_t{8},
        int64_t{8},
        int64_t{10},
        int64_t{10},
        int64_t{12},
        int64_t{12},
        int64_t{14},
        int64_t{14}
      )
    ),
    lset(int64_t{23}),
    xa_r4w_add32(int64_t{12}, int64_t{16}),
    else_(),
    lget(int64_t{13}),
    i32(int64_t{-2}),
    op(int64_t{70}),
    if_(int64_t{64}),
    lget(int64_t{12}),
    xa_r4w_vmem(int64_t{93}, int64_t{0}, int64_t{0}),
    ltee(int64_t{27}),
    lget(int64_t{27}),
    xa_r4w_shuf(
      sexp(
        int64_t{0},
        int64_t{0},
        int64_t{1},
        int64_t{1},
        int64_t{2},
        int64_t{2},
        int64_t{3},
        int64_t{3},
        int64_t{4},
        int64_t{4},
        int64_t{5},
        int64_t{5},
        int64_t{6},
        int64_t{6},
        int64_t{7},
        int64_t{7}
      )
    ),
    lset(int64_t{23}),
    xa_r4w_add32(int64_t{12}, int64_t{8}),
    else_(),
    lget(int64_t{13}),
    op(int64_t{69}),
    if_(int64_t{64}),
    lget(int64_t{12}),
    xa_r4w_vmem(int64_t{7}, int64_t{0}, int64_t{0}),
    lset(int64_t{23}),
    else_(),
    lget(int64_t{13}),
    i32(int64_t{2}),
    op(int64_t{70}),
    if_(int64_t{64}),
    lget(int64_t{12}),
    xa_r4w_vld(int64_t{0}),
    lget(int64_t{12}),
    xa_r4w_vld(int64_t{16}),
    xa_r4w_shuf(
      sexp(
        int64_t{0},
        int64_t{2},
        int64_t{4},
        int64_t{6},
        int64_t{8},
        int64_t{10},
        int64_t{12},
        int64_t{14},
        int64_t{16},
        int64_t{18},
        int64_t{20},
        int64_t{22},
        int64_t{24},
        int64_t{26},
        int64_t{28},
        int64_t{30}
      )
    ),
    lset(int64_t{23}),
    xa_r4w_add32(int64_t{12}, int64_t{32}),
    else_(),
    lget(int64_t{13}),
    i32(int64_t{3}),
    op(int64_t{70}),
    if_(int64_t{64}),
    lget(int64_t{12}),
    xa_r4w_vld(int64_t{0}),
    lget(int64_t{12}),
    xa_r4w_vld(int64_t{16}),
    xa_r4w_shuf(
      sexp(
        int64_t{0},
        int64_t{3},
        int64_t{6},
        int64_t{9},
        int64_t{12},
        int64_t{15},
        int64_t{18},
        int64_t{21},
        int64_t{24},
        int64_t{27},
        int64_t{30},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0}
      )
    ),
    lget(int64_t{12}),
    xa_r4w_vld(int64_t{32}),
    xa_r4w_shuf(
      sexp(
        int64_t{0},
        int64_t{1},
        int64_t{2},
        int64_t{3},
        int64_t{4},
        int64_t{5},
        int64_t{6},
        int64_t{7},
        int64_t{8},
        int64_t{9},
        int64_t{10},
        int64_t{17},
        int64_t{20},
        int64_t{23},
        int64_t{26},
        int64_t{29}
      )
    ),
    lset(int64_t{23}),
    xa_r4w_add32(int64_t{12}, int64_t{48}),
    else_(),
    lget(int64_t{12}),
    xa_r4w_vld(int64_t{0}),
    lget(int64_t{12}),
    xa_r4w_vld(int64_t{16}),
    xa_r4w_shuf(
      sexp(
        int64_t{0},
        int64_t{4},
        int64_t{8},
        int64_t{12},
        int64_t{16},
        int64_t{20},
        int64_t{24},
        int64_t{28},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0}
      )
    ),
    lset(int64_t{27}),
    lget(int64_t{12}),
    xa_r4w_vld(int64_t{32}),
    lget(int64_t{12}),
    xa_r4w_vld(int64_t{48}),
    xa_r4w_shuf(
      sexp(
        int64_t{0},
        int64_t{4},
        int64_t{8},
        int64_t{12},
        int64_t{16},
        int64_t{20},
        int64_t{24},
        int64_t{28},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0}
      )
    ),
    lset(int64_t{28}),
    lget(int64_t{27}),
    lget(int64_t{28}),
    xa_r4w_shuf(
      sexp(
        int64_t{0},
        int64_t{1},
        int64_t{2},
        int64_t{3},
        int64_t{4},
        int64_t{5},
        int64_t{6},
        int64_t{7},
        int64_t{16},
        int64_t{17},
        int64_t{18},
        int64_t{19},
        int64_t{20},
        int64_t{21},
        int64_t{22},
        int64_t{23}
      )
    ),
    lset(int64_t{23}),
    xa_r4w_add32(int64_t{12}, int64_t{64}),
    end(),
    end(),
    end(),
    end(),
    end(),
    end()
  );
}

/// Emit `acc_loc = i32x4.add(acc_loc, i32x4.mul(extend(src_loc), vc))` for one quarter of 16 bytes.
// local
[[nodiscard]] AlVal xa_r4w_macc_q(auto acc_loc, auto src_loc, auto ext_op, auto acc) {
  return xa_be_wasm_asm(
    acc,
    lget(acc_loc),
    lget(src_loc),
    xa_obj_wasm_simd(ext_op),
    lget(int64_t{24}),
    xa_obj_wasm_simd(int64_t{181}),
    xa_obj_wasm_simd(int64_t{174}),
    lset(acc_loc)
  );
}

/// Emit `rt_r4_macc_u8_hw(dst, ptrs, spec, cnt16, mode) -> 0` with exact 32-bit SIMD128 accumulation at 16 B/iter.
// local
[[nodiscard]] AlVal xa_r4w_macc_u8_rec() {
  const auto body = xa_be_wasm_asm(
    nullptr,
    xa_r4w_wrap(int64_t{0}, int64_t{5}),
    xa_r4w_wrap(int64_t{1}, int64_t{6}),
    xa_r4w_wrap(int64_t{2}, int64_t{7}),
    xa_r4w_wrap(int64_t{3}, int64_t{8}),
    lget(int64_t{6}),
    mem(int64_t{40}, int64_t{2}, int64_t{0}),
    lset(int64_t{14}),
    lget(int64_t{6}),
    mem(int64_t{40}, int64_t{2}, int64_t{8}),
    lset(int64_t{15}),
    lget(int64_t{6}),
    mem(int64_t{40}, int64_t{2}, int64_t{16}),
    lset(int64_t{16}),
    lget(int64_t{6}),
    mem(int64_t{40}, int64_t{2}, int64_t{24}),
    lset(int64_t{17}),
    lget(int64_t{7}),
    mem(int64_t{40}, int64_t{2}, int64_t{0}),
    lset(int64_t{9}),
    lget(int64_t{7}),
    mem(int64_t{40}, int64_t{2}, int64_t{80}),
    xa_obj_wasm_simd(int64_t{17}),
    lset(int64_t{18}),
    lget(int64_t{7}),
    mem(int64_t{40}, int64_t{2}, int64_t{88}),
    lset(int64_t{10}),
    xa_obj_wasm_loop(int64_t{64}),
    lget(int64_t{18}),
    lset(int64_t{19}),
    lget(int64_t{18}),
    lset(int64_t{20}),
    lget(int64_t{18}),
    lset(int64_t{21}),
    lget(int64_t{18}),
    lset(int64_t{22}),
    i32(int64_t{0}),
    lset(int64_t{11}),
    xa_obj_wasm_loop(int64_t{64}),
    lget(int64_t{11}),
    op(int64_t{69}),
    if_(int64_t{127}),
    lget(int64_t{14}),
    else_(),
    lget(int64_t{11}),
    i32(int64_t{1}),
    op(int64_t{70}),
    if_(int64_t{127}),
    lget(int64_t{15}),
    else_(),
    lget(int64_t{11}),
    i32(int64_t{2}),
    op(int64_t{70}),
    if_(int64_t{127}),
    lget(int64_t{16}),
    else_(),
    lget(int64_t{17}),
    end(),
    end(),
    end(),
    lset(int64_t{12}),
    lget(int64_t{7}),
    lget(int64_t{11}),
    i32(int64_t{3}),
    op(int64_t{116}),
    op(int64_t{106}),
    mem(int64_t{40}, int64_t{2}, int64_t{48}),
    lset(int64_t{13}),
    xa_r4w_macc_load(),
    lget(int64_t{11}),
    op(int64_t{69}),
    if_(int64_t{64}),
    lget(int64_t{12}),
    lset(int64_t{14}),
    else_(),
    lget(int64_t{11}),
    i32(int64_t{1}),
    op(int64_t{70}),
    if_(int64_t{64}),
    lget(int64_t{12}),
    lset(int64_t{15}),
    else_(),
    lget(int64_t{11}),
    i32(int64_t{2}),
    op(int64_t{70}),
    if_(int64_t{64}),
    lget(int64_t{12}),
    lset(int64_t{16}),
    else_(),
    lget(int64_t{12}),
    lset(int64_t{17}),
    end(),
    end(),
    end(),
    lget(int64_t{7}),
    lget(int64_t{11}),
    i32(int64_t{3}),
    op(int64_t{116}),
    op(int64_t{106}),
    mem(int64_t{40}, int64_t{2}, int64_t{16}),
    xa_obj_wasm_simd(int64_t{17}),
    lset(int64_t{24}),
    lget(int64_t{23}),
    xa_obj_wasm_simd(int64_t{137}),
    lset(int64_t{25}),
    lget(int64_t{23}),
    xa_obj_wasm_simd(int64_t{138}),
    lset(int64_t{26}),
    xa_r4w_macc_q(int64_t{19}, int64_t{25}, int64_t{169}),
    xa_r4w_macc_q(int64_t{20}, int64_t{25}, int64_t{170}),
    xa_r4w_macc_q(int64_t{21}, int64_t{26}, int64_t{169}),
    xa_r4w_macc_q(int64_t{22}, int64_t{26}, int64_t{170}),
    lget(int64_t{11}),
    i32(int64_t{1}),
    op(int64_t{106}),
    ltee(int64_t{11}),
    lget(int64_t{9}),
    op(int64_t{72}),
    xa_obj_wasm_br_if(int64_t{0}),
    end(),
    lget(int64_t{5}),
    lget(int64_t{19}),
    lget(int64_t{10}),
    xa_obj_wasm_simd(int64_t{172}),
    lget(int64_t{20}),
    lget(int64_t{10}),
    xa_obj_wasm_simd(int64_t{172}),
    xa_obj_wasm_simd(int64_t{133}),
    lget(int64_t{21}),
    lget(int64_t{10}),
    xa_obj_wasm_simd(int64_t{172}),
    lget(int64_t{22}),
    lget(int64_t{10}),
    xa_obj_wasm_simd(int64_t{172}),
    xa_obj_wasm_simd(int64_t{133}),
    xa_obj_wasm_simd(int64_t{102}),
    xa_r4w_vst(int64_t{0}),
    xa_r4w_add32(int64_t{5}, int64_t{16}),
    xa_r4w_loop_dec(int64_t{8}, int64_t{16}),
    end(),
    i64(int64_t{0})
  );
  return al_list(
    "rt_r4_macc_u8_hw",
    xa_r4w_rep(int64_t{5}, int64_t{126}, nullptr),
    al_list(int64_t{126}),
    xa_r4w_rep(int64_t{13}, int64_t{127}, xa_r4w_rep(int64_t{11}, int64_t{123}, nullptr)),
    body
  );
}

/// Finalize one 64-bit accumulator lane of `rt_r4_resample_h_hw` and store clamped i32 at `[dp + off]`.
// local
[[nodiscard]] AlVal xa_r4w_rh_store_lane(auto vloc, auto lane, auto off, auto acc) {
  return xa_be_wasm_asm(
    acc,
    lget(int64_t{6}),
    lget(vloc),
    xa_obj_wasm_simd_lane(int64_t{29}, lane),
    lset(int64_t{19}),
    lget(int64_t{13}),
    if_(int64_t{126}),
    lget(int64_t{19}),
    i64(int64_t{8}),
    op(int64_t{134}),
    lget(int64_t{17}),
    op(int64_t{124}),
    lget(int64_t{18}),
    op(int64_t{128}),
    else_(),
    lget(int64_t{19}),
    lget(int64_t{17}),
    op(int64_t{124}),
    lget(int64_t{18}),
    op(int64_t{135}),
    end(),
    ltee(int64_t{19}),
    i64(int64_t{-2147483648}),
    op(int64_t{83}),
    if_(int64_t{126}),
    i64(int64_t{-2147483648}),
    else_(),
    lget(int64_t{19}),
    i64(int64_t{2147483647}),
    op(int64_t{85}),
    if_(int64_t{126}),
    i64(int64_t{2147483647}),
    else_(),
    lget(int64_t{19}),
    end(),
    end(),
    op(int64_t{167}),
    mem(int64_t{54}, int64_t{2}, off)
  );
}

/// Emit `rt_r4_resample_h_hw(dst16, src, tidx, tw, toff, params) -> 0` using exact 64-bit `i64x2.extmul` (ch == 4).
// local
[[nodiscard]] AlVal xa_r4w_resample_h_rec() {
  const auto body = xa_be_wasm_asm(
    nullptr,
    xa_r4w_wrap(int64_t{0}, int64_t{6}),
    xa_r4w_wrap(int64_t{1}, int64_t{7}),
    xa_r4w_wrap(int64_t{2}, int64_t{8}),
    xa_r4w_wrap(int64_t{3}, int64_t{9}),
    xa_r4w_wrap(int64_t{4}, int64_t{10}),
    xa_r4w_wrap(int64_t{5}, int64_t{11}),
    lget(int64_t{11}),
    mem(int64_t{40}, int64_t{2}, int64_t{0}),
    lset(int64_t{12}),
    lget(int64_t{11}),
    mem(int64_t{40}, int64_t{2}, int64_t{16}),
    lset(int64_t{13}),
    lget(int64_t{11}),
    mem(int64_t{41}, int64_t{3}, int64_t{24}),
    lset(int64_t{17}),
    lget(int64_t{11}),
    mem(int64_t{41}, int64_t{3}, int64_t{32}),
    lset(int64_t{18}),
    i32(int64_t{0}),
    lset(int64_t{14}),
    xa_obj_wasm_block(int64_t{64}),
    xa_obj_wasm_loop(int64_t{64}),
    lget(int64_t{14}),
    lget(int64_t{12}),
    op(int64_t{78}),
    xa_obj_wasm_br_if(int64_t{1}),
    lget(int64_t{10}),
    lget(int64_t{14}),
    i32(int64_t{3}),
    op(int64_t{116}),
    op(int64_t{106}),
    mem(int64_t{40}, int64_t{2}, int64_t{0}),
    lset(int64_t{15}),
    lget(int64_t{10}),
    lget(int64_t{14}),
    i32(int64_t{3}),
    op(int64_t{116}),
    op(int64_t{106}),
    mem(int64_t{40}, int64_t{2}, int64_t{8}),
    lset(int64_t{16}),
    xa_r4w_vzero(),
    lset(int64_t{20}),
    xa_r4w_vzero(),
    lset(int64_t{21}),
    xa_obj_wasm_block(int64_t{64}),
    xa_obj_wasm_loop(int64_t{64}),
    lget(int64_t{15}),
    lget(int64_t{16}),
    op(int64_t{78}),
    xa_obj_wasm_br_if(int64_t{1}),
    lget(int64_t{7}),
    lget(int64_t{8}),
    lget(int64_t{15}),
    i32(int64_t{3}),
    op(int64_t{116}),
    op(int64_t{106}),
    mem(int64_t{40}, int64_t{2}, int64_t{0}),
    i32(int64_t{2}),
    op(int64_t{116}),
    op(int64_t{106}),
    xa_r4w_vmem(int64_t{92}, int64_t{0}, int64_t{0}),
    xa_obj_wasm_simd(int64_t{137}),
    xa_obj_wasm_simd(int64_t{169}),
    lset(int64_t{22}),
    lget(int64_t{9}),
    lget(int64_t{15}),
    i32(int64_t{3}),
    op(int64_t{116}),
    op(int64_t{106}),
    mem(int64_t{40}, int64_t{2}, int64_t{0}),
    xa_obj_wasm_simd(int64_t{17}),
    lset(int64_t{23}),
    lget(int64_t{20}),
    lget(int64_t{22}),
    lget(int64_t{23}),
    xa_obj_wasm_simd(int64_t{220}),
    xa_obj_wasm_simd(int64_t{206}),
    lset(int64_t{20}),
    lget(int64_t{21}),
    lget(int64_t{22}),
    lget(int64_t{23}),
    xa_obj_wasm_simd(int64_t{221}),
    xa_obj_wasm_simd(int64_t{206}),
    lset(int64_t{21}),
    xa_r4w_add32(int64_t{15}, int64_t{1}),
    br(int64_t{0}),
    end(),
    end(),
    xa_r4w_rh_store_lane(int64_t{20}, int64_t{0}, int64_t{0}),
    xa_r4w_rh_store_lane(int64_t{20}, int64_t{1}, int64_t{4}),
    xa_r4w_rh_store_lane(int64_t{21}, int64_t{0}, int64_t{8}),
    xa_r4w_rh_store_lane(int64_t{21}, int64_t{1}, int64_t{12}),
    xa_r4w_add32(int64_t{6}, int64_t{16}),
    xa_r4w_add32(int64_t{14}, int64_t{1}),
    br(int64_t{0}),
    end(),
    end(),
    i64(int64_t{0})
  );
  return al_list(
    "rt_r4_resample_h_hw",
    xa_r4w_rep(int64_t{6}, int64_t{126}, nullptr),
    al_list(int64_t{126}),
    xa_r4w_rep(
      int64_t{11},
      int64_t{127},
      xa_r4w_rep(int64_t{3}, int64_t{126}, xa_r4w_rep(int64_t{4}, int64_t{123}, nullptr))
    ),
    body
  );
}

/// Finalize one 64-bit accumulator lane of `rt_r4_resample_v16_hw` and store clamped u8 at `[dp + off]`.
// local
[[nodiscard]] AlVal xa_r4w_rv_store_lane(auto vloc, auto lane, auto off, auto acc) {
  return xa_be_wasm_asm(
    acc,
    lget(int64_t{6}),
    lget(vloc),
    xa_obj_wasm_simd_lane(int64_t{29}, lane),
    lget(int64_t{19}),
    op(int64_t{124}),
    lset(int64_t{21}),
    lget(int64_t{14}),
    if_(int64_t{126}),
    lget(int64_t{21}),
    i64(int64_t{0}),
    op(int64_t{87}),
    if_(int64_t{126}),
    i64(int64_t{0}),
    else_(),
    lget(int64_t{21}),
    lget(int64_t{20}),
    op(int64_t{128}),
    end(),
    else_(),
    lget(int64_t{21}),
    lget(int64_t{20}),
    op(int64_t{135}),
    end(),
    ltee(int64_t{21}),
    i64(int64_t{0}),
    op(int64_t{83}),
    if_(int64_t{126}),
    i64(int64_t{0}),
    else_(),
    lget(int64_t{21}),
    i64(int64_t{255}),
    op(int64_t{85}),
    if_(int64_t{126}),
    i64(int64_t{255}),
    else_(),
    lget(int64_t{21}),
    end(),
    end(),
    op(int64_t{167}),
    mem(int64_t{58}, int64_t{0}, off)
  );
}

/// Emit `rt_r4_resample_v16_hw(dst, hbuf, hstr, tidx, tw, desc) -> 0` using exact 64-bit `i64x2.extmul` at 4 B/iter.
// local
[[nodiscard]] AlVal xa_r4w_resample_v16_rec() {
  const auto body = xa_be_wasm_asm(
    nullptr,
    xa_r4w_wrap(int64_t{0}, int64_t{6}),
    xa_r4w_wrap(int64_t{1}, int64_t{7}),
    xa_r4w_wrap(int64_t{2}, int64_t{8}),
    xa_r4w_wrap(int64_t{3}, int64_t{9}),
    xa_r4w_wrap(int64_t{4}, int64_t{10}),
    xa_r4w_wrap(int64_t{5}, int64_t{11}),
    lget(int64_t{11}),
    mem(int64_t{40}, int64_t{2}, int64_t{8}),
    lset(int64_t{12}),
    lget(int64_t{11}),
    mem(int64_t{40}, int64_t{2}, int64_t{16}),
    lset(int64_t{18}),
    lget(int64_t{11}),
    mem(int64_t{40}, int64_t{2}, int64_t{24}),
    lset(int64_t{17}),
    lget(int64_t{11}),
    mem(int64_t{40}, int64_t{2}, int64_t{32}),
    lset(int64_t{13}),
    lget(int64_t{11}),
    mem(int64_t{40}, int64_t{2}, int64_t{40}),
    lset(int64_t{14}),
    lget(int64_t{11}),
    mem(int64_t{41}, int64_t{3}, int64_t{48}),
    lset(int64_t{19}),
    lget(int64_t{11}),
    mem(int64_t{41}, int64_t{3}, int64_t{56}),
    lset(int64_t{20}),
    i32(int64_t{0}),
    lset(int64_t{15}),
    xa_obj_wasm_block(int64_t{64}),
    xa_obj_wasm_loop(int64_t{64}),
    lget(int64_t{15}),
    lget(int64_t{12}),
    op(int64_t{78}),
    xa_obj_wasm_br_if(int64_t{1}),
    lget(int64_t{18}),
    lset(int64_t{16}),
    xa_r4w_vzero(),
    lset(int64_t{22}),
    xa_r4w_vzero(),
    lset(int64_t{23}),
    xa_obj_wasm_block(int64_t{64}),
    xa_obj_wasm_loop(int64_t{64}),
    lget(int64_t{16}),
    lget(int64_t{17}),
    op(int64_t{78}),
    xa_obj_wasm_br_if(int64_t{1}),
    lget(int64_t{7}),
    lget(int64_t{9}),
    lget(int64_t{16}),
    i32(int64_t{3}),
    op(int64_t{116}),
    op(int64_t{106}),
    mem(int64_t{40}, int64_t{2}, int64_t{0}),
    lget(int64_t{13}),
    op(int64_t{107}),
    lget(int64_t{8}),
    op(int64_t{108}),
    lget(int64_t{15}),
    op(int64_t{106}),
    i32(int64_t{2}),
    op(int64_t{116}),
    op(int64_t{106}),
    xa_r4w_vld(int64_t{0}),
    lset(int64_t{24}),
    lget(int64_t{10}),
    lget(int64_t{16}),
    i32(int64_t{3}),
    op(int64_t{116}),
    op(int64_t{106}),
    mem(int64_t{40}, int64_t{2}, int64_t{0}),
    xa_obj_wasm_simd(int64_t{17}),
    lset(int64_t{25}),
    lget(int64_t{22}),
    lget(int64_t{24}),
    lget(int64_t{25}),
    xa_obj_wasm_simd(int64_t{220}),
    xa_obj_wasm_simd(int64_t{206}),
    lset(int64_t{22}),
    lget(int64_t{23}),
    lget(int64_t{24}),
    lget(int64_t{25}),
    xa_obj_wasm_simd(int64_t{221}),
    xa_obj_wasm_simd(int64_t{206}),
    lset(int64_t{23}),
    xa_r4w_add32(int64_t{16}, int64_t{1}),
    br(int64_t{0}),
    end(),
    end(),
    xa_r4w_rv_store_lane(int64_t{22}, int64_t{0}, int64_t{0}),
    xa_r4w_rv_store_lane(int64_t{22}, int64_t{1}, int64_t{1}),
    xa_r4w_rv_store_lane(int64_t{23}, int64_t{0}, int64_t{2}),
    xa_r4w_rv_store_lane(int64_t{23}, int64_t{1}, int64_t{3}),
    xa_r4w_add32(int64_t{6}, int64_t{4}),
    xa_r4w_add32(int64_t{15}, int64_t{4}),
    br(int64_t{0}),
    end(),
    end(),
    i64(int64_t{0})
  );
  return al_list(
    "rt_r4_resample_v16_hw",
    xa_r4w_rep(int64_t{6}, int64_t{126}, nullptr),
    al_list(int64_t{126}),
    xa_r4w_rep(
      int64_t{13},
      int64_t{127},
      xa_r4w_rep(int64_t{3}, int64_t{126}, xa_r4w_rep(int64_t{4}, int64_t{123}, nullptr))
    ),
    body
  );
}

/// Returns true when nm is a registered Wasm32 R4 or R5 media leaf routine name.
// local
[[nodiscard]] AlVal xa_be_wasm_media_leaf_known_p(auto nm) {
  return (al_equal(nm, "rt_r4_byte_op_hw") ||
    al_equal(nm, "rt_r4_swizzle4_hw") ||
    al_equal(nm, "rt_r4_deinterleave_hw") ||
    al_equal(nm, "rt_r4_interleave_hw") ||
    al_equal(nm, "rt_r4_macc_u8_hw") ||
    al_equal(nm, "rt_r4_resample_h_hw") ||
    al_equal(nm, "rt_r4_resample_v16_hw") ||
    al_equal(nm, "rt_r5_png_unfilter_hw") ||
    al_equal(nm, "rt_r5_vp8l_xform_hw") ||
    al_equal(nm, "rt_r5_idct8x8_hw") ||
    al_equal(nm, "rt_r5_fdct8x8_hw") ||
    al_equal(nm, "rt_r5_vp8_lpf_hw"));
}

/// Dispatch Wasm32 SIMD128 R4/R5 media leaf routines and `rt_media_hw_probe`; fails closed on any unregistered
/// rt_r4_* / rt_r5_* leaf name even under --wasm-no-simd, and returns nil for known leaves when --wasm-no-simd is set.
[[nodiscard]] AlVal xa_be_wasm_media_leaf_rec(auto nm, auto ns) {
  if (al_equal(nm, "rt_media_hw_probe")) {
    return al_list(
      nm,
      al_list(int64_t{126}),
      al_list(int64_t{126}),
      nullptr,
      xa_obj_wasm_i64_const((al_truthy(ns) ? int64_t{0} : int64_t{1}), nullptr)
    );
  } else if (al_equal(nm, "rt_w1x_fill64")) {
    return xa_be_wasm_fill64_rec(ns);
  } else if (al_is_str(nm) &&
    (al_len(nm) >= int64_t{6}) &&
    (al_string_eq_at(nm, int64_t{0}, "rt_r4_") || al_string_eq_at(nm, int64_t{0}, "rt_r5_")) &&
    (!al_truthy(xa_be_wasm_media_leaf_known_p(nm)))) {
    throw std::runtime_error(al_str(al_cat("xa-be-wasm-media-leaf-rec: unknown wasm media leaf ", nm)));
  } else if (al_truthy(ns)) {
    return nullptr;
  } else if (al_equal(nm, "rt_r4_byte_op_hw")) {
    return xa_r4w_byte_op_rec();
  } else if (al_equal(nm, "rt_r4_swizzle4_hw")) {
    return xa_r4w_swizzle4_rec();
  } else if (al_equal(nm, "rt_r4_deinterleave_hw")) {
    return xa_r4w_deinterleave_rec();
  } else if (al_equal(nm, "rt_r4_interleave_hw")) {
    return xa_r4w_interleave_rec();
  } else if (al_equal(nm, "rt_r4_macc_u8_hw")) {
    return xa_r4w_macc_u8_rec();
  } else if (al_equal(nm, "rt_r4_resample_h_hw")) {
    return xa_r4w_resample_h_rec();
  } else if (al_equal(nm, "rt_r4_resample_v16_hw")) {
    return xa_r4w_resample_v16_rec();
  } else {
    return xa_be_wasm_r5_media_leaf_rec(nm);
  }
}

/// AIR fixture (part A) with negative diamond/bounds/strbuf/veclen counterexamples that MUST NOT outline.
// local
[[nodiscard]] AlVal xa_be_wasm_diet_neg_fixture_a() {
  return sexp(
    al_sym("air-module"),
    al_sym("wasmdietnega"),
    sexp(
      al_sym("func"),
      al_sym("neg_stricter_bounds"),
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("attrs"),
        sexp(
          al_sym("effects"),
          al_sym("read"),
          al_sym("write"),
          al_sym("alloc"),
          al_sym("move"),
          al_sym("hp"),
          al_sym("trap"),
          al_sym("div"),
          al_sym("noreturn")
        ),
        sexp(al_sym("caps"))
      ),
      sexp(
        al_sym("block"),
        al_sym("entry"),
        sexp(sexp(al_sym("v"), al_sym("val"))),
        sexp(
          al_sym("="),
          sexp(al_sym("c1"), al_sym("val")),
          sexp(al_sym("h.const"), sexp(al_sym("i"), int64_t{1}))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("w"), al_sym("i64")),
          sexp(al_sym("l.val.bits"), al_sym("v"))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("tg"), al_sym("i64")),
          sexp(al_sym("l.and"), al_sym("w"), sexp(al_sym("i"), int64_t{7}))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("is5"), al_sym("b1")),
          sexp(al_sym("l.eq"), al_sym("tg"), sexp(al_sym("i"), int64_t{5}))
        ),
        sexp(al_sym("br"), al_sym("is5"), al_sym("bsub"), al_sym("bc"))
      ),
      sexp(
        al_sym("block"),
        al_sym("bsub"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("h"), al_sym("i64")),
          sexp(
            al_sym("l.load"),
            sexp(al_sym("type"), al_sym("i64")),
            al_sym("v"),
            sexp(al_sym("i"), int64_t{-5})
          )
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("s"), al_sym("i64")),
          sexp(al_sym("l.and"), al_sym("h"), sexp(al_sym("i"), int64_t{248}))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("i104"), al_sym("b1")),
          sexp(al_sym("l.eq"), al_sym("s"), sexp(al_sym("i"), int64_t{104}))
        ),
        sexp(al_sym("br"), al_sym("i104"), al_sym("bt"), al_sym("bc"))
      ),
      sexp(
        al_sym("block"),
        al_sym("bt"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("ln"), al_sym("i64")),
          sexp(
            al_sym("l.load"),
            sexp(al_sym("type"), al_sym("i64")),
            al_sym("v"),
            sexp(al_sym("i"), int64_t{3})
          )
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("ok"), al_sym("b1")),
          sexp(al_sym("l.ult"), sexp(al_sym("i"), int64_t{2}), al_sym("ln"))
        ),
        sexp(al_sym("br"), al_sym("ok"), al_sym("bld"), al_sym("btr"))
      ),
      sexp(
        al_sym("block"),
        al_sym("bld"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("r"), al_sym("val")),
          sexp(
            al_sym("l.load"),
            sexp(al_sym("type"), al_sym("val")),
            al_sym("v"),
            sexp(al_sym("i"), int64_t{19})
          )
        ),
        sexp(al_sym("jump"), al_sym("bj"), al_sym("r"))
      ),
      sexp(
        al_sym("block"),
        al_sym("btr"),
        nullptr,
        sexp(al_sym("trap"), sexp(al_sym("sym"), al_sym("bounds")))
      ),
      sexp(
        al_sym("block"),
        al_sym("bc"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("r2"), al_sym("val")),
          sexp(
            al_sym("call.rt"),
            sexp(al_sym("sym"), al_sym("rt_b_vec_ref")),
            al_sym("v"),
            al_sym("c1")
          )
        ),
        sexp(al_sym("jump"), al_sym("bj"), al_sym("r2"))
      ),
      sexp(
        al_sym("block"),
        al_sym("bj"),
        sexp(sexp(al_sym("res"), al_sym("val"))),
        sexp(al_sym("ret"), al_sym("res"))
      )
    ),
    sexp(
      al_sym("func"),
      al_sym("neg_k1_unrel"),
      sexp(sexp(al_sym("v"), al_sym("val")), sexp(al_sym("p"), al_sym("b1"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("attrs"),
        sexp(
          al_sym("effects"),
          al_sym("read"),
          al_sym("write"),
          al_sym("alloc"),
          al_sym("move"),
          al_sym("hp"),
          al_sym("trap"),
          al_sym("div"),
          al_sym("noreturn")
        ),
        sexp(al_sym("caps"))
      ),
      sexp(
        al_sym("block"),
        al_sym("entry"),
        sexp(sexp(al_sym("v"), al_sym("val")), sexp(al_sym("p"), al_sym("b1"))),
        sexp(
          al_sym("="),
          sexp(al_sym("c1"), al_sym("val")),
          sexp(al_sym("h.const"), sexp(al_sym("i"), int64_t{1}))
        ),
        sexp(al_sym("br"), al_sym("p"), al_sym("bld"), al_sym("bc"))
      ),
      sexp(
        al_sym("block"),
        al_sym("bld"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("r"), al_sym("val")),
          sexp(
            al_sym("l.load"),
            sexp(al_sym("type"), al_sym("val")),
            al_sym("v"),
            sexp(al_sym("i"), int64_t{19})
          )
        ),
        sexp(al_sym("jump"), al_sym("bj"), al_sym("r"))
      ),
      sexp(
        al_sym("block"),
        al_sym("bc"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("r2"), al_sym("val")),
          sexp(
            al_sym("call.rt"),
            sexp(al_sym("sym"), al_sym("rt_b_vec_ref")),
            al_sym("v"),
            al_sym("c1")
          )
        ),
        sexp(al_sym("jump"), al_sym("bj"), al_sym("r2"))
      ),
      sexp(
        al_sym("block"),
        al_sym("bj"),
        sexp(sexp(al_sym("res"), al_sym("val"))),
        sexp(al_sym("ret"), al_sym("res"))
      )
    ),
    sexp(
      al_sym("func"),
      al_sym("neg_veclen_2arg"),
      sexp(sexp(al_sym("v"), al_sym("val")), sexp(al_sym("ex"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), sexp(al_sym("effects"), al_sym("read")), sexp(al_sym("caps"))),
      sexp(
        al_sym("block"),
        al_sym("entry"),
        sexp(sexp(al_sym("v"), al_sym("val")), sexp(al_sym("ex"), al_sym("i64"))),
        sexp(
          al_sym("="),
          sexp(al_sym("h"), al_sym("i64")),
          sexp(
            al_sym("l.load"),
            sexp(al_sym("type"), al_sym("i64")),
            al_sym("v"),
            sexp(al_sym("i"), int64_t{-5})
          )
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("s"), al_sym("i64")),
          sexp(al_sym("l.and"), al_sym("h"), sexp(al_sym("i"), int64_t{248}))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("i104"), al_sym("b1")),
          sexp(al_sym("l.eq"), al_sym("s"), sexp(al_sym("i"), int64_t{104}))
        ),
        sexp(al_sym("br"), al_sym("i104"), al_sym("b104"), al_sym("braw"))
      ),
      sexp(
        al_sym("block"),
        al_sym("b104"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("d0"), al_sym("i64")),
          sexp(
            al_sym("l.load"),
            sexp(al_sym("type"), al_sym("i64")),
            al_sym("v"),
            sexp(al_sym("i"), int64_t{3})
          )
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("d1"), al_sym("i64")),
          sexp(al_sym("l.shl"), al_sym("d0"), sexp(al_sym("i"), int64_t{3}))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("d2"), al_sym("val")),
          sexp(al_sym("l.fix.word"), al_sym("d1"))
        ),
        sexp(al_sym("jump"), al_sym("bj"), al_sym("d2"), al_sym("ex"))
      ),
      sexp(
        al_sym("block"),
        al_sym("braw"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("e0"), al_sym("i64")),
          sexp(al_sym("l.shr"), al_sym("h"), sexp(al_sym("i"), int64_t{8}))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("e1"), al_sym("i64")),
          sexp(al_sym("l.sub"), al_sym("e0"), sexp(al_sym("i"), int64_t{8}))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("e2"), al_sym("val")),
          sexp(al_sym("l.fix.word"), al_sym("e1"))
        ),
        sexp(al_sym("jump"), al_sym("bj"), al_sym("e2"), al_sym("ex"))
      ),
      sexp(
        al_sym("block"),
        al_sym("bj"),
        sexp(sexp(al_sym("res"), al_sym("val")), sexp(al_sym("y"), al_sym("i64"))),
        sexp(al_sym("ret"), al_sym("res"))
      )
    ),
    sexp(
      al_sym("func"),
      al_sym("neg_sb_extra"),
      sexp(sexp(al_sym("sb"), al_sym("val")), sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("attrs"),
        sexp(
          al_sym("effects"),
          al_sym("read"),
          al_sym("write"),
          al_sym("alloc"),
          al_sym("move"),
          al_sym("hp"),
          al_sym("trap"),
          al_sym("div"),
          al_sym("noreturn")
        ),
        sexp(al_sym("caps"))
      ),
      sexp(
        al_sym("block"),
        al_sym("entry"),
        sexp(sexp(al_sym("sb"), al_sym("val")), sexp(al_sym("x"), al_sym("val"))),
        sexp(
          al_sym("="),
          sexp(al_sym("s0"), al_sym("i64")),
          sexp(
            al_sym("l.tc.load"),
            sexp(al_sym("type"), al_sym("i64")),
            sexp(al_sym("sym"), al_sym("sandbox"))
          )
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("c0"), al_sym("b1")),
          sexp(al_sym("l.ne"), al_sym("s0"), sexp(al_sym("i"), int64_t{2}))
        ),
        sexp(al_sym("br"), al_sym("c0"), al_sym("bw"), al_sym("bc"))
      ),
      sexp(
        al_sym("block"),
        al_sym("bw"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("vw"), al_sym("i64")),
          sexp(al_sym("l.val.bits"), al_sym("sb"))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("ob"), al_sym("i64")),
          sexp(al_sym("l.sub"), al_sym("vw"), sexp(al_sym("i"), int64_t{5}))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("ow"), al_sym("i64")),
          sexp(
            al_sym("call.rt"),
            sexp(al_sym("sym"), al_sym("rt_w1d_vec_writable")),
            al_sym("ob")
          )
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("cw"), al_sym("b1")),
          sexp(al_sym("l.ne"), al_sym("ow"), sexp(al_sym("i"), int64_t{0}))
        ),
        sexp(al_sym("br"), al_sym("cw"), al_sym("bcap"), al_sym("bc"))
      ),
      sexp(
        al_sym("block"),
        al_sym("bcap"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("nr"), al_sym("i64")),
          sexp(
            al_sym("l.load"),
            sexp(al_sym("type"), al_sym("i64")),
            al_sym("sb"),
            sexp(al_sym("i"), int64_t{3})
          )
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("cp"), al_sym("i64")),
          sexp(
            al_sym("l.load"),
            sexp(al_sym("type"), al_sym("i64")),
            al_sym("sb"),
            sexp(al_sym("i"), int64_t{11})
          )
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("cc"), al_sym("b1")),
          sexp(al_sym("l.ult"), al_sym("nr"), al_sym("cp"))
        ),
        sexp(al_sym("br"), al_sym("cc"), al_sym("bst"), al_sym("bc"))
      ),
      sexp(
        al_sym("block"),
        al_sym("bst"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("b8"), al_sym("i8")),
          sexp(
            al_sym("l.trunc"),
            sexp(al_sym("type"), al_sym("i8")),
            sexp(al_sym("i"), int64_t{99})
          )
        ),
        sexp(
          al_sym("l.storex"),
          sexp(al_sym("type"), al_sym("i8")),
          al_sym("sb"),
          al_sym("nr"),
          sexp(al_sym("i"), int64_t{1}),
          sexp(al_sym("i"), int64_t{19}),
          al_sym("b8")
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("n1"), al_sym("i64")),
          sexp(al_sym("l.add"), al_sym("nr"), sexp(al_sym("i"), int64_t{1}))
        ),
        sexp(
          al_sym("l.store"),
          sexp(al_sym("type"), al_sym("i64")),
          al_sym("sb"),
          sexp(al_sym("i"), int64_t{3}),
          al_sym("n1")
        ),
        sexp(al_sym("jump"), al_sym("bj"), al_sym("sb"))
      ),
      sexp(
        al_sym("block"),
        al_sym("bc"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("r"), al_sym("val")),
          sexp(
            al_sym("call.rt"),
            sexp(al_sym("sym"), al_sym("rt_fbip_strbuf_push_byte")),
            al_sym("sb"),
            al_sym("x")
          )
        ),
        sexp(al_sym("jump"), al_sym("bj"), al_sym("r"))
      ),
      sexp(
        al_sym("block"),
        al_sym("bj"),
        sexp(sexp(al_sym("res"), al_sym("val"))),
        sexp(al_sym("ret"), al_sym("res"))
      )
    ),
    sexp(
      al_sym("func"),
      al_sym("neg_sb_nonpwf"),
      sexp(sexp(al_sym("sb"), al_sym("val")), sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("attrs"),
        sexp(
          al_sym("effects"),
          al_sym("read"),
          al_sym("write"),
          al_sym("alloc"),
          al_sym("move"),
          al_sym("hp"),
          al_sym("trap"),
          al_sym("div"),
          al_sym("noreturn")
        ),
        sexp(al_sym("caps"))
      ),
      sexp(
        al_sym("block"),
        al_sym("entry"),
        sexp(sexp(al_sym("sb"), al_sym("val")), sexp(al_sym("x"), al_sym("val"))),
        sexp(
          al_sym("="),
          sexp(al_sym("s0"), al_sym("i64")),
          sexp(
            al_sym("l.tc.load"),
            sexp(al_sym("type"), al_sym("i64")),
            sexp(al_sym("sym"), al_sym("sandbox"))
          )
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("c0"), al_sym("b1")),
          sexp(al_sym("l.ne"), al_sym("s0"), sexp(al_sym("i"), int64_t{2}))
        ),
        sexp(al_sym("br"), al_sym("c0"), al_sym("bw"), al_sym("bc"))
      ),
      sexp(
        al_sym("block"),
        al_sym("bw"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("vw"), al_sym("i64")),
          sexp(al_sym("l.val.bits"), al_sym("sb"))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("ob"), al_sym("i64")),
          sexp(al_sym("l.sub"), al_sym("vw"), sexp(al_sym("i"), int64_t{5}))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("ow"), al_sym("i64")),
          sexp(
            al_sym("call.rt"),
            sexp(al_sym("sym"), al_sym("rt_w1d_vec_writable")),
            al_sym("ob")
          )
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("cw"), al_sym("b1")),
          sexp(al_sym("l.ne"), al_sym("ow"), sexp(al_sym("i"), int64_t{0}))
        ),
        sexp(al_sym("br"), al_sym("cw"), al_sym("bcap"), al_sym("bc"))
      ),
      sexp(
        al_sym("block"),
        al_sym("bcap"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("nr"), al_sym("i64")),
          sexp(
            al_sym("l.load"),
            sexp(al_sym("type"), al_sym("i64")),
            al_sym("sb"),
            sexp(al_sym("i"), int64_t{3})
          )
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("cp"), al_sym("i64")),
          sexp(
            al_sym("l.load"),
            sexp(al_sym("type"), al_sym("i64")),
            al_sym("sb"),
            sexp(al_sym("i"), int64_t{11})
          )
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("cc"), al_sym("b1")),
          sexp(al_sym("l.ult"), al_sym("nr"), al_sym("cp"))
        ),
        sexp(al_sym("br"), al_sym("cc"), al_sym("bst"), al_sym("bc"))
      ),
      sexp(
        al_sym("block"),
        al_sym("bst"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("xw"), al_sym("i64")),
          sexp(al_sym("l.val.bits"), al_sym("x"))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("rv"), al_sym("i64")),
          sexp(al_sym("l.sar"), al_sym("xw"), sexp(al_sym("i"), int64_t{3}))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("b8"), al_sym("i8")),
          sexp(al_sym("l.trunc"), sexp(al_sym("type"), al_sym("i8")), al_sym("rv"))
        ),
        sexp(
          al_sym("l.storex"),
          sexp(al_sym("type"), al_sym("i8")),
          al_sym("sb"),
          al_sym("nr"),
          sexp(al_sym("i"), int64_t{1}),
          sexp(al_sym("i"), int64_t{19}),
          al_sym("b8")
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("n1"), al_sym("i64")),
          sexp(al_sym("l.add"), al_sym("nr"), sexp(al_sym("i"), int64_t{1}))
        ),
        sexp(
          al_sym("l.store"),
          sexp(al_sym("type"), al_sym("i64")),
          al_sym("sb"),
          sexp(al_sym("i"), int64_t{3}),
          al_sym("n1")
        ),
        sexp(al_sym("jump"), al_sym("bj"), al_sym("sb"), sexp(al_sym("i"), int64_t{42}))
      ),
      sexp(
        al_sym("block"),
        al_sym("bc"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("r"), al_sym("val")),
          sexp(
            al_sym("call.rt"),
            sexp(al_sym("sym"), al_sym("rt_fbip_strbuf_push_byte")),
            al_sym("sb"),
            al_sym("x")
          )
        ),
        sexp(al_sym("jump"), al_sym("bj"), al_sym("r"), sexp(al_sym("i"), int64_t{0}))
      ),
      sexp(
        al_sym("block"),
        al_sym("bj"),
        sexp(sexp(al_sym("res"), al_sym("val")), sexp(al_sym("liveflag"), al_sym("i64"))),
        sexp(al_sym("ret"), al_sym("res"))
      )
    ),
    sexp(
      al_sym("func"),
      al_sym("neg_veclen_shared_braw"),
      sexp(sexp(al_sym("v"), al_sym("val")), sexp(al_sym("p"), al_sym("b1"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("attrs"),
        sexp(al_sym("effects"), al_sym("read"), al_sym("div")),
        sexp(al_sym("caps"))
      ),
      sexp(
        al_sym("block"),
        al_sym("entry"),
        sexp(sexp(al_sym("v"), al_sym("val")), sexp(al_sym("p"), al_sym("b1"))),
        sexp(
          al_sym("="),
          sexp(al_sym("h"), al_sym("i64")),
          sexp(
            al_sym("l.load"),
            sexp(al_sym("type"), al_sym("i64")),
            al_sym("v"),
            sexp(al_sym("i"), int64_t{-5})
          )
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("s"), al_sym("i64")),
          sexp(al_sym("l.and"), al_sym("h"), sexp(al_sym("i"), int64_t{248}))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("i104"), al_sym("b1")),
          sexp(al_sym("l.eq"), al_sym("s"), sexp(al_sym("i"), int64_t{104}))
        ),
        sexp(al_sym("br"), al_sym("i104"), al_sym("b104"), al_sym("braw"))
      ),
      sexp(
        al_sym("block"),
        al_sym("b104"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("d0"), al_sym("i64")),
          sexp(
            al_sym("l.load"),
            sexp(al_sym("type"), al_sym("i64")),
            al_sym("v"),
            sexp(al_sym("i"), int64_t{3})
          )
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("d1"), al_sym("i64")),
          sexp(al_sym("l.shl"), al_sym("d0"), sexp(al_sym("i"), int64_t{3}))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("d2"), al_sym("val")),
          sexp(al_sym("l.fix.word"), al_sym("d1"))
        ),
        sexp(al_sym("jump"), al_sym("bj"), al_sym("d2"))
      ),
      sexp(
        al_sym("block"),
        al_sym("braw"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("e0"), al_sym("i64")),
          sexp(al_sym("l.shr"), al_sym("h"), sexp(al_sym("i"), int64_t{8}))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("e1"), al_sym("i64")),
          sexp(al_sym("l.sub"), al_sym("e0"), sexp(al_sym("i"), int64_t{8}))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("e2"), al_sym("val")),
          sexp(al_sym("l.fix.word"), al_sym("e1"))
        ),
        sexp(al_sym("jump"), al_sym("bj"), al_sym("e2"))
      ),
      sexp(
        al_sym("block"),
        al_sym("bj"),
        sexp(sexp(al_sym("res"), al_sym("val"))),
        sexp(al_sym("br"), al_sym("p"), al_sym("bret"), al_sym("braw"))
      ),
      sexp(al_sym("block"), al_sym("bret"), nullptr, sexp(al_sym("ret"), al_sym("res")))
    )
  );
}

/// AIR fixture (part B) with negative match2/ADT/const-ret counterexamples and valid positive patterns.
// local
[[nodiscard]] AlVal xa_be_wasm_diet_neg_fixture_b() {
  return sexp(
    al_sym("air-module"),
    al_sym("wasmdietnegb"),
    sexp(al_sym("data"), al_sym("str_rt"), al_sym("string"), "Runtime type error"),
    sexp(al_sym("data"), al_sym("str_ma"), al_sym("string"), "corrupted ADT arity"),
    sexp(al_sym("data"), al_sym("str_mf"), al_sym("string"), "Match failure"),
    sexp(
      al_sym("func"),
      al_sym("neg_match2_esc"),
      sexp(sexp(al_sym("v"), al_sym("val")), sexp(al_sym("vl"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("attrs"),
        sexp(
          al_sym("effects"),
          al_sym("read"),
          al_sym("write"),
          al_sym("alloc"),
          al_sym("move"),
          al_sym("hp"),
          al_sym("trap"),
          al_sym("div"),
          al_sym("noreturn")
        ),
        sexp(al_sym("caps"))
      ),
      sexp(
        al_sym("block"),
        al_sym("entry"),
        sexp(sexp(al_sym("v"), al_sym("val")), sexp(al_sym("vl"), al_sym("val"))),
        sexp(
          al_sym("="),
          sexp(al_sym("lb"), al_sym("i64")),
          sexp(al_sym("l.val.bits"), al_sym("vl"))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("c0"), al_sym("b1")),
          sexp(al_sym("l.ge"), al_sym("lb"), sexp(al_sym("i"), int64_t{8}))
        ),
        sexp(al_sym("br"), al_sym("c0"), al_sym("brt"), al_sym("bmf"))
      ),
      sexp(
        al_sym("block"),
        al_sym("brt"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("r"), al_sym("val")),
          sexp(al_sym("call.rt"), sexp(al_sym("sym"), al_sym("rt_wasm_vref0")), al_sym("v"))
        ),
        sexp(al_sym("jump"), al_sym("bt"), al_sym("r"))
      ),
      sexp(
        al_sym("block"),
        al_sym("bt"),
        sexp(sexp(al_sym("tp"), al_sym("val"))),
        sexp(
          al_sym("="),
          sexp(al_sym("eb"), al_sym("i64")),
          sexp(al_sym("l.val.bits"), al_sym("tp"))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("ce0"), al_sym("b1")),
          sexp(al_sym("l.eq"), al_sym("eb"), sexp(al_sym("i"), int64_t{80}))
        ),
        sexp(al_sym("br"), al_sym("ce0"), al_sym("ch0"), al_sym("cx1"))
      ),
      sexp(
        al_sym("block"),
        al_sym("ch0"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("ci0"), al_sym("b1")),
          sexp(al_sym("l.eq"), al_sym("lb"), sexp(al_sym("i"), int64_t{16}))
        ),
        sexp(al_sym("br"), al_sym("ci0"), al_sym("a0"), al_sym("bma"))
      ),
      sexp(
        al_sym("block"),
        al_sym("cx1"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("xi1"), al_sym("b1")),
          sexp(al_sym("l.eq"), al_sym("eb"), sexp(al_sym("i"), int64_t{88}))
        ),
        sexp(al_sym("br"), al_sym("xi1"), al_sym("ch1"), al_sym("bmf"))
      ),
      sexp(
        al_sym("block"),
        al_sym("ch1"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("ci1"), al_sym("b1")),
          sexp(al_sym("l.eq"), al_sym("lb"), sexp(al_sym("i"), int64_t{16}))
        ),
        sexp(al_sym("br"), al_sym("ci1"), al_sym("a1"), al_sym("bma"))
      ),
      sexp(al_sym("block"), al_sym("a0"), nullptr, sexp(al_sym("ret"), al_sym("tp"))),
      sexp(al_sym("block"), al_sym("a1"), nullptr, sexp(al_sym("ret"), al_sym("v"))),
      sexp(
        al_sym("block"),
        al_sym("bma"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("em"), al_sym("val")),
          sexp(al_sym("h.const"), sexp(al_sym("data"), al_sym("str_ma")))
        ),
        sexp(al_sym("trap"), sexp(al_sym("sym"), al_sym("user")), al_sym("em"))
      ),
      sexp(
        al_sym("block"),
        al_sym("bmf"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("ef"), al_sym("val")),
          sexp(al_sym("h.const"), sexp(al_sym("data"), al_sym("str_mf")))
        ),
        sexp(al_sym("trap"), sexp(al_sym("sym"), al_sym("user")), al_sym("ef"))
      )
    ),
    sexp(
      al_sym("func"),
      al_sym("neg_adt_inv"),
      sexp(sexp(al_sym("a"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("attrs"),
        sexp(
          al_sym("effects"),
          al_sym("read"),
          al_sym("write"),
          al_sym("alloc"),
          al_sym("move"),
          al_sym("hp"),
          al_sym("trap"),
          al_sym("div"),
          al_sym("noreturn")
        ),
        sexp(al_sym("caps"))
      ),
      sexp(
        al_sym("block"),
        al_sym("entry"),
        sexp(sexp(al_sym("a"), al_sym("val"))),
        sexp(
          al_sym("="),
          sexp(al_sym("l0"), al_sym("i64")),
          sexp(al_sym("l.val.bits"), al_sym("a"))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("l1"), al_sym("i64")),
          sexp(al_sym("l.and"), al_sym("l0"), sexp(al_sym("i"), int64_t{7}))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("l2"), al_sym("b1")),
          sexp(al_sym("l.eq"), al_sym("l1"), sexp(al_sym("i"), int64_t{5}))
        ),
        sexp(al_sym("br"), al_sym("l2"), al_sym("lb0"), al_sym("els1"))
      ),
      sexp(
        al_sym("block"),
        al_sym("lb0"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("l3"), al_sym("i64")),
          sexp(
            al_sym("l.load"),
            sexp(al_sym("type"), al_sym("i64")),
            al_sym("a"),
            sexp(al_sym("i"), int64_t{-5})
          )
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("l4"), al_sym("i64")),
          sexp(al_sym("l.and"), al_sym("l3"), sexp(al_sym("i"), int64_t{248}))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("l5"), al_sym("b1")),
          sexp(al_sym("l.eq"), al_sym("l4"), sexp(al_sym("i"), int64_t{104}))
        ),
        sexp(al_sym("br"), al_sym("l5"), al_sym("and2"), al_sym("els1"))
      ),
      sexp(
        al_sym("block"),
        al_sym("and2"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("l8"), al_sym("i64")),
          sexp(
            al_sym("l.load"),
            sexp(al_sym("type"), al_sym("i64")),
            al_sym("a"),
            sexp(al_sym("i"), int64_t{3})
          )
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("c8"), al_sym("b1")),
          sexp(al_sym("l.ge"), al_sym("l8"), sexp(al_sym("i"), int64_t{1}))
        ),
        sexp(al_sym("br"), al_sym("c8"), al_sym("and4"), al_sym("els1"))
      ),
      sexp(
        al_sym("block"),
        al_sym("and4"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("v10"), al_sym("val")),
          sexp(
            al_sym("l.load"),
            sexp(al_sym("type"), al_sym("val")),
            al_sym("a"),
            sexp(al_sym("i"), int64_t{11})
          )
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("l11"), al_sym("i64")),
          sexp(al_sym("l.val.bits"), al_sym("v10"))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("l12"), al_sym("i64")),
          sexp(al_sym("l.and"), al_sym("l11"), sexp(al_sym("i"), int64_t{7}))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("c11"), al_sym("b1")),
          sexp(al_sym("l.eq"), al_sym("l12"), sexp(al_sym("i"), int64_t{0}))
        ),
        sexp(al_sym("br"), al_sym("c11"), al_sym("and6"), al_sym("lb3"))
      ),
      sexp(
        al_sym("block"),
        al_sym("and6"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("c14"), al_sym("b1")),
          sexp(al_sym("l.ge"), al_sym("l11"), sexp(al_sym("i"), int64_t{80}))
        ),
        sexp(al_sym("br"), al_sym("c14"), al_sym("and7"), sexp(al_sym("lb4"), al_sym("c11")))
      ),
      sexp(
        al_sym("block"),
        al_sym("and7"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("c16"), al_sym("b1")),
          sexp(al_sym("l.lt"), al_sym("l11"), sexp(al_sym("i"), int64_t{96}))
        ),
        sexp(al_sym("br"), al_sym("c16"), al_sym("ok"), sexp(al_sym("lb4"), al_sym("c11")))
      ),
      sexp(
        al_sym("block"),
        al_sym("lb3"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("l18"), al_sym("b1")),
          sexp(al_sym("l.eq"), al_sym("l12"), sexp(al_sym("i"), int64_t{6}))
        ),
        sexp(al_sym("br"), al_sym("l18"), al_sym("and8"), al_sym("els1"))
      ),
      sexp(
        al_sym("block"),
        al_sym("lb4"),
        sexp(sexp(al_sym("l19"), al_sym("b1"))),
        sexp(al_sym("br"), al_sym("l19"), al_sym("and8"), al_sym("els1"))
      ),
      sexp(
        al_sym("block"),
        al_sym("and8"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("v19"), al_sym("val")),
          sexp(al_sym("h.const"), sexp(al_sym("i"), int64_t{10}))
        ),
        sexp(al_sym("br"), al_sym("c11"), al_sym("lb5"), al_sym("lb6"))
      ),
      sexp(
        al_sym("block"),
        al_sym("lb5"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("l26"), al_sym("b1")),
          sexp(al_sym("l.ge"), al_sym("l11"), sexp(al_sym("i"), int64_t{80}))
        ),
        sexp(al_sym("br"), al_sym("l26"), al_sym("and9"), al_sym("els1"))
      ),
      sexp(
        al_sym("block"),
        al_sym("lb6"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("l27"), al_sym("val")),
          sexp(
            al_sym("call.rt"),
            sexp(al_sym("sym"), al_sym("rt_b_ge")),
            al_sym("v10"),
            al_sym("v19")
          )
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("l28"), al_sym("i64")),
          sexp(al_sym("l.val.bits"), al_sym("l27"))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("l29"), al_sym("b1")),
          sexp(al_sym("l.ne"), al_sym("l28"), sexp(al_sym("i"), int64_t{7}))
        ),
        sexp(al_sym("br"), al_sym("l29"), al_sym("and9"), al_sym("els1"))
      ),
      sexp(
        al_sym("block"),
        al_sym("and9"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("v21"), al_sym("val")),
          sexp(al_sym("h.const"), sexp(al_sym("i"), int64_t{12}))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("l30"), al_sym("i64")),
          sexp(al_sym("l.val.bits"), al_sym("v10"))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("l31"), al_sym("i64")),
          sexp(al_sym("l.and"), al_sym("l30"), sexp(al_sym("i"), int64_t{7}))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("l32"), al_sym("b1")),
          sexp(al_sym("l.eq"), al_sym("l31"), sexp(al_sym("i"), int64_t{0}))
        ),
        sexp(al_sym("br"), al_sym("l32"), al_sym("lb8"), al_sym("lb9"))
      ),
      sexp(
        al_sym("block"),
        al_sym("lb8"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("l33"), al_sym("b1")),
          sexp(al_sym("l.lt"), al_sym("l30"), sexp(al_sym("i"), int64_t{96}))
        ),
        sexp(al_sym("br"), al_sym("l33"), al_sym("ok"), al_sym("els1"))
      ),
      sexp(
        al_sym("block"),
        al_sym("lb9"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("l34"), al_sym("val")),
          sexp(
            al_sym("call.rt"),
            sexp(al_sym("sym"), al_sym("rt_b_lt")),
            al_sym("v10"),
            al_sym("v21")
          )
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("l35"), al_sym("i64")),
          sexp(al_sym("l.val.bits"), al_sym("l34"))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("l36"), al_sym("b1")),
          sexp(al_sym("l.eq"), al_sym("l35"), sexp(al_sym("i"), int64_t{7}))
        ),
        sexp(al_sym("br"), al_sym("l36"), al_sym("ok"), al_sym("els1"))
      ),
      sexp(al_sym("block"), al_sym("ok"), nullptr, sexp(al_sym("ret"), al_sym("a"))),
      sexp(
        al_sym("block"),
        al_sym("els1"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("er"), al_sym("val")),
          sexp(al_sym("h.const"), sexp(al_sym("data"), al_sym("str_rt")))
        ),
        sexp(al_sym("trap"), sexp(al_sym("sym"), al_sym("user")), al_sym("er"))
      )
    ),
    sexp(
      al_sym("func"),
      al_sym("neg_constret_coll"),
      sexp(sexp(al_sym("p"), al_sym("b1"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("attrs"),
        sexp(
          al_sym("effects"),
          al_sym("read"),
          al_sym("write"),
          al_sym("alloc"),
          al_sym("move"),
          al_sym("hp"),
          al_sym("trap"),
          al_sym("div"),
          al_sym("noreturn")
        ),
        sexp(al_sym("caps"))
      ),
      sexp(
        al_sym("block"),
        al_sym("entry"),
        sexp(sexp(al_sym("p"), al_sym("b1"))),
        sexp(al_sym("br"), al_sym("p"), al_sym("b0"), al_sym("b1"))
      ),
      sexp(
        al_sym("block"),
        al_sym("b0"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("x0"), al_sym("val")),
          sexp(al_sym("h.const"), sexp(al_sym("sym"), al_sym("a,s:b")))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("x1"), al_sym("val")),
          sexp(al_sym("h.const"), sexp(al_sym("sym"), al_sym("c")))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("r0"), al_sym("val")),
          sexp(
            al_sym("call.rt"),
            sexp(al_sym("sym"), al_sym("rt_alloc_vec2_wasm")),
            al_sym("x0"),
            al_sym("x1")
          )
        ),
        sexp(al_sym("ret"), al_sym("r0"))
      ),
      sexp(
        al_sym("block"),
        al_sym("b1"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("y0"), al_sym("val")),
          sexp(al_sym("h.const"), sexp(al_sym("sym"), al_sym("a")))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("y1"), al_sym("val")),
          sexp(al_sym("h.const"), sexp(al_sym("sym"), al_sym("b,s:c")))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("r1"), al_sym("val")),
          sexp(
            al_sym("call.rt"),
            sexp(al_sym("sym"), al_sym("rt_alloc_vec2_wasm")),
            al_sym("y0"),
            al_sym("y1")
          )
        ),
        sexp(al_sym("ret"), al_sym("r1"))
      )
    ),
    sexp(
      al_sym("func"),
      al_sym("pos_constret_same"),
      sexp(sexp(al_sym("p"), al_sym("b1"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), sexp(al_sym("effects")), sexp(al_sym("caps"))),
      sexp(
        al_sym("block"),
        al_sym("entry"),
        sexp(sexp(al_sym("p"), al_sym("b1"))),
        sexp(al_sym("br"), al_sym("p"), al_sym("b0"), al_sym("b1"))
      ),
      sexp(
        al_sym("block"),
        al_sym("b0"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("x0"), al_sym("val")),
          sexp(al_sym("h.const"), sexp(al_sym("i"), int64_t{7}))
        ),
        sexp(al_sym("ret"), al_sym("x0"))
      ),
      sexp(
        al_sym("block"),
        al_sym("b1"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("x1"), al_sym("val")),
          sexp(al_sym("h.const"), sexp(al_sym("i"), int64_t{7}))
        ),
        sexp(al_sym("ret"), al_sym("x1"))
      )
    ),
    sexp(
      al_sym("func"),
      al_sym("pos_match2_ok"),
      sexp(sexp(al_sym("v"), al_sym("val")), sexp(al_sym("vl"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("attrs"),
        sexp(
          al_sym("effects"),
          al_sym("read"),
          al_sym("write"),
          al_sym("alloc"),
          al_sym("move"),
          al_sym("hp"),
          al_sym("trap"),
          al_sym("div"),
          al_sym("noreturn")
        ),
        sexp(al_sym("caps"))
      ),
      sexp(
        al_sym("block"),
        al_sym("entry"),
        sexp(sexp(al_sym("v"), al_sym("val")), sexp(al_sym("vl"), al_sym("val"))),
        sexp(
          al_sym("="),
          sexp(al_sym("lb"), al_sym("i64")),
          sexp(al_sym("l.val.bits"), al_sym("vl"))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("c0"), al_sym("b1")),
          sexp(al_sym("l.ge"), al_sym("lb"), sexp(al_sym("i"), int64_t{8}))
        ),
        sexp(al_sym("br"), al_sym("c0"), al_sym("brt"), al_sym("bmf"))
      ),
      sexp(
        al_sym("block"),
        al_sym("brt"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("r"), al_sym("val")),
          sexp(al_sym("call.rt"), sexp(al_sym("sym"), al_sym("rt_wasm_vref0")), al_sym("v"))
        ),
        sexp(al_sym("jump"), al_sym("bt"), al_sym("r"))
      ),
      sexp(
        al_sym("block"),
        al_sym("bt"),
        sexp(sexp(al_sym("tp"), al_sym("val"))),
        sexp(
          al_sym("="),
          sexp(al_sym("eb"), al_sym("i64")),
          sexp(al_sym("l.val.bits"), al_sym("tp"))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("ce0"), al_sym("b1")),
          sexp(al_sym("l.eq"), al_sym("eb"), sexp(al_sym("i"), int64_t{80}))
        ),
        sexp(al_sym("br"), al_sym("ce0"), al_sym("ch0"), al_sym("cx1"))
      ),
      sexp(
        al_sym("block"),
        al_sym("ch0"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("ci0"), al_sym("b1")),
          sexp(al_sym("l.eq"), al_sym("lb"), sexp(al_sym("i"), int64_t{16}))
        ),
        sexp(al_sym("br"), al_sym("ci0"), al_sym("a0"), al_sym("bma"))
      ),
      sexp(
        al_sym("block"),
        al_sym("cx1"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("xi1"), al_sym("b1")),
          sexp(al_sym("l.eq"), al_sym("eb"), sexp(al_sym("i"), int64_t{88}))
        ),
        sexp(al_sym("br"), al_sym("xi1"), al_sym("ch1"), al_sym("bmf"))
      ),
      sexp(
        al_sym("block"),
        al_sym("ch1"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("ci1"), al_sym("b1")),
          sexp(al_sym("l.eq"), al_sym("lb"), sexp(al_sym("i"), int64_t{16}))
        ),
        sexp(al_sym("br"), al_sym("ci1"), al_sym("a1"), al_sym("bma"))
      ),
      sexp(al_sym("block"), al_sym("a0"), nullptr, sexp(al_sym("ret"), al_sym("v"))),
      sexp(al_sym("block"), al_sym("a1"), nullptr, sexp(al_sym("ret"), al_sym("vl"))),
      sexp(
        al_sym("block"),
        al_sym("bma"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("em"), al_sym("val")),
          sexp(al_sym("h.const"), sexp(al_sym("data"), al_sym("str_ma")))
        ),
        sexp(al_sym("trap"), sexp(al_sym("sym"), al_sym("user")), al_sym("em"))
      ),
      sexp(
        al_sym("block"),
        al_sym("bmf"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("ef"), al_sym("val")),
          sexp(al_sym("h.const"), sexp(al_sym("data"), al_sym("str_mf")))
        ),
        sexp(al_sym("trap"), sexp(al_sym("sym"), al_sym("user")), al_sym("ef"))
      )
    ),
    sexp(
      al_sym("func"),
      al_sym("neg_match2_shared_ch0"),
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("vl"), al_sym("val")),
        sexp(al_sym("p"), al_sym("b1"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("attrs"),
        sexp(
          al_sym("effects"),
          al_sym("read"),
          al_sym("write"),
          al_sym("alloc"),
          al_sym("move"),
          al_sym("hp"),
          al_sym("trap"),
          al_sym("div"),
          al_sym("noreturn")
        ),
        sexp(al_sym("caps"))
      ),
      sexp(
        al_sym("block"),
        al_sym("entry"),
        sexp(
          sexp(al_sym("v"), al_sym("val")),
          sexp(al_sym("vl"), al_sym("val")),
          sexp(al_sym("p"), al_sym("b1"))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("lb"), al_sym("i64")),
          sexp(al_sym("l.val.bits"), al_sym("vl"))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("c0"), al_sym("b1")),
          sexp(al_sym("l.ge"), al_sym("lb"), sexp(al_sym("i"), int64_t{8}))
        ),
        sexp(al_sym("br"), al_sym("c0"), al_sym("brt"), al_sym("bmf"))
      ),
      sexp(
        al_sym("block"),
        al_sym("brt"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("r"), al_sym("val")),
          sexp(al_sym("call.rt"), sexp(al_sym("sym"), al_sym("rt_wasm_vref0")), al_sym("v"))
        ),
        sexp(al_sym("jump"), al_sym("bt"), al_sym("r"))
      ),
      sexp(
        al_sym("block"),
        al_sym("bt"),
        sexp(sexp(al_sym("tp"), al_sym("val"))),
        sexp(
          al_sym("="),
          sexp(al_sym("eb"), al_sym("i64")),
          sexp(al_sym("l.val.bits"), al_sym("tp"))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("ce0"), al_sym("b1")),
          sexp(al_sym("l.eq"), al_sym("eb"), sexp(al_sym("i"), int64_t{80}))
        ),
        sexp(al_sym("br"), al_sym("ce0"), al_sym("ch0"), al_sym("cx1"))
      ),
      sexp(
        al_sym("block"),
        al_sym("ch0"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("ci0"), al_sym("b1")),
          sexp(al_sym("l.eq"), al_sym("lb"), sexp(al_sym("i"), int64_t{16}))
        ),
        sexp(al_sym("br"), al_sym("ci0"), al_sym("a0"), al_sym("bma"))
      ),
      sexp(
        al_sym("block"),
        al_sym("cx1"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("xi1"), al_sym("b1")),
          sexp(al_sym("l.eq"), al_sym("eb"), sexp(al_sym("i"), int64_t{88}))
        ),
        sexp(al_sym("br"), al_sym("xi1"), al_sym("ch1"), al_sym("bmf"))
      ),
      sexp(
        al_sym("block"),
        al_sym("ch1"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("ci1"), al_sym("b1")),
          sexp(al_sym("l.eq"), al_sym("lb"), sexp(al_sym("i"), int64_t{16}))
        ),
        sexp(al_sym("br"), al_sym("ci1"), al_sym("a1"), al_sym("bma"))
      ),
      sexp(
        al_sym("block"),
        al_sym("a0"),
        nullptr,
        sexp(al_sym("br"), al_sym("p"), al_sym("a1"), al_sym("ch0"))
      ),
      sexp(al_sym("block"), al_sym("a1"), nullptr, sexp(al_sym("ret"), al_sym("vl"))),
      sexp(
        al_sym("block"),
        al_sym("bma"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("em"), al_sym("val")),
          sexp(al_sym("h.const"), sexp(al_sym("data"), al_sym("str_ma")))
        ),
        sexp(al_sym("trap"), sexp(al_sym("sym"), al_sym("user")), al_sym("em"))
      ),
      sexp(
        al_sym("block"),
        al_sym("bmf"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("ef"), al_sym("val")),
          sexp(al_sym("h.const"), sexp(al_sym("data"), al_sym("str_mf")))
        ),
        sexp(al_sym("trap"), sexp(al_sym("sym"), al_sym("user")), al_sym("ef"))
      )
    ),
    sexp(
      al_sym("func"),
      al_sym("pos_match2_coll"),
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("vl"), al_sym("val")),
        sexp(al_sym("__wm2a_0"), al_sym("val")),
        sexp(al_sym("__wm2f_0"), al_sym("val")),
        sexp(al_sym("__wm2r_0"), al_sym("val")),
        sexp(al_sym("__wm2c_0"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("attrs"),
        sexp(
          al_sym("effects"),
          al_sym("read"),
          al_sym("write"),
          al_sym("alloc"),
          al_sym("move"),
          al_sym("hp"),
          al_sym("trap"),
          al_sym("div"),
          al_sym("noreturn")
        ),
        sexp(al_sym("caps"))
      ),
      sexp(
        al_sym("block"),
        al_sym("entry"),
        sexp(
          sexp(al_sym("v"), al_sym("val")),
          sexp(al_sym("vl"), al_sym("val")),
          sexp(al_sym("__wm2a_0"), al_sym("val")),
          sexp(al_sym("__wm2f_0"), al_sym("val")),
          sexp(al_sym("__wm2r_0"), al_sym("val")),
          sexp(al_sym("__wm2c_0"), al_sym("val"))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("lb"), al_sym("i64")),
          sexp(al_sym("l.val.bits"), al_sym("vl"))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("c0"), al_sym("b1")),
          sexp(al_sym("l.ge"), al_sym("lb"), sexp(al_sym("i"), int64_t{8}))
        ),
        sexp(al_sym("br"), al_sym("c0"), al_sym("brt"), al_sym("bmf"))
      ),
      sexp(
        al_sym("block"),
        al_sym("brt"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("r"), al_sym("val")),
          sexp(al_sym("call.rt"), sexp(al_sym("sym"), al_sym("rt_wasm_vref0")), al_sym("v"))
        ),
        sexp(al_sym("jump"), al_sym("bt"), al_sym("r"))
      ),
      sexp(
        al_sym("block"),
        al_sym("bt"),
        sexp(sexp(al_sym("tp"), al_sym("val"))),
        sexp(
          al_sym("="),
          sexp(al_sym("eb"), al_sym("i64")),
          sexp(al_sym("l.val.bits"), al_sym("tp"))
        ),
        sexp(
          al_sym("="),
          sexp(al_sym("ce0"), al_sym("b1")),
          sexp(al_sym("l.eq"), al_sym("eb"), sexp(al_sym("i"), int64_t{80}))
        ),
        sexp(al_sym("br"), al_sym("ce0"), al_sym("ch0"), al_sym("cx1"))
      ),
      sexp(
        al_sym("block"),
        al_sym("ch0"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("ci0"), al_sym("b1")),
          sexp(al_sym("l.eq"), al_sym("lb"), sexp(al_sym("i"), int64_t{16}))
        ),
        sexp(al_sym("br"), al_sym("ci0"), al_sym("a0"), al_sym("bma"))
      ),
      sexp(
        al_sym("block"),
        al_sym("cx1"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("xi1"), al_sym("b1")),
          sexp(al_sym("l.eq"), al_sym("eb"), sexp(al_sym("i"), int64_t{88}))
        ),
        sexp(al_sym("br"), al_sym("xi1"), al_sym("ch1"), al_sym("bmf"))
      ),
      sexp(
        al_sym("block"),
        al_sym("ch1"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("ci1"), al_sym("b1")),
          sexp(al_sym("l.eq"), al_sym("lb"), sexp(al_sym("i"), int64_t{16}))
        ),
        sexp(al_sym("br"), al_sym("ci1"), al_sym("a1"), al_sym("bma"))
      ),
      sexp(al_sym("block"), al_sym("a0"), nullptr, sexp(al_sym("ret"), al_sym("__wm2a_0"))),
      sexp(al_sym("block"), al_sym("a1"), nullptr, sexp(al_sym("ret"), al_sym("__wm2r_0"))),
      sexp(
        al_sym("block"),
        al_sym("bma"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("em"), al_sym("val")),
          sexp(al_sym("h.const"), sexp(al_sym("data"), al_sym("str_ma")))
        ),
        sexp(al_sym("trap"), sexp(al_sym("sym"), al_sym("user")), al_sym("em"))
      ),
      sexp(
        al_sym("block"),
        al_sym("bmf"),
        nullptr,
        sexp(
          al_sym("="),
          sexp(al_sym("ef"), al_sym("val")),
          sexp(al_sym("h.const"), sexp(al_sym("data"), al_sym("str_mf")))
        ),
        sexp(al_sym("trap"), sexp(al_sym("sym"), al_sym("user")), al_sym("ef"))
      )
    )
  );
}

/// Return true iff AIR function `fn` contains a `call.rt` to `callee`.
// local
[[nodiscard]] AlVal xa_be_wasm_diet_fn_calls_p(auto fn, auto callee) {
  const auto blks = xa_air_fn_blocks(fn);
  const auto nb = xa_air_v_nblks(blks);
  return xa_be_wasm_diet_blks_call_p(blks, int64_t{0}, nb, callee);
}

/// Scan `blks[bi..nb-1]` for a `call.rt` to `callee`.
// local
[[nodiscard]] AlVal xa_be_wasm_diet_blks_call_p(auto blks, auto bi, auto nb, auto callee) {
  if (bi >= nb) {
    return nullptr;
  } else {
    const auto is = xa_air_blk_insts(xa_air_v_blk_at(blks, bi));
    const auto ni = xa_air_v_ninsts(is);
    if (al_truthy(xa_be_wasm_diet_insts_call_p(is, int64_t{0}, ni, callee))) {
      return true;
    } else {
      return xa_be_wasm_diet_blks_call_p(blks, al_fx_add(bi, int64_t{1}), nb, callee);
    }
  }
}

/// Scan `insts[i..ni-1]` for a `call.rt` to `callee`.
// local
[[nodiscard]] AlVal xa_be_wasm_diet_insts_call_p(auto insts, auto i, auto ni, auto callee) {
  if (i >= ni) {
    return nullptr;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto a = xa_air_inst_args(ins);
    if (al_equal(al_str(xa_air_inst_op(ins)), "call.rt") &&
      al_is_pair(a) &&
      al_eq(xa_air_v_op_tag(al_head(a)), al_sym("imm-sym")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_head(a))), callee)) {
      return true;
    } else {
      return xa_be_wasm_diet_insts_call_p(insts, al_fx_add(i, int64_t{1}), ni, callee);
    }
  }
}

/// Normalize internal `"user_str"` traps back to `"user"` across `blks[bi..nb-1]` for post-diet AIR verification.
// local
[[nodiscard]] AlVal xa_be_wasm_diet_norm_ustr_blks(auto blks, auto bi, auto nb, auto acc) {
  if (bi >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto b = xa_air_v_blk_at(blks, bi);
    const auto tm = xa_air_blk_term(b);
    const auto ta = al_if(((!al_is_null(tm)) && al_equal(al_str(xa_air_term_op(tm)), "trap")), [&]() { return xa_air_term_args(tm); }, [&]() { return nullptr; });
    const auto ntm = [&]() -> AlVal {
      if ((xa_list_len(ta) == int64_t{2}) &&
        al_equal(al_str(xa_air_v_op_arg1(al_head(ta))), "user_str")) {
        return xa_air_mk_term(
          "trap",
          al_list(al_list(al_sym("imm-sym"), "user"), al_nth(int64_t{1}, ta)),
          xa_air_term_src(tm),
          xa_air_term_attrs(tm)
        );
      } else {
        return tm;
      }
    }();
    return xa_be_wasm_diet_norm_ustr_blks(
      blks,
      al_fx_add(bi, int64_t{1}),
      nb,
      al_cons(xa_air_mk_blk(
        xa_air_blk_id(b),
        xa_air_blk_name(b),
        xa_air_blk_params(b),
        xa_air_blk_insts(b),
        ntm,
        xa_air_blk_attrs(b)
      ), acc)
    );
  }
}

/// Normalize `"user_str"` traps across all functions in `fns` for post-diet AIR verification.
// local
[[nodiscard]] AlVal xa_be_wasm_diet_norm_ustr_fns(auto fns, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    const auto fn = al_head(fns);
    const auto bs = xa_air_fn_blocks(fn);
    return xa_be_wasm_diet_norm_ustr_fns(
      al_tail(fns),
      al_cons(xa_air_mk_fn(
        xa_air_fn_name(fn),
        xa_air_fn_params(fn),
        xa_air_fn_rets(fn),
        xa_air_fn_effects(fn),
        xa_air_fn_caps(fn),
        xa_be_wasm_diet_norm_ustr_blks(bs, int64_t{0}, xa_air_v_nblks(bs), nullptr),
        xa_air_fn_valtbl(fn),
        xa_air_fn_valord(fn),
        xa_air_fn_blkidx(fn),
        xa_air_fn_attrs(fn)
      ), acc)
    );
  }
}

/// Verify post-diet AIR module `m` with `xa-air-verify-mod-opts` after normalizing internal `user_str` traps.
// local
[[nodiscard]] AlVal xa_be_wasm_diet_verify_post(auto m) {
  const auto m1 = xa_air_mk_mod(
    xa_air_mod_name(m),
    xa_air_mod_data(m),
    xa_be_wasm_diet_norm_ustr_fns(xa_air_mod_funcs(m), nullptr),
    xa_air_mod_attrs(m)
  );
  const auto chk = xa_air_verify_mod_opts(m1, true);
  if (al_truthy(al_head(chk))) {
    return true;
  } else {
    throw std::runtime_error(al_str(al_cat("post-diet AIR verify failed: ", xa_air_drv_join_errs(al_nth(int64_t{1}, chk), ""))));
  }
}

/// CLI self-test (`alien-compiler --call xa-be-wasm-diet-neg-selftest-cli`) verifying all negative diamond/guard/dedup
/// counterexamples stay un-rewritten and positive rewrites pass `xa-air-verify-mod-opts` post-diet.
// effects: (!io !try)
[[nodiscard]] AlVal xa_be_wasm_diet_neg_selftest_cli() {
  const auto pa = xa_air_parse_mod(xa_be_wasm_diet_neg_fixture_a());
  const auto ma = [&]() -> AlVal {
    if (al_truthy(xa_air_err_p(pa))) {
      throw std::runtime_error(al_str(al_tail(pa)));
    } else {
      return al_tail(pa);
    }
  }();
  const auto ca = xa_air_verify_mod_opts(ma, true);
  [[maybe_unused]] const auto _a0 = [&]() -> AlVal {
    if (al_truthy(al_head(ca))) {
      return true;
    } else {
      throw std::runtime_error(al_str(xa_air_drv_join_errs(al_nth(int64_t{1}, ca), "")));
    }
  }();
  const auto pb = xa_air_parse_mod(xa_be_wasm_diet_neg_fixture_b());
  const auto mb0 = [&]() -> AlVal {
    if (al_truthy(xa_air_err_p(pb))) {
      throw std::runtime_error(al_str(al_tail(pb)));
    } else {
      return al_tail(pb);
    }
  }();
  const auto cb = xa_air_verify_mod_opts(mb0, true);
  [[maybe_unused]] const auto _b0 = [&]() -> AlVal {
    if (al_truthy(al_head(cb))) {
      return true;
    } else {
      throw std::runtime_error(al_str(xa_air_drv_join_errs(al_nth(int64_t{1}, cb), "")));
    }
  }();
  const auto dmb = xa_air_build_data_map_loop(xa_air_mod_data(mb0), AlMap{});
  const auto mb = xa_be_wasm_spec_print_mod(mb0, dmb);
  const auto td_cmp = al_list(
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    al_put(AlMap{}, "compact", true)
  );
  const auto td_dbg = al_list(
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    al_put(al_put(AlMap{}, "compact", true), "dbg", true)
  );
  const auto oa = xa_be_wasm_spec_f64_mod(ma, nullptr, td_cmp);
  const auto ob = xa_be_wasm_spec_f64_mod(mb, nullptr, td_cmp);
  const auto obd = xa_be_wasm_spec_f64_mod(mb, nullptr, td_dbg);
  [[maybe_unused]] const auto _v1 = xa_be_wasm_diet_verify_post(oa);
  [[maybe_unused]] const auto _v2 = xa_be_wasm_diet_verify_post(ob);
  [[maybe_unused]] const auto _v3 = xa_be_wasm_diet_verify_post(obd);
  const auto fa = xa_air_mod_funcs(oa);
  const auto fb = xa_air_mod_funcs(ob);
  const auto fbd = xa_air_mod_funcs(obd);
  const auto ok = al_and(
    (!(al_truthy(xa_be_wasm_diet_fn_calls_p(al_nth(int64_t{0}, fa), "rt_wasm_vref1")))),
    [&]() -> AlVal {
      return al_and(
        (!(al_truthy(xa_be_wasm_diet_fn_calls_p(al_nth(int64_t{1}, fa), "rt_wasm_vref1")))),
        [&]() -> AlVal {
          return al_and(
            (!(al_truthy(xa_be_wasm_diet_fn_calls_p(al_nth(int64_t{2}, fa), "rt_b_vec_len")))),
            [&]() -> AlVal {
              return al_and(
                (xa_air_v_nblks(xa_air_fn_blocks(al_nth(int64_t{3}, fa))) == int64_t{6}),
                [&]() -> AlVal {
                  return al_and(
                    (xa_air_v_nblks(xa_air_fn_blocks(al_nth(int64_t{4}, fa))) == int64_t{6}),
                    [&]() -> AlVal {
                      return al_and(
                        (!(al_truthy(xa_be_wasm_diet_fn_calls_p(al_nth(int64_t{5}, fa), "rt_b_vec_len")))),
                        [&]() -> AlVal {
                          return al_and(
                            (!(al_truthy(xa_be_wasm_diet_fn_calls_p(al_nth(int64_t{0}, fb), "rt_wasm_match_adt2")))),
                            [&]() -> AlVal {
                              return al_and(
                                (!(al_truthy(xa_be_wasm_diet_fn_calls_p(al_nth(int64_t{1}, fb), "rt_wasm_chk_adt")))),
                                [&]() -> AlVal {
                                  return al_and(
                                    (xa_air_v_nblks(xa_air_fn_blocks(al_nth(int64_t{2}, fb))) == int64_t{3}),
                                    [&]() -> AlVal {
                                      return al_and(
                                        (xa_air_v_nblks(xa_air_fn_blocks(al_nth(int64_t{3}, fb))) == int64_t{2}),
                                        [&]() -> AlVal {
                                          return al_and(
                                            (xa_air_v_nblks(xa_air_fn_blocks(al_nth(int64_t{3}, fbd))) == int64_t{3}),
                                            [&]() -> AlVal {
                                              return al_and(
                                                xa_be_wasm_diet_fn_calls_p(al_nth(int64_t{4}, fb), "rt_wasm_match_adt2"),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    (!(al_truthy(xa_be_wasm_diet_fn_calls_p(al_nth(int64_t{5}, fb), "rt_wasm_match_adt2")))),
                                                    [&]() -> AlVal {
                                                      return xa_be_wasm_diet_fn_calls_p(al_nth(int64_t{6}, fb), "rt_wasm_match_adt2");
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
  if (al_truthy(ok)) {
    (void)(al_print("[PASS] wasm compact diet negative/positive + post-diet AIR verify self-test"));
    return int64_t{0};
  } else {
    throw std::runtime_error(al_str("wasm compact diet negative/positive assertion failed"));
  }
}

/// Verify a 0-param non-handler 1-inst compare-and-branch block `(= (c b1) (op (var lhs) (imm-i imm))) ; (br c ok err)`.
// local
[[nodiscard]] AlVal xa_be_wasm_gd_adt_cmp_br_p(auto blk, auto op, auto lhs, auto imm, auto ok, auto err, auto uc) {
  if (al_is_null(blk) ||
    al_is_pair(xa_air_blk_params(blk)) ||
    al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")) ||
    (!(xa_air_v_ninsts(xa_air_blk_insts(blk)) == int64_t{1}))) {
    return nullptr;
  } else {
    const auto i0 = xa_air_v_inst_at(xa_air_blk_insts(blk), int64_t{0});
    const auto c = xa_be_wasm_gd_dst(i0);
    const auto a0 = xa_air_inst_args(i0);
    const auto tm = xa_air_blk_term(blk);
    const auto ta = al_if(((!al_is_null(tm)) && al_equal(al_str(xa_air_term_op(tm)), "br")), [&]() { return xa_air_term_args(tm); }, [&]() { return nullptr; });
    return al_and(
      c,
      [&]() -> AlVal {
        return (al_equal(al_get(uc, c), int64_t{1}) &&
          al_equal(al_str(xa_air_inst_op(i0)), op) &&
          (xa_list_len(a0) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a0)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a0)), lhs) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a0)), al_sym("imm-i")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a0)), imm) &&
          (xa_list_len(ta) == int64_t{3}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, ta)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, ta)), c) &&
          al_equal(al_nth(int64_t{1}, al_nth(int64_t{1}, ta)), ok) &&
          al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, ta))) &&
          al_equal(al_nth(int64_t{1}, al_nth(int64_t{2}, ta)), err) &&
          al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, ta))));
      }
    );
  }
}

/// Return dst name when `ins` is a single-use `(= (d val) (h.const (i k)))`, else nil.
// local
[[nodiscard]] AlVal xa_be_wasm_gd_hconst_i(auto ins, auto k, auto uc) {
  const auto hd = xa_be_wasm_gd_dst(ins);
  const auto ha = xa_air_inst_args(ins);
  if (al_truthy(hd) &&
    al_equal(al_get(uc, hd), int64_t{1}) &&
    al_equal(al_str(xa_air_inst_op(ins)), "h.const") &&
    (xa_list_len(ha) == int64_t{1}) &&
    al_eq(xa_air_v_op_tag(al_head(ha)), al_sym("imm-i")) &&
    al_equal(xa_air_v_op_arg1(al_head(ha)), k)) {
    return hd;
  } else {
    return nullptr;
  }
}

/// Verify a 0-param non-handler BigInt compare block (`[h.const k-imm]; call.rt rnm a0 a1; l.val.bits; l.ne 7; br ok err`).
// local
[[nodiscard]] AlVal xa_be_wasm_gd_adt_rt_br_p(auto blk, auto rnm, auto a0, auto a1, auto k_imm, auto ok, auto err, auto uc) {
  const auto is = al_if(al_is_null(blk), [&]() { return nullptr; }, [&]() { return xa_air_blk_insts(blk); });
  const auto ni = al_if(al_is_null(is), [&]() { return int64_t{0}; }, [&]() { return xa_air_v_ninsts(is); });
  const auto off = (al_is_null(a1) ? int64_t{1} : int64_t{0});
  if (al_is_null(blk) ||
    al_is_pair(xa_air_blk_params(blk)) ||
    al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")) ||
    (!(ni == al_fx_add(int64_t{3}, off)))) {
    return nullptr;
  } else {
    const auto kv = al_if((off == int64_t{0}), [&]() { return a1; }, [&]() { return xa_be_wasm_gd_hconst_i(xa_air_v_inst_at(is, int64_t{0}), k_imm, uc); });
    const auto i0 = xa_air_v_inst_at(is, off);
    const auto i1 = xa_air_v_inst_at(is, al_fx_add(off, int64_t{1}));
    const auto i2 = xa_air_v_inst_at(is, al_fx_add(off, int64_t{2}));
    const auto r = xa_be_wasm_gd_dst(i0);
    const auto w = xa_be_wasm_gd_dst(i1);
    const auto c = xa_be_wasm_gd_dst(i2);
    const auto g0 = xa_air_inst_args(i0);
    const auto g1 = xa_air_inst_args(i1);
    const auto g2 = xa_air_inst_args(i2);
    const auto tm = xa_air_blk_term(blk);
    const auto ta = al_if(((!al_is_null(tm)) && al_equal(al_str(xa_air_term_op(tm)), "br")), [&]() { return xa_air_term_args(tm); }, [&]() { return nullptr; });
    return al_and(
      kv,
      [&]() -> AlVal {
        return al_and(
          r,
          [&]() -> AlVal {
            return al_and(
              w,
              [&]() -> AlVal {
                return al_and(
                  c,
                  [&]() -> AlVal {
                    return (al_equal(al_get(uc, r), int64_t{1}) &&
                      al_equal(al_get(uc, w), int64_t{1}) &&
                      al_equal(al_get(uc, c), int64_t{1}) &&
                      al_equal(al_str(xa_air_inst_op(i0)), "call.rt") &&
                      (xa_list_len(g0) == int64_t{3}) &&
                      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, g0)), al_sym("imm-sym")) &&
                      al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, g0))), rnm) &&
                      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, g0)), al_sym("var")) &&
                      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, g0)), a0) &&
                      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, g0)), al_sym("var")) &&
                      al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, g0)), kv) &&
                      al_equal(al_str(xa_air_inst_op(i1)), "l.val.bits") &&
                      (xa_list_len(g1) == int64_t{1}) &&
                      al_eq(xa_air_v_op_tag(al_head(g1)), al_sym("var")) &&
                      al_equal(xa_air_v_op_arg1(al_head(g1)), r) &&
                      al_equal(al_str(xa_air_inst_op(i2)), "l.ne") &&
                      (xa_list_len(g2) == int64_t{2}) &&
                      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, g2)), al_sym("var")) &&
                      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, g2)), w) &&
                      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, g2)), al_sym("imm-i")) &&
                      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, g2)), int64_t{7}) &&
                      (xa_list_len(ta) == int64_t{3}) &&
                      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, ta)), al_sym("var")) &&
                      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, ta)), c) &&
                      al_equal(al_nth(int64_t{1}, al_nth(int64_t{1}, ta)), ok) &&
                      al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, ta))) &&
                      al_equal(al_nth(int64_t{1}, al_nth(int64_t{2}, ta)), err) &&
                      al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, ta))));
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

/// Verify upper-bound tail `b14 -> {b15, blt} -> {ok, err}` of the ADT slow BigInt range check (sunk or unsunk `h.const`).
// local
[[nodiscard]] AlVal xa_be_wasm_gd_adt_hi_ok_p(auto b14, auto tv, auto hi_w, auto ok, auto err, auto bmap, auto uc) {
  const auto ni = al_if(al_is_null(b14), [&]() { return int64_t{-1}; }, [&]() { return xa_air_v_ninsts(xa_air_blk_insts(b14)); });
  if (al_is_null(b14) ||
    al_is_pair(xa_air_blk_params(b14)) ||
    al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(b14), "handler")) ||
    ((!(ni == int64_t{4})) && (!(ni == int64_t{3})))) {
    return nullptr;
  } else {
    const auto is = xa_air_blk_insts(b14);
    const auto off = ((ni == int64_t{4}) ? int64_t{1} : int64_t{0});
    const auto hi_k = al_shr(hi_w, int64_t{3});
    const auto v21 = al_if((off == int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_be_wasm_gd_hconst_i(xa_air_v_inst_at(is, int64_t{0}), hi_k, uc); });
    const auto n1 = xa_air_v_inst_at(is, off);
    const auto n2 = xa_air_v_inst_at(is, al_fx_add(off, int64_t{1}));
    const auto n3 = xa_air_v_inst_at(is, al_fx_add(off, int64_t{2}));
    const auto w14 = xa_be_wasm_gd_dst(n1);
    const auto t14 = xa_be_wasm_gd_dst(n2);
    const auto c14 = xa_be_wasm_gd_dst(n3);
    const auto a1 = xa_air_inst_args(n1);
    const auto a2 = xa_air_inst_args(n2);
    const auto a3 = xa_air_inst_args(n3);
    const auto tm = xa_air_blk_term(b14);
    const auto ta = al_if(((!al_is_null(tm)) && al_equal(al_str(xa_air_term_op(tm)), "br")), [&]() { return xa_air_term_args(tm); }, [&]() { return nullptr; });
    return al_and(
      al_or((off == int64_t{0}), [&]() -> AlVal { return v21; }),
      [&]() -> AlVal {
        return al_and(
          w14,
          [&]() -> AlVal {
            return al_and(
              t14,
              [&]() -> AlVal {
                return al_and(
                  c14,
                  [&]() -> AlVal {
                    return al_and(
                      al_equal(al_get(uc, w14), int64_t{2}),
                      [&]() -> AlVal {
                        return al_and(
                          al_equal(al_get(uc, t14), int64_t{1}),
                          [&]() -> AlVal {
                            return al_and(
                              al_equal(al_get(uc, c14), int64_t{1}),
                              [&]() -> AlVal {
                                return al_and(
                                  al_equal(al_str(xa_air_inst_op(n1)), "l.val.bits"),
                                  [&]() -> AlVal {
                                    return al_and(
                                      (xa_list_len(a1) == int64_t{1}),
                                      [&]() -> AlVal {
                                        return al_and(
                                          al_eq(xa_air_v_op_tag(al_head(a1)), al_sym("var")),
                                          [&]() -> AlVal {
                                            return al_and(
                                              al_equal(xa_air_v_op_arg1(al_head(a1)), tv),
                                              [&]() -> AlVal {
                                                return al_and(
                                                  al_equal(al_str(xa_air_inst_op(n2)), "l.and"),
                                                  [&]() -> AlVal {
                                                    return al_and(
                                                      (xa_list_len(a2) == int64_t{2}),
                                                      [&]() -> AlVal {
                                                        return al_and(
                                                          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a2)), al_sym("var")),
                                                          [&]() -> AlVal {
                                                            return al_and(
                                                              al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a2)), w14),
                                                              [&]() -> AlVal {
                                                                return al_and(
                                                                  al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a2)), al_sym("imm-i")),
                                                                  [&]() -> AlVal {
                                                                    return al_and(
                                                                      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a2)), int64_t{7}),
                                                                      [&]() -> AlVal {
                                                                        return al_and(
                                                                          al_equal(al_str(xa_air_inst_op(n3)), "l.eq"),
                                                                          [&]() -> AlVal {
                                                                            return al_and(
                                                                              (xa_list_len(a3) == int64_t{2}),
                                                                              [&]() -> AlVal {
                                                                                return al_and(
                                                                                  al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a3)), al_sym("var")),
                                                                                  [&]() -> AlVal {
                                                                                    return al_and(
                                                                                      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a3)), t14),
                                                                                      [&]() -> AlVal {
                                                                                        return al_and(
                                                                                          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a3)), al_sym("imm-i")),
                                                                                          [&]() -> AlVal {
                                                                                            return al_and(
                                                                                              al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a3)), int64_t{0}),
                                                                                              [&]() -> AlVal {
                                                                                                return al_and(
                                                                                                  (xa_list_len(ta) == int64_t{3}),
                                                                                                  [&]() -> AlVal {
                                                                                                    return al_and(
                                                                                                      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, ta)), al_sym("var")),
                                                                                                      [&]() -> AlVal {
                                                                                                        return al_and(
                                                                                                          al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, ta)), c14),
                                                                                                          [&]() -> AlVal {
                                                                                                            return al_and(
                                                                                                              al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, ta))),
                                                                                                              [&]() -> AlVal {
                                                                                                                return al_and(
                                                                                                                  al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, ta))),
                                                                                                                  [&]() -> AlVal {
                                                                                                                    return al_and(
                                                                                                                      xa_be_wasm_gd_adt_cmp_br_p(
                                                                                                                        al_get(bmap, al_nth(int64_t{1}, al_nth(int64_t{1}, ta))),
                                                                                                                        "l.lt",
                                                                                                                        w14,
                                                                                                                        hi_w,
                                                                                                                        ok,
                                                                                                                        err,
                                                                                                                        uc
                                                                                                                      ),
                                                                                                                      [&]() -> AlVal {
                                                                                                                        return xa_be_wasm_gd_adt_rt_br_p(
                                                                                                                          al_get(bmap, al_nth(int64_t{1}, al_nth(int64_t{2}, ta))),
                                                                                                                          "rt_b_lt",
                                                                                                                          tv,
                                                                                                                          v21,
                                                                                                                          hi_k,
                                                                                                                          ok,
                                                                                                                          err,
                                                                                                                          uc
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

/// Verify `b_a13 -> {b12, bge} -> b14 -> {b15, blt}` tail of ADT slow BigInt range check (sunk or unsunk `h.const`).
// local
[[nodiscard]] AlVal xa_be_wasm_gd_adt_a13_ok_p(auto b_a13, auto cse_ct, auto tv, auto tb, auto ta, auto ct0, auto lo_w, auto hi_w, auto ok, auto err, auto bmap, auto uc) {
  const auto ni = al_if(al_is_null(b_a13), [&]() { return int64_t{-1}; }, [&]() { return xa_air_v_ninsts(xa_air_blk_insts(b_a13)); });
  const auto base = (al_truthy(cse_ct) ? int64_t{0} : int64_t{1});
  const auto sunk = (ni == base);
  if (al_is_null(b_a13) ||
    al_is_pair(xa_air_blk_params(b_a13)) ||
    al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(b_a13), "handler")) ||
    ((!al_truthy(sunk)) && (!(ni == al_fx_add(base, int64_t{1}))))) {
    return nullptr;
  } else {
    const auto is = xa_air_blk_insts(b_a13);
    const auto lo_k = al_shr(lo_w, int64_t{3});
    const auto v19 = al_if(al_truthy(sunk), [&]() { return nullptr; }, [&]() { return xa_be_wasm_gd_hconst_i(xa_air_v_inst_at(is, int64_t{0}), lo_k, uc); });
    const auto tm3 = xa_air_blk_term(b_a13);
    const auto t3a = al_if(((!al_is_null(tm3)) && al_equal(al_str(xa_air_term_op(tm3)), "br")), [&]() { return xa_air_term_args(tm3); }, [&]() { return nullptr; });
    const auto bc_ok = [&]() -> AlVal {
      if (al_truthy(cse_ct)) {
        return ((xa_list_len(t3a) == int64_t{3}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, t3a)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, t3a)), ct0));
      } else {
        const auto k1 = xa_air_v_inst_at(is, (al_truthy(sunk) ? int64_t{0} : int64_t{1}));
        const auto ck = xa_be_wasm_gd_dst(k1);
        const auto ka1 = xa_air_inst_args(k1);
        return al_and(
          ck,
          [&]() -> AlVal {
            return (al_equal(al_get(uc, ck), int64_t{1}) &&
              al_equal(al_str(xa_air_inst_op(k1)), "l.eq") &&
              (xa_list_len(ka1) == int64_t{2}) &&
              al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, ka1)), al_sym("var")) &&
              al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, ka1)), ta) &&
              al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, ka1)), al_sym("imm-i")) &&
              al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, ka1)), int64_t{0}) &&
              (xa_list_len(t3a) == int64_t{3}) &&
              al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, t3a)), al_sym("var")) &&
              al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, t3a)), ck));
          }
        );
      }
    }();
    if (al_truthy(bc_ok) &&
      (al_truthy(sunk) || al_truthy(v19)) &&
      al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, t3a))) &&
      al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, t3a)))) {
      const auto b12 = al_get(bmap, al_nth(int64_t{1}, al_nth(int64_t{1}, t3a)));
      const auto bge = al_get(bmap, al_nth(int64_t{1}, al_nth(int64_t{2}, t3a)));
      const auto t12 = [&]() -> AlVal {
        if ((!al_is_null(b12)) &&
          (!al_is_null(xa_air_blk_term(b12))) &&
          al_equal(al_str(xa_air_term_op(xa_air_blk_term(b12))), "br")) {
          return xa_air_term_args(xa_air_blk_term(b12));
        } else {
          return nullptr;
        }
      }();
      const auto b14_nm = al_if((xa_list_len(t12) == int64_t{3}), [&]() { return al_nth(int64_t{1}, al_nth(int64_t{1}, t12)); }, [&]() { return nullptr; });
      return al_and(
        (!al_is_null(b14_nm)),
        [&]() -> AlVal {
          return al_and(
            xa_be_wasm_gd_adt_cmp_br_p(b12, "l.ge", tb, lo_w, b14_nm, err, uc),
            [&]() -> AlVal {
              return al_and(
                xa_be_wasm_gd_adt_rt_br_p(bge, "rt_b_ge", tv, v19, lo_k, b14_nm, err, uc),
                [&]() -> AlVal {
                  return xa_be_wasm_gd_adt_hi_ok_p(al_get(bmap, b14_nm), tv, hi_w, ok, err, bmap, uc);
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
}

/// Verify every block, operand, truth conversion, and use-count in the ADT slow BigInt range check
/// (`b_big -> [b_j ->] b_a13 -> {b12, bge} -> b14 -> {b15, blt}`) across both CSE'd `ct0` and block-local `b1` shapes.
[[nodiscard]] AlVal xa_be_wasm_gd_adt_slow_ok_p(auto b_big, auto b_j, auto bj_nm, auto tv, auto tb, auto ta, auto ct0, auto lo_w, auto hi_w, auto ok, auto err, auto bmap, auto uc) {
  if (al_is_null(b_big) ||
    al_is_null(b_j) ||
    al_is_pair(xa_air_blk_params(b_big)) ||
    al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(b_big), "handler")) ||
    al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(b_j), "handler")) ||
    (!(xa_air_v_ninsts(xa_air_blk_insts(b_big)) == int64_t{1}))) {
    return nullptr;
  } else {
    const auto cse_ct = al_equal(al_get(uc, ct0), int64_t{4});
    const auto j0 = xa_air_v_inst_at(xa_air_blk_insts(b_big), int64_t{0});
    const auto j0d = xa_be_wasm_gd_dst(j0);
    const auto ja0 = xa_air_inst_args(j0);
    const auto tm1 = xa_air_blk_term(b_big);
    const auto tm1_op = al_if(al_is_null(tm1), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm1)); });
    const auto t1a = al_if(al_is_null(tm1), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm1); });
    const auto tm2 = xa_air_blk_term(b_j);
    const auto t2a = al_if(((!al_is_null(tm2)) && al_equal(al_str(xa_air_term_op(tm2)), "br")), [&]() { return xa_air_term_args(tm2); }, [&]() { return nullptr; });
    const auto bjp = xa_air_blk_params(b_j);
    const auto bjni = xa_air_v_ninsts(xa_air_blk_insts(b_j));
    const auto j_res = [&]() -> AlVal {
      if (al_truthy(cse_ct)) {
        if ((xa_list_len(bjp) == int64_t{1}) &&
          (bjni == int64_t{0}) &&
          al_equal(al_get(uc, al_head(al_head(bjp))), int64_t{1}) &&
          (xa_list_len(t2a) == int64_t{3}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, t2a)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, t2a)), al_head(al_head(bjp))) &&
          al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, t2a))) &&
          al_equal(al_nth(int64_t{1}, al_nth(int64_t{2}, t2a)), err) &&
          al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, t2a)))) {
          return al_cons(al_nth(int64_t{1}, al_nth(int64_t{1}, t2a)), int64_t{2});
        } else {
          return nullptr;
        }
      } else if (al_is_null(bjp) && (bjni == int64_t{1})) {
        const auto m1 = xa_be_wasm_dm_eq_br(b_j, ta, int64_t{0}, uc);
        if (al_is_null(m1)) {
          return nullptr;
        } else if (al_equal(al_nth(int64_t{2}, m1), xa_air_blk_name(b_big))) {
          return al_cons(al_nth(int64_t{1}, m1), int64_t{4});
        } else {
          return al_cons(bj_nm, int64_t{3});
        }
      } else if (al_is_null(bjp) && (bjni == int64_t{2})) {
        return al_cons(bj_nm, int64_t{3});
      } else {
        return nullptr;
      }
    }();
    const auto a13_nm = al_if(al_is_null(j_res), [&]() { return nullptr; }, [&]() { return al_head(j_res); });
    const auto tm1_ok = al_and(
      (!al_is_null(j_res)),
      [&]() -> AlVal {
        return al_and(
          al_equal(al_get(uc, ta), al_tail(j_res)),
          [&]() -> AlVal {
            return al_and(
              j0d,
              [&]() -> AlVal {
                return al_and(
                  al_equal(al_get(uc, j0d), int64_t{1}),
                  [&]() -> AlVal {
                    return al_and(
                      al_equal(al_str(xa_air_inst_op(j0)), "l.eq"),
                      [&]() -> AlVal {
                        return al_and(
                          (xa_list_len(ja0) == int64_t{2}),
                          [&]() -> AlVal {
                            return al_and(
                              al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, ja0)), al_sym("var")),
                              [&]() -> AlVal {
                                return al_and(
                                  al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, ja0)), ta),
                                  [&]() -> AlVal {
                                    return al_and(
                                      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, ja0)), al_sym("imm-i")),
                                      [&]() -> AlVal {
                                        return al_and(
                                          al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, ja0)), int64_t{6}),
                                          [&]() -> AlVal {
                                            return al_or(
                                              al_and(
                                                cse_ct,
                                                [&]() -> AlVal {
                                                  return (al_equal(tm1_op, "jump") &&
                                                    (xa_list_len(t1a) == int64_t{1}) &&
                                                    al_eq(al_head(al_head(t1a)), al_sym("blk-ref")) &&
                                                    al_equal(al_nth(int64_t{1}, al_head(t1a)), bj_nm) &&
                                                    (xa_list_len(al_nth(int64_t{2}, al_head(t1a))) == int64_t{1}) &&
                                                    al_eq(xa_air_v_op_tag(al_head(al_nth(int64_t{2}, al_head(t1a)))), al_sym("var")) &&
                                                    al_equal(xa_air_v_op_arg1(al_head(al_nth(int64_t{2}, al_head(t1a)))), j0d));
                                                }
                                              ),
                                              [&]() -> AlVal {
                                                return (al_equal(tm1_op, "br") &&
                                                  (xa_list_len(t1a) == int64_t{3}) &&
                                                  al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, t1a)), al_sym("var")) &&
                                                  al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, t1a)), j0d) &&
                                                  al_equal(al_nth(int64_t{1}, al_nth(int64_t{1}, t1a)), a13_nm) &&
                                                  al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, t1a))) &&
                                                  al_equal(al_nth(int64_t{1}, al_nth(int64_t{2}, t1a)), err) &&
                                                  al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, t1a))));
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
    if (al_truthy(tm1_ok)) {
      return xa_be_wasm_gd_adt_a13_ok_p(
        al_get(bmap, a13_nm),
        cse_ct,
        tv,
        tb,
        ta,
        ct0,
        lo_w,
        hi_w,
        ok,
        err,
        bmap,
        uc
      );
    } else {
      return nullptr;
    }
  }
}

/// Increment incoming edge counts in `m` for every `(blk-ref tgt ...)` operand in terminator args `ops`.
// local
[[nodiscard]] AlVal xa_be_wasm_gd_pred_ops(auto ops, auto m) {
  if (al_is_null(ops)) {
    return m;
  } else {
    const auto x = al_head(ops);
    if (al_is_pair(x) && al_eq(al_head(x), al_sym("blk-ref"))) {
      const auto tn = al_nth(int64_t{1}, x);
      const auto c = al_get(m, tn);
      return xa_be_wasm_gd_pred_ops(
        al_tail(ops),
        al_put(m, tn, al_if(al_is_null(c), [&]() { return int64_t{1}; }, [&]() { return al_fx_add(c, int64_t{1}); }))
      );
    } else if (al_is_pair(x) &&
      al_eq(al_head(x), al_sym("sw-arm")) &&
      al_is_pair(al_nth(int64_t{2}, x)) &&
      al_eq(al_head(al_nth(int64_t{2}, x)), al_sym("blk-ref"))) {
      const auto tn = al_nth(int64_t{1}, al_nth(int64_t{2}, x));
      const auto c = al_get(m, tn);
      return xa_be_wasm_gd_pred_ops(
        al_tail(ops),
        al_put(m, tn, al_if(al_is_null(c), [&]() { return int64_t{1}; }, [&]() { return al_fx_add(c, int64_t{1}); }))
      );
    } else {
      return xa_be_wasm_gd_pred_ops(al_tail(ops), m);
    }
  }
}

/// Count incoming terminator edge references for every block across `blks[bi..nb-1]`.
[[nodiscard]] AlVal xa_be_wasm_gd_pred_counts(auto blks, auto bi, auto nb, auto m) {
  if (bi >= nb) {
    return m;
  } else {
    const auto tm = xa_air_blk_term(xa_air_v_blk_at(blks, bi));
    return xa_be_wasm_gd_pred_counts(
      blks,
      al_fx_add(bi, int64_t{1}),
      nb,
      al_if(al_is_null(tm), [&]() { return m; }, [&]() { return xa_be_wasm_gd_pred_ops(xa_air_term_args(tm), m); })
    );
  }
}

/// Match a 0-param 1-inst non-handler jump block `(= (r val) (l.load (type val) v (i off))) ; (jump j r)` with `uc[r]==1`.
[[nodiscard]] AlVal xa_be_wasm_dm_load_jump(auto blk, auto uc) {
  if (al_is_null(blk) ||
    al_is_pair(xa_air_blk_params(blk)) ||
    al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")) ||
    (!(xa_air_v_ninsts(xa_air_blk_insts(blk)) == int64_t{1}))) {
    return nullptr;
  } else {
    const auto i0 = xa_air_v_inst_at(xa_air_blk_insts(blk), int64_t{0});
    const auto dn = xa_be_wasm_gd_dst(i0);
    const auto a0 = xa_air_inst_args(i0);
    const auto tm = xa_air_blk_term(blk);
    const auto ta = al_if(((!al_is_null(tm)) && al_equal(al_str(xa_air_term_op(tm)), "jump")), [&]() { return xa_air_term_args(tm); }, [&]() { return nullptr; });
    if (al_truthy(dn) &&
      al_equal(al_get(uc, dn), int64_t{1}) &&
      al_equal(al_str(xa_air_inst_op(i0)), "l.load") &&
      (xa_list_len(a0) == int64_t{3}) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a0)), "val") &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a0)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, a0)), al_sym("imm-i")) &&
      (xa_list_len(ta) == int64_t{1}) &&
      al_eq(al_head(al_head(ta)), al_sym("blk-ref")) &&
      (xa_list_len(al_nth(int64_t{2}, al_head(ta))) == int64_t{1}) &&
      al_eq(xa_air_v_op_tag(al_head(al_nth(int64_t{2}, al_head(ta)))), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_head(al_nth(int64_t{2}, al_head(ta)))), dn)) {
      return al_list(
        xa_air_v_op_arg1(al_nth(int64_t{1}, a0)),
        xa_air_v_op_arg1(al_nth(int64_t{2}, a0)),
        al_nth(int64_t{1}, al_head(ta))
      );
    } else {
      return nullptr;
    }
  }
}

/// Match a 0-param non-handler jump block `(= (r val) (call.rt (sym rnm) args...)) ; (jump j r [(i 0)])` with `uc[r]==1`,
/// allowing a cold-sunk single-use `(= (kv val) (h.const (i 1)))` prefix feeding `rt_b_vec_ref` (dropped by `rt_wasm_vref1`).
[[nodiscard]] AlVal xa_be_wasm_dm_rt_jump(auto blk, auto uc) {
  const auto is = al_if(al_is_null(blk), [&]() { return nullptr; }, [&]() { return xa_air_blk_insts(blk); });
  const auto ni = al_if(al_is_null(is), [&]() { return int64_t{0}; }, [&]() { return xa_air_v_ninsts(is); });
  const auto h1 = al_if((ni == int64_t{2}), [&]() { return xa_be_wasm_gd_hconst_i(xa_air_v_inst_at(is, int64_t{0}), int64_t{1}, uc); }, [&]() { return nullptr; });
  if (al_is_null(blk) ||
    al_is_pair(xa_air_blk_params(blk)) ||
    al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")) ||
    ((!(ni == int64_t{1})) && (!al_truthy(h1)))) {
    return nullptr;
  } else {
    const auto i0 = xa_air_v_inst_at(is, (al_truthy(h1) ? int64_t{1} : int64_t{0}));
    const auto dn = xa_be_wasm_gd_dst(i0);
    const auto a0 = xa_air_inst_args(i0);
    const auto tm = xa_air_blk_term(blk);
    const auto ta = al_if(((!al_is_null(tm)) && al_equal(al_str(xa_air_term_op(tm)), "jump")), [&]() { return xa_air_term_args(tm); }, [&]() { return nullptr; });
    const auto ja = al_if(((xa_list_len(ta) == int64_t{1}) && al_eq(al_head(al_head(ta)), al_sym("blk-ref"))), [&]() { return al_nth(int64_t{2}, al_head(ta)); }, [&]() { return nullptr; });
    const auto ex = al_if(al_is_pair(ja), [&]() { return al_tail(ja); }, [&]() { return nullptr; });
    if (al_truthy(dn) &&
      al_equal(al_get(uc, dn), int64_t{1}) &&
      al_equal(al_str(xa_air_inst_op(i0)), "call.rt") &&
      al_is_pair(a0) &&
      al_eq(xa_air_v_op_tag(al_head(a0)), al_sym("imm-sym")) &&
      ((!al_truthy(h1)) ||
        (al_equal(al_str(xa_air_v_op_arg1(al_head(a0))), "rt_b_vec_ref") &&
          (xa_list_len(a0) == int64_t{3}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, a0)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, a0)), h1))) &&
      al_is_pair(ja) &&
      al_eq(xa_air_v_op_tag(al_head(ja)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_head(ja)), dn) &&
      (al_is_null(ex) ||
        (al_is_null(al_tail(ex)) &&
          al_eq(xa_air_v_op_tag(al_head(ex)), al_sym("imm-i")) &&
          al_equal(xa_air_v_op_arg1(al_head(ex)), int64_t{0})))) {
      return al_list(
        al_str(xa_air_v_op_arg1(al_head(a0))),
        al_tail(a0),
        al_nth(int64_t{1}, al_head(ta)),
        ex
      );
    } else {
      return nullptr;
    }
  }
}

/// Match a 0-param non-handler 1-inst `l.eq` branch block `(= (c b1) (l.eq (var lhs) (imm-i imm))) ; (br c t f)` with `uc[c]==1`.
// local
[[nodiscard]] AlVal xa_be_wasm_dm_eq_br(auto blk, auto lhs, auto imm, auto uc) {
  if (al_is_null(blk) ||
    al_is_pair(xa_air_blk_params(blk)) ||
    al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")) ||
    (!(xa_air_v_ninsts(xa_air_blk_insts(blk)) == int64_t{1}))) {
    return nullptr;
  } else {
    const auto i0 = xa_air_v_inst_at(xa_air_blk_insts(blk), int64_t{0});
    const auto c = xa_be_wasm_gd_dst(i0);
    const auto a0 = xa_air_inst_args(i0);
    const auto tm = xa_air_blk_term(blk);
    const auto ta = al_if(((!al_is_null(tm)) && al_equal(al_str(xa_air_term_op(tm)), "br")), [&]() { return xa_air_term_args(tm); }, [&]() { return nullptr; });
    if (al_truthy(c) &&
      al_equal(al_get(uc, c), int64_t{1}) &&
      al_equal(al_str(xa_air_inst_op(i0)), "l.eq") &&
      (xa_list_len(a0) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a0)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a0)), lhs) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a0)), al_sym("imm-i")) &&
      (al_is_null(imm) || al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a0)), imm)) &&
      (xa_list_len(ta) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, ta)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, ta)), c) &&
      al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, ta))) &&
      al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, ta)))) {
      return al_list(
        xa_air_v_op_arg1(al_nth(int64_t{1}, a0)),
        al_nth(int64_t{1}, al_nth(int64_t{1}, ta)),
        al_nth(int64_t{1}, al_nth(int64_t{2}, ta))
      );
    } else {
      return nullptr;
    }
  }
}

/// Match a 2-arm 1-field ADT dispatch starting at `b` with zero escaping defs and single-predecessor `bt`.
/// Returns `(list v-op vlen-op t0-imm t1-imm ma-str mf-str arm0 arm1)` or nil.
// local
[[nodiscard]] AlVal xa_be_wasm_gd_match2_check(auto is, auto ni, auto ta, auto entry, auto bmap, auto uc, auto in_cnt) {
  if ((ni < int64_t{2}) ||
    (!(xa_list_len(ta) == int64_t{3})) ||
    (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, ta)), al_sym("var")))) ||
    (!(al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, ta))))) ||
    (!(al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, ta)))))) {
    return nullptr;
  } else {
    const auto i0 = xa_air_v_inst_at(is, al_fx_sub(ni, int64_t{2}));
    const auto i1 = xa_air_v_inst_at(is, al_fx_sub(ni, int64_t{1}));
    const auto lb = xa_be_wasm_gd_dst(i0);
    const auto c0 = xa_be_wasm_gd_dst(i1);
    const auto a0 = xa_air_inst_args(i0);
    const auto a1 = xa_air_inst_args(i1);
    const auto rt0_nm = al_nth(int64_t{1}, al_nth(int64_t{1}, ta));
    const auto err_nm = al_nth(int64_t{1}, al_nth(int64_t{2}, ta));
    const auto rt0 = xa_be_wasm_dm_rt_jump(al_get(bmap, rt0_nm), uc);
    const auto mf = xa_be_wasm_gd_err_str(al_get(bmap, err_nm));
    const auto bt_nm = al_if(al_is_null(rt0), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{2}, rt0); });
    const auto bt = [&]() -> AlVal {
      if (al_truthy(lb) &&
        al_truthy(c0) &&
        al_truthy(rt0) &&
        al_truthy(mf) &&
        al_equal(al_get(uc, lb), int64_t{3}) &&
        al_equal(al_get(uc, c0), int64_t{1}) &&
        al_equal(al_str(xa_air_inst_op(i0)), "l.val.bits") &&
        (xa_list_len(a0) == int64_t{1}) &&
        al_eq(xa_air_v_op_tag(al_head(a0)), al_sym("var")) &&
        al_equal(al_str(xa_air_inst_op(i1)), "l.ge") &&
        (xa_list_len(a1) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a1)), al_sym("var")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a1)), lb) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a1)), al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a1)), int64_t{8}) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, ta)), c0) &&
        al_equal(al_nth(int64_t{0}, rt0), "rt_wasm_vref0") &&
        (xa_list_len(al_nth(int64_t{1}, rt0)) == int64_t{1}) &&
        al_eq(xa_air_v_op_tag(al_head(al_nth(int64_t{1}, rt0))), al_sym("var")) &&
        al_is_null(al_nth(int64_t{3}, rt0)) &&
        (!(al_equal(rt0_nm, entry))) &&
        al_equal(al_get(in_cnt, rt0_nm), int64_t{1}) &&
        (!(al_equal(bt_nm, entry))) &&
        al_equal(al_get(in_cnt, bt_nm), int64_t{1})) {
        return al_get(bmap, bt_nm);
      } else {
        return nullptr;
      }
    }();
    if ((!al_is_null(bt)) &&
      (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(bt), "handler")))) &&
      (xa_list_len(xa_air_blk_params(bt)) == int64_t{1}) &&
      (xa_air_v_ninsts(xa_air_blk_insts(bt)) == int64_t{2}) &&
      (!al_is_null(xa_air_blk_term(bt))) &&
      al_equal(al_str(xa_air_term_op(xa_air_blk_term(bt))), "br")) {
      const auto tp = al_head(al_head(xa_air_blk_params(bt)));
      const auto tis = xa_air_blk_insts(bt);
      const auto tta = xa_air_term_args(xa_air_blk_term(bt));
      const auto t0 = xa_air_v_inst_at(tis, int64_t{0});
      const auto t1 = xa_air_v_inst_at(tis, int64_t{1});
      const auto eb = xa_be_wasm_gd_dst(t0);
      const auto ce0 = xa_be_wasm_gd_dst(t1);
      const auto ta0 = xa_air_inst_args(t0);
      const auto ta1 = xa_air_inst_args(t1);
      const auto bt_ok = al_and(
        eb,
        [&]() -> AlVal {
          return al_and(
            ce0,
            [&]() -> AlVal {
              return (al_equal(al_get(uc, tp), int64_t{1}) &&
                al_equal(al_get(uc, eb), int64_t{2}) &&
                al_equal(al_get(uc, ce0), int64_t{1}) &&
                al_equal(al_str(xa_air_inst_op(t0)), "l.val.bits") &&
                (xa_list_len(ta0) == int64_t{1}) &&
                al_eq(xa_air_v_op_tag(al_head(ta0)), al_sym("var")) &&
                al_equal(xa_air_v_op_arg1(al_head(ta0)), tp) &&
                al_equal(al_str(xa_air_inst_op(t1)), "l.eq") &&
                (xa_list_len(ta1) == int64_t{2}) &&
                al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, ta1)), al_sym("var")) &&
                al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, ta1)), eb) &&
                al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, ta1)), al_sym("imm-i")) &&
                (xa_list_len(tta) == int64_t{3}) &&
                al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, tta)), al_sym("var")) &&
                al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, tta)), ce0) &&
                al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, tta))) &&
                al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, tta))));
            }
          );
        }
      );
      const auto ch0_nm = al_if(al_truthy(bt_ok), [&]() { return al_nth(int64_t{1}, al_nth(int64_t{1}, tta)); }, [&]() { return nullptr; });
      const auto cx1_nm = al_if(al_truthy(bt_ok), [&]() { return al_nth(int64_t{1}, al_nth(int64_t{2}, tta)); }, [&]() { return nullptr; });
      const auto m_ch0 = [&]() -> AlVal {
        if (al_truthy(bt_ok) &&
          (!(al_equal(ch0_nm, entry))) &&
          al_equal(al_get(in_cnt, ch0_nm), int64_t{1})) {
          return xa_be_wasm_dm_eq_br(al_get(bmap, ch0_nm), lb, int64_t{16}, uc);
        } else {
          return nullptr;
        }
      }();
      const auto m_cx1 = [&]() -> AlVal {
        if ((!al_is_null(m_ch0)) &&
          (!(al_equal(cx1_nm, entry))) &&
          al_equal(al_get(in_cnt, cx1_nm), int64_t{1})) {
          return xa_be_wasm_dm_eq_br(al_get(bmap, cx1_nm), eb, nullptr, uc);
        } else {
          return nullptr;
        }
      }();
      const auto ch1_nm = al_if(((!al_is_null(m_cx1)) && al_equal(al_nth(int64_t{2}, m_cx1), err_nm)), [&]() { return al_nth(int64_t{1}, m_cx1); }, [&]() { return nullptr; });
      const auto m_ch1 = [&]() -> AlVal {
        if ((!al_is_null(ch1_nm)) &&
          (!(al_equal(ch1_nm, entry))) &&
          al_equal(al_get(in_cnt, ch1_nm), int64_t{1})) {
          return xa_be_wasm_dm_eq_br(al_get(bmap, ch1_nm), lb, int64_t{16}, uc);
        } else {
          return nullptr;
        }
      }();
      const auto ma0 = al_if(al_is_null(m_ch0), [&]() { return nullptr; }, [&]() { return xa_be_wasm_gd_err_str(al_get(bmap, al_nth(int64_t{2}, m_ch0))); });
      const auto ma1 = al_if(al_is_null(m_ch1), [&]() { return nullptr; }, [&]() { return xa_be_wasm_gd_err_str(al_get(bmap, al_nth(int64_t{2}, m_ch1))); });
      if (al_truthy(ma0) && al_equal(ma1, ma0)) {
        const auto arm0 = al_nth(int64_t{1}, m_ch0);
        const auto arm1 = al_nth(int64_t{1}, m_ch1);
        if (al_equal(arm0, rt0_nm) ||
          al_equal(arm0, bt_nm) ||
          al_equal(arm0, ch0_nm) ||
          al_equal(arm0, cx1_nm) ||
          al_equal(arm0, ch1_nm) ||
          al_equal(arm1, rt0_nm) ||
          al_equal(arm1, bt_nm) ||
          al_equal(arm1, ch0_nm) ||
          al_equal(arm1, cx1_nm) ||
          al_equal(arm1, ch1_nm)) {
          return nullptr;
        } else {
          return al_list(
            al_head(al_nth(int64_t{1}, rt0)),
            al_head(a0),
            xa_air_v_op_arg1(al_nth(int64_t{1}, ta1)),
            al_nth(int64_t{0}, m_cx1),
            ma0,
            mf,
            arm0,
            arm1
          );
        }
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Collapse 2-arm 1-field ADT `match` (`l.val.bits vlen; l.ge 8 -> rt_wasm_vref0 -> ==t0/==16 | ==t1/==16`)
/// into one `rt_wasm_match_adt2` call across `blks[bi..nb-1]`.
[[nodiscard]] AlVal xa_be_wasm_gd_match2_blks(auto blks, auto bi, auto nb, auto entry, auto bmap, auto uc, auto in_cnt, auto vt, auto nid, auto acc) {
  if (bi >= nb) {
    return al_list(xa_air_list_to_vec(al_reverse(acc)), vt, nid);
  } else {
    const auto b = xa_air_v_blk_at(blks, bi);
    const auto is = xa_air_blk_insts(b);
    const auto ni = xa_air_v_ninsts(is);
    const auto tm = xa_air_blk_term(b);
    const auto ta = al_if(((!al_is_null(tm)) && al_equal(al_str(xa_air_term_op(tm)), "br")), [&]() { return xa_air_term_args(tm); }, [&]() { return nullptr; });
    const auto m2 = al_if(al_is_null(ta), [&]() { return nullptr; }, [&]() { return xa_be_wasm_gd_match2_check(is, ni, ta, entry, bmap, uc, in_cnt); });
    if (al_is_null(m2)) {
      return xa_be_wasm_gd_match2_blks(
        blks,
        al_fx_add(bi, int64_t{1}),
        nb,
        entry,
        bmap,
        uc,
        in_cnt,
        vt,
        nid,
        al_cons(b, acc)
      );
    } else {
      const auto tsrc = xa_air_term_src(tm);
      const auto vma = al_head(xa_be_wasm_gd_fresh("__wm2a_", vt, uc, nid));
      const auto vmf = al_head(xa_be_wasm_gd_fresh("__wm2f_", vt, uc, nid));
      const auto vr = al_head(xa_be_wasm_gd_fresh("__wm2r_", vt, uc, nid));
      const auto vc = al_head(xa_be_wasm_gd_fresh("__wm2c_", vt, uc, nid));
      const auto p0 = xa_be_wasm_gd_prefix_rev(is, int64_t{0}, al_fx_sub(ni, int64_t{2}), nullptr);
      const auto p1 = al_cons(xa_air_mk_inst(
        al_list(al_list(vc, "b1")),
        "l.ne",
        al_list(al_list(al_sym("var"), vr), al_list(al_sym("imm-i"), int64_t{0})),
        nullptr,
        tsrc,
        nullptr
      ), al_cons(xa_air_mk_inst(
        al_list(al_list(vr, "i64")),
        "call.rt",
        al_list(
          al_list(al_sym("imm-sym"), "rt_wasm_match_adt2"),
          al_nth(int64_t{0}, m2),
          al_nth(int64_t{1}, m2),
          al_list(al_sym("imm-i"), al_nth(int64_t{2}, m2)),
          al_list(al_sym("imm-i"), al_nth(int64_t{3}, m2)),
          al_list(al_sym("var"), vma),
          al_list(al_sym("var"), vmf)
        ),
        nullptr,
        tsrc,
        nullptr
      ), al_cons(xa_air_mk_inst(
        al_list(al_list(vmf, "val")),
        "h.const",
        al_list(al_list(al_sym("imm-data"), al_nth(int64_t{5}, m2))),
        nullptr,
        tsrc,
        nullptr
      ), al_cons(xa_air_mk_inst(
        al_list(al_list(vma, "val")),
        "h.const",
        al_list(al_list(al_sym("imm-data"), al_nth(int64_t{4}, m2))),
        nullptr,
        tsrc,
        nullptr
      ), p0))));
      const auto vt1 = al_put(al_put(al_put(al_put(vt, vma, al_list(vma, "val", nullptr)), vmf, al_list(vmf, "val", nullptr)), vr, al_list(vr, "i64", nullptr)), vc, al_list(vc, "b1", nullptr));
      return xa_be_wasm_gd_match2_blks(
        blks,
        al_fx_add(bi, int64_t{1}),
        nb,
        entry,
        bmap,
        uc,
        in_cnt,
        vt1,
        al_fx_add(nid, int64_t{1}),
        al_cons(xa_air_mk_blk(
          xa_air_blk_id(b),
          xa_air_blk_name(b),
          xa_air_blk_params(b),
          xa_air_list_to_vec(al_reverse(p1)),
          xa_air_mk_term(
            "br",
            al_list(
              al_list(al_sym("var"), vc),
              al_list(al_sym("blk-ref"), al_nth(int64_t{6}, m2), nullptr),
              al_list(al_sym("blk-ref"), al_nth(int64_t{7}, m2), nullptr)
            ),
            tsrc,
            nullptr
          ),
          xa_air_blk_attrs(b)
        ), acc)
      );
    }
  }
}

/// Scan `insts[i..n-1]` collecting `h.const (i k)` (`icm`), `l.load -5` (`hdrm`), `l.and 248` (`subm`),
/// `l.eq 104` (`s104m`), `l.val.bits` (`vbitsm`), `l.sar 3` of `val.bits` (`usarm`), and `l.fix.word` (`fixm`).
// local
[[nodiscard]] AlVal xa_be_wasm_dm_scan_insts(auto insts, auto i, auto n, auto icm, auto hdrm, auto subm, auto s104m, auto vbitsm, auto usarm, auto fixm) {
  if (i >= n) {
    return al_list(icm, hdrm, subm, s104m, vbitsm, usarm, fixm);
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto dn = xa_be_wasm_gd_dst(ins);
    const auto a = xa_air_inst_args(ins);
    const auto icm1 = [&]() -> AlVal {
      if (al_truthy(dn) &&
        al_equal(op, "h.const") &&
        (xa_list_len(a) == int64_t{1}) &&
        al_eq(xa_air_v_op_tag(al_head(a)), al_sym("imm-i")) &&
        al_is_int(xa_air_v_op_arg1(al_head(a)))) {
        return al_put(icm, dn, xa_air_v_op_arg1(al_head(a)));
      } else {
        return icm;
      }
    }();
    const auto hdrm1 = [&]() -> AlVal {
      if (al_truthy(dn) &&
        al_equal(op, "l.load") &&
        (xa_list_len(a) == int64_t{3}) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a)), "i64") &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a)), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, a)), al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, a)), int64_t{-5})) {
        return al_put(hdrm, dn, xa_air_v_op_arg1(al_nth(int64_t{1}, a)));
      } else {
        return hdrm;
      }
    }();
    const auto subm1 = [&]() -> AlVal {
      if (al_truthy(dn) &&
        al_equal(op, "l.and") &&
        (xa_list_len(a) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a)), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a)), al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a)), int64_t{248})) {
        const auto v = al_get(hdrm1, xa_air_v_op_arg1(al_nth(int64_t{0}, a)));
        if (al_is_null(v)) {
          return subm;
        } else {
          return al_put(subm, dn, v);
        }
      } else {
        return subm;
      }
    }();
    const auto s104m1 = [&]() -> AlVal {
      if (al_truthy(dn) &&
        al_equal(op, "l.eq") &&
        (xa_list_len(a) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a)), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a)), al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a)), int64_t{104})) {
        const auto v = al_get(subm1, xa_air_v_op_arg1(al_nth(int64_t{0}, a)));
        if (al_is_null(v)) {
          return s104m;
        } else {
          return al_put(s104m, dn, v);
        }
      } else {
        return s104m;
      }
    }();
    const auto vbitsm1 = [&]() -> AlVal {
      if (al_truthy(dn) &&
        al_equal(op, "l.val.bits") &&
        (xa_list_len(a) == int64_t{1}) &&
        al_eq(xa_air_v_op_tag(al_head(a)), al_sym("var"))) {
        return al_put(vbitsm, dn, xa_air_v_op_arg1(al_head(a)));
      } else {
        return vbitsm;
      }
    }();
    const auto usarm1 = [&]() -> AlVal {
      if (al_truthy(dn) &&
        al_equal(op, "l.sar") &&
        (xa_list_len(a) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a)), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a)), al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a)), int64_t{3})) {
        const auto v = al_get(vbitsm1, xa_air_v_op_arg1(al_nth(int64_t{0}, a)));
        if (al_is_null(v)) {
          return usarm;
        } else {
          return al_put(usarm, dn, v);
        }
      } else {
        return usarm;
      }
    }();
    const auto fixm1 = [&]() -> AlVal {
      if (al_truthy(dn) &&
        al_equal(op, "l.fix.word") &&
        (xa_list_len(a) == int64_t{1}) &&
        al_eq(xa_air_v_op_tag(al_head(a)), al_sym("var"))) {
        return al_put(fixm, dn, xa_air_v_op_arg1(al_head(a)));
      } else {
        return fixm;
      }
    }();
    return xa_be_wasm_dm_scan_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      icm1,
      hdrm1,
      subm1,
      s104m1,
      vbitsm1,
      usarm1,
      fixm1
    );
  }
}

/// Collect `(list icm hdrm subm s104m vbitsm usarm fixm)` across blocks `blks[bi..nb-1]`.
// local
[[nodiscard]] AlVal xa_be_wasm_dm_scan_blks(auto blks, auto bi, auto nb, auto icm, auto hdrm, auto subm, auto s104m, auto vbitsm, auto usarm, auto fixm) {
  if (bi >= nb) {
    return al_list(icm, hdrm, subm, s104m, vbitsm, usarm, fixm);
  } else {
    const auto is = xa_air_blk_insts(xa_air_v_blk_at(blks, bi));
    const auto r = xa_be_wasm_dm_scan_insts(
      is,
      int64_t{0},
      xa_air_v_ninsts(is),
      icm,
      hdrm,
      subm,
      s104m,
      vbitsm,
      usarm,
      fixm
    );
    return xa_be_wasm_dm_scan_blks(
      blks,
      al_fx_add(bi, int64_t{1}),
      nb,
      al_nth(int64_t{0}, r),
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r),
      al_nth(int64_t{3}, r),
      al_nth(int64_t{4}, r),
      al_nth(int64_t{5}, r),
      al_nth(int64_t{6}, r)
    );
  }
}

/// Match `b_104` / `b_raw` blocks of a `vec-len` diamond for `v` -> `j` with exact 1-arg joins and no escaping defs.
// local
[[nodiscard]] AlVal xa_be_wasm_dm_veclen_arms_p(auto b104, auto braw, auto v, auto hv, auto j, auto uc) {
  if (al_is_null(b104) ||
    al_is_null(braw) ||
    al_is_pair(xa_air_blk_params(b104)) ||
    al_is_pair(xa_air_blk_params(braw)) ||
    al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(b104), "handler")) ||
    al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(braw), "handler")) ||
    (!(xa_air_v_ninsts(xa_air_blk_insts(b104)) == int64_t{3})) ||
    (!(xa_air_v_ninsts(xa_air_blk_insts(braw)) == int64_t{3}))) {
    return nullptr;
  } else {
    const auto is1 = xa_air_blk_insts(b104);
    const auto tm1 = xa_air_blk_term(b104);
    const auto is2 = xa_air_blk_insts(braw);
    const auto tm2 = xa_air_blk_term(braw);
    const auto p0 = xa_air_v_inst_at(is1, int64_t{0});
    const auto p1 = xa_air_v_inst_at(is1, int64_t{1});
    const auto p2 = xa_air_v_inst_at(is1, int64_t{2});
    const auto q0 = xa_air_v_inst_at(is2, int64_t{0});
    const auto q1 = xa_air_v_inst_at(is2, int64_t{1});
    const auto q2 = xa_air_v_inst_at(is2, int64_t{2});
    const auto d0 = xa_be_wasm_gd_dst(p0);
    const auto d1 = xa_be_wasm_gd_dst(p1);
    const auto d2 = xa_be_wasm_gd_dst(p2);
    const auto e0 = xa_be_wasm_gd_dst(q0);
    const auto e1 = xa_be_wasm_gd_dst(q1);
    const auto e2 = xa_be_wasm_gd_dst(q2);
    const auto t1a = al_if(((!al_is_null(tm1)) && al_equal(al_str(xa_air_term_op(tm1)), "jump")), [&]() { return xa_air_term_args(tm1); }, [&]() { return nullptr; });
    const auto t2a = al_if(((!al_is_null(tm2)) && al_equal(al_str(xa_air_term_op(tm2)), "jump")), [&]() { return xa_air_term_args(tm2); }, [&]() { return nullptr; });
    return al_and(
      d0,
      [&]() -> AlVal {
        return al_and(
          d1,
          [&]() -> AlVal {
            return al_and(
              d2,
              [&]() -> AlVal {
                return al_and(
                  e0,
                  [&]() -> AlVal {
                    return al_and(
                      e1,
                      [&]() -> AlVal {
                        return al_and(
                          e2,
                          [&]() -> AlVal {
                            return (al_equal(al_get(uc, d0), int64_t{1}) &&
                              al_equal(al_get(uc, d1), int64_t{1}) &&
                              al_equal(al_get(uc, d2), int64_t{1}) &&
                              al_equal(al_get(uc, e0), int64_t{1}) &&
                              al_equal(al_get(uc, e1), int64_t{1}) &&
                              al_equal(al_get(uc, e2), int64_t{1}) &&
                              al_equal(al_str(xa_air_inst_op(p0)), "l.load") &&
                              (xa_list_len(xa_air_inst_args(p0)) == int64_t{3}) &&
                              al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, xa_air_inst_args(p0))), "i64") &&
                              al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, xa_air_inst_args(p0))), al_sym("var")) &&
                              al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_inst_args(p0))), v) &&
                              al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, xa_air_inst_args(p0))), al_sym("imm-i")) &&
                              al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, xa_air_inst_args(p0))), int64_t{3}) &&
                              al_equal(al_str(xa_air_inst_op(p1)), "l.shl") &&
                              (xa_list_len(xa_air_inst_args(p1)) == int64_t{2}) &&
                              al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, xa_air_inst_args(p1))), al_sym("var")) &&
                              al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, xa_air_inst_args(p1))), d0) &&
                              al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, xa_air_inst_args(p1))), al_sym("imm-i")) &&
                              al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_inst_args(p1))), int64_t{3}) &&
                              al_equal(al_str(xa_air_inst_op(p2)), "l.fix.word") &&
                              (xa_list_len(xa_air_inst_args(p2)) == int64_t{1}) &&
                              al_eq(xa_air_v_op_tag(al_head(xa_air_inst_args(p2))), al_sym("var")) &&
                              al_equal(xa_air_v_op_arg1(al_head(xa_air_inst_args(p2))), d1) &&
                              (xa_list_len(t1a) == int64_t{1}) &&
                              al_eq(al_head(al_head(t1a)), al_sym("blk-ref")) &&
                              al_equal(al_nth(int64_t{1}, al_head(t1a)), j) &&
                              (xa_list_len(al_nth(int64_t{2}, al_head(t1a))) == int64_t{1}) &&
                              al_eq(xa_air_v_op_tag(al_head(al_nth(int64_t{2}, al_head(t1a)))), al_sym("var")) &&
                              al_equal(xa_air_v_op_arg1(al_head(al_nth(int64_t{2}, al_head(t1a)))), d2) &&
                              al_equal(al_str(xa_air_inst_op(q0)), "l.shr") &&
                              (xa_list_len(xa_air_inst_args(q0)) == int64_t{2}) &&
                              al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, xa_air_inst_args(q0))), al_sym("var")) &&
                              al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, xa_air_inst_args(q0))), hv) &&
                              al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, xa_air_inst_args(q0))), al_sym("imm-i")) &&
                              al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_inst_args(q0))), int64_t{8}) &&
                              al_equal(al_str(xa_air_inst_op(q1)), "l.sub") &&
                              (xa_list_len(xa_air_inst_args(q1)) == int64_t{2}) &&
                              al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, xa_air_inst_args(q1))), al_sym("var")) &&
                              al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, xa_air_inst_args(q1))), e0) &&
                              al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, xa_air_inst_args(q1))), al_sym("imm-i")) &&
                              al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_inst_args(q1))), int64_t{8}) &&
                              al_equal(al_str(xa_air_inst_op(q2)), "l.fix.word") &&
                              (xa_list_len(xa_air_inst_args(q2)) == int64_t{1}) &&
                              al_eq(xa_air_v_op_tag(al_head(xa_air_inst_args(q2))), al_sym("var")) &&
                              al_equal(xa_air_v_op_arg1(al_head(xa_air_inst_args(q2))), e1) &&
                              (xa_list_len(t2a) == int64_t{1}) &&
                              al_eq(al_head(al_head(t2a)), al_sym("blk-ref")) &&
                              al_equal(al_nth(int64_t{1}, al_head(t2a)), j) &&
                              (xa_list_len(al_nth(int64_t{2}, al_head(t2a))) == int64_t{1}) &&
                              al_eq(xa_air_v_op_tag(al_head(al_nth(int64_t{2}, al_head(t2a)))), al_sym("var")) &&
                              al_equal(xa_air_v_op_arg1(al_head(al_nth(int64_t{2}, al_head(t2a)))), e2));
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

/// Return byte width (`1`/`2`/`4`/`8`) for the 4 FBIP strbuf scalar push runtime helpers, else 0.
// local
[[nodiscard]] AlVal xa_be_wasm_dm_sbpush_width(auto rnm) {
  if (al_equal(rnm, "rt_fbip_strbuf_push_byte")) {
    return int64_t{1};
  } else if (al_equal(rnm, "rt_fbip_strbuf_push_u16")) {
    return int64_t{2};
  } else if (al_equal(rnm, "rt_fbip_strbuf_push_u32")) {
    return int64_t{4};
  } else if (al_equal(rnm, "rt_fbip_strbuf_push_u64")) {
    return int64_t{8};
  } else {
    return int64_t{0};
  }
}

/// Verify `sis[0..r-end-1]` computes `raw-op == sar(val.bits(xv), 3)` with zero extra instructions or escaping defs.
// local
[[nodiscard]] AlVal xa_be_wasm_dm_sbpush_raw_p(auto sis, auto r_end, auto raw_op, auto xv, auto xc, auto uc, auto vbitsm, auto usarm, auto fixm) {
  if (r_end == int64_t{0}) {
    return ((al_eq(xa_air_v_op_tag(raw_op), al_sym("imm-i")) &&
        (!al_is_null(xc)) &&
        al_equal(xa_air_v_op_arg1(raw_op), xc)) ||
      (al_eq(xa_air_v_op_tag(raw_op), al_sym("var")) &&
        al_equal(al_get(usarm, xa_air_v_op_arg1(raw_op)), xv)));
  } else if (r_end == int64_t{1}) {
    const auto i0 = xa_air_v_inst_at(sis, int64_t{0});
    const auto rv = xa_be_wasm_gd_dst(i0);
    const auto a0 = xa_air_inst_args(i0);
    return al_and(
      rv,
      [&]() -> AlVal {
        return al_and(
          al_equal(al_get(uc, rv), int64_t{1}),
          [&]() -> AlVal {
            return al_and(
              al_eq(xa_air_v_op_tag(raw_op), al_sym("var")),
              [&]() -> AlVal {
                return al_and(
                  al_equal(xa_air_v_op_arg1(raw_op), rv),
                  [&]() -> AlVal {
                    return al_and(
                      al_equal(al_str(xa_air_inst_op(i0)), "l.sar"),
                      [&]() -> AlVal {
                        return al_and(
                          (xa_list_len(a0) == int64_t{2}),
                          [&]() -> AlVal {
                            return al_and(
                              al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a0)), al_sym("var")),
                              [&]() -> AlVal {
                                return al_and(
                                  [&]() -> AlVal {
                                    const auto xw = xa_air_v_op_arg1(al_nth(int64_t{0}, a0));
                                    return (al_equal(al_get(vbitsm, xw), xv) || al_equal(al_get(fixm, xv), xw));
                                  }(),
                                  [&]() -> AlVal {
                                    return (al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a0)), al_sym("imm-i")) &&
                                      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a0)), int64_t{3}));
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
  } else if (r_end == int64_t{2}) {
    const auto i0 = xa_air_v_inst_at(sis, int64_t{0});
    const auto i1 = xa_air_v_inst_at(sis, int64_t{1});
    const auto xw = xa_be_wasm_gd_dst(i0);
    const auto rv = xa_be_wasm_gd_dst(i1);
    const auto a0 = xa_air_inst_args(i0);
    const auto a1 = xa_air_inst_args(i1);
    return al_and(
      xw,
      [&]() -> AlVal {
        return al_and(
          rv,
          [&]() -> AlVal {
            return (al_equal(al_get(uc, xw), int64_t{1}) &&
              al_equal(al_get(uc, rv), int64_t{1}) &&
              al_eq(xa_air_v_op_tag(raw_op), al_sym("var")) &&
              al_equal(xa_air_v_op_arg1(raw_op), rv) &&
              al_equal(al_str(xa_air_inst_op(i0)), "l.val.bits") &&
              (xa_list_len(a0) == int64_t{1}) &&
              al_eq(xa_air_v_op_tag(al_head(a0)), al_sym("var")) &&
              al_equal(xa_air_v_op_arg1(al_head(a0)), xv) &&
              al_equal(al_str(xa_air_inst_op(i1)), "l.sar") &&
              (xa_list_len(a1) == int64_t{2}) &&
              al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a1)), al_sym("var")) &&
              al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a1)), xw) &&
              al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a1)), al_sym("imm-i")) &&
              al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a1)), int64_t{3}));
          }
        );
      }
    );
  } else {
    return nullptr;
  }
}

/// Verify every instruction, store width/address/payload, length bump, and join edge of fast strbuf store block `bst`.
// local
[[nodiscard]] AlVal xa_be_wasm_dm_sbpush_store_p(auto bst, auto sb, auto xv, auto nr, auto endr, auto k, auto j, auto ex, auto uc, auto icm, auto vbitsm, auto usarm, auto fixm) {
  if (al_is_null(bst) ||
    al_is_pair(xa_air_blk_params(bst)) ||
    al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(bst), "handler"))) {
    return nullptr;
  } else {
    const auto sis = xa_air_blk_insts(bst);
    const auto sni = xa_air_v_ninsts(sis);
    const auto stm = xa_air_blk_term(bst);
    const auto sta = al_if(((!al_is_null(stm)) && al_equal(al_str(xa_air_term_op(stm)), "jump")), [&]() { return xa_air_term_args(stm); }, [&]() { return nullptr; });
    const auto ja = [&]() -> AlVal {
      if ((xa_list_len(sta) == int64_t{1}) &&
        al_eq(al_head(al_head(sta)), al_sym("blk-ref")) &&
        al_equal(al_nth(int64_t{1}, al_head(sta)), j)) {
        return al_nth(int64_t{2}, al_head(sta));
      } else {
        return nullptr;
      }
    }();
    const auto ja_ok = al_and(
      al_is_pair(ja),
      [&]() -> AlVal {
        return al_and(
          al_eq(xa_air_v_op_tag(al_head(ja)), al_sym("var")),
          [&]() -> AlVal {
            return al_and(
              al_equal(xa_air_v_op_arg1(al_head(ja)), sb),
              [&]() -> AlVal {
                return [&]() -> AlVal {
                  if (al_is_null(ex)) {
                    return al_is_null(al_tail(ja));
                  } else {
                    return ((xa_list_len(ja) == int64_t{2}) &&
                      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, ja)), al_sym("imm-i")) &&
                      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, ja)), int64_t{1}));
                  }
                }();
              }
            );
          }
        );
      }
    );
    const auto st_len = al_if((al_truthy(ja_ok) && (sni >= int64_t{2})), [&]() { return xa_air_v_inst_at(sis, al_fx_sub(sni, int64_t{1})); }, [&]() { return nullptr; });
    const auto la = al_if(al_is_null(st_len), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(st_len); });
    const auto n1 = [&]() -> AlVal {
      if ((!al_is_null(st_len)) &&
        al_is_null(xa_air_inst_dsts(st_len)) &&
        al_equal(al_str(xa_air_inst_op(st_len)), "l.store") &&
        (xa_list_len(la) == int64_t{4}) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, la)), "i64") &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, la)), al_sym("var")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, la)), sb) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, la)), al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, la)), int64_t{3}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{3}, la)), al_sym("var"))) {
        return xa_air_v_op_arg1(al_nth(int64_t{3}, la));
      } else {
        return nullptr;
      }
    }();
    const auto si = [&]() -> AlVal {
      if (al_is_null(n1)) {
        return int64_t{-1};
      } else if ((!al_is_null(endr)) &&
        al_equal(n1, endr) &&
        al_equal(al_get(uc, nr), int64_t{2}) &&
        al_equal(al_get(uc, endr), int64_t{2})) {
        return al_fx_sub(sni, int64_t{2});
      } else if ((sni >= int64_t{3}) &&
        al_equal(al_get(uc, nr), int64_t{3}) &&
        (al_is_null(endr) || al_equal(al_get(uc, endr), int64_t{1}))) {
        const auto ai = xa_air_v_inst_at(sis, al_fx_sub(sni, int64_t{2}));
        const auto aa = xa_air_inst_args(ai);
        if (al_equal(xa_be_wasm_gd_dst(ai), n1) &&
          al_equal(al_get(uc, n1), int64_t{1}) &&
          al_equal(al_str(xa_air_inst_op(ai)), "l.add") &&
          (xa_list_len(aa) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, aa)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, aa)), nr) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, aa)), al_sym("imm-i")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, aa)), k)) {
          return al_fx_sub(sni, int64_t{3});
        } else {
          return int64_t{-1};
        }
      } else {
        return int64_t{-1};
      }
    }();
    const auto sty = [&]() -> AlVal {
      if (k == int64_t{1}) {
        return "i8";
      } else if (k == int64_t{2}) {
        return "i16";
      } else if (k == int64_t{4}) {
        return "i32";
      } else {
        return "i64";
      }
    }();
    const auto st_v = al_if((si >= int64_t{0}), [&]() { return xa_air_v_inst_at(sis, si); }, [&]() { return nullptr; });
    const auto va = al_if(al_is_null(st_v), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(st_v); });
    if ((!al_is_null(st_v)) &&
      al_is_null(xa_air_inst_dsts(st_v)) &&
      al_equal(al_str(xa_air_inst_op(st_v)), "l.storex") &&
      (xa_list_len(va) == int64_t{6}) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, va)), sty) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, va)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, va)), sb) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, va)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, va)), nr) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{3}, va)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{3}, va)), int64_t{1}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{4}, va)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{4}, va)), int64_t{19})) {
      const auto vop = al_nth(int64_t{5}, va);
      const auto xc = al_get(icm, xv);
      if (k == int64_t{8}) {
        return xa_be_wasm_dm_sbpush_raw_p(sis, si, vop, xv, xc, uc, vbitsm, usarm, fixm);
      } else if ((si == int64_t{0}) && al_eq(xa_air_v_op_tag(vop), al_sym("imm-i")) && (!al_is_null(xc))) {
        const auto mask = [&]() -> AlVal {
          if (k == int64_t{1}) {
            return int64_t{255};
          } else if (k == int64_t{2}) {
            return int64_t{65535};
          } else {
            return int64_t{4294967295LL};
          }
        }();
        return al_equal((xa_air_v_op_arg1(vop) & mask), (xc & mask));
      } else if (si >= int64_t{1}) {
        const auto ti = xa_air_v_inst_at(sis, al_fx_sub(si, int64_t{1}));
        const auto tr = xa_be_wasm_gd_dst(ti);
        const auto ta = xa_air_inst_args(ti);
        return al_and(
          tr,
          [&]() -> AlVal {
            return al_and(
              al_equal(al_get(uc, tr), int64_t{1}),
              [&]() -> AlVal {
                return al_and(
                  al_eq(xa_air_v_op_tag(vop), al_sym("var")),
                  [&]() -> AlVal {
                    return al_and(
                      al_equal(xa_air_v_op_arg1(vop), tr),
                      [&]() -> AlVal {
                        return al_and(
                          al_equal(al_str(xa_air_inst_op(ti)), "l.trunc"),
                          [&]() -> AlVal {
                            return al_and(
                              (xa_list_len(ta) == int64_t{2}),
                              [&]() -> AlVal {
                                return al_and(
                                  al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, ta)), sty),
                                  [&]() -> AlVal {
                                    return xa_be_wasm_dm_sbpush_raw_p(
                                      sis,
                                      al_fx_sub(si, int64_t{1}),
                                      al_nth(int64_t{1}, ta),
                                      xv,
                                      xc,
                                      uc,
                                      vbitsm,
                                      usarm,
                                      fixm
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
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Verify ownership probe block `bw` (`[val.bits sb;] sub 5; rt_w1d_vec_writable; ne 0; br bcap bc`); return `bcap-nm` or nil.
// local
[[nodiscard]] AlVal xa_be_wasm_dm_sbpush_own(auto bw, auto bc_nm, auto sb, auto uc, auto vbitsm) {
  const auto wni = [&]() -> AlVal {
    if (al_is_null(bw) ||
      al_is_pair(xa_air_blk_params(bw)) ||
      al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(bw), "handler"))) {
      return int64_t{-1};
    } else {
      return xa_air_v_ninsts(xa_air_blk_insts(bw));
    }
  }();
  if ((!(wni == int64_t{3})) && (!(wni == int64_t{4}))) {
    return nullptr;
  } else {
    const auto wis = xa_air_blk_insts(bw);
    const auto o = al_fx_sub(wni, int64_t{3});
    const auto w0 = xa_air_v_inst_at(wis, int64_t{0});
    const auto wsub = xa_air_v_inst_at(wis, o);
    const auto wcall = xa_air_v_inst_at(wis, al_fx_add(o, int64_t{1}));
    const auto wne = xa_air_v_inst_at(wis, al_fx_add(o, int64_t{2}));
    const auto dsub = xa_be_wasm_gd_dst(wsub);
    const auto dcall = xa_be_wasm_gd_dst(wcall);
    const auto dne = xa_be_wasm_gd_dst(wne);
    const auto asub = xa_air_inst_args(wsub);
    const auto acall = xa_air_inst_args(wcall);
    const auto ane = xa_air_inst_args(wne);
    const auto wtm = xa_air_blk_term(bw);
    const auto wta = al_if(((!al_is_null(wtm)) && al_equal(al_str(xa_air_term_op(wtm)), "br")), [&]() { return xa_air_term_args(wtm); }, [&]() { return nullptr; });
    const auto vw_ok = [&]() -> AlVal {
      if (wni == int64_t{4}) {
        const auto d0 = xa_be_wasm_gd_dst(w0);
        const auto a0 = xa_air_inst_args(w0);
        return al_and(
          d0,
          [&]() -> AlVal {
            return (al_equal(al_get(uc, d0), int64_t{1}) &&
              al_equal(al_str(xa_air_inst_op(w0)), "l.val.bits") &&
              (xa_list_len(a0) == int64_t{1}) &&
              al_eq(xa_air_v_op_tag(al_head(a0)), al_sym("var")) &&
              al_equal(xa_air_v_op_arg1(al_head(a0)), sb) &&
              al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, asub)), al_sym("var")) &&
              al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, asub)), d0));
          }
        );
      } else {
        return (al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, asub)), al_sym("var")) &&
          al_equal(al_get(vbitsm, xa_air_v_op_arg1(al_nth(int64_t{0}, asub))), sb));
      }
    }();
    if (al_truthy(vw_ok) &&
      al_truthy(dsub) &&
      al_truthy(dcall) &&
      al_truthy(dne) &&
      al_equal(al_get(uc, dsub), int64_t{1}) &&
      al_equal(al_get(uc, dcall), int64_t{1}) &&
      al_equal(al_get(uc, dne), int64_t{1}) &&
      al_equal(al_str(xa_air_inst_op(wsub)), "l.sub") &&
      (xa_list_len(asub) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, asub)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, asub)), int64_t{5}) &&
      al_equal(al_str(xa_air_inst_op(wcall)), "call.rt") &&
      (xa_list_len(acall) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, acall)), al_sym("imm-sym")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, acall))), "rt_w1d_vec_writable") &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, acall)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, acall)), dsub) &&
      al_equal(al_str(xa_air_inst_op(wne)), "l.ne") &&
      (xa_list_len(ane) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, ane)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, ane)), dcall) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, ane)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, ane)), int64_t{0}) &&
      (xa_list_len(wta) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, wta)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, wta)), dne) &&
      al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, wta))) &&
      al_equal(al_nth(int64_t{1}, al_nth(int64_t{2}, wta)), bc_nm) &&
      al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, wta)))) {
      return al_nth(int64_t{1}, al_nth(int64_t{1}, wta));
    } else {
      return nullptr;
    }
  }
}

/// Verify full `bw -> bcap -> bst -> jump j (sb [1])` body of a `strbuf-push-{byte,u16,u32,u64}` diamond; return `bcap-nm` or nil.
// local
[[nodiscard]] AlVal xa_be_wasm_dm_sbpush_body(auto bw_nm, auto bc_nm, auto k, auto sb, auto xv, auto j, auto ex, auto bmap, auto uc, auto icm, auto vbitsm, auto usarm, auto fixm) {
  const auto jb = al_get(bmap, j);
  const auto jps = al_if(al_is_null(jb), [&]() { return nullptr; }, [&]() { return xa_air_blk_params(jb); });
  const auto jp_ok = al_and(
    (!al_is_null(jb)),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        if (al_is_null(ex)) {
          return (xa_list_len(jps) == int64_t{1});
        } else {
          return ((xa_list_len(jps) == int64_t{2}) &&
            al_equal(al_nth(int64_t{1}, al_nth(int64_t{1}, jps)), "i64") &&
            al_string_eq_at(al_head(al_nth(int64_t{1}, jps)), int64_t{0}, "pwf_"));
        }
      }();
    }
  );
  const auto bcap_nm = al_if(al_truthy(jp_ok), [&]() { return xa_be_wasm_dm_sbpush_own(al_get(bmap, bw_nm), bc_nm, sb, uc, vbitsm); }, [&]() { return nullptr; });
  const auto bc = al_if(al_is_null(bcap_nm), [&]() { return nullptr; }, [&]() { return al_get(bmap, bcap_nm); });
  const auto cni = [&]() -> AlVal {
    if (al_is_null(bc) ||
      al_is_pair(xa_air_blk_params(bc)) ||
      al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(bc), "handler"))) {
      return int64_t{-1};
    } else {
      return xa_air_v_ninsts(xa_air_blk_insts(bc));
    }
  }();
  const auto want_cni = ((k == int64_t{1}) ? int64_t{3} : int64_t{4});
  if (!(cni == want_cni)) {
    return nullptr;
  } else {
    const auto cis = xa_air_blk_insts(bc);
    const auto c0 = xa_air_v_inst_at(cis, int64_t{0});
    const auto c1 = xa_air_v_inst_at(cis, int64_t{1});
    const auto nr = xa_be_wasm_gd_dst(c0);
    const auto cap = xa_be_wasm_gd_dst(c1);
    const auto a0 = xa_air_inst_args(c0);
    const auto a1 = xa_air_inst_args(c1);
    const auto ctm = xa_air_blk_term(bc);
    const auto cta = al_if(((!al_is_null(ctm)) && al_equal(al_str(xa_air_term_op(ctm)), "br")), [&]() { return xa_air_term_args(ctm); }, [&]() { return nullptr; });
    const auto hdr_ok = al_and(
      nr,
      [&]() -> AlVal {
        return al_and(
          cap,
          [&]() -> AlVal {
            return (al_equal(al_get(uc, cap), int64_t{1}) &&
              al_equal(al_str(xa_air_inst_op(c0)), "l.load") &&
              (xa_list_len(a0) == int64_t{3}) &&
              al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a0)), "i64") &&
              al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a0)), al_sym("var")) &&
              al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a0)), sb) &&
              al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, a0)), al_sym("imm-i")) &&
              al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, a0)), int64_t{3}) &&
              al_equal(al_str(xa_air_inst_op(c1)), "l.load") &&
              (xa_list_len(a1) == int64_t{3}) &&
              al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a1)), "i64") &&
              al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a1)), al_sym("var")) &&
              al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a1)), sb) &&
              al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, a1)), al_sym("imm-i")) &&
              al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, a1)), int64_t{11}) &&
              (xa_list_len(cta) == int64_t{3}) &&
              al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, cta)), al_sym("var")) &&
              al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, cta))) &&
              al_equal(al_nth(int64_t{1}, al_nth(int64_t{2}, cta)), bc_nm) &&
              al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, cta))));
          }
        );
      }
    );
    const auto cap_res = [&]() -> AlVal {
      if (!al_truthy(hdr_ok)) {
        return nullptr;
      } else if (k == int64_t{1}) {
        const auto c2 = xa_air_v_inst_at(cis, int64_t{2});
        const auto cc = xa_be_wasm_gd_dst(c2);
        const auto a2 = xa_air_inst_args(c2);
        if (al_truthy(cc) &&
          al_equal(al_get(uc, cc), int64_t{1}) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, cta)), cc) &&
          al_equal(al_str(xa_air_inst_op(c2)), "l.ult") &&
          (xa_list_len(a2) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a2)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a2)), nr) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a2)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a2)), cap)) {
          return al_cons(true, nullptr);
        } else {
          return nullptr;
        }
      } else {
        const auto c2 = xa_air_v_inst_at(cis, int64_t{2});
        const auto c3 = xa_air_v_inst_at(cis, int64_t{3});
        const auto endr = xa_be_wasm_gd_dst(c2);
        const auto cc = xa_be_wasm_gd_dst(c3);
        const auto a2 = xa_air_inst_args(c2);
        const auto a3 = xa_air_inst_args(c3);
        if (al_truthy(endr) &&
          al_truthy(cc) &&
          al_equal(al_get(uc, cc), int64_t{1}) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, cta)), cc) &&
          al_equal(al_str(xa_air_inst_op(c2)), "l.add") &&
          (xa_list_len(a2) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a2)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a2)), nr) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a2)), al_sym("imm-i")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a2)), k) &&
          al_equal(al_str(xa_air_inst_op(c3)), "l.ule") &&
          (xa_list_len(a3) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a3)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a3)), endr) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a3)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a3)), cap)) {
          return al_cons(true, endr);
        } else {
          return nullptr;
        }
      }
    }();
    if ((!al_is_null(cap_res)) &&
      al_truthy(xa_be_wasm_dm_sbpush_store_p(
        al_get(bmap, al_nth(int64_t{1}, al_nth(int64_t{1}, cta))),
        sb,
        xv,
        nr,
        al_tail(cap_res),
        k,
        j,
        ex,
        uc,
        icm,
        vbitsm,
        usarm,
        fixm
      ))) {
      return bcap_nm;
    } else {
      return nullptr;
    }
  }
}

/// True when `i0`/`i1` are `sv = l.tc.load sandbox; cv = l.ne sv 2` with `cv == cn` and single uses.
// local
[[nodiscard]] AlVal xa_be_wasm_dm_sandbox_pair_p(auto i0, auto i1, auto cn, auto uc) {
  const auto sv = xa_be_wasm_gd_dst(i0);
  const auto cv = xa_be_wasm_gd_dst(i1);
  const auto a0 = xa_air_inst_args(i0);
  const auto a1 = xa_air_inst_args(i1);
  return al_and(
    sv,
    [&]() -> AlVal {
      return al_and(
        cv,
        [&]() -> AlVal {
          return (al_equal(cv, cn) &&
            al_equal(al_get(uc, sv), int64_t{1}) &&
            al_equal(al_get(uc, cv), int64_t{1}) &&
            al_equal(al_str(xa_air_inst_op(i0)), "l.tc.load") &&
            (xa_list_len(a0) == int64_t{2}) &&
            al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a0)), "i64") &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a0)), al_sym("imm-sym")) &&
            al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, a0))), "sandbox") &&
            al_equal(al_str(xa_air_inst_op(i1)), "l.ne") &&
            (xa_list_len(a1) == int64_t{2}) &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a1)), al_sym("var")) &&
            al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a1)), sv) &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a1)), al_sym("imm-i")) &&
            al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a1)), int64_t{2}));
        }
      );
    }
  );
}

/// Match direct `(l.tc.load sandbox; l.ne 2; br bw bc)` or `pwf` `(l.eq pwf_* 0; br pwfb bcap)` strbuf-push diamond.
// local
[[nodiscard]] AlVal xa_be_wasm_dm_match_sbpush(auto insts, auto ni, auto cn, auto t1, auto f1, auto bmap, auto uc, auto icm, auto vbitsm, auto usarm, auto fixm) {
  const auto rtj = xa_be_wasm_dm_rt_jump(al_get(bmap, f1), uc);
  const auto k1 = al_if(al_is_null(rtj), [&]() { return int64_t{0}; }, [&]() { return xa_be_wasm_dm_sbpush_width(al_nth(int64_t{0}, rtj)); });
  if ((ni >= int64_t{2}) &&
    (k1 > int64_t{0}) &&
    (xa_list_len(al_nth(int64_t{1}, rtj)) == int64_t{2}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, al_nth(int64_t{1}, rtj))), al_sym("var")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, al_nth(int64_t{1}, rtj))), al_sym("var")) &&
    al_truthy(xa_be_wasm_dm_sandbox_pair_p(
      xa_air_v_inst_at(insts, al_fx_sub(ni, int64_t{2})),
      xa_air_v_inst_at(insts, al_fx_sub(ni, int64_t{1})),
      cn,
      uc
    )) &&
    (!(al_is_null(xa_be_wasm_dm_sbpush_body(
      t1,
      f1,
      k1,
      xa_air_v_op_arg1(al_nth(int64_t{0}, al_nth(int64_t{1}, rtj))),
      xa_air_v_op_arg1(al_nth(int64_t{1}, al_nth(int64_t{1}, rtj))),
      al_nth(int64_t{2}, rtj),
      al_nth(int64_t{3}, rtj),
      bmap,
      uc,
      icm,
      vbitsm,
      usarm,
      fixm
    ))))) {
    return al_cons(int64_t{2}, rtj);
  } else if ((ni >= int64_t{1}) &&
    al_truthy([&]() -> AlVal {
      const auto i0 = xa_air_v_inst_at(insts, al_fx_sub(ni, int64_t{1}));
      const auto pv = xa_be_wasm_gd_dst(i0);
      const auto a0 = xa_air_inst_args(i0);
      const auto pwfb = al_get(bmap, t1);
      return al_and(
        pv,
        [&]() -> AlVal {
          return (al_equal(pv, cn) &&
            al_equal(al_get(uc, pv), int64_t{1}) &&
            al_equal(al_str(xa_air_inst_op(i0)), "l.eq") &&
            (xa_list_len(a0) == int64_t{2}) &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a0)), al_sym("var")) &&
            al_string_eq_at(xa_air_v_op_arg1(al_nth(int64_t{0}, a0)), int64_t{0}, "pwf_") &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a0)), al_sym("imm-i")) &&
            al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a0)), int64_t{0}) &&
            (!al_is_null(pwfb)) &&
            al_is_null(xa_air_blk_params(pwfb)) &&
            (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(pwfb), "handler")))) &&
            (xa_air_v_ninsts(xa_air_blk_insts(pwfb)) == int64_t{2}) &&
            (!al_is_null(xa_air_blk_term(pwfb))) &&
            al_equal(al_str(xa_air_term_op(xa_air_blk_term(pwfb))), "br"));
        }
      );
    }())) {
    const auto pwfb = al_get(bmap, t1);
    const auto pta = xa_air_term_args(xa_air_blk_term(pwfb));
    const auto p0 = xa_air_v_inst_at(xa_air_blk_insts(pwfb), int64_t{0});
    const auto p1 = xa_air_v_inst_at(xa_air_blk_insts(pwfb), int64_t{1});
    const auto pcn = [&]() -> AlVal {
      if ((xa_list_len(pta) == int64_t{3}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, pta)), al_sym("var")) &&
        al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, pta))) &&
        al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, pta)))) {
        return xa_air_v_op_arg1(al_nth(int64_t{0}, pta));
      } else {
        return nullptr;
      }
    }();
    const auto rtj2 = al_if(al_is_null(pcn), [&]() { return nullptr; }, [&]() { return xa_be_wasm_dm_rt_jump(al_get(bmap, al_nth(int64_t{1}, al_nth(int64_t{2}, pta))), uc); });
    const auto k2 = al_if(al_is_null(rtj2), [&]() { return int64_t{0}; }, [&]() { return xa_be_wasm_dm_sbpush_width(al_nth(int64_t{0}, rtj2)); });
    if ((k2 > int64_t{0}) &&
      (xa_list_len(al_nth(int64_t{1}, rtj2)) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, al_nth(int64_t{1}, rtj2))), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, al_nth(int64_t{1}, rtj2))), al_sym("var")) &&
      al_truthy(xa_be_wasm_dm_sandbox_pair_p(p0, p1, pcn, uc)) &&
      al_equal(xa_be_wasm_dm_sbpush_body(
        al_nth(int64_t{1}, al_nth(int64_t{1}, pta)),
        al_nth(int64_t{1}, al_nth(int64_t{2}, pta)),
        k2,
        xa_air_v_op_arg1(al_nth(int64_t{0}, al_nth(int64_t{1}, rtj2))),
        xa_air_v_op_arg1(al_nth(int64_t{1}, al_nth(int64_t{1}, rtj2))),
        al_nth(int64_t{2}, rtj2),
        al_nth(int64_t{3}, rtj2),
        bmap,
        uc,
        icm,
        vbitsm,
        usarm,
        fixm
      ), f1)) {
      return al_cons(int64_t{1}, rtj2);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Verify bounds-check block `bt` (`lr = l.load i64 v 3; bc = (k < lr); br bc load_blk trap_bounds`) for exact index `k >= 0`.
// local
[[nodiscard]] AlVal xa_be_wasm_dm_bounds_blk_p(auto bt, auto v, auto k, auto j, auto bmap, auto uc) {
  if (al_is_null(bt) ||
    al_is_pair(xa_air_blk_params(bt)) ||
    al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(bt), "handler")) ||
    (!(xa_air_v_ninsts(xa_air_blk_insts(bt)) == int64_t{2}))) {
    return nullptr;
  } else {
    const auto bis = xa_air_blk_insts(bt);
    const auto b0 = xa_air_v_inst_at(bis, int64_t{0});
    const auto b1 = xa_air_v_inst_at(bis, int64_t{1});
    const auto lr = xa_be_wasm_gd_dst(b0);
    const auto bc = xa_be_wasm_gd_dst(b1);
    const auto a0 = xa_air_inst_args(b0);
    const auto a1 = xa_air_inst_args(b1);
    const auto op1 = al_str(xa_air_inst_op(b1));
    const auto cmp_ok = ((xa_list_len(a1) == int64_t{2}) &&
      (((al_equal(op1, "l.ult") || al_equal(op1, "l.lt")) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a1)), al_sym("imm-i")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a1)), k) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a1)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a1)), lr)) ||
        ((al_equal(op1, "l.ugt") || al_equal(op1, "l.gt")) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a1)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a1)), lr) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a1)), al_sym("imm-i")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a1)), k))));
    const auto btm = xa_air_blk_term(bt);
    const auto bta = al_if(((!al_is_null(btm)) && al_equal(al_str(xa_air_term_op(btm)), "br")), [&]() { return xa_air_term_args(btm); }, [&]() { return nullptr; });
    const auto lj1 = [&]() -> AlVal {
      if ((xa_list_len(bta) == int64_t{3}) &&
        al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, bta))) &&
        al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, bta)))) {
        return xa_be_wasm_dm_load_jump(al_get(bmap, al_nth(int64_t{1}, al_nth(int64_t{1}, bta))), uc);
      } else {
        return nullptr;
      }
    }();
    const auto eb = al_if(al_is_null(lj1), [&]() { return nullptr; }, [&]() { return al_get(bmap, al_nth(int64_t{1}, al_nth(int64_t{2}, bta))); });
    return al_and(
      lr,
      [&]() -> AlVal {
        return al_and(
          bc,
          [&]() -> AlVal {
            return al_and(
              cmp_ok,
              [&]() -> AlVal {
                return (al_equal(al_get(uc, lr), int64_t{1}) &&
                  al_equal(al_get(uc, bc), int64_t{1}) &&
                  al_equal(al_str(xa_air_inst_op(b0)), "l.load") &&
                  (xa_list_len(a0) == int64_t{3}) &&
                  al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a0)), "i64") &&
                  al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a0)), al_sym("var")) &&
                  al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a0)), v) &&
                  al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, a0)), al_sym("imm-i")) &&
                  al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, a0)), int64_t{3}) &&
                  al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, bta)), al_sym("var")) &&
                  al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, bta)), bc) &&
                  (!al_is_null(lj1)) &&
                  al_equal(al_nth(int64_t{0}, lj1), v) &&
                  al_equal(al_nth(int64_t{1}, lj1), al_fx_add(int64_t{11}, al_fx_mul(int64_t{8}, k))) &&
                  al_equal(al_nth(int64_t{2}, lj1), j) &&
                  (!al_is_null(eb)) &&
                  al_is_null(xa_air_blk_params(eb)) &&
                  (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(eb), "handler")))) &&
                  (xa_air_v_ninsts(xa_air_blk_insts(eb)) == int64_t{0}) &&
                  (!al_is_null(xa_air_blk_term(eb))) &&
                  al_equal(al_str(xa_air_term_op(xa_air_blk_term(eb))), "trap") &&
                  (xa_list_len(xa_air_term_args(xa_air_blk_term(eb))) == int64_t{1}) &&
                  al_equal(al_str(xa_air_v_op_arg1(al_head(xa_air_term_args(xa_air_blk_term(eb))))), "bounds"));
              }
            );
          }
        );
      }
    );
  }
}

/// Verify `b120 -> b152 -> {braw-nm, bc-nm}` raw-struct subtag dispatch on `sv`; return `braw-nm` or nil.
// local
[[nodiscard]] AlVal xa_be_wasm_dm_raw_sub_chain(auto f1, auto sv, auto bc_nm, auto bmap, auto uc) {
  const auto m120 = xa_be_wasm_dm_eq_br(al_get(bmap, f1), sv, int64_t{120}, uc);
  if (al_is_null(m120)) {
    return nullptr;
  } else {
    const auto braw_nm = al_nth(int64_t{1}, m120);
    const auto m152 = xa_be_wasm_dm_eq_br(al_get(bmap, al_nth(int64_t{2}, m120)), sv, int64_t{152}, uc);
    if ((!al_is_null(m152)) &&
      al_equal(al_nth(int64_t{1}, m152), braw_nm) &&
      al_equal(al_nth(int64_t{2}, m152), bc_nm)) {
      return braw_nm;
    } else {
      return nullptr;
    }
  }
}

/// Match full `tag==5 -> sub==104[/120/152] -> [bounds] -> load` vs `cold rt_b_vec_ref` / `rt_b_vec_len`; return `(list rnm args j nil)` or nil.
// local
[[nodiscard]] AlVal xa_be_wasm_dm_match_tag5_vec(auto v, auto bsub_nm, auto bc_nm, auto bmap, auto uc, auto icm) {
  const auto rtj = xa_be_wasm_dm_rt_jump(al_get(bmap, bc_nm), uc);
  const auto rnm = al_if(al_is_null(rtj), [&]() { return ""; }, [&]() { return al_nth(int64_t{0}, rtj); });
  const auto ra = al_if(al_is_null(rtj), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{1}, rtj); });
  const auto j = al_if(al_is_null(rtj), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{2}, rtj); });
  const auto bsub = al_get(bmap, bsub_nm);
  if (al_is_null(rtj) ||
    (!(al_is_null(al_nth(int64_t{3}, rtj)))) ||
    al_is_null(bsub) ||
    al_is_pair(xa_air_blk_params(bsub)) ||
    al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(bsub), "handler")) ||
    (!(xa_air_v_ninsts(xa_air_blk_insts(bsub)) == int64_t{3})) ||
    al_is_null(xa_air_blk_term(bsub)) ||
    (!(al_equal(al_str(xa_air_term_op(xa_air_blk_term(bsub))), "br"))) ||
    (!al_is_pair(ra)) ||
    (!(al_eq(xa_air_v_op_tag(al_head(ra)), al_sym("var")))) ||
    (!(al_equal(xa_air_v_op_arg1(al_head(ra)), v)))) {
    return nullptr;
  } else {
    const auto is = xa_air_blk_insts(bsub);
    const auto ta = xa_air_term_args(xa_air_blk_term(bsub));
    const auto i0 = xa_air_v_inst_at(is, int64_t{0});
    const auto i1 = xa_air_v_inst_at(is, int64_t{1});
    const auto i2 = xa_air_v_inst_at(is, int64_t{2});
    const auto hv = xa_be_wasm_gd_dst(i0);
    const auto sv = xa_be_wasm_gd_dst(i1);
    const auto c1 = xa_be_wasm_gd_dst(i2);
    const auto a0 = xa_air_inst_args(i0);
    const auto a1 = xa_air_inst_args(i1);
    const auto a2 = xa_air_inst_args(i2);
    const auto ok_hdr = al_and(
      hv,
      [&]() -> AlVal {
        return al_and(
          sv,
          [&]() -> AlVal {
            return al_and(
              c1,
              [&]() -> AlVal {
                return (al_equal(al_get(uc, c1), int64_t{1}) &&
                  al_equal(al_str(xa_air_inst_op(i0)), "l.load") &&
                  (xa_list_len(a0) == int64_t{3}) &&
                  al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a0)), "i64") &&
                  al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a0)), al_sym("var")) &&
                  al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a0)), v) &&
                  al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, a0)), al_sym("imm-i")) &&
                  al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, a0)), int64_t{-5}) &&
                  al_equal(al_str(xa_air_inst_op(i1)), "l.and") &&
                  (xa_list_len(a1) == int64_t{2}) &&
                  al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a1)), al_sym("var")) &&
                  al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a1)), hv) &&
                  al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a1)), al_sym("imm-i")) &&
                  al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a1)), int64_t{248}) &&
                  al_equal(al_str(xa_air_inst_op(i2)), "l.eq") &&
                  (xa_list_len(a2) == int64_t{2}) &&
                  al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a2)), al_sym("var")) &&
                  al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a2)), sv) &&
                  al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a2)), al_sym("imm-i")) &&
                  al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a2)), int64_t{104}) &&
                  (xa_list_len(ta) == int64_t{3}) &&
                  al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, ta)), al_sym("var")) &&
                  al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, ta)), c1) &&
                  al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, ta))) &&
                  al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, ta))));
              }
            );
          }
        );
      }
    );
    const auto t1 = al_if(al_truthy(ok_hdr), [&]() { return al_nth(int64_t{1}, al_nth(int64_t{1}, ta)); }, [&]() { return nullptr; });
    const auto f1 = al_if(al_truthy(ok_hdr), [&]() { return al_nth(int64_t{1}, al_nth(int64_t{2}, ta)); }, [&]() { return nullptr; });
    if (!al_truthy(ok_hdr)) {
      return nullptr;
    } else if (al_equal(rnm, "rt_b_vec_len") &&
      (xa_list_len(ra) == int64_t{1}) &&
      al_equal(al_get(uc, hv), int64_t{2}) &&
      al_equal(al_get(uc, sv), int64_t{3})) {
      const auto braw_nm = xa_be_wasm_dm_raw_sub_chain(f1, sv, bc_nm, bmap, uc);
      if ((!al_is_null(braw_nm)) &&
        al_truthy(xa_be_wasm_dm_veclen_arms_p(al_get(bmap, t1), al_get(bmap, braw_nm), v, hv, j, uc))) {
        return rtj;
      } else {
        return nullptr;
      }
    } else if (al_equal(rnm, "rt_b_vec_ref") &&
      (xa_list_len(ra) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, ra)), al_sym("var"))) {
      const auto k0 = al_get(icm, xa_air_v_op_arg1(al_nth(int64_t{1}, ra)));
      const auto k = al_if(((!al_is_null(k0)) && (k0 >= int64_t{0})), [&]() { return k0; }, [&]() { return nullptr; });
      const auto bt = al_get(bmap, t1);
      const auto lj0 = al_if(al_is_null(k), [&]() { return nullptr; }, [&]() { return xa_be_wasm_dm_load_jump(bt, uc); });
      const auto t_ok = al_and(
        (!al_is_null(k)),
        [&]() -> AlVal {
          return al_or(
            ((!al_is_null(lj0)) &&
              al_equal(al_nth(int64_t{0}, lj0), v) &&
              al_equal(al_nth(int64_t{1}, lj0), al_fx_add(int64_t{11}, al_fx_mul(int64_t{8}, k))) &&
              al_equal(al_nth(int64_t{2}, lj0), j)),
            [&]() -> AlVal {
              return xa_be_wasm_dm_bounds_blk_p(bt, v, k, j, bmap, uc);
            }
          );
        }
      );
      if (!al_truthy(t_ok)) {
        return nullptr;
      } else if (al_equal(f1, bc_nm) &&
        al_equal(al_get(uc, hv), int64_t{1}) &&
        al_equal(al_get(uc, sv), int64_t{1})) {
        if (k == int64_t{1}) {
          return al_list("rt_wasm_vref1", al_list(al_head(ra)), j, nullptr);
        } else {
          return rtj;
        }
      } else if ((k == int64_t{0}) &&
        al_equal(al_get(uc, hv), int64_t{1}) &&
        al_equal(al_get(uc, sv), int64_t{3})) {
        const auto braw_nm = xa_be_wasm_dm_raw_sub_chain(f1, sv, bc_nm, bmap, uc);
        const auto ljr = al_if(al_is_null(braw_nm), [&]() { return nullptr; }, [&]() { return xa_be_wasm_dm_load_jump(al_get(bmap, braw_nm), uc); });
        if ((!al_is_null(ljr)) &&
          al_equal(al_nth(int64_t{0}, ljr), v) &&
          al_equal(al_nth(int64_t{1}, ljr), int64_t{3}) &&
          al_equal(al_nth(int64_t{2}, ljr), j)) {
          return rtj;
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Prefix length before `cn`: drops a trailing single-use `(= (cn b1) (l.eq sv 104))` left by AIR-L local-b1 GVN.
// local
[[nodiscard]] AlVal xa_be_wasm_dm_trim_cn(auto insts, auto ni, auto cn, auto uc) {
  if ((ni >= int64_t{1}) &&
    al_equal(xa_be_wasm_gd_dst(xa_air_v_inst_at(insts, al_fx_sub(ni, int64_t{1}))), cn) &&
    al_equal(al_get(uc, cn), int64_t{1})) {
    return al_fx_sub(ni, int64_t{1});
  } else {
    return ni;
  }
}

/// Construct rewritten block ending with `(= (rv val) (call.rt (sym rnm) args...))` and `(jump (blk-ref j (rv . extra)))`.
// local
[[nodiscard]] AlVal xa_be_wasm_dm_mk_blk(auto b, auto p0, auto rv, auto rnm, auto args, auto j, auto ex, auto tsrc) {
  const auto p1 = al_cons(xa_air_mk_inst(
    al_list(al_list(rv, "val")),
    "call.rt",
    al_cons(al_list(al_sym("imm-sym"), rnm), args),
    nullptr,
    tsrc,
    nullptr
  ), p0);
  return xa_air_mk_blk(
    xa_air_blk_id(b),
    xa_air_blk_name(b),
    xa_air_blk_params(b),
    xa_air_list_to_vec(al_reverse(p1)),
    xa_air_mk_term(
      "jump",
      al_list(al_list(al_sym("blk-ref"), j, al_cons(al_list(al_sym("var"), rv), ex))),
      tsrc,
      nullptr
    ),
    xa_air_blk_attrs(b)
  );
}

/// Pass 1 of diamond outlining: collapse fast `vref`/`vref0`, full `vec-ref`/`vec-len`, and `strbuf-push-*` diamonds.
// local
[[nodiscard]] AlVal xa_be_wasm_dm_pass1(auto blks, auto bi, auto nb, auto bmap, auto uc, auto icm, auto s104m, auto vbitsm, auto usarm, auto fixm, auto vt, auto nid, auto acc) {
  if (bi >= nb) {
    return al_list(xa_air_list_to_vec(al_reverse(acc)), vt, nid);
  } else {
    const auto b = xa_air_v_blk_at(blks, bi);
    const auto insts = xa_air_blk_insts(b);
    const auto ni = xa_air_v_ninsts(insts);
    const auto tm = xa_air_blk_term(b);
    const auto ta = al_if(((!al_is_null(tm)) && al_equal(al_str(xa_air_term_op(tm)), "br")), [&]() { return xa_air_term_args(tm); }, [&]() { return nullptr; });
    const auto br_ok = ((xa_list_len(ta) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, ta)), al_sym("var")) &&
      al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, ta))) &&
      al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, ta))));
    const auto cn = al_if(al_truthy(br_ok), [&]() { return xa_air_v_op_arg1(al_nth(int64_t{0}, ta)); }, [&]() { return nullptr; });
    const auto t1 = al_if(al_truthy(br_ok), [&]() { return al_nth(int64_t{1}, al_nth(int64_t{1}, ta)); }, [&]() { return nullptr; });
    const auto f1 = al_if(al_truthy(br_ok), [&]() { return al_nth(int64_t{1}, al_nth(int64_t{2}, ta)); }, [&]() { return nullptr; });
    const auto tsrc = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_src(tm); });
    const auto sbm = al_if(al_truthy(br_ok), [&]() { return xa_be_wasm_dm_match_sbpush(insts, ni, cn, t1, f1, bmap, uc, icm, vbitsm, usarm, fixm); }, [&]() { return nullptr; });
    const auto tt = al_if((al_truthy(br_ok) && al_is_null(sbm)), [&]() { return xa_be_wasm_gd_tag_tail(insts, ni); }, [&]() { return nullptr; });
    const auto t5m = [&]() -> AlVal {
      if ((!al_is_null(tt)) &&
        al_equal(al_nth(int64_t{3}, tt), cn) &&
        (al_nth(int64_t{4}, tt) == int64_t{5})) {
        return xa_be_wasm_dm_match_tag5_vec(al_nth(int64_t{0}, tt), t1, f1, bmap, uc, icm);
      } else {
        return nullptr;
      }
    }();
    const auto lj1 = al_if((al_truthy(br_ok) && al_is_null(sbm) && al_is_null(t5m)), [&]() { return xa_be_wasm_dm_load_jump(al_get(bmap, t1), uc); }, [&]() { return nullptr; });
    const auto rtj = al_if((!al_is_null(lj1)), [&]() { return xa_be_wasm_dm_rt_jump(al_get(bmap, f1), uc); }, [&]() { return nullptr; });
    const auto lj2 = al_if(((!al_is_null(lj1)) && al_is_null(rtj)), [&]() { return xa_be_wasm_dm_load_jump(al_get(bmap, f1), uc); }, [&]() { return nullptr; });
    const auto fr = xa_be_wasm_gd_fresh("__wdm_", vt, uc, nid);
    const auto rv = al_head(fr);
    const auto nid1 = al_tail(fr);
    if (!al_is_null(sbm)) {
      return xa_be_wasm_dm_pass1(
        blks,
        al_fx_add(bi, int64_t{1}),
        nb,
        bmap,
        uc,
        icm,
        s104m,
        vbitsm,
        usarm,
        fixm,
        al_put(vt, rv, al_list(rv, "val", nullptr)),
        nid1,
        al_cons(xa_be_wasm_dm_mk_blk(
          b,
          xa_be_wasm_gd_prefix_rev(
            insts,
            int64_t{0},
            al_fx_sub(ni, al_nth(int64_t{0}, sbm)),
            nullptr
          ),
          rv,
          al_nth(int64_t{1}, sbm),
          al_nth(int64_t{2}, sbm),
          al_nth(int64_t{3}, sbm),
          al_nth(int64_t{4}, sbm),
          tsrc
        ), acc)
      );
    } else if (!al_is_null(t5m)) {
      const auto p0 = xa_be_wasm_gd_keep_tail(
        insts,
        ni,
        al_nth(int64_t{1}, tt),
        al_nth(int64_t{2}, tt),
        al_nth(int64_t{3}, tt),
        uc,
        xa_be_wasm_gd_prefix_rev(insts, int64_t{0}, al_fx_sub(ni, int64_t{3}), nullptr)
      );
      return xa_be_wasm_dm_pass1(
        blks,
        al_fx_add(bi, int64_t{1}),
        nb,
        bmap,
        uc,
        icm,
        s104m,
        vbitsm,
        usarm,
        fixm,
        al_put(vt, rv, al_list(rv, "val", nullptr)),
        nid1,
        al_cons(xa_be_wasm_dm_mk_blk(
          b,
          p0,
          rv,
          al_nth(int64_t{0}, t5m),
          al_nth(int64_t{1}, t5m),
          al_nth(int64_t{2}, t5m),
          nullptr,
          tsrc
        ), acc)
      );
    } else if ((!al_is_null(lj1)) &&
      (!al_is_null(rtj)) &&
      al_is_null(al_nth(int64_t{3}, rtj)) &&
      al_equal(al_get(s104m, cn), al_nth(int64_t{0}, lj1)) &&
      al_equal(al_nth(int64_t{0}, rtj), "rt_b_vec_ref") &&
      (xa_list_len(al_nth(int64_t{1}, rtj)) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_head(al_nth(int64_t{1}, rtj))), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_head(al_nth(int64_t{1}, rtj))), al_nth(int64_t{0}, lj1)) &&
      al_equal(al_nth(int64_t{2}, rtj), al_nth(int64_t{2}, lj1)) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, al_nth(int64_t{1}, rtj))), al_sym("var")) &&
      al_truthy([&]() -> AlVal {
        const auto k = al_get(icm, xa_air_v_op_arg1(al_nth(int64_t{1}, al_nth(int64_t{1}, rtj))));
        return ((!al_is_null(k)) &&
          (k >= int64_t{1}) &&
          al_equal(al_nth(int64_t{1}, lj1), al_fx_add(int64_t{11}, al_fx_mul(int64_t{8}, k))));
      }())) {
      const auto k = al_get(icm, xa_air_v_op_arg1(al_nth(int64_t{1}, al_nth(int64_t{1}, rtj))));
      return xa_be_wasm_dm_pass1(
        blks,
        al_fx_add(bi, int64_t{1}),
        nb,
        bmap,
        uc,
        icm,
        s104m,
        vbitsm,
        usarm,
        fixm,
        al_put(vt, rv, al_list(rv, "val", nullptr)),
        nid1,
        al_cons(xa_be_wasm_dm_mk_blk(
          b,
          xa_be_wasm_gd_prefix_rev(
            insts,
            int64_t{0},
            xa_be_wasm_dm_trim_cn(insts, ni, cn, uc),
            nullptr
          ),
          rv,
          ((k == int64_t{1}) ? "rt_wasm_vref1" : "rt_b_vec_ref"),
          al_if((k == int64_t{1}), [&]() { return al_list(al_head(al_nth(int64_t{1}, rtj))); }, [&]() { return al_nth(int64_t{1}, rtj); }),
          al_nth(int64_t{2}, lj1),
          nullptr,
          tsrc
        ), acc)
      );
    } else if ((!al_is_null(lj1)) &&
      (!al_is_null(lj2)) &&
      al_equal(al_nth(int64_t{0}, lj1), al_get(s104m, cn)) &&
      al_equal(al_nth(int64_t{0}, lj2), al_nth(int64_t{0}, lj1)) &&
      al_equal(al_nth(int64_t{2}, lj1), al_nth(int64_t{2}, lj2)) &&
      al_equal(al_nth(int64_t{1}, lj1), int64_t{11}) &&
      al_equal(al_nth(int64_t{1}, lj2), int64_t{3})) {
      return xa_be_wasm_dm_pass1(
        blks,
        al_fx_add(bi, int64_t{1}),
        nb,
        bmap,
        uc,
        icm,
        s104m,
        vbitsm,
        usarm,
        fixm,
        al_put(vt, rv, al_list(rv, "val", nullptr)),
        nid1,
        al_cons(xa_be_wasm_dm_mk_blk(
          b,
          xa_be_wasm_gd_prefix_rev(
            insts,
            int64_t{0},
            xa_be_wasm_dm_trim_cn(insts, ni, cn, uc),
            nullptr
          ),
          rv,
          "rt_wasm_vref0",
          al_list(al_list(al_sym("var"), al_nth(int64_t{0}, lj1))),
          al_nth(int64_t{2}, lj1),
          nullptr,
          tsrc
        ), acc)
      );
    } else {
      return xa_be_wasm_dm_pass1(
        blks,
        al_fx_add(bi, int64_t{1}),
        nb,
        bmap,
        uc,
        icm,
        s104m,
        vbitsm,
        usarm,
        fixm,
        vt,
        nid,
        al_cons(b, acc)
      );
    }
  }
}

/// Pass 2 of diamond outlining: collapse known-vec `sub == 104` `vec-len` diamonds once `is104` has no external uses.
// local
[[nodiscard]] AlVal xa_be_wasm_dm_pass2(auto blks, auto bi, auto nb, auto entry, auto bmap, auto uc, auto in_cnt, auto vt, auto nid, auto acc) {
  if (bi >= nb) {
    return al_list(xa_air_list_to_vec(al_reverse(acc)), vt, nid);
  } else {
    const auto b = xa_air_v_blk_at(blks, bi);
    const auto insts = xa_air_blk_insts(b);
    const auto ni = xa_air_v_ninsts(insts);
    const auto tm = xa_air_blk_term(b);
    const auto ta = al_if(((!al_is_null(tm)) && al_equal(al_str(xa_air_term_op(tm)), "br")), [&]() { return xa_air_term_args(tm); }, [&]() { return nullptr; });
    const auto hit = [&]() -> AlVal {
      if ((ni >= int64_t{3}) &&
        (xa_list_len(ta) == int64_t{3}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, ta)), al_sym("var")) &&
        al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, ta))) &&
        al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, ta)))) {
        const auto i0 = xa_air_v_inst_at(insts, al_fx_sub(ni, int64_t{3}));
        const auto i1 = xa_air_v_inst_at(insts, al_fx_sub(ni, int64_t{2}));
        const auto i2 = xa_air_v_inst_at(insts, al_fx_sub(ni, int64_t{1}));
        const auto hv = xa_be_wasm_gd_dst(i0);
        const auto sv = xa_be_wasm_gd_dst(i1);
        const auto c1 = xa_be_wasm_gd_dst(i2);
        const auto a0 = xa_air_inst_args(i0);
        const auto a1 = xa_air_inst_args(i1);
        const auto a2 = xa_air_inst_args(i2);
        const auto braw_nm = al_nth(int64_t{1}, al_nth(int64_t{2}, ta));
        const auto b104 = al_get(bmap, al_nth(int64_t{1}, al_nth(int64_t{1}, ta)));
        const auto braw = al_get(bmap, braw_nm);
        const auto j = [&]() -> AlVal {
          if ((!al_is_null(b104)) &&
            (!al_is_null(xa_air_blk_term(b104))) &&
            al_equal(al_str(xa_air_term_op(xa_air_blk_term(b104))), "jump")) {
            return al_nth(int64_t{1}, al_head(xa_air_term_args(xa_air_blk_term(b104))));
          } else {
            return nullptr;
          }
        }();
        if (al_truthy(hv) &&
          al_truthy(sv) &&
          al_truthy(c1) &&
          al_truthy(j) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, ta)), c1) &&
          (!(al_equal(braw_nm, entry))) &&
          al_equal(al_get(in_cnt, braw_nm), int64_t{1}) &&
          al_equal(al_get(uc, hv), int64_t{2}) &&
          al_equal(al_get(uc, sv), int64_t{1}) &&
          al_equal(al_get(uc, c1), int64_t{1}) &&
          al_equal(al_str(xa_air_inst_op(i0)), "l.load") &&
          (xa_list_len(a0) == int64_t{3}) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a0)), "i64") &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a0)), al_sym("var")) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, a0)), al_sym("imm-i")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, a0)), int64_t{-5}) &&
          al_equal(al_str(xa_air_inst_op(i1)), "l.and") &&
          (xa_list_len(a1) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a1)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a1)), hv) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a1)), al_sym("imm-i")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a1)), int64_t{248}) &&
          al_equal(al_str(xa_air_inst_op(i2)), "l.eq") &&
          (xa_list_len(a2) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, a2)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, a2)), sv) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, a2)), al_sym("imm-i")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, a2)), int64_t{104}) &&
          al_truthy(xa_be_wasm_dm_veclen_arms_p(
            b104,
            braw,
            xa_air_v_op_arg1(al_nth(int64_t{1}, a0)),
            hv,
            j,
            uc
          ))) {
          return al_cons(xa_air_v_op_arg1(al_nth(int64_t{1}, a0)), j);
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }();
    if (!al_is_null(hit)) {
      const auto fr = xa_be_wasm_gd_fresh("__wdm_", vt, uc, nid);
      const auto rv = al_head(fr);
      return xa_be_wasm_dm_pass2(
        blks,
        al_fx_add(bi, int64_t{1}),
        nb,
        entry,
        bmap,
        uc,
        in_cnt,
        al_put(vt, rv, al_list(rv, "val", nullptr)),
        al_tail(fr),
        al_cons(xa_be_wasm_dm_mk_blk(
          b,
          xa_be_wasm_gd_prefix_rev(insts, int64_t{0}, al_fx_sub(ni, int64_t{3}), nullptr),
          rv,
          "rt_b_vec_len",
          al_list(al_list(al_sym("var"), al_head(hit))),
          al_tail(hit),
          nullptr,
          xa_air_term_src(tm)
        ), acc)
      );
    } else {
      return xa_be_wasm_dm_pass2(
        blks,
        al_fx_add(bi, int64_t{1}),
        nb,
        entry,
        bmap,
        uc,
        in_cnt,
        vt,
        nid,
        al_cons(b, acc)
      );
    }
  }
}

/// Apply compact Wasm32 fast/slow diamond outlining across all functions in `fns`.
[[nodiscard]] AlVal xa_be_wasm_diet_diamonds_fns(auto fns, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    const auto fn = al_head(fns);
    const auto blks0 = xa_air_fn_blocks(fn);
    const auto nb = xa_air_v_nblks(blks0);
    return xa_be_wasm_diet_diamonds_fns(
      al_tail(fns),
      al_cons([&]() -> AlVal {
        if (nb <= int64_t{1}) {
          return fn;
        } else {
          const auto sc0 = xa_be_wasm_gd_scan_blks(blks0, int64_t{0}, nb, AlMap{}, AlMap{});
          const auto dm0 = xa_be_wasm_dm_scan_blks(
            blks0,
            int64_t{0},
            nb,
            AlMap{},
            AlMap{},
            AlMap{},
            AlMap{},
            AlMap{},
            AlMap{},
            AlMap{}
          );
          const auto vt0 = [&]() -> AlVal {
            const auto v = xa_air_fn_valtbl(fn);
            if (al_is_null(v)) {
              return AlMap{};
            } else {
              return v;
            }
          }();
          const auto r1 = xa_be_wasm_dm_pass1(
            blks0,
            int64_t{0},
            nb,
            al_head(sc0),
            al_tail(sc0),
            al_nth(int64_t{0}, dm0),
            al_nth(int64_t{3}, dm0),
            al_nth(int64_t{4}, dm0),
            al_nth(int64_t{5}, dm0),
            al_nth(int64_t{6}, dm0),
            vt0,
            int64_t{0},
            nullptr
          );
          const auto blks1 = al_nth(int64_t{0}, r1);
          const auto sc1 = xa_be_wasm_gd_scan_blks(blks1, int64_t{0}, nb, AlMap{}, AlMap{});
          const auto in1 = xa_be_wasm_gd_pred_counts(blks1, int64_t{0}, nb, AlMap{});
          const auto entry = xa_air_blk_name(xa_air_v_blk_at(blks1, int64_t{0}));
          const auto r2 = xa_be_wasm_dm_pass2(
            blks1,
            int64_t{0},
            nb,
            entry,
            al_head(sc1),
            al_tail(sc1),
            in1,
            al_nth(int64_t{1}, r1),
            al_nth(int64_t{2}, r1),
            nullptr
          );
          return xa_air_mk_fn(
            xa_air_fn_name(fn),
            xa_air_fn_params(fn),
            xa_air_fn_rets(fn),
            xa_air_fn_effects(fn),
            xa_air_fn_caps(fn),
            al_nth(int64_t{0}, r2),
            al_nth(int64_t{1}, r2),
            xa_air_fn_valord(fn),
            xa_air_fn_blkidx(fn),
            xa_air_fn_attrs(fn)
          );
        }
      }(), acc)
    );
  }
}

/// Merge linear jump chain starting from `head-b` (currently at `cur-b`) into `(cons merged-blk consumed-set)`.
// local
[[nodiscard]] AlVal xa_be_wasm_gd_merge_chain(auto head_b, auto cur_b, auto entry, auto bmap, auto in_cnt, auto emitted, auto consumed, auto irev) {
  const auto tm = xa_air_blk_term(cur_b);
  const auto ta = al_if(((!al_is_null(tm)) && al_equal(al_str(xa_air_term_op(tm)), "jump")), [&]() { return xa_air_term_args(tm); }, [&]() { return nullptr; });
  const auto tn = [&]() -> AlVal {
    if ((xa_list_len(ta) == int64_t{1}) &&
      al_eq(al_head(al_head(ta)), al_sym("blk-ref")) &&
      al_is_null(al_nth(int64_t{2}, al_head(ta)))) {
      return al_nth(int64_t{1}, al_head(ta));
    } else {
      return nullptr;
    }
  }();
  const auto tb = [&]() -> AlVal {
    if ((!al_is_null(tn)) &&
      (!(al_equal(tn, entry))) &&
      (!(al_equal(tn, xa_air_blk_name(cur_b)))) &&
      (!(al_equal(tn, xa_air_blk_name(head_b)))) &&
      al_is_null(al_get(emitted, tn)) &&
      al_is_null(al_get(consumed, tn)) &&
      al_equal(al_get(in_cnt, tn), int64_t{1})) {
      return al_get(bmap, tn);
    } else {
      return nullptr;
    }
  }();
  if ((!al_is_null(tb)) &&
    al_is_null(xa_air_blk_params(tb)) &&
    (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(tb), "handler"))))) {
    const auto tis = xa_air_blk_insts(tb);
    const auto irev1 = xa_be_wasm_gd_prefix_rev(tis, int64_t{0}, xa_air_v_ninsts(tis), irev);
    return xa_be_wasm_gd_merge_chain(
      head_b,
      tb,
      entry,
      bmap,
      in_cnt,
      emitted,
      al_put(consumed, tn, true),
      irev1
    );
  } else {
    return al_cons(xa_air_mk_blk(
      xa_air_blk_id(head_b),
      xa_air_blk_name(head_b),
      xa_air_blk_params(head_b),
      xa_air_list_to_vec(al_reverse(irev)),
      tm,
      xa_air_blk_attrs(head_b)
    ), consumed);
  }
}

/// Filter `blks[bi..nb-1]` to reachable non-consumed blocks and merge single-predecessor jump chains.
[[nodiscard]] AlVal xa_be_wasm_gd_prune_merge(auto blks, auto bi, auto nb, auto entry, auto reach, auto bmap, auto in_cnt, auto emitted, auto consumed, auto acc) {
  if (bi >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto b = xa_air_v_blk_at(blks, bi);
    const auto bn = xa_air_blk_name(b);
    if (al_is_null(al_get(reach, bn)) || (!(al_is_null(al_get(consumed, bn))))) {
      return xa_be_wasm_gd_prune_merge(
        blks,
        al_fx_add(bi, int64_t{1}),
        nb,
        entry,
        reach,
        bmap,
        in_cnt,
        emitted,
        consumed,
        acc
      );
    } else {
      const auto is = xa_air_blk_insts(b);
      const auto pr = xa_be_wasm_gd_merge_chain(
        b,
        b,
        entry,
        bmap,
        in_cnt,
        al_put(emitted, bn, true),
        consumed,
        xa_be_wasm_gd_prefix_rev(is, int64_t{0}, xa_air_v_ninsts(is), nullptr)
      );
      return xa_be_wasm_gd_prune_merge(
        blks,
        al_fx_add(bi, int64_t{1}),
        nb,
        entry,
        reach,
        bmap,
        in_cnt,
        al_put(emitted, bn, true),
        al_tail(pr),
        al_cons(al_head(pr), acc)
      );
    }
  }
}

/// True when no other loop header in `hs` lies strictly inside `(lh, le]`.
[[nodiscard]] AlVal xa_be_wasm_lh_innermost_p(auto hs, auto lh, auto le) {
  if (al_is_null(hs)) {
    return true;
  } else if ((al_head(hs) > lh) && (al_head(hs) <= le)) {
    return nullptr;
  } else {
    return xa_be_wasm_lh_innermost_p(al_tail(hs), lh, le);
  }
}

/// Try to match a fused 2x128-bit `v.load`/`v.store` pair at `(bi, ii)` against loop counter `iv-nm`, updating `cands`.
[[nodiscard]] AlVal xa_be_wasm_lh_match_vpair(auto insts, auto ii, auto n, auto bi, auto is_body, auto iv_nm, auto defs, auto hpm, auto inv_map, auto valtbl, auto aff, auto sar3, auto vp_pos, auto cands) {
  const auto key = al_fx_add(al_fx_mul(bi, int64_t{4294967296LL}), ii);
  if ((al_fx_add(ii, int64_t{1}) >= n) || al_is_null(vp_pos) || al_is_null(al_get(vp_pos, key))) {
    return nullptr;
  } else {
    const auto ins0 = xa_air_v_inst_at(insts, ii);
    const auto ins1 = xa_air_v_inst_at(insts, al_fx_add(ii, int64_t{1}));
    const auto op0 = al_str(xa_air_inst_op(ins0));
    const auto op1 = al_str(xa_air_inst_op(ins1));
    if (!(al_equal(op0, op1) && (al_equal(op0, "v.load") || al_equal(op0, "v.store")))) {
      return nullptr;
    } else {
      const auto a0 = xa_air_inst_args(ins0);
      const auto a1 = xa_air_inst_args(ins1);
      const auto bop0 = al_nth(int64_t{1}, a0);
      const auto oop0 = al_nth(int64_t{2}, a0);
      const auto bop1 = al_nth(int64_t{1}, a1);
      const auto oop1 = al_nth(int64_t{2}, a1);
      const auto v128_ok = [&]() -> AlVal {
        if (al_equal(op0, "v.load")) {
          return al_and(
            xa_be_wasm_v128_ty_p(xa_air_v_dst_type(al_head(xa_air_inst_dsts(ins0)))),
            [&]() -> AlVal {
              return xa_be_wasm_v128_ty_p(xa_air_v_dst_type(al_head(xa_air_inst_dsts(ins1))));
            }
          );
        } else {
          return al_and(
            xa_be_wasm_v128_ty_p(xa_air_v_op_type(al_nth(int64_t{3}, a0), valtbl)),
            [&]() -> AlVal {
              return xa_be_wasm_v128_ty_p(xa_air_v_op_type(al_nth(int64_t{3}, a1), valtbl));
            }
          );
        }
      }();
      if (!(al_truthy(v128_ok) &&
        al_equal(bop0, bop1) &&
        al_eq(xa_air_v_op_tag(bop0), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(oop0), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(oop1), al_sym("var")))) {
        return nullptr;
      } else {
        const auto bsym = xa_air_v_op_arg1(bop0);
        const auto bnm = al_str(bsym);
        const auto onm0 = al_str(xa_air_v_op_arg1(oop0));
        const auto onm1 = al_str(xa_air_v_op_arg1(oop1));
        const auto m0 = xa_be_wasm_lh_match_idx(onm0, int64_t{1}, int64_t{0}, iv_nm, aff, sar3);
        const auto m1 = xa_be_wasm_lh_match_idx(onm1, int64_t{1}, int64_t{0}, iv_nm, aff, sar3);
        if ((!al_is_null(m0)) &&
          (!al_is_null(m1)) &&
          (al_head(m0) == al_head(m1)) &&
          (al_tail(m1) == (al_tail(m0) + int64_t{16})) &&
          al_truthy(xa_be_wasm_lh_inv_p(bnm, defs, hpm, inv_map))) {
          const auto sh = al_head(m0);
          const auto k = al_tail(m0);
          const auto e = (k + int64_t{32});
          const auto ck = al_cat(bnm, al_cat(al_bytes_byte(int64_t{0}), al_cat("1:", al_str(sh))));
          const auto prev = al_get(cands, ck);
          const auto ent = [&]() -> AlVal {
            if (al_is_null(prev)) {
              return al_list(bsym, int64_t{1}, sh, k, e, nullptr, is_body, al_list(key));
            } else {
              return al_list(
                bsym,
                int64_t{1},
                sh,
                al_if((k < al_nth(int64_t{3}, prev)), [&]() { return k; }, [&]() { return al_nth(int64_t{3}, prev); }),
                al_if((e > al_nth(int64_t{4}, prev)), [&]() { return e; }, [&]() { return al_nth(int64_t{4}, prev); }),
                al_nth(int64_t{5}, prev),
                al_or(al_nth(int64_t{6}, prev), [&]() -> AlVal { return is_body; }),
                al_cons(key, al_nth(int64_t{7}, prev))
              );
            }
          }();
          return al_put(cands, ck, ent);
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Collect all eligible `l.loadx`/`l.storex`/32B-`vpair` candidates across blocks `bi..le` for guarded hoisting.
[[nodiscard]] AlVal xa_be_wasm_lh_collect_all_blks(auto blks, auto bi, auto le, auto iv_nm, auto defs, auto hpm, auto inv_map, auto valtbl, auto aff, auto sar3, auto vp_pos, auto cands) {
  if (bi > le) {
    return cands;
  } else {
    const auto insts = xa_air_blk_insts(xa_air_v_blk_at(blks, bi));
    const auto c2 = xa_be_wasm_lh_collect_insts(
      insts,
      int64_t{0},
      xa_air_v_ninsts(insts),
      bi,
      true,
      iv_nm,
      defs,
      hpm,
      inv_map,
      valtbl,
      aff,
      sar3,
      vp_pos,
      cands
    );
    return xa_be_wasm_lh_collect_all_blks(
      blks,
      al_fx_add(bi, int64_t{1}),
      le,
      iv_nm,
      defs,
      hpm,
      inv_map,
      valtbl,
      aff,
      sar3,
      vp_pos,
      c2
    );
  }
}

/// Commit valid candidate spans from `cands` into `(list skip vp-skip hoist-list)` for a loop.
[[nodiscard]] AlVal xa_be_wasm_lh_commit_v(auto cks, auto cands, auto iv_sym, auto lim_op, auto step, auto le_p, auto skip, auto vp_skip, auto hacc) {
  if (al_is_null(cks)) {
    return al_list(skip, vp_skip, hacc);
  } else {
    const auto e = al_get(cands, al_head(cks));
    const auto lo = al_nth(int64_t{3}, e);
    const auto hi = al_nth(int64_t{4}, e);
    if (al_truthy(al_nth(int64_t{6}, e)) &&
      (lo >= int64_t{-2147483648}) &&
      (hi <= int64_t{2147483647}) &&
      ((hi - lo) <= int64_t{4096}) &&
      (hi > lo)) {
      return xa_be_wasm_lh_commit_v(
        al_tail(cks),
        cands,
        iv_sym,
        lim_op,
        step,
        le_p,
        xa_be_wasm_lh_mark_skip(al_nth(int64_t{5}, e), skip),
        xa_be_wasm_lh_mark_skip(al_nth(int64_t{7}, e), vp_skip),
        al_cons(al_list(
          al_nth(int64_t{0}, e),
          iv_sym,
          lim_op,
          al_nth(int64_t{1}, e),
          al_nth(int64_t{2}, e),
          step,
          lo,
          hi,
          le_p
        ), hacc)
      );
    } else {
      return xa_be_wasm_lh_commit_v(
        al_tail(cks),
        cands,
        iv_sym,
        lim_op,
        step,
        le_p,
        skip,
        vp_skip,
        hacc
      );
    }
  }
}

/// Plan Mode 1 (trapping preheader) or Mode 2 (non-trapping guarded fast/slow split) hoisting for one validated loop.
[[nodiscard]] AlVal xa_be_wasm_lh_plan_loop(auto blks, auto lh, auto le, auto body_bi, auto bidx, auto all_hs, auto iv_sym, auto iv_nm, auto lim_norm, auto step, auto le_p, auto trap_ok, auto ninsts, auto defs, auto hpm, auto inv_map, auto valtbl, auto aff, auto sar3, auto vp_pos, auto skip, auto vp_skip, auto lhoist, auto ghoist) {
  const auto cm1 = [&]() -> AlVal {
    if (al_truthy(trap_ok)) {
      const auto c1 = xa_be_wasm_lh_collect_chain(
        blks,
        body_bi,
        lh,
        le,
        bidx,
        iv_nm,
        defs,
        hpm,
        inv_map,
        valtbl,
        aff,
        xa_be_wasm_lh_sar3_zero(al_map_keys(sar3), sar3, AlMap{}),
        vp_pos,
        AlMap{}
      );
      return xa_be_wasm_lh_commit_v(
        al_map_keys(c1),
        c1,
        iv_sym,
        lim_norm,
        step,
        le_p,
        skip,
        vp_skip,
        nullptr
      );
    } else {
      return nullptr;
    }
  }();
  if ((!al_is_null(cm1)) && (!(al_is_null(al_nth(int64_t{2}, cm1))))) {
    return al_list(
      al_nth(int64_t{0}, cm1),
      al_nth(int64_t{1}, cm1),
      al_put(lhoist, lh, al_nth(int64_t{2}, cm1)),
      ghoist
    );
  } else if (al_truthy(xa_be_wasm_lh_innermost_p(all_hs, lh, le)) && (ninsts <= int64_t{80})) {
    const auto c2 = xa_be_wasm_lh_collect_all_blks(
      blks,
      al_fx_add(lh, int64_t{1}),
      le,
      iv_nm,
      defs,
      hpm,
      inv_map,
      valtbl,
      aff,
      sar3,
      vp_pos,
      AlMap{}
    );
    const auto cm2 = xa_be_wasm_lh_commit_v(
      al_map_keys(c2),
      c2,
      iv_sym,
      lim_norm,
      step,
      le_p,
      AlMap{},
      AlMap{},
      nullptr
    );
    if (al_is_null(al_nth(int64_t{2}, cm2))) {
      return al_list(skip, vp_skip, lhoist, ghoist);
    } else {
      return al_list(
        skip,
        vp_skip,
        lhoist,
        al_put(ghoist, lh, al_list(al_nth(int64_t{2}, cm2), al_nth(int64_t{0}, cm2), al_nth(int64_t{1}, cm2)))
      );
    }
  } else {
    return al_list(skip, vp_skip, lhoist, ghoist);
  }
}

/// Merge all keys `ks` from map `src` into map `dst` (with value `t`).
[[nodiscard]] AlVal xa_be_wasm_lh_merge_map(auto ks, auto src, auto dst) {
  if (al_is_null(ks)) {
    return dst;
  } else {
    const auto k = al_head(ks);
    return xa_be_wasm_lh_merge_map(
      al_tail(ks),
      src,
      al_if(al_is_null(al_get(src, k)), [&]() { return dst; }, [&]() { return al_put(dst, k, true); })
    );
  }
}

/// Emit non-trapping `oob_lo | oob_hi` check for one entry in `hlst` (`tb` holds precomputed `iv_max`).
// local
[[nodiscard]] AlVal xa_be_wasm_ghoist_emit_one_chk(auto ent, auto iv_op, auto tb, auto fx, auto mc, auto acc, auto first_p) {
  const auto base_op = al_list(al_sym("var"), al_nth(int64_t{0}, ent));
  const auto sc = al_nth(int64_t{3}, ent);
  const auto sh = al_nth(int64_t{4}, ent);
  const auto lo = al_nth(int64_t{6}, ent);
  const auto span = (al_nth(int64_t{7}, ent) - lo);
  const auto r0 = xa_be_wasm_op(base_op, int64_t{126}, nullptr, fx, mc, acc);
  const auto r1 = xa_be_wasm_op(iv_op, int64_t{126}, nullptr, fx, al_tail(r0), al_head(r0));
  const auto a1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = xa_be_wasm_lhoist_scale(sc, sh, al_head(r1));
    [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_op(int64_t{124}, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_i64_const((lo - int64_t{4096}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_obj_wasm_op(int64_t{124}, _x_th_3);
    return xa_be_wasm_chk_limit_fx(span, fx, _x_th_4);
  }();
  const auto a1b = al_if(al_truthy(first_p), [&]() { return a1; }, [&]() { return xa_obj_wasm_op(int64_t{114}, a1); });
  const auto r2 = xa_be_wasm_op(base_op, int64_t{126}, nullptr, fx, al_tail(r1), a1b);
  const auto a2 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = xa_obj_wasm_local_get(tb, al_head(r2));
    [[maybe_unused]] const auto _x_th_2 = xa_be_wasm_lhoist_scale(sc, sh, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_op(int64_t{124}, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_obj_wasm_i64_const((lo - int64_t{4096}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_obj_wasm_op(int64_t{124}, _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_be_wasm_chk_limit_fx(span, fx, _x_th_5);
    return xa_obj_wasm_op(int64_t{114}, _x_th_6);
  }();
  return al_cons(a2, al_tail(r2));
}

/// Emit OR-ed OOB checks for every hoisted span in `hlst`, leaving `0` iff all spans are in `[4096, g_memlim)`.
// local
[[nodiscard]] AlVal xa_be_wasm_ghoist_emit_chks(auto hlst, auto iv_op, auto tb, auto fx, auto mc, auto acc, auto first_p) {
  if (al_is_null(hlst)) {
    return al_cons(acc, mc);
  } else {
    const auto r = xa_be_wasm_ghoist_emit_one_chk(al_head(hlst), iv_op, tb, fx, mc, acc, first_p);
    return xa_be_wasm_ghoist_emit_chks(
      al_tail(hlst),
      iv_op,
      tb,
      fx,
      al_tail(r),
      al_head(r),
      nullptr
    );
  }
}

/// Emit non-trapping preheader boolean guard (`i32` 1 = all hoisted spans safe for fast loop, 0 = run slow fallback).
[[nodiscard]] AlVal xa_be_wasm_ghoist_emit_guard(auto hlst, auto fx, auto mc, auto acc) {
  const auto e0 = al_head(hlst);
  const auto iv_op = al_list(al_sym("var"), al_nth(int64_t{1}, e0));
  const auto lim_op = al_nth(int64_t{2}, e0);
  const auto step = al_nth(int64_t{5}, e0);
  const auto le_p = al_nth(int64_t{8}, e0);
  const auto is_imm = al_eq(xa_air_v_op_tag(lim_op), al_sym("imm-i"));
  const auto tb = al_get(fx, "tb");
  const auto r0 = xa_be_wasm_op(iv_op, int64_t{126}, nullptr, fx, mc, acc);
  const auto r1 = xa_be_wasm_op(lim_op, int64_t{126}, nullptr, fx, al_tail(r0), al_head(r0));
  const auto a1 = xa_obj_wasm_op((al_truthy(le_p) ? int64_t{87} : int64_t{83}), al_head(r1));
  const auto r2 = xa_be_wasm_op(iv_op, int64_t{126}, nullptr, fx, al_tail(r1), a1);
  const auto a2 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_head(r2);
    [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_i64_const(int64_t{-34359738368LL}, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_op(int64_t{89}, _x_th_2);
    return xa_obj_wasm_op(int64_t{113}, _x_th_3);
  }();
  const auto r3 = [&]() -> AlVal {
    if (al_truthy(is_imm)) {
      return al_cons(a2, al_tail(r2));
    } else {
      const auto rl = xa_be_wasm_op(lim_op, int64_t{126}, nullptr, fx, al_tail(r2), a2);
      return al_cons([&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = al_head(rl);
        [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_i64_const(int64_t{34359738368LL}, _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_op(int64_t{87}, _x_th_2);
        return xa_obj_wasm_op(int64_t{113}, _x_th_3);
      }(), al_tail(rl));
    }
  }();
  const auto a_if = xa_obj_wasm_if(int64_t{127}, al_head(r3));
  const auto rmx = xa_be_wasm_lhoist_push_ivmax(iv_op, lim_op, step, le_p, fx, al_tail(r3), a_if);
  const auto amx = xa_obj_wasm_local_set(tb, al_head(rmx));
  const auto rc = xa_be_wasm_ghoist_emit_chks(hlst, iv_op, tb, fx, al_tail(rmx), amx, true);
  const auto a_end = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_head(rc);
    [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_op(int64_t{69}, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_else(_x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_obj_wasm_i32_const(int64_t{0}, _x_th_3);
    return xa_obj_wasm_end(_x_th_4);
  }();
  return al_cons(a_end, al_tail(rc));
}

/// Emit blocks `cur..end-bi` inside an already-opened innermost `(loop 64)`, preserving `lstack` and `inlif`.
// local
[[nodiscard]] AlVal xa_be_wasm_scfg_emit_range(auto blks, auto cur, auto hdr_bi, auto end_bi, auto nlbl, auto inlif, auto iskip, auto lstack, auto fx, auto mc, auto acc) {
  if (cur > end_bi) {
    return al_list(lstack, acc, mc);
  } else if (!(al_is_null(al_get(iskip, cur)))) {
    return xa_be_wasm_scfg_emit_range(
      blks,
      al_fx_add(cur, int64_t{1}),
      hdr_bi,
      end_bi,
      nlbl,
      inlif,
      iskip,
      lstack,
      fx,
      mc,
      acc
    );
  } else {
    const auto close_b = ((cur > hdr_bi) &&
      al_is_pair(lstack) &&
      al_eq(al_head(al_head(lstack)), al_sym("blk")) &&
      (al_tail(al_head(lstack)) == cur));
    [[maybe_unused]] const auto _chk = [&]() -> AlVal {
      if ((cur > hdr_bi) && (!(al_is_null(al_get(nlbl, cur)))) && (!al_truthy(close_b))) {
        throw std::runtime_error(al_str("xa-be-wasm: misaligned structured block label in guarded loop"));
      } else {
        return true;
      }
    }();
    const auto ls1 = al_if(al_truthy(close_b), [&]() { return al_tail(lstack); }, [&]() { return lstack; });
    const auto a1 = al_if(al_truthy(close_b), [&]() { return xa_obj_wasm_end(acc); }, [&]() { return acc; });
    const auto fx1 = al_put(al_put(fx, "lstack", ls1), "cur-bi", cur);
    const auto il = al_get(inlif, cur);
    const auto r = al_if(al_is_null(il), [&]() { return xa_be_wasm_emit_blk(xa_air_v_blk_at(blks, cur), cur, fx1, mc, a1); }, [&]() { return xa_be_wasm_scfg_emit_inlif(blks, cur, il, fx1, mc, a1); });
    return xa_be_wasm_scfg_emit_range(
      blks,
      al_fx_add(cur, int64_t{1}),
      hdr_bi,
      end_bi,
      nlbl,
      inlif,
      iskip,
      ls1,
      fx,
      al_tail(r),
      al_head(r)
    );
  }
}

/// Emit one innermost `(loop 64 ... end)` for `bi..le` with label stack `ls-base` and function context `fx`.
/// Map `iv-nm` and all zero-offset affine copy aliases of `iv-nm` in `aff` to `tiv32` in `bm`.
// local
[[nodiscard]] AlVal xa_be_wasm_hoist_iv_aliases(auto ks, auto aff, auto iv_nm, auto tiv32, auto bm) {
  if (al_is_null(ks)) {
    return bm;
  } else {
    const auto k = al_head(ks);
    const auto ap = al_get(aff, k);
    return xa_be_wasm_hoist_iv_aliases(
      al_tail(ks),
      aff,
      iv_nm,
      tiv32,
      al_if(((!al_is_null(ap)) && al_equal(al_head(ap), iv_nm) && (al_tail(ap) == int64_t{0})), [&]() { return al_put(bm, k, tiv32); }, [&]() { return bm; })
    );
  }
}

/// Hoist up to 2 unique loop-invariant base pointers from `hlst` into `tb32a`/`tb32b` before entering a fast loop.
// local
[[nodiscard]] AlVal xa_be_wasm_hoist_b32_bases(auto hlst, auto slots, auto bm, auto fx, auto mc, auto acc) {
  if (al_is_null(hlst) || al_is_null(slots)) {
    return al_list(bm, acc, mc);
  } else {
    const auto bsym = al_nth(int64_t{0}, al_head(hlst));
    const auto bnm = al_str(bsym);
    if (!(al_is_null(al_get(bm, bnm)))) {
      return xa_be_wasm_hoist_b32_bases(al_tail(hlst), slots, bm, fx, mc, acc);
    } else {
      const auto r = xa_be_wasm_op(al_list(al_sym("var"), bsym), int64_t{126}, nullptr, fx, mc, acc);
      const auto a1 = xa_obj_wasm_local_set(al_head(slots), xa_obj_wasm_op(int64_t{167}, al_head(r)));
      return xa_be_wasm_hoist_b32_bases(
        al_tail(hlst),
        al_tail(slots),
        al_put(bm, bnm, al_head(slots)),
        fx,
        al_tail(r),
        a1
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_be_wasm_scfg_emit_inner_loop(auto blks, auto bi, auto le, auto nlbl, auto stgts, auto inlif, auto iskip, auto ls_base, auto fx, auto mc, auto acc, auto iv_sym) {
  const auto ls2 = al_cons(al_cons(al_sym("loop"), bi), ls_base);
  const auto a2 = xa_obj_wasm_loop(int64_t{64}, acc);
  const auto iv_r = [&]() -> AlVal {
    if ((!al_is_null(iv_sym)) && (!(al_is_null(al_get(fx, "tiv32"))))) {
      const auto r = xa_be_wasm_op(al_list(al_sym("var"), iv_sym), int64_t{126}, nullptr, fx, mc, a2);
      return al_cons(xa_obj_wasm_local_set(al_get(fx, "tiv32"), xa_obj_wasm_op(int64_t{167}, al_head(r))), al_tail(r));
    } else {
      return al_cons(a2, mc);
    }
  }();
  const auto opn = xa_be_wasm_scfg_open_blks(al_get(stgts, bi), ls2, al_head(iv_r));
  const auto rr = xa_be_wasm_scfg_emit_range(
    blks,
    bi,
    bi,
    le,
    nlbl,
    inlif,
    iskip,
    al_head(opn),
    fx,
    al_tail(iv_r),
    al_tail(opn)
  );
  const auto ls_end = al_nth(int64_t{0}, rr);
  if (al_is_pair(ls_end) &&
    al_eq(al_head(al_head(ls_end)), al_sym("loop")) &&
    (al_tail(al_head(ls_end)) == bi)) {
    return al_cons(xa_obj_wasm_end(al_nth(int64_t{1}, rr)), al_nth(int64_t{2}, rr));
  } else {
    throw std::runtime_error(al_str("xa-be-wasm: misaligned inner loop close in guarded split"));
  }
}

/// Emit a Mode 2 non-trapping guarded fast/slow loop split for innermost loop `bi..le` and close any outer loops at `le`.
[[nodiscard]] AlVal xa_be_wasm_scfg_emit_guarded_loop(auto blks, auto bi, auto le, auto lend, auto nlbl, auto stgts, auto inlif, auto iskip, auto gh, auto ls1, auto fx, auto mc, auto acc) {
  const auto hlst = al_nth(int64_t{0}, gh);
  const auto fskip = al_nth(int64_t{1}, gh);
  const auto fvp = al_nth(int64_t{2}, gh);
  const auto gr = xa_be_wasm_ghoist_emit_guard(hlst, fx, mc, acc);
  const auto ls_if = al_cons(al_cons(al_sym("guard"), bi), ls1);
  const auto a_if = xa_obj_wasm_if(int64_t{64}, al_head(gr));
  const auto sk0 = [&]() -> AlVal {
    const auto s = al_get(fx, "mchk-skip");
    if (al_is_null(s)) {
      return AlMap{};
    } else {
      return s;
    }
  }();
  const auto sk_fast = xa_be_wasm_lh_merge_map(al_map_keys(fskip), fskip, sk0);
  const auto vp0 = [&]() -> AlVal {
    const auto sp = al_get(fx, "mchk-span");
    const auto v = al_if(al_is_null(sp), [&]() { return nullptr; }, [&]() { return al_get(sp, "vp-skip"); });
    if (al_is_null(v)) {
      return AlMap{};
    } else {
      return v;
    }
  }();
  const auto vp_fast = xa_be_wasm_lh_merge_map(al_map_keys(fvp), fvp, vp0);
  const auto can_b32 = (al_is_null(al_get(fx, "b32-map")) &&
    (!(al_is_null(al_get(fx, "tb32a")))) &&
    al_is_pair(hlst));
  const auto hb = [&]() -> AlVal {
    if (al_truthy(can_b32)) {
      return xa_be_wasm_hoist_b32_bases(
        hlst,
        al_list(al_get(fx, "tb32a"), al_get(fx, "tb32b")),
        AlMap{},
        fx,
        al_tail(gr),
        a_if
      );
    } else {
      return al_list(nullptr, a_if, al_tail(gr));
    }
  }();
  const auto iv_sym = al_if(al_truthy(can_b32), [&]() { return al_nth(int64_t{1}, al_head(hlst)); }, [&]() { return nullptr; });
  const auto aff0 = [&]() -> AlVal {
    const auto sp = al_get(fx, "mchk-span");
    if (al_is_null(sp)) {
      return nullptr;
    } else {
      return al_get(sp, "aff");
    }
  }();
  const auto bm1 = [&]() -> AlVal {
    if (al_truthy(can_b32) && (!al_is_null(iv_sym)) && (!(al_is_null(al_get(fx, "tiv32"))))) {
      const auto bm0 = al_put(al_nth(int64_t{0}, hb), al_str(iv_sym), al_get(fx, "tiv32"));
      if (al_is_null(aff0)) {
        return bm0;
      } else {
        return xa_be_wasm_hoist_iv_aliases(
          al_map_keys(aff0),
          aff0,
          al_str(iv_sym),
          al_get(fx, "tiv32"),
          bm0
        );
      }
    } else {
      return al_nth(int64_t{0}, hb);
    }
  }();
  const auto fx_fast0 = al_put(al_put(fx, "mchk-skip", sk_fast), "vp-skip", vp_fast);
  const auto fx_fast = al_if((!al_is_null(bm1)), [&]() { return al_put(fx_fast0, "b32-map", bm1); }, [&]() { return fx_fast0; });
  const auto simd_m = [&]() -> AlVal {
    if (al_truthy(can_b32) &&
      (!(al_truthy(xa_be_wasm_o(mc, "no-simd")))) &&
      (!(al_truthy(xa_be_wasm_o(mc, "compact"))))) {
      return xa_be_wasm_f64x2_match_dist(blks, bi, le, iv_sym, bm1, fx_fast);
    } else {
      return nullptr;
    }
  }();
  const auto pre_r = [&]() -> AlVal {
    if (al_is_null(simd_m)) {
      return al_cons(al_nth(int64_t{1}, hb), al_nth(int64_t{2}, hb));
    } else {
      return xa_be_wasm_emit_f64x2_dist_preloop(
        simd_m,
        fx_fast,
        al_nth(int64_t{2}, hb),
        al_nth(int64_t{1}, hb)
      );
    }
  }();
  const auto rf = xa_be_wasm_scfg_emit_inner_loop(
    blks,
    bi,
    le,
    nlbl,
    stgts,
    inlif,
    iskip,
    ls_if,
    fx_fast,
    al_tail(pre_r),
    al_head(pre_r),
    iv_sym
  );
  const auto rs = xa_be_wasm_scfg_emit_inner_loop(
    blks,
    bi,
    le,
    nlbl,
    stgts,
    inlif,
    iskip,
    ls_if,
    fx,
    al_tail(rf),
    xa_obj_wasm_else(al_head(rf)),
    nullptr
  );
  const auto a_end = xa_obj_wasm_end(al_head(rs));
  const auto cl = xa_be_wasm_scfg_close_loops(le, lend, ls1, a_end);
  return al_list(al_head(cl), al_tail(cl), al_tail(rs));
}

/// Compile one AIR-L fixture function with `mc` and type index `ti`, returning `(list ti locals body)`.
// local
[[nodiscard]] AlVal xa_be_wasm_airl_fx_fn(auto fn, auto ti, auto mc) {
  const auto fx = xa_be_wasm_mk_fx(fn, nullptr, nullptr, nullptr, mc);
  const auto r = xa_be_wasm_emit_body(fn, fx, mc);
  const auto pv = xa_be_wasm_param_vts(xa_air_fn_params(fn), nullptr);
  const auto rv = xa_be_wasm_res_vts(xa_air_fn_rets(fn));
  const auto pp = xa_obj_wasm_pp_body(
    al_reverse(al_head(r)),
    xa_list_len(pv),
    al_reverse(al_get(fx, "ltypes")),
    rv,
    int64_t{0}
  );
  const auto rm = al_put(al_put(AlMap{}, int64_t{0}, int64_t{0}), int64_t{1}, int64_t{1});
  return al_list(
    ti,
    al_nth(int64_t{2}, pp),
    xa_obj_wasm_pp_fix(al_nth(int64_t{0}, pp), rm, al_nth(int64_t{3}, pp), nullptr)
  );
}

/// Compile all AIR-L fixture functions `fs` starting at type `ti` / func `fi`, collecting types, bodies, exports, names.
// local
[[nodiscard]] AlVal xa_be_wasm_airl_fx_loop(auto fs, auto ti, auto fi, auto mc, auto tys, auto fns, auto exps, auto nms) {
  if (al_is_null(fs)) {
    return al_list(al_reverse(tys), al_reverse(fns), al_reverse(exps), al_reverse(nms));
  } else {
    const auto fn = al_head(fs);
    const auto nm = al_str(xa_air_fn_name(fn));
    const auto pv = xa_be_wasm_param_vts(xa_air_fn_params(fn), nullptr);
    const auto rv = xa_be_wasm_res_vts(xa_air_fn_rets(fn));
    return xa_be_wasm_airl_fx_loop(
      al_tail(fs),
      al_fx_add(ti, int64_t{1}),
      al_fx_add(fi, int64_t{1}),
      mc,
      al_cons(al_list(pv, rv), tys),
      al_cons(xa_be_wasm_airl_fx_fn(fn, ti, mc), fns),
      al_cons(al_list(nm, int64_t{0}, fi), exps),
      al_cons(nm, nms)
    );
  }
}

/// CLI entry (`--call xa-be-wasm-airl-fixture-cli -- IN.air OUT.wasm`) lowering an AIR-L module to a runnable `.wasm`.
// effects: (!io !fs)
[[nodiscard]] AlVal xa_be_wasm_airl_fixture_cli() {
  const auto av = xa_obj_cli_after_dd(al_sys_argv());
  const auto pr = xa_air_parse_str(al_read_file(al_nth(int64_t{0}, av)));
  const auto m = [&]() -> AlVal {
    if (al_truthy(xa_air_err_p(pr))) {
      throw std::runtime_error(al_str(al_tail(pr)));
    } else {
      return al_tail(pr);
    }
  }();
  const auto chk = xa_air_verify_mod_opts(m, true);
  const auto fs = [&]() -> AlVal {
    if (al_truthy(al_head(chk))) {
      return xa_air_mod_funcs(m);
    } else {
      throw std::runtime_error(al_str(xa_air_drv_join_errs(al_nth(int64_t{1}, chk), "")));
    }
  }();
  const auto infos = al_put(al_put(AlMap{}, "rt_wasm_oob_trap", sexp(int64_t{0})), "rt_div_zero", sexp(int64_t{1}));
  const auto mc = al_put(al_put(al_put(AlMap{}, "nogc", AlMap{}), "fns", infos), "wo", AlMap{});
  const auto r = xa_be_wasm_airl_fx_loop(
    fs,
    int64_t{1},
    int64_t{2},
    mc,
    al_list(al_list(nullptr, nullptr)),
    nullptr,
    al_list(al_list("memory", int64_t{2}, int64_t{0})),
    al_list("host:div0", "host:trap")
  );
  const auto bytes = xa_obj_wasm_emit(
    al_list(
      al_cons(al_sym("types"), al_nth(int64_t{0}, r)),
      al_cons(al_sym("imports"), al_list(al_list("host", "trap", int64_t{0}), al_list("host", "div0", int64_t{0}))),
      al_cons(al_sym("funcs"), al_nth(int64_t{1}, r)),
      al_cons(al_sym("memory"), al_list(int64_t{2}, int64_t{2})),
      al_cons(al_sym("globals"), xa_be_wasm_globals(int64_t{126976}, int64_t{0}, int64_t{0}, AlMap{})),
      al_cons(al_sym("exports"), al_nth(int64_t{2}, r)),
      al_cons(al_sym("names"), al_nth(int64_t{3}, r))
    )
  );
  (void)(xa_obj_write_file(al_nth(int64_t{1}, av), bytes));
  return int64_t{0};
}

/// Return the shadow-stack slot index of SSA destination `name` when slot-resident, or nil.
[[nodiscard]] AlVal xa_be_wasm_slot_of(auto name, auto fx) {
  const auto srm = al_get(fx, "slot-res");
  if (al_is_null(srm)) {
    return nullptr;
  } else {
    return al_get(srm, name);
  }
}

/// Pre-push `local.get $tsb` ahead of a single-value producer targeting slot-resident slot `sk` (omitted for `__wasm_w<k>`).
[[nodiscard]] AlVal xa_be_wasm_slot_pre(auto sk, auto fx, auto acc) {
  if (al_is_null(sk) || (!(al_is_null(xa_be_wasm_wslot_id(sk, fx))))) {
    return acc;
  } else {
    return xa_obj_wasm_local_get(al_get(fx, "tsb"), acc);
  }
}

/// Store the top-of-stack value (valtype `from`) directly into slot `sk` (`__wasm_w<k>` or pre-pushed `$tsb`) or its local.
[[nodiscard]] AlVal xa_be_wasm_set_pre(auto name, auto sk, auto from, auto fx, auto acc) {
  if (!al_is_null(sk)) {
    const auto wf = xa_be_wasm_wslot_id(sk, fx);
    const auto a1 = xa_be_wasm_conv(from, int64_t{126}, acc);
    if (!al_is_null(wf)) {
      return xa_obj_wasm_call(wf, a1);
    } else {
      return xa_obj_wasm_mem(int64_t{55}, int64_t{3}, al_fx_mul(int64_t{8}, sk), a1);
    }
  } else {
    return xa_obj_wasm_local_set(
      xa_be_wasm_loc(name, fx),
      xa_be_wasm_conv(from, xa_be_wasm_lvt(name, fx), acc)
    );
  }
}

/// Store i64 value already held in Wasm local `src-loc` into destination `name` (direct slot store when slot-resident).
[[nodiscard]] AlVal xa_be_wasm_set_from_local(auto name, auto src_loc, auto fx, auto acc) {
  const auto sk = xa_be_wasm_slot_of(name, fx);
  const auto wf = xa_be_wasm_wslot_id(sk, fx);
  if (!al_is_null(wf)) {
    return xa_obj_wasm_call(wf, xa_obj_wasm_local_get(src_loc, acc));
  } else if (!al_is_null(sk)) {
    return xa_obj_wasm_mem(
      int64_t{55},
      int64_t{3},
      al_fx_mul(int64_t{8}, sk),
      xa_obj_wasm_local_get(src_loc, xa_obj_wasm_local_get(al_get(fx, "tsb"), acc))
    );
  } else {
    return xa_obj_wasm_local_set(
      xa_be_wasm_loc(name, fx),
      xa_be_wasm_conv(
        int64_t{126},
        xa_be_wasm_lvt(name, fx),
        xa_obj_wasm_local_get(src_loc, acc)
      )
    );
  }
}

/// Build set map `param-name -> t` of edge destination parameters.
// local
[[nodiscard]] AlVal xa_be_wasm_edge_pset(auto ps, auto m) {
  if (al_is_null(ps)) {
    return m;
  } else {
    return xa_be_wasm_edge_pset(al_tail(ps), al_put(m, al_head(ps), true));
  }
}

/// Tail-recursively check whether operand worklist `ops` (unfolding treed defs) references any variable name in `pset`.
// local
[[nodiscard]] AlVal xa_be_wasm_edge_uses_any_p(auto ops, auto pset, auto fx) {
  if (al_is_null(ops)) {
    return nullptr;
  } else {
    const auto op = al_head(ops);
    if (al_eq(xa_air_v_op_tag(op), al_sym("var"))) {
      const auto nm = xa_air_v_op_arg1(op);
      if (!(al_is_null(al_get(pset, nm)))) {
        return true;
      } else {
        const auto tr = xa_be_wasm_tree_of(nm, fx);
        return xa_be_wasm_edge_uses_any_p(
          al_if(al_is_null(tr), [&]() { return al_tail(ops); }, [&]() { return xa_append_fast(xa_air_inst_args(tr), al_tail(ops)); }),
          pset,
          fx
        );
      }
    } else {
      return xa_be_wasm_edge_uses_any_p(al_tail(ops), pset, fx);
    }
  }
}

/// Emit a conflict-free multi-parameter edge sequentially, pre-pushing `$tsb` for every slot-resident target.
// local
[[nodiscard]] AlVal xa_be_wasm_edge_seq(auto eargs, auto params, auto fx, auto mc, auto acc) {
  if (al_is_null(eargs) || al_is_null(params)) {
    return al_cons(acc, mc);
  } else {
    const auto nm = al_head(params);
    const auto sk = xa_be_wasm_slot_of(nm, fx);
    const auto vt = al_if(al_is_null(sk), [&]() { return xa_be_wasm_lvt(nm, fx); }, [&]() { return int64_t{126}; });
    const auto r = xa_be_wasm_op(al_head(eargs), vt, nullptr, fx, mc, xa_be_wasm_slot_pre(sk, fx, acc));
    return xa_be_wasm_edge_seq(
      al_tail(eargs),
      al_tail(params),
      fx,
      al_tail(r),
      xa_be_wasm_set_pre(nm, sk, vt, fx, al_head(r))
    );
  }
}

/// Emit edge copy for `(eargs, params)`: drops trivial self-moves, peels conflict-free sequential stores, stack-copies cycles.
[[nodiscard]] AlVal xa_be_wasm_edge_copy_opt(auto eargs, auto params, auto fx, auto mc, auto acc) {
  if (al_is_null(params) && al_is_null(eargs)) {
    return al_cons(acc, mc);
  } else if (!(xa_list_len(eargs) == xa_list_len(params))) {
    const auto r = xa_be_wasm_edge_push(eargs, params, fx, mc, acc);
    return al_cons(xa_be_wasm_edge_pop(al_reverse(params), fx, al_head(r)), al_tail(r));
  } else {
    return xa_be_wasm_edge_copy_topo(eargs, params, fx, mc, acc);
  }
}

/// Peek next non-`dbg` item in forward post-coloring stream `xs`, returning `(cons rest-from-item dbg-rev)` or nil.
// local
[[nodiscard]] AlVal xa_be_wasm_pcp_next(auto xs, auto drev) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_is_pair(al_head(xs)) && al_eq(al_head(al_head(xs)), al_sym("dbg"))) {
    return xa_be_wasm_pcp_next(al_tail(xs), al_cons(al_head(xs), drev));
  } else {
    return al_cons(xs, drev);
  }
}

/// Prepend reversed debug markers `drev` onto reversed output accumulator `acc`.
// local
[[nodiscard]] AlVal xa_be_wasm_pcp_emit_dbg(auto drev, auto acc) {
  if (al_is_null(drev)) {
    return acc;
  } else {
    return xa_be_wasm_pcp_emit_dbg(al_tail(drev), al_cons(al_head(drev), acc));
  }
}

/// Match post-coloring `if 64; end` -> `drop` or `if 64; br L; end` -> `br_if (L - 1)` / `drop`, preserving `(dbg src)`.
// local
[[nodiscard]] AlVal xa_be_wasm_pcp_if(auto rest, auto acc) {
  if (!(al_is_pair(rest) && (!al_is_pair(al_head(rest))) && (al_head(rest) == int64_t{64}))) {
    return nullptr;
  } else {
    const auto nx1 = xa_be_wasm_pcp_next(al_tail(rest), nullptr);
    if (al_is_null(nx1)) {
      return nullptr;
    } else {
      const auto y = al_head(al_head(nx1));
      const auto yr = al_tail(al_head(nx1));
      const auto d1 = al_tail(nx1);
      if ((!al_is_pair(y)) && (y == int64_t{11})) {
        return al_cons(yr, xa_be_wasm_pcp_emit_dbg(al_reverse(d1), al_cons(int64_t{26}, acc)));
      } else if ((!al_is_pair(y)) && (y == int64_t{12})) {
        const auto ul = xa_obj_wasm_pp_uleb(yr, int64_t{0}, int64_t{1});
        const auto lvl = al_head(ul);
        const auto nx2 = xa_be_wasm_pcp_next(al_tail(ul), d1);
        if ((!al_is_null(nx2)) &&
          (!al_is_pair(al_head(al_head(nx2)))) &&
          (al_head(al_head(nx2)) == int64_t{11})) {
          const auto a1 = xa_be_wasm_pcp_emit_dbg(al_reverse(al_tail(nx2)), acc);
          return al_cons(al_tail(al_head(nx2)), al_if((lvl == int64_t{0}), [&]() { return al_cons(int64_t{26}, a1); }, [&]() { return xa_obj_wasm_br_if(al_fx_sub(lvl, int64_t{1}), a1); }));
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }
  }
}

/// Instruction-aligned forward pass over post-coloring `(loc/call/dbg/byte)` stream eliding self-moves and dead `if`s.
// local
[[nodiscard]] AlVal xa_be_wasm_pcp_pass(auto xs, auto acc, auto changed) {
  if (al_is_null(xs)) {
    return al_cons(acc, changed);
  } else {
    const auto x = al_head(xs);
    if (al_is_pair(x)) {
      if (al_eq(al_head(x), al_sym("loc"))) {
        const auto op = al_nth(int64_t{1}, x);
        const auto v = al_nth(int64_t{2}, x);
        const auto nx = xa_be_wasm_pcp_next(al_tail(xs), nullptr);
        const auto y = al_if(al_is_null(nx), [&]() { return nullptr; }, [&]() { return al_head(al_head(nx)); });
        const auto yr = al_if(al_is_null(nx), [&]() { return nullptr; }, [&]() { return al_tail(al_head(nx)); });
        const auto dr = al_if(al_is_null(nx), [&]() { return nullptr; }, [&]() { return al_tail(nx); });
        if ((op == int64_t{32}) &&
          al_is_pair(y) &&
          al_eq(al_head(y), al_sym("loc")) &&
          (al_nth(int64_t{1}, y) == int64_t{33}) &&
          (al_nth(int64_t{2}, y) == v)) {
          return xa_be_wasm_pcp_pass(yr, xa_be_wasm_pcp_emit_dbg(al_reverse(dr), acc), true);
        } else if ((op == int64_t{32}) &&
          al_is_pair(y) &&
          al_eq(al_head(y), al_sym("loc")) &&
          (al_nth(int64_t{1}, y) == int64_t{34}) &&
          (al_nth(int64_t{2}, y) == v)) {
          return xa_be_wasm_pcp_pass(yr, xa_be_wasm_pcp_emit_dbg(al_reverse(dr), al_cons(x, acc)), true);
        } else if ((op == int64_t{32}) && (!al_is_pair(y)) && al_is_int(y) && (y == int64_t{26})) {
          return xa_be_wasm_pcp_pass(yr, xa_be_wasm_pcp_emit_dbg(al_reverse(dr), acc), true);
        } else if ((op == int64_t{33}) &&
          al_is_pair(y) &&
          al_eq(al_head(y), al_sym("loc")) &&
          (al_nth(int64_t{1}, y) == int64_t{32}) &&
          (al_nth(int64_t{2}, y) == v)) {
          return xa_be_wasm_pcp_pass(
            yr,
            al_cons(al_list(al_sym("loc"), int64_t{34}, v), xa_be_wasm_pcp_emit_dbg(al_reverse(dr), acc)),
            true
          );
        } else if ((op == int64_t{34}) && (!al_is_pair(y)) && al_is_int(y) && (y == int64_t{26})) {
          return xa_be_wasm_pcp_pass(
            yr,
            xa_be_wasm_pcp_emit_dbg(
              al_reverse(dr),
              al_cons(al_list(al_sym("loc"), int64_t{33}, v), acc)
            ),
            true
          );
        } else {
          return xa_be_wasm_pcp_pass(al_tail(xs), al_cons(x, acc), changed);
        }
      } else {
        return xa_be_wasm_pcp_pass(al_tail(xs), al_cons(x, acc), changed);
      }
    } else if (x == int64_t{4}) {
      const auto m = xa_be_wasm_pcp_if(al_tail(xs), acc);
      if (!al_is_null(m)) {
        return xa_be_wasm_pcp_pass(al_head(m), al_tail(m), true);
      } else {
        const auto cp = xa_obj_wasm_pp_copy_imm(x, al_tail(xs), al_cons(x, acc));
        return xa_be_wasm_pcp_pass(al_head(cp), al_tail(cp), changed);
      }
    } else {
      const auto cp = xa_obj_wasm_pp_copy_imm(x, al_tail(xs), al_cons(x, acc));
      return xa_be_wasm_pcp_pass(al_head(cp), al_tail(cp), changed);
    }
  }
}

/// Fixpoint driver for post-coloring local and `if` peepholes (bounded by `fuel` passes).
// local
[[nodiscard]] AlVal xa_be_wasm_pcp_fix(auto crev, auto fuel) {
  if (fuel <= int64_t{0}) {
    return crev;
  } else {
    const auto r = xa_be_wasm_pcp_pass(al_reverse(crev), nullptr, nullptr);
    if (!al_truthy(al_tail(r))) {
      return al_head(r);
    } else {
      return xa_be_wasm_pcp_fix(al_head(r), al_fx_sub(fuel, int64_t{1}));
    }
  }
}

/// Run post-coloring local and `if` peepholes to fixpoint on reversed `pp-body-rw` stream `crev`, preserving `(dbg src)`.
[[nodiscard]] AlVal xa_be_wasm_post_color_peep(auto crev) {
  return xa_be_wasm_pcp_fix(crev, int64_t{16});
}

/// Decode signed LEB128 integer from forward byte stream `xs`, returning `(val . rest)`.
[[nodiscard]] AlVal xa_be_wasm_peep_sleb(auto xs, auto v, auto sh) {
  if (al_is_null(xs) || al_is_pair(al_head(xs))) {
    return al_cons(int64_t{0}, xs);
  } else {
    const auto b = al_head(xs);
    const auto v1 = (v + ((b & int64_t{127}) * sh));
    const auto sh1 = (sh * int64_t{128});
    if ((b & int64_t{128}) == int64_t{0}) {
      return al_cons(al_if((!((b & int64_t{64}) == int64_t{0})), [&]() { return (v1 - sh1); }, [&]() { return v1; }), al_tail(xs));
    } else {
      return xa_be_wasm_peep_sleb(al_tail(xs), v1, sh1);
    }
  }
}

/// Match `i64.const C` (1 <= C <= 0xffffffff) + `i64.and` + `i64.const 0` + `i64.ne` + `(br_if|if)` -> 32-bit masked test.
[[nodiscard]] AlVal xa_be_wasm_peep_i64and_ne0(auto rest, auto acc) {
  const auto sr = xa_be_wasm_peep_sleb(rest, int64_t{0}, int64_t{1});
  const auto c = al_head(sr);
  if ((c < int64_t{1}) || (c > int64_t{4294967295LL})) {
    return nullptr;
  } else {
    const auto sk1 = xa_obj_wasm_pp_skip_dbg(al_tail(sr), acc);
    const auto r1 = al_head(sk1);
    if (!(al_is_pair(r1) && (!al_is_pair(al_head(r1))) && (al_head(r1) == int64_t{131}))) {
      return nullptr;
    } else {
      const auto sk2 = xa_obj_wasm_pp_skip_dbg(al_tail(r1), al_tail(sk1));
      const auto r2 = al_head(sk2);
      if (!(al_is_pair(r2) &&
        (!al_is_pair(al_head(r2))) &&
        (al_head(r2) == int64_t{66}) &&
        al_is_pair(al_tail(r2)) &&
        (!al_is_pair(al_head(al_tail(r2)))) &&
        (al_head(al_tail(r2)) == int64_t{0}))) {
        return nullptr;
      } else {
        const auto sk3 = xa_obj_wasm_pp_skip_dbg(al_tail(al_tail(r2)), al_tail(sk2));
        const auto r3 = al_head(sk3);
        if (!(al_is_pair(r3) && (!al_is_pair(al_head(r3))) && (al_head(r3) == int64_t{82}))) {
          return nullptr;
        } else {
          const auto sk4 = xa_obj_wasm_pp_skip_dbg(al_tail(r3), al_tail(sk3));
          const auto r4 = al_head(sk4);
          if (al_is_pair(r4) &&
            (!al_is_pair(al_head(r4))) &&
            ((al_head(r4) == int64_t{13}) || (al_head(r4) == int64_t{4}))) {
            return al_cons(r4, al_cons(int64_t{113}, xa_obj_wasm_i32_const(c, al_cons(int64_t{167}, al_tail(sk4)))));
          } else {
            return nullptr;
          }
        }
      }
    }
  }
}

/// Match `i64.extend_i32_{s,u}` followed by `i64.eqz`, `i64.const 0; i64.eq`, or `i64.const 0; i64.ne; (br_if|if)`.
[[nodiscard]] AlVal xa_be_wasm_peep_ext_z(auto rest, auto acc) {
  const auto sk1 = xa_obj_wasm_pp_skip_dbg(rest, acc);
  const auto r1 = al_head(sk1);
  if (!(al_is_pair(r1) && (!al_is_pair(al_head(r1))))) {
    return nullptr;
  } else if (al_head(r1) == int64_t{167}) {
    return al_cons(al_tail(r1), al_cons(nullptr, al_tail(sk1)));
  } else if (al_head(r1) == int64_t{80}) {
    return al_cons(al_tail(r1), al_cons(al_sym("eqz"), al_cons(int64_t{69}, al_tail(sk1))));
  } else if ((al_head(r1) == int64_t{66}) &&
    al_is_pair(al_tail(r1)) &&
    (!al_is_pair(al_head(al_tail(r1)))) &&
    (al_head(al_tail(r1)) == int64_t{0})) {
    const auto sk2 = xa_obj_wasm_pp_skip_dbg(al_tail(al_tail(r1)), al_tail(sk1));
    const auto r2 = al_head(sk2);
    if (!(al_is_pair(r2) && (!al_is_pair(al_head(r2))))) {
      return nullptr;
    } else if (al_head(r2) == int64_t{81}) {
      return al_cons(al_tail(r2), al_cons(al_sym("eqz"), al_cons(int64_t{69}, al_tail(sk2))));
    } else if (al_head(r2) == int64_t{82}) {
      const auto sk3 = xa_obj_wasm_pp_skip_dbg(al_tail(r2), al_tail(sk2));
      const auto r3 = al_head(sk3);
      if (al_is_pair(r3) &&
        (!al_is_pair(al_head(r3))) &&
        ((al_head(r3) == int64_t{13}) || (al_head(r3) == int64_t{4}))) {
        return al_cons(r3, al_cons(nullptr, al_tail(sk3)));
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Match `if 64; br L; end` -> splice `br_if 0` back onto input when `L == 1` (enabling `brif0-br` fusion),
/// else `br_if (L - 1)` when `L >= 2` or `drop` when `L == 0`, preserving `(dbg src)` markers.
[[nodiscard]] AlVal xa_be_wasm_peep_if_br(auto rest, auto prev_op, auto acc) {
  if (!(al_is_pair(rest) && (!al_is_pair(al_head(rest))) && (al_head(rest) == int64_t{64}))) {
    return nullptr;
  } else {
    const auto sk1 = xa_obj_wasm_pp_skip_dbg(al_tail(rest), acc);
    const auto r1 = al_head(sk1);
    if (!(al_is_pair(r1) && (!al_is_pair(al_head(r1))) && (al_head(r1) == int64_t{12}))) {
      return nullptr;
    } else {
      const auto ul = xa_obj_wasm_pp_uleb(al_tail(r1), int64_t{0}, int64_t{1});
      const auto lvl = al_head(ul);
      const auto sk2 = xa_obj_wasm_pp_skip_dbg(al_tail(ul), al_tail(sk1));
      const auto r2 = al_head(sk2);
      if (al_is_pair(r2) && (!al_is_pair(al_head(r2))) && (al_head(r2) == int64_t{11})) {
        if (lvl == int64_t{0}) {
          return al_list(al_tail(r2), nullptr, al_cons(int64_t{26}, al_tail(sk2)));
        } else if (lvl == int64_t{1}) {
          return al_list(al_cons(int64_t{13}, al_cons(int64_t{0}, al_tail(r2))), prev_op, al_tail(sk2));
        } else {
          return al_list(
            al_tail(r2),
            nullptr,
            xa_obj_wasm_br_if(al_fx_sub(lvl, int64_t{1}), al_tail(sk2))
          );
        }
      } else {
        return nullptr;
      }
    }
  }
}

/// Pop one known byte from reversed `acc` across any trailing `(dbg src)` markers, re-pushing `repl` (list of bytes) + dbgs.
// local
[[nodiscard]] AlVal xa_be_wasm_peep_pop1_repl(auto acc, auto n, auto repl, auto dbgs) {
  if (al_is_null(acc)) {
    return nullptr;
  } else if (al_is_pair(al_head(acc)) && al_eq(al_head(al_head(acc)), al_sym("dbg"))) {
    return xa_be_wasm_peep_pop1_repl(al_tail(acc), n, repl, al_cons(al_head(acc), dbgs));
  } else if (n > int64_t{1}) {
    return xa_be_wasm_peep_pop1_repl(al_tail(acc), al_fx_sub(n, int64_t{1}), repl, dbgs);
  } else {
    return xa_be_wasm_pcp_emit_dbg(dbgs, xa_be_wasm_pcp_emit_dbg(repl, al_tail(acc)));
  }
}

/// Invert preceding `i32.eqz`, comparison, or `i64.const 0; i64.ne` on `br_if 0; br L; end` inside `block 64`.
[[nodiscard]] AlVal xa_be_wasm_peep_brif0_br(auto rest, auto cstk, auto prev_op, auto acc) {
  if (!(al_is_pair(cstk) &&
    (al_head(cstk) == int64_t{0}) &&
    al_is_pair(rest) &&
    (!al_is_pair(al_head(rest))) &&
    (al_head(rest) == int64_t{0}))) {
    return nullptr;
  } else {
    const auto sk1 = xa_obj_wasm_pp_skip_dbg(al_tail(rest), nullptr);
    const auto r1 = al_head(sk1);
    if (!(al_is_pair(r1) && (!al_is_pair(al_head(r1))) && (al_head(r1) == int64_t{12}))) {
      return nullptr;
    } else {
      const auto ul = xa_obj_wasm_pp_uleb(al_tail(r1), int64_t{0}, int64_t{1});
      const auto lvl = al_head(ul);
      const auto sk2 = xa_obj_wasm_pp_skip_dbg(al_tail(ul), al_tail(sk1));
      const auto r2 = al_head(sk2);
      if (!(al_is_pair(r2) && (!al_is_pair(al_head(r2))) && (al_head(r2) == int64_t{11}))) {
        return nullptr;
      } else if (lvl == int64_t{0}) {
        return al_cons(r2, xa_be_wasm_pcp_emit_dbg(al_reverse(al_tail(sk2)), al_cons(int64_t{26}, acc)));
      } else if (al_eq(prev_op, al_sym("eqz"))) {
        const auto a1 = xa_be_wasm_peep_pop1_repl(acc, int64_t{1}, nullptr, nullptr);
        return al_cons(r2, xa_obj_wasm_br_if(lvl, xa_be_wasm_pcp_emit_dbg(al_reverse(al_tail(sk2)), a1)));
      } else if (al_is_pair(prev_op) && al_eq(al_head(prev_op), al_sym("inv"))) {
        const auto inv = xa_obj_wasm_pp_inv_cmp(al_tail(prev_op));
        const auto a1 = xa_be_wasm_peep_pop1_repl(acc, int64_t{1}, al_list(inv), nullptr);
        return al_cons(r2, xa_obj_wasm_br_if(lvl, xa_be_wasm_pcp_emit_dbg(al_reverse(al_tail(sk2)), a1)));
      } else if (al_eq(prev_op, al_sym("i64ne0"))) {
        const auto a1 = xa_be_wasm_peep_pop1_repl(acc, int64_t{3}, al_list(int64_t{80}), nullptr);
        return al_cons(r2, xa_obj_wasm_br_if(lvl, xa_be_wasm_pcp_emit_dbg(al_reverse(al_tail(sk2)), a1)));
      } else {
        return nullptr;
      }
    }
  }
}

/// Mark frame at depth `d` on open-frame stack `stk` (`(kind . id)`) as targeted in `used`.
// local
[[nodiscard]] AlVal xa_be_wasm_dblk_mark(auto stk, auto d, auto used) {
  if (al_is_null(stk)) {
    return used;
  } else if (d <= int64_t{0}) {
    return al_put(used, al_tail(al_head(stk)), true);
  } else {
    return xa_be_wasm_dblk_mark(al_tail(stk), al_fx_sub(d, int64_t{1}), used);
  }
}

/// Mark all `rem` target depths of a `br_table` in `xs` onto `used`.
// local
[[nodiscard]] AlVal xa_be_wasm_dblk_mark_brt(auto xs, auto rem, auto stk, auto used) {
  if (rem <= int64_t{0}) {
    return al_cons(xs, used);
  } else {
    const auto r = xa_obj_wasm_pp_uleb(xs, int64_t{0}, int64_t{1});
    return xa_be_wasm_dblk_mark_brt(
      al_tail(r),
      al_fx_sub(rem, int64_t{1}),
      stk,
      xa_be_wasm_dblk_mark(stk, al_head(r), used)
    );
  }
}

/// Scan forward body `xs` recording every `block 64` id targeted by any branch; returns `(has-try . used-map)`.
// local
[[nodiscard]] AlVal xa_be_wasm_dblk_scan(auto xs, auto stk, auto nid, auto used) {
  if (al_is_null(xs)) {
    return al_cons(nullptr, used);
  } else if (al_is_pair(al_head(xs))) {
    return xa_be_wasm_dblk_scan(al_tail(xs), stk, nid, used);
  } else {
    const auto op = al_head(xs);
    if ((op == int64_t{6}) || (op == int64_t{24})) {
      return al_cons(true, used);
    } else if (op == int64_t{2}) {
      const auto bt = al_head(al_tail(xs));
      const auto kind = ((bt == int64_t{64}) ? int64_t{0} : int64_t{1});
      return xa_be_wasm_dblk_scan(
        al_tail(al_tail(xs)),
        al_cons(al_cons(kind, nid), stk),
        al_fx_add(nid, int64_t{1}),
        used
      );
    } else if ((op == int64_t{3}) || (op == int64_t{4})) {
      return xa_be_wasm_dblk_scan(
        al_tail(al_tail(xs)),
        al_cons(al_cons(int64_t{1}, nid), stk),
        al_fx_add(nid, int64_t{1}),
        used
      );
    } else if (op == int64_t{11}) {
      return xa_be_wasm_dblk_scan(
        al_tail(xs),
        al_if(al_is_pair(stk), [&]() { return al_tail(stk); }, [&]() { return nullptr; }),
        nid,
        used
      );
    } else if ((op == int64_t{12}) || (op == int64_t{13})) {
      const auto r = xa_obj_wasm_pp_uleb(al_tail(xs), int64_t{0}, int64_t{1});
      return xa_be_wasm_dblk_scan(al_tail(r), stk, nid, xa_be_wasm_dblk_mark(stk, al_head(r), used));
    } else if (op == int64_t{14}) {
      const auto r0 = xa_obj_wasm_pp_uleb(al_tail(xs), int64_t{0}, int64_t{1});
      const auto r1 = xa_be_wasm_dblk_mark_brt(al_tail(r0), al_fx_add(al_head(r0), int64_t{1}), stk, used);
      return xa_be_wasm_dblk_scan(al_head(r1), stk, nid, al_tail(r1));
    } else {
      const auto cp = xa_obj_wasm_pp_copy_imm(op, al_tail(xs), nullptr);
      return xa_be_wasm_dblk_scan(al_head(cp), stk, nid, used);
    }
  }
}

/// Count how many kept frames sit strictly above depth `d` on kept-flag stack `kstk`.
// local
[[nodiscard]] AlVal xa_be_wasm_dblk_depth(auto kstk, auto d, auto n) {
  if (d <= int64_t{0}) {
    return n;
  } else if (al_is_null(kstk)) {
    return al_fx_add(n, d);
  } else {
    return xa_be_wasm_dblk_depth(
      al_tail(kstk),
      al_fx_sub(d, int64_t{1}),
      al_if(al_truthy(al_head(kstk)), [&]() { return al_fx_add(n, int64_t{1}); }, [&]() { return n; })
    );
  }
}

/// Remap `rem` target depths of a `br_table` through `kstk`.
// local
[[nodiscard]] AlVal xa_be_wasm_dblk_rw_brt(auto xs, auto rem, auto kstk, auto acc) {
  if (rem <= int64_t{0}) {
    return al_cons(xs, acc);
  } else {
    const auto r = xa_obj_wasm_pp_uleb(xs, int64_t{0}, int64_t{1});
    return xa_be_wasm_dblk_rw_brt(
      al_tail(r),
      al_fx_sub(rem, int64_t{1}),
      kstk,
      xa_obj_wasm_uleb(xa_be_wasm_dblk_depth(kstk, al_head(r), int64_t{0}), acc)
    );
  }
}

/// Strip unreferenced `block 64 ... end` wrappers from `xs` and remap branch depths crossing them.
// local
[[nodiscard]] AlVal xa_be_wasm_dblk_rw(auto xs, auto kstk, auto nid, auto used, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(xs))) {
    return xa_be_wasm_dblk_rw(al_tail(xs), kstk, nid, used, al_cons(al_head(xs), acc));
  } else {
    const auto op = al_head(xs);
    if (op == int64_t{2}) {
      const auto bt = al_head(al_tail(xs));
      const auto keep = ((!(bt == int64_t{64})) || (!(al_is_null(al_get(used, nid)))));
      return xa_be_wasm_dblk_rw(
        al_tail(al_tail(xs)),
        al_cons(keep, kstk),
        al_fx_add(nid, int64_t{1}),
        used,
        al_if(al_truthy(keep), [&]() { return al_cons(bt, al_cons(int64_t{2}, acc)); }, [&]() { return acc; })
      );
    } else if ((op == int64_t{3}) || (op == int64_t{4})) {
      const auto bt = al_head(al_tail(xs));
      return xa_be_wasm_dblk_rw(
        al_tail(al_tail(xs)),
        al_cons(true, kstk),
        al_fx_add(nid, int64_t{1}),
        used,
        al_cons(bt, al_cons(op, acc))
      );
    } else if (op == int64_t{11}) {
      const auto keep = al_if(al_is_pair(kstk), [&]() { return al_head(kstk); }, [&]() { return true; });
      return xa_be_wasm_dblk_rw(
        al_tail(xs),
        al_if(al_is_pair(kstk), [&]() { return al_tail(kstk); }, [&]() { return nullptr; }),
        nid,
        used,
        al_if(al_truthy(keep), [&]() { return al_cons(int64_t{11}, acc); }, [&]() { return acc; })
      );
    } else if ((op == int64_t{12}) || (op == int64_t{13})) {
      const auto r = xa_obj_wasm_pp_uleb(al_tail(xs), int64_t{0}, int64_t{1});
      const auto nd = xa_be_wasm_dblk_depth(kstk, al_head(r), int64_t{0});
      return xa_be_wasm_dblk_rw(al_tail(r), kstk, nid, used, xa_obj_wasm_uleb(nd, al_cons(op, acc)));
    } else if (op == int64_t{14}) {
      const auto r0 = xa_obj_wasm_pp_uleb(al_tail(xs), int64_t{0}, int64_t{1});
      const auto r1 = xa_be_wasm_dblk_rw_brt(
        al_tail(r0),
        al_fx_add(al_head(r0), int64_t{1}),
        kstk,
        xa_obj_wasm_uleb(al_head(r0), al_cons(int64_t{14}, acc))
      );
      return xa_be_wasm_dblk_rw(al_head(r1), kstk, nid, used, al_tail(r1));
    } else {
      const auto cp = xa_obj_wasm_pp_copy_imm(op, al_tail(xs), al_cons(op, acc));
      return xa_be_wasm_dblk_rw(al_head(cp), kstk, nid, used, al_tail(cp));
    }
  }
}

/// Remove unreferenced `block 64 ... end` wrappers when no `try`/`delegate` is present, remapping branch depths cleanly.
[[nodiscard]] AlVal xa_be_wasm_peep_dead_blocks(auto xs) {
  const auto sc = xa_be_wasm_dblk_scan(xs, nullptr, int64_t{0}, AlMap{});
  if (al_truthy(al_head(sc))) {
    return xs;
  } else {
    return xa_be_wasm_dblk_rw(xs, nullptr, int64_t{0}, al_tail(sc), nullptr);
  }
}

/// Return Wasm local index of `op` if it is a plain, non-treed, non-kconst, non-slot-resident i64 SSA var, else nil.
// local
[[nodiscard]] AlVal xa_be_wasm_plain_i64_loc(auto op, auto fx) {
  if (!(al_eq(xa_air_v_op_tag(op), al_sym("var")))) {
    return nullptr;
  } else {
    const auto nm = xa_air_v_op_arg1(op);
    if (al_is_null(xa_be_wasm_tree_of(nm, fx)) &&
      al_is_null(xa_be_wasm_kconst_of(nm, fx)) &&
      al_is_null(xa_be_wasm_slot_of(nm, fx)) &&
      (xa_be_wasm_lvt(nm, fx) == int64_t{126})) {
      return xa_be_wasm_loc(nm, fx);
    } else {
      return nullptr;
    }
  }
}

/// Bind i64 operand `op` to its existing plain Wasm local or spill into scratch local `tmp`, returning `(list loc acc mc)`.
// local
[[nodiscard]] AlVal xa_be_wasm_bind_i64(auto op, auto tmp, auto fx, auto mc, auto acc) {
  const auto lp = xa_be_wasm_plain_i64_loc(op, fx);
  if (!al_is_null(lp)) {
    return al_list(lp, acc, mc);
  } else {
    const auto r = xa_be_wasm_op(op, int64_t{126}, nullptr, fx, mc, acc);
    return al_list(tmp, xa_obj_wasm_local_set(tmp, al_head(r)), al_tail(r));
  }
}

/// Emit `add.ovf`/`sub.ovf` with constant RHS `k` (exact 1-compare overflow test, 0 temp spill for plain local LHS).
// local
[[nodiscard]] AlVal xa_be_wasm_ovf_const_rhs(auto a_op, auto k, auto add_p, auto rn, auto fn0, auto fx, auto mc, auto acc) {
  if (k == int64_t{0}) {
    const auto sk = xa_be_wasm_slot_of(rn, fx);
    const auto r = xa_be_wasm_op(a_op, int64_t{126}, nullptr, fx, mc, xa_be_wasm_slot_pre(sk, fx, acc));
    const auto a1 = xa_be_wasm_set_pre(rn, sk, int64_t{126}, fx, al_head(r));
    const auto a2 = al_if(al_is_null(fn0), [&]() { return a1; }, [&]() { return xa_be_wasm_set(fn0, int64_t{127}, fx, xa_obj_wasm_i32_const(int64_t{0}, a1)); });
    return al_cons(a2, al_tail(r));
  } else {
    const auto ba = xa_be_wasm_bind_i64(a_op, al_get(fx, "ta"), fx, mc, acc);
    const auto la = al_nth(int64_t{0}, ba);
    const auto a0 = al_nth(int64_t{1}, ba);
    const auto mc1 = al_nth(int64_t{2}, ba);
    const auto sk = xa_be_wasm_slot_of(rn, fx);
    const auto lr = al_if(al_is_null(sk), [&]() { return xa_be_wasm_loc(rn, fx); }, [&]() { return al_get(fx, "tc"); });
    const auto cmp = [&]() -> AlVal {
      if (al_truthy(add_p)) {
        if (k > int64_t{0}) {
          return int64_t{83};
        } else {
          return int64_t{85};
        }
      } else if (k > int64_t{0}) {
        return int64_t{85};
      } else {
        return int64_t{83};
      }
    }();
    const auto a1 = xa_be_wasm_asm(
      a0,
      lget(la),
      i64(k),
      op((al_truthy(add_p) ? int64_t{124} : int64_t{125})),
      ltee(lr),
      lget(la),
      op(cmp)
    );
    const auto a2 = al_if(al_is_null(fn0), [&]() { return xa_obj_wasm_drop(a1); }, [&]() { return xa_be_wasm_set(fn0, int64_t{127}, fx, a1); });
    const auto a3 = al_if(al_is_null(sk), [&]() { return a2; }, [&]() { return xa_be_wasm_set_from_local(rn, lr, fx, a2); });
    return al_cons(a3, mc1);
  }
}

/// Emit `mul.ovf` with any signed i64 constant `k` (`k != 0, 1` and not handled by pow2), or `a * a` squaring.
// local
[[nodiscard]] AlVal xa_be_wasm_mul_ovf_range(auto a_op, auto k, auto sq_p, auto rn, auto fn0, auto fx, auto mc, auto acc) {
  const auto ba = xa_be_wasm_bind_i64(a_op, al_get(fx, "ta"), fx, mc, acc);
  const auto la = al_nth(int64_t{0}, ba);
  const auto a0 = al_nth(int64_t{1}, ba);
  const auto mc1 = al_nth(int64_t{2}, ba);
  const auto sk = xa_be_wasm_slot_of(rn, fx);
  const auto a1 = [&]() -> AlVal {
    if (al_truthy(sq_p)) {
      return xa_be_wasm_set_pre(
        rn,
        sk,
        int64_t{126},
        fx,
        al_cons(int64_t{126}, xa_obj_wasm_local_get(la, xa_obj_wasm_local_get(la, xa_be_wasm_slot_pre(sk, fx, a0))))
      );
    } else {
      return xa_be_wasm_set_pre(
        rn,
        sk,
        int64_t{126},
        fx,
        al_cons(int64_t{126}, xa_obj_wasm_i64_const(k, xa_obj_wasm_local_get(la, xa_be_wasm_slot_pre(sk, fx, a0))))
      );
    }
  }();
  const auto lo = [&]() -> AlVal {
    if (al_truthy(sq_p)) {
      return int64_t{-3037000499LL};
    } else if (k > int64_t{0}) {
      return (int64_t{0} - al_div(al_big_int("9223372036854775808"), k));
    } else {
      return (int64_t{0} - al_div(int64_t{9223372036854775807LL}, (int64_t{0} - k)));
    }
  }();
  const auto hi = [&]() -> AlVal {
    if (al_truthy(sq_p)) {
      return int64_t{3037000499LL};
    } else if (k > int64_t{0}) {
      return al_div(int64_t{9223372036854775807LL}, k);
    } else {
      return al_div(al_big_int("9223372036854775808"), (int64_t{0} - k));
    }
  }();
  const auto span = (hi - lo);
  const auto a2 = [&]() -> AlVal {
    if (al_is_null(fn0)) {
      return a1;
    } else {
      return xa_be_wasm_set(
        fn0,
        int64_t{127},
        fx,
        xa_be_wasm_asm(a1, lget(la), i64(lo), op(int64_t{125}), i64(span), op(int64_t{86}))
      );
    }
  }();
  return al_cons(a2, mc1);
}

/// Emit `l.mul.ovf` with fast paths for constant multipliers (0, 1, -1, pow2, general constant range) and `a * a`.
[[nodiscard]] AlVal xa_be_wasm_mul_ovf_fast(auto ins, auto fx, auto mc, auto acc) {
  const auto args = xa_air_inst_args(ins);
  const auto a = al_nth(int64_t{0}, args);
  const auto b = al_nth(int64_t{1}, args);
  const auto dsts = xa_air_inst_dsts(ins);
  const auto rn = xa_air_v_dst_name(al_nth(int64_t{0}, dsts));
  const auto fn0 = al_if((xa_list_len(dsts) >= int64_t{2}), [&]() { return xa_air_v_dst_name(al_nth(int64_t{1}, dsts)); }, [&]() { return nullptr; });
  const auto b_imm = al_eq(xa_air_v_op_tag(b), al_sym("imm-i"));
  const auto a_imm = ((!al_truthy(b_imm)) && al_eq(xa_air_v_op_tag(a), al_sym("imm-i")));
  const auto vop = [&]() -> AlVal {
    if (al_truthy(b_imm)) {
      return a;
    } else if (al_truthy(a_imm)) {
      return b;
    } else {
      return nullptr;
    }
  }();
  const auto k = [&]() -> AlVal {
    if (al_truthy(b_imm)) {
      return xa_obj_wasm_norm_i64(xa_air_v_op_arg1(b));
    } else if (al_truthy(a_imm)) {
      return xa_obj_wasm_norm_i64(xa_air_v_op_arg1(a));
    } else {
      return nullptr;
    }
  }();
  if ((!al_is_null(k)) && (k == int64_t{0})) {
    const auto sk = xa_be_wasm_slot_of(rn, fx);
    const auto a1 = xa_be_wasm_set_pre(
      rn,
      sk,
      int64_t{126},
      fx,
      xa_obj_wasm_i64_const(int64_t{0}, xa_be_wasm_slot_pre(sk, fx, acc))
    );
    const auto a2 = al_if(al_is_null(fn0), [&]() { return a1; }, [&]() { return xa_be_wasm_set(fn0, int64_t{127}, fx, xa_obj_wasm_i32_const(int64_t{0}, a1)); });
    return al_cons(a2, mc);
  } else if ((!al_is_null(k)) && (k == int64_t{1})) {
    const auto sk = xa_be_wasm_slot_of(rn, fx);
    const auto r = xa_be_wasm_op(vop, int64_t{126}, nullptr, fx, mc, xa_be_wasm_slot_pre(sk, fx, acc));
    const auto a1 = xa_be_wasm_set_pre(rn, sk, int64_t{126}, fx, al_head(r));
    const auto a2 = al_if(al_is_null(fn0), [&]() { return a1; }, [&]() { return xa_be_wasm_set(fn0, int64_t{127}, fx, xa_obj_wasm_i32_const(int64_t{0}, a1)); });
    return al_cons(a2, al_tail(r));
  } else if ((!al_is_null(k)) && (k == int64_t{-1})) {
    const auto ba = xa_be_wasm_bind_i64(vop, al_get(fx, "ta"), fx, mc, acc);
    const auto la = al_nth(int64_t{0}, ba);
    const auto sk = xa_be_wasm_slot_of(rn, fx);
    const auto a1 = xa_be_wasm_set_pre(
      rn,
      sk,
      int64_t{126},
      fx,
      al_cons(int64_t{125}, xa_obj_wasm_local_get(
        la,
        xa_obj_wasm_i64_const(int64_t{0}, xa_be_wasm_slot_pre(sk, fx, al_nth(int64_t{1}, ba)))
      ))
    );
    const auto a2 = [&]() -> AlVal {
      if (al_is_null(fn0)) {
        return a1;
      } else {
        return xa_be_wasm_set(
          fn0,
          int64_t{127},
          fx,
          xa_be_wasm_asm(a1, lget(la), i64(int64_t{-9223372036854775807LL-1}), op(int64_t{81}))
        );
      }
    }();
    return al_cons(a2, al_nth(int64_t{2}, ba));
  } else if ((!al_is_null(k)) &&
    (k > int64_t{0}) &&
    al_truthy([&]() -> AlVal {
      const auto p = xa_air_opt_u64_pow2_exp(k);
      return ((p > int64_t{0}) && (p < int64_t{63}));
    }())) {
    const auto p = xa_air_opt_u64_pow2_exp(k);
    const auto ba = xa_be_wasm_bind_i64(vop, al_get(fx, "ta"), fx, mc, acc);
    const auto la = al_nth(int64_t{0}, ba);
    const auto sk = xa_be_wasm_slot_of(rn, fx);
    const auto lr = al_if(al_is_null(sk), [&]() { return xa_be_wasm_loc(rn, fx); }, [&]() { return al_get(fx, "tc"); });
    const auto a1 = xa_be_wasm_asm(
      al_nth(int64_t{1}, ba),
      lget(la),
      i64(p),
      op(int64_t{134}),
      ltee(lr),
      i64(p),
      op(int64_t{135}),
      lget(la),
      op(int64_t{82})
    );
    const auto a2 = al_if(al_is_null(fn0), [&]() { return xa_obj_wasm_drop(a1); }, [&]() { return xa_be_wasm_set(fn0, int64_t{127}, fx, a1); });
    const auto a3 = al_if(al_is_null(sk), [&]() { return a2; }, [&]() { return xa_be_wasm_set_from_local(rn, lr, fx, a2); });
    return al_cons(a3, al_nth(int64_t{2}, ba));
  } else if (!al_is_null(k)) {
    return xa_be_wasm_mul_ovf_range(vop, k, nullptr, rn, fn0, fx, mc, acc);
  } else if (al_eq(xa_air_v_op_tag(a), al_sym("var")) && al_equal(a, b)) {
    return xa_be_wasm_mul_ovf_range(a, int64_t{0}, true, rn, fn0, fx, mc, acc);
  } else {
    return xa_be_wasm_ovf_fast(ins, "mul", fx, mc, acc);
  }
}

/// Emit overflow-checked and carry ops with constant-RHS fast paths and direct plain-local reads (avoiding `ta`/`tb`/`tc`).
[[nodiscard]] AlVal xa_be_wasm_ovf_fast(auto ins, auto kind, auto fx, auto mc, auto acc) {
  const auto args = xa_air_inst_args(ins);
  const auto a = al_nth(int64_t{0}, args);
  const auto b = al_nth(int64_t{1}, args);
  const auto dsts = xa_air_inst_dsts(ins);
  const auto rn = xa_air_v_dst_name(al_nth(int64_t{0}, dsts));
  const auto fn0 = al_if((xa_list_len(dsts) >= int64_t{2}), [&]() { return xa_air_v_dst_name(al_nth(int64_t{1}, dsts)); }, [&]() { return nullptr; });
  if (al_equal(kind, "add") && al_eq(xa_air_v_op_tag(b), al_sym("imm-i"))) {
    return xa_be_wasm_ovf_const_rhs(
      a,
      xa_obj_wasm_norm_i64(xa_air_v_op_arg1(b)),
      true,
      rn,
      fn0,
      fx,
      mc,
      acc
    );
  } else if (al_equal(kind, "add") && al_eq(xa_air_v_op_tag(a), al_sym("imm-i"))) {
    return xa_be_wasm_ovf_const_rhs(
      b,
      xa_obj_wasm_norm_i64(xa_air_v_op_arg1(a)),
      true,
      rn,
      fn0,
      fx,
      mc,
      acc
    );
  } else if (al_equal(kind, "sub") && al_eq(xa_air_v_op_tag(b), al_sym("imm-i"))) {
    return xa_be_wasm_ovf_const_rhs(
      a,
      xa_obj_wasm_norm_i64(xa_air_v_op_arg1(b)),
      nullptr,
      rn,
      fn0,
      fx,
      mc,
      acc
    );
  } else if (al_equal(kind, "sub") &&
    al_eq(xa_air_v_op_tag(a), al_sym("imm-i")) &&
    (xa_air_v_op_arg1(a) == int64_t{0})) {
    const auto bb = xa_be_wasm_bind_i64(b, al_get(fx, "tb"), fx, mc, acc);
    const auto lb = al_nth(int64_t{0}, bb);
    const auto sk = xa_be_wasm_slot_of(rn, fx);
    const auto a1 = xa_be_wasm_set_pre(
      rn,
      sk,
      int64_t{126},
      fx,
      al_cons(int64_t{125}, xa_obj_wasm_local_get(
        lb,
        xa_obj_wasm_i64_const(int64_t{0}, xa_be_wasm_slot_pre(sk, fx, al_nth(int64_t{1}, bb)))
      ))
    );
    const auto a2 = [&]() -> AlVal {
      if (al_is_null(fn0)) {
        return a1;
      } else {
        return xa_be_wasm_set(
          fn0,
          int64_t{127},
          fx,
          xa_be_wasm_asm(a1, lget(lb), i64(int64_t{-9223372036854775807LL-1}), op(int64_t{81}))
        );
      }
    }();
    return al_cons(a2, al_nth(int64_t{2}, bb));
  } else {
    const auto ba = xa_be_wasm_bind_i64(a, al_get(fx, "ta"), fx, mc, acc);
    const auto la = al_nth(int64_t{0}, ba);
    const auto bb = xa_be_wasm_bind_i64(
      b,
      al_get(fx, "tb"),
      fx,
      al_nth(int64_t{2}, ba),
      al_nth(int64_t{1}, ba)
    );
    const auto lb = al_nth(int64_t{0}, bb);
    const auto a1 = al_nth(int64_t{1}, bb);
    const auto mc2 = al_nth(int64_t{2}, bb);
    const auto sk = xa_be_wasm_slot_of(rn, fx);
    const auto lr = al_if(al_is_null(sk), [&]() { return xa_be_wasm_loc(rn, fx); }, [&]() { return al_get(fx, "tc"); });
    const auto a2 = xa_be_wasm_str_case(
      kind,
      "add"(xa_be_wasm_asm(
        a1,
        lget(la),
        lget(lb),
        op(int64_t{124}),
        ltee(lr),
        lget(la),
        op(int64_t{133}),
        lget(lr),
        lget(lb),
        op(int64_t{133}),
        op(int64_t{131}),
        i64(int64_t{0}),
        op(int64_t{83})
      )),
      "sub"(xa_be_wasm_asm(
        a1,
        lget(la),
        lget(lb),
        op(int64_t{125}),
        lset(lr),
        lget(la),
        lget(lb),
        op(int64_t{133}),
        lget(la),
        lget(lr),
        op(int64_t{133}),
        op(int64_t{131}),
        i64(int64_t{0}),
        op(int64_t{83})
      )),
      "addc"(xa_be_wasm_asm(
        a1,
        lget(la),
        lget(lb),
        op(int64_t{124}),
        ltee(lr),
        lget(la),
        op(int64_t{84})
      )),
      "subc"(xa_be_wasm_asm(
        a1,
        lget(la),
        lget(lb),
        op(int64_t{125}),
        lset(lr),
        lget(la),
        lget(lb),
        op(int64_t{84})
      )),
      else_(
        xa_be_wasm_asm(
          a1,
          lget(la),
          lget(lb),
          op(int64_t{126}),
          lset(lr),
          lget(la),
          op(int64_t{80}),
          if_(int64_t{127}),
          i32(int64_t{0}),
          else_(),
          lget(la),
          i64(int64_t{-1}),
          op(int64_t{81}),
          if_(int64_t{127}),
          lget(lb),
          i64(int64_t{-9223372036854775807LL-1}),
          op(int64_t{81}),
          else_(),
          lget(lr),
          lget(la),
          op(int64_t{127}),
          lget(lb),
          op(int64_t{82}),
          end(),
          end()
        )
      )
    );
    const auto a3 = al_if(al_is_null(fn0), [&]() { return xa_obj_wasm_drop(a2); }, [&]() { return xa_be_wasm_set(fn0, int64_t{127}, fx, a2); });
    const auto a4 = al_if(al_is_null(sk), [&]() { return a3; }, [&]() { return xa_be_wasm_set_from_local(rn, lr, fx, a3); });
    return al_cons(a4, mc2);
  }
}

/// True when `st` is a positive power-of-two SIMD induction step in `{1, 8, 16, 32, 64, 128, 256}`.
// local
[[nodiscard]] AlVal xa_be_wasm_vlh_step_p(auto st) {
  return ((st == int64_t{1}) ||
    (st == int64_t{8}) ||
    (st == int64_t{16}) ||
    (st == int64_t{32}) ||
    (st == int64_t{64}) ||
    (st == int64_t{128}) ||
    (st == int64_t{256}));
}

/// True when AIR type `ty` is a 64-bit integer/word type (`i64`, `val`, or `ptr`).
[[nodiscard]] AlVal xa_be_wasm_vlh_i64_ty_p(auto ty) {
  const auto s = xa_be_wasm_tyname(ty);
  return (al_equal(s, "i64") || al_equal(s, "val") || al_equal(s, "ptr"));
}

/// Collect `(l.sar x (i sh))` (`sh in {1, 2, 3}`) and `(l.shl sar-v (i k))` (`k in {1, 2, 3}`) into `sarm` (`dn -> (root sh sc delta)`).
// local
[[nodiscard]] AlVal xa_be_wasm_vlh_sar_inst(auto ins, auto aff, auto sarm) {
  const auto op = al_str(xa_air_inst_op(ins));
  const auto ds = xa_air_inst_dsts(ins);
  const auto args = xa_air_inst_args(ins);
  if (!(al_is_pair(ds) &&
    al_is_null(al_tail(ds)) &&
    al_truthy(xa_be_wasm_vlh_i64_ty_p(xa_air_v_dst_type(al_head(ds)))) &&
    al_is_pair(args) &&
    al_is_pair(al_tail(args)))) {
    return sarm;
  } else {
    const auto a0 = al_nth(int64_t{0}, args);
    const auto a1 = al_nth(int64_t{1}, args);
    const auto dn = al_str(xa_air_v_dst_name(al_head(ds)));
    if (al_equal(op, "l.sar") &&
      al_eq(xa_air_v_op_tag(a0), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(a1), al_sym("imm-i"))) {
      const auto sh = xa_air_v_op_arg1(a1);
      if ((sh == int64_t{1}) || (sh == int64_t{2}) || (sh == int64_t{3})) {
        const auto vn = al_str(xa_air_v_op_arg1(a0));
        const auto p = al_get(aff, vn);
        const auto pow = [&]() -> AlVal {
          if (sh == int64_t{1}) {
            return int64_t{2};
          } else if (sh == int64_t{2}) {
            return int64_t{4};
          } else {
            return int64_t{8};
          }
        }();
        if (al_is_null(p)) {
          return al_put(sarm, dn, al_list(vn, sh, int64_t{1}, int64_t{0}));
        } else if ((al_div(al_tail(p), pow) * pow) == al_tail(p)) {
          return al_put(sarm, dn, al_list(al_head(p), sh, int64_t{1}, al_div(al_tail(p), pow)));
        } else {
          return sarm;
        }
      } else {
        return sarm;
      }
    } else if (al_equal(op, "l.shl") &&
      al_eq(xa_air_v_op_tag(a0), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(a1), al_sym("imm-i"))) {
      const auto k = xa_air_v_op_arg1(a1);
      if ((k == int64_t{1}) || (k == int64_t{2}) || (k == int64_t{3})) {
        const auto vn = al_str(xa_air_v_op_arg1(a0));
        const auto sp = al_get(sarm, vn);
        const auto sc = [&]() -> AlVal {
          if (k == int64_t{1}) {
            return int64_t{2};
          } else if (k == int64_t{2}) {
            return int64_t{4};
          } else {
            return int64_t{8};
          }
        }();
        if ((!al_is_null(sp)) && (al_nth(int64_t{2}, sp) == int64_t{1})) {
          return al_put(sarm, dn, al_list(
            al_nth(int64_t{0}, sp),
            al_nth(int64_t{1}, sp),
            sc,
            (al_nth(int64_t{3}, sp) * sc)
          ));
        } else {
          return sarm;
        }
      } else {
        return sarm;
      }
    } else {
      return sarm;
    }
  }
}

/// Collect shift/scale index descriptors across instructions `ii..n-1` of one block.
// local
[[nodiscard]] AlVal xa_be_wasm_vlh_sar_insts(auto insts, auto ii, auto n, auto aff, auto sarm) {
  if (ii >= n) {
    return sarm;
  } else {
    return xa_be_wasm_vlh_sar_insts(
      insts,
      al_fx_add(ii, int64_t{1}),
      n,
      aff,
      xa_be_wasm_vlh_sar_inst(xa_air_v_inst_at(insts, ii), aff, sarm)
    );
  }
}

/// Collect shift/scale index descriptors across all blocks `bi..nb-1`.
// local
[[nodiscard]] AlVal xa_be_wasm_vlh_sar_blks(auto blks, auto bi, auto nb, auto aff, auto sarm) {
  if (bi >= nb) {
    return sarm;
  } else {
    const auto insts = xa_air_blk_insts(xa_air_v_blk_at(blks, bi));
    return xa_be_wasm_vlh_sar_blks(
      blks,
      al_fx_add(bi, int64_t{1}),
      nb,
      aff,
      xa_be_wasm_vlh_sar_insts(insts, int64_t{0}, xa_air_v_ninsts(insts), aff, sarm)
    );
  }
}

/// Match SIMD byte-offset var `onm` against `((iv >> sh) * sc) + k`, returning `(list sh sc k)` or nil.
// local
[[nodiscard]] AlVal xa_be_wasm_vlh_match_off(auto onm, auto iv_nm, auto aff, auto sarm) {
  const auto ap = al_get(aff, onm);
  const auto u = al_if(al_is_null(ap), [&]() { return onm; }, [&]() { return al_head(ap); });
  const auto du = al_if(al_is_null(ap), [&]() { return int64_t{0}; }, [&]() { return al_tail(ap); });
  if (al_equal(u, iv_nm)) {
    return al_list(int64_t{0}, int64_t{1}, du);
  } else {
    const auto sp = al_get(sarm, u);
    if ((!al_is_null(sp)) && al_equal(al_nth(int64_t{0}, sp), iv_nm)) {
      return al_list(al_nth(int64_t{1}, sp), al_nth(int64_t{2}, sp), (al_nth(int64_t{3}, sp) + du));
    } else {
      return nullptr;
    }
  }
}

/// Scan body instructions `ii..n-1` collecting hoistable `v.load`/`v.store` spans `(base, sh, sc) -> (bsym sh sc lo hi keys)`.
// local
[[nodiscard]] AlVal xa_be_wasm_vlh_collect(auto insts, auto ii, auto n, auto bi, auto iv_nm, auto defs, auto hpm, auto inv_map, auto aff, auto sarm, auto cands) {
  if (ii >= n) {
    return cands;
  } else {
    const auto ins = xa_air_v_inst_at(insts, ii);
    const auto op = al_str(xa_air_inst_op(ins));
    if (!(al_equal(op, "v.load") || al_equal(op, "v.store"))) {
      return xa_be_wasm_vlh_collect(
        insts,
        al_fx_add(ii, int64_t{1}),
        n,
        bi,
        iv_nm,
        defs,
        hpm,
        inv_map,
        aff,
        sarm,
        cands
      );
    } else {
      const auto args = xa_air_inst_args(ins);
      const auto bop = al_nth(int64_t{1}, args);
      const auto oop = al_nth(int64_t{2}, args);
      if (!(al_eq(xa_air_v_op_tag(bop), al_sym("var")) && al_eq(xa_air_v_op_tag(oop), al_sym("var")))) {
        return xa_be_wasm_vlh_collect(
          insts,
          al_fx_add(ii, int64_t{1}),
          n,
          bi,
          iv_nm,
          defs,
          hpm,
          inv_map,
          aff,
          sarm,
          cands
        );
      } else {
        const auto bsym = xa_air_v_op_arg1(bop);
        const auto bnm = al_str(bsym);
        const auto inv_ok = ((!(al_is_null(al_get(hpm, bnm)))) ? (!(al_is_null(al_get(inv_map, bnm)))) : al_is_null(al_get(defs, bnm)));
        const auto mt = al_if(al_truthy(inv_ok), [&]() { return xa_be_wasm_vlh_match_off(al_str(xa_air_v_op_arg1(oop)), iv_nm, aff, sarm); }, [&]() { return nullptr; });
        if (al_is_null(mt)) {
          return xa_be_wasm_vlh_collect(
            insts,
            al_fx_add(ii, int64_t{1}),
            n,
            bi,
            iv_nm,
            defs,
            hpm,
            inv_map,
            aff,
            sarm,
            cands
          );
        } else {
          const auto sh = al_nth(int64_t{0}, mt);
          const auto sc = al_nth(int64_t{1}, mt);
          const auto k = al_nth(int64_t{2}, mt);
          const auto e = (k + int64_t{16});
          const auto ck = al_cat(bnm, al_cat(al_bytes_byte(int64_t{0}), al_cat(al_str(sh), al_cat(":", al_str(sc)))));
          const auto prev = al_get(cands, ck);
          const auto key = al_fx_add(al_fx_mul(bi, int64_t{4294967296LL}), ii);
          const auto ent = [&]() -> AlVal {
            if (al_is_null(prev)) {
              return al_list(bsym, sh, sc, k, e, al_list(key));
            } else {
              return al_list(
                bsym,
                sh,
                sc,
                al_if((k < al_nth(int64_t{3}, prev)), [&]() { return k; }, [&]() { return al_nth(int64_t{3}, prev); }),
                al_if((e > al_nth(int64_t{4}, prev)), [&]() { return e; }, [&]() { return al_nth(int64_t{4}, prev); }),
                al_cons(key, al_nth(int64_t{5}, prev))
              );
            }
          }();
          return xa_be_wasm_vlh_collect(
            insts,
            al_fx_add(ii, int64_t{1}),
            n,
            bi,
            iv_nm,
            defs,
            hpm,
            inv_map,
            aff,
            sarm,
            al_put(cands, ck, ent)
          );
        }
      }
    }
  }
}

/// Verify a 2-block loop `(lh, body)` has no safepoints/growth and collect all defs in `lh..body`.
// local
[[nodiscard]] AlVal xa_be_wasm_vlh_scan_pure(auto insts, auto ii, auto n, auto ng, auto defs) {
  if (ii >= n) {
    return al_cons(true, defs);
  } else {
    const auto ins = xa_air_v_inst_at(insts, ii);
    if (al_truthy(xa_be_wasm_safepoint_p(ins, ng)) || al_truthy(xa_be_wasm_may_grow_p(ins, ng))) {
      return al_cons(nullptr, defs);
    } else {
      return xa_be_wasm_vlh_scan_pure(
        insts,
        al_fx_add(ii, int64_t{1}),
        n,
        ng,
        xa_be_wasm_lh_add_params(xa_air_inst_dsts(ins), defs)
      );
    }
  }
}

/// Validate single back-edge from `body` to `lh`, returning `(cons step inv-map)` or nil.
// local
[[nodiscard]] AlVal xa_be_wasm_vlh_chk_back(auto args, auto iv_pi, auto iv_nm, auto hps, auto aff, auto hpm) {
  if (iv_pi >= xa_list_len(args)) {
    return nullptr;
  } else {
    const auto a = al_nth(iv_pi, args);
    if (!(al_eq(xa_air_v_op_tag(a), al_sym("var")))) {
      return nullptr;
    } else {
      const auto ap = al_get(aff, al_str(xa_air_v_op_arg1(a)));
      if ((!al_is_null(ap)) &&
        al_equal(al_head(ap), iv_nm) &&
        al_truthy(xa_be_wasm_vlh_step_p(al_tail(ap)))) {
        return al_cons(al_tail(ap), xa_be_wasm_vlh_keep_inv(hps, args, hpm));
      } else {
        return nullptr;
      }
    }
  }
}

/// Keep only header params in `inv` passed unchanged on the back-edge.
// local
[[nodiscard]] AlVal xa_be_wasm_vlh_keep_inv(auto hps, auto args, auto inv) {
  if (al_is_null(hps) || al_is_null(args)) {
    return inv;
  } else {
    const auto pn = al_str(xa_air_v_dst_name(al_head(hps)));
    const auto a = al_head(args);
    const auto same = (al_eq(xa_air_v_op_tag(a), al_sym("var")) && al_equal(al_str(xa_air_v_op_arg1(a)), pn));
    return xa_be_wasm_vlh_keep_inv(
      al_tail(hps),
      al_tail(args),
      al_if(al_truthy(same), [&]() { return inv; }, [&]() { return al_put(inv, pn, nullptr); })
    );
  }
}

/// Find instruction defining `nm` in `insts` (0..n-1), or nil.
// local
[[nodiscard]] AlVal xa_be_wasm_vlh_find_def(auto insts, auto ii, auto n, auto nm) {
  if (ii >= n) {
    return nullptr;
  } else {
    const auto ins = xa_air_v_inst_at(insts, ii);
    const auto ds = xa_air_inst_dsts(ins);
    if (al_is_pair(ds) && al_equal(al_str(xa_air_v_dst_name(al_head(ds))), nm)) {
      return ins;
    } else {
      return xa_be_wasm_vlh_find_def(insts, al_fx_add(ii, int64_t{1}), n, nm);
    }
  }
}

/// Find index of header parameter named `nm` in `ps`, or -1.
// local
[[nodiscard]] AlVal xa_be_wasm_vlh_param_idx(auto ps, auto nm, auto i) {
  if (al_is_null(ps)) {
    return int64_t{-1};
  } else if (al_equal(al_str(xa_air_v_dst_name(al_head(ps))), nm)) {
    return i;
  } else {
    return xa_be_wasm_vlh_param_idx(al_tail(ps), nm, al_fx_add(i, int64_t{1}));
  }
}

/// Build header parameter name map `pn -> t`.
// local
[[nodiscard]] AlVal xa_be_wasm_vlh_hpm(auto ps, auto m) {
  if (al_is_null(ps)) {
    return m;
  } else {
    return xa_be_wasm_vlh_hpm(al_tail(ps), al_put(m, al_str(xa_air_v_dst_name(al_head(ps))), true));
  }
}

/// Normalize `inm` through `aff` with scale 1, returning `(root . delta)`.
// local
[[nodiscard]] AlVal xa_be_wasm_vlh_norm1(auto inm, auto aff) {
  const auto ap = al_get(aff, inm);
  if (al_is_null(ap)) {
    return al_cons(inm, int64_t{0});
  } else {
    return ap;
  }
}

/// Commit valid SIMD candidate spans `cks` into `(cons skip-map check-specs)`.
// local
[[nodiscard]] AlVal xa_be_wasm_vlh_commit(auto cks, auto cands, auto iv_sym, auto lim_op, auto step, auto incl_p, auto skip, auto specs) {
  if (al_is_null(cks)) {
    return al_cons(skip, specs);
  } else {
    const auto e = al_get(cands, al_head(cks));
    const auto lo = al_nth(int64_t{3}, e);
    const auto hi = al_nth(int64_t{4}, e);
    if ((hi > lo) &&
      ((hi - lo) <= int64_t{4096}) &&
      (lo >= int64_t{-2147483648}) &&
      (hi <= int64_t{2147483647})) {
      return xa_be_wasm_vlh_commit(
        al_tail(cks),
        cands,
        iv_sym,
        lim_op,
        step,
        incl_p,
        xa_be_wasm_vlh_add_keys(al_nth(int64_t{5}, e), skip),
        al_cons(al_list(
          al_nth(int64_t{0}, e),
          iv_sym,
          lim_op,
          al_nth(int64_t{1}, e),
          al_nth(int64_t{2}, e),
          step,
          lo,
          hi,
          incl_p
        ), specs)
      );
    } else {
      return xa_be_wasm_vlh_commit(al_tail(cks), cands, iv_sym, lim_op, step, incl_p, skip, specs);
    }
  }
}

/// Add instruction keys `ks` into skip map `m`.
// local
[[nodiscard]] AlVal xa_be_wasm_vlh_add_keys(auto ks, auto m) {
  if (al_is_null(ks)) {
    return m;
  } else {
    return xa_be_wasm_vlh_add_keys(al_tail(ks), al_put(m, al_head(ks), true));
  }
}

/// Analyze one clean 2-block SIMD loop `(lh, lh+1)` for 2-version hoisted bounds checks, returning `(cons skip specs)` or nil.
// local
[[nodiscard]] AlVal xa_be_wasm_vlh_one_loop(auto blks, auto lh, auto le, auto stgts, auto bidx, auto ng, auto valtbl, auto aff, auto sarm) {
  if ((!(le == al_fx_add(lh, int64_t{1}))) || (!(al_is_null(al_get(stgts, lh))))) {
    return nullptr;
  } else {
    const auto hb = xa_air_v_blk_at(blks, lh);
    const auto bb = xa_air_v_blk_at(blks, le);
    const auto htm = xa_air_blk_term(hb);
    const auto btm = xa_air_blk_term(bb);
    if (!((!al_is_null(htm)) &&
      al_equal(al_str(xa_air_term_op(htm)), "br") &&
      (!al_is_null(btm)) &&
      al_equal(al_str(xa_air_term_op(btm)), "jump") &&
      al_is_null(xa_air_blk_params(bb)) &&
      al_equal(al_str(xa_air_v_op_arg1(al_head(xa_air_term_args(btm)))), al_str(xa_air_blk_name(hb))))) {
      return nullptr;
    } else {
      const auto targs = xa_air_term_args(htm);
      const auto ti0 = al_get(bidx, al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, targs))));
      const auto ti1 = al_get(bidx, al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, targs))));
      const auto body_true = (al_equal(ti0, le) && (!al_is_null(ti1)) && ((ti1 < lh) || (ti1 > le)));
      const auto exit_true = (al_equal(ti1, le) && (!al_is_null(ti0)) && ((ti0 < lh) || (ti0 > le)));
      if (!(al_truthy(body_true) || al_truthy(exit_true))) {
        return nullptr;
      } else {
        const auto hinsts = xa_air_blk_insts(hb);
        const auto binsts = xa_air_blk_insts(bb);
        const auto ca = al_nth(int64_t{0}, targs);
        const auto cins = [&]() -> AlVal {
          if (al_eq(xa_air_v_op_tag(ca), al_sym("var"))) {
            return xa_be_wasm_vlh_find_def(
              hinsts,
              int64_t{0},
              xa_air_v_ninsts(hinsts),
              al_str(xa_air_v_op_arg1(ca))
            );
          } else {
            return nullptr;
          }
        }();
        const auto cop = al_if(al_is_null(cins), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(cins)); });
        const auto incl_p = al_or(
          al_and(body_true, [&]() -> AlVal { return al_equal(cop, "l.le"); }),
          [&]() -> AlVal {
            return al_and(exit_true, [&]() -> AlVal { return al_equal(cop, "l.gt"); });
          }
        );
        const auto excl_p = al_or(
          al_and(body_true, [&]() -> AlVal { return al_equal(cop, "l.lt"); }),
          [&]() -> AlVal {
            return al_and(exit_true, [&]() -> AlVal { return al_equal(cop, "l.ge"); });
          }
        );
        if (!(al_truthy(incl_p) || al_truthy(excl_p))) {
          return nullptr;
        } else {
          const auto cargs = xa_air_inst_args(cins);
          const auto lhs = al_nth(int64_t{0}, cargs);
          const auto lim_op = al_nth(int64_t{1}, cargs);
          const auto iv_ap = al_if(al_eq(xa_air_v_op_tag(lhs), al_sym("var")), [&]() { return xa_be_wasm_vlh_norm1(al_str(xa_air_v_op_arg1(lhs)), aff); }, [&]() { return nullptr; });
          const auto hps = xa_air_blk_params(hb);
          const auto iv_nm = al_if(((!al_is_null(iv_ap)) && (al_tail(iv_ap) == int64_t{0})), [&]() { return al_head(iv_ap); }, [&]() { return nullptr; });
          const auto iv_pi = al_if(al_is_null(iv_nm), [&]() { return int64_t{-1}; }, [&]() { return xa_be_wasm_vlh_param_idx(hps, iv_nm, int64_t{0}); });
          const auto iv_ok = al_and(
            (iv_pi >= int64_t{0}),
            [&]() -> AlVal {
              return xa_be_wasm_vlh_i64_ty_p(xa_air_v_dst_type(al_nth(iv_pi, hps)));
            }
          );
          const auto p1 = al_if((!al_truthy(iv_ok)), [&]() { return al_cons(nullptr, nullptr); }, [&]() { return xa_be_wasm_vlh_scan_pure(hinsts, int64_t{0}, xa_air_v_ninsts(hinsts), ng, AlMap{}); });
          const auto p2 = al_if((!al_truthy(al_head(p1))), [&]() { return al_cons(nullptr, nullptr); }, [&]() { return xa_be_wasm_vlh_scan_pure(binsts, int64_t{0}, xa_air_v_ninsts(binsts), ng, al_tail(p1)); });
          if ((!al_truthy(iv_ok)) ||
            (!al_truthy(al_head(p2))) ||
            (xa_air_v_ninsts(binsts) > int64_t{64})) {
            return nullptr;
          } else {
            const auto defs = al_tail(p2);
            const auto hpm = xa_be_wasm_vlh_hpm(hps, AlMap{});
            const auto ber = xa_be_wasm_vlh_chk_back(
              xa_air_v_op_arg2(al_head(xa_air_term_args(btm))),
              iv_pi,
              iv_nm,
              hps,
              aff,
              hpm
            );
            if (al_is_null(ber)) {
              return nullptr;
            } else {
              const auto step = al_head(ber);
              const auto inv = al_tail(ber);
              const auto lim_ok = al_or(
                (al_eq(xa_air_v_op_tag(lim_op), al_sym("imm-i")) &&
                  (xa_air_v_op_arg1(lim_op) > int64_t{-34359738368LL}) &&
                  (xa_air_v_op_arg1(lim_op) <= int64_t{34359738368LL})),
                [&]() -> AlVal {
                  return al_and(
                    al_eq(xa_air_v_op_tag(lim_op), al_sym("var")),
                    [&]() -> AlVal {
                      return al_and(
                        xa_be_wasm_vlh_i64_ty_p(xa_air_v_op_type(lim_op, valtbl)),
                        [&]() -> AlVal {
                          return [&]() -> AlVal {
                            const auto lnm = al_str(xa_air_v_op_arg1(lim_op));
                            if (!(al_is_null(al_get(hpm, lnm)))) {
                              return (!(al_is_null(al_get(inv, lnm))));
                            } else {
                              return al_is_null(al_get(defs, lnm));
                            }
                          }();
                        }
                      );
                    }
                  );
                }
              );
              if (!al_truthy(lim_ok)) {
                return nullptr;
              } else {
                const auto cands = xa_be_wasm_vlh_collect(
                  binsts,
                  int64_t{0},
                  xa_air_v_ninsts(binsts),
                  le,
                  iv_nm,
                  defs,
                  hpm,
                  inv,
                  aff,
                  sarm,
                  AlMap{}
                );
                const auto cm = [&]() -> AlVal {
                  if (al_len(cands) == int64_t{0}) {
                    return nullptr;
                  } else {
                    return xa_be_wasm_vlh_commit(
                      al_map_keys(cands),
                      cands,
                      xa_air_v_dst_name(al_nth(iv_pi, hps)),
                      lim_op,
                      step,
                      incl_p,
                      AlMap{},
                      nullptr
                    );
                  }
                }();
                if (al_is_null(cm) || al_is_null(al_tail(cm))) {
                  return nullptr;
                } else {
                  return cm;
                }
              }
            }
          }
        }
      }
    }
  }
}

/// Plan 2-version SIMD loop bounds-check hoisting across all loops `hs` in `scfg`; returns map `lh -> (skip . specs)`.
// local
[[nodiscard]] AlVal xa_be_wasm_vlh_all(auto hs, auto blks, auto lend, auto stgts, auto bidx, auto ng, auto valtbl, auto aff, auto sarm, auto acc) {
  if (al_is_null(hs)) {
    return acc;
  } else {
    const auto lh = al_head(hs);
    const auto r = xa_be_wasm_vlh_one_loop(blks, lh, al_get(lend, lh), stgts, bidx, ng, valtbl, aff, sarm);
    return xa_be_wasm_vlh_all(
      al_tail(hs),
      blks,
      lend,
      stgts,
      bidx,
      ng,
      valtbl,
      aff,
      sarm,
      al_if(al_is_null(r), [&]() { return acc; }, [&]() { return al_put(acc, lh, r); })
    );
  }
}

/// Map block name strings to block indices `0..nb-1` for SIMD loop hoisting.
// local
[[nodiscard]] AlVal xa_be_wasm_vlh_bidx(auto blks, auto bi, auto nb, auto m) {
  if (bi >= nb) {
    return m;
  } else {
    return xa_be_wasm_vlh_bidx(
      blks,
      al_fx_add(bi, int64_t{1}),
      nb,
      al_put(m, al_str(xa_air_blk_name(xa_air_v_blk_at(blks, bi))), bi)
    );
  }
}

/// Build map `lh -> (skip-map . check-specs)` of hoistable 2-block SIMD loops for structured CFG `scfg`.
[[nodiscard]] AlVal xa_be_wasm_vlh_plan(auto blks, auto nb, auto scfg, auto ng, auto valtbl, auto aff) {
  if (al_is_null(scfg)) {
    return AlMap{};
  } else {
    const auto lend = al_nth(int64_t{1}, scfg);
    if (al_len(lend) == int64_t{0}) {
      return AlMap{};
    } else {
      const auto sarm = xa_be_wasm_vlh_sar_blks(blks, int64_t{0}, nb, aff, AlMap{});
      return xa_be_wasm_vlh_all(
        al_map_keys(lend),
        blks,
        lend,
        al_nth(int64_t{3}, scfg),
        xa_be_wasm_vlh_bidx(blks, int64_t{0}, nb, AlMap{}),
        ng,
        valtbl,
        aff,
        sarm,
        AlMap{}
      );
    }
  }
}

/// Apply `(x >> sh) * sc` on i64 top-of-stack for SIMD hoisted bounds check.
// local
[[nodiscard]] AlVal xa_be_wasm_vlh_scale(auto sh, auto sc, auto acc) {
  const auto a0 = al_if((sh > int64_t{0}), [&]() { return xa_obj_wasm_op(int64_t{135}, xa_obj_wasm_i64_const(sh, acc)); }, [&]() { return acc; });
  if (sc == int64_t{1}) {
    return a0;
  } else if (sc == int64_t{2}) {
    return xa_obj_wasm_op(int64_t{134}, xa_obj_wasm_i64_const(int64_t{1}, a0));
  } else if (sc == int64_t{4}) {
    return xa_obj_wasm_op(int64_t{134}, xa_obj_wasm_i64_const(int64_t{2}, a0));
  } else {
    return xa_obj_wasm_op(int64_t{134}, xa_obj_wasm_i64_const(int64_t{3}, a0));
  }
}

/// Push exact last loop-counter value `iv_max` (handles both inclusive `<= lim` and exclusive `< lim`).
// local
[[nodiscard]] AlVal xa_be_wasm_vlh_push_ivmax(auto iv_op, auto lim_op, auto step, auto incl_p, auto fx, auto mc, auto acc) {
  const auto r0 = xa_be_wasm_op(lim_op, int64_t{126}, nullptr, fx, mc, acc);
  const auto a0 = al_if(al_truthy(incl_p), [&]() { return al_head(r0); }, [&]() { return xa_obj_wasm_op(int64_t{125}, xa_obj_wasm_i64_const(int64_t{1}, al_head(r0))); });
  if (step == int64_t{1}) {
    return al_cons(a0, al_tail(r0));
  } else {
    const auto ta = al_get(fx, "ta");
    const auto a1 = xa_obj_wasm_local_tee(ta, a0);
    const auto r1 = xa_be_wasm_op(
      iv_op,
      int64_t{126},
      nullptr,
      fx,
      al_tail(r0),
      xa_obj_wasm_local_get(ta, a1)
    );
    const auto a2 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = al_head(r1);
      [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_op(int64_t{125}, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_i64_const((step - int64_t{1}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_obj_wasm_op(int64_t{131}, _x_th_3);
      return xa_obj_wasm_op(int64_t{125}, _x_th_4);
    }();
    return al_cons(a2, al_tail(r1));
  }
}

/// Push i32 boolean (`1` = safe, `0` = fallback) checking `[base + off - 4096] <=u (memlim - span)`.
// local
[[nodiscard]] AlVal xa_be_wasm_vlh_chk_le(auto span, [[maybe_unused]] auto fx, auto acc) {
  const auto lim = xa_be_wasm_g_lim(span);
  if (al_is_null(lim)) {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_global_get(xa_be_wasm_g_memlim(), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_i64_const(span, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_obj_wasm_op(int64_t{125}, _x_th_3);
    return xa_obj_wasm_op(int64_t{88}, _x_th_4);
  } else {
    return xa_obj_wasm_op(int64_t{88}, xa_obj_wasm_global_get(lim, acc));
  }
}

/// Push non-trapping i32 boolean (`1` if all SIMD accesses in `specs` stay in `[4096, memlim)`, else `0`).
[[nodiscard]] AlVal xa_be_wasm_vlh_emit_guard(auto specs, auto fx, auto mc, auto acc) {
  const auto s0 = al_head(specs);
  const auto iv_op = al_list(al_sym("var"), al_nth(int64_t{1}, s0));
  const auto lim_op = al_nth(int64_t{2}, s0);
  const auto step = al_nth(int64_t{5}, s0);
  const auto incl_p = al_nth(int64_t{8}, s0);
  const auto r0 = xa_be_wasm_op(iv_op, int64_t{126}, nullptr, fx, mc, acc);
  const auto r1 = xa_be_wasm_op(lim_op, int64_t{126}, nullptr, fx, al_tail(r0), al_head(r0));
  const auto a1 = xa_obj_wasm_if(
    int64_t{127},
    xa_obj_wasm_op((al_truthy(incl_p) ? int64_t{85} : int64_t{89}), al_head(r1))
  );
  const auto a2 = xa_obj_wasm_else(xa_obj_wasm_i32_const(int64_t{1}, a1));
  const auto r2 = xa_be_wasm_op(iv_op, int64_t{126}, nullptr, fx, al_tail(r1), a2);
  const auto a3 = xa_obj_wasm_op(int64_t{89}, xa_obj_wasm_i64_const(int64_t{-34359738368LL}, al_head(r2)));
  const auto r3 = xa_be_wasm_op(lim_op, int64_t{126}, nullptr, fx, al_tail(r2), a3);
  const auto a4 = xa_obj_wasm_op(
    int64_t{113},
    xa_obj_wasm_op(int64_t{87}, xa_obj_wasm_i64_const(int64_t{34359738368LL}, al_head(r3)))
  );
  const auto r4 = xa_be_wasm_vlh_push_ivmax(iv_op, lim_op, step, incl_p, fx, al_tail(r3), a4);
  const auto a5 = xa_obj_wasm_local_set(al_get(fx, "tb"), al_head(r4));
  const auto r4b = xa_be_wasm_op(
    iv_op,
    int64_t{126},
    nullptr,
    fx,
    al_tail(r4),
    xa_obj_wasm_local_get(al_get(fx, "tb"), a5)
  );
  const auto a5b = xa_obj_wasm_op(
    int64_t{113},
    xa_obj_wasm_op(
      int64_t{89},
      xa_obj_wasm_i64_const(
        al_fx_mul(step, int64_t{8}),
        xa_obj_wasm_op(int64_t{125}, al_head(r4b))
      )
    )
  );
  const auto r5 = xa_be_wasm_vlh_guard_specs(specs, iv_op, fx, al_tail(r4b), a5b);
  return al_cons(xa_obj_wasm_end(al_head(r5)), al_tail(r5));
}

/// AND per-spec endpoint checks `[iv_0, iv_max]` onto the i32 guard value on top of stack (`$tb` holds `iv_max`).
// local
[[nodiscard]] AlVal xa_be_wasm_vlh_guard_specs(auto specs, auto iv_op, auto fx, auto mc, auto acc) {
  if (al_is_null(specs)) {
    return al_cons(acc, mc);
  } else {
    const auto s = al_head(specs);
    const auto base_op = al_list(al_sym("var"), al_nth(int64_t{0}, s));
    const auto sh = al_nth(int64_t{3}, s);
    const auto sc = al_nth(int64_t{4}, s);
    const auto lo = al_nth(int64_t{6}, s);
    const auto span = (al_nth(int64_t{7}, s) - lo);
    const auto r0 = xa_be_wasm_op(base_op, int64_t{126}, nullptr, fx, mc, acc);
    const auto r1 = xa_be_wasm_op(iv_op, int64_t{126}, nullptr, fx, al_tail(r0), al_head(r0));
    const auto a1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = xa_be_wasm_vlh_scale(sh, sc, al_head(r1));
      [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_op(int64_t{124}, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_i64_const((lo - int64_t{4096}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_obj_wasm_op(int64_t{124}, _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = xa_be_wasm_vlh_chk_le(span, fx, _x_th_4);
      return xa_obj_wasm_op(int64_t{113}, _x_th_5);
    }();
    const auto r2 = xa_be_wasm_op(base_op, int64_t{126}, nullptr, fx, al_tail(r1), a1);
    const auto a2 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = xa_be_wasm_vlh_scale(sh, sc, xa_obj_wasm_local_get(al_get(fx, "tb"), al_head(r2)));
      [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_op(int64_t{124}, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_i64_const((lo - int64_t{4096}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_obj_wasm_op(int64_t{124}, _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = xa_be_wasm_vlh_chk_le(span, fx, _x_th_4);
      return xa_obj_wasm_op(int64_t{113}, _x_th_5);
    }();
    return xa_be_wasm_vlh_guard_specs(al_tail(specs), iv_op, fx, al_tail(r2), a2);
  }
}

/// Emit unchecked i32 address `wrap(base + off)` for a loop-hoisted proven-in-bounds SIMD access; returns `(list acc mc mo)`.
/// Compute an already-proven-safe unchecked i32 address `(base + off)` for `v.load`/`v.store`, reusing hoisted
/// `b32-map` locals and `mchk-span["aff"]` constant displacements when available so SIMD loops emit `i32.add` + `off=k`.
[[nodiscard]] AlVal xa_be_wasm_vmem_addr_unck(auto base, auto off, auto max_mo, auto fx, auto mc, auto acc) {
  const auto bm = al_get(fx, "b32-map");
  const auto bl = al_if(((!al_is_null(bm)) && al_eq(xa_air_v_op_tag(base), al_sym("var"))), [&]() { return al_get(bm, al_str(xa_air_v_op_arg1(base))); }, [&]() { return nullptr; });
  const auto sp = al_get(fx, "mchk-span");
  const auto aff = al_if(al_is_null(sp), [&]() { return nullptr; }, [&]() { return al_get(sp, "aff"); });
  const auto ap = al_if(((!al_is_null(aff)) && al_eq(xa_air_v_op_tag(off), al_sym("var"))), [&]() { return al_get(aff, al_str(xa_air_v_op_arg1(off))); }, [&]() { return nullptr; });
  const auto il = [&]() -> AlVal {
    if ((!al_is_null(bm)) &&
      (!al_is_null(ap)) &&
      (al_tail(ap) >= int64_t{0}) &&
      (al_tail(ap) <= max_mo)) {
      return al_get(bm, al_head(ap));
    } else {
      return nullptr;
    }
  }();
  if (!al_is_null(il)) {
    const auto r0 = [&]() -> AlVal {
      if (!al_is_null(bl)) {
        return al_cons(xa_obj_wasm_local_get(bl, acc), mc);
      } else {
        const auto rb = xa_be_wasm_op(base, int64_t{126}, nullptr, fx, mc, acc);
        return al_cons(xa_obj_wasm_op(int64_t{167}, al_head(rb)), al_tail(rb));
      }
    }();
    return al_list(
      xa_obj_wasm_op(int64_t{106}, xa_obj_wasm_local_get(il, al_head(r0))),
      al_tail(r0),
      al_tail(ap)
    );
  } else if (al_eq(xa_air_v_op_tag(off), al_sym("imm-i"))) {
    const auto k = xa_air_v_op_arg1(off);
    const auto r0 = xa_be_wasm_op(base, int64_t{126}, nullptr, fx, mc, acc);
    if ((k >= int64_t{0}) && (k <= max_mo)) {
      return al_list(xa_obj_wasm_op(int64_t{167}, al_head(r0)), al_tail(r0), k);
    } else {
      return al_list(
        xa_obj_wasm_op(
          int64_t{167},
          xa_obj_wasm_op(int64_t{124}, xa_obj_wasm_i64_const(k, al_head(r0)))
        ),
        al_tail(r0),
        int64_t{0}
      );
    }
  } else {
    const auto r0 = xa_be_wasm_op(base, int64_t{126}, nullptr, fx, mc, acc);
    const auto r1 = xa_be_wasm_op(off, int64_t{126}, nullptr, fx, al_tail(r0), al_head(r0));
    return al_list(
      xa_obj_wasm_op(int64_t{167}, xa_obj_wasm_op(int64_t{124}, al_head(r1))),
      al_tail(r1),
      int64_t{0}
    );
  }
}

/// Merge extra skip keys `ks` from `extra` into `base-skip` map.
[[nodiscard]] AlVal xa_be_wasm_vlh_merge_skip(auto ks, auto extra, auto base_skip) {
  if (al_is_null(ks)) {
    return base_skip;
  } else {
    return xa_be_wasm_vlh_merge_skip(al_tail(ks), extra, al_put(base_skip, al_head(ks), true));
  }
}

/// Emit `v.load` or `v.store` (unchecked fast path when `mchk-skip` covers `(bi, ii)`, else `xa-be-wasm-vmem-addr`).
[[nodiscard]] AlVal xa_be_wasm_emit_vmem(auto ins, auto bi, auto ii, auto store_p, auto fx, auto mc, auto acc) {
  const auto args = xa_air_inst_args(ins);
  const auto dsts = xa_air_inst_dsts(ins);
  [[maybe_unused]] const auto _vi = xa_be_wasm_vinfo(al_if(al_truthy(store_p), [&]() { return xa_be_wasm_vop_ty(al_nth(int64_t{3}, args), fx); }, [&]() { return xa_air_v_dst_type(al_head(dsts)); }));
  const auto skip = al_get(fx, "mchk-skip");
  const auto unck = ((!al_is_null(skip)) &&
    (!(al_is_null(al_get(skip, al_fx_add(al_fx_mul(bi, int64_t{4294967296LL}), ii))))));
  const auto r0 = [&]() -> AlVal {
    if (al_truthy(unck)) {
      return xa_be_wasm_vmem_addr_unck(
        al_nth(int64_t{1}, args),
        al_nth(int64_t{2}, args),
        int64_t{4096},
        fx,
        mc,
        acc
      );
    } else if (al_truthy(xa_be_wasm_inline_mem_p(bi, fx, mc))) {
      const auto ri = xa_be_wasm_addr_inline(
        al_nth(int64_t{1}, args),
        al_nth(int64_t{2}, args),
        int64_t{16},
        fx,
        mc,
        acc
      );
      return al_list(al_head(ri), al_tail(ri), xa_be_wasm_moff(al_nth(int64_t{2}, args)));
    } else {
      return xa_be_wasm_vmem_addr(al_nth(int64_t{1}, args), al_nth(int64_t{2}, args), fx, mc, acc);
    }
  }();
  if (al_truthy(store_p)) {
    const auto r1 = xa_be_wasm_op(
      al_nth(int64_t{3}, args),
      int64_t{123},
      nullptr,
      fx,
      al_nth(int64_t{1}, r0),
      al_head(r0)
    );
    return al_cons(xa_be_wasm_store_ty_o("vec", al_nth(int64_t{2}, r0), al_head(r1)), al_tail(r1));
  } else {
    return al_cons(xa_be_wasm_set(
      xa_air_v_dst_name(al_head(dsts)),
      int64_t{123},
      fx,
      xa_be_wasm_load_ty_o("vec", al_nth(int64_t{2}, r0), al_head(r0))
    ), al_nth(int64_t{1}, r0));
  }
}

/// Emit `h.const`, `l.fix.word`, `l.tag`, or `l.addr` with direct shadow-slot pre-push when `d0` is slot-resident.
[[nodiscard]] AlVal xa_be_wasm_emit_slot_op(auto ins, auto op, auto d0, auto fx, auto mc, auto acc) {
  const auto args = xa_air_inst_args(ins);
  const auto sk = xa_be_wasm_slot_of(d0, fx);
  return xa_be_wasm_str_case(
    op,
    "h.const"([&]() -> AlVal {
      if (!(al_is_null(xa_be_wasm_kconst_of(d0, fx)))) {
        return al_cons(acc, mc);
      } else {
        const auto vt = xa_be_wasm_lvt(d0, fx);
        const auto r = xa_be_wasm_op(al_head(args), vt, true, fx, mc, xa_be_wasm_slot_pre(sk, fx, acc));
        return al_cons(xa_be_wasm_set_pre(d0, sk, vt, fx, al_head(r)), al_tail(r));
      }
    }()),
    "l.fix.word"([&]() -> AlVal {
      if (al_truthy(xa_be_a64_attr_flag_p(xa_air_inst_attrs(ins), "tag0"))) {
        return xa_be_wasm_move(ins, fx, mc, acc);
      } else {
        const auto r = xa_be_wasm_op(
          al_head(args),
          int64_t{126},
          nullptr,
          fx,
          mc,
          xa_be_wasm_slot_pre(sk, fx, acc)
        );
        return al_cons(xa_be_wasm_set_pre(
          d0,
          sk,
          int64_t{126},
          fx,
          al_cons(int64_t{131}, xa_obj_wasm_i64_const(int64_t{-8}, al_head(r)))
        ), al_tail(r));
      }
    }()),
    "l.tag"([&]() -> AlVal {
      const auto r = xa_be_wasm_op(
        al_head(args),
        int64_t{126},
        nullptr,
        fx,
        mc,
        xa_be_wasm_slot_pre(sk, fx, acc)
      );
      return al_cons(xa_be_wasm_set_pre(
        d0,
        sk,
        int64_t{126},
        fx,
        al_cons(int64_t{124}, xa_obj_wasm_i64_const(xa_air_v_op_arg1(al_nth(int64_t{1}, args)), al_head(r)))
      ), al_tail(r));
    }()),
    else_(
      [&]() -> AlVal {
        const auto r = xa_be_wasm_op(
          al_head(args),
          int64_t{126},
          nullptr,
          fx,
          mc,
          xa_be_wasm_slot_pre(sk, fx, acc)
        );
        return al_cons(xa_be_wasm_set_pre(
          d0,
          sk,
          int64_t{126},
          fx,
          al_cons(int64_t{131}, xa_obj_wasm_i64_const(int64_t{-8}, al_head(r)))
        ), al_tail(r));
      }()
    )
  );
}

/// Fast exact f32 bit pattern for common float constants, avoiding `f64.const + f32.demote_f64` (returns u32 bits or nil).
[[nodiscard]] AlVal xa_be_wasm_f32_exact_bits(auto f64_bits) {
  if (f64_bits == int64_t{0}) {
    return int64_t{0};
  } else if (f64_bits == int64_t{-9223372036854775807LL-1}) {
    return int64_t{2147483648LL};
  } else if (f64_bits == int64_t{4607182418800017408LL}) {
    return int64_t{1065353216};
  } else if (f64_bits == int64_t{-4616189618054758400LL}) {
    return int64_t{3212836864LL};
  } else if (f64_bits == int64_t{4602678819172646912LL}) {
    return int64_t{1056964608};
  } else if (f64_bits == int64_t{4611686018427387904LL}) {
    return int64_t{1073741824};
  } else {
    return nullptr;
  }
}

