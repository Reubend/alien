// [Alien pure view (cpp) | 191 fns, 0 structs | 7 effectful]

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
template <typename T> inline bool al_is_map(const T& x) {
  if constexpr (requires { typename std::decay_t<T>::mapped_type; }) { (void)x; return true; }
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_map(*x);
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
template <typename C1, typename C2> inline auto al_append(C1 a, const C2& b) {
  if constexpr (requires { a.insert(a.end(), b.begin(), b.end()); }) a.insert(a.end(), b.begin(), b.end());
  else { (void)b; }
  return a;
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
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}
inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {
  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;
  const auto pos = s.find(pat, static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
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
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }
inline std::string al_bytes_u32(int64_t) { return std::string(4, '\0'); }
inline std::string al_bytes_u64(int64_t) { return std::string(8, '\0'); }
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline std::string al_read_file(const std::string&) { return {}; }

[[nodiscard]] AlVal xa_dw_zeros(auto n);
[[nodiscard]] AlVal xa_dw_zeros_loop(auto n, auto z);
[[nodiscard]] AlVal xa_dw_digits_loop(auto s, auto i, auto n, auto acc);
[[nodiscard]] AlVal xa_dw_data_names(auto s, auto i, auto n, auto acc);
[[nodiscard]] AlVal xa_dw_variant_names(auto v, auto fields, auto acc);
[[nodiscard]] AlVal xa_dw_impl_entries(auto s, auto n, auto he, auto acc);
[[nodiscard]] AlVal xa_dw_impl_methods(auto s, auto i, auto n, auto tr, auto ty, auto acc);
[[nodiscard]] AlVal xa_dw_forms_offs(auto fofs, auto acc);
[[nodiscard]] AlVal xa_dw_forms_lines(auto fofs, auto lm, auto acc);
[[nodiscard]] AlVal xa_dw_ents_offs(auto ents, auto acc);
[[nodiscard]] AlVal xa_dw_ents_names(auto ents, auto acc);
[[nodiscard]] AlVal xa_dw_ents_lines(auto ents, auto lm, auto acc);
[[nodiscard]] AlVal xa_dw_off_line_map(auto offs, auto lines, auto m);
[[nodiscard]] AlVal xa_dw_lam_key(auto pfx, auto idx);
[[nodiscard]] AlVal xa_dw_str_less_p(auto a, auto b, auto i);
[[nodiscard]] AlVal xa_dw_user_fl(auto uname, auto ctx);
[[nodiscard]] AlVal xa_dw_get2(auto m, auto a, auto b);
[[nodiscard]] AlVal xa_dw_scan_files(auto paths, auto file, auto m, auto init, auto fm);
[[nodiscard]] AlVal xa_dw_norm_segs(auto p, auto i, auto n, auto acc);
[[nodiscard]] AlVal xa_dw_norm_join(auto segs, auto acc);
[[nodiscard]] AlVal xa_dw_dir_prefix_p(auto p, auto old);
[[nodiscard]] AlVal xa_dw_collect_inl_callees(auto nodes, auto seen, auto acc);
[[nodiscard]] AlVal xa_dw_inl_dies(auto nodes, auto abs_map, auto acc);
[[nodiscard]] AlVal xa_dw_aranges_tuples(auto runs, auto acc);
[[nodiscard]] AlVal xa_dw_label_syms(auto lbls, auto addr, auto size, auto acc);
[[nodiscard]] AlVal xa_dw_butlast(auto xs, auto acc);
[[nodiscard]] AlVal xa_dw_last(auto xs);
[[nodiscard]] AlVal xa_dw_set_data(auto s, auto d);

/// One-byte string.
[[nodiscard]] AlVal xa_dw_u8(auto v) {
  return al_bytes_byte((v & int64_t{255}));
}

/// Little-endian 16-bit string.
[[nodiscard]] AlVal xa_dw_u16(auto v) {
  return al_sub(al_bytes_u32((v & int64_t{65535})), int64_t{0}, int64_t{2});
}

/// Little-endian 32-bit string.
[[nodiscard]] AlVal xa_dw_u32(auto v) {
  return al_bytes_u32((v & int64_t{4294967295LL}));
}

/// Little-endian 64-bit string of a non-negative fixnum.
[[nodiscard]] AlVal xa_dw_u64(auto v) {
  return al_bytes_u64(v);
}

/// NUL-terminated copy of a string.
[[nodiscard]] AlVal xa_dw_cstr(auto s) {
  return al_cat(s, al_bytes_byte(int64_t{0}));
}

/// ULEB128 encoding of a non-negative integer.
[[nodiscard]] AlVal xa_dw_uleb(auto v) {
  return xa_dwc_bytes(xa_dwc_uleb(v, nullptr));
}

/// Push the SLEB128 encoding of an integer onto a reversed byte list.
[[nodiscard]] AlVal xa_dw_sleb_rev(auto v, auto acc) {
  const auto lo = (v & int64_t{127});
  const auto hi = al_shr(v, int64_t{7});
  const auto done = (((hi == int64_t{0}) && ((lo & int64_t{64}) == int64_t{0})) ||
    ((hi == int64_t{-1}) && (!((lo & int64_t{64}) == int64_t{0}))));
  if (al_truthy(done)) {
    return al_cons(lo, acc);
  } else {
    return xa_dw_sleb_rev(hi, al_cons((lo | int64_t{128}), acc));
  }
}

/// SLEB128 encoding of an integer.
[[nodiscard]] AlVal xa_dw_sleb(auto v) {
  return xa_dwc_bytes(xa_dw_sleb_rev(v, nullptr));
}

/// Concatenate a list of strings (the empty string for an empty list).
[[nodiscard]] AlVal xa_dw_join(auto xs) {
  if (al_is_null(xs)) {
    return "";
  } else {
    return al_bytes_concat(xs);
  }
}

/// Zero bytes that pad `n` up to a multiple of `a`.
[[nodiscard]] AlVal xa_dw_pad(auto n, auto a) {
  const auto r = al_mod(n, a);
  if (r == int64_t{0}) {
    return "";
  } else {
    return xa_dw_zeros(al_fx_sub(a, r));
  }
}

/// String of `n` zero bytes.
[[nodiscard]] AlVal xa_dw_zeros(auto n) {
  if (n <= int64_t{0}) {
    return "";
  } else {
    return xa_dw_zeros_loop(n, al_bytes_u64(int64_t{0}));
  }
}

/// Grow a zero string geometrically until it covers `n` bytes.
[[nodiscard]] AlVal xa_dw_zeros_loop(auto n, auto z) {
  if (al_len(z) >= n) {
    return al_sub(z, int64_t{0}, n);
  } else {
    return xa_dw_zeros_loop(n, al_cat(z, z));
  }
}

/// True when `s` starts with `p`.
[[nodiscard]] AlVal xa_dw_prefix_p(auto s, auto p) {
  return ((al_len(s) >= al_len(p)) && al_string_eq_at(s, int64_t{0}, p));
}

/// Parse the decimal digits of `s` from `i` to the end (nil when any byte is not a digit or there are none).
[[nodiscard]] AlVal xa_dw_digits(auto s, auto i) {
  const auto n = al_len(s);
  if (i >= n) {
    return nullptr;
  } else {
    return xa_dw_digits_loop(s, i, n, int64_t{0});
  }
}

/// Accumulate decimal digits of `s[i..n)` into `acc`.
[[nodiscard]] AlVal xa_dw_digits_loop(auto s, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto d = al_fx_sub(al_at(s, i), int64_t{48});
    if ((d >= int64_t{0}) && (d <= int64_t{9})) {
      return xa_dw_digits_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_add(al_fx_mul(acc, int64_t{10}), d)
      );
    } else {
      return nullptr;
    }
  }
}

/// Skip whitespace and `;` comments from `i`.
[[nodiscard]] AlVal xa_dw_skip_ws(auto s, auto i, auto n) {
  const auto j = xa_std_skip_ws(s, i, n);
  if ((j < n) && (al_at(s, j) == int64_t{59})) {
    return xa_dw_skip_ws(s, xa_std_skip_comment(s, al_fx_add(j, int64_t{1}), n), n);
  } else {
    return j;
  }
}

/// Index just past the terminator `term` of a string or bar symbol whose body starts at `i` (escapes skip a byte).
[[nodiscard]] AlVal xa_dw_skip_delim(auto s, auto i, auto n, auto term) {
  if (i >= n) {
    return n;
  } else if (al_at(s, i) == int64_t{92}) {
    return xa_dw_skip_delim(s, al_fx_add(i, int64_t{2}), n, term);
  } else if (al_at(s, i) == term) {
    return al_fx_add(i, int64_t{1});
  } else {
    return xa_dw_skip_delim(s, al_fx_add(i, int64_t{1}), n, term);
  }
}

/// Index just past the complete datum that starts at or after `i` (`depth` open lists so far); n at end of text.
[[nodiscard]] AlVal xa_dw_skip_datum(auto s, auto i, auto n, auto depth) {
  const auto j = xa_dw_skip_ws(s, i, n);
  if (j >= n) {
    return n;
  } else {
    const auto c = al_at(s, j);
    if (c == int64_t{40}) {
      return xa_dw_skip_datum(s, al_fx_add(j, int64_t{1}), n, al_fx_add(depth, int64_t{1}));
    } else if ((c == int64_t{35}) &&
      (al_fx_add(j, int64_t{1}) < n) &&
      (al_at(s, al_fx_add(j, int64_t{1})) == int64_t{40})) {
      return xa_dw_skip_datum(s, al_fx_add(j, int64_t{2}), n, al_fx_add(depth, int64_t{1}));
    } else if (c == int64_t{41}) {
      if (depth <= int64_t{1}) {
        return al_fx_add(j, int64_t{1});
      } else {
        return xa_dw_skip_datum(s, al_fx_add(j, int64_t{1}), n, al_fx_sub(depth, int64_t{1}));
      }
    } else if ((c == int64_t{39}) || (c == int64_t{96})) {
      return xa_dw_skip_datum(s, al_fx_add(j, int64_t{1}), n, depth);
    } else if (c == int64_t{44}) {
      return xa_dw_skip_datum(
        s,
        al_if(((al_fx_add(j, int64_t{1}) < n) && (al_at(s, al_fx_add(j, int64_t{1})) == int64_t{64})), [&]() { return al_fx_add(j, int64_t{2}); }, [&]() { return al_fx_add(j, int64_t{1}); }),
        n,
        depth
      );
    } else if ((c == int64_t{34}) || (c == int64_t{124})) {
      const auto e = xa_dw_skip_delim(s, al_fx_add(j, int64_t{1}), n, c);
      if (depth == int64_t{0}) {
        return e;
      } else {
        return xa_dw_skip_datum(s, e, n, depth);
      }
    } else {
      const auto e = xa_std_scan_atom(s, al_fx_add(j, int64_t{1}), n);
      if (depth == int64_t{0}) {
        return e;
      } else {
        return xa_dw_skip_datum(s, e, n, depth);
      }
    }
  }
}

/// Decode the escapes of a bar-symbol body as the reader does (`xa-std-unesc`: `\n`, `\t`, `\r`, else the byte itself).
[[nodiscard]] AlVal xa_dw_unbar(auto s, auto i, auto n, auto acc) {
  if (i >= n) {
    return xa_dw_join(al_reverse(acc));
  } else if ((al_at(s, i) == int64_t{92}) && (al_fx_add(i, int64_t{1}) < n)) {
    return xa_dw_unbar(
      s,
      al_fx_add(i, int64_t{2}),
      n,
      al_cons(xa_std_unesc(al_sub(s, al_fx_add(i, int64_t{1}), al_fx_add(i, int64_t{2}))), acc)
    );
  } else {
    return xa_dw_unbar(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(al_sub(s, i, al_fx_add(i, int64_t{1})), acc)
    );
  }
}

/// The symbol token at or after `i` as `(downcased-text . end)`, or nil when the next datum is not a symbol.
[[nodiscard]] AlVal xa_dw_read_sym(auto s, auto i, auto n) {
  const auto j = xa_dw_skip_ws(s, i, n);
  if (j >= n) {
    return nullptr;
  } else if (al_at(s, j) == int64_t{124}) {
    const auto e = xa_dw_skip_delim(s, al_fx_add(j, int64_t{1}), n, int64_t{124});
    return al_cons(al_string_downcase(xa_dw_unbar(s, al_fx_add(j, int64_t{1}), al_fx_sub(e, int64_t{1}), nullptr)), e);
  } else if (al_truthy(xa_std_is_delim(al_at(s, j)))) {
    return nullptr;
  } else {
    const auto e = xa_std_scan_atom(s, al_fx_add(j, int64_t{1}), n);
    return al_cons(al_string_downcase(al_sub(s, j, e)), e);
  }
}

/// The name of a definition whose header follows `i`: a plain symbol, or the first symbol of a generic header list.
[[nodiscard]] AlVal xa_dw_read_def_name(auto s, auto i, auto n) {
  const auto j = xa_dw_skip_ws(s, i, n);
  if ((j < n) && (al_at(s, j) == int64_t{40})) {
    const auto r = xa_dw_read_sym(s, al_fx_add(j, int64_t{1}), n);
    if (al_is_null(r)) {
      return nullptr;
    } else {
      return al_head(r);
    }
  } else {
    const auto r = xa_dw_read_sym(s, j, n);
    if (al_is_null(r)) {
      return nullptr;
    } else {
      return al_head(r);
    }
  }
}

/// True for a head that defines one compiled function named by the form's second element.
[[nodiscard]] AlVal xa_dw_def_head_p(auto hd) {
  return (al_equal(hd, "def") ||
    al_equal(hd, "def-") ||
    al_equal(hd, "defun") ||
    al_equal(hd, "defun-local"));
}

/// True for a head that declares rather than runs code (it does not start the top-level init code).
[[nodiscard]] AlVal xa_dw_decl_head_p(auto hd) {
  return al_or(
    xa_dw_def_head_p(hd),
    [&]() -> AlVal {
      return (al_equal(hd, "defmacro") ||
        al_equal(hd, "struct") ||
        al_equal(hd, "defstruct") ||
        al_equal(hd, "data") ||
        al_equal(hd, "type") ||
        al_equal(hd, "module") ||
        al_equal(hd, "import") ||
        al_equal(hd, "export") ||
        al_equal(hd, "trait") ||
        al_equal(hd, "impl") ||
        al_equal(hd, "newtype") ||
        al_equal(hd, "declare") ||
        al_equal(hd, "extern") ||
        al_equal(hd, "ffi-extern"));
    }
  );
}

/// Generated function names of a struct with fields `fields`: constructor, predicate, accessors and updaters.
[[nodiscard]] AlVal xa_dw_struct_names(auto nm, auto fields, auto acc) {
  if (al_is_null(fields)) {
    return al_cons(al_cat("make-", nm), al_cons(al_cat(nm, "-p"), acc));
  } else {
    const auto f = al_head(fields);
    return xa_dw_struct_names(
      nm,
      al_tail(fields),
      al_cons(al_cat(nm, al_cat("-with-", f)), al_cons(al_cat(nm, al_cat("-", f)), acc))
    );
  }
}

/// Field names of the struct field specs from `i` up to the form's closing parenthesis.
[[nodiscard]] AlVal xa_dw_struct_fields(auto s, auto i, auto n, auto acc) {
  const auto j = xa_dw_skip_ws(s, i, n);
  if ((j >= n) || (al_at(s, j) == int64_t{41})) {
    return al_reverse(acc);
  } else if (al_at(s, j) == int64_t{40}) {
    const auto r = xa_dw_read_sym(s, al_fx_add(j, int64_t{1}), n);
    return xa_dw_struct_fields(
      s,
      xa_dw_skip_datum(s, j, n, int64_t{0}),
      n,
      al_if(al_is_null(r), [&]() { return acc; }, [&]() { return al_cons(al_head(r), acc); })
    );
  } else {
    const auto r = xa_dw_read_sym(s, j, n);
    return xa_dw_struct_fields(
      s,
      xa_dw_skip_datum(s, j, n, int64_t{0}),
      n,
      al_if(al_is_null(r), [&]() { return acc; }, [&]() { return al_cons(al_head(r), acc); })
    );
  }
}

/// Record `(name . off)` for every name in `names`, each qualified by `pfx`.
[[nodiscard]] AlVal xa_dw_add_names(auto names, auto pfx, auto off, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    return xa_dw_add_names(
      al_tail(names),
      pfx,
      off,
      al_cons(al_cons(al_cat(pfx, al_head(names)), off), acc)
    );
  }
}

/// Entries of one list form starting at `j` whose head symbol `hd` ends at `he`: a definition's name, a struct's
/// generated names, or nothing.
[[nodiscard]] AlVal xa_dw_form_entries(auto s, auto n, auto j, auto hd, auto he, auto pfx, auto acc) {
  if (al_truthy(xa_dw_def_head_p(hd))) {
    const auto nm = xa_dw_read_def_name(s, he, n);
    if (al_is_null(nm)) {
      return acc;
    } else {
      return al_cons(al_cons(al_cat(pfx, nm), j), acc);
    }
  } else if (al_equal(hd, "struct") || al_equal(hd, "defstruct")) {
    const auto k = xa_dw_skip_ws(s, he, n);
    const auto nm = xa_dw_read_def_name(s, he, n);
    const auto after = xa_dw_skip_datum(s, k, n, int64_t{0});
    if (al_is_null(nm)) {
      return acc;
    } else {
      return xa_dw_add_names(
        xa_dw_struct_names(nm, xa_dw_struct_fields(s, after, n, nullptr), nullptr),
        pfx,
        j,
        acc
      );
    }
  } else if (al_equal(hd, "data")) {
    const auto k = xa_dw_skip_ws(s, he, n);
    const auto nm = xa_dw_read_def_name(s, he, n);
    if (al_is_null(nm)) {
      return acc;
    } else {
      return xa_dw_add_names(
        al_cons(al_cat(nm, "-p"), xa_dw_data_names(s, xa_dw_skip_datum(s, k, n, int64_t{0}), n, nullptr)),
        pfx,
        j,
        acc
      );
    }
  } else if (al_equal(hd, "impl")) {
    return xa_dw_impl_entries(s, n, he, acc);
  } else {
    return acc;
  }
}

/// Generated function names of the variants of a `data` form from `i` to its closing parenthesis: each variant's
/// constructor and `-p` predicate, and a `<variant>-<field>` accessor per field.
[[nodiscard]] AlVal xa_dw_data_names(auto s, auto i, auto n, auto acc) {
  const auto j = xa_dw_skip_ws(s, i, n);
  if ((j >= n) || (al_at(s, j) == int64_t{41})) {
    return acc;
  } else if (al_at(s, j) == int64_t{40}) {
    const auto r = xa_dw_read_sym(s, al_fx_add(j, int64_t{1}), n);
    return xa_dw_data_names(
      s,
      xa_dw_skip_datum(s, j, n, int64_t{0}),
      n,
      [&]() -> AlVal {
        if (al_is_null(r)) {
          return acc;
        } else {
          return xa_dw_variant_names(
            al_head(r),
            xa_dw_struct_fields(s, al_tail(r), n, nullptr),
            al_cons(al_head(r), al_cons(al_cat(al_head(r), "-p"), acc))
          );
        }
      }()
    );
  } else {
    const auto r = xa_dw_read_sym(s, j, n);
    return xa_dw_data_names(
      s,
      xa_dw_skip_datum(s, j, n, int64_t{0}),
      n,
      al_if(al_is_null(r), [&]() { return acc; }, [&]() { return al_cons(al_head(r), al_cons(al_cat(al_head(r), "-p"), acc)); })
    );
  }
}

/// Accessor names `<variant>-<field>` of a variant's fields.
[[nodiscard]] AlVal xa_dw_variant_names(auto v, auto fields, auto acc) {
  if (al_is_null(fields)) {
    return acc;
  } else {
    return xa_dw_variant_names(
      v,
      al_tail(fields),
      al_cons(al_cat(v, al_cat("-", al_head(fields))), acc)
    );
  }
}

/// Entries of an `(impl (Trait type) (def method ...) ...)` form whose header follows `he`: each method's
/// `__xat_impl_<trait>_<type>_<method>` helper (named by the compiler's own `xa-tr-impl-name`) at its `def`. A
/// structured target type, or any other shape, adds nothing (the unnamed-function fallback lines those helpers).
[[nodiscard]] AlVal xa_dw_impl_entries(auto s, auto n, auto he, auto acc) {
  const auto k = xa_dw_skip_ws(s, he, n);
  if (!((k < n) && (al_at(s, k) == int64_t{40}))) {
    return acc;
  } else {
    const auto tr = xa_dw_read_sym(s, al_fx_add(k, int64_t{1}), n);
    const auto ty = al_if(al_is_null(tr), [&]() { return nullptr; }, [&]() { return xa_dw_read_sym(s, al_tail(tr), n); });
    if (al_is_null(tr) || al_is_null(ty)) {
      return acc;
    } else {
      return xa_dw_impl_methods(
        s,
        xa_dw_skip_datum(s, k, n, int64_t{0}),
        n,
        al_head(tr),
        al_head(ty),
        acc
      );
    }
  }
}

/// Method entries of an impl body from `i` to its closing parenthesis.
[[nodiscard]] AlVal xa_dw_impl_methods(auto s, auto i, auto n, auto tr, auto ty, auto acc) {
  const auto j = xa_dw_skip_ws(s, i, n);
  if ((j >= n) || (al_at(s, j) == int64_t{41})) {
    return acc;
  } else if (al_at(s, j) == int64_t{40}) {
    const auto h = xa_dw_read_sym(s, al_fx_add(j, int64_t{1}), n);
    const auto nm = al_if((al_truthy(h) && al_truthy(xa_dw_def_head_p(al_head(h)))), [&]() { return xa_dw_read_def_name(s, al_tail(h), n); }, [&]() { return nullptr; });
    return xa_dw_impl_methods(
      s,
      xa_dw_skip_datum(s, j, n, int64_t{0}),
      n,
      tr,
      ty,
      al_if(al_is_null(nm), [&]() { return acc; }, [&]() { return al_cons(al_cons(xa_tr_impl_name(tr, ty, nm), j), acc); })
    );
  } else {
    return xa_dw_impl_methods(s, xa_dw_skip_datum(s, j, n, int64_t{0}), n, tr, ty, acc);
  }
}

/// Scan the body forms of `(module m ...)` from `i` to its closing parenthesis, qualifying names with `pfx`.
[[nodiscard]] AlVal xa_dw_scan_module(auto s, auto i, auto n, auto pfx, auto acc) {
  const auto j = xa_dw_skip_ws(s, i, n);
  if ((j >= n) || (al_at(s, j) == int64_t{41})) {
    return acc;
  } else if (al_at(s, j) == int64_t{40}) {
    const auto h = xa_dw_read_sym(s, al_fx_add(j, int64_t{1}), n);
    return xa_dw_scan_module(
      s,
      xa_dw_skip_datum(s, j, n, int64_t{0}),
      n,
      pfx,
      al_if(al_is_null(h), [&]() { return acc; }, [&]() { return xa_dw_form_entries(s, n, j, al_head(h), al_tail(h), pfx, acc); })
    );
  } else {
    return xa_dw_scan_module(s, xa_dw_skip_datum(s, j, n, int64_t{0}), n, pfx, acc);
  }
}

/// Scan the top-level data from `i`: returns `#(entries first-init-offset forms)`, entries being reversed
/// `(name . offset)` pairs, first-init-offset the first top-level datum that is not a declaration (or -1), and
/// forms every top-level datum as reversed `(offset . declaration-p)` pairs.
[[nodiscard]] AlVal xa_dw_scan_top(auto s, auto i, auto n, auto acc, auto init, auto forms) {
  const auto j = xa_dw_skip_ws(s, i, n);
  if (j >= n) {
    return std::vector<AlVal>{acc, init, forms};
  } else {
    const auto e = xa_dw_skip_datum(s, j, n, int64_t{0});
    const auto h = al_if((al_at(s, j) == int64_t{40}), [&]() { return xa_dw_read_sym(s, al_fx_add(j, int64_t{1}), n); }, [&]() { return nullptr; });
    const auto hd = al_if(al_is_null(h), [&]() { return ""; }, [&]() { return al_head(h); });
    const auto decl = xa_dw_decl_head_p(hd);
    const auto init2 = al_if(((init < int64_t{0}) && (!al_truthy(decl))), [&]() { return j; }, [&]() { return init; });
    const auto forms2 = al_cons(al_cons(j, decl), forms);
    if (al_equal(hd, "module")) {
      const auto m = xa_dw_read_sym(s, al_tail(h), n);
      return xa_dw_scan_top(
        s,
        e,
        n,
        al_if(al_is_null(m), [&]() { return acc; }, [&]() { return xa_dw_scan_module(s, al_tail(m), n, al_cat(al_head(m), "/"), acc); }),
        init2,
        forms2
      );
    } else if (al_is_null(h)) {
      return xa_dw_scan_top(s, e, n, acc, init2, forms2);
    } else {
      return xa_dw_scan_top(
        s,
        e,
        n,
        xa_dw_form_entries(s, n, j, hd, al_tail(h), "", acc),
        init2,
        forms2
      );
    }
  }
}

/// One-based line of each ascending byte offset in `offs` (a single forward pass over the newlines of `s`).
[[nodiscard]] AlVal xa_dw_offs_lines(auto s, auto offs, auto pos, auto line, auto acc) {
  if (al_is_null(offs)) {
    return al_reverse(acc);
  } else {
    const auto nl = al_string_find(s, "\n", pos);
    if ((nl >= int64_t{0}) && (nl < al_head(offs))) {
      return xa_dw_offs_lines(s, offs, al_fx_add(nl, int64_t{1}), al_fx_add(line, int64_t{1}), acc);
    } else {
      return xa_dw_offs_lines(s, al_tail(offs), pos, line, al_cons(line, acc));
    }
  }
}

/// Add each name of `names` with the matching line of `lines` to the name -> `(file . line)` map `m`. The last
/// definition of a name wins, as in the compiler, which keeps the later of two same-named definitions.
[[nodiscard]] AlVal xa_dw_lines_map(auto names, auto lines, auto file, auto m) {
  if (al_is_null(names)) {
    return m;
  } else {
    return xa_dw_lines_map(
      al_tail(names),
      al_tail(lines),
      file,
      al_put(m, al_head(names), al_cons(file, al_head(lines)))
    );
  }
}

/// Scan source text `s` of file index `file` into the name -> `(file . line)` map `m`; returns
/// `#(m init-line forms)` where init-line is the line of the first top-level code form (or -1) and forms lists every
/// top-level form as ascending `(line . declaration-p)` pairs.
[[nodiscard]] AlVal xa_dw_scan_source(auto s, auto file, auto m) {
  const auto n = al_len(s);
  const auto start = al_if(((n >= int64_t{2}) && al_string_eq_at(s, int64_t{0}, "#!")), [&]() { return xa_std_tok_comment(s, int64_t{2}, n); }, [&]() { return int64_t{0}; });
  const auto r = xa_dw_scan_top(s, start, n, nullptr, int64_t{-1}, nullptr);
  const auto ents = al_reverse(al_at_c<0>(r));
  const auto fofs = al_reverse(al_at_c<2>(r));
  const auto offs = al_append(xa_dw_ents_offs(ents, nullptr), xa_dw_forms_offs(fofs, nullptr));
  const auto sorted = xa_dwc_dedup(xa_dwc_isort(offs), int64_t{-1}, nullptr);
  const auto lm = xa_dw_off_line_map(
    sorted,
    xa_dw_offs_lines(s, sorted, int64_t{0}, int64_t{1}, nullptr),
    AlMap{}
  );
  return std::vector<AlVal>{
    xa_dw_lines_map(
      xa_dw_ents_names(ents, nullptr),
      xa_dw_ents_lines(ents, lm, nullptr),
      file,
      m
    ),
    al_if((al_at_c<1>(r) < int64_t{0}), [&]() { return int64_t{-1}; }, [&]() { return al_get(lm, al_at_c<1>(r)); }),
    xa_dw_forms_lines(fofs, lm, nullptr),
  };
}

/// Offsets of `(offset . declaration-p)` forms, in order.
[[nodiscard]] AlVal xa_dw_forms_offs(auto fofs, auto acc) {
  if (al_is_null(fofs)) {
    return al_reverse(acc);
  } else {
    return xa_dw_forms_offs(al_tail(fofs), al_cons(al_head(al_head(fofs)), acc));
  }
}

/// `(line . declaration-p)` of each `(offset . declaration-p)` form, in order.
[[nodiscard]] AlVal xa_dw_forms_lines(auto fofs, auto lm, auto acc) {
  if (al_is_null(fofs)) {
    return al_reverse(acc);
  } else {
    return xa_dw_forms_lines(
      al_tail(fofs),
      lm,
      al_cons(al_cons(al_get(lm, al_head(al_head(fofs))), al_tail(al_head(fofs))), acc)
    );
  }
}

/// Offsets of scanner entries, in order.
[[nodiscard]] AlVal xa_dw_ents_offs(auto ents, auto acc) {
  if (al_is_null(ents)) {
    return al_reverse(acc);
  } else {
    return xa_dw_ents_offs(al_tail(ents), al_cons(al_tail(al_head(ents)), acc));
  }
}

/// Names of scanner entries, in order.
[[nodiscard]] AlVal xa_dw_ents_names(auto ents, auto acc) {
  if (al_is_null(ents)) {
    return al_reverse(acc);
  } else {
    return xa_dw_ents_names(al_tail(ents), al_cons(al_head(al_head(ents)), acc));
  }
}

/// Lines of scanner entries, in order, through an offset -> line map.
[[nodiscard]] AlVal xa_dw_ents_lines(auto ents, auto lm, auto acc) {
  if (al_is_null(ents)) {
    return al_reverse(acc);
  } else {
    return xa_dw_ents_lines(al_tail(ents), lm, al_cons(al_get(lm, al_tail(al_head(ents))), acc));
  }
}

/// Map each offset to its line.
[[nodiscard]] AlVal xa_dw_off_line_map(auto offs, auto lines, auto m) {
  if (al_is_null(offs)) {
    return m;
  } else {
    return xa_dw_off_line_map(
      al_tail(offs),
      al_tail(lines),
      al_put(m, al_head(offs), al_head(lines))
    );
  }
}

/// True for a code label that starts a function (not a local block, jump-table landing or `-g` statement label).
[[nodiscard]] AlVal xa_dw_fn_label_p(auto lbl) {
  return (al_is_str(lbl) &&
    (al_len(lbl) > int64_t{0}) &&
    (!(al_at_c<0>(lbl) == int64_t{46})) &&
    (!(al_truthy(xa_dw_prefix_p(lbl, "xjta_")))) &&
    (!(al_truthy(xa_dw_prefix_p(lbl, "xjtb_")))) &&
    (!(al_truthy(xa_dw_prefix_p(lbl, "xjtd_")))) &&
    (!(al_truthy(xa_dw_prefix_p(lbl, "xdbg_")))));
}

/// Address of a label-table value: a number (x86-64) or `(address . code-p)` (AArch64).
[[nodiscard]] AlVal xa_dw_lbl_addr(auto v) {
  if (al_is_pair(v)) {
    return al_head(v);
  } else {
    return v;
  }
}

/// Group the function labels of `lbls` whose address lies in `[lo, hi)` into an address -> labels map.
[[nodiscard]] AlVal xa_dw_code_labels(auto lbls, auto tbl, auto lo, auto hi, auto m) {
  if (al_is_null(lbls)) {
    return m;
  } else {
    const auto l = al_head(lbls);
    const auto a = al_if(al_is_str(l), [&]() { return xa_dw_lbl_addr(al_get(tbl, l)); }, [&]() { return nullptr; });
    if (al_is_int(a) && (a >= lo) && (a < hi) && al_truthy(xa_dw_fn_label_p(l))) {
      return xa_dw_code_labels(al_tail(lbls), tbl, lo, hi, al_put(m, a, al_cons(l, al_get(m, a))));
    } else {
      return xa_dw_code_labels(al_tail(lbls), tbl, lo, hi, m);
    }
  }
}

/// fid -> name map inverting the module function table `funs` (name -> (fid arity ...)).
[[nodiscard]] AlVal xa_dw_fid_names(auto names, auto funs, auto m) {
  if (al_is_null(names)) {
    return m;
  } else {
    const auto rec = xa_sb_get_val(al_head(names), funs);
    return xa_dw_fid_names(
      al_tail(names),
      funs,
      al_if((al_is_pair(rec) && al_is_int(al_head(rec))), [&]() { return al_put(m, al_head(rec), al_head(names)); }, [&]() { return m; })
    );
  }
}

/// `(chunk-prefix . rest)` of a lifted-lambda label: the parallel lowering workers of programs with 64 or more
/// definitions prefix their lambda labels with `_c<k>_` (each numbering its lambdas from 0), else the prefix is "".
[[nodiscard]] AlVal xa_dw_chunk_split(auto l) {
  if (al_truthy(xa_dw_prefix_p(l, "_c")) && (al_len(l) > int64_t{3})) {
    const auto us = al_string_find(l, "_", int64_t{2});
    if ((us > int64_t{2}) && (!(al_is_null(xa_dw_digits(al_sub(l, int64_t{0}, us), int64_t{2}))))) {
      return al_cons(al_sub(l, int64_t{0}, al_fx_add(us, int64_t{1})), al_sub(l, al_fx_add(us, int64_t{1}), al_len(l)));
    } else {
      return al_cons("", l);
    }
  } else {
    return al_cons("", l);
  }
}

/// Lambda key (chunk prefix and index) -> owner fid map (-1 for a top-level lambda) from the `xclo_lam_f<fid>_<idx>` /
/// `xclo_lam_t_<idx>` closure labels of the label table, chunk-prefixed or not.
[[nodiscard]] AlVal xa_dw_lam_owners(auto lbls, auto m) {
  if (al_is_null(lbls)) {
    return m;
  } else {
    const auto l = al_head(lbls);
    const auto cs = al_if(al_is_str(l), [&]() { return xa_dw_chunk_split(l); }, [&]() { return al_cons("", ""); });
    const auto r = al_tail(cs);
    if (al_truthy(xa_dw_prefix_p(r, "xclo_lam_t_"))) {
      const auto idx = xa_dw_digits(r, int64_t{11});
      return xa_dw_lam_owners(
        al_tail(lbls),
        al_if(al_is_null(idx), [&]() { return m; }, [&]() { return al_put(m, xa_dw_lam_key(al_head(cs), idx), int64_t{-1}); })
      );
    } else if (al_truthy(xa_dw_prefix_p(r, "xclo_lam_f"))) {
      const auto us = al_string_find(r, "_", int64_t{10});
      const auto fid = al_if((us < int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_dw_digits(al_sub(r, int64_t{0}, us), int64_t{10}); });
      const auto idx = al_if((us < int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_dw_digits(r, al_fx_add(us, int64_t{1})); });
      return xa_dw_lam_owners(
        al_tail(lbls),
        al_if((al_is_null(fid) || al_is_null(idx)), [&]() { return m; }, [&]() { return al_put(m, xa_dw_lam_key(al_head(cs), idx), fid); })
      );
    } else {
      return xa_dw_lam_owners(al_tail(lbls), m);
    }
  }
}

/// Key of lambda `idx` of the lowering chunk with label prefix `pfx`.
[[nodiscard]] AlVal xa_dw_lam_key(auto pfx, auto idx) {
  return al_cat(pfx, al_str(idx));
}

/// Source name of a user-code label (`xfn_<fid>`, `[_c<k>_]xfn_lam_<idx>`, the top-level init, `xfn:<name>`), or nil
/// for any other label. Lifted lambdas are named `<owner>.lambda<idx>`, like a compiler-generated part of their owner.
[[nodiscard]] AlVal xa_dw_user_name(auto lbl, auto fidn, auto lamo) {
  if (al_equal(lbl, "xfn___air_top_init")) {
    return "__air_top_init";
  } else if (al_truthy(xa_dw_prefix_p(al_tail(xa_dw_chunk_split(lbl)), "xfn_lam_"))) {
    const auto cs = xa_dw_chunk_split(lbl);
    const auto idx = xa_dw_digits(al_tail(cs), int64_t{8});
    const auto ofid = al_if(al_is_null(idx), [&]() { return nullptr; }, [&]() { return al_get(lamo, xa_dw_lam_key(al_head(cs), idx)); });
    const auto owner = [&]() -> AlVal {
      if (al_is_null(ofid)) {
        return nullptr;
      } else if (ofid < int64_t{0}) {
        return "toplevel";
      } else {
        return al_get(fidn, ofid);
      }
    }();
    if (al_is_null(idx)) {
      return nullptr;
    } else {
      return al_cat(al_if(al_is_null(owner), [&]() { return "lambda"; }, [&]() { return owner; }), al_cat(".lambda", al_str(idx)));
    }
  } else if (al_truthy(xa_dw_prefix_p(lbl, "xfn_"))) {
    const auto fid = xa_dw_digits(lbl, int64_t{4});
    if (al_is_null(fid)) {
      return nullptr;
    } else {
      return al_get(fidn, fid);
    }
  } else if (al_truthy(xa_dw_prefix_p(lbl, "xfn:"))) {
    return al_sub(lbl, int64_t{4}, al_len(lbl));
  } else {
    return nullptr;
  }
}

/// `name` without the `.lambda<digits>` suffix `xa-dw-user-name` gives a lifted lambda: only the last `.lambda` (index
/// `best` once the scan from `i` ends, -1 when none) is cut, and only when digits alone follow it.
[[nodiscard]] AlVal xa_dw_strip_lam(auto name, auto i, auto best) {
  const auto d = al_string_find(name, ".lambda", i);
  if (d < int64_t{0}) {
    if ((best > int64_t{0}) && al_truthy(xa_dw_digits(name, al_fx_add(best, int64_t{7})))) {
      return al_sub(name, int64_t{0}, best);
    } else {
      return name;
    }
  } else {
    return xa_dw_strip_lam(name, al_fx_add(d, int64_t{1}), d);
  }
}

/// Strip IPA fixnum/PTW twin suffixes (`__fx`, `__fx_<digits>`, `__pwf`) from `name`, leaving other names unchanged.
[[nodiscard]] AlVal xa_dw_strip_twin(auto name) {
  const auto n = al_len(name);
  const auto fx = al_string_find(name, "__fx", int64_t{0});
  if ((fx > int64_t{0}) &&
    ((al_fx_add(fx, int64_t{4}) == n) ||
      ((al_fx_add(fx, int64_t{5}) < n) &&
        (al_at(name, al_fx_add(fx, int64_t{4})) == int64_t{95}) &&
        al_truthy(xa_dw_digits(name, al_fx_add(fx, int64_t{5})))))) {
    return al_sub(name, int64_t{0}, fx);
  } else if ((n > int64_t{5}) && al_string_eq_at(name, al_fx_sub(n, int64_t{5}), "__pwf")) {
    return al_sub(name, int64_t{0}, al_fx_sub(n, int64_t{5}));
  } else {
    return name;
  }
}

/// Source owner of a user name for line lookup: a lifted lambda's owner (`xa-dw-strip-lam`), then for a trait
/// specialization (`<fn>__xat_<type>`, `<fn>__xat__chk`) or IPA twin (`__fx`, `__pwf`) its base function.
[[nodiscard]] AlVal xa_dw_line_key(auto name) {
  const auto base = xa_dw_strip_twin(xa_dw_strip_lam(name, int64_t{0}, int64_t{-1}));
  const auto x = al_string_find(base, "__xat_", int64_t{0});
  if (x > int64_t{0}) {
    return al_sub(base, int64_t{0}, x);
  } else {
    return base;
  }
}

/// CFI seed kind of a function whose labels are `lbls`: 2 for the process entry `_start` and the `--acr` green-stack
/// entry trampolines (no return address), 1 for the trampoline continuation labels entered inside an established rbp
/// frame, else 0.
[[nodiscard]] AlVal xa_dw_seed_kind(auto lbls) {
  if (al_is_null(lbls)) {
    return int64_t{0};
  } else if (al_equal(al_head(lbls), "_start") ||
    al_equal(al_head(lbls), "rt_acr_ctx_trampoline") ||
    al_equal(al_head(lbls), "rt_acr_a64_ctx_trampoline")) {
    return int64_t{2};
  } else if (al_equal(al_head(lbls), "rt_tail_guard_ret") || al_equal(al_head(lbls), "rt_try_catch")) {
    return int64_t{1};
  } else {
    return xa_dw_seed_kind(al_tail(lbls));
  }
}

/// Preferred display label among aliases: a user-code label first, else the shortest (then alphabetically first).
[[nodiscard]] AlVal xa_dw_primary_label(auto lbls, auto best) {
  if (al_is_null(lbls)) {
    return best;
  } else if (al_is_null(best)) {
    return xa_dw_primary_label(al_tail(lbls), al_head(lbls));
  } else if (al_truthy(xa_dw_prefix_p(al_head(lbls), "xfn")) &&
    (!(al_truthy(xa_dw_prefix_p(best, "xfn"))))) {
    return xa_dw_primary_label(al_tail(lbls), al_head(lbls));
  } else if (al_truthy(xa_dw_prefix_p(best, "xfn")) &&
    (!(al_truthy(xa_dw_prefix_p(al_head(lbls), "xfn"))))) {
    return xa_dw_primary_label(al_tail(lbls), best);
  } else if (al_len(al_head(lbls)) < al_len(best)) {
    return xa_dw_primary_label(al_tail(lbls), al_head(lbls));
  } else if ((al_len(al_head(lbls)) == al_len(best)) &&
    al_truthy(xa_dw_str_less_p(al_head(lbls), best, int64_t{0}))) {
    return xa_dw_primary_label(al_tail(lbls), al_head(lbls));
  } else {
    return xa_dw_primary_label(al_tail(lbls), best);
  }
}

/// Byte-wise lexicographic order of two strings of equal length from index `i`.
[[nodiscard]] AlVal xa_dw_str_less_p(auto a, auto b, auto i) {
  if (i >= al_len(a)) {
    return nullptr;
  } else if (al_at(a, i) < al_at(b, i)) {
    return true;
  } else if (al_at(a, i) > al_at(b, i)) {
    return nullptr;
  } else {
    return xa_dw_str_less_p(a, b, al_fx_add(i, int64_t{1}));
  }
}

/// First `(file . line)` of the runtime map `m` for any of the labels `lbls`, else `(pseudo . 1)`.
[[nodiscard]] AlVal xa_dw_rt_line(auto lbls, auto m, auto pseudo) {
  if (al_is_null(lbls)) {
    return al_cons(pseudo, int64_t{1});
  } else if (al_has(m, al_head(lbls))) {
    return al_get(m, al_head(lbls));
  } else {
    return xa_dw_rt_line(al_tail(lbls), m, pseudo);
  }
}

/// Build the function records from ascending start addresses `starts` (the last ends at `hi`). `ctx` is
/// `#(addr->labels fid->name lambda->owner name->(file . line) init-line rt-name->(file . line) rt-pseudo-file)`;
/// user records take file indices of the program's sources, runtime records those of the runtime CU.
[[nodiscard]] AlVal xa_dw_fn_records(auto starts, auto hi, auto ctx, auto acc) {
  if (al_is_null(starts)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(starts);
    const auto end = al_if(al_is_null(al_tail(starts)), [&]() { return hi; }, [&]() { return al_head(al_tail(starts)); });
    const auto lbls = al_get(al_at_c<0>(ctx), a);
    const auto prim = xa_dw_primary_label(lbls, nullptr);
    const auto uname = xa_dw_user_name(prim, al_at_c<1>(ctx), al_at_c<2>(ctx));
    const auto top_p = al_equal(prim, "xfn___air_top_init");
    const auto kf = [&]() -> AlVal {
      if (al_is_null(uname)) {
        return al_cons(nullptr, xa_dw_rt_line(lbls, al_at_c<5>(ctx), al_at_c<6>(ctx)));
      } else if (al_truthy(top_p)) {
        return al_cons(true, al_if((al_at_c<4>(ctx) < int64_t{0}), [&]() { return nullptr; }, [&]() { return al_cons(int64_t{1}, al_at_c<4>(ctx)); }));
      } else {
        return xa_dw_user_fl(uname, ctx);
      }
    }();
    const auto fl = al_tail(kf);
    return xa_dw_fn_records(
      al_tail(starts),
      hi,
      ctx,
      al_cons(std::vector<AlVal>{
        a,
        end,
        al_if(al_is_null(uname), [&]() { return prim; }, [&]() { return uname; }),
        al_head(kf),
        al_if(al_is_null(fl), [&]() { return int64_t{0}; }, [&]() { return al_head(fl); }),
        al_if(al_is_null(fl), [&]() { return int64_t{0}; }, [&]() { return al_tail(fl); }),
        xa_dw_seed_kind(lbls),
        lbls,
      }, acc)
    );
  }
}

/// `(kind . (file . line))` of the user-code function `uname`: its definition in the program sources (kind t), else
/// its embedded standard library definition (`pvec-push`, `get-or`, `xa-std-*`, ...) in the runtime sources (kind
/// `rt`: the runtime CU lines it, still under its source name), else kind t without a line for `xa-dw-fill-lines`.
/// The exact name goes first, so a real function named like a lifted lambda (`f.lambda0`) keeps its own definition.
[[nodiscard]] AlVal xa_dw_user_fl(auto uname, auto ctx) {
  const auto key = xa_dw_line_key(uname);
  const auto ufl = xa_dw_get2(al_at_c<3>(ctx), uname, key);
  const auto sfl = al_if(al_is_null(ufl), [&]() { return xa_dw_get2(al_at_c<5>(ctx), uname, key); }, [&]() { return nullptr; });
  if (al_is_null(sfl)) {
    return al_cons(true, ufl);
  } else {
    return al_cons(al_sym("rt"), sfl);
  }
}

/// Value of key `a` in map `m`, else of key `b` (nil when neither is present).
[[nodiscard]] AlVal xa_dw_get2(auto m, auto a, auto b) {
  const auto v = al_get(m, a);
  if (al_is_null(v)) {
    return al_get(m, b);
  } else {
    return v;
  }
}

/// Function id of a record's `xfn_<fid>` label, or -1.
[[nodiscard]] AlVal xa_dw_rec_fid(auto lbls) {
  if (al_is_null(lbls)) {
    return int64_t{-1};
  } else if (al_truthy(xa_dw_prefix_p(al_head(lbls), "xfn_")) &&
    al_truthy(xa_dw_digits(al_head(lbls), int64_t{4}))) {
    return xa_dw_digits(al_head(lbls), int64_t{4});
  } else {
    return xa_dw_rec_fid(al_tail(lbls));
  }
}

/// fid -> `(file . line)` of the user records with a line.
[[nodiscard]] AlVal xa_dw_known_fids(auto fs, auto m) {
  if (al_is_null(fs)) {
    return m;
  } else {
    const auto f = al_head(fs);
    const auto fid = xa_dw_rec_fid(al_at_c<7>(f));
    return xa_dw_known_fids(
      al_tail(fs),
      al_if((al_eq(al_at_c<3>(f), true) && (al_at_c<5>(f) > int64_t{0}) && (fid >= int64_t{0})), [&]() { return al_put(m, fid, al_cons(al_at_c<4>(f), al_at_c<5>(f))); }, [&]() { return m; })
    );
  }
}

/// Largest key of ascending `ks` below `u` (-1 when none).
[[nodiscard]] AlVal xa_dw_below(auto ks, auto u, auto best) {
  if (al_is_null(ks) || (al_head(ks) >= u)) {
    return best;
  } else {
    return xa_dw_below(al_tail(ks), u, al_head(ks));
  }
}

/// Smallest key of ascending `ks` above `u` (-1 when none).
[[nodiscard]] AlVal xa_dw_above(auto ks, auto u) {
  if (al_is_null(ks)) {
    return int64_t{-1};
  } else if (al_head(ks) > u) {
    return al_head(ks);
  } else {
    return xa_dw_above(al_tail(ks), u);
  }
}

/// Line of the first non-declaration form strictly between lines `lo` and `hi`, or 0.
[[nodiscard]] AlVal xa_dw_form_between(auto forms, auto lo, auto hi) {
  if (al_is_null(forms)) {
    return int64_t{0};
  } else if ((al_head(al_head(forms)) > lo) &&
    (al_head(al_head(forms)) < hi) &&
    (!al_truthy(al_tail(al_head(forms))))) {
    return al_head(al_head(forms));
  } else {
    return xa_dw_form_between(al_tail(forms), lo, hi);
  }
}

/// `(file . line)` for the unnamed user function with id `u`, from the known fid map `km`, its ascending keys `ks`
/// and the file -> forms map `fm`; 1073741823 (past any source line) stands for "no upper neighbor in this file".
[[nodiscard]] AlVal xa_dw_fallback_line(auto u, auto km, auto ks, auto fm) {
  const auto lo = xa_dw_below(ks, u, int64_t{-1});
  const auto hi = xa_dw_above(ks, u);
  const auto lof = al_if((lo < int64_t{0}), [&]() { return nullptr; }, [&]() { return al_get(km, lo); });
  const auto hif = al_if((hi < int64_t{0}), [&]() { return nullptr; }, [&]() { return al_get(km, hi); });
  const auto file = [&]() -> AlVal {
    if (al_truthy(lof)) {
      return al_head(lof);
    } else if (al_truthy(hif)) {
      return al_head(hif);
    } else {
      return int64_t{1};
    }
  }();
  const auto lol = al_if((al_truthy(lof) && (al_head(lof) == file)), [&]() { return al_tail(lof); }, [&]() { return int64_t{0}; });
  const auto hil = al_if((al_truthy(hif) && (al_head(hif) == file)), [&]() { return al_tail(hif); }, [&]() { return int64_t{1073741823}; });
  const auto between = xa_dw_form_between(al_get(fm, file), lol, hil);
  return al_cons(file, [&]() -> AlVal {
    if (between > int64_t{0}) {
      return between;
    } else if (lol > int64_t{0}) {
      return lol;
    } else if (hil < int64_t{1073741823}) {
      return hil;
    } else {
      const auto fs = al_get(fm, file);
      if (al_is_null(fs)) {
        return int64_t{1};
      } else {
        return al_head(al_head(fs));
      }
    }
  }());
}

/// Copy of record `f` with file and line.
[[nodiscard]] AlVal xa_dw_with_line(auto f, auto fl) {
  return std::vector<AlVal>{
    al_at_c<0>(f),
    al_at_c<1>(f),
    al_at_c<2>(f),
    al_at_c<3>(f),
    al_head(fl),
    al_tail(fl),
    al_at_c<6>(f),
    al_at_c<7>(f),
  };
}

/// Fill the lines of unnamed user records with an id (first pass) or a lambda owner (second pass, `nm` maps
/// names to `(file . line)`).
[[nodiscard]] AlVal xa_dw_fill_pass(auto fs, auto km, auto ks, auto fm, auto nm, auto acc) {
  if (al_is_null(fs)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(fs);
    const auto fid = xa_dw_rec_fid(al_at_c<7>(f));
    const auto owner = al_if(al_is_null(nm), [&]() { return nullptr; }, [&]() { return al_get(nm, xa_dw_line_key(al_at_c<2>(f))); });
    return xa_dw_fill_pass(
      al_tail(fs),
      km,
      ks,
      fm,
      nm,
      al_cons([&]() -> AlVal {
        if ((!al_truthy(al_at_c<3>(f))) || (al_at_c<5>(f) > int64_t{0})) {
          return f;
        } else if (al_is_null(nm) && (fid >= int64_t{0})) {
          return xa_dw_with_line(f, xa_dw_fallback_line(fid, km, ks, fm));
        } else if (al_is_null(nm)) {
          return f;
        } else if (al_truthy(owner)) {
          return xa_dw_with_line(f, owner);
        } else {
          return xa_dw_with_line(
            f,
            al_cons(int64_t{1}, [&]() -> AlVal {
              const auto fs1 = al_get(fm, int64_t{1});
              if (al_is_null(fs1)) {
                return int64_t{1};
              } else {
                return al_head(al_head(fs1));
              }
            }())
          );
        }
      }(), acc)
    );
  }
}

/// name -> `(file . line)` of the lined user records.
[[nodiscard]] AlVal xa_dw_name_lines(auto fs, auto m) {
  if (al_is_null(fs)) {
    return m;
  } else {
    return xa_dw_name_lines(
      al_tail(fs),
      al_if((al_eq(al_at_c<3>(al_head(fs)), true) && (al_at_c<5>(al_head(fs)) > int64_t{0})), [&]() { return al_put(m, al_at_c<2>(al_head(fs)), al_cons(al_at_c<4>(al_head(fs)), al_at_c<5>(al_head(fs)))); }, [&]() { return m; })
    );
  }
}

/// Records with a line for every user function (see the section comment).
[[nodiscard]] AlVal xa_dw_fill_lines(auto fs, auto fm) {
  const auto km = xa_dw_known_fids(fs, AlMap{});
  const auto ks = xa_dwc_isort(al_map_keys(km));
  const auto p1 = xa_dw_fill_pass(fs, km, ks, fm, nullptr, nullptr);
  return xa_dw_fill_pass(p1, km, ks, fm, xa_dw_name_lines(p1, AlMap{}), nullptr);
}

/// Scan every readable program source of `paths` (file indices from 1) into one name -> `(file . line)` map;
/// returns `#(map init-line forms)` with the init line of the first (main) source and a file -> forms map. The
/// main source is scanned last, so its definitions win over same-named ones of the files it imports.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xa_dw_scan_sources(auto paths) {
  const auto r = xa_dw_scan_files(al_tail(paths), int64_t{2}, AlMap{}, int64_t{-1}, AlMap{});
  const auto m = xa_dw_scan_files(
    al_if(al_is_null(paths), [&]() { return nullptr; }, [&]() { return al_list(al_head(paths)); }),
    int64_t{1},
    al_at_c<0>(r),
    int64_t{-1},
    al_at_c<2>(r)
  );
  return m;
}

/// Scan `paths` with file indices from `file` into the map `m` and the file -> forms map `fm`; `init` is the init
/// line found for file 1. Returns `#(map init-line forms)`.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xa_dw_scan_files(auto paths, auto file, auto m, auto init, auto fm) {
  if (al_is_null(paths)) {
    return std::vector<AlVal>{m, init, fm};
  } else {
    const auto r = al_try([=]() -> AlVal {
      return al_read_file(al_head(paths));
    });
    const auto txt = al_if((al_eq(al_at_c<0>(r), al_sym("ok")) && al_is_str(al_at_c<1>(r))), [&]() { return al_at_c<1>(r); }, [&]() { return nullptr; });
    const auto sr = al_if(al_is_null(txt), [&]() { return nullptr; }, [&]() { return xa_dw_scan_source(txt, file, m); });
    return xa_dw_scan_files(
      al_tail(paths),
      al_fx_add(file, int64_t{1}),
      al_if(al_is_null(sr), [&]() { return m; }, [&]() { return al_at_c<0>(sr); }),
      al_if((al_truthy(sr) && (file == int64_t{1})), [&]() { return al_at_c<1>(sr); }, [&]() { return init; }),
      al_if(al_is_null(sr), [&]() { return fm; }, [&]() { return al_put(fm, file, al_at_c<2>(sr)); })
    );
  }
}

/// Earliest of two `string-find` results (-1 = absent).
[[nodiscard]] AlVal xa_dw_min_pos(auto a, auto b) {
  if (a < int64_t{0}) {
    return b;
  } else if (b < int64_t{0}) {
    return a;
  } else if (a < b) {
    return a;
  } else {
    return b;
  }
}

/// Record every runtime definition site of runtime source `s` from byte `i` as `(name . offset)` entries: Alien-S
/// v2 routines (`routine "NAME"`, built literally or with `(list 'routine "NAME" ...)`), target-matching ASM labels
/// (`(label "NAME"` on x86-64; indented `(list 'lbl "NAME"` and `(cons '(lbl "NAME"` on AArch64), Typed Alien-S
/// definitions (`(def rt_NAME`) and embedded standard library functions (`(defun NAME` / `(defun-local NAME`).
[[nodiscard]] AlVal xa_dw_rt_entries(auto s, auto i, auto n, auto a64, auto acc) {
  const auto r = al_string_find(s, "routine \"", i);
  const auto l = (al_truthy(a64) ? int64_t{-1} : al_string_find(s, "(label \"", i));
  const auto a = (al_truthy(a64) ? al_string_find(s, "\n    (list 'lbl \"", i) : int64_t{-1});
  const auto c = (al_truthy(a64) ? al_string_find(s, "(cons '(lbl \"", i) : int64_t{-1});
  const auto d = al_string_find(s, "(def rt_", i);
  const auto u = al_string_find(s, "(defun ", i);
  const auto k = al_string_find(s, "(defun-local ", i);
  const auto j = xa_dw_min_pos(
    xa_dw_min_pos(xa_dw_min_pos(r, l), xa_dw_min_pos(a, c)),
    xa_dw_min_pos(d, xa_dw_min_pos(u, k))
  );
  if (j < int64_t{0}) {
    return al_reverse(acc);
  } else if ((j == d) || (j == u) || (j == k)) {
    const auto b = al_fx_add(j, [&]() -> AlVal {
      if (j == d) {
        return int64_t{5};
      } else if (j == u) {
        return int64_t{7};
      } else {
        return int64_t{13};
      }
    }());
    const auto e = al_if((b < n), [&]() { return xa_std_scan_atom(s, al_fx_add(b, int64_t{1}), n); }, [&]() { return b; });
    return xa_dw_rt_entries(
      s,
      e,
      n,
      a64,
      al_if(((b >= n) || al_truthy(xa_std_is_delim(al_at(s, b)))), [&]() { return acc; }, [&]() { return al_cons(al_cons(al_sub(s, b, e), j), acc); })
    );
  } else {
    const auto q = al_fx_add(al_string_find(s, "\"", j), int64_t{1});
    const auto e = al_string_find(s, "\"", q);
    const auto off = al_if((j == a), [&]() { return al_fx_add(j, int64_t{1}); }, [&]() { return j; });
    if (e < int64_t{0}) {
      return al_reverse(acc);
    } else {
      return xa_dw_rt_entries(
        s,
        al_fx_add(e, int64_t{1}),
        n,
        a64,
        al_cons(al_cons(al_sub(s, q, e), off), acc)
      );
    }
  }
}

/// Scan runtime source `s` of file index `file` into the name -> `(file . line)` map `m` for target `a64`
/// (a later definition of a name replaces an earlier one, as `xa-dw-lines-map` adds them).
[[nodiscard]] AlVal xa_dw_scan_rt_source(auto s, auto file, auto m, auto a64) {
  const auto ents = xa_dw_rt_entries(s, int64_t{0}, al_len(s), a64, nullptr);
  const auto offs = xa_dw_ents_offs(ents, nullptr);
  const auto lm = xa_dw_off_line_map(
    offs,
    xa_dw_offs_lines(s, offs, int64_t{0}, int64_t{1}, nullptr),
    AlMap{}
  );
  return xa_dw_lines_map(
    xa_dw_ents_names(ents, nullptr),
    xa_dw_ents_lines(ents, lm, nullptr),
    file,
    m
  );
}

/// Scan every readable runtime source of `paths` (file indices from 1) into one name -> `(file . line)` map for `a64`.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xa_dw_scan_rt_sources(auto paths, auto file, auto m, auto a64) {
  if (al_is_null(paths)) {
    return m;
  } else {
    const auto r = al_try([=]() -> AlVal {
      return al_read_file(al_head(paths));
    });
    const auto txt = al_if((al_eq(al_at_c<0>(r), al_sym("ok")) && al_is_str(al_at_c<1>(r))), [&]() { return al_at_c<1>(r); }, [&]() { return nullptr; });
    return xa_dw_scan_rt_sources(
      al_tail(paths),
      al_fx_add(file, int64_t{1}),
      al_if(al_is_null(txt), [&]() { return m; }, [&]() { return xa_dw_scan_rt_source(txt, file, m, a64); }),
      a64
    );
  }
}

/// Lexically normalized form of absolute path `p` (other paths unchanged): empty and `.` segments dropped, each `..`
/// removing the segment before it (never above the root), no trailing slash ("/" for the root itself).
[[nodiscard]] AlVal xa_dw_norm_path(auto p) {
  if (!(al_is_str(p) && (al_len(p) > int64_t{0}) && (al_at_c<0>(p) == int64_t{47}))) {
    return p;
  } else {
    const auto segs = xa_dw_norm_segs(p, int64_t{1}, al_len(p), nullptr);
    if (al_is_null(segs)) {
      return "/";
    } else {
      return xa_dw_join(xa_dw_norm_join(al_reverse(segs), nullptr));
    }
  }
}

/// Push the segments of `p[i..n)` onto the reversed stack `acc`, applying the `.`, empty and `..` rules.
[[nodiscard]] AlVal xa_dw_norm_segs(auto p, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto j = al_string_find(p, "/", i);
    const auto e = al_if((j < int64_t{0}), [&]() { return n; }, [&]() { return j; });
    const auto seg = al_sub(p, i, e);
    return xa_dw_norm_segs(
      p,
      al_fx_add(e, int64_t{1}),
      n,
      [&]() -> AlVal {
        if ((al_len(seg) == int64_t{0}) || al_equal(seg, ".")) {
          return acc;
        } else if (al_equal(seg, "..")) {
          if (al_is_null(acc)) {
            return acc;
          } else {
            return al_tail(acc);
          }
        } else {
          return al_cons(seg, acc);
        }
      }()
    );
  }
}

/// `("/" a "/" b ...)` from the segments `(a b ...)`.
[[nodiscard]] AlVal xa_dw_norm_join(auto segs, auto acc) {
  if (al_is_null(segs)) {
    return al_reverse(acc);
  } else {
    return xa_dw_norm_join(al_tail(segs), al_cons(al_head(segs), al_cons("/", acc)));
  }
}

/// `xa-dw-norm-path` over a list of paths.
[[nodiscard]] AlVal xa_dw_norm_all(auto ps, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    return xa_dw_norm_all(al_tail(ps), al_cons(xa_dw_norm_path(al_head(ps)), acc));
  }
}

/// The prefix maps with each old prefix made absolute against the compilation directory `cdir` and normalized.
[[nodiscard]] AlVal xa_dw_resolve_maps(auto maps, auto cdir, auto acc) {
  if (al_is_null(maps)) {
    return al_reverse(acc);
  } else {
    const auto old = al_head(al_head(maps));
    const auto abs = al_if(((al_len(old) > int64_t{0}) && (al_at_c<0>(old) == int64_t{47})), [&]() { return old; }, [&]() { return al_cat(cdir, al_cat("/", old)); });
    return xa_dw_resolve_maps(
      al_tail(maps),
      cdir,
      al_cons(al_cons(xa_dw_norm_path(abs), al_tail(al_head(maps))), acc)
    );
  }
}

/// The first `(old . new)` of `maps` whose old is `p` itself or a directory prefix of it, or nil.
[[nodiscard]] AlVal xa_dw_map_find(auto maps, auto p) {
  if (al_is_null(maps)) {
    return nullptr;
  } else if (al_truthy(xa_dw_dir_prefix_p(p, al_head(al_head(maps))))) {
    return al_head(maps);
  } else {
    return xa_dw_map_find(al_tail(maps), p);
  }
}

/// True when the non-empty `old` equals `p` or is a prefix of it ending at a `/` boundary.
[[nodiscard]] AlVal xa_dw_dir_prefix_p(auto p, auto old) {
  const auto n = al_len(old);
  return al_and(
    (n > int64_t{0}),
    [&]() -> AlVal {
      return al_and(
        xa_dw_prefix_p(p, old),
        [&]() -> AlVal {
          return ((n == al_len(p)) ||
            (al_at(old, al_fx_sub(n, int64_t{1})) == int64_t{47}) ||
            (al_at(p, n) == int64_t{47}));
        }
      );
    }
  );
}

/// `p` with the prefix of its first matching map replaced, else `p`. The remainder keeps exactly one `/` between
/// the new prefix and the rest of the path (the old prefix may be the root, the new one may end in `/`).
[[nodiscard]] AlVal xa_dw_map_path(auto maps, auto p) {
  const auto m = xa_dw_map_find(maps, p);
  if (al_is_null(m)) {
    return p;
  } else {
    const auto rest0 = al_sub(p, al_len(al_head(m)), al_len(p));
    const auto rest = al_if(((al_len(rest0) > int64_t{0}) && (!(al_at_c<0>(rest0) == int64_t{47}))), [&]() { return al_cat("/", rest0); }, [&]() { return rest0; });
    const auto nw = al_tail(m);
    const auto nn = al_len(nw);
    const auto nw2 = [&]() -> AlVal {
      if ((nn > int64_t{0}) &&
        (al_at(nw, al_fx_sub(nn, int64_t{1})) == int64_t{47}) &&
        (al_len(rest) > int64_t{0})) {
        return al_sub(nw, int64_t{0}, al_fx_sub(nn, int64_t{1}));
      } else {
        return nw;
      }
    }();
    return al_cat(nw2, rest);
  }
}

/// `xa-dw-map-path` over a list of paths.
[[nodiscard]] AlVal xa_dw_map_all(auto maps, auto ps, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    return xa_dw_map_all(maps, al_tail(ps), al_cons(xa_dw_map_path(maps, al_head(ps)), acc));
  }
}

/// Paths relative to `root` (each `root/...` loses that prefix; others stay as they are).
[[nodiscard]] AlVal xa_dw_rel_all(auto root, auto ps, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    const auto r = al_if(al_is_str(root), [&]() { return al_cat(root, "/"); }, [&]() { return nullptr; });
    return xa_dw_rel_all(
      root,
      al_tail(ps),
      al_cons(al_if((al_truthy(r) && al_truthy(xa_dw_prefix_p(p, r))), [&]() { return al_sub(p, al_len(r), al_len(p)); }, [&]() { return p; }), acc)
    );
  }
}

/// Displayed names of the `-g` source description `(comp-dir programs runtimes maps runtime-root)`:
/// `#(comp-dir programs runtime-comp-dir runtimes)`, normalized and mapped (relative map prefixes resolved against
/// comp-dir). The runtime compilation directory is the mapped checkout root when a map covers it, else "." (runtime
/// file names are then `src/...` relative to wherever the debugger runs).
[[nodiscard]] AlVal xa_dw_display(auto dbg) {
  const auto cdir = xa_dw_norm_path(al_nth(int64_t{0}, dbg));
  const auto maps = xa_dw_resolve_maps(
    al_nth(int64_t{3}, dbg),
    al_if(al_is_str(cdir), [&]() { return cdir; }, [&]() { return "/"; }),
    nullptr
  );
  const auto root = al_if(al_is_str(al_nth(int64_t{4}, dbg)), [&]() { return xa_dw_norm_path(al_nth(int64_t{4}, dbg)); }, [&]() { return nullptr; });
  return std::vector<AlVal>{
    xa_dw_map_path(maps, cdir),
    xa_dw_map_all(maps, xa_dw_norm_all(al_nth(int64_t{1}, dbg), nullptr), nullptr),
    al_if((al_is_str(root) && al_truthy(xa_dw_map_find(maps, root))), [&]() { return xa_dw_map_path(maps, root); }, [&]() { return "."; }),
    xa_dw_rel_all(al_nth(int64_t{4}, dbg), al_nth(int64_t{2}, dbg), nullptr),
  };
}

/// Producer string of the compile units.
[[nodiscard]] AlVal xa_dw_producer() {
  return "Alien compiler (alien -g, DWARF 4 statement lines)";
}

/// DWARF language code of the CUs: the start of the user range (0x8000), so consumers treat the source as an
/// unknown language instead of applying C or assembler conventions.
[[nodiscard]] AlVal xa_dw_lang() {
  return int64_t{32768};
}

/// Initialize a deduplicated `.debug_str` builder `#(str->off chunks-rev next-off)` with the empty string at 0.
[[nodiscard]] AlVal xa_dw_strtab_new() {
  return std::vector<AlVal>{
    al_put(AlMap{}, "", int64_t{0}),
    al_list(xa_dw_u8(int64_t{0})),
    int64_t{1},
  };
}

/// Intern string `s` in `.debug_str` builder `st`, returning `(offset . new-st)`.
[[nodiscard]] AlVal xa_dw_strtab_add(auto s, auto st) {
  const auto m = al_at_c<0>(st);
  const auto hit = al_get(m, s);
  if (al_is_int(hit)) {
    return al_cons(hit, st);
  } else {
    const auto off = al_at_c<2>(st);
    return al_cons(off, std::vector<AlVal>{
      al_put(m, s, off),
      al_cons(xa_dw_cstr(s), al_at_c<1>(st)),
      al_fx_add(off, al_fx_add(al_len(s), int64_t{1})),
    });
  }
}

/// Finalize `.debug_str` builder `st` into one byte string.
[[nodiscard]] AlVal xa_dw_strtab_bytes(auto st) {
  return xa_dw_join(al_reverse(al_at_c<1>(st)));
}

/// Module prefix up to and including the last `/` in `s`, or `""` when unqualified.
[[nodiscard]] AlVal xa_dw_mod_pfx(auto s, auto i, auto last) {
  if (i >= al_len(s)) {
    if (last < int64_t{0}) {
      return "";
    } else {
      return al_sub(s, int64_t{0}, al_fx_add(last, int64_t{1}));
    }
  } else {
    return xa_dw_mod_pfx(
      s,
      al_fx_add(i, int64_t{1}),
      al_if((al_at(s, i) == int64_t{47}), [&]() { return i; }, [&]() { return last; })
    );
  }
}

/// Resolve non-generic `(type Name Target)` alias chains up to `depth` steps (cycle-safe), honoring module prefix `pfx`.
[[nodiscard]] AlVal xa_dw_resolve_alias(auto nm, auto aliases, auto pfx, auto depth) {
  if ((depth <= int64_t{0}) || al_is_null(aliases)) {
    return nm;
  } else {
    const auto q = ((al_len(pfx) > int64_t{0}) && (al_string_find(nm, "/", int64_t{0}) < int64_t{0}));
    const auto hit = al_if(al_truthy(q), [&]() { return al_get(aliases, al_cat(pfx, nm)); }, [&]() { return nullptr; });
    const auto tgt = al_if(al_is_str(hit), [&]() { return hit; }, [&]() { return al_get(aliases, nm); });
    if ((!al_is_str(tgt)) || al_equal(tgt, nm)) {
      return nm;
    } else {
      const auto npfx = al_if((al_string_find(nm, "/", int64_t{0}) >= int64_t{0}), [&]() { return xa_dw_mod_pfx(nm, int64_t{0}, int64_t{-1}); }, [&]() { return pfx; });
      return xa_dw_resolve_alias(tgt, aliases, npfx, al_fx_sub(depth, int64_t{1}));
    }
  }
}

/// Map a declared struct field type name (resolving `(type ...)` aliases) to a raw-unbox key (`"i64"`, `"f64"`, `"val"`).
[[nodiscard]] AlVal xa_dw_field_ty(auto tname, auto aliases, auto pfx) {
  const auto s = xa_dw_resolve_alias(al_string_downcase(tname), aliases, pfx, int64_t{16});
  if (al_equal(s, "i64") || al_equal(s, "fixnum")) {
    return "i64";
  } else if (al_equal(s, "f64") || al_equal(s, "float")) {
    return "f64";
  } else {
    return "val";
  }
}

/// True when lowercased symbol `s` is a built-in type name or `!T` unique container type.
[[nodiscard]] AlVal xa_dw_builtin_ty_p(auto s) {
  if ((al_len(s) > int64_t{1}) && (al_at_c<0>(s) == int64_t{33})) {
    return xa_type_fbip_base_p(al_sub(s, int64_t{1}, al_len(s)));
  } else if (al_truthy(xa_num_prim_name_p(s))) {
    return true;
  } else if (al_truthy(xa_builtin_type_name_p(s))) {
    return (!(al_equal(s, "values") ||
      al_equal(s, "struct") ||
      al_equal(s, "data") ||
      al_equal(s, "type") ||
      al_equal(s, "module") ||
      al_equal(s, "import") ||
      al_equal(s, "t") ||
      al_equal(s, "nil") ||
      al_equal(s, "_") ||
      al_equal(s, "?") ||
      al_equal(s, "or") ||
      al_equal(s, "tuple")));
  } else {
    return nullptr;
  }
}

/// True when lowercased symbol `s` is a type expression in a 2-element struct field spec `(a b)`.
/// Mirrors `xa-mac-field-texpr-p-in`: built-in type, qualified `mod/Type`, generic type param, or declared type name.
[[nodiscard]] AlVal xa_dw_texpr_sym_p(auto s, auto tnames, auto tpset, auto pfx) {
  return al_or(
    xa_dw_builtin_ty_p(s),
    [&]() -> AlVal {
      return ((al_string_find(s, "/", int64_t{0}) >= int64_t{0}) ||
        al_has(tpset, s) ||
        al_has(tnames, s) ||
        ((al_len(pfx) > int64_t{0}) && al_has(tnames, al_cat(pfx, s))));
    }
  );
}

/// True when every `(fname . fty)` pair in `fs` has field type `want`.
[[nodiscard]] AlVal xa_dw_all_field_ty_p(auto fs, auto want) {
  if (al_is_null(fs)) {
    return true;
  } else if (al_equal(al_tail(al_head(fs)), want)) {
    return xa_dw_all_field_ty_p(al_tail(fs), want);
  } else {
    return nullptr;
  }
}

/// Read items inside a parenthesized list from `i` up to `)` as forward `(sym-str . is-list-p)` pairs.
[[nodiscard]] AlVal xa_dw_list_items(auto s, auto i, auto n, auto acc) {
  const auto j = xa_dw_skip_ws(s, i, n);
  if ((j >= n) || (al_at(s, j) == int64_t{41})) {
    return al_reverse(acc);
  } else if (al_at(s, j) == int64_t{40}) {
    const auto r = xa_dw_read_sym(s, al_fx_add(j, int64_t{1}), n);
    return xa_dw_list_items(
      s,
      xa_dw_skip_datum(s, j, n, int64_t{0}),
      n,
      al_cons(al_cons(al_if(al_is_null(r), [&]() { return "any"; }, [&]() { return al_head(r); }), true), acc)
    );
  } else {
    const auto r = xa_dw_read_sym(s, j, n);
    return xa_dw_list_items(
      s,
      xa_dw_skip_datum(s, j, n, int64_t{0}),
      n,
      al_if(al_is_null(r), [&]() { return acc; }, [&]() { return al_cons(al_cons(al_head(r), nullptr), acc); })
    );
  }
}

/// Build a map of generic type parameter names from `(Name a ...)` header items `cdr-items`.
[[nodiscard]] AlVal xa_dw_tparams_map(auto items, auto m) {
  if (al_is_null(items)) {
    return m;
  } else {
    return xa_dw_tparams_map(al_tail(items), al_put(m, al_head(al_head(items)), true));
  }
}

/// Append untyped `(name . "val")` pairs for each `(sym . is-list-p)` item in `xs` onto `acc`.
[[nodiscard]] AlVal xa_dw_untyped_items(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_dw_untyped_items(al_tail(xs), al_cons(al_cons(al_head(al_head(xs)), "val"), acc));
  }
}

/// Parse struct/variant field specs from `i` to `)` into ordered `(field-name . type-key)` pairs.
/// Mirrors `xa-mac-field-texpr-p-in`: a sole parenthesized form `(a b ...)` is a single typed field only when
/// its tail is empty or a refinement list and `b` is a list or recognized type name; otherwise it is a grouped
/// untyped field list `(defstruct pt (x y))`. ADT variants (`data-p` non-nil) never use grouped lists.
[[nodiscard]] AlVal xa_dw_struct_field_specs(auto s, auto i, auto n, auto data_p, auto tnames, auto aliases, auto tpset, auto pfx, auto acc) {
  const auto j = xa_dw_skip_ws(s, i, n);
  if ((j >= n) || (al_at(s, j) == int64_t{41})) {
    return al_reverse(acc);
  } else if (al_at(s, j) == int64_t{40}) {
    const auto nxt = xa_dw_skip_datum(s, j, n, int64_t{0});
    const auto more = [&]() -> AlVal {
      const auto k = xa_dw_skip_ws(s, nxt, n);
      return ((k < n) && (!(al_at(s, k) == int64_t{41})));
    }();
    const auto items = xa_dw_list_items(s, al_fx_add(j, int64_t{1}), n, nullptr);
    const auto nxs = al_len(items);
    const auto tail_ok = al_or(
      (nxs == int64_t{2}),
      [&]() -> AlVal {
        return al_or(
          al_and((nxs == int64_t{3}), [&]() -> AlVal { return al_tail(al_nth(int64_t{2}, items)); }),
          [&]() -> AlVal {
            return ((nxs >= int64_t{3}) && al_equal(al_head(al_nth(int64_t{2}, items)), ":where"));
          }
        );
      }
    );
    const auto texpr_ok = al_and(
      (nxs >= int64_t{2}),
      [&]() -> AlVal {
        return al_or(
          al_tail(al_nth(int64_t{1}, items)),
          [&]() -> AlVal {
            return xa_dw_texpr_sym_p(al_head(al_nth(int64_t{1}, items)), tnames, tpset, pfx);
          }
        );
      }
    );
    if (al_is_null(items)) {
      return xa_dw_struct_field_specs(s, nxt, n, data_p, tnames, aliases, tpset, pfx, acc);
    } else if (al_truthy(data_p)) {
      return xa_dw_struct_field_specs(
        s,
        nxt,
        n,
        data_p,
        tnames,
        aliases,
        tpset,
        pfx,
        al_cons(al_cons(al_head(al_nth(int64_t{0}, items)), "val"), acc)
      );
    } else if (al_truthy(more) || (!al_is_null(acc)) || (al_truthy(tail_ok) && al_truthy(texpr_ok))) {
      return xa_dw_struct_field_specs(
        s,
        nxt,
        n,
        data_p,
        tnames,
        aliases,
        tpset,
        pfx,
        al_cons(al_cons(al_head(al_nth(int64_t{0}, items)), al_if(al_is_pair(al_tail(items)), [&]() { return xa_dw_field_ty(al_head(al_nth(int64_t{1}, items)), aliases, pfx); }, [&]() { return "val"; })), acc)
      );
    } else {
      return xa_dw_struct_field_specs(
        s,
        nxt,
        n,
        data_p,
        tnames,
        aliases,
        tpset,
        pfx,
        xa_dw_untyped_items(items, acc)
      );
    }
  } else {
    const auto r = xa_dw_read_sym(s, j, n);
    return xa_dw_struct_field_specs(
      s,
      xa_dw_skip_datum(s, j, n, int64_t{0}),
      n,
      data_p,
      tnames,
      aliases,
      tpset,
      pfx,
      al_if(al_is_null(r), [&]() { return acc; }, [&]() { return al_cons(al_cons(al_head(r), "val"), acc); })
    );
  }
}

/// Convert `(fname . fty)` pairs into `#(fname fty byte-offset)` records starting at `off` (8-byte stride).
/// When `force-val` is non-nil (boxed structs and ADTs), every field has type `"val"` (`aln_value`).
[[nodiscard]] AlVal xa_dw_make_field_recs(auto fs, auto off, auto force_val, auto acc) {
  if (al_is_null(fs)) {
    return al_reverse(acc);
  } else {
    const auto fty = al_if(al_truthy(force_val), [&]() { return "val"; }, [&]() { return al_tail(al_head(fs)); });
    return xa_dw_make_field_recs(
      al_tail(fs),
      al_fx_add(off, int64_t{8}),
      force_val,
      al_cons(std::vector<AlVal>{al_head(al_head(fs)), fty, off}, acc)
    );
  }
}

/// Collect compound struct specs for a `data` ADT's variants from `i` to `)`.
[[nodiscard]] AlVal xa_dw_data_struct_specs(auto s, auto i, auto n, auto pfx, auto tnames, auto aliases, auto acc) {
  const auto j = xa_dw_skip_ws(s, i, n);
  if ((j >= n) || (al_at(s, j) == int64_t{41})) {
    return acc;
  } else if (al_at(s, j) == int64_t{40}) {
    const auto nxt = xa_dw_skip_datum(s, j, n, int64_t{0});
    const auto r = xa_dw_read_sym(s, al_fx_add(j, int64_t{1}), n);
    if (al_is_null(r)) {
      return xa_dw_data_struct_specs(s, nxt, n, pfx, tnames, aliases, acc);
    } else {
      const auto vn = al_cat(pfx, al_head(r));
      const auto fs = xa_dw_struct_field_specs(s, al_tail(r), n, true, tnames, aliases, AlMap{}, pfx, nullptr);
      const auto frecs = al_cons(std::vector<AlVal>{"_tag", "val", int64_t{16}}, xa_dw_make_field_recs(fs, int64_t{24}, true, nullptr));
      const auto bsz = al_fx_add(int64_t{24}, al_fx_mul(int64_t{8}, al_len(fs)));
      return xa_dw_data_struct_specs(
        s,
        nxt,
        n,
        pfx,
        tnames,
        aliases,
        al_cons(std::vector<AlVal>{vn, al_cat("data-var:", al_string_downcase(vn)), bsz, frecs}, acc)
      );
    }
  } else {
    return xa_dw_data_struct_specs(
      s,
      xa_dw_skip_datum(s, j, n, int64_t{0}),
      n,
      pfx,
      tnames,
      aliases,
      acc
    );
  }
}

/// Extract struct/ADT specs from one list form starting at `j` with head `hd` ending at `he`.
/// Non-generic structs with 1..6 all-`i64` or all-`f64` fields (after resolving `(type ...)` aliases) use
/// unboxed layout at offset 16; all other structs and ADTs use boxed `vec` layout at offset 24 (ADT `_tag` at 16).
[[nodiscard]] AlVal xa_dw_form_structs(auto s, auto n, auto hd, auto he, auto pfx, auto tnames, auto aliases, auto acc) {
  if (al_equal(hd, "struct") || al_equal(hd, "defstruct")) {
    const auto k = xa_dw_skip_ws(s, he, n);
    const auto is_gen = ((k < n) && (al_at(s, k) == int64_t{40}));
    const auto nm = xa_dw_read_def_name(s, he, n);
    const auto tpset = [&]() -> AlVal {
      if (al_truthy(is_gen)) {
        return xa_dw_tparams_map(
          al_tail(xa_dw_list_items(s, al_fx_add(k, int64_t{1}), n, nullptr)),
          AlMap{}
        );
      } else {
        return AlMap{};
      }
    }();
    const auto after = xa_dw_skip_datum(s, k, n, int64_t{0});
    if (al_is_null(nm)) {
      return acc;
    } else {
      const auto qn = al_cat(pfx, nm);
      const auto fs = xa_dw_struct_field_specs(s, after, n, nullptr, tnames, aliases, tpset, pfx, nullptr);
      const auto nf = al_len(fs);
      const auto is_raw = al_and(
        (!al_truthy(is_gen)),
        [&]() -> AlVal {
          return al_and(
            (nf >= int64_t{1}),
            [&]() -> AlVal {
              return al_and(
                (nf <= int64_t{6}),
                [&]() -> AlVal {
                  return al_or(
                    xa_dw_all_field_ty_p(fs, "i64"),
                    [&]() -> AlVal {
                      return xa_dw_all_field_ty_p(fs, "f64");
                    }
                  );
                }
              );
            }
          );
        }
      );
      const auto frecs = al_if(al_truthy(is_raw), [&]() { return xa_dw_make_field_recs(fs, int64_t{16}, nullptr, nullptr); }, [&]() { return xa_dw_make_field_recs(fs, int64_t{24}, true, nullptr); });
      const auto bsz = al_fx_add((al_truthy(is_raw) ? int64_t{16} : int64_t{24}), al_fx_mul(int64_t{8}, nf));
      return al_cons(std::vector<AlVal>{qn, al_cat("struct:", al_string_downcase(qn)), bsz, frecs}, acc);
    }
  } else if (al_equal(hd, "data")) {
    const auto k = xa_dw_skip_ws(s, he, n);
    const auto nm = xa_dw_read_def_name(s, he, n);
    const auto after = xa_dw_skip_datum(s, k, n, int64_t{0});
    if (al_is_null(nm)) {
      return acc;
    } else {
      const auto qn = al_cat(pfx, nm);
      const auto base = std::vector<AlVal>{
        qn,
        al_cat("struct:", al_string_downcase(qn)),
        int64_t{24},
        al_list(std::vector<AlVal>{"_tag", "val", int64_t{16}}),
      };
      return xa_dw_data_struct_specs(s, after, n, pfx, tnames, aliases, al_cons(base, acc));
    }
  } else {
    return acc;
  }
}

/// Record declared type names (`struct`/`defstruct`/`data`/`newtype`/`type`) and non-generic `(type Name Target)`
/// aliases from one list form into `(tnames . aliases)`.
[[nodiscard]] AlVal xa_dw_tdecl_form(auto s, auto n, auto hd, auto he, auto pfx, auto st) {
  if (al_equal(hd, "struct") ||
    al_equal(hd, "defstruct") ||
    al_equal(hd, "data") ||
    al_equal(hd, "newtype")) {
    const auto nm = xa_dw_read_def_name(s, he, n);
    if (al_is_null(nm)) {
      return st;
    } else {
      return al_cons(al_put(al_head(st), al_cat(pfx, nm), true), al_tail(st));
    }
  } else if (al_equal(hd, "type")) {
    const auto k = xa_dw_skip_ws(s, he, n);
    const auto is_gen = ((k < n) && (al_at(s, k) == int64_t{40}));
    const auto nm = xa_dw_read_def_name(s, he, n);
    if (al_is_null(nm)) {
      return st;
    } else {
      const auto qn = al_cat(pfx, nm);
      const auto tn1 = al_put(al_head(st), qn, true);
      const auto after = xa_dw_skip_datum(s, k, n, int64_t{0});
      const auto tgt = al_if(al_truthy(is_gen), [&]() { return nullptr; }, [&]() { return xa_dw_read_def_name(s, after, n); });
      return al_cons(tn1, al_if(al_is_str(tgt), [&]() { return al_put(al_tail(st), qn, tgt); }, [&]() { return al_tail(st); }));
    }
  } else {
    return st;
  }
}

/// Scan `(module m ...)` body forms from `i` to `)` for type declarations and aliases into `(tnames . aliases)`.
[[nodiscard]] AlVal xa_dw_tdecl_mod(auto s, auto i, auto n, auto pfx, auto st) {
  const auto j = xa_dw_skip_ws(s, i, n);
  if ((j >= n) || (al_at(s, j) == int64_t{41})) {
    return st;
  } else if (al_at(s, j) == int64_t{40}) {
    const auto h = xa_dw_read_sym(s, al_fx_add(j, int64_t{1}), n);
    return xa_dw_tdecl_mod(
      s,
      xa_dw_skip_datum(s, j, n, int64_t{0}),
      n,
      pfx,
      al_if(al_is_null(h), [&]() { return st; }, [&]() { return xa_dw_tdecl_form(s, n, al_head(h), al_tail(h), pfx, st); })
    );
  } else {
    return xa_dw_tdecl_mod(s, xa_dw_skip_datum(s, j, n, int64_t{0}), n, pfx, st);
  }
}

/// Scan top-level forms of source text `s` from `i` for type declarations and aliases into `(tnames . aliases)`.
[[nodiscard]] AlVal xa_dw_tdecl_top(auto s, auto i, auto n, auto st) {
  const auto j = xa_dw_skip_ws(s, i, n);
  if (j >= n) {
    return st;
  } else {
    const auto e = xa_dw_skip_datum(s, j, n, int64_t{0});
    const auto h = al_if((al_at(s, j) == int64_t{40}), [&]() { return xa_dw_read_sym(s, al_fx_add(j, int64_t{1}), n); }, [&]() { return nullptr; });
    const auto hd = al_if(al_is_null(h), [&]() { return ""; }, [&]() { return al_head(h); });
    if (al_equal(hd, "module")) {
      const auto m = xa_dw_read_sym(s, al_tail(h), n);
      return xa_dw_tdecl_top(
        s,
        e,
        n,
        al_if(al_is_null(m), [&]() { return st; }, [&]() { return xa_dw_tdecl_mod(s, al_tail(m), n, al_cat(al_head(m), "/"), st); })
      );
    } else if (al_is_null(h)) {
      return xa_dw_tdecl_top(s, e, n, st);
    } else {
      return xa_dw_tdecl_top(s, e, n, xa_dw_tdecl_form(s, n, hd, al_tail(h), "", st));
    }
  }
}

/// Scan `(module m ...)` body forms from `i` to `)` for `defstruct`/`struct`/`data` declarations.
[[nodiscard]] AlVal xa_dw_scan_structs_mod(auto s, auto i, auto n, auto pfx, auto tnames, auto aliases, auto acc) {
  const auto j = xa_dw_skip_ws(s, i, n);
  if ((j >= n) || (al_at(s, j) == int64_t{41})) {
    return acc;
  } else if (al_at(s, j) == int64_t{40}) {
    const auto h = xa_dw_read_sym(s, al_fx_add(j, int64_t{1}), n);
    return xa_dw_scan_structs_mod(
      s,
      xa_dw_skip_datum(s, j, n, int64_t{0}),
      n,
      pfx,
      tnames,
      aliases,
      al_if(al_is_null(h), [&]() { return acc; }, [&]() { return xa_dw_form_structs(s, n, al_head(h), al_tail(h), pfx, tnames, aliases, acc); })
    );
  } else {
    return xa_dw_scan_structs_mod(
      s,
      xa_dw_skip_datum(s, j, n, int64_t{0}),
      n,
      pfx,
      tnames,
      aliases,
      acc
    );
  }
}

/// Scan top-level forms of source text `s` from `i` for `defstruct`/`struct`/`data` declarations.
[[nodiscard]] AlVal xa_dw_scan_structs_top(auto s, auto i, auto n, auto tnames, auto aliases, auto acc) {
  const auto j = xa_dw_skip_ws(s, i, n);
  if (j >= n) {
    return acc;
  } else {
    const auto e = xa_dw_skip_datum(s, j, n, int64_t{0});
    const auto h = al_if((al_at(s, j) == int64_t{40}), [&]() { return xa_dw_read_sym(s, al_fx_add(j, int64_t{1}), n); }, [&]() { return nullptr; });
    const auto hd = al_if(al_is_null(h), [&]() { return ""; }, [&]() { return al_head(h); });
    if (al_equal(hd, "module")) {
      const auto m = xa_dw_read_sym(s, al_tail(h), n);
      return xa_dw_scan_structs_top(
        s,
        e,
        n,
        tnames,
        aliases,
        al_if(al_is_null(m), [&]() { return acc; }, [&]() { return xa_dw_scan_structs_mod(s, al_tail(m), n, al_cat(al_head(m), "/"), tnames, aliases, acc); })
      );
    } else if (al_is_null(h)) {
      return xa_dw_scan_structs_top(s, e, n, tnames, aliases, acc);
    } else {
      return xa_dw_scan_structs_top(
        s,
        e,
        n,
        tnames,
        aliases,
        xa_dw_form_structs(s, n, hd, al_tail(h), "", tnames, aliases, acc)
      );
    }
  }
}

/// Read readable source files from `paths` into a forward list of texts.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xa_dw_read_texts(auto paths, auto acc) {
  if (al_is_null(paths)) {
    return al_reverse(acc);
  } else {
    const auto r = al_try([=]() -> AlVal {
      return al_read_file(al_head(paths));
    });
    const auto txt = al_if((al_eq(al_at_c<0>(r), al_sym("ok")) && al_is_str(al_at_c<1>(r))), [&]() { return al_at_c<1>(r); }, [&]() { return nullptr; });
    return xa_dw_read_texts(
      al_tail(paths),
      al_if(al_is_null(txt), [&]() { return acc; }, [&]() { return al_cons(txt, acc); })
    );
  }
}

/// Pass 1 over source texts `txts`: collect `(tnames . aliases)`.
[[nodiscard]] AlVal xa_dw_tdecl_texts(auto txts, auto st) {
  if (al_is_null(txts)) {
    return st;
  } else {
    const auto txt = al_head(txts);
    const auto n = al_len(txt);
    const auto s0 = al_if(((n >= int64_t{2}) && al_string_eq_at(txt, int64_t{0}, "#!")), [&]() { return xa_std_tok_comment(txt, int64_t{2}, n); }, [&]() { return int64_t{0}; });
    return xa_dw_tdecl_texts(al_tail(txts), xa_dw_tdecl_top(txt, s0, n, st));
  }
}

/// Pass 2 over source texts `txts`: collect reversed `#(name key byte-size fields)` struct/ADT specs.
[[nodiscard]] AlVal xa_dw_scan_structs_texts(auto txts, auto tnames, auto aliases, auto acc) {
  if (al_is_null(txts)) {
    return acc;
  } else {
    const auto txt = al_head(txts);
    const auto n = al_len(txt);
    const auto s0 = al_if(((n >= int64_t{2}) && al_string_eq_at(txt, int64_t{0}, "#!")), [&]() { return xa_std_tok_comment(txt, int64_t{2}, n); }, [&]() { return int64_t{0}; });
    return xa_dw_scan_structs_texts(
      al_tail(txts),
      tnames,
      aliases,
      xa_dw_scan_structs_top(txt, s0, n, tnames, aliases, acc)
    );
  }
}

/// Deduplicate reversed struct/ADT specs by key (later definition wins) and return in declaration order.
[[nodiscard]] AlVal xa_dw_dedup_structs(auto rev, auto seen, auto acc) {
  if (al_is_null(rev)) {
    return acc;
  } else {
    const auto sp = al_head(rev);
    const auto k = al_at_c<1>(sp);
    if (al_has(seen, k)) {
      return xa_dw_dedup_structs(al_tail(rev), seen, acc);
    } else {
      return xa_dw_dedup_structs(al_tail(rev), al_put(seen, k, true), al_cons(sp, acc));
    }
  }
}

/// Scan all program source files `paths` for `defstruct`/`struct`/`data` specs (main source last so it wins).
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xa_dw_scan_structs(auto paths) {
  if (al_is_null(paths)) {
    return nullptr;
  } else {
    const auto ordered = al_append(al_tail(paths), al_list(al_head(paths)));
    const auto txts = xa_dw_read_texts(ordered, nullptr);
    const auto td = xa_dw_tdecl_texts(txts, al_cons(AlMap{}, AlMap{}));
    const auto a2 = xa_dw_scan_structs_texts(txts, al_head(td), al_tail(td), nullptr);
    return xa_dw_dedup_structs(a2, AlMap{}, nullptr);
  }
}

/// The abbreviation table (all string attributes use `DW_FORM_strp` = 14 into `.debug_str`):
/// 1 CU, 2 subprogram (decl, no kids), 3 subprogram (no decl, no kids), 4 subprogram (decl, frame_base, kids),
/// 5 formal_parameter (loclist), 6 formal_parameter (no loc), 7 base_type,
/// 8 variable (loclist), 9 variable (exprloc), 10 abstract subprogram (DW_INL_inlined),
/// 11 inlined_subroutine (no kids), 12 inlined_subroutine (with kids), 13 lexical_block (with kids),
/// 14 structure_type (with member kids), 15 member, 16 pointer_type.
[[nodiscard]] AlVal xa_dw_abbrev() {
  return xa_dwc_bytes(
    al_reverse(al_list(
      int64_t{1},
      int64_t{17},
      int64_t{1},
      int64_t{37},
      int64_t{14},
      int64_t{19},
      int64_t{5},
      int64_t{3},
      int64_t{14},
      int64_t{27},
      int64_t{14},
      int64_t{17},
      int64_t{1},
      int64_t{85},
      int64_t{23},
      int64_t{16},
      int64_t{23},
      int64_t{0},
      int64_t{0},
      int64_t{2},
      int64_t{46},
      int64_t{0},
      int64_t{3},
      int64_t{14},
      int64_t{58},
      int64_t{15},
      int64_t{59},
      int64_t{15},
      int64_t{17},
      int64_t{1},
      int64_t{18},
      int64_t{6},
      int64_t{0},
      int64_t{0},
      int64_t{3},
      int64_t{46},
      int64_t{0},
      int64_t{3},
      int64_t{14},
      int64_t{17},
      int64_t{1},
      int64_t{18},
      int64_t{6},
      int64_t{0},
      int64_t{0},
      int64_t{4},
      int64_t{46},
      int64_t{1},
      int64_t{3},
      int64_t{14},
      int64_t{58},
      int64_t{15},
      int64_t{59},
      int64_t{15},
      int64_t{17},
      int64_t{1},
      int64_t{18},
      int64_t{6},
      int64_t{64},
      int64_t{24},
      int64_t{0},
      int64_t{0},
      int64_t{5},
      int64_t{5},
      int64_t{0},
      int64_t{3},
      int64_t{14},
      int64_t{73},
      int64_t{19},
      int64_t{2},
      int64_t{23},
      int64_t{0},
      int64_t{0},
      int64_t{6},
      int64_t{5},
      int64_t{0},
      int64_t{3},
      int64_t{14},
      int64_t{73},
      int64_t{19},
      int64_t{0},
      int64_t{0},
      int64_t{7},
      int64_t{36},
      int64_t{0},
      int64_t{3},
      int64_t{14},
      int64_t{62},
      int64_t{11},
      int64_t{11},
      int64_t{11},
      int64_t{0},
      int64_t{0},
      int64_t{8},
      int64_t{52},
      int64_t{0},
      int64_t{3},
      int64_t{14},
      int64_t{58},
      int64_t{15},
      int64_t{59},
      int64_t{15},
      int64_t{73},
      int64_t{19},
      int64_t{2},
      int64_t{23},
      int64_t{0},
      int64_t{0},
      int64_t{9},
      int64_t{52},
      int64_t{0},
      int64_t{3},
      int64_t{14},
      int64_t{58},
      int64_t{15},
      int64_t{59},
      int64_t{15},
      int64_t{73},
      int64_t{19},
      int64_t{2},
      int64_t{24},
      int64_t{0},
      int64_t{0},
      int64_t{10},
      int64_t{46},
      int64_t{0},
      int64_t{3},
      int64_t{14},
      int64_t{58},
      int64_t{15},
      int64_t{59},
      int64_t{15},
      int64_t{32},
      int64_t{11},
      int64_t{0},
      int64_t{0},
      int64_t{11},
      int64_t{29},
      int64_t{0},
      int64_t{49},
      int64_t{19},
      int64_t{17},
      int64_t{1},
      int64_t{18},
      int64_t{6},
      int64_t{88},
      int64_t{15},
      int64_t{89},
      int64_t{15},
      int64_t{0},
      int64_t{0},
      int64_t{12},
      int64_t{29},
      int64_t{1},
      int64_t{49},
      int64_t{19},
      int64_t{17},
      int64_t{1},
      int64_t{18},
      int64_t{6},
      int64_t{88},
      int64_t{15},
      int64_t{89},
      int64_t{15},
      int64_t{0},
      int64_t{0},
      int64_t{13},
      int64_t{11},
      int64_t{1},
      int64_t{17},
      int64_t{1},
      int64_t{18},
      int64_t{6},
      int64_t{0},
      int64_t{0},
      int64_t{14},
      int64_t{19},
      int64_t{1},
      int64_t{3},
      int64_t{14},
      int64_t{11},
      int64_t{15},
      int64_t{0},
      int64_t{0},
      int64_t{15},
      int64_t{13},
      int64_t{0},
      int64_t{3},
      int64_t{14},
      int64_t{73},
      int64_t{19},
      int64_t{56},
      int64_t{15},
      int64_t{0},
      int64_t{0},
      int64_t{16},
      int64_t{15},
      int64_t{0},
      int64_t{11},
      int64_t{11},
      int64_t{73},
      int64_t{19},
      int64_t{0},
      int64_t{0},
      int64_t{0}
    ))
  );
}

/// Emit one DWARF 4 base type (`DW_TAG_base_type`, abbrev 7) into `st`, returning `#(bytes st1 rels1)`.
[[nodiscard]] AlVal xa_dw_one_base_type(auto name, auto enc, auto sz, auto pos, auto st, auto elf_rel, auto rels) {
  const auto sr = xa_dw_strtab_add(name, st);
  const auto b = xa_dw_join(al_list(xa_dw_u8(int64_t{7}), xa_dw_u32(al_head(sr)), xa_dw_u8(enc), xa_dw_u8(sz)));
  const auto r1 = al_if(al_truthy(elf_rel), [&]() { return al_cons(al_list(al_fx_add(pos, int64_t{1}), int64_t{10}, al_sym("str"), al_head(sr)), rels); }, [&]() { return rels; });
  return std::vector<AlVal>{b, al_tail(sr), r1};
}

/// Emit the four Alien DWARF base types (`aln_value`, `i64`, `f64`, `b1`) starting at CU offset `off` (section
/// offset `pos`): returns `#(bytes type-key->cu-offset-map st1 rels1)`.
[[nodiscard]] AlVal xa_dw_base_types_st(auto off, auto pos, auto st, auto elf_rel, auto rels) {
  const auto r0 = xa_dw_one_base_type("aln_value", int64_t{5}, int64_t{8}, pos, st, elf_rel, rels);
  const auto o1 = al_fx_add(off, int64_t{7});
  const auto p1 = al_fx_add(pos, int64_t{7});
  const auto r1 = xa_dw_one_base_type(
    "i64",
    int64_t{5},
    int64_t{8},
    p1,
    al_at_c<1>(r0),
    elf_rel,
    al_at_c<2>(r0)
  );
  const auto o2 = al_fx_add(o1, int64_t{7});
  const auto p2 = al_fx_add(p1, int64_t{7});
  const auto r2 = xa_dw_one_base_type(
    "f64",
    int64_t{4},
    int64_t{8},
    p2,
    al_at_c<1>(r1),
    elf_rel,
    al_at_c<2>(r1)
  );
  const auto o3 = al_fx_add(o2, int64_t{7});
  const auto p3 = al_fx_add(p2, int64_t{7});
  const auto r3 = xa_dw_one_base_type(
    "b1",
    int64_t{2},
    int64_t{1},
    p3,
    al_at_c<1>(r2),
    elf_rel,
    al_at_c<2>(r2)
  );
  const auto tm = al_put(al_put(al_put(al_put(AlMap{}, "val", off), "i64", o1), "f64", o2), "b1", o3);
  return std::vector<AlVal>{
    xa_dw_join(al_list(al_at_c<0>(r0), al_at_c<0>(r1), al_at_c<0>(r2), al_at_c<0>(r3))),
    tm,
    al_at_c<1>(r3),
    al_at_c<2>(r3),
  };
}

/// Emit `DW_TAG_member` DIEs (abbrev 15) for struct fields `fs` at section offset `pos`, returning `#(bytes st1 rels1)`.
[[nodiscard]] AlVal xa_dw_struct_members(auto fs, auto ty_map, auto pos, auto st, auto elf_rel, auto rels, auto parts) {
  if (al_is_null(fs)) {
    return std::vector<AlVal>{xa_dw_join(al_reverse(parts)), st, rels};
  } else {
    const auto f = al_head(fs);
    const auto sr = xa_dw_strtab_add(al_at_c<0>(f), st);
    const auto t0 = al_get(ty_map, al_at_c<1>(f));
    const auto ty = al_if(al_is_int(t0), [&]() { return t0; }, [&]() { return al_get(ty_map, "val"); });
    const auto die = xa_dw_join(
      al_list(
        xa_dw_u8(int64_t{15}),
        xa_dw_u32(al_head(sr)),
        xa_dw_u32(ty),
        xa_dw_uleb(al_at_c<2>(f))
      )
    );
    const auto r1 = al_if(al_truthy(elf_rel), [&]() { return al_cons(al_list(al_fx_add(pos, int64_t{1}), int64_t{10}, al_sym("str"), al_head(sr)), rels); }, [&]() { return rels; });
    return xa_dw_struct_members(
      al_tail(fs),
      ty_map,
      al_fx_add(pos, al_len(die)),
      al_tail(sr),
      elf_rel,
      r1,
      al_cons(die, parts)
    );
  }
}

/// Emit `DW_TAG_structure_type` + `DW_TAG_member` + `DW_TAG_pointer_type` DIEs for struct/ADT specs `specs`
/// starting at CU offset `off` (section offset `pos`), updating `ty-map` with `key -> ptr-die-off`.
/// Returns `#(bytes ty-map1 st1 rels1)`.
[[nodiscard]] AlVal xa_dw_struct_types_st(auto specs, auto ty_map, auto off, auto pos, auto ptr_sz, auto st, auto elf_rel, auto rels, auto parts) {
  if (al_is_null(specs)) {
    return std::vector<AlVal>{xa_dw_join(al_reverse(parts)), ty_map, st, rels};
  } else {
    const auto sp = al_head(specs);
    const auto sr = xa_dw_strtab_add(al_at_c<0>(sp), st);
    const auto head = xa_dw_join(al_list(xa_dw_u8(int64_t{14}), xa_dw_u32(al_head(sr)), xa_dw_uleb(al_at_c<2>(sp))));
    const auto r1 = al_if(al_truthy(elf_rel), [&]() { return al_cons(al_list(al_fx_add(pos, int64_t{1}), int64_t{10}, al_sym("str"), al_head(sr)), rels); }, [&]() { return rels; });
    const auto mr = xa_dw_struct_members(
      al_at_c<3>(sp),
      ty_map,
      al_fx_add(pos, al_len(head)),
      al_tail(sr),
      elf_rel,
      r1,
      nullptr
    );
    const auto sdie = xa_dw_join(al_list(head, al_at_c<0>(mr), xa_dw_u8(int64_t{0})));
    const auto slen = al_len(sdie);
    const auto poff = al_fx_add(off, slen);
    const auto pdie = xa_dw_join(al_list(xa_dw_u8(int64_t{16}), xa_dw_u8(ptr_sz), xa_dw_u32(off)));
    const auto tlen = al_fx_add(slen, al_len(pdie));
    const auto tm1 = al_put(ty_map, al_at_c<1>(sp), poff);
    return xa_dw_struct_types_st(
      al_tail(specs),
      tm1,
      al_fx_add(off, tlen),
      al_fx_add(pos, tlen),
      ptr_sz,
      al_at_c<1>(mr),
      elf_rel,
      al_at_c<2>(mr),
      al_cons(pdie, al_cons(sdie, parts))
    );
  }
}

/// Collect all distinct callee names from an inline node list (using mutual helper for nested children).
[[nodiscard]] AlVal xa_dw_collect_inl_callees_kids(auto kids, auto seen, auto acc) {
  if (al_is_null(kids)) {
    return al_cons(seen, acc);
  } else {
    return xa_dw_collect_inl_callees(kids, seen, acc);
  }
}

/// Collect all distinct callee names referenced by inline span nodes `nodes`.
[[nodiscard]] AlVal xa_dw_collect_inl_callees(auto nodes, auto seen, auto acc) {
  if (al_is_null(nodes)) {
    return al_cons(seen, acc);
  } else {
    const auto nd = al_head(nodes);
    const auto nm = al_at_c<0>(nd);
    const auto s1 = al_if(al_has(seen, nm), [&]() { return seen; }, [&]() { return al_put(seen, nm, true); });
    const auto a1 = al_if(al_has(seen, nm), [&]() { return acc; }, [&]() { return al_cons(nm, acc); });
    const auto kr = xa_dw_collect_inl_callees_kids(al_at_c<5>(nd), s1, a1);
    return xa_dw_collect_inl_callees(al_tail(nodes), al_head(kr), al_tail(kr));
  }
}

/// Collect all distinct callee names across all functions in `inl-spans` (`fn-start -> node-list`).
[[nodiscard]] AlVal xa_dw_all_inl_callees(auto ks, auto inl_spans, auto seen, auto acc) {
  if (al_is_null(ks)) {
    return al_reverse(acc);
  } else {
    const auto r = xa_dw_collect_inl_callees(al_get(inl_spans, al_head(ks)), seen, acc);
    return xa_dw_all_inl_callees(al_tail(ks), inl_spans, al_head(r), al_tail(r));
  }
}

/// Emit abstract `DW_TAG_subprogram` DIEs (abbrev 10, `DW_INL_inlined`) for `callees` starting at CU offset `off`
/// (section offset `pos`): returns `#(bytes callee-name->cu-offset-map st1 rels1)`.
[[nodiscard]] AlVal xa_dw_abstract_subs_st(auto callees, auto lmap, auto off, auto pos, auto st, auto elf_rel, auto rels, auto parts, auto m) {
  if (al_is_null(callees)) {
    return std::vector<AlVal>{xa_dw_join(al_reverse(parts)), m, st, rels};
  } else {
    const auto nm = al_head(callees);
    const auto fl = al_if(al_is_map(lmap), [&]() { return xa_dw_get2(lmap, nm, xa_dw_line_key(nm)); }, [&]() { return nullptr; });
    const auto file = al_if(al_is_pair(fl), [&]() { return al_head(fl); }, [&]() { return int64_t{1}; });
    const auto line = al_if(al_is_pair(fl), [&]() { return al_tail(fl); }, [&]() { return int64_t{1}; });
    const auto sr = xa_dw_strtab_add(nm, st);
    const auto die = xa_dw_join(
      al_list(
        xa_dw_u8(int64_t{10}),
        xa_dw_u32(al_head(sr)),
        xa_dw_uleb(file),
        xa_dw_uleb(line),
        xa_dw_u8(int64_t{1})
      )
    );
    const auto r1 = al_if(al_truthy(elf_rel), [&]() { return al_cons(al_list(al_fx_add(pos, int64_t{1}), int64_t{10}, al_sym("str"), al_head(sr)), rels); }, [&]() { return rels; });
    const auto dlen = al_len(die);
    return xa_dw_abstract_subs_st(
      al_tail(callees),
      lmap,
      al_fx_add(off, dlen),
      al_fx_add(pos, dlen),
      al_tail(sr),
      elf_rel,
      r1,
      al_cons(die, parts),
      al_put(m, nm, off)
    );
  }
}

/// Resolve a parameter entry `(list name loc-off ty-key)` or legacy `(name . loc-off)` into its CU type offset.
[[nodiscard]] AlVal xa_dw_param_ty(auto p, auto ty_map) {
  const auto tk = al_if((al_is_pair(al_tail(p)) && al_is_pair(al_tail(al_tail(p)))), [&]() { return al_nth(int64_t{2}, p); }, [&]() { return "val"; });
  const auto hit = al_get(ty_map, tk);
  if (al_is_int(hit)) {
    return hit;
  } else {
    return al_get(ty_map, "val");
  }
}

/// Extract the optional `.debug_loc` offset from a parameter entry `(list name loc-off ty-key)` or `(name . loc-off)`.
[[nodiscard]] AlVal xa_dw_param_loc(auto p) {
  if (al_is_pair(al_tail(p))) {
    return al_nth(int64_t{1}, p);
  } else {
    return al_tail(p);
  }
}

/// DIEs of parameter entries `ps`, threading `.debug_str` builder `st`; returns `(bytes . st1)`.
[[nodiscard]] AlVal xa_dw_param_dies(auto ps, auto ty_map, auto st, auto acc) {
  if (al_is_null(ps)) {
    return al_cons(xa_dw_join(al_reverse(acc)), st);
  } else {
    const auto p = al_head(ps);
    const auto sr = xa_dw_strtab_add(al_head(p), st);
    const auto ty = xa_dw_param_ty(p, ty_map);
    const auto lo = xa_dw_param_loc(p);
    return xa_dw_param_dies(
      al_tail(ps),
      ty_map,
      al_tail(sr),
      al_cons(al_if(al_is_null(lo), [&]() { return xa_dw_join(al_list(xa_dw_u8(int64_t{6}), xa_dw_u32(al_head(sr)), xa_dw_u32(ty))); }, [&]() { return xa_dw_join(al_list(xa_dw_u8(int64_t{5}), xa_dw_u32(al_head(sr)), xa_dw_u32(ty), xa_dw_u32(lo))); }), acc)
    );
  }
}

/// DIEs of local variable entries `vs`, wrapping shadowed inner bindings in `DW_TAG_lexical_block` (abbrev 13),
/// threading `.debug_str` builder `st`; returns `(bytes . st1)`.
[[nodiscard]] AlVal xa_dw_var_dies(auto vs, auto ty_map, auto st, auto acc) {
  if (al_is_null(vs)) {
    return al_cons(xa_dw_join(al_reverse(acc)), st);
  } else {
    const auto v = al_head(vs);
    const auto sr = xa_dw_strtab_add(al_at_c<0>(v), st);
    const auto ty0 = al_get(ty_map, al_at_c<3>(v));
    const auto ty = al_if(al_is_int(ty0), [&]() { return ty0; }, [&]() { return al_get(ty_map, "val"); });
    const auto file = al_if((al_at_c<1>(v) > int64_t{0}), [&]() { return al_at_c<1>(v); }, [&]() { return int64_t{1}; });
    const auto line = al_if((al_at_c<2>(v) > int64_t{0}), [&]() { return al_at_c<2>(v); }, [&]() { return int64_t{1}; });
    const auto expr = al_at_c<5>(v);
    const auto vdie = [&]() -> AlVal {
      if (al_is_str(expr)) {
        return xa_dw_join(
          al_list(
            xa_dw_u8(int64_t{9}),
            xa_dw_u32(al_head(sr)),
            xa_dw_uleb(file),
            xa_dw_uleb(line),
            xa_dw_u32(ty),
            xa_dw_uleb(al_len(expr)),
            expr
          )
        );
      } else {
        return xa_dw_join(
          al_list(
            xa_dw_u8(int64_t{8}),
            xa_dw_u32(al_head(sr)),
            xa_dw_uleb(file),
            xa_dw_uleb(line),
            xa_dw_u32(ty),
            xa_dw_u32(al_at_c<4>(v))
          )
        );
      }
    }();
    const auto die = [&]() -> AlVal {
      if ((al_len(v) > int64_t{8}) && al_truthy(al_at_c<6>(v))) {
        return xa_dw_join(
          al_list(
            xa_dw_u8(int64_t{13}),
            xa_dw_u64(al_at_c<7>(v)),
            xa_dw_u32(al_fx_sub(al_at_c<8>(v), al_at_c<7>(v))),
            vdie,
            xa_dw_u8(int64_t{0})
          )
        );
      } else {
        return vdie;
      }
    }();
    return xa_dw_var_dies(al_tail(vs), ty_map, al_tail(sr), al_cons(die, acc));
  }
}

/// Mutual helper for nested `DW_TAG_inlined_subroutine` children.
[[nodiscard]] AlVal xa_dw_inl_dies_kids(auto kids, auto abs_map) {
  return xa_dw_inl_dies(kids, abs_map, nullptr);
}

/// DIEs of `DW_TAG_inlined_subroutine` nodes `#(callee call-file call-line lo hi kids)`.
[[nodiscard]] AlVal xa_dw_inl_dies(auto nodes, auto abs_map, auto acc) {
  if (al_is_null(nodes)) {
    return xa_dw_join(al_reverse(acc));
  } else {
    const auto nd = al_head(nodes);
    const auto aoff = al_get(abs_map, al_at_c<0>(nd));
    const auto kids = al_at_c<5>(nd);
    const auto cf = al_if((al_at_c<1>(nd) > int64_t{0}), [&]() { return al_at_c<1>(nd); }, [&]() { return int64_t{1}; });
    const auto cl = al_if((al_at_c<2>(nd) > int64_t{0}), [&]() { return al_at_c<2>(nd); }, [&]() { return int64_t{1}; });
    const auto lo = al_at_c<3>(nd);
    const auto hi = al_at_c<4>(nd);
    if ((!al_is_int(aoff)) || (lo >= hi)) {
      return xa_dw_inl_dies(al_tail(nodes), abs_map, acc);
    } else {
      return xa_dw_inl_dies(
        al_tail(nodes),
        abs_map,
        al_cons([&]() -> AlVal {
          if (al_is_null(kids)) {
            return xa_dw_join(
              al_list(
                xa_dw_u8(int64_t{11}),
                xa_dw_u32(aoff),
                xa_dw_u64(lo),
                xa_dw_u32(al_fx_sub(hi, lo)),
                xa_dw_uleb(cf),
                xa_dw_uleb(cl)
              )
            );
          } else {
            return xa_dw_join(
              al_list(
                xa_dw_u8(int64_t{12}),
                xa_dw_u32(aoff),
                xa_dw_u64(lo),
                xa_dw_u32(al_fx_sub(hi, lo)),
                xa_dw_uleb(cf),
                xa_dw_uleb(cl),
                xa_dw_inl_dies_kids(kids, abs_map),
                xa_dw_u8(int64_t{0})
              )
            );
          }
        }(), acc)
      );
    }
  }
}

/// DIE bytes of one function record without children, threading `.debug_str` builder `st`; returns `(bytes . st1)`.
[[nodiscard]] AlVal xa_dw_subprogram_die(auto f, auto st) {
  const auto sr = xa_dw_strtab_add(al_at_c<2>(f), st);
  return al_cons([&]() -> AlVal {
    if (al_at_c<5>(f) > int64_t{0}) {
      return xa_dw_join(
        al_list(
          xa_dw_u8(int64_t{2}),
          xa_dw_u32(al_head(sr)),
          xa_dw_uleb(al_at_c<4>(f)),
          xa_dw_uleb(al_at_c<5>(f)),
          xa_dw_u64(al_at_c<0>(f)),
          xa_dw_u32(al_fx_sub(al_at_c<1>(f), al_at_c<0>(f)))
        )
      );
    } else {
      return xa_dw_join(
        al_list(
          xa_dw_u8(int64_t{3}),
          xa_dw_u32(al_head(sr)),
          xa_dw_u64(al_at_c<0>(f)),
          xa_dw_u32(al_fx_sub(al_at_c<1>(f), al_at_c<0>(f)))
        )
      );
    }
  }(), al_tail(sr));
}

/// Collect top-level `(lo . hi)` PC intervals of inline nodes `inls`.
[[nodiscard]] AlVal xa_dw_inl_ranges(auto inls, auto acc) {
  if (al_is_null(inls)) {
    return acc;
  } else {
    const auto nd = al_head(inls);
    return xa_dw_inl_ranges(al_tail(inls), al_cons(al_cons(al_at_c<3>(nd), al_at_c<4>(nd)), acc));
  }
}

/// True when `[s, e)` overlaps any `(lo . hi)` interval in `rs`.
[[nodiscard]] AlVal xa_dw_range_overlaps_p(auto s, auto e, auto rs) {
  if (al_is_null(rs)) {
    return nullptr;
  } else if ((s < al_tail(al_head(rs))) && (e > al_head(al_head(rs)))) {
    return true;
  } else {
    return xa_dw_range_overlaps_p(s, e, al_tail(rs));
  }
}

/// Clear `block-p` on any shadowed local variable whose `[saddr, eaddr)` overlaps an inline range or an earlier
/// lexical block in the same subprogram so sibling DWARF scope ranges are strictly disjoint.
[[nodiscard]] AlVal xa_dw_filter_var_blocks(auto vs, auto used, auto acc) {
  if (al_is_null(vs)) {
    return al_reverse(acc);
  } else {
    const auto v = al_head(vs);
    if ((al_len(v) > int64_t{8}) && al_truthy(al_at_c<6>(v))) {
      const auto s = al_at_c<7>(v);
      const auto e = al_at_c<8>(v);
      if (al_truthy(xa_dw_range_overlaps_p(s, e, used))) {
        return xa_dw_filter_var_blocks(
          al_tail(vs),
          used,
          al_cons(std::vector<AlVal>{
            al_at_c<0>(v),
            al_at_c<1>(v),
            al_at_c<2>(v),
            al_at_c<3>(v),
            al_at_c<4>(v),
            al_at_c<5>(v),
            nullptr,
            s,
            e,
          }, acc)
        );
      } else {
        return xa_dw_filter_var_blocks(al_tail(vs), al_cons(al_cons(s, e), used), al_cons(v, acc));
      }
    } else {
      return xa_dw_filter_var_blocks(al_tail(vs), used, al_cons(v, acc));
    }
  }
}

/// DIE of a function record with children (`ps`, `vs`, `inls`), threading `.debug_str` builder `st`: `(bytes . st1)`.
[[nodiscard]] AlVal xa_dw_subprogram_die_kids(auto f, auto ps, auto vs, auto inls, auto ty_map, auto abs_map, auto st) {
  const auto vs1 = al_if(al_is_null(vs), [&]() { return nullptr; }, [&]() { return xa_dw_filter_var_blocks(vs, xa_dw_inl_ranges(inls, nullptr), nullptr); });
  const auto sr = xa_dw_strtab_add(al_at_c<2>(f), st);
  const auto pr = al_if(al_is_null(ps), [&]() { return al_cons("", al_tail(sr)); }, [&]() { return xa_dw_param_dies(ps, ty_map, al_tail(sr), nullptr); });
  const auto vr = al_if(al_is_null(vs1), [&]() { return al_cons("", al_tail(pr)); }, [&]() { return xa_dw_var_dies(vs1, ty_map, al_tail(pr), nullptr); });
  return al_cons(xa_dw_join(
    al_list(
      xa_dw_u8(int64_t{4}),
      xa_dw_u32(al_head(sr)),
      xa_dw_uleb(al_at_c<4>(f)),
      xa_dw_uleb(al_at_c<5>(f)),
      xa_dw_u64(al_at_c<0>(f)),
      xa_dw_u32(al_fx_sub(al_at_c<1>(f), al_at_c<0>(f))),
      xa_dw_u8(int64_t{1}),
      xa_dw_u8(int64_t{156}),
      al_head(pr),
      al_head(vr),
      al_if(al_is_null(inls), [&]() { return ""; }, [&]() { return xa_dw_inl_dies(inls, abs_map, nullptr); }),
      xa_dw_u8(int64_t{0})
    )
  ), al_tail(vr));
}

/// DIE byte strings of the function records, threading `.debug_str` builder `st`: `(bytes-list . st1)`.
[[nodiscard]] AlVal xa_dw_subprogram_dies(auto fs, auto pm, auto vm, auto inlm, auto ty_map, auto abs_map, auto st, auto acc) {
  if (al_is_null(fs)) {
    return al_cons(al_reverse(acc), st);
  } else {
    const auto f = al_head(fs);
    const auto has_line = (al_at_c<5>(f) > int64_t{0});
    const auto ps = al_if((al_truthy(has_line) && al_is_map(pm)), [&]() { return al_get(pm, al_at_c<0>(f)); }, [&]() { return nullptr; });
    const auto vs = al_if((al_truthy(has_line) && al_is_map(vm)), [&]() { return al_get(vm, al_at_c<0>(f)); }, [&]() { return nullptr; });
    const auto inls = al_if((al_truthy(has_line) && al_is_map(inlm)), [&]() { return al_get(inlm, al_at_c<0>(f)); }, [&]() { return nullptr; });
    const auto r = al_if((al_is_null(ps) && al_is_null(vs) && al_is_null(inls)), [&]() { return xa_dw_subprogram_die(f, st); }, [&]() { return xa_dw_subprogram_die_kids(f, ps, vs, inls, ty_map, abs_map, st); });
    return xa_dw_subprogram_dies(
      al_tail(fs),
      pm,
      vm,
      inlm,
      ty_map,
      abs_map,
      al_tail(r),
      al_cons(al_head(r), acc)
    );
  }
}

/// One compile unit of `.debug_info` threading `.debug_str` builder `st`: returns `(bytes . st1)`.
/// `extra` is `#(pm vm inlm lmap loc-bytes structs)` (or nil for runtime CU).
[[nodiscard]] AlVal xa_dw_cu_info(auto fs, auto name, auto comp_dir, auto ranges_off, auto line_off, auto extra, auto st) {
  const auto sp0 = xa_dw_strtab_add(xa_dw_producer(), st);
  const auto sp1 = xa_dw_strtab_add(name, al_tail(sp0));
  const auto sp2 = xa_dw_strtab_add(comp_dir, al_tail(sp1));
  const auto cu = xa_dw_join(
    al_list(
      xa_dw_u8(int64_t{1}),
      xa_dw_u32(al_head(sp0)),
      xa_dw_u16(xa_dw_lang()),
      xa_dw_u32(al_head(sp1)),
      xa_dw_u32(al_head(sp2)),
      xa_dw_u64(int64_t{0}),
      xa_dw_u32(ranges_off),
      xa_dw_u32(line_off)
    )
  );
  const auto pm = al_if(al_is_vec(extra), [&]() { return al_at_c<0>(extra); }, [&]() { return nullptr; });
  const auto vm = al_if(al_is_vec(extra), [&]() { return al_at_c<1>(extra); }, [&]() { return nullptr; });
  const auto inlm = al_if(al_is_vec(extra), [&]() { return al_at_c<2>(extra); }, [&]() { return nullptr; });
  const auto lmap = al_if(al_is_vec(extra), [&]() { return al_at_c<3>(extra); }, [&]() { return nullptr; });
  const auto structs = al_if((al_is_vec(extra) && (al_len(extra) > int64_t{5})), [&]() { return al_at_c<5>(extra); }, [&]() { return nullptr; });
  const auto off0 = al_fx_add(int64_t{11}, al_len(cu));
  const auto need_bt = ((!al_is_null(structs)) ||
    (al_is_map(pm) && (al_len(pm) > int64_t{0})) ||
    (al_is_map(vm) && (al_len(vm) > int64_t{0})));
  const auto bt = al_if(al_truthy(need_bt), [&]() { return xa_dw_base_types_st(off0, int64_t{0}, al_tail(sp2), nullptr, nullptr); }, [&]() { return std::vector<AlVal>{"", AlMap{}, al_tail(sp2), nullptr}; });
  const auto off1 = al_fx_add(off0, al_len(al_at_c<0>(bt)));
  const auto st_ty = [&]() -> AlVal {
    if (al_is_null(structs)) {
      return std::vector<AlVal>{"", al_at_c<1>(bt), al_at_c<2>(bt), nullptr};
    } else {
      return xa_dw_struct_types_st(
        structs,
        al_at_c<1>(bt),
        off1,
        int64_t{0},
        int64_t{8},
        al_at_c<2>(bt),
        nullptr,
        nullptr,
        nullptr
      );
    }
  }();
  const auto off2 = al_fx_add(off1, al_len(al_at_c<0>(st_ty)));
  const auto callees = al_if((al_is_map(inlm) && (al_len(inlm) > int64_t{0})), [&]() { return xa_dw_all_inl_callees(xa_dwc_isort(al_map_keys(inlm)), inlm, AlMap{}, nullptr); }, [&]() { return nullptr; });
  const auto ab = [&]() -> AlVal {
    if (al_is_null(callees)) {
      return std::vector<AlVal>{"", AlMap{}, al_at_c<2>(st_ty), nullptr};
    } else {
      return xa_dw_abstract_subs_st(
        callees,
        lmap,
        off2,
        int64_t{0},
        al_at_c<2>(st_ty),
        nullptr,
        nullptr,
        nullptr,
        AlMap{}
      );
    }
  }();
  const auto sr = xa_dw_subprogram_dies(
    fs,
    pm,
    vm,
    inlm,
    al_at_c<1>(st_ty),
    al_at_c<1>(ab),
    al_at_c<2>(ab),
    nullptr
  );
  const auto body = xa_dw_join(al_cons(cu, al_cons(al_at_c<0>(bt), al_cons(al_at_c<0>(st_ty), al_cons(al_at_c<0>(ab), al_append(al_head(sr), al_list(xa_dw_u8(int64_t{0}))))))));
  const auto hdr = xa_dw_join(al_list(xa_dw_u16(int64_t{4}), xa_dw_u32(int64_t{0}), xa_dw_u8(int64_t{8})));
  return al_cons(xa_dw_join(al_list(xa_dw_u32(al_fx_add(al_len(hdr), al_len(body))), hdr, body)), al_tail(sr));
}

/// Maximal contiguous runs `(start . end)` of the records `fs` (ascending), keeping only those passing `keep`
/// (0 = all, 1 = with a known line).
[[nodiscard]] AlVal xa_dw_runs(auto fs, auto keep, auto cur, auto acc) {
  if (al_is_null(fs)) {
    return al_reverse(al_if(al_is_null(cur), [&]() { return acc; }, [&]() { return al_cons(cur, acc); }));
  } else if ((keep == int64_t{1}) && (al_at_c<5>(al_head(fs)) == int64_t{0})) {
    return xa_dw_runs(
      al_tail(fs),
      keep,
      nullptr,
      al_if(al_is_null(cur), [&]() { return acc; }, [&]() { return al_cons(cur, acc); })
    );
  } else if (al_is_pair(cur) && (al_tail(cur) == al_at_c<0>(al_head(fs)))) {
    return xa_dw_runs(al_tail(fs), keep, al_cons(al_head(cur), al_at_c<1>(al_head(fs))), acc);
  } else {
    return xa_dw_runs(
      al_tail(fs),
      keep,
      al_cons(al_at_c<0>(al_head(fs)), al_at_c<1>(al_head(fs))),
      al_if(al_is_null(cur), [&]() { return acc; }, [&]() { return al_cons(cur, acc); })
    );
  }
}

/// One `.debug_ranges` list: the CU's address ranges (absolute, base 0) and the end-of-list entry.
[[nodiscard]] AlVal xa_dw_ranges(auto runs, auto acc) {
  if (al_is_null(runs)) {
    return xa_dw_join(al_reverse(al_cons(xa_dw_u64(int64_t{0}), al_cons(xa_dw_u64(int64_t{0}), acc))));
  } else {
    return xa_dw_ranges(
      al_tail(runs),
      al_cons(xa_dw_u64(al_tail(al_head(runs))), al_cons(xa_dw_u64(al_head(al_head(runs))), acc))
    );
  }
}

/// One `.debug_aranges` set for the CU at `.debug_info` offset `cu-off` (header padded to 16 bytes), its
/// `(address, length)` tuples and the terminator.
[[nodiscard]] AlVal xa_dw_aranges(auto runs, auto cu_off) {
  const auto tuples = xa_dw_aranges_tuples(runs, nullptr);
  const auto body = xa_dw_join(
    al_list(
      xa_dw_u16(int64_t{2}),
      xa_dw_u32(cu_off),
      xa_dw_u8(int64_t{8}),
      xa_dw_u8(int64_t{0}),
      xa_dw_u32(int64_t{0}),
      tuples,
      xa_dw_u64(int64_t{0}),
      xa_dw_u64(int64_t{0})
    )
  );
  return al_cat(xa_dw_u32(al_len(body)), body);
}

/// `(address, length)` tuple bytes of the runs.
[[nodiscard]] AlVal xa_dw_aranges_tuples(auto runs, auto acc) {
  if (al_is_null(runs)) {
    return xa_dw_join(al_reverse(acc));
  } else {
    return xa_dw_aranges_tuples(
      al_tail(runs),
      al_cons(al_cat(xa_dw_u64(al_head(al_head(runs))), xa_dw_u64(al_fx_sub(al_tail(al_head(runs)), al_head(al_head(runs))))), acc)
    );
  }
}

/// Bytes closing the current line sequence `st` (`(addr file line end)`): advance to its end, end_sequence.
[[nodiscard]] AlVal xa_dw_line_close(auto st) {
  return xa_dw_join(
    al_list(
      xa_dw_u8(int64_t{2}),
      xa_dw_uleb(al_fx_sub(al_nth(int64_t{3}, st), al_head(st))),
      xa_dw_u8(int64_t{0}),
      xa_dw_uleb(int64_t{1}),
      xa_dw_u8(int64_t{1})
    )
  );
}

/// Bytes of a row at `addr` for `file`:`line` given the open sequence `st` (nil to start one there).
[[nodiscard]] AlVal xa_dw_line_row_at(auto addr, auto file, auto line, auto st) {
  const auto file0 = al_if(al_is_null(st), [&]() { return int64_t{1}; }, [&]() { return al_nth(int64_t{1}, st); });
  const auto line0 = al_if(al_is_null(st), [&]() { return int64_t{1}; }, [&]() { return al_nth(int64_t{2}, st); });
  return xa_dw_join(
    al_list(
      [&]() -> AlVal {
        if (al_is_null(st)) {
          return xa_dw_join(
            al_list(
              xa_dw_u8(int64_t{0}),
              xa_dw_uleb(int64_t{9}),
              xa_dw_u8(int64_t{2}),
              xa_dw_u64(addr)
            )
          );
        } else {
          return al_cat(xa_dw_u8(int64_t{2}), xa_dw_uleb(al_fx_sub(addr, al_head(st))));
        }
      }(),
      al_if((file0 == file), [&]() { return ""; }, [&]() { return al_cat(xa_dw_u8(int64_t{4}), xa_dw_uleb(file)); }),
      al_if((line0 == line), [&]() { return ""; }, [&]() { return al_cat(xa_dw_u8(int64_t{3}), xa_dw_sleb(al_fx_sub(line, line0))); }),
      xa_dw_u8(int64_t{1})
    )
  );
}

/// Bytes of the row for record `f` given the open sequence `st` (nil to start one at `f`).
[[nodiscard]] AlVal xa_dw_line_row(auto f, auto st) {
  return xa_dw_line_row_at(al_at_c<0>(f), al_at_c<4>(f), al_at_c<5>(f), st);
}

/// Statement rows `ss` (ascending `(addr . src)`) from the first one at or after `lo`.
[[nodiscard]] AlVal xa_dw_rows_from(auto ss, auto lo) {
  if (al_is_pair(ss) && (al_head(al_head(ss)) < lo)) {
    return xa_dw_rows_from(al_tail(ss), lo);
  } else {
    return ss;
  }
}

/// Emit the statement rows of `ss` below `end` into the open sequence `st` (one row wherever the position moves to
/// another line); returns `(remaining-rows st acc)`.
[[nodiscard]] AlVal xa_dw_stmt_rows(auto ss, auto end, auto st, auto acc) {
  if (al_is_null(ss) || (al_head(al_head(ss)) >= end)) {
    return al_list(ss, st, acc);
  } else {
    const auto a = al_head(al_head(ss));
    const auto file = xa_dws_src_file(al_tail(al_head(ss)));
    const auto line = xa_dws_src_line(al_tail(al_head(ss)));
    if ((a <= al_head(st)) ||
      ((file == al_nth(int64_t{1}, st)) && (line == al_nth(int64_t{2}, st)))) {
      return xa_dw_stmt_rows(al_tail(ss), end, st, acc);
    } else {
      return xa_dw_stmt_rows(
        al_tail(ss),
        end,
        al_list(a, file, line, al_nth(int64_t{3}, st)),
        al_cons(xa_dw_line_row_at(a, file, line, st), acc)
      );
    }
  }
}

/// Line-program rows for the records `fs` (ascending) and statement rows `ss`: one sequence per contiguous run of
/// records with a known line, each record's definition row followed by its statement rows. `st` is nil outside a
/// sequence, else `(addr file line end)`; returns the reversed list of byte strings.
[[nodiscard]] AlVal xa_dw_line_rows(auto fs, auto ss, auto st, auto acc) {
  if (al_is_null(fs) && al_is_null(st)) {
    return acc;
  } else if (al_is_null(fs) ||
    (al_at_c<5>(al_head(fs)) == int64_t{0}) ||
    (al_is_pair(st) && (!(al_nth(int64_t{3}, st) == al_at_c<0>(al_head(fs)))))) {
    if (al_is_null(st)) {
      return xa_dw_line_rows(al_tail(fs), ss, nullptr, acc);
    } else {
      return xa_dw_line_rows(fs, ss, nullptr, al_cons(xa_dw_line_close(st), acc));
    }
  } else {
    const auto f = al_head(fs);
    const auto st1 = al_list(al_at_c<0>(f), al_at_c<4>(f), al_at_c<5>(f), al_at_c<1>(f));
    const auto r = xa_dw_stmt_rows(
      xa_dw_rows_from(ss, al_fx_add(al_at_c<0>(f), int64_t{1})),
      al_at_c<1>(f),
      st1,
      al_cons(xa_dw_line_row(f, st), acc)
    );
    return xa_dw_line_rows(al_tail(fs), al_head(r), al_head(al_tail(r)), al_nth(int64_t{2}, r));
  }
}

/// File-name entries of a line-program header (directory 0 = the compilation directory).
[[nodiscard]] AlVal xa_dw_line_files(auto paths, auto acc) {
  if (al_is_null(paths)) {
    return xa_dw_join(al_reverse(al_cons(xa_dw_u8(int64_t{0}), acc)));
  } else {
    return xa_dw_line_files(
      al_tail(paths),
      al_cons(xa_dw_join(
        al_list(
          xa_dw_cstr(al_head(paths)),
          xa_dw_uleb(int64_t{0}),
          xa_dw_uleb(int64_t{0}),
          xa_dw_uleb(int64_t{0})
        )
      ), acc)
    );
  }
}

/// One `.debug_line` program (version 4): header with line base -5, line range 14, opcode base 13, no include
/// directories and the source files `paths`, then the rows of `fs` and the statement rows `ss`.
[[nodiscard]] AlVal xa_dw_line(auto fs, auto paths, auto ss) {
  const auto fixed = xa_dwc_bytes(
    al_reverse(al_list(
      int64_t{1},
      int64_t{1},
      int64_t{1},
      int64_t{251},
      int64_t{14},
      int64_t{13},
      int64_t{0},
      int64_t{1},
      int64_t{1},
      int64_t{1},
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{1},
      int64_t{0}
    ))
  );
  const auto hrest = al_cat(fixed, xa_dw_line_files(paths, nullptr));
  const auto prog = xa_dw_join(al_reverse(xa_dw_line_rows(fs, ss, nullptr, nullptr)));
  const auto after_len = xa_dw_join(al_list(xa_dw_u16(int64_t{4}), xa_dw_u32(al_len(hrest)), hrest, prog));
  return al_cat(xa_dw_u32(al_len(after_len)), after_len);
}

/// The DWARF sections for the program CU (records `ufs`, statement rows `uss`, extra `#(pm vm inlm lmap loc-bytes structs)`
/// or nil, displayed sources `usrcs`, directory `comp-dir`) and the runtime CU (records `rfs`, displayed sources
/// `rsrcs`, directory `rt-comp-dir`): `#(info line ranges aranges loc str)`.
[[nodiscard]] AlVal xa_dw_debug_sections(auto ufs, auto uss, auto uext, auto usrcs, auto rfs, auto rsrcs, auto comp_dir, auto rt_comp_dir) {
  const auto l1 = xa_dw_line(ufs, usrcs, uss);
  const auto l2 = xa_dw_line(rfs, rsrcs, nullptr);
  const auto u_runs = xa_dw_runs(ufs, int64_t{0}, nullptr, nullptr);
  const auto r_runs = xa_dw_runs(rfs, int64_t{0}, nullptr, nullptr);
  const auto rg1 = xa_dw_ranges(u_runs, nullptr);
  const auto i1r = xa_dw_cu_info(
    ufs,
    al_if(al_is_null(usrcs), [&]() { return "<unknown>"; }, [&]() { return al_head(usrcs); }),
    comp_dir,
    int64_t{0},
    int64_t{0},
    uext,
    xa_dw_strtab_new()
  );
  const auto i1 = al_head(i1r);
  const auto i2r = xa_dw_cu_info(
    rfs,
    "<alien-runtime>",
    rt_comp_dir,
    al_len(rg1),
    al_len(l1),
    nullptr,
    al_tail(i1r)
  );
  const auto i2 = al_head(i2r);
  return std::vector<AlVal>{
    al_cat(i1, i2),
    al_cat(l1, l2),
    al_cat(rg1, xa_dw_ranges(r_runs, nullptr)),
    al_cat(xa_dw_aranges(u_runs, int64_t{0}), xa_dw_aranges(r_runs, al_len(i1))),
    al_if(al_is_vec(uext), [&]() { return al_at_c<4>(uext); }, [&]() { return ""; }),
    xa_dw_strtab_bytes(al_tail(i2r)),
  };
}

/// Section record constructor.
[[nodiscard]] AlVal xa_dw_sec(auto name, auto type, auto flags, auto addr, auto off, auto size, auto link, auto info, auto align, auto entsize, auto data) {
  return std::vector<AlVal>{name, type, flags, addr, off, size, link, info, align, entsize, data};
}

/// `.shstrtab` bytes and the name offset of each section, in order: `(bytes . offsets)`.
[[nodiscard]] AlVal xa_dw_shstrtab(auto secs, auto pos, auto parts, auto offs) {
  if (al_is_null(secs)) {
    return al_cons(xa_dw_join(al_reverse(parts)), al_reverse(offs));
  } else {
    const auto nm = xa_dw_cstr(al_at_c<0>(al_head(secs)));
    return xa_dw_shstrtab(
      al_tail(secs),
      al_fx_add(pos, al_len(nm)),
      al_cons(nm, parts),
      al_cons(pos, offs)
    );
  }
}

/// One 64-byte section header.
[[nodiscard]] AlVal xa_dw_shdr(auto sec, auto name_off) {
  return xa_dw_join(
    al_list(
      xa_dw_u32(name_off),
      xa_dw_u32(al_at_c<1>(sec)),
      xa_dw_u64(al_at_c<2>(sec)),
      xa_dw_u64(al_at_c<3>(sec)),
      xa_dw_u64(al_at_c<4>(sec)),
      xa_dw_u64(al_at_c<5>(sec)),
      xa_dw_u32(al_at_c<6>(sec)),
      xa_dw_u32(al_at_c<7>(sec)),
      xa_dw_u64(al_at_c<8>(sec)),
      xa_dw_u64(al_at_c<9>(sec))
    )
  );
}

/// Place the data of appended sections from file offset `pos`: returns `(blob . placed-secs)` where blob is the
/// padded bytes to append and every appended section has its final offset and size.
[[nodiscard]] AlVal xa_dw_place(auto secs, auto pos, auto parts, auto acc) {
  if (al_is_null(secs)) {
    return al_cons(xa_dw_join(al_reverse(parts)), al_reverse(acc));
  } else {
    const auto s = al_head(secs);
    if (al_is_null(al_at_c<10>(s))) {
      return xa_dw_place(al_tail(secs), pos, parts, al_cons(s, acc));
    } else {
      const auto pad = xa_dw_pad(pos, al_at_c<8>(s));
      const auto off = al_fx_add(pos, al_len(pad));
      const auto d = al_at_c<10>(s);
      return xa_dw_place(
        al_tail(secs),
        al_fx_add(off, al_len(d)),
        al_cons(d, al_cons(pad, parts)),
        al_cons(xa_dw_sec(
          al_at_c<0>(s),
          al_at_c<1>(s),
          al_at_c<2>(s),
          al_at_c<3>(s),
          off,
          al_len(d),
          al_at_c<6>(s),
          al_at_c<7>(s),
          al_at_c<8>(s),
          al_at_c<9>(s),
          nullptr
        ), acc)
      );
    }
  }
}

/// Section header table bytes for placed sections with their `.shstrtab` name offsets.
[[nodiscard]] AlVal xa_dw_shdrs(auto secs, auto offs, auto acc) {
  if (al_is_null(secs)) {
    return xa_dw_join(al_reverse(acc));
  } else {
    return xa_dw_shdrs(
      al_tail(secs),
      al_tail(offs),
      al_cons(xa_dw_shdr(al_head(secs), al_head(offs)), acc)
    );
  }
}

/// `.symtab` and `.strtab` for local function symbols `(name addr size)` in section `shndx`: `(symtab . strtab)`.
[[nodiscard]] AlVal xa_dw_symtab(auto syms, auto shndx, auto pos, auto sparts, auto nparts) {
  if (al_is_null(syms)) {
    return al_cons(xa_dw_join(al_reverse(sparts)), xa_dw_join(al_reverse(nparts)));
  } else {
    const auto s = al_head(syms);
    const auto nm = xa_dw_cstr(al_nth(int64_t{0}, s));
    const auto ent = xa_dw_join(
      al_list(
        xa_dw_u32(pos),
        xa_dw_u8(int64_t{2}),
        xa_dw_u8(int64_t{0}),
        xa_dw_u16(shndx),
        xa_dw_u64(al_nth(int64_t{1}, s)),
        xa_dw_u64(al_nth(int64_t{2}, s))
      )
    );
    return xa_dw_symtab(
      al_tail(syms),
      shndx,
      al_fx_add(pos, al_len(nm)),
      al_cons(ent, sparts),
      al_cons(nm, nparts)
    );
  }
}

/// Function symbols of the records: one per label (aliases share an address), user functions named by source name.
[[nodiscard]] AlVal xa_dw_fn_syms(auto fs, auto acc) {
  if (al_is_null(fs)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(fs);
    return xa_dw_fn_syms(
      al_tail(fs),
      [&]() -> AlVal {
        if (al_truthy(al_at_c<3>(f))) {
          return al_cons(al_list(al_at_c<2>(f), al_at_c<0>(f), al_fx_sub(al_at_c<1>(f), al_at_c<0>(f))), acc);
        } else {
          return xa_dw_label_syms(
            al_at_c<7>(f),
            al_at_c<0>(f),
            al_fx_sub(al_at_c<1>(f), al_at_c<0>(f)),
            acc
          );
        }
      }()
    );
  }
}

/// One symbol per label of a non-user function.
[[nodiscard]] AlVal xa_dw_label_syms(auto lbls, auto addr, auto size, auto acc) {
  if (al_is_null(lbls)) {
    return acc;
  } else {
    return xa_dw_label_syms(
      al_tail(lbls),
      addr,
      size,
      al_cons(al_list(al_head(lbls), addr, size), acc)
    );
  }
}

/// Patch the section-table fields of the ELF header of `img` (e_shoff, e_shentsize 64, e_shnum, e_shstrndx).
[[nodiscard]] AlVal xa_dw_patch_ehdr(auto img, auto shoff, auto shnum, auto shstrndx) {
  return xa_dw_join(
    al_list(
      al_sub(img, int64_t{0}, int64_t{40}),
      xa_dw_u64(shoff),
      al_sub(img, int64_t{48}, int64_t{58}),
      xa_dw_u16(int64_t{64}),
      xa_dw_u16(shnum),
      xa_dw_u16(shstrndx),
      al_sub(img, int64_t{64}, al_len(img))
    )
  );
}

/// Append the sections to the image: lay out the appended data after the last image byte, the section header table
/// after it (8-aligned), and patch the ELF header to point at the table. The last section must be `.shstrtab`.
[[nodiscard]] AlVal xa_dw_assemble(auto img, auto secs0) {
  const auto names = xa_dw_shstrtab(secs0, int64_t{0}, nullptr, nullptr);
  const auto secs1 = al_append(xa_dw_butlast(secs0, nullptr), al_list(xa_dw_set_data(xa_dw_last(secs0), al_head(names))));
  const auto pl = xa_dw_place(secs1, al_len(img), nullptr, nullptr);
  const auto endpos = al_fx_add(al_len(img), al_len(al_head(pl)));
  const auto pad = xa_dw_pad(endpos, int64_t{8});
  const auto shoff = al_fx_add(endpos, al_len(pad));
  const auto table = xa_dw_shdrs(al_tail(pl), al_tail(names), nullptr);
  return xa_dw_join(
    al_list(
      xa_dw_patch_ehdr(img, shoff, al_len(secs1), al_fx_sub(al_len(secs1), int64_t{1})),
      al_head(pl),
      pad,
      table
    )
  );
}

/// All but the last element of a list.
[[nodiscard]] AlVal xa_dw_butlast(auto xs, auto acc) {
  if (al_is_null(xs) || al_is_null(al_tail(xs))) {
    return al_reverse(acc);
  } else {
    return xa_dw_butlast(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Last element of a non-empty list.
[[nodiscard]] AlVal xa_dw_last(auto xs) {
  if (al_is_null(al_tail(xs))) {
    return al_head(xs);
  } else {
    return xa_dw_last(al_tail(xs));
  }
}

/// Copy of a section record with new appended data.
[[nodiscard]] AlVal xa_dw_set_data(auto s, auto d) {
  return xa_dw_sec(
    al_at_c<0>(s),
    al_at_c<1>(s),
    al_at_c<2>(s),
    al_at_c<3>(s),
    al_at_c<4>(s),
    al_at_c<5>(s),
    al_at_c<6>(s),
    al_at_c<7>(s),
    al_at_c<8>(s),
    al_at_c<9>(s),
    d
  );
}

/// Bytes of one packed scalar chunk: a raw string, a negative zero run, or a word whose top byte holds its length.
[[nodiscard]] AlVal xa_dw_word_str(auto ch) {
  if (al_is_str(ch)) {
    return ch;
  } else if (ch < int64_t{0}) {
    return xa_dw_zeros(al_fx_sub(int64_t{0}, ch));
  } else {
    const auto n = al_shr(ch, int64_t{56});
    return al_sub(al_bytes_u64((ch & int64_t{72057594037927935LL})), int64_t{0}, n);
  }
}

/// Bytes of a parallel-chunk vector: its packed words with the patched relocation words spliced in index order.
[[nodiscard]] AlVal xa_dw_pvec_str(auto pv, auto plen, auto rv, auto rlen, auto pi, auto ri, auto acc) {
  if (pi >= plen) {
    return xa_dw_join(al_reverse(acc));
  } else {
    const auto hit = ((ri < rlen) && (pi == al_vec_ref(rv, ri)));
    const auto w = al_if(al_truthy(hit), [&]() { return al_vec_ref(rv, al_fx_add(ri, int64_t{1})); }, [&]() { return al_vec_ref(pv, pi); });
    return xa_dw_pvec_str(
      pv,
      plen,
      rv,
      rlen,
      al_fx_add(pi, int64_t{1}),
      al_if(al_truthy(hit), [&]() { return al_fx_add(ri, int64_t{2}); }, [&]() { return ri; }),
      al_cons(xa_dw_word_str(w), acc)
    );
  }
}

/// Bytes of any chunk form of the packed ELF writer.
[[nodiscard]] AlVal xa_dw_chunk_str(auto ch) {
  if (al_is_vec(ch)) {
    return xa_dw_pvec_str(
      al_at_c<0>(ch),
      al_len(al_at_c<0>(ch)),
      al_at_c<1>(ch),
      al_len(al_at_c<1>(ch)),
      int64_t{0},
      int64_t{0},
      nullptr
    );
  } else {
    return xa_dw_word_str(ch);
  }
}

/// Flatten a forward chunk list in blocks of 1024 chunks, so no list ever holds one string per image byte.
[[nodiscard]] AlVal xa_dw_flatten(auto chunks, auto blk, auto nblk, auto done) {
  if (al_is_null(chunks)) {
    return xa_dw_join(al_reverse(al_if(al_is_null(blk), [&]() { return done; }, [&]() { return al_cons(xa_dw_join(al_reverse(blk)), done); })));
  } else if (nblk >= int64_t{1024}) {
    return xa_dw_flatten(chunks, nullptr, int64_t{0}, al_cons(xa_dw_join(al_reverse(blk)), done));
  } else {
    return xa_dw_flatten(
      al_tail(chunks),
      al_cons(xa_dw_chunk_str(al_head(chunks)), blk),
      al_fx_add(nblk, int64_t{1}),
      done
    );
  }
}

/// ELF finisher of every M4b x86-64 codegen path: an ordinary build gets `xa-stream-finish-elf-opts` unchanged; a
/// module flagged `:dbg` gets `#(xa-dwarf-capture layout funs ftypes dbg-ctx)` instead, carrying the finisher's
/// layout, function table, type table, and `:dbg` metadata up to `xa-compile-air-m4b-elf-dbg`.
[[nodiscard]] AlVal xa_dwarf_finish_elf(auto cmod, auto sst, auto rtdata, auto udata, auto note_desc) {
  if (al_is_null(xa_cmod_xcmdbg(cmod))) {
    return xa_stream_finish_elf_opts(sst, rtdata, udata, int64_t{0}, note_desc);
  } else {
    return std::vector<AlVal>{
      al_sym("xa-dwarf-capture"),
      xa_stream_finish_elf_parts(sst, rtdata, udata, int64_t{0}, note_desc),
      xa_cmod_xcmfuns(cmod),
      [&]() -> AlVal {
        const auto tt = xa_cmod_typtbl(cmod);
        if (al_is_pair(tt)) {
          return al_head(tt);
        } else {
          return nullptr;
        }
      }(),
      xa_cmod_xcmdbg(cmod),
    };
  }
}

/// The user-code records (`want` t) or the other records (`want` nil), in order.
[[nodiscard]] AlVal xa_dw_filter_user(auto fs, auto want, auto acc) {
  if (al_is_null(fs)) {
    return al_reverse(acc);
  } else {
    return xa_dw_filter_user(
      al_tail(fs),
      want,
      al_if(al_eq(al_eq(al_at_c<3>(al_head(fs)), true), want), [&]() { return al_cons(al_head(fs), acc); }, [&]() { return acc; })
    );
  }
}

/// `(code-offset length seed-kind)` CFI inputs of the records, offsets relative to the code start `lo`.
[[nodiscard]] AlVal xa_dw_cfi_funcs(auto fs, auto lo, auto acc) {
  if (al_is_null(fs)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(fs);
    return xa_dw_cfi_funcs(
      al_tail(fs),
      lo,
      al_cons(al_list(
        al_fx_sub(al_at_c<0>(f), lo),
        al_fx_sub(al_at_c<1>(f), al_at_c<0>(f)),
        al_at_c<6>(f)
      ), acc)
    );
  }
}

/// True when `[off + p, off + p + 10)` of `s` is `push rbx; push rbp; push r12; push r13; push r14; push r15`.
[[nodiscard]] AlVal xa_dw_x64_ffi_pro_p(auto s, auto off, auto fnlen, auto p) {
  return ((al_fx_add(p, int64_t{10}) <= fnlen) &&
    (al_at(s, al_fx_add(off, p)) == int64_t{83}) &&
    (al_at(s, al_fx_add(off, al_fx_add(p, int64_t{1}))) == int64_t{85}) &&
    (al_at(s, al_fx_add(off, al_fx_add(p, int64_t{2}))) == int64_t{65}) &&
    (al_at(s, al_fx_add(off, al_fx_add(p, int64_t{3}))) == int64_t{84}) &&
    (al_at(s, al_fx_add(off, al_fx_add(p, int64_t{4}))) == int64_t{65}) &&
    (al_at(s, al_fx_add(off, al_fx_add(p, int64_t{5}))) == int64_t{85}) &&
    (al_at(s, al_fx_add(off, al_fx_add(p, int64_t{6}))) == int64_t{65}) &&
    (al_at(s, al_fx_add(off, al_fx_add(p, int64_t{7}))) == int64_t{86}) &&
    (al_at(s, al_fx_add(off, al_fx_add(p, int64_t{8}))) == int64_t{65}) &&
    (al_at(s, al_fx_add(off, al_fx_add(p, int64_t{9}))) == int64_t{87}));
}

/// Find the offset of the x86-64 6-push C-ABI trampoline prologue in `evs`, or -1.
[[nodiscard]] AlVal xa_dw_x64_ffi_find_pro(auto s, auto off, auto fnlen, auto evs) {
  if (al_is_null(evs)) {
    return int64_t{-1};
  } else if (al_truthy([&]() -> AlVal {
    const auto p = al_head(al_head(evs));
    return al_and(
      (xa_dwc_pk_kind(al_tail(al_head(evs))) == int64_t{1}),
      [&]() -> AlVal {
        return xa_dw_x64_ffi_pro_p(s, off, fnlen, p);
      }
    );
  }())) {
    return al_head(al_head(evs));
  } else {
    return xa_dw_x64_ffi_find_pro(s, off, fnlen, al_tail(evs));
  }
}

/// Bit (0..4) in the 5-bit C callee-saved mask for x86-64 hardware reg `r` (`rbx/r12..r15`), or -1.
[[nodiscard]] AlVal xa_dw_x64_ffi_bit(auto r) {
  if (r == int64_t{3}) {
    return int64_t{1};
  } else if (r == int64_t{12}) {
    return int64_t{2};
  } else if (r == int64_t{13}) {
    return int64_t{4};
  } else if (r == int64_t{14}) {
    return int64_t{8};
  } else if (r == int64_t{15}) {
    return int64_t{16};
  } else {
    return int64_t{0};
  }
}

/// Merge two `(cfa-st . cmask)` states with the same strong/weak priority as `xa-dwc-merge`.
[[nodiscard]] AlVal xa_dw_x64_ffi_merge(auto old, auto new_) {
  if (al_is_null(old)) {
    return new_;
  } else if (al_is_null(new_)) {
    return old;
  } else {
    const auto ow = xa_dwc_st_weak_p(al_head(old));
    const auto nw = xa_dwc_st_weak_p(al_head(new_));
    if (al_truthy(nw) && (!al_truthy(ow))) {
      return old;
    } else if (al_truthy(ow) && (!al_truthy(nw))) {
      return new_;
    } else {
      return al_cons(xa_dwc_merge(al_head(old), al_head(new_)), (al_tail(old) & al_tail(new_)));
    }
  }
}

/// Update fallback `body` state `(cfa-st . cmask)` for unreached catch-handler blocks.
[[nodiscard]] AlVal xa_dw_x64_ffi_body(auto in, auto body) {
  const auto c = al_head(in);
  if (xa_dwc_st_fp(c) < int64_t{0}) {
    return body;
  } else if ((!(al_tail(body) == int64_t{0})) && (al_tail(in) == int64_t{0})) {
    return body;
  } else if (!al_truthy(xa_dwc_st_weak_p(c))) {
    return al_cons(xa_dwc_st_strip(c), al_tail(in));
  } else if (xa_dwc_st_fp(al_head(body)) < int64_t{0}) {
    return al_cons(xa_dwc_st_strip(c), al_tail(in));
  } else {
    return body;
  }
}

/// Emit `DW_CFA_offset` / `DW_CFA_restore` diffs between `prev-cm` and `cur-cm` for `rbx/r12..r15`.
[[nodiscard]] AlVal xa_dw_x64_ffi_emit_cm(auto prev_cm, auto cur_cm, auto specs, auto ops) {
  if (al_is_null(specs)) {
    return ops;
  } else {
    const auto sp = al_head(specs);
    const auto b = al_nth(int64_t{0}, sp);
    const auto was = (!((prev_cm & b) == int64_t{0}));
    const auto now = (!((cur_cm & b) == int64_t{0}));
    const auto ops1 = [&]() -> AlVal {
      if (al_eq(was, now)) {
        return ops;
      } else if (al_truthy(now)) {
        return xa_dwc_uleb(
          al_nth(int64_t{2}, sp),
          al_cons((int64_t{128} | al_nth(int64_t{1}, sp)), ops)
        );
      } else {
        return al_cons((int64_t{192} | al_nth(int64_t{1}, sp)), ops);
      }
    }();
    return xa_dw_x64_ffi_emit_cm(prev_cm, cur_cm, al_tail(specs), ops1);
  }
}

/// Emit CFI rule + C callee-saved register changes from `(prev-r . prev-cm)` to `(cur-r . cur-cm)`.
[[nodiscard]] AlVal xa_dw_x64_ffi_emit_rule(auto prev_r, auto prev_cm, auto cur_r, auto cur_cm, auto ops) {
  const auto specs = sexp(
    sexp(int64_t{1}, int64_t{3}, int64_t{2}),
    sexp(int64_t{2}, int64_t{12}, int64_t{4}),
    sexp(int64_t{4}, int64_t{13}, int64_t{5}),
    sexp(int64_t{8}, int64_t{14}, int64_t{6}),
    sexp(int64_t{16}, int64_t{15}, int64_t{7})
  );
  const auto cm2 = al_if((cur_r == int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return cur_cm; });
  const auto o1 = al_if((prev_r == cur_r), [&]() { return ops; }, [&]() { return xa_dwc_emit_rule(prev_r, cur_r, ops, nullptr, nullptr); });
  return xa_dw_x64_ffi_emit_cm(prev_cm, cm2, specs, o1);
}

/// Record a branch edge `(cfa . cmask)` into `pending` map: `(pending1 . changed-p)`.
[[nodiscard]] AlVal xa_dw_x64_ffi_edge(auto pending, auto ev, auto fnlen, auto p, auto out) {
  const auto tg = xa_dwc_ev_target(ev, fnlen, nullptr);
  if (tg < int64_t{0}) {
    return al_cons(pending, nullptr);
  } else {
    const auto ov = al_get(pending, tg);
    const auto nv = xa_dw_x64_ffi_merge(ov, out);
    if (al_equal(ov, nv)) {
      return al_cons(pending, nullptr);
    } else {
      return al_cons(al_put(pending, tg, nv), (tg <= p));
    }
  }
}

/// One forward CFI sweep over an x86-64 C-ABI FFI wrapper: `#(ops pending changed)`.
[[nodiscard]] AlVal xa_dw_x64_ffi_sweep(auto pts, auto evs, auto all, auto pending, auto fnlen, auto pro, auto cur, auto prev_r, auto prev_cm, auto loc, auto body, auto changed, auto ops) {
  if (al_is_null(pts)) {
    return std::vector<AlVal>{ops, pending, changed};
  } else {
    const auto p = al_head(pts);
    const auto in0 = xa_dw_x64_ffi_merge(cur, al_get(pending, p));
    const auto in = al_if(al_is_null(in0), [&]() { return al_cons(xa_dwc_st_weak(al_head(body)), al_tail(body)); }, [&]() { return in0; });
    const auto rule = xa_dwc_rule(al_head(in));
    const auto cm = al_if((rule == int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return al_tail(in); });
    const auto moved = ((!(rule == prev_r)) || (!(cm == prev_cm)));
    const auto ops2 = [&]() -> AlVal {
      if (al_truthy(moved)) {
        return xa_dw_x64_ffi_emit_rule(
          prev_r,
          prev_cm,
          rule,
          cm,
          xa_dwc_emit_advance(al_fx_sub(p, loc), ops)
        );
      } else {
        return ops;
      }
    }();
    const auto body2 = xa_dw_x64_ffi_body(in, body);
    if (!(al_is_pair(evs) && (al_head(al_head(evs)) == p))) {
      return xa_dw_x64_ffi_sweep(
        al_tail(pts),
        evs,
        all,
        pending,
        fnlen,
        pro,
        in,
        rule,
        cm,
        al_if(al_truthy(moved), [&]() { return p; }, [&]() { return loc; }),
        body2,
        changed,
        ops2
      );
    } else {
      const auto pk = al_tail(al_head(evs));
      const auto kind = xa_dwc_pk_kind(pk);
      const auto arg = xa_dwc_pk_arg(pk);
      const auto cfa1 = xa_dwc_step_ev(al_head(in), pk, kind, al_tail(evs), all, fnlen, nullptr);
      const auto bit = xa_dw_x64_ffi_bit(arg);
      const auto exp_sp = [&]() -> AlVal {
        if (arg == int64_t{3}) {
          return int64_t{16};
        } else if (arg == int64_t{12}) {
          return int64_t{32};
        } else if (arg == int64_t{13}) {
          return int64_t{40};
        } else if (arg == int64_t{14}) {
          return int64_t{48};
        } else if (arg == int64_t{15}) {
          return int64_t{56};
        } else {
          return int64_t{-1};
        }
      }();
      const auto cm1 = [&]() -> AlVal {
        if ((kind == int64_t{1}) &&
          (p >= pro) &&
          (p < al_fx_add(pro, int64_t{10})) &&
          (!(bit == int64_t{0})) &&
          (xa_dwc_st_sp(cfa1) == exp_sp)) {
          return (al_tail(in) | bit);
        } else if ((kind == int64_t{2}) && (!(bit == int64_t{0}))) {
          return (al_tail(in) & (bit ^ int64_t{31}));
        } else {
          return al_tail(in);
        }
      }();
      const auto out = al_cons(cfa1, cm1);
      const auto rec = xa_dw_x64_ffi_edge(pending, al_head(evs), fnlen, p, out);
      const auto cur2 = [&]() -> AlVal {
        if (al_truthy(xa_dwc_path_end_p(kind))) {
          return nullptr;
        } else if (kind == int64_t{18}) {
          return al_cons(xa_dwc_st_weak(cfa1), cm1);
        } else {
          return out;
        }
      }();
      return xa_dw_x64_ffi_sweep(
        al_tail(pts),
        al_tail(evs),
        all,
        al_head(rec),
        fnlen,
        pro,
        cur2,
        rule,
        cm,
        al_if(al_truthy(moved), [&]() { return p; }, [&]() { return loc; }),
        body2,
        al_or(changed, [&]() -> AlVal { return al_tail(rec); }),
        ops2
      );
    }
  }
}

/// Fixed-point wrapper for `xa-dw-x64-ffi-sweep` (at most `left` iterations).
[[nodiscard]] AlVal xa_dw_x64_ffi_fix(auto pts, auto evs, auto pending, auto fnlen, auto pro, auto seed, auto left) {
  const auto r = xa_dw_x64_ffi_sweep(
    pts,
    evs,
    evs,
    pending,
    fnlen,
    pro,
    seed,
    xa_dwc_rule_entry(nullptr),
    int64_t{0},
    int64_t{0},
    seed,
    nullptr,
    nullptr
  );
  if (!al_truthy(al_at_c<2>(r))) {
    if (al_is_null(al_at_c<0>(r))) {
      return al_list(int64_t{0});
    } else {
      return al_at_c<0>(r);
    }
  } else if (left <= int64_t{0}) {
    return nullptr;
  } else {
    return xa_dw_x64_ffi_fix(
      pts,
      evs,
      al_at_c<1>(r),
      fnlen,
      pro,
      seed,
      al_fx_sub(left, int64_t{1})
    );
  }
}

/// Reversed CFI instructions for an x86-64 `export-c` / `ffi-callback` wrapper `[off, off+fnlen)`, or nil if not one.
[[nodiscard]] AlVal xa_dw_x64_ffi_fn_ops(auto s, auto off, auto fnlen) {
  const auto dec = xa_dwc_fn_decode(s, off, al_fx_add(off, fnlen), off, nullptr, nullptr);
  const auto evs = al_if(al_truthy(al_head(dec)), [&]() { return al_reverse(al_tail(dec)); }, [&]() { return nullptr; });
  const auto pro = al_if(al_is_null(evs), [&]() { return int64_t{-1}; }, [&]() { return xa_dw_x64_ffi_find_pro(s, off, fnlen, evs); });
  if (pro < int64_t{0}) {
    return nullptr;
  } else {
    const auto tgts = xa_dwc_dedup(
      xa_dwc_isort(xa_dwc_fn_targets(evs, fnlen, nullptr, nullptr)),
      int64_t{-1},
      nullptr
    );
    if (!(al_truthy(xa_dwc_fn_check_targets(s, off, al_fx_add(off, fnlen), off, tgts, nullptr)))) {
      return nullptr;
    } else {
      const auto pts = xa_dwc_dedup(
        xa_dwc_merge_asc(
          al_cons(int64_t{0}, xa_dwc_ev_points(evs, fnlen, nullptr)),
          tgts,
          nullptr
        ),
        int64_t{-1},
        nullptr
      );
      return xa_dw_x64_ffi_fix(
        pts,
        evs,
        AlMap{},
        fnlen,
        pro,
        al_cons(xa_dwc_st_entry(), int64_t{0}),
        int64_t{8}
      );
    }
  }
}

/// Reversed CFI instructions for one function, using FFI C callee-saved CFI for `export-c` / `ffi-callback` wrappers;
/// a precomputed op list in the seed slot (a Wave 4A-1 leaf fast body's descriptor-driven CFI) is used as is.
[[nodiscard]] AlVal xa_dw_fn_ops(auto s, auto off, auto fnlen, auto seed_kind, auto a64) {
  if (al_is_pair(seed_kind)) {
    return seed_kind;
  } else if ((seed_kind == int64_t{0}) && (fnlen > int64_t{0})) {
    const auto ffi = al_if(al_truthy(a64), [&]() { return xa_dwa_ffi_fn_ops(s, off, fnlen); }, [&]() { return xa_dw_x64_ffi_fn_ops(s, off, fnlen); });
    if (!al_is_null(ffi)) {
      return ffi;
    } else {
      return xa_dwc_fn_ops(s, off, fnlen, seed_kind, a64);
    }
  } else {
    return xa_dwc_fn_ops(s, off, fnlen, seed_kind, a64);
  }
}

/// Build `.debug_frame` FDEs using `xa-dw-fn-ops`: `#(fde-bytes count failed relocs)`.
[[nodiscard]] AlVal xa_dw_frames_loop(auto s, auto base, auto funcs, auto pos, auto acc, auto rel, auto nf, auto nbad, auto a64) {
  if (al_is_null(funcs)) {
    return std::vector<AlVal>{
      al_if(al_is_null(acc), [&]() { return ""; }, [&]() { return al_bytes_concat(al_reverse(acc)); }),
      nf,
      nbad,
      al_reverse(rel),
    };
  } else {
    const auto f = al_head(funcs);
    const auto off = al_nth(int64_t{0}, f);
    const auto flen = al_nth(int64_t{1}, f);
    const auto ops = al_if((flen <= int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_dw_fn_ops(s, off, flen, al_nth(int64_t{2}, f), a64); });
    if (al_is_null(ops)) {
      return xa_dw_frames_loop(
        s,
        base,
        al_tail(funcs),
        pos,
        acc,
        rel,
        nf,
        al_if((flen <= int64_t{0}), [&]() { return nbad; }, [&]() { return al_fx_add(nbad, int64_t{1}); }),
        a64
      );
    } else {
      const auto fde = xa_dwc_fde(al_fx_add(base, off), flen, ops);
      return xa_dw_frames_loop(
        s,
        base,
        al_tail(funcs),
        al_fx_add(pos, al_len(fde)),
        al_cons(fde, acc),
        al_cons(al_cons(al_fx_add(pos, int64_t{8}), off), rel),
        al_fx_add(nf, int64_t{1}),
        nbad,
        a64
      );
    }
  }
}

/// Assemble `.debug_frame` (including C callee-saved CFI for FFI wrappers): `#(section fde-count failed-count loc-relocs)`.
[[nodiscard]] AlVal xa_dw_debug_frame(auto s, auto base, auto funcs, auto a64) {
  const auto cie = xa_dwc_cie(a64);
  const auto r = xa_dw_frames_loop(
    s,
    base,
    funcs,
    al_len(cie),
    nullptr,
    nullptr,
    int64_t{0},
    int64_t{0},
    a64
  );
  return std::vector<AlVal>{
    al_bytes_concat(al_list(cie, al_at_c<0>(r))),
    al_at_c<1>(r),
    al_at_c<2>(r),
    al_at_c<3>(r),
  };
}

/// Assemble `.eh_frame` CIE (version 1, augmentation `"zR"`, FDE encoding `DW_EH_PE_pcrel | DW_EH_PE_sdata4` = 0x1b).
[[nodiscard]] AlVal xa_dw_eh_cie(auto a64) {
  const auto body = al_reverse([&]() -> AlVal {
    if (al_truthy(a64)) {
      return al_list(
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{1},
        int64_t{122},
        int64_t{82},
        int64_t{0},
        int64_t{4},
        int64_t{120},
        int64_t{30},
        int64_t{1},
        int64_t{27},
        int64_t{12},
        int64_t{31},
        int64_t{0},
        int64_t{8},
        int64_t{30}
      );
    } else {
      return al_list(
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{1},
        int64_t{122},
        int64_t{82},
        int64_t{0},
        int64_t{1},
        int64_t{120},
        int64_t{16},
        int64_t{1},
        int64_t{27},
        int64_t{12},
        int64_t{7},
        int64_t{8},
        int64_t{144},
        int64_t{1}
      );
    }
  }());
  const auto n = al_fx_add(int64_t{4}, al_len(body));
  const auto padded = xa_dwc_pad8(n, body);
  const auto total = al_fx_add(n, al_fx_sub(al_len(padded), al_len(body)));
  return xa_dwc_bytes(al_append(padded, xa_dwc_uint(al_fx_sub(total, int64_t{4}), int64_t{4}, nullptr)));
}

/// One `.eh_frame` FDE (self-relative `cie-ptr`, 4-byte PC-relative `pc_begin` zeroed for RELA, 4-byte `flen`, aug len 0).
[[nodiscard]] AlVal xa_dw_eh_fde(auto cie_ptr, auto flen, auto ops) {
  const auto n = al_fx_add(int64_t{17}, al_len(ops));
  const auto pad = (al_fx_sub(int64_t{8}, (n & int64_t{7})) & int64_t{7});
  const auto hdr = xa_dwc_uint(
    int64_t{0},
    int64_t{1},
    xa_dwc_uint(
      flen,
      int64_t{4},
      xa_dwc_uint(
        int64_t{0},
        int64_t{4},
        xa_dwc_uint(
          cie_ptr,
          int64_t{4},
          xa_dwc_uint(al_fx_sub(al_fx_add(n, pad), int64_t{4}), int64_t{4}, nullptr)
        )
      )
    )
  );
  return xa_dwc_bytes(xa_dwc_pad8(n, al_append(ops, hdr)));
}

/// Build `.eh_frame` FDEs using `xa-dw-fn-ops`: `#(fde-bytes count failed pc32-relocs)`.
[[nodiscard]] AlVal xa_dw_eh_frames_loop(auto s, auto funcs, auto pos, auto acc, auto rel, auto nf, auto nbad, auto a64) {
  if (al_is_null(funcs)) {
    return std::vector<AlVal>{
      al_if(al_is_null(acc), [&]() { return ""; }, [&]() { return al_bytes_concat(al_reverse(acc)); }),
      nf,
      nbad,
      al_reverse(rel),
    };
  } else {
    const auto f = al_head(funcs);
    const auto off = al_nth(int64_t{0}, f);
    const auto flen = al_nth(int64_t{1}, f);
    const auto ops = al_if((flen <= int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_dw_fn_ops(s, off, flen, al_nth(int64_t{2}, f), a64); });
    if (al_is_null(ops)) {
      return xa_dw_eh_frames_loop(
        s,
        al_tail(funcs),
        pos,
        acc,
        rel,
        nf,
        al_if((flen <= int64_t{0}), [&]() { return nbad; }, [&]() { return al_fx_add(nbad, int64_t{1}); }),
        a64
      );
    } else {
      const auto fde = xa_dw_eh_fde(al_fx_add(pos, int64_t{4}), flen, ops);
      return xa_dw_eh_frames_loop(
        s,
        al_tail(funcs),
        al_fx_add(pos, al_len(fde)),
        al_cons(fde, acc),
        al_cons(al_list(al_fx_add(pos, int64_t{8}), int64_t{2}, al_sym("text"), off), rel),
        al_fx_add(nf, int64_t{1}),
        nbad,
        a64
      );
    }
  }
}

/// Assemble `.eh_frame` for ELF64 relocatable objects (Linux and Android): `#(section fde-count failed-count pc32-relocs)`.
[[nodiscard]] AlVal xa_dw_eh_frame(auto s, auto funcs, auto a64) {
  const auto cie = xa_dw_eh_cie(a64);
  const auto r = xa_dw_eh_frames_loop(
    s,
    funcs,
    al_len(cie),
    nullptr,
    nullptr,
    int64_t{0},
    int64_t{0},
    a64
  );
  return std::vector<AlVal>{
    al_bytes_concat(al_list(cie, al_at_c<0>(r))),
    al_at_c<1>(r),
    al_at_c<2>(r),
    al_at_c<3>(r),
  };
}

/// Section list of a `-g` static ELF: headers over the image's .text/.data/.bss, then the DWARF sections `dw`
/// (`#(info line ranges aranges)`), CFI, `.symtab`/`.strtab` and `.shstrtab` (filled in by `xa-dw-assemble`).
/// `lay` is `#(code-off code-end data-off data-size data-memsize data-vaddr)`, vbase 0x400000.
[[nodiscard]] AlVal xa_dw_elf_sections(auto lay, auto dw, auto fs, auto frames) {
  const auto codeoff = al_at_c<0>(lay);
  const auto dataoff = al_at_c<2>(lay);
  const auto datasz = al_at_c<3>(lay);
  const auto dva = al_at_c<5>(lay);
  const auto vb = int64_t{4194304};
  const auto syms = xa_dw_fn_syms(fs, nullptr);
  const auto st = xa_dw_symtab(
    syms,
    int64_t{1},
    int64_t{1},
    al_list(xa_dw_zeros(int64_t{24})),
    al_list(xa_dw_u8(int64_t{0}))
  );
  return al_list(
    xa_dw_sec(
      "",
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      nullptr
    ),
    xa_dw_sec(
      ".text",
      int64_t{1},
      int64_t{6},
      al_fx_add(vb, codeoff),
      codeoff,
      al_fx_sub(al_at_c<1>(lay), codeoff),
      int64_t{0},
      int64_t{0},
      int64_t{32},
      int64_t{0},
      nullptr
    ),
    xa_dw_sec(
      ".data",
      int64_t{1},
      int64_t{3},
      dva,
      dataoff,
      datasz,
      int64_t{0},
      int64_t{0},
      int64_t{16},
      int64_t{0},
      nullptr
    ),
    xa_dw_sec(
      ".bss",
      int64_t{8},
      int64_t{3},
      al_fx_add(dva, datasz),
      al_fx_add(dataoff, datasz),
      al_fx_sub(al_at_c<4>(lay), datasz),
      int64_t{0},
      int64_t{0},
      int64_t{16},
      int64_t{0},
      nullptr
    ),
    xa_dw_sec(
      ".debug_abbrev",
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{1},
      int64_t{0},
      xa_dw_abbrev()
    ),
    xa_dw_sec(
      ".debug_info",
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{1},
      int64_t{0},
      al_at_c<0>(dw)
    ),
    xa_dw_sec(
      ".debug_line",
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{1},
      int64_t{0},
      al_at_c<1>(dw)
    ),
    xa_dw_sec(
      ".debug_ranges",
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{1},
      int64_t{0},
      al_at_c<2>(dw)
    ),
    xa_dw_sec(
      ".debug_aranges",
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{1},
      int64_t{0},
      al_at_c<3>(dw)
    ),
    xa_dw_sec(
      ".debug_frame",
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{8},
      int64_t{0},
      frames
    ),
    xa_dw_sec(
      ".debug_loc",
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{1},
      int64_t{0},
      al_at_c<4>(dw)
    ),
    xa_dw_sec(
      ".debug_str",
      int64_t{1},
      int64_t{48},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{1},
      int64_t{1},
      al_at_c<5>(dw)
    ),
    xa_dw_sec(
      ".symtab",
      int64_t{2},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{13},
      al_fx_add(al_len(syms), int64_t{1}),
      int64_t{8},
      int64_t{24},
      al_head(st)
    ),
    xa_dw_sec(
      ".strtab",
      int64_t{3},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{1},
      int64_t{0},
      al_tail(st)
    ),
    xa_dw_sec(
      ".shstrtab",
      int64_t{3},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{1},
      int64_t{0},
      ""
    )
  );
}

/// Build the `-g` ELF from a capture: the unchanged image (its header's section-table fields aside) followed by the
/// debug sections. `dbg` is `(comp-dir (program-sources ...) (runtime-sources ...) ((old . new) ...) runtime-root)`,
/// main program source first (see `xa-dw-display`); `a64` selects AArch64 code (CFI decoder and registers).
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xa_dwarf_elf_from_capture(auto cap, auto dbg, auto a64) {
  const auto parts = al_at_c<1>(cap);
  const auto funs = al_at_c<2>(cap);
  const auto usrcs = al_nth(int64_t{1}, dbg);
  const auto rsrcs = al_nth(int64_t{2}, dbg);
  const auto img = xa_dw_flatten(al_tail(al_at_c<0>(parts)), nullptr, int64_t{0}, nullptr);
  const auto tbl = al_at_c<1>(parts);
  const auto codeoff = al_if(al_truthy(al_at_c<6>(parts)), [&]() { return xa_elf_air_jit_code_off(); }, [&]() { return xa_elf_code_off(); });
  const auto lo = al_fx_add(int64_t{4194304}, codeoff);
  const auto hi = al_fx_add(int64_t{4194304}, al_at_c<2>(parts));
  const auto lmap = xa_dw_code_labels(al_map_keys(tbl), tbl, lo, hi, AlMap{});
  const auto sc = xa_dw_scan_sources(usrcs);
  const auto ctx = std::vector<AlVal>{
    lmap,
    xa_dw_fid_names(
      al_if(al_is_null(funs), [&]() { return nullptr; }, [&]() { return al_map_keys(funs); }),
      funs,
      AlMap{}
    ),
    xa_dw_lam_owners(al_map_keys(tbl), AlMap{}),
    al_at_c<0>(sc),
    al_at_c<1>(sc),
    xa_dw_scan_rt_sources(rsrcs, int64_t{1}, AlMap{}, a64),
    al_fx_add(al_len(rsrcs), int64_t{1}),
  };
  const auto fs = xa_dw_fill_lines(
    xa_dw_fn_records(xa_dwc_isort(al_map_keys(lmap)), hi, ctx, nullptr),
    al_at_c<2>(sc)
  );
  const auto frames = xa_dw_debug_frame(
    al_sub(img, codeoff, al_at_c<2>(parts)),
    lo,
    xa_dw_cfi_funcs(fs, lo, nullptr),
    a64
  );
  const auto disp = xa_dw_display(dbg);
  const auto ufs = xa_dw_filter_user(fs, true, nullptr);
  const auto dctx = al_if((al_len(cap) > int64_t{4}), [&]() { return al_at_c<4>(cap); }, [&]() { return nullptr; });
  const auto inl_map = al_if((al_is_vec(dctx) && (al_len(dctx) > int64_t{3}) && al_is_vec(al_at_c<3>(dctx))), [&]() { return al_at_c<1>(al_at_c<3>(dctx)); }, [&]() { return nullptr; });
  const auto fn_locs = al_if((al_is_vec(dctx) && (al_len(dctx) > int64_t{4})), [&]() { return al_at_c<4>(dctx); }, [&]() { return nullptr; });
  const auto vstarts = xa_dws_var_starts(al_map_keys(tbl), tbl, lo, hi, AlMap{});
  const auto jts = xa_dwl_jt_addrs(al_map_keys(tbl), tbl, lo, hi, nullptr);
  const auto inlm = xa_dws_inline_spans(tbl, inl_map, ufs, lo, hi);
  const auto va = xa_dwl_cu_all(
    ufs,
    funs,
    al_if((al_len(cap) > int64_t{3}), [&]() { return al_at_c<3>(cap); }, [&]() { return nullptr; }),
    img,
    int64_t{4194304},
    fn_locs,
    vstarts,
    jts,
    a64,
    nullptr,
    AlMap{},
    AlMap{},
    int64_t{0},
    nullptr,
    nullptr
  );
  const auto uext = std::vector<AlVal>{
    al_at_c<0>(va),
    al_at_c<1>(va),
    inlm,
    al_at_c<0>(sc),
    al_at_c<2>(va),
    xa_dw_scan_structs(usrcs),
  };
  const auto dw = xa_dw_debug_sections(
    ufs,
    xa_dws_label_rows(tbl, lo, hi),
    uext,
    al_at_c<1>(disp),
    xa_dw_filter_user(fs, nullptr, nullptr),
    al_append(al_at_c<3>(disp), al_list("<alien-runtime>")),
    al_at_c<0>(disp),
    al_at_c<2>(disp)
  );
  const auto lay = std::vector<AlVal>{
    codeoff,
    al_at_c<2>(parts),
    al_at_c<3>(parts),
    al_at_c<4>(parts),
    al_at_c<5>(parts),
    al_if((al_len(parts) > int64_t{7}), [&]() { return al_at_c<7>(parts); }, [&]() { return al_fx_add(int64_t{4194304}, al_at_c<3>(parts)); }),
  };
  return xa_dw_assemble(img, xa_dw_elf_sections(lay, dw, fs, al_at_c<0>(frames)));
}

/// `-g` twin of `xa-compile-air-m4b-elf-full-prof`: compiles exactly as it does, with the module flagged `:dbg`,
/// then appends DWARF 4 debug info, CFI and a symbol table to the unchanged image. `dbg` is the source description
/// of `xa-dwarf-elf-from-capture`; the result is the finished ELF as one byte string.
// effects: (!jit !io !fs-ro !try)
[[nodiscard]] AlVal xa_compile_air_m4b_elf_dbg(auto forms, auto caps_str, auto shk, auto prof, auto pure, auto o2, auto contracts, auto trace_fn, auto dbg) {
  const auto hd = xa_air_prep_cmod_head(
    forms,
    caps_str,
    shk,
    prof,
    pure,
    o2,
    contracts,
    trace_fn,
    true,
    xa_air_cli_tc_mode(),
    nullptr,
    nullptr,
    nullptr
  );
  const auto mod1c = xa_cmod_upd(al_at_c<0>(hd), al_sym(":dbg"), xa_dws_ctx(al_nth(int64_t{1}, dbg)));
  const auto cap = xa_air_m4b_elf_from_prep(mod1c, al_at_c<1>(hd), o2, prof);
  if (al_is_vec(cap) && al_eq(al_at_c<0>(cap), al_sym("xa-dwarf-capture"))) {
    return xa_dwarf_elf_from_capture(cap, dbg, nullptr);
  } else {
    throw std::runtime_error(al_str("-g: internal error: the M4b pipeline dropped the debug-info request"));
  }
}

