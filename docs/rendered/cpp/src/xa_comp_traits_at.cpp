// [Alien pure view (cpp) | 115 fns, 0 structs | 0 effectful]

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
inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {
  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;
  const auto pos = s.find(pat, static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}

[[nodiscard]] AlVal xa_trat_bind_of(auto nm, auto binds);
[[nodiscard]] AlVal xa_trat_bare_list(auto xs, auto env, auto acc);
[[nodiscard]] AlVal xa_trat_bare_ty1(auto ty, auto env);
[[nodiscard]] AlVal xa_trat_bare_ms_loop(auto ms, auto env, auto acc);
[[nodiscard]] AlVal xa_trat_bare_entry(auto m, auto env);
[[nodiscard]] AlVal xa_trat_bare_sig(auto xs, auto env, auto body);
[[nodiscard]] AlVal xa_trat_chk_all_bound(auto assocs, auto binds, auto tdisp, auto tydisp);
[[nodiscard]] AlVal xa_trat_chk_binding(auto ty, auto adisp, auto ivs, auto ctx);
[[nodiscard]] AlVal xa_trat_chk_bind_loop(auto stk, auto whole, auto adisp, auto ivs, auto ctx);
[[nodiscard]] AlVal xa_trat_bind_kids(auto x, auto whole, auto adisp, auto ivs, auto ctx);
[[nodiscard]] AlVal xa_trat_bind_rec_kids(auto x, auto whole);
[[nodiscard]] AlVal xa_trat_bind_dyn_kids(auto spec, auto whole, auto adisp, auto ctx);
[[nodiscard]] AlVal xa_trat_dyn_val_kids(auto bs, auto acc);
[[nodiscard]] AlVal xa_trat_dyn_eff_kids(auto es, auto acc);
[[nodiscard]] AlVal xa_trat_fn_tail(auto xs);
[[nodiscard]] AlVal xa_trat_chk_bind_sym(auto x, auto whole, auto adisp, auto ivs, auto ctx);
[[nodiscard]] AlVal xa_trat_has_proj_p(auto ty, auto ctx);
[[nodiscard]] AlVal xa_trat_has_proj_loop(auto stk, auto ctx);
[[nodiscard]] AlVal xa_trat_norm(auto ty, auto ctx, auto self, auto bud, auto path);
[[nodiscard]] AlVal xa_trat_norm_list(auto xs, auto ctx, auto self, auto bud, auto path, auto acc);
[[nodiscard]] AlVal xa_trat_norm1(auto ty, auto ctx, auto self, auto bud, auto path);
[[nodiscard]] AlVal xa_trat_norm_proj(auto p, auto ctx, auto self, auto bud, auto path);
[[nodiscard]] AlVal xa_trat_lookup(auto alow, auto tlow, auto tys, auto ctx, auto self);
[[nodiscard]] AlVal xa_trat_must_bind(auto alow, auto tlow, auto tys, auto b, auto ctx);
[[nodiscard]] AlVal xa_trat_lookup_pp(auto alow, auto tys, auto pps, auto ctx);
[[nodiscard]] AlVal xa_trat_bound_in(auto alow, auto binds, auto env);
[[nodiscard]] AlVal xa_trat_bind_of_base(auto nm, auto binds);
[[nodiscard]] AlVal xa_trat_skolemize(auto ty, auto tps, auto ctx);
[[nodiscard]] AlVal xa_trat_skolem_list(auto xs, auto tps, auto ctx, auto acc);
[[nodiscard]] AlVal xa_trat_skolemize1(auto ty, auto tps, auto ctx);
[[nodiscard]] AlVal xa_trat_eq_lookup(auto k, auto eqs);
[[nodiscard]] AlVal xa_trat_skolem_name(auto p);
[[nodiscard]] AlVal xa_trat_skolem_args(auto xs, auto acc);
[[nodiscard]] AlVal xa_trat_add_skolems_1(auto projs, auto tps, auto ctx, auto hs);
[[nodiscard]] AlVal xa_trat_sym_names(auto xs, auto acc);
[[nodiscard]] AlVal xa_trat_assoc_bounds(auto alow, auto ctx);
[[nodiscard]] AlVal xa_trat_ty_has_ref_p(auto stk, auto tps, auto tnames, auto ctx);
[[nodiscard]] AlVal xa_trat_refined_put(auto ns, auto ctx);
[[nodiscard]] AlVal xa_trat_mod_assoc_loop(auto es, auto n, auto typmap);
[[nodiscard]] AlVal xa_trat_iface_decl_names(auto es, auto acc);
[[nodiscard]] AlVal xa_trat_iface_meta_names(auto as, auto acc);
[[nodiscard]] AlVal xa_trat_strip_def(auto f, auto atset);
[[nodiscard]] AlVal xa_trat_strip_params(auto ps, auto atset, auto acc);
[[nodiscard]] AlVal xa_trmp_idxs_p(auto xs, auto n);
[[nodiscard]] AlVal xa_trmp_tgx_cons_p(auto cs);
[[nodiscard]] AlVal xa_trmp_tgx_tyx_p(auto stk);
[[nodiscard]] AlVal xa_trmp_meta_name_p(auto s);
[[nodiscard]] AlVal xa_trmp_lows_of(auto xs, auto acc);
[[nodiscard]] AlVal xa_trmp_self_super_p(auto sm, auto tlow);
[[nodiscard]] AlVal xa_trmp_fresh_p(auto vs, auto seen);
[[nodiscard]] AlVal xa_trmp_valid_ivars_p(auto es);
[[nodiscard]] AlVal xa_trmp_ivar_names(auto es, auto acc);
[[nodiscard]] AlVal xa_trmp_valid_binds_p(auto bs);
[[nodiscard]] AlVal xa_trmp_iface_lower_ms(auto ds, auto tlow, auto comp, auto acc);
[[nodiscard]] AlVal xa_trmp_trig_heads(auto tys, auto acc);
[[nodiscard]] AlVal xa_trmp_gid_sigs(auto mod);
[[nodiscard]] AlVal xa_trmp_gen_ident_put(auto names, auto funs, auto gctx, auto objid, auto mp);
[[nodiscard]] AlVal xa_trmp_fn_body_rec(auto hit);
[[nodiscard]] AlVal xa_trmp_unprefix(auto s, auto pfx, auto i, auto acc);

/// Prefix of every synthetic rigid parameter a projection over template variables becomes in a check copy.
[[nodiscard]] AlVal xa_trat_skolem_pfx() {
  return "__xat_at_";
}

/// Tests whether a type expression is a projection: a list headed by a declared associated type name.
[[nodiscard]] AlVal xa_trat_proj_p(auto x, auto ctx) {
  return al_and(
    al_is_pair(x),
    [&]() -> AlVal {
      return al_and(
        al_is_sym(al_head(x)),
        [&]() -> AlVal {
          return al_and(
            (!al_is_null(al_head(x))),
            [&]() -> AlVal {
              return xa_sb_has_p(al_cat("at:", al_string_downcase(al_str(al_head(x)))), ctx);
            }
          );
        }
      );
    }
  );
}

/// Owning trait of an associated type name, or nil.
[[nodiscard]] AlVal xa_trat_owner(auto alow, auto ctx) {
  const auto h = xa_avl_get(al_cat("at:", alow), ctx);
  if (al_is_null(h)) {
    return nullptr;
  } else {
    return al_tail(h);
  }
}

/// Registers each associated type of a trait in the program-wide member namespace.
[[nodiscard]] AlVal xa_trat_add_names(auto assocs, auto tlow, auto ctx) {
  if (al_is_null(al_is_pair(assocs))) {
    return ctx;
  } else {
    return xa_trat_add_names(
      al_tail(assocs),
      tlow,
      xa_avl_put(
        " ?hasat",
        true,
        xa_avl_put(al_cat("at:", al_head(al_head(assocs))), tlow, ctx)
      )
    );
  }
}

/// Validates the bounds of an associated type declaration: single-parameter traits already declared.
[[nodiscard]] AlVal xa_trat_bounds(auto xs, auto adisp, auto disp, auto ctx, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_null((al_is_pair(xs) &&
    al_is_sym(al_head(xs)) &&
    (!al_is_null(al_head(xs))) &&
    al_is_null(xa_trmp_kw_p(al_head(xs)))))) {
    throw std::runtime_error(al_str(al_cat("Trait error: malformed bound of associated type ", al_cat(adisp, al_cat(" in trait ", disp)))));
  } else {
    const auto blow = al_string_downcase(al_str(al_head(xs)));
    const auto br = xa_trmp_trec(blow, ctx);
    if (al_is_null(br) && al_truthy(xa_sb_has_p(" ?iface", ctx))) {
      return xa_trat_bounds(al_tail(xs), adisp, disp, ctx, al_cons(blow, acc));
    } else if (al_is_null(br)) {
      throw std::runtime_error(al_str(al_cat("Trait error: unknown trait ", al_cat(al_str(al_head(xs)), al_cat(" bounding associated type ", adisp)))));
    } else {
      [[maybe_unused]] const auto _a = xa_trmp_chk_arity(al_str(al_head(xs)), xa_trmp_trec_n(br), int64_t{1});
      return xa_trat_bounds(al_tail(xs), adisp, disp, ctx, al_cons(blow, acc));
    }
  }
}

/// Diagnostic for an associated type name that collides with another declaration.
[[nodiscard]] AlVal xa_trat_collide(auto adisp, auto disp, auto what) {
  throw std::runtime_error(al_str(al_cat("Trait error: associated type ", al_cat(adisp, al_cat(" of trait ", al_cat(disp, al_cat(" collides with ", what)))))));
}

/// Validates the name of one associated type against the Section 3.2 namespace rule.
[[nodiscard]] AlVal xa_trat_chk_name(auto nm, auto adisp, auto disp, auto tps, auto ctx, auto seen) {
  const auto base = xa_tr_base_name(nm);
  const auto mh = xa_avl_get(al_cat("m:", nm), ctx);
  const auto ah = xa_avl_get(al_cat("at:", nm), ctx);
  if (al_is_null(xa_tr_qual_name_ok_p(nm)) ||
    al_truthy(xa_tr_reserved_name_p(nm)) ||
    al_equal(al_at_c<0>(adisp), int64_t{33})) {
    throw std::runtime_error(al_str(al_cat("Trait error: invalid associated type name ", al_cat(adisp, al_cat(" in trait ", disp)))));
  } else if (al_truthy(xa_prim_type_name_p(base)) || al_equal(base, "record")) {
    return xa_trat_collide(adisp, disp, al_cat("builtin type ", base));
  } else if (al_truthy(xa_str_in_list_p(nm, tps))) {
    return xa_trat_collide(adisp, disp, al_cat("type parameter ", nm));
  } else if (al_truthy(xa_sb_has_p(al_cat("ty:", nm), ctx)) ||
    al_truthy(xa_sb_has_p(al_cat("tya:", nm), ctx))) {
    return xa_trat_collide(adisp, disp, al_cat("type ", nm));
  } else if (!al_is_null(mh)) {
    return xa_trat_collide(adisp, disp, al_cat("trait ", al_tail(mh)));
  } else if (!al_is_null(ah)) {
    return xa_trat_collide(adisp, disp, al_cat("trait ", al_tail(ah)));
  } else if (al_truthy(xa_sb_has_p(nm, seen))) {
    throw std::runtime_error(al_str(al_cat("Trait error: duplicate associated type ", al_cat(adisp, al_cat(" in trait ", disp)))));
  } else {
    return true;
  }
}

/// Validates every `(:type Name Bound ...)` entry of a trait into `((name-low disp (bound-low ...)) ...)`.
[[nodiscard]] AlVal xa_trat_parse_decls(auto es, auto disp, auto tlow, auto tps, auto ctx, auto seen, auto acc) {
  if (al_is_null(al_is_pair(es))) {
    return al_reverse(acc);
  } else {
    const auto e = al_head(es);
    [[maybe_unused]] const auto _sh = [&]() -> AlVal {
      if (al_truthy(xa_proper_list_p(e)) &&
        al_is_pair(al_tail(e)) &&
        al_is_sym(al_nth(int64_t{1}, e)) &&
        (!(al_is_null(al_nth(int64_t{1}, e)))) &&
        al_is_null(xa_trmp_kw_p(al_nth(int64_t{1}, e))) &&
        al_is_null(xa_decl_name_bad_p(al_nth(int64_t{1}, e)))) {
        return true;
      } else {
        throw std::runtime_error(al_str(al_cat("Trait error: malformed associated type declaration ", al_cat(al_format_sexp(e), al_cat(" in trait ", disp)))));
      }
    }();
    const auto adisp = al_str(al_nth(int64_t{1}, e));
    const auto nm = al_string_downcase(adisp);
    [[maybe_unused]] const auto _n = xa_trat_chk_name(nm, adisp, disp, tps, ctx, seen);
    const auto bs = xa_trat_bounds(al_tail(al_tail(e)), adisp, disp, ctx, nullptr);
    return xa_trat_parse_decls(
      al_tail(es),
      disp,
      tlow,
      tps,
      ctx,
      xa_avl_put(nm, true, seen),
      al_cons(al_list(nm, adisp, bs), acc)
    );
  }
}

/// Replacement map of the bare associated type names of a trait (`elem` -> `(Elem a b)`) when `binds` is nil, or
/// of an impl's bindings (`elem` -> its bound type) otherwise.
[[nodiscard]] AlVal xa_trat_bare_env(auto assocs, auto tps, auto binds, auto acc) {
  if (al_is_null(al_is_pair(assocs))) {
    return acc;
  } else {
    const auto a = al_head(assocs);
    const auto rep = al_if(al_is_null(binds), [&]() { return al_cons(al_sym(al_nth(int64_t{1}, a)), xa_tr_syms(tps, nullptr)); }, [&]() { return xa_trat_bind_of(al_head(a), binds); });
    return xa_trat_bare_env(
      al_tail(assocs),
      tps,
      binds,
      al_if(al_is_null(rep), [&]() { return acc; }, [&]() { return xa_avl_put(al_head(a), rep, acc); })
    );
  }
}

/// Bound type of one associated type in an impl's `((name . type) ...)` bindings, or nil.
[[nodiscard]] AlVal xa_trat_bind_of(auto nm, auto binds) {
  if (al_is_null(al_is_pair(binds))) {
    return nullptr;
  } else if (al_equal(nm, al_head(al_head(binds)))) {
    return al_tail(al_head(binds));
  } else {
    return xa_trat_bind_of(nm, al_tail(binds));
  }
}

/// Rewrites the bare associated type names of a type expression through `env`, leaving the head of an explicit
/// projection in place so `(Elem c)` stays a projection.
[[nodiscard]] AlVal xa_trat_bare_ty(auto ty, auto env) {
  if (al_is_null(ty)) {
    return ty;
  } else if (al_is_sym(ty)) {
    const auto h = xa_avl_get(al_string_downcase(al_str(ty)), env);
    if (al_is_null(h)) {
      return ty;
    } else {
      return al_tail(h);
    }
  } else if (al_is_pair(ty) &&
    al_is_sym(al_head(ty)) &&
    (!al_is_null(al_head(ty))) &&
    al_truthy(xa_sb_has_p(al_string_downcase(al_str(al_head(ty))), env))) {
    return al_cons(al_head(ty), xa_trat_bare_list(al_tail(ty), env, nullptr));
  } else if (al_is_pair(ty)) {
    return xa_trat_bare_list(ty, env, nullptr);
  } else {
    return ty;
  }
}

/// Spine walk of `xa-trat-bare-ty`, preserving a dotted tail.
[[nodiscard]] AlVal xa_trat_bare_list(auto xs, auto env, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_null(al_is_pair(xs))) {
    return xa_tr_rev_onto(acc, xa_trat_bare_ty1(xs, env));
  } else {
    return xa_trat_bare_list(al_tail(xs), env, al_cons(xa_trat_bare_ty1(al_head(xs), env), acc));
  }
}

/// Indirection keeping `xa-trat-bare-ty` free of non-tail direct self-recursion.
[[nodiscard]] AlVal xa_trat_bare_ty1(auto ty, auto env) {
  return xa_trat_bare_ty(ty, env);
}

/// Rewrites bare associated type names inside the method entries of a trait (`binds` nil) or the method
/// definitions of an impl: signature types directly, and the type annotations of a default body through the
/// `xa-tr-dm-subst` walker in its environment mode.
[[nodiscard]] AlVal xa_trat_expand_bare_ms(auto ms, auto assocs, auto tps, auto binds) {
  const auto env = xa_trat_bare_env(assocs, tps, binds, nullptr);
  if (al_is_null(env)) {
    return ms;
  } else {
    return xa_trat_bare_ms_loop(ms, env, nullptr);
  }
}

/// Rewrites each method entry of `xa-trat-expand-bare-ms`.
[[nodiscard]] AlVal xa_trat_bare_ms_loop(auto ms, auto env, auto acc) {
  if (al_is_null(al_is_pair(ms))) {
    return al_reverse(acc);
  } else {
    return xa_trat_bare_ms_loop(
      al_tail(ms),
      env,
      al_cons(xa_trat_bare_entry(al_head(ms), env), acc)
    );
  }
}

/// Rewrites one method entry: `(def m params -> R body ...)` (default or impl method) or `(m params -> R ...)`.
[[nodiscard]] AlVal xa_trat_bare_entry(auto m, auto env) {
  if (al_is_null(al_and(
    al_is_pair(m),
    [&]() -> AlVal {
      return al_and(
        xa_proper_list_p(m),
        [&]() -> AlVal {
          return (al_is_sym(al_head(m)) && al_is_pair(al_tail(m)));
        }
      );
    }
  ))) {
    return m;
  } else if (al_truthy(xa_str_in(xa_tr_base_name(al_string_downcase(al_str(al_head(m)))), "def", "defun")) &&
    al_is_pair(al_tail(al_tail(m)))) {
    return al_cons(al_head(m), al_cons(al_nth(int64_t{1}, m), xa_trat_bare_sig(al_tail(al_tail(m)), env, true)));
  } else {
    return al_cons(al_head(m), xa_trat_bare_sig(al_tail(m), env, nullptr));
  }
}

/// Rewrites `(params -> R rest ...)`: parameter types, the return type and, with `body`, the rest through the
/// annotation walker; without it the rest (effects and contracts) is kept.
[[nodiscard]] AlVal xa_trat_bare_sig(auto xs, auto env, auto body) {
  const auto ps = al_head(xs);
  const auto nps = al_if(al_truthy(xa_proper_list_p(ps)), [&]() { return xa_tr_dm_binders(ps, nullptr, xa_avl_put(" ?bare", env, nullptr), nullptr); }, [&]() { return ps; });
  const auto rest = al_tail(xs);
  if (al_is_pair(rest) &&
    al_is_sym(al_head(rest)) &&
    al_equal(al_str(al_head(rest)), "->") &&
    al_is_pair(al_tail(rest))) {
    return al_cons(nps, al_cons(al_head(rest), al_cons(xa_trat_bare_ty(al_nth(int64_t{1}, rest), env), al_if(al_truthy(body), [&]() { return xa_tr_dm_subst(al_tail(al_tail(rest)), nullptr, xa_avl_put(" ?bare", env, nullptr)); }, [&]() { return al_tail(al_tail(rest)); }))));
  } else {
    return al_cons(nps, al_if(al_truthy(body), [&]() { return xa_tr_dm_subst(rest, nullptr, xa_avl_put(" ?bare", env, nullptr)); }, [&]() { return rest; }));
  }
}

/// The declaration of the associated type a binding names (matched by base name, so a module-qualified trait's
/// `m/elem` and an impl's bare `Elem` agree), or nil.
[[nodiscard]] AlVal xa_trat_find_decl(auto nm, auto assocs) {
  if (al_is_null(assocs)) {
    return nullptr;
  } else if (al_equal(xa_tr_base_name(al_head(al_head(assocs))), xa_tr_base_name(nm))) {
    return al_head(assocs);
  } else {
    return xa_trat_find_decl(nm, al_tail(assocs));
  }
}

/// Validates every `(:type Name T)` entry of an impl into `((name-low . T) ...)`: each associated type of the trait
/// bound exactly once, by a closed type over the impl's own variables (Section 3.3).
[[nodiscard]] AlVal xa_trat_parse_bindings(auto es, auto trec, auto tdisp, auto tydisp, auto ivs, auto ctx, auto acc) {
  if (al_is_null(al_is_pair(es))) {
    return xa_trat_chk_all_bound(xa_trmp_trec_assocs(trec), acc, tdisp, tydisp);
  } else {
    const auto e = al_head(es);
    [[maybe_unused]] const auto _sh = [&]() -> AlVal {
      if (al_truthy(xa_proper_list_p(e)) &&
        al_equal(xa_list_len(e), int64_t{3}) &&
        al_is_sym(al_nth(int64_t{1}, e)) &&
        (!(al_is_null(al_nth(int64_t{1}, e))))) {
        return true;
      } else {
        throw std::runtime_error(al_str(al_cat("Impl error: malformed associated type binding ", al_cat(al_format_sexp(e), al_cat(" in impl of trait ", al_cat(tdisp, al_cat(" for ", tydisp)))))));
      }
    }();
    const auto d = xa_trat_find_decl(
      al_string_downcase(al_str(al_nth(int64_t{1}, e))),
      xa_trmp_trec_assocs(trec)
    );
    [[maybe_unused]] const auto _k = [&]() -> AlVal {
      if (al_is_null(d)) {
        throw std::runtime_error(al_str(al_cat("Impl error: trait ", al_cat(tdisp, al_cat(" has no associated type ", al_str(al_nth(int64_t{1}, e)))))));
      } else {
        return true;
      }
    }();
    [[maybe_unused]] const auto _dup = [&]() -> AlVal {
      if (al_is_null(xa_trat_bind_of(al_head(d), acc))) {
        return true;
      } else {
        throw std::runtime_error(al_str(al_cat("Impl error: duplicate binding of associated type ", al_cat(al_nth(int64_t{1}, d), al_cat(" in impl of trait ", al_cat(tdisp, al_cat(" for ", tydisp)))))));
      }
    }();
    const auto ty = xa_tr_exp_ty(al_nth(int64_t{2}, e), ivs, ctx);
    [[maybe_unused]] const auto _v = xa_trat_chk_binding(al_nth(int64_t{2}, e), al_nth(int64_t{1}, d), ivs, ctx);
    [[maybe_unused]] const auto _ve = xa_trat_chk_binding(ty, al_nth(int64_t{1}, d), ivs, ctx);
    return xa_trat_parse_bindings(
      al_tail(es),
      trec,
      tdisp,
      tydisp,
      ivs,
      ctx,
      al_cons(al_cons(al_head(d), ty), acc)
    );
  }
}

/// Fails when an impl leaves an associated type of its trait unbound.
[[nodiscard]] AlVal xa_trat_chk_all_bound(auto assocs, auto binds, auto tdisp, auto tydisp) {
  if (al_is_null(assocs)) {
    return al_reverse(binds);
  } else if (al_is_null(xa_trat_bind_of(al_head(al_head(assocs)), binds))) {
    throw std::runtime_error(al_str(al_cat("Impl error: impl of trait ", al_cat(tdisp, al_cat(" for ", al_cat(tydisp, al_cat(" does not bind associated type ", al_nth(int64_t{1}, al_head(assocs)))))))));
  } else {
    return xa_trat_chk_all_bound(al_tail(assocs), binds, tdisp, tydisp);
  }
}

/// Tests whether a type alias name is a refinement alias `(type Port (i64 p pred))`.
[[nodiscard]] AlVal xa_trat_refined_alias_p(auto nm, auto ctx) {
  const auto h = xa_avl_get(al_cat("tyar:", nm), ctx);
  return al_and(h, [&]() -> AlVal { return al_tail(h); });
}

/// Validates the shape of one associated type binding: no uniqueness annotation, no effect, length or row
/// variable the impl does not declare (it declares none), and no refined alias.
[[nodiscard]] AlVal xa_trat_chk_binding(auto ty, auto adisp, auto ivs, auto ctx) {
  return xa_trat_chk_bind_loop(al_list(ty), ty, adisp, ivs, ctx);
}

/// Diagnostic for a binding naming an undeclared variable.
[[nodiscard]] AlVal xa_trat_undeclared(auto whole, auto x) {
  throw std::runtime_error(al_str(al_cat("Type error: associated type binding ", al_cat(al_format_sexp(whole), al_cat(" names undeclared variable ", al_str(x))))));
}

/// Explicit-stack walk of `xa-trat-chk-binding` over the type positions of a binding.
[[nodiscard]] AlVal xa_trat_chk_bind_loop(auto stk, auto whole, auto adisp, auto ivs, auto ctx) {
  if (al_is_null(stk)) {
    return true;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_null(x) || al_is_int(x) || al_is_str(x)) {
      return xa_trat_chk_bind_loop(rem, whole, adisp, ivs, ctx);
    } else if (al_is_sym(x)) {
      [[maybe_unused]] const auto _s = xa_trat_chk_bind_sym(x, whole, adisp, ivs, ctx);
      return xa_trat_chk_bind_loop(rem, whole, adisp, ivs, ctx);
    } else if (al_is_null(al_and(
      al_is_pair(x),
      [&]() -> AlVal {
        return al_and(
          xa_proper_list_p(x),
          [&]() -> AlVal {
            return (al_is_sym(al_head(x)) && (!al_is_null(al_head(x))));
          }
        );
      }
    ))) {
      return xa_trat_undeclared(whole, al_format_sexp(x));
    } else {
      return xa_trat_chk_bind_loop(
        xa_append_fast(xa_trat_bind_kids(x, whole, adisp, ivs, ctx), rem),
        whole,
        adisp,
        ivs,
        ctx
      );
    }
  }
}

/// Pushes the type positions of one compound binding type onto the walk stack, after checking its head.
[[nodiscard]] AlVal xa_trat_bind_kids(auto x, auto whole, auto adisp, [[maybe_unused]] auto ivs, auto ctx) {
  const auto h = al_string_downcase(al_str(al_head(x)));
  if (al_equal(al_at_c<0>(h), int64_t{33})) {
    throw std::runtime_error(al_str(al_cat("Type error: associated type ", al_cat(adisp, " cannot be bound to a unique type"))));
  } else if (al_equal(h, "quote")) {
    return nullptr;
  } else if (al_equal(h, "record")) {
    return xa_trat_bind_rec_kids(x, whole);
  } else if (al_equal(h, "dyn") && al_equal(xa_list_len(x), int64_t{2})) {
    return xa_trat_bind_dyn_kids(al_nth(int64_t{1}, x), whole, adisp, ctx);
  } else if (al_truthy(xa_trdyn_name_p(h))) {
    return xa_trat_dyn_eff_kids(al_tail(x), nullptr);
  } else if (!al_is_null(xa_vecn_parse(x))) {
    const auto pr = xa_vecn_parse(x);
    if (al_is_null(xa_vecn_len_ok_p(al_nth(int64_t{2}, pr)))) {
      return xa_trat_undeclared(whole, al_nth(int64_t{2}, pr));
    } else if (al_equal(al_nth(int64_t{0}, pr), "vec")) {
      return al_list(al_nth(int64_t{1}, pr));
    } else {
      return nullptr;
    }
  } else if (al_equal(h, "fn") &&
    al_is_pair(al_tail(x)) &&
    al_truthy(xa_proper_list_p(al_nth(int64_t{1}, x)))) {
    return xa_append_fast(al_nth(int64_t{1}, x), xa_trat_fn_tail(al_tail(al_tail(x))));
  } else if (al_truthy(xa_trat_refined_alias_p(h, ctx))) {
    throw std::runtime_error(al_str(al_cat("Type error: associated type ", al_cat(adisp, al_cat(" cannot be bound to the refined alias ", al_cat(al_str(al_head(x)), "; bind its base type"))))));
  } else if (al_truthy(xa_builtin_type_ctor_p(h)) ||
    al_truthy(xa_sb_has_p(al_cat("ty:", h), ctx)) ||
    al_truthy(xa_sb_has_p(al_cat("tya:", h), ctx)) ||
    al_truthy(xa_sb_has_p(al_cat("at:", h), ctx))) {
    return al_tail(x);
  } else {
    return xa_trat_undeclared(whole, al_format_sexp(al_head(x)));
  }
}

/// Wave-T15 A+B: type positions of a structural record binding `(record (:k T) ... [&open])`: its field types (the
/// field grammar checked by `xa-rec-parse`). A binding names no row variable (Section 3.3), not even an impl variable.
[[nodiscard]] AlVal xa_trat_bind_rec_kids(auto x, auto whole) {
  const auto rv = xa_rec_p_row(xa_rec_parse(x));
  if (!al_is_null(rv)) {
    return xa_trat_undeclared(whole, rv);
  } else {
    return xa_rec_raw_field_types(x);
  }
}

/// Type positions of a `(dyn spec)` associated type binding: validates the spec's trait and collects its effect
/// arguments and associated-type binding values for the binding walk.
[[nodiscard]] AlVal xa_trat_bind_dyn_kids(auto spec, [[maybe_unused]] auto whole, [[maybe_unused]] auto adisp, auto ctx) {
  const auto p = xa_trdyn_spec_parse(spec);
  const auto tlow = al_nth(int64_t{0}, p);
  [[maybe_unused]] const auto _k = [&]() -> AlVal {
    if (al_is_null(xa_trmp_trec(tlow, ctx))) {
      throw std::runtime_error(al_str(al_cat("Type error: unknown trait ", al_cat(tlow, " in a dyn type"))));
    } else {
      return true;
    }
  }();
  return xa_trat_dyn_eff_kids(
    al_nth(int64_t{1}, p),
    xa_trat_dyn_val_kids(al_nth(int64_t{2}, p), nullptr)
  );
}

/// Collects the value types of `(name . type)` associated-type bindings inside a `(dyn ...)` spec.
[[nodiscard]] AlVal xa_trat_dyn_val_kids(auto bs, auto acc) {
  if (al_is_null(bs)) {
    return acc;
  } else {
    return xa_trat_dyn_val_kids(al_tail(bs), al_cons(al_tail(al_head(bs)), acc));
  }
}

/// Flattens `(dyn ...)` effect arguments (bare `!cap` or `(!cap1 !cap2)`) onto `acc` for symbol validation.
[[nodiscard]] AlVal xa_trat_dyn_eff_kids(auto es, auto acc) {
  if (al_is_null(es)) {
    return acc;
  } else if (al_is_pair(al_head(es))) {
    return xa_trat_dyn_eff_kids(al_tail(es), xa_append_fast(al_head(es), acc));
  } else {
    return xa_trat_dyn_eff_kids(al_tail(es), al_cons(al_head(es), acc));
  }
}

/// Type positions of a function type's tail `(R [effects])`: the return type, and each effect token of a
/// concrete effect list on its own (so `(!io !fs)` is read as effects, never as a unique type).
[[nodiscard]] AlVal xa_trat_fn_tail(auto xs) {
  if (al_is_null(al_is_pair(xs))) {
    return nullptr;
  } else if (al_is_pair(al_tail(xs)) &&
    al_is_pair(al_nth(int64_t{1}, xs)) &&
    al_truthy(xa_proper_list_p(al_nth(int64_t{1}, xs))) &&
    al_is_sym(al_head(al_nth(int64_t{1}, xs))) &&
    al_truthy(xa_sym_bang_p(al_head(al_nth(int64_t{1}, xs))))) {
    return al_cons(al_head(xs), xa_append_fast(al_nth(int64_t{1}, xs), al_tail(al_tail(xs))));
  } else {
    return xs;
  }
}

/// Checks one symbol in a type position of a binding: a declared or builtin type, an impl variable, a projection
/// head or a concrete capability; a uniqueness annotation or any other name is rejected.
[[nodiscard]] AlVal xa_trat_chk_bind_sym(auto x, auto whole, auto adisp, auto ivs, auto ctx) {
  const auto raw = al_str(x);
  const auto low = al_string_downcase(raw);
  if (al_equal(al_at_c<0>(raw), int64_t{33})) {
    const auto k = xa_eff_token_name(x);
    if (al_eq(k, al_sym("cap"))) {
      return true;
    } else if (al_is_null(k)) {
      throw std::runtime_error(al_str(al_cat("Type error: associated type ", al_cat(adisp, " cannot be bound to a unique type"))));
    } else {
      return xa_trat_undeclared(whole, raw);
    }
  } else if (al_truthy(xa_trat_refined_alias_p(low, ctx))) {
    throw std::runtime_error(al_str(al_cat("Type error: associated type ", al_cat(adisp, al_cat(" cannot be bound to the refined alias ", al_cat(raw, "; bind its base type"))))));
  } else if (al_truthy(xa_str_in_list_p(low, ivs)) ||
    al_truthy(xa_prim_type_name_p(low)) ||
    al_truthy(xa_sb_has_p(al_cat("ty:", low), ctx)) ||
    al_truthy(xa_sb_has_p(al_cat("tya:", low), ctx)) ||
    al_truthy(xa_sb_has_p(al_cat("at:", low), ctx)) ||
    al_truthy(xa_trdyn_name_p(low)) ||
    al_truthy(xa_str_in(low, "t", "nil"))) {
    return true;
  } else {
    return xa_trat_undeclared(whole, raw);
  }
}

/// Records a `(type Name body)` alias name for the namespace checks (`tya:`), and `tyar:` when its body is a
/// refinement `(Base var pred)` or mentions any refined alias, which an associated type binding may not name.
[[nodiscard]] AlVal xa_trat_note_alias(auto f, auto disp, auto ctx) {
  const auto low = al_string_downcase(disp);
  const auto hdr = al_nth(int64_t{1}, f);
  const auto tps = al_if(al_is_pair(hdr), [&]() { return xa_str_list_to_avl(xa_tr_hdr_tvs(al_tail(hdr), nullptr), nullptr); }, [&]() { return nullptr; });
  const auto b = al_if(al_is_pair(al_tail(al_tail(f))), [&]() { return al_nth(int64_t{2}, f); }, [&]() { return nullptr; });
  const auto ref = al_and(
    al_is_pair(b),
    [&]() -> AlVal {
      return al_and(
        xa_proper_list_p(b),
        [&]() -> AlVal {
          return (al_equal(xa_list_len(b), int64_t{3}) &&
            al_is_sym(al_nth(int64_t{1}, b)) &&
            al_is_pair(al_nth(int64_t{2}, b)));
        }
      );
    }
  );
  return xa_avl_put(
    al_cat("tyar:", low),
    al_or(
      ref,
      [&]() -> AlVal {
        return al_or(
          xa_trat_refined_alias_p(low, ctx),
          [&]() -> AlVal {
            return xa_trat_ty_has_ref_p(al_list(b), tps, nullptr, ctx);
          }
        );
      }
    ),
    xa_avl_put(al_cat("tya:", low), disp, ctx)
  );
}

/// Diagnostic of an exhausted shared work budget.
[[nodiscard]] AlVal xa_trat_budget_err(auto tlow, auto ctx) {
  throw std::runtime_error(al_str(al_cat("Type error: trait resolution for ", al_cat(xa_tr_trait_disp(tlow, ctx), " exceeded its work budget"))));
}

/// Normalizes every projection inside a type expression whose arguments select an impl: `self` (an impl's own
/// `(trait patterns bindings)` while it is being lowered) first, then the concrete `ab:` bindings and the
/// parameterized `pp:` records. A projection no impl selects is kept (abstract), with normalized arguments.
/// Returns the normalized type; the work budget and the active-path visited set fail closed on a cycle.
[[nodiscard]] AlVal xa_trat_normalize(auto ty, auto ctx, auto self) {
  if (al_is_null(al_is_pair(ty)) || al_is_null(xa_trat_has_proj_p(ty, ctx))) {
    return ty;
  } else {
    return al_head(xa_trat_norm(ty, ctx, self, xa_trmp_budget(), nullptr));
  }
}

/// Tests whether a type expression contains any projection.
[[nodiscard]] AlVal xa_trat_has_proj_p(auto ty, auto ctx) {
  return xa_trat_has_proj_loop(al_list(ty), ctx);
}

/// Explicit-stack walk of `xa-trat-has-proj-p`.
[[nodiscard]] AlVal xa_trat_has_proj_loop(auto stk, auto ctx) {
  if (al_is_null(stk)) {
    return nullptr;
  } else if (al_is_null(al_is_pair(al_head(stk)))) {
    return xa_trat_has_proj_loop(al_tail(stk), ctx);
  } else if (al_truthy(xa_trat_proj_p(al_head(stk), ctx))) {
    return true;
  } else {
    return xa_trat_has_proj_loop(
      al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))),
      ctx
    );
  }
}

/// Normalizes one type under a budget and a visited path, returning `(type . budget)`.
[[nodiscard]] AlVal xa_trat_norm(auto ty, auto ctx, auto self, auto bud, auto path) {
  if (al_is_null(al_is_pair(ty))) {
    return al_cons(ty, bud);
  } else if (al_truthy(xa_trat_proj_p(ty, ctx))) {
    const auto ra = xa_trat_norm_list(al_tail(ty), ctx, self, bud, path, nullptr);
    return xa_trat_norm_proj(al_cons(al_head(ty), al_head(ra)), ctx, self, al_tail(ra), path);
  } else {
    const auto ra = xa_trat_norm_list(ty, ctx, self, bud, path, nullptr);
    return al_cons(al_head(ra), al_tail(ra));
  }
}

/// Normalizes each element of a list, threading the budget; returns `(list . budget)` (a dotted tail is kept).
[[nodiscard]] AlVal xa_trat_norm_list(auto xs, auto ctx, auto self, auto bud, auto path, auto acc) {
  if (al_is_null(xs)) {
    return al_cons(al_reverse(acc), bud);
  } else if (al_is_null(al_is_pair(xs))) {
    return al_cons(xa_tr_rev_onto(acc, xs), bud);
  } else {
    const auto r = xa_trat_norm1(al_head(xs), ctx, self, bud, path);
    return xa_trat_norm_list(al_tail(xs), ctx, self, al_tail(r), path, al_cons(al_head(r), acc));
  }
}

/// Indirection keeping `xa-trat-norm` free of non-tail direct self-recursion.
[[nodiscard]] AlVal xa_trat_norm1(auto ty, auto ctx, auto self, auto bud, auto path) {
  return xa_trat_norm(ty, ctx, self, bud, path);
}

/// Resolves one projection whose arguments are already normalized: the bound type of the impl its arguments
/// select, normalized in turn; the projection itself when no impl is selected.
[[nodiscard]] AlVal xa_trat_norm_proj(auto p, auto ctx, auto self, auto bud, auto path) {
  const auto alow = al_string_downcase(al_str(al_head(p)));
  const auto tlow = xa_trat_owner(alow, ctx);
  const auto trec = xa_trmp_trec(tlow, ctx);
  [[maybe_unused]] const auto _ar = xa_trmp_chk_arity(al_str(al_head(p)), xa_trmp_trec_n(trec), xa_list_len(al_tail(p)));
  const auto key = al_cat("normalize|", xa_tr_k3(tlow, al_format_sexp(xa_trmp_keys(al_tail(p), nullptr)), alow));
  [[maybe_unused]] const auto _b = al_if((bud <= int64_t{0}), [&]() { return xa_trat_budget_err(tlow, ctx); }, [&]() { return true; });
  [[maybe_unused]] const auto _c = [&]() -> AlVal {
    if (al_truthy(xa_str_in_list_p(key, path))) {
      throw std::runtime_error(al_str(al_cat("Type error: trait resolution for ", al_cat(xa_tr_trait_disp(tlow, ctx), " is cyclic"))));
    } else {
      return true;
    }
  }();
  const auto hit = xa_trat_lookup(alow, tlow, al_tail(p), ctx, self);
  if (al_is_null(hit)) {
    return al_cons(p, (bud - int64_t{1}));
  } else {
    return xa_trat_norm1(hit, ctx, self, (bud - int64_t{1}), al_cons(key, path));
  }
}

/// Bound type of associated type `alow` at the argument tuple `tys` of trait `tlow`, or nil when no impl matches.
[[nodiscard]] AlVal xa_trat_lookup(auto alow, auto tlow, auto tys, auto ctx, auto self) {
  const auto sh = al_if((al_truthy(self) && al_equal(al_nth(int64_t{0}, self), tlow)), [&]() { return xa_trmp_pats_match(al_nth(int64_t{1}, self), tys, nullptr); }, [&]() { return al_sym("fail"); });
  const auto ident = al_if(al_truthy(xa_trmp_closed_tuple_p(tys)), [&]() { return xa_trmp_tuple_ident(tys); }, [&]() { return nullptr; });
  const auto ab = al_if(al_is_null(ident), [&]() { return nullptr; }, [&]() { return xa_avl_get(al_cat("ab:", xa_tr_k2(tlow, ident)), ctx); });
  if (al_is_null(al_eq(sh, al_sym("fail")))) {
    return xa_trat_bound_in(alow, al_nth(int64_t{2}, self), sh);
  } else if (!al_is_null(ab)) {
    return xa_trat_must_bind(alow, tlow, tys, xa_trat_bound_in(alow, al_tail(ab), nullptr), ctx);
  } else if (al_truthy(ident) && al_truthy(xa_sb_has_p(al_cat("i:", xa_tr_k2(tlow, ident)), ctx))) {
    return xa_trat_must_bind(alow, tlow, tys, nullptr, ctx);
  } else {
    return xa_trat_lookup_pp(alow, tys, xa_trmp_pp_of(tlow, ctx), ctx);
  }
}

/// A selected impl that lacks the binding (an impl seeded from a sibling unit whose own compile rejects it) fails
/// with the same diagnostic that compile reports, whichever unit is built first.
[[nodiscard]] AlVal xa_trat_must_bind(auto alow, auto tlow, auto tys, auto b, auto ctx) {
  if (al_is_null(b)) {
    throw std::runtime_error(al_str(al_cat("Impl error: impl of trait ", al_cat(xa_tr_trait_disp(tlow, ctx), al_cat(" for ", al_cat(al_if(al_is_null(al_tail(tys)), [&]() { return xa_tr_ty_show(al_head(tys)); }, [&]() { return xa_trmp_tuple_show(tys); }), al_cat(" does not bind associated type ", alow)))))));
  } else {
    return b;
  }
}

/// Searches the parameterized impls of a trait for one whose patterns match a tuple.
[[nodiscard]] AlVal xa_trat_lookup_pp(auto alow, auto tys, auto pps, auto ctx) {
  if (al_is_null(pps)) {
    return nullptr;
  } else {
    const auto env = xa_trmp_pats_match(al_head(al_head(pps)), tys, nullptr);
    if (al_eq(env, al_sym("fail"))) {
      return xa_trat_lookup_pp(alow, tys, al_tail(pps), ctx);
    } else if (al_truthy(xa_trmp_closed_tuple_p(tys)) &&
      al_is_null(xa_tr_has_cps_p(
        al_nth(int64_t{1}, al_head(pps)),
        xa_tr_env_tys(al_nth(int64_t{1}, al_head(pps)), env, nullptr),
        ctx,
        int64_t{1}
      ))) {
      throw std::runtime_error(al_str(al_cat("Type error: types ", al_cat(xa_trmp_tuple_show(tys), al_cat(" do not satisfy the element constraints of the impl that would bind associated type ", alow)))));
    } else {
      return xa_trat_bound_in(alow, al_nth(int64_t{3}, al_head(pps)), env);
    }
  }
}

/// One binding of an impl's bindings, instantiated at the pattern environment `env` (nil when none).
[[nodiscard]] AlVal xa_trat_bound_in(auto alow, auto binds, auto env) {
  const auto b = xa_trat_bind_of_base(alow, binds);
  if (al_is_null(b)) {
    return nullptr;
  } else if (al_is_null(env)) {
    return b;
  } else {
    return xa_tr_subst_env(b, env);
  }
}

/// One binding by base name.
[[nodiscard]] AlVal xa_trat_bind_of_base(auto nm, auto binds) {
  if (al_is_null(al_is_pair(binds))) {
    return nullptr;
  } else if (al_equal(xa_tr_base_name(al_head(al_head(binds))), xa_tr_base_name(nm))) {
    return al_tail(al_head(binds));
  } else {
    return xa_trat_bind_of_base(nm, al_tail(binds));
  }
}

/// Normalizes the projections of a type the rewriter computed; inside a template's abstract check copy (`" ?abs"`)
/// a projection still open over the template's variables becomes its synthetic rigid parameter, or the type an
/// equality constraint (`" ?eqs"`) fixes it to. The identity when the program declares no associated type. The
/// type parameters still bound in `tps` are protected while impls are selected (`xa-trmp-norm-prot`).
[[nodiscard]] AlVal xa_trat_fix_ty(auto ty, auto tps, auto ctx) {
  if (al_is_null(al_is_pair(ty)) || al_is_null(xa_sb_has_p(" ?hasat", ctx))) {
    return ty;
  } else {
    const auto n = xa_trmp_norm_prot(ty, tps, ctx);
    if (al_truthy(xa_tr_abs_p(tps))) {
      return xa_trat_skolemize(n, tps, ctx);
    } else {
      return n;
    }
  }
}

/// Replaces every open projection of a normalized type by its equality-constrained type or synthetic parameter.
[[nodiscard]] AlVal xa_trat_skolemize(auto ty, auto tps, auto ctx) {
  if (al_is_null(al_is_pair(ty))) {
    return ty;
  } else if (al_truthy(xa_trat_proj_p(ty, ctx)) && al_truthy(xa_tr_ty_open_p(ty, tps))) {
    const auto eh = xa_avl_get(" ?eqs", tps);
    const auto hit = al_if(al_is_null(eh), [&]() { return nullptr; }, [&]() { return xa_trat_eq_lookup(xa_tr_ty_key(ty), al_tail(eh)); });
    if (al_is_null(hit)) {
      return al_sym(xa_trat_skolem_name(ty));
    } else if (al_truthy(xa_avl_get(" ?eqv", tps))) {
      return hit;
    } else {
      return xa_trat_skolemize1(hit, xa_avl_put(" ?eqv", true, tps), ctx);
    }
  } else {
    return xa_trat_skolem_list(ty, tps, ctx, nullptr);
  }
}

/// Spine walk of `xa-trat-skolemize`.
[[nodiscard]] AlVal xa_trat_skolem_list(auto xs, auto tps, auto ctx, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_null(al_is_pair(xs))) {
    return xa_tr_rev_onto(acc, xs);
  } else {
    return xa_trat_skolem_list(
      al_tail(xs),
      tps,
      ctx,
      al_cons(xa_trat_skolemize1(al_head(xs), tps, ctx), acc)
    );
  }
}

/// Indirection keeping `xa-trat-skolemize` free of non-tail direct self-recursion.
[[nodiscard]] AlVal xa_trat_skolemize1(auto ty, auto tps, auto ctx) {
  return xa_trat_skolemize(ty, tps, ctx);
}

/// Type an equality constraint `((projection-key . T) ...)` fixes a projection to, or nil.
[[nodiscard]] AlVal xa_trat_eq_lookup(auto k, auto eqs) {
  if (al_is_null(eqs)) {
    return nullptr;
  } else if (al_equal(k, al_head(al_head(eqs)))) {
    return al_tail(al_head(eqs));
  } else {
    return xa_trat_eq_lookup(k, al_tail(eqs));
  }
}

/// Name of the synthetic rigid parameter of a projection: `__xat_at_<name>_<arg>...` (z-encoded components), so
/// equal projections share one name and no user name can take it (`__xat_` is reserved).
[[nodiscard]] AlVal xa_trat_skolem_name(auto p) {
  return al_cat(xa_trat_skolem_pfx(), al_cat(xa_tr_zenc(al_str(al_head(p))), xa_trat_skolem_args(al_tail(p), "")));
}

/// Appends `_<component>` per projection argument.
[[nodiscard]] AlVal xa_trat_skolem_args(auto xs, auto acc) {
  if (al_is_null(al_is_pair(xs))) {
    return acc;
  } else {
    const auto c = xa_tr_ty_comp(al_head(xs));
    return xa_trat_skolem_args(
      al_tail(xs),
      al_cat(acc, al_cat("_", al_if(al_is_null(c), [&]() { return xa_tr_zenc(al_format_sexp(al_head(xs))); }, [&]() { return c; })))
    );
  }
}

/// Open projections of a form (signature and body), deduplicated by key: the synthetic parameters a check copy
/// declares.
[[nodiscard]] AlVal xa_trat_collect_projs(auto stk, auto tps, auto ctx, auto seen, auto acc) {
  if (al_is_null(stk)) {
    return al_reverse(acc);
  } else if (al_is_null(al_is_pair(al_head(stk)))) {
    return xa_trat_collect_projs(al_tail(stk), tps, ctx, seen, acc);
  } else if (al_truthy(xa_trat_proj_p(al_head(stk), ctx)) &&
    al_truthy(xa_tr_ty_open_p(al_head(stk), tps))) {
    const auto k = xa_tr_ty_key(al_head(stk));
    return xa_trat_collect_projs(
      al_tail(stk),
      tps,
      ctx,
      xa_avl_put(k, true, seen),
      al_if(al_truthy(xa_sb_has_p(k, seen)), [&]() { return acc; }, [&]() { return al_cons(al_head(stk), acc); })
    );
  } else if (al_is_sym(al_head(al_head(stk))) &&
    al_equal(al_string_downcase(al_str(al_head(al_head(stk)))), "__xa_uniq") &&
    al_is_pair(al_tail(al_head(stk))) &&
    al_is_pair(al_tail(al_tail(al_head(stk)))) &&
    al_is_pair(al_tail(al_tail(al_tail(al_head(stk)))))) {
    const auto q = al_nth(int64_t{3}, al_head(stk));
    return xa_trat_collect_projs(
      al_cons(al_nth(int64_t{2}, al_head(stk)), [&]() -> AlVal {
        if (al_is_pair(q) &&
          al_is_sym(al_head(q)) &&
          al_equal(al_string_downcase(al_str(al_head(q))), "quote") &&
          al_is_pair(al_tail(q))) {
          return al_cons(al_nth(int64_t{1}, q), al_tail(stk));
        } else {
          return al_tail(stk);
        }
      }()),
      tps,
      ctx,
      seen,
      acc
    );
  } else if (al_is_sym(al_head(al_head(stk))) &&
    al_equal(al_string_downcase(al_str(al_head(al_head(stk)))), "quote")) {
    return xa_trat_collect_projs(al_tail(stk), tps, ctx, seen, acc);
  } else {
    return xa_trat_collect_projs(
      al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))),
      tps,
      ctx,
      seen,
      acc
    );
  }
}

/// Adds each synthetic parameter of `projs` (not fixed by an equality constraint) to the abstract mode map with the
/// bounds its associated type declares, returning `(mode-map . header-symbols)`. A projection that normalized to a
/// plain type (the binding of the parameterized impl a default method's check copy belongs to) needs none.
[[nodiscard]] AlVal xa_trat_add_skolems(auto projs, auto tps, auto ctx, auto hs) {
  if (al_is_null(projs)) {
    return al_cons(tps, al_reverse(hs));
  } else if (al_is_null(al_is_pair(al_head(projs)))) {
    return xa_trat_add_skolems(al_tail(projs), tps, ctx, hs);
  } else {
    return xa_trat_add_skolems_1(projs, tps, ctx, hs);
  }
}

/// One projection of `xa-trat-add-skolems`.
[[nodiscard]] AlVal xa_trat_add_skolems_1(auto projs, auto tps, auto ctx, auto hs) {
  const auto p = al_head(projs);
  const auto eh = xa_avl_get(" ?eqs", tps);
  const auto fixed = al_and(eh, [&]() -> AlVal { return xa_trat_eq_lookup(xa_tr_ty_key(p), al_tail(eh)); });
  const auto nm = xa_trat_skolem_name(p);
  const auto bs = xa_trat_assoc_bounds(al_string_downcase(al_str(al_head(p))), ctx);
  if (al_truthy(fixed) || al_truthy(xa_str_in_list_p(nm, xa_trat_sym_names(hs, nullptr)))) {
    return xa_trat_add_skolems(al_tail(projs), tps, ctx, hs);
  } else {
    return xa_trat_add_skolems(
      al_tail(projs),
      xa_avl_put(nm, bs, tps),
      ctx,
      al_cons(al_sym(nm), hs)
    );
  }
}

/// Lowercase names of a symbol list.
[[nodiscard]] AlVal xa_trat_sym_names(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xa_trat_sym_names(al_tail(xs), al_cons(al_string_downcase(al_str(al_head(xs))), acc));
  }
}

/// Declared bounds of an associated type (lowercase trait names), from its owning trait's record.
[[nodiscard]] AlVal xa_trat_assoc_bounds(auto alow, auto ctx) {
  const auto tlow = xa_trat_owner(alow, ctx);
  const auto trec = al_if(al_is_null(tlow), [&]() { return nullptr; }, [&]() { return xa_trmp_trec(tlow, ctx); });
  const auto d = al_if(al_is_null(trec), [&]() { return nullptr; }, [&]() { return xa_trat_find_decl(alow, xa_trmp_trec_assocs(trec)); });
  if (al_is_null(d)) {
    return nullptr;
  } else {
    return al_nth(int64_t{2}, d);
  }
}

/// Substitution through a specialization's or check copy's `" ?sub"` map, then projection fixing through its
/// `" ?fix"` entry `(ctx . mode-map)`: the instantiation of every local annotation of a rewritten body.
[[nodiscard]] AlVal xa_trat_subst_sub(auto ty, auto sub) {
  const auto r = xa_tr_subst_env(ty, sub);
  const auto fx = xa_avl_get(" ?fix", sub);
  if (al_is_null(fx)) {
    return r;
  } else {
    return xa_trat_fix_ty(r, al_tail(al_tail(fx)), al_head(al_tail(fx)));
  }
}

/// Pushes the field value types of a `(record ...)` / `(!record ...)` form onto `stk`, stopping at `&open` so a
/// row variable is never mistaken for a refined alias.
[[nodiscard]] AlVal xa_trat_rec_ref_kids(auto items, auto stk) {
  if (al_is_null(al_is_pair(items))) {
    return stk;
  } else if (al_truthy(xa_rec_sym_is_p(al_head(items), "&open"))) {
    return stk;
  } else {
    const auto it = al_head(items);
    return xa_trat_rec_ref_kids(
      al_tail(items),
      [&]() -> AlVal {
        if (al_is_null((al_is_pair(it) && al_is_pair(al_tail(it))))) {
          return stk;
        } else if (al_is_pair(al_tail(al_tail(it)))) {
          return al_cons(al_nth(int64_t{2}, it), stk);
        } else {
          return al_cons(al_nth(int64_t{1}, it), stk);
        }
      }()
    );
  }
}

/// Explicit-stack test of whether a type expression mentions any refined alias in `ctx` (outside `tps` and
/// quoted singleton symbols) or contains an inline refinement `(Base var pred)` when `tnames` is provided.
[[nodiscard]] AlVal xa_trat_ty_has_ref_p(auto stk, auto tps, auto tnames, auto ctx) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_null(x) || al_is_int(x) || al_is_str(x)) {
      return xa_trat_ty_has_ref_p(rem, tps, tnames, ctx);
    } else if (al_is_sym(x)) {
      const auto low = al_string_downcase(al_str(x));
      if (al_is_null(al_and(tps, [&]() -> AlVal { return xa_sb_has_p(low, tps); })) &&
        al_truthy(xa_trat_refined_alias_p(low, ctx))) {
        return true;
      } else {
        return xa_trat_ty_has_ref_p(rem, tps, tnames, ctx);
      }
    } else if (al_is_null(al_and(
      al_is_pair(x),
      [&]() -> AlVal {
        return al_and(
          xa_proper_list_p(x),
          [&]() -> AlVal {
            return (al_is_sym(al_head(x)) && (!al_is_null(al_head(x))));
          }
        );
      }
    ))) {
      return xa_trat_ty_has_ref_p(rem, tps, tnames, ctx);
    } else {
      const auto h = al_string_downcase(al_str(al_head(x)));
      if (al_equal(h, "quote") || al_equal(h, "struct")) {
        return xa_trat_ty_has_ref_p(rem, tps, tnames, ctx);
      } else if (al_truthy(tnames) && al_equal(xa_ref_spec_kind(x, tnames, tps), int64_t{2})) {
        return true;
      } else if (al_is_null(al_and(tps, [&]() -> AlVal { return xa_sb_has_p(h, tps); })) &&
        al_truthy(xa_trat_refined_alias_p(h, ctx))) {
        return true;
      } else if (al_truthy(xa_rec_type_p(x))) {
        return xa_trat_ty_has_ref_p(xa_trat_rec_ref_kids(al_tail(x), rem), tps, tnames, ctx);
      } else if (al_equal(h, "fn") &&
        al_is_pair(al_tail(x)) &&
        al_truthy(xa_proper_list_p(al_nth(int64_t{1}, x)))) {
        return xa_trat_ty_has_ref_p(
          xa_append_fast(
            al_nth(int64_t{1}, x),
            xa_append_fast(xa_trat_fn_tail(al_tail(al_tail(x))), rem)
          ),
          tps,
          tnames,
          ctx
        );
      } else {
        return xa_trat_ty_has_ref_p(xa_append_fast(al_tail(x), rem), tps, tnames, ctx);
      }
    }
  }
}

/// Collects `(name-low tpset body)` for every `(type ...)` and `__xa_type_meta` in `forms`, seeding `tyar:` for
/// any foreign `__xa_type_meta` already marked refined. Returns `(aliases . ctx)`.
[[nodiscard]] AlVal xa_trat_ref_collect(auto forms, auto acc, auto ctx) {
  if (al_is_null(al_is_pair(forms))) {
    return al_cons(acc, ctx);
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_equal(al_string_downcase(al_str(al_head(f))), "type") &&
      al_truthy(xa_proper_list_p(f)) &&
      al_equal(xa_list_len(f), int64_t{3})) {
      const auto disp = xa_tr_hdr_disp(al_nth(int64_t{1}, f));
      if (al_is_null(disp)) {
        return xa_trat_ref_collect(al_tail(forms), acc, ctx);
      } else {
        const auto tps = al_if(al_is_pair(al_nth(int64_t{1}, f)), [&]() { return xa_str_list_to_avl(xa_tr_hdr_tvs(al_tail(al_nth(int64_t{1}, f)), nullptr), nullptr); }, [&]() { return nullptr; });
        return xa_trat_ref_collect(
          al_tail(forms),
          al_cons(al_list(al_string_downcase(disp), tps, al_nth(int64_t{2}, f)), acc),
          ctx
        );
      }
    } else if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_equal(al_string_downcase(al_str(al_head(f))), "__xa_type_meta") &&
      al_truthy(xa_proper_list_p(f)) &&
      (xa_list_len(f) >= int64_t{5}) &&
      al_is_str(al_nth(int64_t{1}, f))) {
      const auto low = al_string_downcase(al_nth(int64_t{1}, f));
      const auto tps = xa_str_list_to_avl(xa_tr_meta_tps(al_nth(int64_t{3}, f), nullptr), nullptr);
      const auto ctx1 = al_if((al_equal(xa_list_len(f), int64_t{6}) && (!(al_is_null(al_nth(int64_t{5}, f))))), [&]() { return xa_avl_put(al_cat("tyar:", low), true, ctx); }, [&]() { return ctx; });
      return xa_trat_ref_collect(
        al_tail(forms),
        al_cons(al_list(low, tps, al_nth(int64_t{4}, f)), acc),
        ctx1
      );
    } else {
      return xa_trat_ref_collect(al_tail(forms), acc, ctx);
    }
  }
}

/// One pass of the `tyar:` fixed point over `aliases`, returning `(changed-p . ctx)`.
[[nodiscard]] AlVal xa_trat_ref_step(auto aliases, auto tnames, auto ctx, auto chg) {
  if (al_is_null(aliases)) {
    return al_cons(chg, ctx);
  } else {
    const auto a = al_head(aliases);
    const auto low = al_nth(int64_t{0}, a);
    if (al_truthy(xa_trat_refined_alias_p(low, ctx)) ||
      al_is_null(xa_trat_ty_has_ref_p(al_list(al_nth(int64_t{2}, a)), al_nth(int64_t{1}, a), tnames, ctx))) {
      return xa_trat_ref_step(al_tail(aliases), tnames, ctx, chg);
    } else {
      return xa_trat_ref_step(
        al_tail(aliases),
        tnames,
        xa_avl_put(al_cat("tyar:", low), true, ctx),
        true
      );
    }
  }
}

/// Iterates `xa-trat-ref-step` until no new alias becomes refined, making `tyar:` independent of declaration order.
[[nodiscard]] AlVal xa_trat_ref_fp(auto aliases, auto tnames, auto ctx) {
  const auto r = xa_trat_ref_step(aliases, tnames, ctx, nullptr);
  if (al_truthy(al_head(r))) {
    return xa_trat_ref_fp(aliases, tnames, al_tail(r));
  } else {
    return al_tail(r);
  }
}

/// Seeds `ctx` with `tyar:` for every direct and transitive refined alias in `forms00` (and any seeded `ifm`
/// stashed under `" ?ifm"`), computed as a fixed point before `xa-ref-desugar` strips refinement predicates.
[[nodiscard]] AlVal xa_trat_refined_seed_into(auto forms00, auto ctx) {
  const auto tnames = xa_ref_collect_tnames(forms00, nullptr);
  const auto c0 = xa_trat_refined_put(xa_ref_refined_names(forms00), ctx);
  const auto ifmh = al_if(al_is_null(ctx), [&]() { return nullptr; }, [&]() { return xa_avl_get(" ?ifm", ctx); });
  const auto col0 = al_if(al_is_null(ifmh), [&]() { return al_cons(nullptr, c0); }, [&]() { return xa_trat_ref_collect(al_tail(ifmh), nullptr, c0); });
  const auto col = xa_trat_ref_collect(forms00, al_head(col0), al_tail(col0));
  if (al_is_null(al_head(col))) {
    return al_tail(col);
  } else {
    return xa_trat_ref_fp(al_head(col), tnames, al_tail(col));
  }
}

/// Seed context marking the program's refined aliases (`tyar:`), read from the forms before `xa-ref-desugar`
/// rewrites each into a plain alias, so Pass A can reject an associated type bound to one; nil when there is none.
[[nodiscard]] AlVal xa_trat_refined_seed(auto forms00) {
  return xa_trat_refined_seed_into(forms00, nullptr);
}

/// Puts `tyar:<name>` for each refined alias name.
[[nodiscard]] AlVal xa_trat_refined_put(auto ns, auto ctx) {
  if (al_is_null(ns)) {
    return ctx;
  } else {
    return xa_trat_refined_put(al_tail(ns), xa_avl_put(al_cat("tyar:", al_head(ns)), true, ctx));
  }
}

/// Collects `assoc-name -> trait-arity` from Pass A's context keys into an AVL map for macro-time validation.
[[nodiscard]] AlVal xa_trat_mac_assoc_loop(auto ks, auto ctx, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else if ((al_len(al_head(ks)) > int64_t{3}) &&
    al_equal(al_sub(al_head(ks), int64_t{0}, int64_t{3}), "at:")) {
    const auto nm = al_sub(al_head(ks), int64_t{3}, al_len(al_head(ks)));
    const auto tlow = al_tail(xa_avl_get(al_head(ks), ctx));
    const auto trec = xa_trmp_trec(tlow, ctx);
    const auto ar = al_if(al_is_null(trec), [&]() { return int64_t{0}; }, [&]() { return xa_trmp_trec_n(trec); });
    return xa_trat_mac_assoc_loop(al_tail(ks), ctx, xa_avl_put(nm, ar, acc));
  } else {
    return xa_trat_mac_assoc_loop(al_tail(ks), ctx, acc);
  }
}

/// Attaches Pass A's declared associated types (`__assoc_types`) to macro table `stbl` so `let` binder
/// validation defers associated-type projections `(Assoc T ...)` until Pass B normalizes or skolemizes them.
[[nodiscard]] AlVal xa_trat_mac_assoc_map(auto pa, auto stbl) {
  if (al_is_null(pa) || al_is_null(xa_sb_has_p(" ?hasat", al_tail(pa)))) {
    return stbl;
  } else {
    const auto atmap = xa_trat_mac_assoc_loop(
      xa_avl_keys_stk(al_list(al_tail(pa)), nullptr),
      al_tail(pa),
      nullptr
    );
    if (al_is_null(atmap)) {
      return stbl;
    } else {
      return xa_avl_put("__assoc_types", atmap, stbl);
    }
  }
}

/// Adds the associated type names a module trait declares to the module's type scope (arity: the trait's own
/// parameter count), so a bare `Elem` or a projection `(Elem c)` written in the module or by an importer
/// resolves to the one member `m/elem`, as a module struct or alias name does.
[[nodiscard]] AlVal xa_trat_mod_assoc_types(auto f, auto typmap) {
  const auto n = al_if((al_is_pair(al_tail(f)) && al_is_pair(al_nth(int64_t{1}, f))), [&]() { return xa_list_len(al_tail(al_nth(int64_t{1}, f))); }, [&]() { return int64_t{0}; });
  return xa_trat_mod_assoc_loop(
    al_if(al_is_pair(al_tail(f)), [&]() { return al_tail(al_tail(f)); }, [&]() { return nullptr; }),
    n,
    typmap
  );
}

/// Walks the trait body entries of `xa-trat-mod-assoc-types`.
[[nodiscard]] AlVal xa_trat_mod_assoc_loop(auto es, auto n, auto typmap) {
  if (al_is_null(al_is_pair(es))) {
    return typmap;
  } else if (al_truthy(xa_trmp_assoc_entry_p(al_head(es))) &&
    al_is_pair(al_tail(al_head(es))) &&
    al_is_sym(al_nth(int64_t{1}, al_head(es))) &&
    (!(al_is_null(al_nth(int64_t{1}, al_head(es)))))) {
    return xa_trat_mod_assoc_loop(
      al_tail(es),
      n,
      xa_avl_put(al_string_downcase(al_str(al_nth(int64_t{1}, al_head(es)))), n, typmap)
    );
  } else {
    return xa_trat_mod_assoc_loop(al_tail(es), n, typmap);
  }
}

/// Fails closed when an associated type takes the name of a definition, macro or FFI import of this unit, exactly
/// as a trait method may not (`xa-tr-chk-collisions`).
[[nodiscard]] AlVal xa_trat_chk_def_collisions(auto ks, auto ctx) {
  if (al_is_null(ks)) {
    return true;
  } else if ((al_len(al_head(ks)) > int64_t{3}) &&
    al_equal(al_sub(al_head(ks), int64_t{0}, int64_t{3}), "at:")) {
    const auto nm = al_sub(al_head(ks), int64_t{3}, al_len(al_head(ks)));
    if (al_truthy(xa_sb_has_p(al_cat("f:", nm), ctx)) ||
      al_truthy(xa_sb_has_p(al_cat("g:", nm), ctx)) ||
      al_truthy(xa_sb_has_p(al_cat("x:", nm), ctx))) {
      throw std::runtime_error(al_str(al_cat("Trait error: associated type ", al_cat(nm, al_cat(" of trait ", al_cat(al_tail(xa_avl_get(al_head(ks), ctx)), al_cat(" collides with the definition of ", al_cat(nm, " in this unit"))))))));
    } else {
      return xa_trat_chk_def_collisions(al_tail(ks), ctx);
    }
  } else {
    return xa_trat_chk_def_collisions(al_tail(ks), ctx);
  }
}

/// Associated type names declared by the unit's own trait forms and by the meta2 records of its sibling interface,
/// as an AVL set: a projection over one of them in an `S` line is a template detail no sibling can resolve.
[[nodiscard]] AlVal xa_trat_iface_names(auto forms, auto acc) {
  if (al_is_null(al_is_pair(forms))) {
    return acc;
  } else if (al_is_pair(al_head(forms)) &&
    al_is_sym(al_head(al_head(forms))) &&
    al_equal(al_string_downcase(al_str(al_head(al_head(forms)))), "trait")) {
    return xa_trat_iface_names(
      al_tail(forms),
      xa_trat_iface_decl_names(al_tail(al_tail(al_head(forms))), acc)
    );
  } else if (al_is_pair(al_head(forms)) &&
    al_is_sym(al_head(al_head(forms))) &&
    al_equal(al_string_downcase(al_str(al_head(al_head(forms)))), "__xa_trait_meta2")) {
    return xa_trat_iface_names(
      al_tail(forms),
      xa_trat_iface_meta_names(xa_nth_safe(int64_t{6}, al_head(forms)), acc)
    );
  } else {
    return xa_trat_iface_names(al_tail(forms), acc);
  }
}

/// Names of the `(:type Name ...)` entries of a trait body.
[[nodiscard]] AlVal xa_trat_iface_decl_names(auto es, auto acc) {
  if (al_is_null(al_is_pair(es))) {
    return acc;
  } else if (al_truthy(xa_trmp_assoc_entry_p(al_head(es))) &&
    al_is_pair(al_tail(al_head(es))) &&
    al_is_sym(al_nth(int64_t{1}, al_head(es)))) {
    return xa_trat_iface_decl_names(
      al_tail(es),
      xa_avl_put(al_string_downcase(al_str(al_nth(int64_t{1}, al_head(es)))), true, acc)
    );
  } else {
    return xa_trat_iface_decl_names(al_tail(es), acc);
  }
}

/// Names of the associated type slot of a meta2 record.
[[nodiscard]] AlVal xa_trat_iface_meta_names(auto as, auto acc) {
  if (al_is_null(al_is_pair(as))) {
    return acc;
  } else {
    return xa_trat_iface_meta_names(
      al_tail(as),
      xa_avl_put(al_string_downcase(al_head(al_head(as))), true, acc)
    );
  }
}

/// Tests whether a type mentions a projection over a name of `atset`. The left side of a dyn binding
/// `(= (Elem) T)` names an associated type, not a projection, so only its right side is scanned.
[[nodiscard]] AlVal xa_trat_iface_proj_p(auto stk, auto atset) {
  if (al_is_null(stk)) {
    return nullptr;
  } else if (al_is_null(al_is_pair(al_head(stk)))) {
    return xa_trat_iface_proj_p(al_tail(stk), atset);
  } else if (al_is_sym(al_head(al_head(stk))) &&
    al_equal(al_str(al_head(al_head(stk))), "=") &&
    al_is_pair(al_tail(al_head(stk))) &&
    al_is_pair(al_tail(al_tail(al_head(stk))))) {
    return xa_trat_iface_proj_p(al_cons(al_tail(al_tail(al_head(stk))), al_tail(stk)), atset);
  } else if (al_is_sym(al_head(al_head(stk))) &&
    (!al_is_null(al_head(al_head(stk)))) &&
    al_truthy(xa_sb_has_p(al_string_downcase(al_str(al_head(al_head(stk)))), atset))) {
    return true;
  } else {
    return xa_trat_iface_proj_p(
      al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))),
      atset
    );
  }
}

/// Drops every parameter or return annotation that mentions a projection from the definitions an interface
/// publishes `S` lines for (the parameter stays, untyped), so a sibling never meets an unresolvable type.
[[nodiscard]] AlVal xa_trat_iface_strip(auto defs, auto atset, auto acc) {
  if (al_is_null(atset)) {
    return defs;
  } else if (al_is_null(al_is_pair(defs))) {
    return al_reverse(acc);
  } else {
    return xa_trat_iface_strip(
      al_tail(defs),
      atset,
      al_cons(xa_trat_strip_def(al_head(defs), atset), acc)
    );
  }
}

/// One definition of `xa-trat-iface-strip`.
[[nodiscard]] AlVal xa_trat_strip_def(auto f, auto atset) {
  if (al_is_null(al_and(
    al_is_pair(f),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(al_tail(f)),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(al_tail(al_tail(f))),
            [&]() -> AlVal {
              return xa_proper_list_p(al_nth(int64_t{2}, f));
            }
          );
        }
      );
    }
  ))) {
    return f;
  } else {
    const auto ps = xa_trat_strip_params(al_nth(int64_t{2}, f), atset, nullptr);
    const auto rest = al_tail(al_tail(al_tail(f)));
    const auto nrest = [&]() -> AlVal {
      if (al_is_pair(rest) &&
        al_is_sym(al_head(rest)) &&
        al_equal(al_str(al_head(rest)), "->") &&
        al_is_pair(al_tail(rest)) &&
        al_truthy(xa_trat_iface_proj_p(al_list(al_nth(int64_t{1}, rest)), atset))) {
        return al_tail(al_tail(rest));
      } else {
        return rest;
      }
    }();
    return al_cons(al_head(f), al_cons(al_nth(int64_t{1}, f), al_cons(ps, nrest)));
  }
}

/// Parameters with projection-typed annotations reduced to bare names.
[[nodiscard]] AlVal xa_trat_strip_params(auto ps, auto atset, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    return xa_trat_strip_params(
      al_tail(ps),
      atset,
      al_cons([&]() -> AlVal {
        if (al_is_pair(p) &&
          al_is_pair(al_tail(p)) &&
          al_truthy(xa_trat_iface_proj_p(al_list(al_nth(int64_t{1}, p)), atset))) {
          return al_head(p);
        } else {
          return p;
        }
      }(), acc)
    );
  }
}

/// Tests whether a list is a proper list of non-empty strings.
[[nodiscard]] AlVal xa_trmp_strs_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_null(al_is_pair(xs))) {
    return nullptr;
  } else if (al_truthy(xa_tr_meta_str_p(al_head(xs)))) {
    return xa_trmp_strs_p(al_tail(xs));
  } else {
    return nullptr;
  }
}

/// Validates the method tuples of a meta2 trait record.
[[nodiscard]] AlVal xa_trmp_valid_methods2_p(auto ms) {
  if (al_is_null(ms)) {
    return true;
  } else if (al_is_null(al_is_pair(ms))) {
    return nullptr;
  } else if (al_is_pair(al_head(ms)) &&
    al_truthy(xa_proper_list_p(al_head(ms))) &&
    al_equal(xa_list_len(al_head(ms)), int64_t{5}) &&
    al_truthy(xa_tr_meta_str_p(al_nth(int64_t{0}, al_head(ms)))) &&
    al_truthy(xa_tr_valid_params_p(al_nth(int64_t{1}, al_head(ms)))) &&
    (!(al_is_null(al_nth(int64_t{2}, al_head(ms))))) &&
    al_truthy(xa_tr_valid_effs_p(al_nth(int64_t{3}, al_head(ms)))) &&
    al_truthy(xa_tr_valid_ctrs_p(al_nth(int64_t{4}, al_head(ms))))) {
    return xa_trmp_valid_methods2_p(al_tail(ms));
  } else {
    return nullptr;
  }
}

/// Validates the `(("<super>" idx ...) ...)` slot against the trait's arity.
[[nodiscard]] AlVal xa_trmp_valid_smaps_p(auto sm, auto n) {
  if (al_is_null(sm)) {
    return true;
  } else if (al_is_null(al_is_pair(sm))) {
    return nullptr;
  } else if (al_is_pair(al_head(sm)) &&
    al_truthy(xa_proper_list_p(al_head(sm))) &&
    al_truthy(xa_tr_meta_str_p(al_head(al_head(sm)))) &&
    al_is_pair(al_tail(al_head(sm))) &&
    al_truthy(xa_trmp_idxs_p(al_tail(al_head(sm)), n))) {
    return xa_trmp_valid_smaps_p(al_tail(sm), n);
  } else {
    return nullptr;
  }
}

/// Tests whether every element is a fixnum index below `n`.
[[nodiscard]] AlVal xa_trmp_idxs_p(auto xs, auto n) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_int(al_head(xs)) &&
    al_is_null(al_is_f64(al_head(xs))) &&
    (al_head(xs) >= int64_t{0}) &&
    (al_head(xs) < n)) {
    return xa_trmp_idxs_p(al_tail(xs), n);
  } else {
    return nullptr;
  }
}

/// Validates the associated type slot `(("<assoc>" ("<bound>" ...)) ...)`.
[[nodiscard]] AlVal xa_trmp_valid_assocs_p(auto as) {
  if (al_is_null(as)) {
    return true;
  } else if (al_is_null(al_is_pair(as))) {
    return nullptr;
  } else if (al_is_pair(al_head(as)) &&
    al_truthy(xa_proper_list_p(al_head(as))) &&
    al_equal(xa_list_len(al_head(as)), int64_t{2}) &&
    al_truthy(xa_tr_meta_str_p(al_head(al_head(as)))) &&
    al_truthy(xa_trmp_strs_p(al_nth(int64_t{1}, al_head(as))))) {
    return xa_trmp_valid_assocs_p(al_tail(as));
  } else {
    return nullptr;
  }
}

/// Validates a `__xa_trait_meta2` record (mirrored by `xal-xif-valid-meta2-p` in the linker).
[[nodiscard]] AlVal xa_trmp_valid_trait2_p(auto m) {
  return al_and(
    xa_proper_list_p(m),
    [&]() -> AlVal {
      return al_and(
        xa_str_in(al_str(xa_list_len(m)), "8", "9"),
        [&]() -> AlVal {
          return al_and(
            xa_tref_valid_trait_slot_p(m),
            [&]() -> AlVal {
              return al_and(
                xa_trmp_meta_name_p(al_nth(int64_t{1}, m)),
                [&]() -> AlVal {
                  return al_and(
                    xa_tr_meta_str_p(al_nth(int64_t{2}, m)),
                    [&]() -> AlVal {
                      return al_and(
                        al_is_pair(al_nth(int64_t{3}, m)),
                        [&]() -> AlVal {
                          return al_and(
                            xa_trmp_strs_p(al_nth(int64_t{3}, m)),
                            [&]() -> AlVal {
                              return al_and(
                                xa_trmp_fresh_p(xa_trmp_lows_of(al_nth(int64_t{3}, m), nullptr), nullptr),
                                [&]() -> AlVal {
                                  return al_and(
                                    al_is_pair(al_nth(int64_t{4}, m)),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xa_trmp_valid_methods2_p(al_nth(int64_t{4}, m)),
                                        [&]() -> AlVal {
                                          return al_and(
                                            xa_trmp_valid_smaps_p(al_nth(int64_t{5}, m), xa_list_len(al_nth(int64_t{3}, m))),
                                            [&]() -> AlVal {
                                              return al_and(
                                                al_is_null(xa_trmp_self_super_p(al_nth(int64_t{5}, m), al_nth(int64_t{1}, m))),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    xa_trmp_valid_assocs_p(al_nth(int64_t{6}, m)),
                                                    [&]() -> AlVal {
                                                      return xa_trmp_strs_p(al_nth(int64_t{7}, m));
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

/// A published template header's `:where` tail: the keyword is `:where` and at least one constraint follows,
/// each a proper list `(Trait T ...)` or `(= (Assoc T ...) T)` of type expressions (symbols and proper lists).
[[nodiscard]] AlVal xa_trmp_tgx_where_p(auto kw, auto cs) {
  return al_and(
    al_equal(al_string_downcase(al_str(kw)), ":where"),
    [&]() -> AlVal {
      return al_and(al_is_pair(cs), [&]() -> AlVal { return xa_trmp_tgx_cons_p(cs); });
    }
  );
}

/// Each constraint of a published `:where` tail.
[[nodiscard]] AlVal xa_trmp_tgx_cons_p(auto cs) {
  if (al_is_null(cs)) {
    return true;
  } else if (al_is_pair(cs) &&
    al_is_pair(al_head(cs)) &&
    al_truthy(xa_proper_list_p(al_head(cs))) &&
    al_is_sym(al_head(al_head(cs))) &&
    (!al_is_null(al_head(al_head(cs)))) &&
    al_is_pair(al_tail(al_head(cs))) &&
    al_truthy(xa_trmp_tgx_tyx_p(al_list(al_tail(al_head(cs)))))) {
    return xa_trmp_tgx_cons_p(al_tail(cs));
  } else {
    return nullptr;
  }
}

/// Explicit-stack test that a list of type expressions holds only non-nil symbols, non-negative integers and
/// proper lists (accepting length-indexed vector counts such as `(f64-vec 4)` in `:where` constraints).
[[nodiscard]] AlVal xa_trmp_tgx_tyx_p(auto stk) {
  if (al_is_null(stk)) {
    return true;
  } else if (al_is_null(al_head(stk))) {
    return xa_trmp_tgx_tyx_p(al_tail(stk));
  } else if (al_is_sym(al_head(stk))) {
    return xa_trmp_tgx_tyx_p(al_tail(stk));
  } else if (al_is_int(al_head(stk)) &&
    al_is_null(al_is_f64(al_head(stk))) &&
    (al_head(stk) >= int64_t{0})) {
    return xa_trmp_tgx_tyx_p(al_tail(stk));
  } else if (al_is_pair(al_head(stk)) && al_truthy(xa_proper_list_p(al_head(stk)))) {
    return xa_trmp_tgx_tyx_p(xa_append_fast(al_head(stk), al_tail(stk)));
  } else {
    return nullptr;
  }
}

/// A published trait name: a non-empty string that is neither space-led (reserved) nor a keyword.
[[nodiscard]] AlVal xa_trmp_meta_name_p(auto s) {
  return al_and(
    xa_tr_meta_str_p(s),
    [&]() -> AlVal {
      return (al_is_null(al_equal(al_at_c<0>(s), int64_t{32})) &&
        al_is_null(al_equal(al_at_c<0>(s), int64_t{58})));
    }
  );
}

/// Lowercase copies of a list of strings.
[[nodiscard]] AlVal xa_trmp_lows_of(auto xs, auto acc) {
  if (al_is_null(al_is_pair(xs))) {
    return al_reverse(acc);
  } else {
    return xa_trmp_lows_of(al_tail(xs), al_cons(al_string_downcase(al_head(xs)), acc));
  }
}

/// Tests whether a supertrait slot names the trait itself.
[[nodiscard]] AlVal xa_trmp_self_super_p(auto sm, auto tlow) {
  if (al_is_null(al_is_pair(sm))) {
    return nullptr;
  } else if (al_equal(al_string_downcase(al_head(al_head(sm))), al_string_downcase(tlow))) {
    return true;
  } else {
    return xa_trmp_self_super_p(al_tail(sm), tlow);
  }
}

/// Tests whether every declared impl variable occurs in the published patterns.
[[nodiscard]] AlVal xa_trmp_ivars_used_p(auto ivs, auto pats) {
  if (al_is_null(ivs)) {
    return true;
  } else if (al_truthy(xa_trmp_ty_mentions_p(al_list(pats), al_head(ivs)))) {
    return xa_trmp_ivars_used_p(al_tail(ivs), pats);
  } else {
    return nullptr;
  }
}

/// Validates one published pattern against the impl's variable names (each variable at most once overall).
[[nodiscard]] AlVal xa_trmp_valid_pats_p(auto ps, auto ivs, auto seen, auto anchored) {
  if (al_is_null(ps)) {
    return al_or(anchored, [&]() -> AlVal { return al_is_null(ivs); });
  } else if (al_is_null(al_is_pair(ps))) {
    return nullptr;
  } else if (al_truthy(xa_tr_meta_str_p(al_head(ps)))) {
    return xa_trmp_valid_pats_p(al_tail(ps), ivs, seen, true);
  } else if (al_is_sym(al_head(ps)) && (!al_is_null(al_head(ps)))) {
    const auto v = al_string_downcase(al_str(al_head(ps)));
    return al_and(
      xa_str_in_list_p(v, ivs),
      [&]() -> AlVal {
        return al_and(
          al_is_null(xa_sb_has_p(v, seen)),
          [&]() -> AlVal {
            return xa_trmp_valid_pats_p(al_tail(ps), ivs, xa_avl_put(v, true, seen), anchored);
          }
        );
      }
    );
  } else if (al_is_pair(al_head(ps)) &&
    al_truthy(xa_proper_list_p(al_head(ps))) &&
    al_is_sym(al_head(al_head(ps))) &&
    al_is_pair(al_tail(al_head(ps)))) {
    const auto vs = xa_tr_lows(al_tail(al_head(ps)), nullptr);
    return al_and(
      al_equal(xa_list_len(vs), xa_list_len(al_tail(al_head(ps)))),
      [&]() -> AlVal {
        return al_and(
          xa_trmp_all_in_p(vs, ivs),
          [&]() -> AlVal {
            return al_and(
              xa_trmp_fresh_p(vs, seen),
              [&]() -> AlVal {
                return xa_trmp_valid_pats_p(al_tail(ps), ivs, xa_str_list_to_avl(vs, seen), true);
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

/// Tests whether no name of a list is in `seen` and none repeats.
[[nodiscard]] AlVal xa_trmp_fresh_p(auto vs, auto seen) {
  if (al_is_null(vs)) {
    return true;
  } else if (al_truthy(xa_sb_has_p(al_head(vs), seen))) {
    return nullptr;
  } else {
    return xa_trmp_fresh_p(al_tail(vs), xa_avl_put(al_head(vs), true, seen));
  }
}

/// Validates a `__xa_impl_meta2` record: arity-free patterns that are linear and anchored, method pairs,
/// variable constraint lists and binding pairs.
[[nodiscard]] AlVal xa_trmp_valid_impl2_p(auto m) {
  return al_and(
    xa_proper_list_p(m),
    [&]() -> AlVal {
      return al_and(
        xa_str_in(al_str(xa_list_len(m)), "6", "7"),
        [&]() -> AlVal {
          return al_and(
            xa_trmp_meta_name_p(al_nth(int64_t{1}, m)),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(al_nth(int64_t{2}, m)),
                [&]() -> AlVal {
                  return al_and(
                    xa_proper_list_p(al_nth(int64_t{2}, m)),
                    [&]() -> AlVal {
                      return al_and(
                        xa_proper_list_p(al_nth(int64_t{4}, m)),
                        [&]() -> AlVal {
                          return al_and(
                            xa_trmp_valid_ivars_p(al_nth(int64_t{4}, m)),
                            [&]() -> AlVal {
                              return al_and(
                                xa_tref_ivars_clean_p(al_nth(int64_t{4}, m)),
                                [&]() -> AlVal {
                                  return al_and(
                                    xa_tref_valid_impl_slot_p(m, xa_trmp_ivar_names(al_nth(int64_t{4}, m), nullptr)),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xa_trmp_valid_pats_p(
                                          al_nth(int64_t{2}, m),
                                          xa_trmp_ivar_names(al_nth(int64_t{4}, m), nullptr),
                                          nullptr,
                                          nullptr
                                        ),
                                        [&]() -> AlVal {
                                          return al_and(
                                            xa_trmp_ivars_used_p(
                                              xa_trmp_ivar_names(al_nth(int64_t{4}, m), nullptr),
                                              al_nth(int64_t{2}, m)
                                            ),
                                            [&]() -> AlVal {
                                              return al_and(
                                                xa_proper_list_p(al_nth(int64_t{3}, m)),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    xa_tr_valid_impl_methods_p(al_nth(int64_t{3}, m)),
                                                    [&]() -> AlVal {
                                                      return xa_trmp_valid_binds_p(al_nth(int64_t{5}, m));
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

/// Validates `(("<var>" "<trait>" ...) ...)`.
[[nodiscard]] AlVal xa_trmp_valid_ivars_p(auto es) {
  if (al_is_null(es)) {
    return true;
  } else if (al_is_pair(al_head(es)) && al_truthy(xa_trmp_strs_p(al_head(es)))) {
    return xa_trmp_valid_ivars_p(al_tail(es));
  } else {
    return nullptr;
  }
}

/// Variable names of a validated variable list.
[[nodiscard]] AlVal xa_trmp_ivar_names(auto es, auto acc) {
  if (al_is_null(es)) {
    return al_reverse(acc);
  } else {
    return xa_trmp_ivar_names(al_tail(es), al_cons(al_string_downcase(al_head(al_head(es))), acc));
  }
}

/// Validates `(("<assoc>" <type>) ...)`.
[[nodiscard]] AlVal xa_trmp_valid_binds_p(auto bs) {
  if (al_is_null(bs)) {
    return true;
  } else if (al_is_null(al_is_pair(bs))) {
    return nullptr;
  } else if (al_is_pair(al_head(bs)) &&
    al_truthy(xa_proper_list_p(al_head(bs))) &&
    al_equal(xa_list_len(al_head(bs)), int64_t{2}) &&
    al_truthy(xa_tr_meta_str_p(al_head(al_head(bs)))) &&
    (!(al_is_null(al_nth(int64_t{1}, al_head(bs)))))) {
    return xa_trmp_valid_binds_p(al_tail(bs));
  } else {
    return nullptr;
  }
}

/// Tests whether an interface record is a well-formed meta2 record or an accepted XIF1 feature marker.
[[nodiscard]] AlVal xa_trmp_valid_meta_p(auto m) {
  const auto h = al_string_downcase(al_str(al_head(m)));
  if (al_equal(h, "__xa_trait_meta2")) {
    return xa_trmp_valid_trait2_p(m);
  } else if (al_equal(h, "__xa_impl_meta2")) {
    return xa_trmp_valid_impl2_p(m);
  } else if (al_equal(h, "__xa_xif_feat")) {
    return al_and(
      xa_proper_list_p(m),
      [&]() -> AlVal {
        return al_and(
          al_equal(xa_list_len(m), int64_t{2}),
          [&]() -> AlVal {
            return xa_str_in(al_nth(int64_t{1}, m), "t15", "t18", "t21");
          }
        );
      }
    );
  } else {
    return nullptr;
  }
}

/// Orders interface records so every trait record (and every other declaration) is seeded before any impl
/// record, whichever unit's records came first: an impl is registered against its trait's record.
[[nodiscard]] AlVal xa_trmp_impls_last(auto forms, auto pre, auto post) {
  if (al_is_null(forms)) {
    return xa_append_fast(al_reverse(pre), al_reverse(post));
  } else if (al_is_pair(al_head(forms)) &&
    al_is_sym(al_head(al_head(forms))) &&
    al_truthy(xa_str_in(
      al_string_downcase(al_str(al_head(al_head(forms)))),
      "__xa_impl_meta",
      "__xa_impl_meta2"
    ))) {
    return xa_trmp_impls_last(al_tail(forms), pre, al_cons(al_head(forms), post));
  } else {
    return xa_trmp_impls_last(al_tail(forms), al_cons(al_head(forms), pre), post);
  }
}

/// Tests whether an impl form is lowered for the interface the Wave-T15 way: several target positions or an
/// associated type binding (a single-position impl without one keeps the Wave-T11 path byte for byte).
[[nodiscard]] AlVal xa_trmp_iface_mp_impl_p(auto f) {
  const auto h = xa_trmp_impl_hdr(f);
  return al_and(
    al_is_pair(h),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(al_tail(h)),
        [&]() -> AlVal {
          return al_or(
            al_is_pair(al_tail(al_tail(h))),
            [&]() -> AlVal {
              return xa_trmp_has_assoc_p(al_if(al_truthy(xa_trmp_pimpl_form_p(f)), [&]() { return al_tail(al_tail(al_tail(f))); }, [&]() { return al_tail(al_tail(f)); }));
            }
          );
        }
      );
    }
  );
}

/// Interface lowering of a Wave-T15 impl: a concrete impl's methods become `def`s of their shared-contract helper
/// names (the `S` stubs siblings link against); a parameterized impl publishes no callable helper.
[[nodiscard]] AlVal xa_trmp_iface_lower_impl(auto f) {
  const auto h = xa_trmp_impl_hdr(f);
  const auto tlow = al_if(al_is_sym(al_head(h)), [&]() { return al_string_downcase(al_str(al_head(h))); }, [&]() { return nullptr; });
  const auto comp = al_if(al_is_null(tlow), [&]() { return nullptr; }, [&]() { return xa_trmp_tuple_comp(al_tail(h), nullptr); });
  if (al_is_null(comp) || al_truthy(xa_trmp_pimpl_form_p(f))) {
    return nullptr;
  } else {
    return xa_trmp_iface_lower_ms(al_tail(al_tail(f)), tlow, comp, nullptr);
  }
}

/// Rewrites each method definition of a concrete Wave-T15 impl to its helper name, skipping `(:type ...)` entries.
[[nodiscard]] AlVal xa_trmp_iface_lower_ms(auto ds, auto tlow, auto comp, auto acc) {
  if (al_is_null(al_is_pair(ds))) {
    return al_reverse(acc);
  } else {
    const auto d = al_head(ds);
    const auto nm = [&]() -> AlVal {
      if (al_is_pair(d) &&
        al_is_sym(al_head(d)) &&
        al_truthy(xa_proper_list_p(d)) &&
        al_is_pair(al_tail(d)) &&
        al_is_pair(al_tail(al_tail(d))) &&
        al_truthy(xa_trm_def_head_p(al_string_downcase(al_str(al_head(d)))))) {
        return xa_def_hdr_name(al_nth(int64_t{1}, d));
      } else {
        return nullptr;
      }
    }();
    return xa_trmp_iface_lower_ms(
      al_tail(ds),
      tlow,
      comp,
      al_if(al_is_null(nm), [&]() { return acc; }, [&]() { return al_cons(al_cons(al_head(d), al_cons(al_sym(xa_tr_impl_name_c(tlow, comp, xa_tr_base_name(al_string_downcase(al_str(nm))))), al_tail(al_tail(d)))), acc); })
    );
  }
}

/// Interface triggers of an impl's other target positions (the Wave-T11 path names only the first).
[[nodiscard]] AlVal xa_trmp_iface_impl_trigs(auto f, auto acc) {
  const auto h = xa_trmp_impl_hdr(f);
  if (al_is_pair(h) && al_is_pair(al_tail(h))) {
    return xa_trmp_trig_heads(al_tail(al_tail(h)), acc);
  } else {
    return acc;
  }
}

/// Lowercase head names of a list of target types.
[[nodiscard]] AlVal xa_trmp_trig_heads(auto tys, auto acc) {
  if (al_is_null(al_is_pair(tys))) {
    return acc;
  } else {
    const auto hd = xa_tr_ty_head(al_head(tys));
    return xa_trmp_trig_heads(
      al_tail(tys),
      al_if(al_is_null(hd), [&]() { return acc; }, [&]() { return al_cons(hd, acc); })
    );
  }
}

/// 28-bit FNV-1a style hash of a string's bytes from `h`, kept in fixnum range on every target.
[[nodiscard]] AlVal xa_trmp_fnv(auto s, auto i, auto n, auto h) {
  if (i >= n) {
    return h;
  } else {
    return xa_trmp_fnv(
      s,
      (i + int64_t{1}),
      n,
      al_mod(((h ^ al_at(s, i)) * int64_t{16777619}), int64_t{268435399})
    );
  }
}

/// Generated-body identity of one compiled function: two independent hashes of its normalized definition record,
/// combined into one 56-bit value (never zero).
[[nodiscard]] AlVal xa_trmp_gen_ident(auto txt) {
  const auto n = al_len(txt);
  return ((xa_trmp_fnv(txt, int64_t{0}, n, int64_t{2166136261LL}) * int64_t{268435456}) ^ xa_trmp_fnv(txt, int64_t{0}, n, int64_t{84696351}));
}

/// `CAP_EXPORT __xat_gid:<fn> <identity>` object lines for every compiler-generated (`__xat_`) function of a unit:
/// the generated-body identity the linker requires to agree before it folds two units' definitions of one
/// generated symbol (carried in the CAP_EXPORT table under a name no function can take). `gctx` is the identity
/// context of `xa-trxu-gid-ctx`, which gives the members of a recursive generated group their group identity.
[[nodiscard]] AlVal xa_trmp_fmt_gen_idents(auto names, auto funs, auto gctx, auto objid, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    const auto nm = al_head(names);
    const auto low = al_string_downcase(nm);
    const auto hit = al_if((al_string_find(low, "__xat_", int64_t{0}) >= int64_t{0}), [&]() { return xa_sb_get(nm, funs); }, [&]() { return nullptr; });
    return xa_trmp_fmt_gen_idents(
      al_tail(names),
      funs,
      gctx,
      objid,
      [&]() -> AlVal {
        if (al_is_null(hit)) {
          return acc;
        } else {
          return al_cons(xa_cat5(
            "CAP_EXPORT ",
            xa_xao_esc(al_cat("__xat_gid:", low)),
            " ",
            al_str(xa_trxu_gid(nm, hit, gctx, objid)),
            "\n"
          ), acc);
        }
      }()
    );
  }
}

/// Identity of one generated function: its arity, parameters and body, then its declared parameter and return
/// types (the instance signature, which drives its runtime guards), with the unit's own prefix removed.
[[nodiscard]] AlVal xa_trmp_gid_of(auto nm, auto hit, auto sigs, auto objid) {
  const auto sh = al_if(al_is_null(sigs), [&]() { return nullptr; }, [&]() { return xa_sb_get(nm, sigs); });
  const auto txt = al_cat(al_format_sexp(xa_trmp_fn_body_rec(hit)), al_cat(" |sig ", al_if(al_is_null(sh), [&]() { return "-"; }, [&]() { return al_format_sexp(al_tail(sh)); })));
  return (int64_t{1} | xa_trmp_gen_ident(xa_trmp_unprefix(txt, objid, int64_t{0}, "")));
}

/// True for the head of a trait-system interface record a sibling interface may carry (Wave-T11 and Wave-T15).
[[nodiscard]] AlVal xa_trmp_trait_meta_head_p(auto mh) {
  return xa_str_in(
    mh,
    "__xa_trait_meta",
    "__xa_impl_meta",
    "__xa_trait_meta2",
    "__xa_impl_meta2",
    "__xa_xif_feat"
  );
}

/// XAO1 CAP_EXPORT lines of a unit's public functions followed by its generated-body identities.
[[nodiscard]] AlVal xa_trmp_fmt_cap_gid(auto pubs, auto mod, auto objid, auto acc) {
  return xa_trmp_fmt_gen_idents(
    xa_cmod_xcmfunord(mod),
    xa_cmod_xcmfuns(mod),
    xa_trxu_gid_ctx(
      xa_cmod_xcmfunord(mod),
      xa_cmod_xcmfuns(mod),
      xa_trmp_gid_sigs(mod),
      objid
    ),
    objid,
    xa_xao_fmt_cap_exports(pubs, mod, acc)
  );
}

/// Function signature table of a unit (`xa-cmod-typtbl`), whose parameter and return types join each identity.
[[nodiscard]] AlVal xa_trmp_gid_sigs(auto mod) {
  const auto tt = xa_cmod_typtbl(mod);
  if (al_is_pair(tt)) {
    return al_head(tt);
  } else {
    return nullptr;
  }
}

/// XAO7 CAP_EXPORT map of a unit: its public functions' capability masks plus its generated-body identities.
[[nodiscard]] AlVal xa_trmp_cexp_gid(auto pubs, auto mod, auto objid) {
  return xa_trmp_gen_ident_put(
    xa_cmod_xcmfunord(mod),
    xa_cmod_xcmfuns(mod),
    xa_trxu_gid_ctx(
      xa_cmod_xcmfunord(mod),
      xa_cmod_xcmfuns(mod),
      xa_trmp_gid_sigs(mod),
      objid
    ),
    objid,
    xa_xao6_collect_cexp(pubs, mod, AlMap{})
  );
}

/// Puts the generated-body identity of every compiler-generated (`__xat_`) function of a unit into an XAO7
/// CAP_EXPORT map under `__xat_gid:<fn>` (the binary-object twin of `xa-trmp-fmt-gen-idents`).
[[nodiscard]] AlVal xa_trmp_gen_ident_put(auto names, auto funs, auto gctx, auto objid, auto mp) {
  if (al_is_null(names)) {
    return mp;
  } else {
    const auto nm = al_head(names);
    const auto low = al_string_downcase(nm);
    const auto hit = al_if((al_string_find(low, "__xat_", int64_t{0}) >= int64_t{0}), [&]() { return xa_sb_get(nm, funs); }, [&]() { return nullptr; });
    return xa_trmp_gen_ident_put(
      al_tail(names),
      funs,
      gctx,
      objid,
      al_if(al_is_null(hit), [&]() { return mp; }, [&]() { return al_put(mp, al_cat("__xat_gid:", low), xa_trxu_gid(nm, hit, gctx, objid)); })
    );
  }
}

/// The part of a compiled function record that describes the function itself: its arity, parameters and body,
/// without the unit-local function index that leads the record.
[[nodiscard]] AlVal xa_trmp_fn_body_rec(auto hit) {
  const auto r = al_tail(hit);
  if (al_is_pair(r)) {
    return al_tail(r);
  } else {
    return r;
  }
}

/// The definition text with every occurrence of the unit's own object id (the prefix of its unit-local symbols)
/// removed, so the identity of one generated body is the same in every unit that generates it.
[[nodiscard]] AlVal xa_trmp_unprefix(auto s, auto pfx, auto i, auto acc) {
  const auto j = (al_equal(al_len(pfx), int64_t{0}) ? int64_t{-1} : al_string_find(s, pfx, i));
  if (j < int64_t{0}) {
    return al_cat(acc, al_sub(s, i, al_len(s)));
  } else {
    return xa_trmp_unprefix(s, pfx, (j + al_len(pfx)), al_cat(acc, al_sub(s, i, j)));
  }
}

