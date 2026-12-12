// [Alien pure view (cpp) | 49 fns, 0 structs | 0 effectful]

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
template <typename X, typename C> inline bool al_member(const X& x, const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    for (const auto& e : xs) { if (al_equal(x, e)) return true; }
    return false;
  } else { (void)x; (void)xs; return false; }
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

[[nodiscard]] AlVal xa_be_leaf_mir_br_lbl(auto ins, auto isa);
[[nodiscard]] AlVal xa_be_leaf_prefix_wl(auto code, auto isa, auto bail, auto lbls, auto wl, auto st);
[[nodiscard]] AlVal xa_be_leaf_prefix_blk(auto code, auto isa, auto bail, auto lbls, auto i, auto tin, auto wl);
[[nodiscard]] AlVal xa_be_x64_leaf_wpreds(auto code, auto lbls, auto preds, auto js, auto fp, auto cur, auto sar_p, auto w, auto zin, auto seen, auto fuel);
[[nodiscard]] AlVal xa_be_x64_leaf_zwalk(auto code, auto preds, auto p, auto r, auto zin, auto seen, auto fuel);
[[nodiscard]] AlVal xa_be_x64_leaf_zpreds(auto code, auto preds, auto js, auto fp, auto r, auto zin, auto seen, auto fuel);
[[nodiscard]] AlVal xa_be_x64_leaf_zdef(auto code, auto preds, auto q, auto ins, auto op, auto r, auto zin, auto seen, auto f1, auto h);
[[nodiscard]] AlVal xa_be_x64_leaf_bwalk(auto code, auto preds, auto p, auto cur, auto loc, auto ex, auto dirty, auto seen, auto fuel);
[[nodiscard]] AlVal xa_be_x64_leaf_bpreds(auto code, auto preds, auto js, auto fp, auto cur, auto loc, auto ex, auto dirty, auto seen, auto fuel);
[[nodiscard]] AlVal xa_be_x64_leaf_chain_src(auto ins, auto cur, auto loc);
[[nodiscard]] AlVal xa_be_x64_leaf_copy_into_loc_p(auto ins, auto cur, auto loc);
[[nodiscard]] AlVal xa_be_x64_leaf_slot_written_p(auto ins, auto off);
[[nodiscard]] AlVal xa_be_x64_leaf_loc_written_p(auto ins, auto loc);
[[nodiscard]] AlVal xa_be_x64_leaf_div_clobber_p(auto p, auto loc, auto ex);
[[nodiscard]] AlVal xa_be_x64_leaf_ex_at_p(auto ex, auto p);
[[nodiscard]] AlVal xa_be_x64_leaf_rdx_shadow_p(auto p, auto loc, auto ex);
[[nodiscard]] AlVal xa_be_x64_leaf_in_shadow_p(auto ex, auto p);
[[nodiscard]] AlVal xa_be_x64_leaf_guard_pair(auto code, auto j1, auto j2, auto rd);
[[nodiscard]] AlVal xa_be_x64_leaf_guard_div_p(auto code, auto j, auto rd);
[[nodiscard]] AlVal xa_be_x64_leaf_guard_min(auto code, auto j);
[[nodiscard]] AlVal xa_be_x64_leaf_min_reach(auto code, auto lbls, auto d, auto i);
[[nodiscard]] AlVal xa_be_x64_leaf_reach_wl(auto code, auto lbls, auto i, auto wl, auto seen);
[[nodiscard]] AlVal xa_be_x64_leaf_succs(auto code, auto lbls, auto q);
[[nodiscard]] AlVal xa_be_x64_leaf_rdx_kill_p(auto ins);
[[nodiscard]] AlVal xa_be_x64_leaf_div_scan(auto code, auto lbls, auto preds, auto i, auto wits, auto zin, auto done);

/// May x86-64 MIR instruction ins write OR leave undefined any EFLAGS bit? An explicit allowlist of non-writers
/// answers nil; every other opcode (every shift and rotate with any count form, ALU, compare, test, multiply,
/// divide, bit scan, ucomisd, call, syscall, and any unknown or future opcode) answers t. Labels are not classified.
[[nodiscard]] AlVal xa_be_x64_leaf_flags_may_write_p(auto ins) {
  const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
  return (!(al_is_int(op) &&
    al_truthy(xa_be_x64_leaf_in_p(
      op,
      sexp(
        int64_t{1},
        int64_t{2},
        int64_t{3},
        int64_t{4},
        int64_t{14},
        int64_t{16},
        int64_t{38},
        int64_t{39},
        int64_t{40},
        int64_t{41},
        int64_t{42},
        int64_t{43},
        int64_t{44},
        int64_t{45},
        int64_t{51},
        int64_t{52},
        int64_t{56},
        int64_t{62},
        int64_t{76},
        int64_t{79},
        int64_t{80},
        int64_t{94},
        int64_t{95},
        int64_t{96},
        int64_t{114},
        int64_t{115},
        int64_t{120},
        int64_t{135},
        int64_t{136},
        int64_t{138},
        int64_t{140},
        int64_t{141},
        int64_t{142},
        int64_t{143},
        int64_t{144},
        int64_t{145},
        int64_t{148},
        int64_t{187},
        int64_t{188},
        int64_t{196},
        int64_t{197},
        int64_t{207},
        int64_t{245},
        int64_t{246},
        int64_t{247},
        int64_t{248}
      )
    ))));
}

/// May AArch64 MIR instruction ins write OR leave undefined any NZCV bit? Explicit non-writer allowlist (literal
/// opcode names, never a suffix match); `adds-*`, `subs-*`, `cmp-*`, `cmn-*`, `tst-*` (including `tst-bm` and
/// `tst-bm0`), `ccmp-i`, `fcmp-d`, every multiply / divide, every call and every unknown op answer t.
[[nodiscard]] AlVal xa_be_a64_leaf_nzcv_may_write_p(auto ins) {
  const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
  return (!(al_is_sym(op) &&
    al_truthy(xa_be_x64_leaf_in_p(
      op,
      sexp(
        al_sym("nop"),
        al_sym("movz"),
        al_sym("movn"),
        al_sym("movk"),
        al_sym("mov-rr"),
        al_sym("neg-r"),
        al_sym("mvn-r"),
        al_sym("clz"),
        al_sym("rbit"),
        al_sym("rev"),
        al_sym("rev32"),
        al_sym("add-i"),
        al_sym("sub-i"),
        al_sym("add-i12"),
        al_sym("sub-i12"),
        al_sym("ror-i32"),
        al_sym("ubfm"),
        al_sym("sbfm"),
        al_sym("and-bm"),
        al_sym("orr-bm"),
        al_sym("eor-bm"),
        al_sym("and-bm0"),
        al_sym("orr-bm0"),
        al_sym("eor-bm0"),
        al_sym("add-r"),
        al_sym("sub-r"),
        al_sym("and-r"),
        al_sym("bic-r"),
        al_sym("orr-r"),
        al_sym("orn-r"),
        al_sym("eor-r"),
        al_sym("add-r-lsl"),
        al_sym("add-r-lsr"),
        al_sym("add-r-asr"),
        al_sym("sub-r-lsl"),
        al_sym("sub-r-lsr"),
        al_sym("sub-r-asr"),
        al_sym("and-r-lsl"),
        al_sym("and-r-lsr"),
        al_sym("and-r-asr"),
        al_sym("orr-r-lsl"),
        al_sym("orr-r-lsr"),
        al_sym("orr-r-asr"),
        al_sym("eor-r-lsl"),
        al_sym("eor-r-lsr"),
        al_sym("eor-r-asr"),
        al_sym("lslv"),
        al_sym("lsrv"),
        al_sym("asrv"),
        al_sym("rorv"),
        al_sym("rorv32"),
        al_sym("csel"),
        al_sym("csinc"),
        al_sym("csinv"),
        al_sym("csneg"),
        al_sym("cset"),
        al_sym("ldr-x"),
        al_sym("str-x"),
        al_sym("ldr-w"),
        al_sym("str-w"),
        al_sym("ldrsw-x"),
        al_sym("ldr-h"),
        al_sym("str-h"),
        al_sym("ldrsh-x"),
        al_sym("ldr-b"),
        al_sym("str-b"),
        al_sym("ldrsb-x"),
        al_sym("ldr-d"),
        al_sym("str-d"),
        al_sym("ldr-s"),
        al_sym("str-s"),
        al_sym("ldur-x"),
        al_sym("stur-x"),
        al_sym("ldur-w"),
        al_sym("stur-w"),
        al_sym("ldursw-x"),
        al_sym("ldur-h"),
        al_sym("stur-h"),
        al_sym("ldursh-x"),
        al_sym("ldur-b"),
        al_sym("stur-b"),
        al_sym("ldursb-x"),
        al_sym("ldur-d"),
        al_sym("stur-d"),
        al_sym("ldur-s"),
        al_sym("stur-s"),
        al_sym("ldr-rx"),
        al_sym("str-rx"),
        al_sym("ldr-rw"),
        al_sym("str-rw"),
        al_sym("ldr-rh"),
        al_sym("str-rh"),
        al_sym("ldr-rb"),
        al_sym("str-rb"),
        al_sym("ldrsw-rx"),
        al_sym("ldrsh-rx"),
        al_sym("ldrsb-rx"),
        al_sym("ldr-rd"),
        al_sym("str-rd"),
        al_sym("ldr-rs"),
        al_sym("str-rs"),
        al_sym("ldp-off"),
        al_sym("stp-off"),
        al_sym("fcvt-ds"),
        al_sym("fcvt-sd")
      )
    ))));
}

/// Index every label of the code vector: label -> instruction index.
[[nodiscard]] AlVal xa_be_leaf_mir_labels(auto code, auto i, auto lbl_op, auto m) {
  if (i >= al_len(code)) {
    return m;
  } else {
    const auto ins = al_vec_ref(code, i);
    return xa_be_leaf_mir_labels(
      code,
      al_fx_add(i, int64_t{1}),
      lbl_op,
      al_if((al_is_pair(ins) && al_equal(al_head(ins), lbl_op)), [&]() { return al_put(m, al_nth(int64_t{1}, ins), i); }, [&]() { return m; })
    );
  }
}

/// Map every label to the list of indices of the branches naming it (tpos-fn gives a branch's label position).
[[nodiscard]] AlVal xa_be_leaf_mir_preds(auto code, auto i, auto isa, auto m) {
  if (i >= al_len(code)) {
    return m;
  } else {
    const auto ins = al_vec_ref(code, i);
    const auto l = xa_be_leaf_mir_br_lbl(ins, isa);
    return xa_be_leaf_mir_preds(
      code,
      al_fx_add(i, int64_t{1}),
      isa,
      al_if(al_is_null(l), [&]() { return m; }, [&]() { return al_put(m, l, al_cons(i, al_if(al_has(m, l), [&]() { return al_get(m, l); }, [&]() { return nullptr; }))); })
    );
  }
}

/// The label a direct branch names, or nil (x86-64 `jcc`/`jmp`; AArch64 `b`, `bcond`, `cbz`/`cbnz`, `tbz`/`tbnz`).
[[nodiscard]] AlVal xa_be_leaf_mir_br_lbl(auto ins, auto isa) {
  if (!al_is_pair(ins)) {
    return nullptr;
  } else if (al_equal(isa, "x86-64")) {
    if (al_truthy(xa_be_x64_leaf_in_p(al_head(ins), sexp(int64_t{5}, int64_t{6})))) {
      return al_nth(int64_t{2}, ins);
    } else if (al_truthy(xa_be_x64_leaf_in_p(al_head(ins), sexp(int64_t{7}, int64_t{8})))) {
      return al_nth(int64_t{1}, ins);
    } else {
      return nullptr;
    }
  } else if (al_eq(al_head(ins), al_sym("b"))) {
    return al_nth(int64_t{1}, ins);
  } else if (al_truthy(xa_be_x64_leaf_in_p(al_head(ins), sexp(al_sym("bcond"), al_sym("cbz"), al_sym("cbnz"))))) {
    return al_nth(int64_t{2}, ins);
  } else if (al_truthy(xa_be_x64_leaf_in_p(al_head(ins), sexp(al_sym("tbz"), al_sym("tbnz"))))) {
    return al_nth(int64_t{3}, ins);
  } else {
    return nullptr;
  }
}

/// True when instruction ins ends straight-line flow (no fallthrough): x86-64 `ret`/`jmp`, AArch64 `ret`/`b`.
[[nodiscard]] AlVal xa_be_leaf_mir_term_p(auto ins, auto isa) {
  return al_and(
    al_is_pair(ins),
    [&]() -> AlVal {
      return al_if(al_equal(isa, "x86-64"), [&]() { return xa_be_x64_leaf_in_p(al_head(ins), sexp(int64_t{21}, int64_t{7}, int64_t{8})); }, [&]() { return xa_be_x64_leaf_in_p(al_head(ins), sexp(al_sym("ret"), al_sym("b"))); });
    }
  );
}

/// True when ins is alignment padding (x86-64 `align16` forms).
[[nodiscard]] AlVal xa_be_leaf_mir_pad_p(auto ins) {
  return al_and(
    al_is_pair(ins),
    [&]() -> AlVal {
      return xa_be_x64_leaf_in_p(al_head(ins), sexp(int64_t{51}, int64_t{191}));
    }
  );
}

/// Index of the instruction before i that can fall through into i (skipping padding), or -1 when none does.
[[nodiscard]] AlVal xa_be_leaf_mir_fall_pred(auto code, auto i, auto isa) {
  if (i < int64_t{1}) {
    return int64_t{-1};
  } else if (al_truthy(xa_be_leaf_mir_pad_p(al_vec_ref(code, al_fx_sub(i, int64_t{1}))))) {
    return xa_be_leaf_mir_fall_pred(code, al_fx_sub(i, int64_t{1}), isa);
  } else if (al_truthy(xa_be_leaf_mir_term_p(al_vec_ref(code, al_fx_sub(i, int64_t{1})), isa))) {
    return int64_t{-1};
  } else {
    return al_fx_sub(i, int64_t{1});
  }
}

/// True when x86-64 MIR ins is legal in a prefix range: GPR ALU / move / flag / shift, bswap, bsf/bsr, mul/imul,
/// cqo, labels, padding, control flow, and the whitelisted GPR spill / reload of a private rbp slot (the clone body
/// reaches rbp only through descriptor spill slots). Any FPR/SIMD use, other memory access (rt_val_t too), division,
/// feature-gated `popcnt`/`tzcnt`, or unknown opcode is NON_PRE.
[[nodiscard]] AlVal xa_be_x64_leaf_pre_ins_p(auto ins) {
  return al_and(
    al_is_pair(ins),
    [&]() -> AlVal {
      return al_or(
        xa_be_x64_leaf_in_p(
          al_head(ins),
          sexp(
            int64_t{0},
            int64_t{1},
            int64_t{4},
            int64_t{5},
            int64_t{6},
            int64_t{7},
            int64_t{8},
            int64_t{10},
            int64_t{11},
            int64_t{12},
            int64_t{13},
            int64_t{14},
            int64_t{21},
            int64_t{22},
            int64_t{23},
            int64_t{24},
            int64_t{25},
            int64_t{26},
            int64_t{27},
            int64_t{28},
            int64_t{29},
            int64_t{30},
            int64_t{31},
            int64_t{32},
            int64_t{33},
            int64_t{34},
            int64_t{35},
            int64_t{36},
            int64_t{37},
            int64_t{51},
            int64_t{52},
            int64_t{56},
            int64_t{57},
            int64_t{58},
            int64_t{61},
            int64_t{62},
            int64_t{63},
            int64_t{64},
            int64_t{67},
            int64_t{76},
            int64_t{77},
            int64_t{78},
            int64_t{137},
            int64_t{138},
            int64_t{139},
            int64_t{140},
            int64_t{141},
            int64_t{145},
            int64_t{148},
            int64_t{163},
            int64_t{183},
            int64_t{191},
            int64_t{207}
          )
        ),
        [&]() -> AlVal {
          return ((al_equal(al_head(ins), int64_t{2}) && al_equal(al_nth(int64_t{2}, ins), int64_t{5})) ||
            (al_equal(al_head(ins), int64_t{3}) && al_equal(al_nth(int64_t{1}, ins), int64_t{5})));
        }
      );
    }
  );
}

/// True when AArch64 MIR ins is legal in a prefix range: GPR ALU / move / flag ops, rbit, clz, rev, smulh / umulh,
/// mul / madd / msub, labels and control flow. FP, memory, division and every unknown op are NON_PRE.
[[nodiscard]] AlVal xa_be_a64_leaf_pre_ins_p(auto ins) {
  return al_and(
    al_is_pair(ins),
    [&]() -> AlVal {
      return xa_be_x64_leaf_in_p(
        al_head(ins),
        sexp(
          al_sym("lbl"),
          al_sym("nop"),
          al_sym("ret"),
          al_sym("b"),
          al_sym("bcond"),
          al_sym("cbz"),
          al_sym("cbnz"),
          al_sym("tbz"),
          al_sym("tbnz"),
          al_sym("movz"),
          al_sym("movn"),
          al_sym("movk"),
          al_sym("mov-rr"),
          al_sym("neg-r"),
          al_sym("mvn-r"),
          al_sym("clz"),
          al_sym("rbit"),
          al_sym("rev"),
          al_sym("rev32"),
          al_sym("add-i"),
          al_sym("sub-i"),
          al_sym("add-i12"),
          al_sym("sub-i12"),
          al_sym("ror-i32"),
          al_sym("ror-i64"),
          al_sym("ubfm"),
          al_sym("sbfm"),
          al_sym("and-bm"),
          al_sym("orr-bm"),
          al_sym("eor-bm"),
          al_sym("and-bm0"),
          al_sym("orr-bm0"),
          al_sym("eor-bm0"),
          al_sym("add-r"),
          al_sym("sub-r"),
          al_sym("and-r"),
          al_sym("bic-r"),
          al_sym("orr-r"),
          al_sym("orn-r"),
          al_sym("eor-r"),
          al_sym("mul"),
          al_sym("smulh"),
          al_sym("umulh"),
          al_sym("lslv"),
          al_sym("lsrv"),
          al_sym("asrv"),
          al_sym("rorv"),
          al_sym("rorv32"),
          al_sym("madd"),
          al_sym("msub"),
          al_sym("add-r-lsl"),
          al_sym("add-r-lsr"),
          al_sym("add-r-asr"),
          al_sym("sub-r-lsl"),
          al_sym("sub-r-lsr"),
          al_sym("sub-r-asr"),
          al_sym("and-r-lsl"),
          al_sym("and-r-lsr"),
          al_sym("and-r-asr"),
          al_sym("orr-r-lsl"),
          al_sym("orr-r-lsr"),
          al_sym("orr-r-asr"),
          al_sym("eor-r-lsl"),
          al_sym("eor-r-lsr"),
          al_sym("eor-r-asr"),
          al_sym("adds-r"),
          al_sym("subs-r"),
          al_sym("adds-i"),
          al_sym("subs-i"),
          al_sym("adds-i12"),
          al_sym("subs-i12"),
          al_sym("cmp-i"),
          al_sym("cmn-i"),
          al_sym("cmp-i12"),
          al_sym("cmn-i12"),
          al_sym("tst-bm"),
          al_sym("tst-bm0"),
          al_sym("cmp-r"),
          al_sym("cmp-r-asr63"),
          al_sym("tst-r"),
          al_sym("cmp-r-lsl"),
          al_sym("cmp-r-lsr"),
          al_sym("cmp-r-asr"),
          al_sym("tst-r-lsl"),
          al_sym("tst-r-lsr"),
          al_sym("tst-r-asr"),
          al_sym("ccmp-i"),
          al_sym("csel"),
          al_sym("csinc"),
          al_sym("csinv"),
          al_sym("csneg"),
          al_sym("cset")
        )
      );
    }
  );
}

/// Forward OR fixpoint of `touched` (a NON_PRE instruction executed) over the clone CFG from the entry (index 0,
/// synthetic incoming `false`). Fails ('fail) when a branch to the bailout label is reachable with touched = t, so
/// no NON_PRE instruction is ever hoisted across a cut; returns t otherwise.
[[nodiscard]] AlVal xa_be_leaf_prefix_ok_p(auto code, auto isa, auto bail) {
  const auto lbls = xa_be_leaf_mir_labels(
    code,
    int64_t{0},
    al_if(al_equal(isa, "x86-64"), [&]() { return int64_t{0}; }, [&]() { return al_sym("lbl"); }),
    AlMap{}
  );
  return xa_be_leaf_prefix_wl(
    code,
    isa,
    bail,
    lbls,
    al_list(al_cons(int64_t{0}, nullptr)),
    AlMap{}
  );
}

/// Worklist over (index . touched) entry states; st maps a block-start index to the joined touched state seen.
[[nodiscard]] AlVal xa_be_leaf_prefix_wl(auto code, auto isa, auto bail, auto lbls, auto wl, auto st) {
  if (al_is_null(wl)) {
    return true;
  } else {
    const auto i = al_head(al_head(wl));
    const auto tin = al_tail(al_head(wl));
    const auto old = al_if(al_has(st, i), [&]() { return al_get(st, i); }, [&]() { return al_sym("none"); });
    if (al_equal(old, true) || (al_equal(old, nullptr) && al_is_null(tin))) {
      return xa_be_leaf_prefix_wl(code, isa, bail, lbls, al_tail(wl), st);
    } else {
      const auto r = xa_be_leaf_prefix_blk(
        code,
        isa,
        bail,
        lbls,
        al_fx_add(i, int64_t{1}),
        al_or(tin, [&]() -> AlVal { return al_equal(old, true); }),
        al_tail(wl)
      );
      if (al_eq(r, al_sym("fail"))) {
        return nullptr;
      } else {
        return xa_be_leaf_prefix_wl(
          code,
          isa,
          bail,
          lbls,
          r,
          al_put(st, i, al_or(tin, [&]() -> AlVal { return al_equal(old, true); }))
        );
      }
    }
  }
}

/// Walk straight-line code from i with touched state tin, pushing successor states; 'fail at a touched bailout.
[[nodiscard]] AlVal xa_be_leaf_prefix_blk(auto code, auto isa, auto bail, auto lbls, auto i, auto tin, auto wl) {
  if (i >= al_len(code)) {
    return wl;
  } else {
    const auto ins = al_vec_ref(code, i);
    const auto l = xa_be_leaf_mir_br_lbl(ins, isa);
    const auto lbl_p = (al_is_pair(ins) &&
      al_equal(al_head(ins), al_if(al_equal(isa, "x86-64"), [&]() { return int64_t{0}; }, [&]() { return al_sym("lbl"); })));
    const auto t1 = al_or(
      tin,
      [&]() -> AlVal {
        return (!(al_truthy(al_if(al_equal(isa, "x86-64"), [&]() { return xa_be_x64_leaf_pre_ins_p(ins); }, [&]() { return xa_be_a64_leaf_pre_ins_p(ins); }))));
      }
    );
    if (al_truthy(lbl_p) && (i > int64_t{0})) {
      return al_cons(al_cons(i, tin), wl);
    } else if (al_equal(l, bail) && al_truthy(tin)) {
      return al_sym("fail");
    } else if (al_truthy(xa_be_leaf_mir_term_p(ins, isa))) {
      if (al_is_null(l) || al_equal(l, bail)) {
        return wl;
      } else if (al_has(lbls, l)) {
        return al_cons(al_cons(al_get(lbls, l), tin), wl);
      } else {
        return al_sym("fail");
      }
    } else if ((!al_is_null(l)) && (!(al_equal(l, bail)))) {
      if (al_has(lbls, l)) {
        return xa_be_leaf_prefix_blk(
          code,
          isa,
          bail,
          lbls,
          al_fx_add(i, int64_t{1}),
          t1,
          al_cons(al_cons(al_get(lbls, l), tin), wl)
        );
      } else {
        return al_sym("fail");
      }
    } else {
      return xa_be_leaf_prefix_blk(code, isa, bail, lbls, al_fx_add(i, int64_t{1}), t1, wl);
    }
  }
}

/// True when x86-64 MIR ins may write GPR r (unknown opcodes write every register).
[[nodiscard]] AlVal xa_be_x64_leaf_writes_p(auto ins, auto r) {
  const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
  if (!al_is_int(op)) {
    return true;
  } else if (al_truthy(xa_be_x64_leaf_in_p(
    op,
    sexp(
      int64_t{0},
      int64_t{5},
      int64_t{6},
      int64_t{7},
      int64_t{8},
      int64_t{21},
      int64_t{51},
      int64_t{191},
      int64_t{10},
      int64_t{13},
      int64_t{22},
      int64_t{28},
      int64_t{91},
      int64_t{3},
      int64_t{39},
      int64_t{136},
      int64_t{144},
      int64_t{142},
      int64_t{41},
      int64_t{43},
      int64_t{45},
      int64_t{188},
      int64_t{248},
      int64_t{96},
      int64_t{115}
    )
  ))) {
    return nullptr;
  } else if (al_truthy(xa_be_x64_leaf_in_p(op, sexp(int64_t{63}, int64_t{64}, int64_t{65}, int64_t{66})))) {
    return ((r == int64_t{0}) || (r == int64_t{2}));
  } else if (op == int64_t{52}) {
    return (r == int64_t{2});
  } else if (al_truthy(xa_be_x64_leaf_in_p(op, sexp(int64_t{76}, int64_t{140}, int64_t{145})))) {
    return al_equal(al_nth(int64_t{2}, ins), r);
  } else if (al_truthy(xa_be_x64_leaf_in_p(
    op,
    sexp(
      int64_t{83},
      int64_t{86},
      int64_t{87},
      int64_t{88},
      int64_t{89},
      int64_t{90},
      int64_t{94},
      int64_t{95},
      int64_t{114},
      int64_t{116},
      int64_t{117},
      int64_t{152},
      int64_t{168},
      int64_t{184},
      int64_t{185},
      int64_t{195},
      int64_t{196},
      int64_t{197},
      int64_t{79},
      int64_t{92}
    )
  ))) {
    return nullptr;
  } else if (al_truthy(xa_be_x64_leaf_in_p(
    op,
    sexp(
      int64_t{1},
      int64_t{2},
      int64_t{4},
      int64_t{11},
      int64_t{12},
      int64_t{14},
      int64_t{16},
      int64_t{23},
      int64_t{24},
      int64_t{25},
      int64_t{26},
      int64_t{27},
      int64_t{29},
      int64_t{30},
      int64_t{31},
      int64_t{32},
      int64_t{33},
      int64_t{34},
      int64_t{35},
      int64_t{36},
      int64_t{37},
      int64_t{38},
      int64_t{40},
      int64_t{42},
      int64_t{44},
      int64_t{56},
      int64_t{57},
      int64_t{58},
      int64_t{61},
      int64_t{62},
      int64_t{67},
      int64_t{69},
      int64_t{77},
      int64_t{78},
      int64_t{80},
      int64_t{120},
      int64_t{135},
      int64_t{137},
      int64_t{138},
      int64_t{139},
      int64_t{141},
      int64_t{143},
      int64_t{148},
      int64_t{163},
      int64_t{183},
      int64_t{187},
      int64_t{189},
      int64_t{207},
      int64_t{245},
      int64_t{246},
      int64_t{247}
    )
  ))) {
    return al_equal(al_nth(int64_t{1}, ins), r);
  } else {
    return true;
  }
}

/// True when x86-64 ins tests 64-bit register r for zero and leaves ZF = (r == 0): `test r, r`, `cmp r, 0`, or a
/// ZF producer P writing r (64-bit add/sub/and/or/xor/neg register forms, the immediate forms with a nonzero
/// immediate, or an immediate shl/shr/sar whose count is nonzero mod 64), so ZF tests the value left in r.
[[nodiscard]] AlVal xa_be_x64_leaf_zero_test_p(auto ins, auto r) {
  const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
  if (!(al_is_int(op) && al_equal(al_nth(int64_t{1}, ins), r))) {
    return nullptr;
  } else if (op == int64_t{28}) {
    return al_equal(al_nth(int64_t{2}, ins), r);
  } else if (op == int64_t{10}) {
    return al_equal(al_nth(int64_t{2}, ins), int64_t{0});
  } else if (al_truthy(xa_be_x64_leaf_in_p(op, sexp(int64_t{23}, int64_t{24}, int64_t{25}, int64_t{26})))) {
    return true;
  } else if (al_truthy(xa_be_x64_leaf_in_p(
    op,
    sexp(int64_t{11}, int64_t{12}, int64_t{31}, int64_t{32}, int64_t{33})
  ))) {
    return (al_is_int(al_nth(int64_t{2}, ins)) && (!(al_nth(int64_t{2}, ins) == int64_t{0})));
  } else if (op == int64_t{61}) {
    return true;
  } else if (al_truthy(xa_be_x64_leaf_in_p(op, sexp(int64_t{34}, int64_t{35}, int64_t{36})))) {
    return (al_is_int(al_nth(int64_t{2}, ins)) &&
      (!((al_nth(int64_t{2}, ins) & int64_t{63}) == int64_t{0})));
  } else {
    return nullptr;
  }
}

/// The witness `(kind . val)` of AIR division name in the validator's per-division table wits (records
/// `(name kind . val)`), or nil. Only a W1 record `('w1 . u)` with a nonzero normalized word u or a W2 record
/// `('w2 . sar-p)` authorizes a MIR division; `('none . nil)`, a missing name and any other shape authorize nothing.
[[nodiscard]] AlVal xa_be_leaf_wit_of(auto wits, auto name) {
  if (al_is_null(wits) || al_is_null(name)) {
    return nullptr;
  } else if (al_is_pair(al_head(wits)) &&
    al_equal(al_head(al_head(wits)), name) &&
    al_is_pair(al_tail(al_head(wits)))) {
    const auto w = al_tail(al_head(wits));
    if ((al_eq(al_head(w), al_sym("w1")) && al_is_int(al_tail(w)) && (!(al_tail(w) == int64_t{0}))) ||
      al_eq(al_head(w), al_sym("w2"))) {
      return w;
    } else {
      return nullptr;
    }
  } else {
    return xa_be_leaf_wit_of(al_tail(wits), name);
  }
}

/// True when witness w is a W2 record (only a surviving zero test proves its division), resp. a W2 record naming the
/// one `sar 3` link of the copy chain.
[[nodiscard]] AlVal xa_be_leaf_w2_p(auto w) {
  return (al_is_pair(w) && al_eq(al_head(w), al_sym("w2")));
}

[[nodiscard]] AlVal xa_be_leaf_sar_ok_p(auto w) {
  return al_and(xa_be_leaf_w2_p(w), [&]() -> AlVal { return (!al_is_null(al_tail(w))); });
}

/// True when the normalized 64-bit word u0 of a MIR constant divisor is the nonzero AIR word of W1 witness w (a W2 or
/// missing witness never accepts a constant).
[[nodiscard]] AlVal xa_be_leaf_w1_word_ok_p(auto u0, auto w) {
  return (al_is_pair(w) &&
    al_eq(al_head(w), al_sym("w1")) &&
    al_is_int(u0) &&
    al_is_int(al_tail(w)) &&
    (!(u0 == int64_t{0})) &&
    (u0 == al_tail(w)));
}

/// W1/W2 backward walk for the divisor of ONE MIR division under that division's own witness w (Section 3.4 (a)/(d)):
/// starting just before index p with the divisor value in register cur, EVERY path must reach the proof w names and no
/// other. W1 `('w1 . u)`: only a nonzero immediate materialization whose normalized word is u (copy links only); a zero
/// test never satisfies W1 (Sol R2-H1). W2: only a zero test of the chain register whose nonzero edge leads to the
/// division with zero intervening writes (the not-taken edge of an adjacent `test/cmp; je`, or the taken edge of an
/// adjacent `test/cmp; jne`), never a constant. Copy links are `mov cur, src` and, ONLY under `('w2 . t)`, at most one
/// `sar cur, 3` whose input carries a MIR low3-zero proof on every path (`xa-be-x64-leaf-zwalk` from the tagged entry
/// registers zin): `test r, r; je bail; sar r, 3; div r` divides by zero for an unconstrained r = 1..7 (Neon R1 HIGH-1,
/// Sol R2-H1). A path reaching the clone entry, the synthetic C-call edge, fails; seen guards revisited labels.
[[nodiscard]] AlVal xa_be_x64_leaf_wwalk(auto code, auto lbls, auto preds, auto p, auto cur, auto sar_p, auto w, auto zin, auto seen, auto fuel) {
  if ((p < int64_t{0}) || (fuel <= int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(code, p);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
    if (al_equal(op, int64_t{0})) {
      const auto l = al_nth(int64_t{1}, ins);
      if (al_has(seen, l) ||
        (p == int64_t{0}) ||
        ((!(al_has(preds, l))) && (xa_be_leaf_mir_fall_pred(code, p, "x86-64") < int64_t{0}))) {
        return nullptr;
      } else {
        return xa_be_x64_leaf_wpreds(
          code,
          lbls,
          preds,
          al_if(al_has(preds, l), [&]() { return al_get(preds, l); }, [&]() { return nullptr; }),
          xa_be_leaf_mir_fall_pred(code, p, "x86-64"),
          cur,
          sar_p,
          w,
          zin,
          al_put(seen, l, true),
          al_fx_sub(fuel, int64_t{1})
        );
      }
    } else if (al_truthy(xa_be_x64_leaf_in_p(op, sexp(int64_t{5}, int64_t{6})))) {
      if (al_truthy(xa_be_leaf_w2_p(w)) &&
        al_equal(al_nth(int64_t{1}, ins), "e") &&
        (p > int64_t{0}) &&
        al_truthy(xa_be_x64_leaf_zero_test_p(al_vec_ref(code, al_fx_sub(p, int64_t{1})), cur))) {
        return true;
      } else {
        return xa_be_x64_leaf_wwalk(
          code,
          lbls,
          preds,
          al_fx_sub(p, int64_t{1}),
          cur,
          sar_p,
          w,
          zin,
          seen,
          al_fx_sub(fuel, int64_t{1})
        );
      }
    } else if (!(al_truthy(xa_be_x64_leaf_writes_p(ins, cur)))) {
      return xa_be_x64_leaf_wwalk(
        code,
        lbls,
        preds,
        al_fx_sub(p, int64_t{1}),
        cur,
        sar_p,
        w,
        zin,
        seen,
        al_fx_sub(fuel, int64_t{1})
      );
    } else if (al_equal(op, int64_t{1}) && al_is_int(al_nth(int64_t{2}, ins))) {
      return xa_be_x64_leaf_wwalk(
        code,
        lbls,
        preds,
        al_fx_sub(p, int64_t{1}),
        al_nth(int64_t{2}, ins),
        sar_p,
        w,
        zin,
        seen,
        al_fx_sub(fuel, int64_t{1})
      );
    } else if (al_equal(op, int64_t{36}) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{3}) &&
      (!al_truthy(sar_p)) &&
      al_truthy(xa_be_leaf_sar_ok_p(w)) &&
      al_truthy(xa_be_x64_leaf_zwalk(
        code,
        preds,
        al_fx_sub(p, int64_t{1}),
        cur,
        zin,
        AlMap{},
        int64_t{256}
      ))) {
      return xa_be_x64_leaf_wwalk(
        code,
        lbls,
        preds,
        al_fx_sub(p, int64_t{1}),
        cur,
        true,
        w,
        zin,
        seen,
        al_fx_sub(fuel, int64_t{1})
      );
    } else if (al_equal(op, int64_t{4}) && (!al_truthy(sar_p))) {
      return al_and(
        al_is_int(al_nth(int64_t{2}, ins)),
        [&]() -> AlVal {
          return xa_be_leaf_w1_word_ok_p(al_tail(xa_be_leaf_iv_word(al_nth(int64_t{2}, ins))), w);
        }
      );
    } else {
      return nullptr;
    }
  }
}

/// Every predecessor of a label (branches js, plus the fallthrough index fp when >= 0) must reach a witness: under W2 the
/// taken edge of an adjacent zero test of cur and `jne` is one; a `je` edge into the label is rejected; every other edge
/// (and, under W1, every zero-test edge) continues the walk.
[[nodiscard]] AlVal xa_be_x64_leaf_wpreds(auto code, auto lbls, auto preds, auto js, auto fp, auto cur, auto sar_p, auto w, auto zin, auto seen, auto fuel) {
  if (al_is_null(js)) {
    if (fp >= int64_t{0}) {
      return xa_be_x64_leaf_wwalk(code, lbls, preds, fp, cur, sar_p, w, zin, seen, fuel);
    } else {
      return true;
    }
  } else {
    const auto j = al_head(js);
    const auto b = al_vec_ref(code, j);
    return al_and(
      [&]() -> AlVal {
        if (al_truthy(xa_be_leaf_w2_p(w)) &&
          al_truthy(xa_be_x64_leaf_in_p(al_head(b), sexp(int64_t{5}, int64_t{6}))) &&
          al_equal(al_nth(int64_t{1}, b), "ne") &&
          (j > int64_t{0}) &&
          al_truthy(xa_be_x64_leaf_zero_test_p(al_vec_ref(code, al_fx_sub(j, int64_t{1})), cur))) {
          return true;
        } else {
          return al_and(
            (!(al_truthy(xa_be_x64_leaf_in_p(al_head(b), sexp(int64_t{5}, int64_t{6}))) &&
              al_equal(al_nth(int64_t{1}, b), "e"))),
            [&]() -> AlVal {
              return xa_be_x64_leaf_wwalk(
                code,
                lbls,
                preds,
                al_fx_sub(j, int64_t{1}),
                cur,
                sar_p,
                w,
                zin,
                seen,
                fuel
              );
            }
          );
        }
      }(),
      [&]() -> AlVal {
        return xa_be_x64_leaf_wpreds(
          code,
          lbls,
          preds,
          al_tail(js),
          fp,
          cur,
          sar_p,
          w,
          zin,
          seen,
          fuel
        );
      }
    );
  }
}

/// MIR low3-zero proof for the `sar 3` link (Sol R2-H1): true when GPR r holds a word whose low 3 bits are zero just
/// after index p on EVERY path, independently of the selector. Seeds: the clone entry (index 0, never a branch target)
/// holds a tagged word in exactly the entry registers zin (each `tagged-*` representation tag of the validator enters
/// packed by `shl 3`), `shl r, k` with k mod 64 >= 3, a constant word divisible by 8, and `xor r, r`. Transfers: copies,
/// `shl` by a smaller count, `neg`, `and` with a Z operand or an immediate divisible by 8, `add`/`sub`/`or`/`xor` and
/// `lea r, [b + d]` of Z operands, `imul` with a Z factor. Anything else, a label revisited on one path, the clone entry
/// outside zin, or exhausted fuel fails closed (a decline, never an admission).
[[nodiscard]] AlVal xa_be_x64_leaf_zwalk(auto code, auto preds, auto p, auto r, auto zin, auto seen, auto fuel) {
  if ((p < int64_t{0}) || (fuel <= int64_t{0}) || (!al_is_int(r))) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(code, p);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
    if (al_equal(op, int64_t{0})) {
      const auto l = al_nth(int64_t{1}, ins);
      const auto fp = xa_be_leaf_mir_fall_pred(code, p, "x86-64");
      if (al_has(seen, l)) {
        return nullptr;
      } else if (p == int64_t{0}) {
        return al_and((!(al_has(preds, l))), [&]() -> AlVal { return xa_be_x64_leaf_in_p(r, zin); });
      } else if ((!(al_has(preds, l))) && (fp < int64_t{0})) {
        return nullptr;
      } else {
        return xa_be_x64_leaf_zpreds(
          code,
          preds,
          al_if(al_has(preds, l), [&]() { return al_get(preds, l); }, [&]() { return nullptr; }),
          fp,
          r,
          zin,
          al_put(seen, l, true),
          al_fx_sub(fuel, int64_t{1})
        );
      }
    } else if (!(al_truthy(xa_be_x64_leaf_writes_p(ins, r)))) {
      return xa_be_x64_leaf_zwalk(
        code,
        preds,
        al_fx_sub(p, int64_t{1}),
        r,
        zin,
        seen,
        al_fx_sub(fuel, int64_t{1})
      );
    } else if (!(al_equal(al_nth(int64_t{1}, ins), r))) {
      return nullptr;
    } else {
      return xa_be_x64_leaf_zdef(
        code,
        preds,
        al_fx_sub(p, int64_t{1}),
        ins,
        op,
        r,
        zin,
        seen,
        al_fx_sub(fuel, int64_t{1}),
        al_shr(fuel, int64_t{1})
      );
    }
  }
}

/// Every predecessor of a label (branches js, then the fallthrough index fp when >= 0) proves r low3-zero.
[[nodiscard]] AlVal xa_be_x64_leaf_zpreds(auto code, auto preds, auto js, auto fp, auto r, auto zin, auto seen, auto fuel) {
  if (al_is_null(js)) {
    return al_or(
      (fp < int64_t{0}),
      [&]() -> AlVal {
        return xa_be_x64_leaf_zwalk(code, preds, fp, r, zin, seen, fuel);
      }
    );
  } else {
    return al_and(
      xa_be_x64_leaf_zwalk(code, preds, al_head(js), r, zin, seen, fuel),
      [&]() -> AlVal {
        return xa_be_x64_leaf_zpreds(code, preds, al_tail(js), fp, r, zin, seen, fuel);
      }
    );
  }
}

/// Low3-zero transfer of the instruction ins writing r (its destination), with q its predecessor index; a binary
/// operation splits the fuel h between its two operand walks.
[[nodiscard]] AlVal xa_be_x64_leaf_zdef(auto code, auto preds, auto q, auto ins, auto op, auto r, auto zin, auto seen, auto f1, auto h) {
  const auto a = al_nth(int64_t{2}, ins);
  if (op == int64_t{1}) {
    return xa_be_x64_leaf_zwalk(code, preds, q, a, zin, seen, f1);
  } else if (op == int64_t{4}) {
    return (al_is_int(a) && (al_mod(al_tail(xa_be_leaf_iv_word(a)), int64_t{8}) == int64_t{0}));
  } else if (al_truthy(xa_be_x64_leaf_in_p(op, sexp(int64_t{27}, int64_t{163}))) && al_equal(a, r)) {
    return true;
  } else if (op == int64_t{34}) {
    return al_and(
      al_is_int(a),
      [&]() -> AlVal {
        return al_or(
          ((a & int64_t{63}) >= int64_t{3}),
          [&]() -> AlVal {
            return xa_be_x64_leaf_zwalk(code, preds, q, r, zin, seen, f1);
          }
        );
      }
    );
  } else if (op == int64_t{61}) {
    return xa_be_x64_leaf_zwalk(code, preds, q, r, zin, seen, f1);
  } else if (op == int64_t{31}) {
    return al_and(
      al_is_int(a),
      [&]() -> AlVal {
        return al_or(
          (al_mod(a, int64_t{8}) == int64_t{0}),
          [&]() -> AlVal {
            return xa_be_x64_leaf_zwalk(code, preds, q, r, zin, seen, f1);
          }
        );
      }
    );
  } else if (al_truthy(xa_be_x64_leaf_in_p(op, sexp(int64_t{11}, int64_t{12}, int64_t{32}, int64_t{33})))) {
    return al_and(
      al_is_int(a),
      [&]() -> AlVal {
        return al_and(
          (al_mod(a, int64_t{8}) == int64_t{0}),
          [&]() -> AlVal {
            return xa_be_x64_leaf_zwalk(code, preds, q, r, zin, seen, f1);
          }
        );
      }
    );
  } else if (al_truthy(xa_be_x64_leaf_in_p(op, sexp(int64_t{26}, int64_t{37})))) {
    return al_or(
      xa_be_x64_leaf_zwalk(code, preds, q, r, zin, seen, h),
      [&]() -> AlVal {
        return xa_be_x64_leaf_zwalk(code, preds, q, a, zin, seen, h);
      }
    );
  } else if (al_truthy(xa_be_x64_leaf_in_p(op, sexp(int64_t{23}, int64_t{24}, int64_t{25}, int64_t{27})))) {
    return al_and(
      xa_be_x64_leaf_zwalk(code, preds, q, r, zin, seen, h),
      [&]() -> AlVal {
        return xa_be_x64_leaf_zwalk(code, preds, q, a, zin, seen, h);
      }
    );
  } else if (op == int64_t{14}) {
    return al_and(
      al_is_int(al_nth(int64_t{3}, ins)),
      [&]() -> AlVal {
        return al_and(
          (al_mod(al_nth(int64_t{3}, ins), int64_t{8}) == int64_t{0}),
          [&]() -> AlVal {
            return xa_be_x64_leaf_zwalk(code, preds, q, a, zin, seen, f1);
          }
        );
      }
    );
  } else {
    return nullptr;
  }
}

/// Operand binding (Section 3.4 (b)/(c); Sol R2-H1, Sol R3-H1, Neon R4-H1): true when register r holds, just after index
/// p on EVERY path, the value of the AIR operand location loc the selector recorded in the division's identity tag.
/// `(imm . u)`: a materialization of the normalized word u reached through copy links (`xor r, r` for u = 0). `(gpr . g)` or
/// `(mem . off)`: a copy chain (register moves, private-slot spills and reloads) that reads loc, or copies its value into
/// loc, at a point after which loc is never rewritten on the way to the division. The one exemption is for loc = rdx and
/// names exact instruction indices: ex lists THIS division's own rdx clobbers `(s . e)` as its sequence proof found them
/// (the reaching `xor edx, edx` / `mov rdx, 0` of an unsigned `div`; the adjacent `cqo` of an `idiv` and the
/// `mov rdx, INT64_MIN` of its proved INT64_MIN / -1 guard), e giving the shadow where rdx may hold that clobber's
/// output: the label-free, branch-free straight-line range [s, e] for the `xor` and the `cqo`, and for the guard's
/// INT64_MIN the map of every index its value may reach in the clone CFG (`xa-be-x64-leaf-min-reach`, Neon R4-H1). A
/// binding of rdx inside a shadow is refused, so rdx is never bound where it may still hold a clobber's output; any other
/// rdx write, whatever its shape, a revisited label, or the clone entry fails closed.
[[nodiscard]] AlVal xa_be_x64_leaf_bind_p(auto code, auto preds, auto p, auto r, auto loc, auto ex) {
  return al_and(
    al_is_pair(loc),
    [&]() -> AlVal {
      return al_and(
        xa_be_x64_leaf_in_p(al_head(loc), sexp(al_sym("imm"), al_sym("gpr"), al_sym("mem"))),
        [&]() -> AlVal {
          return al_and(
            al_is_int(al_tail(loc)),
            [&]() -> AlVal {
              return al_and(
                al_is_int(r),
                [&]() -> AlVal {
                  return xa_be_x64_leaf_bwalk(
                    code,
                    preds,
                    p,
                    al_cons(al_sym("gpr"), r),
                    loc,
                    ex,
                    nullptr,
                    AlMap{},
                    int64_t{512}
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

[[nodiscard]] AlVal xa_be_x64_leaf_bwalk(auto code, auto preds, auto p, auto cur, auto loc, auto ex, auto dirty, auto seen, auto fuel) {
  if (al_equal(cur, loc) &&
    (!al_truthy(dirty)) &&
    (!(al_truthy(xa_be_x64_leaf_rdx_shadow_p(p, loc, ex))))) {
    return true;
  } else if ((p < int64_t{0}) || (fuel <= int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(code, p);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
    if (al_equal(op, int64_t{0})) {
      const auto l = al_nth(int64_t{1}, ins);
      const auto fp = xa_be_leaf_mir_fall_pred(code, p, "x86-64");
      if (al_has(seen, l) || (p == int64_t{0}) || ((!(al_has(preds, l))) && (fp < int64_t{0}))) {
        return nullptr;
      } else {
        return xa_be_x64_leaf_bpreds(
          code,
          preds,
          al_if(al_has(preds, l), [&]() { return al_get(preds, l); }, [&]() { return nullptr; }),
          fp,
          cur,
          loc,
          ex,
          dirty,
          al_put(seen, l, true),
          al_fx_sub(fuel, int64_t{1})
        );
      }
    } else {
      const auto c1 = xa_be_x64_leaf_chain_src(ins, cur, loc);
      if ((!al_truthy(dirty)) &&
        (!(al_truthy(xa_be_x64_leaf_rdx_shadow_p(p, loc, ex)))) &&
        al_truthy(xa_be_x64_leaf_copy_into_loc_p(ins, cur, loc))) {
        return true;
      } else if (al_eq(c1, al_sym("done"))) {
        return true;
      } else if (al_eq(c1, al_sym("fail"))) {
        return nullptr;
      } else {
        return xa_be_x64_leaf_bwalk(
          code,
          preds,
          al_fx_sub(p, int64_t{1}),
          c1,
          loc,
          ex,
          al_or(
            dirty,
            [&]() -> AlVal {
              return al_and(
                (!(al_eq(al_head(loc), al_sym("imm")))),
                [&]() -> AlVal {
                  return al_and(
                    xa_be_x64_leaf_loc_written_p(ins, loc),
                    [&]() -> AlVal {
                      return (!(al_truthy(xa_be_x64_leaf_div_clobber_p(p, loc, ex))));
                    }
                  );
                }
              );
            }
          ),
          seen,
          al_fx_sub(fuel, int64_t{1})
        );
      }
    }
  }
}

[[nodiscard]] AlVal xa_be_x64_leaf_bpreds(auto code, auto preds, auto js, auto fp, auto cur, auto loc, auto ex, auto dirty, auto seen, auto fuel) {
  if (al_is_null(js)) {
    return al_or(
      (fp < int64_t{0}),
      [&]() -> AlVal {
        return xa_be_x64_leaf_bwalk(code, preds, fp, cur, loc, ex, dirty, seen, fuel);
      }
    );
  } else {
    return al_and(
      xa_be_x64_leaf_bwalk(code, preds, al_head(js), cur, loc, ex, dirty, seen, fuel),
      [&]() -> AlVal {
        return xa_be_x64_leaf_bpreds(code, preds, al_tail(js), fp, cur, loc, ex, dirty, seen, fuel);
      }
    );
  }
}

/// The chain location just before x86-64 ins for chain location cur (`(gpr . r)` or `(mem . off)`): cur when ins writes
/// neither it nor anything it names, the source of a copy into cur (`mov r, s`, a private-slot reload `mov r, [rbp+off]`,
/// a spill `mov [rbp+off], s`), 'done for the materialization of the bound immediate `(imm . u)`, else 'fail.
[[nodiscard]] AlVal xa_be_x64_leaf_chain_src(auto ins, auto cur, auto loc) {
  const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
  const auto a = al_if(al_is_pair(ins), [&]() { return al_nth(int64_t{2}, ins); }, [&]() { return nullptr; });
  if (al_eq(al_head(cur), al_sym("gpr"))) {
    const auto r = al_tail(cur);
    if (!(al_truthy(xa_be_x64_leaf_writes_p(ins, r)))) {
      return cur;
    } else if (!(al_equal(al_nth(int64_t{1}, ins), r))) {
      return al_sym("fail");
    } else if (al_equal(op, int64_t{1}) && al_is_int(a)) {
      return al_cons(al_sym("gpr"), a);
    } else if (al_equal(op, int64_t{2}) && al_equal(a, int64_t{5}) && al_is_int(al_nth(int64_t{3}, ins))) {
      return al_cons(al_sym("mem"), al_nth(int64_t{3}, ins));
    } else if (al_eq(al_head(loc), al_sym("imm")) && al_equal(op, int64_t{4}) && al_is_int(a)) {
      if (al_tail(xa_be_leaf_iv_word(a)) == al_tail(loc)) {
        return al_sym("done");
      } else {
        return al_sym("fail");
      }
    } else if (al_eq(al_head(loc), al_sym("imm")) &&
      al_truthy(xa_be_x64_leaf_in_p(op, sexp(int64_t{27}, int64_t{163}))) &&
      al_equal(a, r)) {
      if (al_tail(loc) == int64_t{0}) {
        return al_sym("done");
      } else {
        return al_sym("fail");
      }
    } else {
      return al_sym("fail");
    }
  } else if (al_equal(op, int64_t{3}) &&
    al_equal(al_nth(int64_t{1}, ins), int64_t{5}) &&
    al_equal(a, al_tail(cur)) &&
    al_is_int(al_nth(int64_t{3}, ins))) {
    return al_cons(al_sym("gpr"), al_nth(int64_t{3}, ins));
  } else if (al_truthy(xa_be_x64_leaf_slot_written_p(ins, al_tail(cur)))) {
    return al_sym("fail");
  } else {
    return cur;
  }
}

/// True when ins copies the chain location cur into the bound location loc (`mov g, c`, a spill `mov [rbp+off], c`, or a
/// reload `mov g, [rbp+off]` of the chain's slot): with loc never rewritten afterwards, both hold the chain value.
[[nodiscard]] AlVal xa_be_x64_leaf_copy_into_loc_p(auto ins, auto cur, auto loc) {
  return al_and(
    al_is_pair(ins),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        if (al_eq(al_head(loc), al_sym("gpr")) && al_eq(al_head(cur), al_sym("gpr"))) {
          return al_equal(ins, al_list(int64_t{1}, al_tail(loc), al_tail(cur)));
        } else if (al_eq(al_head(loc), al_sym("mem")) && al_eq(al_head(cur), al_sym("gpr"))) {
          return al_equal(ins, al_list(int64_t{3}, int64_t{5}, al_tail(loc), al_tail(cur)));
        } else if (al_eq(al_head(loc), al_sym("gpr")) && al_eq(al_head(cur), al_sym("mem"))) {
          return al_equal(ins, al_list(int64_t{2}, al_tail(loc), int64_t{5}, al_tail(cur)));
        } else {
          return nullptr;
        }
      }();
    }
  );
}

/// True when ins may write the 8-byte private slot [rbp + off] (any rbp-based store overlapping it).
[[nodiscard]] AlVal xa_be_x64_leaf_slot_written_p(auto ins, auto off) {
  const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
  return al_or(
    (!al_is_int(op)),
    [&]() -> AlVal {
      return al_and(
        xa_be_x64_leaf_in_p(
          op,
          sexp(
            int64_t{3},
            int64_t{39},
            int64_t{96},
            int64_t{115},
            int64_t{136},
            int64_t{142},
            int64_t{144}
          )
        ),
        [&]() -> AlVal {
          return (al_equal(al_nth(int64_t{1}, ins), int64_t{5}) &&
            ((!(al_is_int(al_nth(int64_t{2}, ins)))) ||
              ((al_nth(int64_t{2}, ins) < al_fx_add(off, int64_t{8})) &&
                (al_fx_add(al_nth(int64_t{2}, ins), int64_t{8}) > off))));
        }
      );
    }
  );
}

/// True when ins may write the bound location loc.
[[nodiscard]] AlVal xa_be_x64_leaf_loc_written_p(auto ins, auto loc) {
  if (al_eq(al_head(loc), al_sym("gpr"))) {
    return xa_be_x64_leaf_writes_p(ins, al_tail(loc));
  } else {
    return xa_be_x64_leaf_slot_written_p(ins, al_tail(loc));
  }
}

/// True when loc is rdx and index p is one of THIS division's own rdx clobbers ex (`(s . e)` records): a write with the
/// same shape at any other index (another division's, or an unrelated `mov rdx, INT64_MIN`) is never exempt.
[[nodiscard]] AlVal xa_be_x64_leaf_div_clobber_p(auto p, auto loc, auto ex) {
  return al_and(
    al_equal(loc, al_cons(al_sym("gpr"), int64_t{2})),
    [&]() -> AlVal {
      return xa_be_x64_leaf_ex_at_p(ex, p);
    }
  );
}

[[nodiscard]] AlVal xa_be_x64_leaf_ex_at_p(auto ex, auto p) {
  if (al_is_null(ex)) {
    return nullptr;
  } else if (al_head(al_head(ex)) == p) {
    return true;
  } else {
    return xa_be_x64_leaf_ex_at_p(al_tail(ex), p);
  }
}

/// True when loc is rdx and the point just after index p lies in the shadow of one of the division's own rdx clobbers ex
/// (the range [s, e], or the index map e), where rdx may hold the clobber's output rather than the AIR operand.
[[nodiscard]] AlVal xa_be_x64_leaf_rdx_shadow_p(auto p, auto loc, auto ex) {
  return al_and(
    al_equal(loc, al_cons(al_sym("gpr"), int64_t{2})),
    [&]() -> AlVal {
      return xa_be_x64_leaf_in_shadow_p(ex, p);
    }
  );
}

[[nodiscard]] AlVal xa_be_x64_leaf_in_shadow_p(auto ex, auto p) {
  const auto e = al_if(al_is_null(ex), [&]() { return nullptr; }, [&]() { return al_tail(al_head(ex)); });
  if (al_is_null(ex)) {
    return nullptr;
  } else if (al_truthy((al_is_int(e) ? ((p >= al_head(al_head(ex))) && (p <= e)) : al_has(e, p)))) {
    return true;
  } else {
    return xa_be_x64_leaf_in_shadow_p(al_tail(ex), p);
  }
}

/// True when no branch lies in the index range [lo, hi).
[[nodiscard]] AlVal xa_be_x64_leaf_no_branch_in(auto code, auto lo, auto hi) {
  if (lo >= hi) {
    return true;
  } else if (al_truthy(xa_be_x64_leaf_in_p(
    al_head(al_vec_ref(code, lo)),
    sexp(int64_t{5}, int64_t{6}, int64_t{7}, int64_t{8})
  ))) {
    return nullptr;
  } else {
    return xa_be_x64_leaf_no_branch_in(code, al_fx_add(lo, int64_t{1}), hi);
  }
}

/// Index of the nearest straight-line instruction before p zeroing rdx (`xor edx, edx`, `xor rdx, rdx`, `mov rdx, 0`)
/// with zero intervening labels, branches or writes to rdx, or -1: the unsigned `div`'s own high-half initialization,
/// whose shadow up to the division is therefore label-free and branch-free.
[[nodiscard]] AlVal xa_be_x64_leaf_rdx_zero(auto code, auto p) {
  if (p < int64_t{0}) {
    return int64_t{-1};
  } else if (al_truthy(al_member(al_vec_ref(code, p), al_list(
    al_list(int64_t{163}, int64_t{2}, int64_t{2}),
    al_list(int64_t{27}, int64_t{2}, int64_t{2}),
    al_list(int64_t{4}, int64_t{2}, int64_t{0})
  )))) {
    return p;
  } else if (al_truthy(xa_be_x64_leaf_in_p(
    al_head(al_vec_ref(code, p)),
    sexp(int64_t{0}, int64_t{5}, int64_t{6}, int64_t{7}, int64_t{8})
  ))) {
    return int64_t{-1};
  } else if (al_truthy(xa_be_x64_leaf_writes_p(al_vec_ref(code, p), int64_t{2}))) {
    return int64_t{-1};
  } else {
    return xa_be_x64_leaf_rdx_zero(code, al_fx_sub(p, int64_t{1}));
  }
}

/// True when registers a and b hold the same value just after index p: equal, or a straight-line `mov a, b` /
/// `mov b, a` reached with zero intervening writes to either.
[[nodiscard]] AlVal xa_be_x64_leaf_same_val_p(auto code, auto p, auto a, auto b) {
  if (al_equal(a, b)) {
    return true;
  } else if (p < int64_t{0}) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(code, p);
    if (al_equal(al_head(ins), int64_t{0})) {
      return nullptr;
    } else if (al_equal(ins, al_list(int64_t{1}, a, b)) || al_equal(ins, al_list(int64_t{1}, b, a))) {
      return true;
    } else if (al_truthy(xa_be_x64_leaf_writes_p(ins, a)) || al_truthy(xa_be_x64_leaf_writes_p(ins, b))) {
      return nullptr;
    } else {
      return xa_be_x64_leaf_same_val_p(code, al_fx_sub(p, int64_t{1}), a, b);
    }
  }
}

/// Index of the reaching straight-line definition of r before p (no other write in between), or -1.
[[nodiscard]] AlVal xa_be_x64_leaf_reach_def(auto code, auto p, auto r) {
  if (p < int64_t{0}) {
    return int64_t{-1};
  } else if (al_equal(al_head(al_vec_ref(code, p)), int64_t{0})) {
    return int64_t{-1};
  } else if (al_truthy(xa_be_x64_leaf_writes_p(al_vec_ref(code, p), r))) {
    return p;
  } else {
    return xa_be_x64_leaf_reach_def(code, al_fx_sub(p, int64_t{1}), r);
  }
}

/// Signed overflow proof for the `idiv` at index i (`cqo` at i - 1): the selector's guard
/// `cmp r_div, -1; jne ok; mov r_min, INT64_MIN; cmp r_num, r_min; jne ok; ...; ok: cqo; idiv r_div` with `ok`
/// entered ONLY through the two adjacent `jne` edges (no fallthrough, no other branch), r_div holding the divisor
/// and r_num the dividend `rax`; or a dividend whose reaching definition is `mov rax, s` (s != INT64_MIN) or
/// `xor eax, eax` / `xor rax, rax`. Returns the division's own rdx clobbers for the operand bindings, the `cqo` with
/// shadow [i - 1, i - 1] and, when the proved guard materializes INT64_MIN in rdx at d, that instruction (Sol R3-H1)
/// with its exact CFG shadow (Neon R4-H1: a `jne ok` falls through with rdx still INT64_MIN); nil when the proof fails.
[[nodiscard]] AlVal xa_be_x64_leaf_sdiv_ex(auto code, auto lbls, auto preds, auto i, auto rd) {
  const auto k = al_fx_sub(i, int64_t{2});
  const auto lab = al_if((k >= int64_t{0}), [&]() { return al_vec_ref(code, k); }, [&]() { return nullptr; });
  const auto cq = al_cons(al_fx_sub(i, int64_t{1}), al_fx_sub(i, int64_t{1}));
  if (al_is_pair(lab) && al_equal(al_head(lab), int64_t{0})) {
    const auto js = al_if(al_has(preds, al_nth(int64_t{1}, lab)), [&]() { return al_get(preds, al_nth(int64_t{1}, lab)); }, [&]() { return nullptr; });
    const auto g = [&]() -> AlVal {
      if ((xa_list_len(js) == int64_t{2}) &&
        (xa_be_leaf_mir_fall_pred(code, k, "x86-64") < int64_t{0})) {
        return xa_be_x64_leaf_guard_pair(code, al_head(js), al_nth(int64_t{1}, js), rd);
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(g)) {
      return nullptr;
    } else if (al_is_int(g)) {
      return al_list(cq, al_cons(g, xa_be_x64_leaf_min_reach(code, lbls, g, i)));
    } else {
      return al_list(cq);
    }
  } else {
    const auto d = xa_be_x64_leaf_reach_def(code, al_fx_sub(i, int64_t{2}), int64_t{0});
    if ((d >= int64_t{0}) &&
      al_truthy([&]() -> AlVal {
        const auto ins = al_vec_ref(code, d);
        return (al_equal(ins, al_list(int64_t{163}, int64_t{0}, int64_t{0})) ||
          al_equal(ins, al_list(int64_t{27}, int64_t{0}, int64_t{0})) ||
          (al_equal(al_head(ins), int64_t{4}) &&
            al_equal(al_nth(int64_t{1}, ins), int64_t{0}) &&
            al_is_int(al_nth(int64_t{2}, ins)) &&
            (!(xa_air_opt_kb_wrap(al_nth(int64_t{2}, ins)) == int64_t{-9223372036854775807LL-1}))));
      }())) {
      return al_list(cq);
    } else {
      return nullptr;
    }
  }
}

/// One `jne` must be the `cmp r_div, -1` edge and the other the `cmp r_num, r_min` edge (either order in code): the
/// guard's result of `xa-be-x64-leaf-guard-min`, or nil.
[[nodiscard]] AlVal xa_be_x64_leaf_guard_pair(auto code, auto j1, auto j2, auto rd) {
  const auto a = al_if(al_truthy(xa_be_x64_leaf_guard_div_p(code, j1, rd)), [&]() { return xa_be_x64_leaf_guard_min(code, j2); }, [&]() { return nullptr; });
  if (!al_is_null(a)) {
    return a;
  } else if (al_truthy(xa_be_x64_leaf_guard_div_p(code, j2, rd))) {
    return xa_be_x64_leaf_guard_min(code, j1);
  } else {
    return nullptr;
  }
}

/// The adjacent pair `cmp r, -1; jne ok` at j - 1, j where r holds the divisor rd.
[[nodiscard]] AlVal xa_be_x64_leaf_guard_div_p(auto code, auto j, auto rd) {
  const auto b = al_vec_ref(code, j);
  const auto c = al_if((j > int64_t{0}), [&]() { return al_vec_ref(code, al_fx_sub(j, int64_t{1})); }, [&]() { return nullptr; });
  return al_and(
    al_equal(al_head(b), int64_t{5}),
    [&]() -> AlVal {
      return al_and(
        al_equal(al_nth(int64_t{1}, b), "ne"),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(c),
            [&]() -> AlVal {
              return al_and(
                al_equal(al_head(c), int64_t{10}),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(al_nth(int64_t{2}, c), int64_t{-1}),
                    [&]() -> AlVal {
                      return xa_be_x64_leaf_same_val_p(code, al_fx_sub(j, int64_t{2}), al_nth(int64_t{1}, c), rd);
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

/// The adjacent pair `cmp r_num, r_min; jne ok` at j - 1, j where r_num holds rax and r_min's reaching definition
/// is `mov r_min, INT64_MIN` at d with zero intervening writes (and so no label): d when r_min is rdx and no branch lies
/// between d and the `cmp`, t for another r_min, nil otherwise.
[[nodiscard]] AlVal xa_be_x64_leaf_guard_min(auto code, auto j) {
  const auto b = al_vec_ref(code, j);
  const auto c = al_if((j > int64_t{0}), [&]() { return al_vec_ref(code, al_fx_sub(j, int64_t{1})); }, [&]() { return nullptr; });
  if (al_equal(al_head(b), int64_t{5}) &&
    al_equal(al_nth(int64_t{1}, b), "ne") &&
    al_is_pair(c) &&
    al_equal(al_head(c), int64_t{22}) &&
    al_truthy(xa_be_x64_leaf_same_val_p(
      code,
      al_fx_sub(j, int64_t{2}),
      al_nth(int64_t{1}, c),
      int64_t{0}
    ))) {
    const auto d = xa_be_x64_leaf_reach_def(code, al_fx_sub(j, int64_t{2}), al_nth(int64_t{2}, c));
    if (!((d >= int64_t{0}) &&
      al_equal(al_vec_ref(code, d), al_list(int64_t{4}, al_nth(int64_t{2}, c), int64_t{-9223372036854775807LL-1})))) {
      return nullptr;
    } else if (!(al_equal(al_nth(int64_t{2}, c), int64_t{2}))) {
      return true;
    } else if (al_truthy(xa_be_x64_leaf_no_branch_in(code, al_fx_add(d, int64_t{1}), al_fx_sub(j, int64_t{1})))) {
      return d;
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Exact shadow of the guard's `mov rdx, INT64_MIN` at index d (Neon R4-H1): d and every index the value may reach in the
/// clone CFG, following every successor of every instruction (both edges of each conditional branch, so the fallthrough
/// of the guard's own `jne ok`, where rdx still holds INT64_MIN), up to the division at i or an instruction that
/// overwrites all of rdx without reading it (the `cqo` at i - 1 is one); a map index -> t.
[[nodiscard]] AlVal xa_be_x64_leaf_min_reach(auto code, auto lbls, auto d, auto i) {
  return xa_be_x64_leaf_reach_wl(
    code,
    lbls,
    i,
    xa_be_x64_leaf_succs(code, lbls, d),
    al_put(AlMap{}, d, true)
  );
}

[[nodiscard]] AlVal xa_be_x64_leaf_reach_wl(auto code, auto lbls, auto i, auto wl, auto seen) {
  if (al_is_null(wl)) {
    return seen;
  } else if (al_has(seen, al_head(wl)) ||
    (al_head(wl) == i) ||
    al_truthy(xa_be_x64_leaf_rdx_kill_p(al_vec_ref(code, al_head(wl))))) {
    return xa_be_x64_leaf_reach_wl(code, lbls, i, al_tail(wl), seen);
  } else {
    return xa_be_x64_leaf_reach_wl(
      code,
      lbls,
      i,
      xa_rev_prepend(xa_be_x64_leaf_succs(code, lbls, al_head(wl)), al_tail(wl)),
      al_put(seen, al_head(wl), true)
    );
  }
}

/// Successor indices of index q in the clone CFG: the next index unless ins ends straight-line flow (`ret`, `jmp`), plus
/// the label a branch names when it is a clone label (a branch to the bailout label leaves the clone).
[[nodiscard]] AlVal xa_be_x64_leaf_succs(auto code, auto lbls, auto q) {
  const auto ins = al_vec_ref(code, q);
  const auto l = xa_be_leaf_mir_br_lbl(ins, "x86-64");
  const auto ft = [&]() -> AlVal {
    if (al_truthy(xa_be_leaf_mir_term_p(ins, "x86-64")) ||
      (al_fx_add(q, int64_t{1}) >= al_len(code))) {
      return nullptr;
    } else {
      return al_list(al_fx_add(q, int64_t{1}));
    }
  }();
  if ((!al_is_null(l)) && al_has(lbls, l)) {
    return al_cons(al_get(lbls, l), ft);
  } else {
    return ft;
  }
}

/// True when x86-64 MIR ins overwrites all of rdx without reading it, so no earlier rdx value survives it: `mov rdx, imm`,
/// a full-width copy, load, `lea`, `movq`, `popcnt`, `imul r, s, imm` or sign / zero extension into rdx from other
/// registers, the zero idioms `xor edx, edx` / `xor rdx, rdx` / `sub rdx, rdx`, `cqo`, and `mul` / `imul` of another
/// register. A read-modify-write, conditional or partial write of rdx (`bsf` / `bsr` and `tzcnt`, which a CPU without
/// BMI1 runs as `bsf`, keep it for a zero source), and every other opcode, is no kill.
[[nodiscard]] AlVal xa_be_x64_leaf_rdx_kill_p(auto ins) {
  const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
  if (!al_is_int(op)) {
    return nullptr;
  } else if (al_truthy(xa_be_x64_leaf_in_p(op, sexp(int64_t{4}, int64_t{16}, int64_t{80})))) {
    return al_equal(al_nth(int64_t{1}, ins), int64_t{2});
  } else if (al_truthy(xa_be_x64_leaf_in_p(op, sexp(int64_t{24}, int64_t{27}, int64_t{163})))) {
    return (al_equal(al_nth(int64_t{1}, ins), int64_t{2}) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{2}));
  } else if (al_truthy(xa_be_x64_leaf_in_p(
    op,
    sexp(
      int64_t{1},
      int64_t{2},
      int64_t{14},
      int64_t{38},
      int64_t{56},
      int64_t{69},
      int64_t{77},
      int64_t{135},
      int64_t{143},
      int64_t{245}
    )
  ))) {
    return (al_equal(al_nth(int64_t{1}, ins), int64_t{2}) &&
      (!(al_equal(al_nth(int64_t{2}, ins), int64_t{2}))));
  } else if (al_truthy(xa_be_x64_leaf_in_p(
    op,
    sexp(
      int64_t{40},
      int64_t{42},
      int64_t{44},
      int64_t{120},
      int64_t{148},
      int64_t{187},
      int64_t{246},
      int64_t{247}
    )
  ))) {
    return (al_equal(al_nth(int64_t{1}, ins), int64_t{2}) &&
      (!(al_equal(al_nth(int64_t{2}, ins), int64_t{2}))) &&
      (!(al_equal(al_nth(int64_t{3}, ins), int64_t{2}))));
  } else if (op == int64_t{145}) {
    return (al_equal(al_nth(int64_t{2}, ins), int64_t{2}) &&
      (!(al_equal(al_nth(int64_t{3}, ins), int64_t{2}))));
  } else if (op == int64_t{52}) {
    return true;
  } else if (al_truthy(xa_be_x64_leaf_in_p(op, sexp(int64_t{63}, int64_t{64})))) {
    return (!(al_equal(al_nth(int64_t{1}, ins), int64_t{2})));
  } else {
    return nullptr;
  }
}

/// Check every `div`/`idiv` of the swept x86-64 clone (Section 3.4 (a)-(d); Sol R2-H1) against the validator's
/// per-division witness table wits (`(name kind . val)` records), with zin the tagged entry registers. Every MIR division
/// must carry the identity tag `(xa-div name aloc bloc)` the selector attaches in a clone context and name a distinct AIR
/// division (an untagged, unknown or repeated name fails) whose own record is W1 or W2 (never `'none`); rax and the
/// divisor register must be bound to that division's AIR dividend and divisor locations; and the divisor must satisfy
/// exactly that witness. `div r32` (238) never passes.
[[nodiscard]] AlVal xa_be_x64_leaf_div_ok_p(auto body, auto wits, auto zin) {
  const auto code = xa_air_list_to_vec(body);
  return xa_be_x64_leaf_div_scan(
    code,
    xa_be_leaf_mir_labels(code, int64_t{0}, int64_t{0}, AlMap{}),
    xa_be_leaf_mir_preds(code, int64_t{0}, "x86-64", AlMap{}),
    int64_t{0},
    wits,
    zin,
    AlMap{}
  );
}

/// Scan for divisions from index i (done: the AIR division names already matched): an unsigned `div` needs the reaching
/// `xor edx, edx` (zero high half of the dividend), a signed `idiv` the adjacent `cqo` and the INT64_MIN / -1 guard bound to
/// the dividend `rax` and the divisor. Those proofs yield ex, the indices of exactly this division's own rdx clobbers and
/// their shadows (Sol R3-H1, Neon R4-H1), the only rdx writes either operand binding exempts; then the divisor proof runs
/// under the division's own witness.
[[nodiscard]] AlVal xa_be_x64_leaf_div_scan(auto code, auto lbls, auto preds, auto i, auto wits, auto zin, auto done) {
  if (i >= al_len(code)) {
    return true;
  } else {
    const auto ins = al_vec_ref(code, i);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
    if (al_equal(op, int64_t{238})) {
      return nullptr;
    } else if (!(al_truthy(xa_be_x64_leaf_in_p(op, sexp(int64_t{65}, int64_t{66}))))) {
      return xa_be_x64_leaf_div_scan(code, lbls, preds, al_fx_add(i, int64_t{1}), wits, zin, done);
    } else {
      const auto tag = al_if((xa_list_len(ins) == int64_t{3}), [&]() { return al_nth(int64_t{2}, ins); }, [&]() { return nullptr; });
      const auto nm = al_if(al_truthy(xa_be_leaf_div_tag_p(tag)), [&]() { return al_nth(int64_t{1}, tag); }, [&]() { return nullptr; });
      const auto w = al_if((al_truthy(nm) && (!(al_has(done, nm)))), [&]() { return xa_be_leaf_wit_of(wits, nm); }, [&]() { return nullptr; });
      const auto rd = al_nth(int64_t{1}, ins);
      const auto ex = [&]() -> AlVal {
        if (al_is_null(w) || (!al_is_int(rd)) || (rd == int64_t{0}) || (rd == int64_t{2})) {
          return nullptr;
        } else if (al_equal(op, int64_t{65})) {
          const auto z = xa_be_x64_leaf_rdx_zero(code, al_fx_sub(i, int64_t{1}));
          if (z >= int64_t{0}) {
            return al_list(al_cons(z, al_fx_sub(i, int64_t{1})));
          } else {
            return nullptr;
          }
        } else if ((i > int64_t{0}) &&
          al_equal(al_vec_ref(code, al_fx_sub(i, int64_t{1})), al_list(int64_t{52}))) {
          return xa_be_x64_leaf_sdiv_ex(code, lbls, preds, i, rd);
        } else {
          return nullptr;
        }
      }();
      return al_and(
        al_is_pair(ex),
        [&]() -> AlVal {
          return al_and(
            xa_be_x64_leaf_bind_p(
              code,
              preds,
              al_fx_sub(i, int64_t{1}),
              int64_t{0},
              al_nth(int64_t{2}, tag),
              ex
            ),
            [&]() -> AlVal {
              return al_and(
                xa_be_x64_leaf_bind_p(
                  code,
                  preds,
                  al_fx_sub(i, int64_t{1}),
                  rd,
                  al_nth(int64_t{3}, tag),
                  ex
                ),
                [&]() -> AlVal {
                  return al_and(
                    xa_be_x64_leaf_wwalk(
                      code,
                      lbls,
                      preds,
                      al_fx_sub(i, int64_t{1}),
                      rd,
                      nullptr,
                      w,
                      zin,
                      AlMap{},
                      int64_t{512}
                    ),
                    [&]() -> AlVal {
                      return xa_be_x64_leaf_div_scan(
                        code,
                        lbls,
                        preds,
                        al_fx_add(i, int64_t{1}),
                        wits,
                        zin,
                        al_put(done, nm, true)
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
}

