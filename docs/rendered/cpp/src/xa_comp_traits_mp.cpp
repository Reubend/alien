// [Alien pure view (cpp) | 234 fns, 0 structs | 0 effectful]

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
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}

[[nodiscard]] AlVal xa_trmp_ident_smaps(auto ss, auto acc);
[[nodiscard]] AlVal xa_trmp_keys(auto tys, auto acc);
[[nodiscard]] AlVal xa_trmp_has_assoc_p(auto xs);
[[nodiscard]] AlVal xa_trmp_nonident_super_p(auto xs, auto tp);
[[nodiscard]] AlVal xa_trmp_nonident_loop(auto es, auto tp);
[[nodiscard]] AlVal xa_trmp_chk_arity(auto tdisp, auto want, auto got);
[[nodiscard]] AlVal xa_trmp_super_idxs(auto xs, auto tps, auto sdisp, auto disp, auto acc);
[[nodiscard]] AlVal xa_trmp_super_names_close(auto work, auto ctx);
[[nodiscard]] AlVal xa_trmp_snc_loop(auto work, auto ctx, auto seen, auto acc, auto n);
[[nodiscard]] AlVal xa_trmp_smap_names(auto sm, auto acc);
[[nodiscard]] AlVal xa_trmp_entry_member_p(auto e, auto es);
[[nodiscard]] AlVal xa_trmp_method_dets(auto recs, auto tps, auto disp, auto ctx, auto acc);
[[nodiscard]] AlVal xa_trmp_dets_of(auto tps, auto ps, auto ret, auto mdisp, auto disp, auto ctx, auto acc);
[[nodiscard]] AlVal xa_trmp_param_mention(auto ps, auto tp, auto i, auto ctx);
[[nodiscard]] AlVal xa_trmp_mentions_p(auto ty, auto tp, auto ctx);
[[nodiscard]] AlVal xa_trmp_mentions_loop(auto stk, auto tp, auto ctx);
[[nodiscard]] AlVal xa_trmp_chk_rec_targets_loop(auto tys, auto ivs, auto ctx);
[[nodiscard]] AlVal xa_trmp_rec_ivars(auto xs, auto acc);
[[nodiscard]] AlVal xa_trmp_all_in_p(auto xs, auto ys);
[[nodiscard]] AlVal xa_trmp_reg_impl(auto info, auto trec, auto ctx);
[[nodiscard]] AlVal xa_trmp_reg_pimpl(auto info, auto ctx);
[[nodiscard]] AlVal xa_trmp_notes(auto ctx);
[[nodiscard]] AlVal xa_trmp_note_dc(auto ds, auto cl, auto ctx);
[[nodiscard]] AlVal xa_trmp_cons_of(auto self, auto ivars, auto ctx);
[[nodiscard]] AlVal xa_trmp_unary_cons(auto cps, auto acc);
[[nodiscard]] AlVal xa_trmp_unary_cons_1(auto v, auto ts, auto acc);
[[nodiscard]] AlVal xa_trmp_close_cons(auto cs, auto ctx);
[[nodiscard]] AlVal xa_trmp_close_loop(auto work, auto ctx, auto seen, auto acc, auto n);
[[nodiscard]] AlVal xa_trmp_con_key(auto c);
[[nodiscard]] AlVal xa_trmp_super_insts(auto sm, auto args, auto acc);
[[nodiscard]] AlVal xa_trmp_chk_assoc_bounds(auto assocs, auto info, auto ctx);
[[nodiscard]] AlVal xa_trmp_first_unmet(auto trs, auto ty, auto cps, auto ctx);
[[nodiscard]] AlVal xa_trmp_entail_pcps(auto scps, auto env, auto cps, auto ctx);
[[nodiscard]] AlVal xa_trmp_entail_ty(auto need, auto ty, auto cps, auto ctx);
[[nodiscard]] AlVal xa_trmp_mentions_cps_p(auto ty, auto cps);
[[nodiscard]] AlVal xa_trmp_ty_mentions_p(auto stk, auto nm);
[[nodiscard]] AlVal xa_trmp_chk_super_list(auto sm, auto info, auto ctx);
[[nodiscard]] AlVal xa_trmp_pp_of(auto tlow, auto ctx);
[[nodiscard]] AlVal xa_trmp_closed_tuple_p(auto tys);
[[nodiscard]] AlVal xa_trmp_match_pimpl(auto tys, auto pps);
[[nodiscard]] AlVal xa_trmp_want_hyg1(auto ty, auto tpset);
[[nodiscard]] AlVal xa_trmp_repeat(auto x, auto n, auto acc);
[[nodiscard]] AlVal xa_trmp_map_wants(auto v, auto n, auto i, auto acc);
[[nodiscard]] AlVal xa_trmp_want_fields(auto hn, auto w, auto ctx);
[[nodiscard]] AlVal xa_trmp_want_owner_p(auto owner, auto w);
[[nodiscard]] AlVal xa_trmp_unopt(auto w);
[[nodiscard]] AlVal xa_trmp_want_hyg_list(auto tys, auto env, auto tpset, auto acc);
[[nodiscard]] AlVal xa_trmp_field_tys(auto fs, auto tvs, auto adt, auto ctx, auto acc);
[[nodiscard]] AlVal xa_trmp_field_ty_head_p(auto h, auto ctx);
[[nodiscard]] AlVal xa_trmp_want_hyg_unbound(auto ty, auto tpset, auto ienv);
[[nodiscard]] AlVal xa_trmp_want_hyg_unbound1(auto ty, auto tpset, auto ienv);
[[nodiscard]] AlVal xa_trmp_pair_tys(auto ps, auto acc);
[[nodiscard]] AlVal xa_trmp_match_loop(auto stk, auto tpset, auto env, auto ctx);
[[nodiscard]] AlVal xa_trmp_match_sym(auto pat, auto ty, auto rem, auto tpset, auto env, auto ctx);
[[nodiscard]] AlVal xa_trmp_zip_pairs(auto ps, auto ts, auto rem);
[[nodiscard]] AlVal xa_trmp_rec_pairs(auto pat, auto ty, auto strict);
[[nodiscard]] AlVal xa_trmp_rec_pairs_loop(auto pfs, auto tfs, auto strict, auto n, auto acc);
[[nodiscard]] AlVal xa_trmp_opt_ty_p(auto ty);
[[nodiscard]] AlVal xa_trmp_scope_hits(auto tlow, auto ttps, auto env, auto cs, auto acc);
[[nodiscard]] AlVal xa_trmp_con_in_p(auto c, auto cs);
[[nodiscard]] AlVal xa_trmp_agree_p(auto ttps, auto args, auto env);
[[nodiscard]] AlVal xa_trmp_env_vals(auto ns, auto env, auto acc);
[[nodiscard]] AlVal xa_trmp_entailed_p(auto tlow, auto tys, auto tps, auto ctx, auto d);
[[nodiscard]] AlVal xa_trmp_entail_tcps(auto cps, auto env, auto tps, auto ctx, auto d);
[[nodiscard]] AlVal xa_trmp_entail_traits(auto trs, auto ty, auto tps, auto ctx, auto d);
[[nodiscard]] AlVal xa_trmp_entailed_p1(auto tlow, auto tys, auto tps, auto ctx, auto d);
[[nodiscard]] AlVal xa_trmp_entail_unary(auto tlow, auto ty, auto tps, auto ctx, auto d);
[[nodiscard]] AlVal xa_trmp_rw_open_live(auto hn, auto args, auto tlow, auto tdisp, auto trec, auto tuple, auto rty, auto tps, auto ctx, auto st, auto mdisp);
[[nodiscard]] AlVal xa_trmp_erase_env(auto pats, auto ivars, auto tys, auto env, auto tps);
[[nodiscard]] AlVal xa_trmp_open_c_p(auto pats, auto tys, auto tps);
[[nodiscard]] AlVal xa_trmp_erase_loop(auto ivars, auto env, auto tps);
[[nodiscard]] AlVal xa_trmp_pats_inst(auto pats, auto env, auto acc);
[[nodiscard]] AlVal xa_trmp_rw_conc(auto hn, auto args, auto tlow, auto tdisp, auto trec, auto tuple, auto rty, auto ctx, auto st);
[[nodiscard]] AlVal xa_trmp_no_impl(auto tdisp, auto tuple, auto ctx);
[[nodiscard]] AlVal xa_trmp_has_impl_p(auto tlow, auto tys, auto ctx, auto d);
[[nodiscard]] AlVal xa_trmp_chk_conc_supers(auto sm, auto tuple, auto tdisp, auto ctx);
[[nodiscard]] AlVal xa_trmp_vars_in(auto stk, auto alltp, auto acc);
[[nodiscard]] AlVal xa_trmp_un_traits(auto v, auto un, auto acc);
[[nodiscard]] AlVal xa_trmp_first_proj(auto stk, auto ctx);
[[nodiscard]] AlVal xa_trmp_generic_cons_1(auto hdr, auto fname, auto alltp, auto cps0, auto ps, auto ret, auto ctx);
[[nodiscard]] AlVal xa_trmp_eq_types(auto eqs, auto acc);
[[nodiscard]] AlVal xa_trmp_nil_marks(auto ts, auto acc);
[[nodiscard]] AlVal xa_trmp_rw_keep(auto xs, auto env, auto tps, auto ctx, auto st, auto acc, auto tacc);
[[nodiscard]] AlVal xa_trmp_chk_gcons_mu(auto mu, auto benv, auto tps, auto ctx);
[[nodiscard]] AlVal xa_trmp_fix_list(auto tys, auto benv, auto tps, auto ctx, auto acc);
[[nodiscard]] AlVal xa_trmp_chk_gcons_eq(auto eqs, auto benv, auto tps, auto ctx, auto fname);
[[nodiscard]] AlVal xa_trmp_ret_only_set(auto alltp, auto ptys, auto ctx, auto acc);
[[nodiscard]] AlVal xa_trmp_cons_projs(auto cs, auto ctx, auto acc);
[[nodiscard]] AlVal xa_trmp_assoc_apps(auto as, auto args, auto acc);
[[nodiscard]] AlVal xa_trmp_eq_rhs(auto eqs, auto acc);
[[nodiscard]] AlVal xa_trmp_norm_list(auto tys, auto tps, auto ctx, auto acc);
[[nodiscard]] AlVal xa_trmp_norm_prot(auto ty, auto tps, auto ctx);
[[nodiscard]] AlVal xa_trmp_tv_hide(auto ty, auto tps);
[[nodiscard]] AlVal xa_trmp_tv_hide1(auto ty, auto tps);
[[nodiscard]] AlVal xa_trmp_tv_unhide(auto ty);
[[nodiscard]] AlVal xa_trmp_tv_unhide1(auto ty);
[[nodiscard]] AlVal xa_trmp_spec_env(auto tyenv, auto ctx);
[[nodiscard]] AlVal xa_trmp_subst_cons(auto cs, auto env, auto acc);
[[nodiscard]] AlVal xa_trmp_subst_all(auto tys, auto env, auto acc);
[[nodiscard]] AlVal xa_trmp_meta2_methods(auto recs, auto acc);
[[nodiscard]] AlVal xa_trmp_meta2_assocs(auto as, auto acc);
[[nodiscard]] AlVal xa_trmp_defaulted(auto recs, auto acc);
[[nodiscard]] AlVal xa_trmp_iface_inh_methods(auto ms, auto tlow, auto comp, auto pimpl, auto ctx);
[[nodiscard]] AlVal xa_trmp_inh_loop(auto dfs, auto ms, auto tlow, auto comp, auto acc);
[[nodiscard]] AlVal xa_trmp_ms_has_p(auto nm, auto ms);
[[nodiscard]] AlVal xa_trmp_inh_defs(auto fs, auto forms, auto acc);
[[nodiscard]] AlVal xa_trmp_find_trait_form(auto tlow, auto fs);
[[nodiscard]] AlVal xa_trmp_inh_stubs(auto f, auto h, auto tf);
[[nodiscard]] AlVal xa_trmp_bind_env(auto bs, auto env);
[[nodiscard]] AlVal xa_trmp_inh_stub_loop(auto ms, auto have, auto tlow, auto comp, auto env, auto sg, auto acc);
[[nodiscard]] AlVal xa_trmp_iface_ivars(auto ps, auto acc);
[[nodiscard]] AlVal xa_trmp_iface_pats(auto tys, auto ivs, auto acc);
[[nodiscard]] AlVal xa_trmp_iface_pcomp(auto pats, auto acc);
[[nodiscard]] AlVal xa_trmp_iface_methods(auto ds, auto tlow, auto comp, auto pimpl, auto acc);
[[nodiscard]] AlVal xa_trmp_iface_binds(auto es, auto acc);
[[nodiscard]] AlVal xa_trmp_seed_methods2(auto ms, auto tps, auto acc);
[[nodiscard]] AlVal xa_trmp_seed_assocs(auto as, auto acc);
[[nodiscard]] AlVal xa_trmp_super_spec_list(auto es, auto acc);
[[nodiscard]] AlVal xa_trmp_seed_ivars(auto es, auto acc);
[[nodiscard]] AlVal xa_trmp_seed_binds(auto es, auto acc);
[[nodiscard]] AlVal xa_trmp_chk_not_seeded(auto rec, auto tdisp, auto tlow, auto ctx);
[[nodiscard]] AlVal xa_trmp_chk_seeded_defaults(auto dl, auto seen, auto tdisp, auto tlow, auto ctx);

/// Work budget shared by projection normalization, bound checking and parameterized-impl search per resolution.
[[nodiscard]] AlVal xa_trmp_budget() {
  return int64_t{4096};
}

/// Every type parameter of a trait record, in declaration order (a Wave-T11 record carries only the first).
[[nodiscard]] AlVal xa_trmp_trec_tps(auto trec) {
  const auto tps = xa_nth_safe(int64_t{4}, trec);
  if (al_is_pair(tps)) {
    return tps;
  } else {
    return al_list(al_nth(int64_t{1}, trec));
  }
}

/// Number of type parameters of a trait record.
[[nodiscard]] AlVal xa_trmp_trec_n(auto trec) {
  return xa_list_len(xa_trmp_trec_tps(trec));
}

/// Supertraits of a trait record as `(super-low index ...)` entries; a Wave-T11 record maps its identity supers.
[[nodiscard]] AlVal xa_trmp_trec_smaps(auto trec) {
  const auto sm = xa_nth_safe(int64_t{5}, trec);
  if (al_is_pair(sm)) {
    return sm;
  } else {
    return xa_trmp_ident_smaps(xa_nth_safe(int64_t{3}, trec), nullptr);
  }
}

/// Identity index maps `(s 0)` of the Wave-T11 supertrait names of a single-parameter trait.
[[nodiscard]] AlVal xa_trmp_ident_smaps(auto ss, auto acc) {
  if (al_is_null(al_is_pair(ss))) {
    return al_reverse(acc);
  } else {
    return xa_trmp_ident_smaps(al_tail(ss), al_cons(al_list(al_head(ss), int64_t{0}), acc));
  }
}

/// Associated type declarations of a trait record, `((name-low disp (bound-low ...)) ...)`.
[[nodiscard]] AlVal xa_trmp_trec_assocs(auto trec) {
  return xa_nth_safe(int64_t{6}, trec);
}

/// Trait record of a lowercase trait name, or nil.
[[nodiscard]] AlVal xa_trmp_trec(auto tlow, auto ctx) {
  const auto h = xa_avl_get(al_cat("t:", tlow), ctx);
  if (al_is_null(h)) {
    return nullptr;
  } else {
    return al_tail(h);
  }
}

/// Tests whether a trait takes the Wave-T15 path: several parameters, associated types or index-mapped supers.
[[nodiscard]] AlVal xa_trmp_mp_trec_p(auto trec) {
  return al_is_pair(xa_nth_safe(int64_t{4}, trec));
}

/// Tests whether a datum is a keyword symbol such as `:type` or `:where`.
[[nodiscard]] AlVal xa_trmp_kw_p(auto x) {
  return (al_is_sym(x) &&
    (!al_is_null(x)) &&
    (al_len(al_str(x)) > int64_t{1}) &&
    al_equal(al_at_c<0>(al_str(x)), int64_t{58}));
}

/// Tests whether a datum is the `:type` keyword that heads an associated type entry.
[[nodiscard]] AlVal xa_trmp_type_kw_p(auto x) {
  return (al_is_sym(x) && (!al_is_null(x)) && al_equal(al_string_downcase(al_str(x)), ":type"));
}

/// Tests whether a trait or impl body entry is an associated type entry `(:type ...)`.
[[nodiscard]] AlVal xa_trmp_assoc_entry_p(auto e) {
  return al_and(al_is_pair(e), [&]() -> AlVal { return xa_trmp_type_kw_p(al_head(e)); });
}

/// Position of a string in a list, or -1.
[[nodiscard]] AlVal xa_trmp_index_of(auto s, auto xs, auto i) {
  if (al_is_null(al_is_pair(xs))) {
    return int64_t{-1};
  } else if (al_equal(s, al_head(xs))) {
    return i;
  } else {
    return xa_trmp_index_of(s, al_tail(xs), (i + int64_t{1}));
  }
}

/// Elements of `xs` at each index of `is`, in index order (nil for an out-of-range index).
[[nodiscard]] AlVal xa_trmp_pick(auto xs, auto is, auto acc) {
  if (al_is_null(al_is_pair(is))) {
    return al_reverse(acc);
  } else {
    return xa_trmp_pick(xs, al_tail(is), al_cons(xa_nth_safe(al_head(is), xs), acc));
  }
}

/// AVL substitution binding each name of `ns` to the element of `tys` in the same position.
[[nodiscard]] AlVal xa_trmp_zip_avl(auto ns, auto tys, auto acc) {
  if (al_is_null(al_is_pair(ns)) || al_is_null(al_is_pair(tys))) {
    return acc;
  } else {
    return xa_trmp_zip_avl(al_tail(ns), al_tail(tys), xa_avl_put(al_head(ns), al_head(tys), acc));
  }
}

/// Joins a list of strings with a separator.
[[nodiscard]] AlVal xa_trmp_join(auto xs, auto sep, auto acc) {
  if (al_is_null(al_is_pair(xs))) {
    return acc;
  } else if (al_equal(acc, "")) {
    return xa_trmp_join(al_tail(xs), sep, al_head(xs));
  } else {
    return xa_trmp_join(al_tail(xs), sep, al_cat(acc, al_cat(sep, al_head(xs))));
  }
}

/// Display form of a type tuple in diagnostics: `(i64 str)`.
[[nodiscard]] AlVal xa_trmp_tuple_show(auto tys) {
  return al_format_sexp(tys);
}

/// Canonical identity of a concrete type tuple: the Wave-T11 identity for one position, else the printed list
/// of the per-position structural keys (printing is injective under the One Reader rule).
[[nodiscard]] AlVal xa_trmp_tuple_ident(auto tys) {
  if (al_is_null(al_tail(tys))) {
    return xa_tr_ty_ident(al_head(tys));
  } else {
    return al_format_sexp(xa_trmp_keys(tys, nullptr));
  }
}

/// Structural keys of every type of a list.
[[nodiscard]] AlVal xa_trmp_keys(auto tys, auto acc) {
  if (al_is_null(al_is_pair(tys))) {
    return al_reverse(acc);
  } else {
    return xa_trmp_keys(al_tail(tys), al_cons(xa_tr_ty_key(al_head(tys)), acc));
  }
}

/// Mangled component of a type tuple: per-position components joined by `__`, or nil when one has none.
[[nodiscard]] AlVal xa_trmp_tuple_comp(auto tys, auto acc) {
  if (al_is_null(al_is_pair(tys))) {
    return acc;
  } else {
    const auto c = xa_tr_ty_comp(al_head(tys));
    if (al_is_null(c)) {
      return nullptr;
    } else if (al_is_null(acc)) {
      return xa_trmp_tuple_comp(al_tail(tys), c);
    } else {
      return xa_trmp_tuple_comp(al_tail(tys), al_cat(acc, al_cat("__", c)));
    }
  }
}

/// Validates the type parameter list of a multi-parameter trait header into lowercase names.
[[nodiscard]] AlVal xa_trmp_chk_tparams(auto xs, auto disp, auto seen, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_null(al_is_pair(xs))) {
    throw std::runtime_error(al_str(al_cat("Trait error: malformed header of trait ", disp)));
  } else {
    const auto p = al_head(xs);
    const auto raw = al_if((al_is_sym(p) && (!al_is_null(p))), [&]() { return al_str(p); }, [&]() { return ""; });
    const auto low = al_string_downcase(raw);
    if (al_truthy(xa_trmp_kw_p(p))) {
      throw std::runtime_error(al_str(al_cat("Type error: keyword ", al_cat(raw, " is not a type parameter"))));
    } else if (al_truthy(xa_sym_bang_p(p))) {
      throw std::runtime_error(al_str(al_cat("Trait error: invalid effect parameter ", al_cat(raw, al_cat(" in the header of trait ", disp)))));
    } else if (al_equal(raw, "") ||
      al_truthy(xa_prim_type_name_p(low)) ||
      (al_string_find(raw, "/", int64_t{0}) >= int64_t{0}) ||
      al_equal(al_at_c<0>(raw), int64_t{32})) {
      throw std::runtime_error(al_str(al_cat("Trait error: invalid type parameter ", al_cat(al_if(al_equal(raw, ""), [&]() { return al_format_sexp(p); }, [&]() { return raw; }), al_cat(" in trait ", disp)))));
    } else if (al_truthy(xa_sb_has_p(low, seen))) {
      throw std::runtime_error(al_str(al_cat("Trait error: trait ", al_cat(disp, al_cat(" declares type parameter ", al_cat(raw, " twice"))))));
    } else {
      return xa_trmp_chk_tparams(al_tail(xs), disp, xa_avl_put(low, true, seen), al_cons(low, acc));
    }
  }
}

/// Tests whether a trait declaration needs the Wave-T15 path: several header parameters, an associated type entry,
/// or a supertrait applied to anything but the trait's single parameter.
[[nodiscard]] AlVal xa_trmp_trait_form_p(auto f) {
  const auto hdr = al_if(al_is_pair(al_tail(f)), [&]() { return al_nth(int64_t{1}, f); }, [&]() { return nullptr; });
  return al_and(
    al_is_pair(hdr),
    [&]() -> AlVal {
      return al_and(
        xa_proper_list_p(hdr),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(al_tail(hdr)),
            [&]() -> AlVal {
              return al_or(
                al_is_pair(al_tail(al_tail(hdr))),
                [&]() -> AlVal {
                  return al_or(
                    xa_trmp_kw_p(al_nth(int64_t{1}, hdr)),
                    [&]() -> AlVal {
                      return al_or(
                        xa_decl_name_bad_p(al_head(hdr)),
                        [&]() -> AlVal {
                          return al_or(
                            xa_decl_name_bad_p(al_nth(int64_t{1}, hdr)),
                            [&]() -> AlVal {
                              return al_or(
                                xa_trmp_has_assoc_p(al_tail(al_tail(f))),
                                [&]() -> AlVal {
                                  return xa_trmp_nonident_super_p(al_tail(al_tail(f)), al_nth(int64_t{1}, hdr));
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

/// Tests whether a trait body declares an associated type.
[[nodiscard]] AlVal xa_trmp_has_assoc_p(auto xs) {
  if (al_is_null(al_is_pair(xs))) {
    return nullptr;
  } else if (al_truthy(xa_trmp_assoc_entry_p(al_head(xs)))) {
    return true;
  } else {
    return xa_trmp_has_assoc_p(al_tail(xs));
  }
}

/// Tests whether a `:super` clause applies a supertrait to anything other than the single parameter `tp`.
[[nodiscard]] AlVal xa_trmp_nonident_super_p(auto xs, auto tp) {
  if (al_is_null(al_and(
    al_is_pair(xs),
    [&]() -> AlVal {
      return al_and(
        xa_tr_super_kw_p(al_head(xs)),
        [&]() -> AlVal {
          return (al_is_pair(al_tail(xs)) && al_is_pair(al_nth(int64_t{1}, xs)));
        }
      );
    }
  ))) {
    return nullptr;
  } else {
    const auto spec = al_nth(int64_t{1}, xs);
    return xa_trmp_nonident_loop(
      al_if(al_is_sym(al_head(spec)), [&]() { return al_list(spec); }, [&]() { return spec; }),
      tp
    );
  }
}

/// Scans supertrait entries for one that is not a single-argument `(Super x)` (the Wave-T11 path validates those,
/// with its own diagnostics, when the declaring trait has one parameter).
[[nodiscard]] AlVal xa_trmp_nonident_loop(auto es, auto tp) {
  if (al_is_null(al_is_pair(es))) {
    return nullptr;
  } else if (al_is_pair(al_head(es)) &&
    al_is_pair(al_tail(al_head(es))) &&
    al_is_null(al_tail(al_tail(al_head(es))))) {
    return xa_trmp_nonident_loop(al_tail(es), tp);
  } else {
    return true;
  }
}

/// Validates one `(Super tpi ... [E ...])` supertrait entry of a Wave-T15 trait into `(super-low index ...)`: the
/// supertrait must be declared, applied at its own arity, to parameters of the declaring trait (trailing effect
/// arguments, Wave-T18 rule 15, are validated and recorded by `xa-tref-super-effs`).
[[nodiscard]] AlVal xa_trmp_super_entry(auto e, auto disp, auto low, auto tps, auto ctx) {
  [[maybe_unused]] const auto _sh = [&]() -> AlVal {
    if (al_is_pair(e) &&
      al_truthy(xa_proper_list_p(e)) &&
      al_is_sym(al_head(e)) &&
      (!al_is_null(al_head(e))) &&
      al_is_pair(al_tail(e))) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("Trait error: trait ", al_cat(disp, " has a malformed :super clause"))));
    }
  }();
  const auto sdisp = al_str(al_head(e));
  const auto slow = al_string_downcase(sdisp);
  [[maybe_unused]] const auto _self = [&]() -> AlVal {
    if (al_equal(slow, low)) {
      throw std::runtime_error(al_str(al_cat("Trait error: trait ", al_cat(disp, " is its own supertrait"))));
    } else {
      return true;
    }
  }();
  const auto srec = xa_trmp_trec(slow, ctx);
  const auto prov = al_and(al_is_null(srec), [&]() -> AlVal { return xa_sb_has_p(" ?iface", ctx); });
  [[maybe_unused]] const auto _k = [&]() -> AlVal {
    if (al_is_null(srec) && al_is_null(prov)) {
      throw std::runtime_error(al_str(al_cat("Trait error: unknown supertrait ", al_cat(sdisp, al_cat(" of trait ", disp)))));
    } else {
      return true;
    }
  }();
  const auto targs = al_tail(xa_tref_strip_app(e));
  [[maybe_unused]] const auto _ar = al_if(al_truthy(prov), [&]() { return true; }, [&]() { return xa_trmp_chk_arity(sdisp, xa_trmp_trec_n(srec), xa_list_len(targs)); });
  const auto idx = xa_trmp_super_idxs(targs, tps, sdisp, disp, nullptr);
  [[maybe_unused]] const auto _cy = [&]() -> AlVal {
    if (al_truthy(xa_tr_eff_member_p(low, xa_trmp_super_names_close(al_list(slow), ctx)))) {
      throw std::runtime_error(al_str(al_cat("Trait error: supertrait cycle between ", al_cat(disp, al_cat(" and ", sdisp)))));
    } else {
      return true;
    }
  }();
  return al_cons(slow, idx);
}

/// Fails with the Section 2.9 arity diagnostic unless a trait application has the trait's own arity.
[[nodiscard]] AlVal xa_trmp_chk_arity(auto tdisp, auto want, auto got) {
  if (al_equal(want, got)) {
    return true;
  } else {
    throw std::runtime_error(al_str(al_cat("Type error: trait ", al_cat(tdisp, al_cat(" expects ", al_cat(al_str(want), al_cat((al_equal(want, int64_t{1}) ? " type argument, got " : " type arguments, got "), al_str(got))))))));
  }
}

/// Indices into the declaring trait's parameters of every argument of a supertrait entry.
[[nodiscard]] AlVal xa_trmp_super_idxs(auto xs, auto tps, auto sdisp, auto disp, auto acc) {
  if (al_is_null(al_is_pair(xs))) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(xs);
    const auto i = al_if(al_is_sym(a), [&]() { return xa_trmp_index_of(al_string_downcase(al_str(a)), tps, int64_t{0}); }, [&]() { return int64_t{-1}; });
    if (i < int64_t{0}) {
      throw std::runtime_error(al_str(al_cat("Trait error: supertrait ", al_cat(sdisp, al_cat(" of trait ", al_cat(disp, al_cat(" must be applied to type parameters of ", disp)))))));
    } else {
      return xa_trmp_super_idxs(al_tail(xs), tps, sdisp, disp, al_cons(i, acc));
    }
  }
}

/// Transitive supertrait names of a work list (each visited once, the walk bounded), over index-mapped records.
[[nodiscard]] AlVal xa_trmp_super_names_close(auto work, auto ctx) {
  return xa_trmp_snc_loop(work, ctx, nullptr, nullptr, int64_t{0});
}

/// Breadth-first walk of `xa-trmp-super-names-close`.
[[nodiscard]] AlVal xa_trmp_snc_loop(auto work, auto ctx, auto seen, auto acc, auto n) {
  if (al_is_null(al_is_pair(work)) || (n > xa_tr_super_cap())) {
    return al_reverse(acc);
  } else if (al_truthy(xa_sb_has_p(al_head(work), seen))) {
    return xa_trmp_snc_loop(al_tail(work), ctx, seen, acc, (n + int64_t{1}));
  } else {
    const auto r = xa_trmp_trec(al_head(work), ctx);
    return xa_trmp_snc_loop(
      xa_append_fast(
        al_tail(work),
        al_if(al_is_null(r), [&]() { return nullptr; }, [&]() { return xa_trmp_smap_names(xa_trmp_trec_smaps(r), nullptr); })
      ),
      ctx,
      xa_avl_put(al_head(work), true, seen),
      al_cons(al_head(work), acc),
      (n + int64_t{1})
    );
  }
}

/// Supertrait names of a list of index-mapped entries.
[[nodiscard]] AlVal xa_trmp_smap_names(auto sm, auto acc) {
  if (al_is_null(al_is_pair(sm))) {
    return al_reverse(acc);
  } else {
    return xa_trmp_smap_names(al_tail(sm), al_cons(al_head(al_head(sm)), acc));
  }
}

/// Validates every supertrait entry of a Wave-T15 trait, dropping an exact repeat.
[[nodiscard]] AlVal xa_trmp_super_entries(auto es, auto disp, auto low, auto tps, auto ctx, auto acc) {
  if (al_is_null(al_is_pair(es))) {
    return al_reverse(acc);
  } else {
    const auto e = xa_trmp_super_entry(al_head(es), disp, low, tps, ctx);
    return xa_trmp_super_entries(
      al_tail(es),
      disp,
      low,
      tps,
      ctx,
      al_if(al_truthy(xa_trmp_entry_member_p(e, acc)), [&]() { return acc; }, [&]() { return al_cons(e, acc); })
    );
  }
}

/// Tests whether an index-mapped supertrait entry is already in a list.
[[nodiscard]] AlVal xa_trmp_entry_member_p(auto e, auto es) {
  if (al_is_null(al_is_pair(es))) {
    return nullptr;
  } else if (al_equal(al_format_sexp(e), al_format_sexp(al_head(es)))) {
    return true;
  } else {
    return xa_trmp_entry_member_p(e, al_tail(es));
  }
}

/// Wave-T11 identity supertrait names of a single-parameter trait: entries applying a unary super to index 0.
[[nodiscard]] AlVal xa_trmp_ident_names(auto sm, auto n, auto acc) {
  if (al_is_null(al_is_pair(sm)) || (n > int64_t{1})) {
    return al_reverse(acc);
  } else if (al_equal(xa_list_len(al_head(sm)), int64_t{2}) &&
    al_equal(al_nth(int64_t{1}, al_head(sm)), int64_t{0})) {
    return xa_trmp_ident_names(al_tail(sm), n, al_cons(al_head(al_head(sm)), acc));
  } else {
    return xa_trmp_ident_names(al_tail(sm), n, acc);
  }
}

/// Splits a trait body into `(assoc-entries . method-entries)`, keeping source order inside each.
[[nodiscard]] AlVal xa_trmp_split_assocs(auto xs, auto as, auto ms) {
  if (al_is_null(al_is_pair(xs))) {
    return al_cons(al_reverse(as), al_reverse(ms));
  } else if (al_truthy(xa_trmp_assoc_entry_p(al_head(xs)))) {
    return xa_trmp_split_assocs(al_tail(xs), al_cons(al_head(xs), as), ms);
  } else {
    return xa_trmp_split_assocs(al_tail(xs), as, al_cons(al_head(xs), ms));
  }
}

/// Validates the Wave-T15 trait form `(trait (T a b ...) [:super ...] [(:type A ...)] method ...)` into the trait
/// table, with its methods (`m:`) and associated type names (`at:`) in the program-wide member namespace.
[[nodiscard]] AlVal xa_trmp_add_trait(auto f, auto ctx) {
  const auto hdr = al_nth(int64_t{1}, f);
  [[maybe_unused]] const auto _sh = [&]() -> AlVal {
    if (al_truthy(xa_proper_list_p(f)) &&
      al_is_pair(hdr) &&
      al_truthy(xa_proper_list_p(hdr)) &&
      al_is_sym(al_head(hdr)) &&
      (!al_is_null(al_head(hdr)))) {
      return true;
    } else {
      throw std::runtime_error(al_str("Trait error: expected (trait (Name a) (method ((x a) ...) -> R) ...)"));
    }
  }();
  const auto disp = al_str(al_head(hdr));
  const auto low = al_string_downcase(disp);
  [[maybe_unused]] const auto _sp = xa_rec_chk_decl_name(disp);
  [[maybe_unused]] const auto _nmok = [&]() -> AlVal {
    if (al_truthy(xa_builtin_type_name_p(xa_tr_base_name(low))) ||
      al_is_null(xa_tr_qual_name_ok_p(low)) ||
      al_truthy(xa_decl_name_bad_p(al_head(hdr)))) {
      throw std::runtime_error(al_str(al_cat("Trait error: invalid trait name ", disp)));
    } else {
      return true;
    }
  }();
  const auto eps = xa_tref_hdr_eps(al_tail(hdr), disp, nullptr, nullptr);
  const auto thdr = xa_tref_hdr_types(al_tail(hdr), nullptr);
  [[maybe_unused]] const auto _np = [&]() -> AlVal {
    if (al_is_pair(thdr)) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("Trait error: trait ", al_cat(disp, " expects at least 1 type parameter"))));
    }
  }();
  const auto tps = xa_trmp_chk_tparams(thdr, disp, nullptr, nullptr);
  [[maybe_unused]] const auto _dup = [&]() -> AlVal {
    if (al_truthy(xa_sb_has_p(al_cat("t:", low), ctx))) {
      throw std::runtime_error(al_str(al_cat("Trait error: duplicate trait ", disp)));
    } else {
      return true;
    }
  }();
  const auto sp = xa_tr_split_super(al_tail(al_tail(f)), disp);
  const auto smaps = xa_trmp_super_entries(al_head(sp), disp, low, tps, ctx, nullptr);
  const auto sa = xa_trmp_split_assocs(al_tail(sp), nullptr, nullptr);
  const auto assocs = xa_trat_parse_decls(al_head(sa), disp, low, tps, ctx, nullptr, nullptr);
  const auto ms = al_tail(sa);
  [[maybe_unused]] const auto _m0 = [&]() -> AlVal {
    if (al_is_pair(ms)) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("Trait error: trait ", al_cat(disp, " declares no methods"))));
    }
  }();
  const auto ms2 = xa_trat_expand_bare_ms(ms, assocs, tps, nullptr);
  const auto tp1 = al_if(al_is_null(al_tail(tps)), [&]() { return al_head(tps); }, [&]() { return nullptr; });
  const auto actx = xa_trat_add_names(assocs, low, ctx);
  const auto recs0 = xa_tr_exp_recs(
    xa_tr_parse_methods(ms2, disp, tp1, actx, nullptr, nullptr),
    tps,
    actx,
    nullptr
  );
  const auto recs = xa_trmp_method_dets(recs0, tps, disp, actx, nullptr);
  [[maybe_unused]] const auto _mm = xa_tr_chk_method_mods(recs, xa_tr_name_mod(low), disp);
  const auto eff = xa_tref_with_super_effs(
    xa_tref_chk_trait(recs, eps, disp),
    xa_tref_super_effs(al_head(sp), eps, disp, ctx, nullptr)
  );
  const auto rec = xa_tref_trec_with_eff(
    al_list(
      disp,
      al_head(tps),
      recs,
      xa_trmp_ident_names(smaps, xa_list_len(tps), nullptr),
      tps,
      smaps,
      assocs
    ),
    eff
  );
  const auto ctx1 = xa_avl_put(al_cat("t:", low), rec, actx);
  return xa_tr_add_methods(recs, low, ctx1);
}

/// Determinacy and mention check of each method of a Wave-T15 trait: every trait parameter must occur in a
/// parameter type or the return type outside projection arguments. Slot 5 becomes the first-parameter dispatch
/// index of the first trait parameter (-1 when none) and slot 8 the record `((tp . arg-index-or-nil) ...)`.
[[nodiscard]] AlVal xa_trmp_method_dets(auto recs, auto tps, auto disp, auto ctx, auto acc) {
  if (al_is_null(recs)) {
    return al_reverse(acc);
  } else {
    const auto r = al_head(recs);
    const auto dets = xa_trmp_dets_of(
      tps,
      al_nth(int64_t{2}, r),
      al_nth(int64_t{3}, r),
      al_nth(int64_t{1}, r),
      disp,
      ctx,
      nullptr
    );
    const auto single = al_is_null(al_tail(tps));
    const auto idx = al_if(al_truthy(single), [&]() { return al_nth(int64_t{5}, r); }, [&]() { return xa_tr_disp_idx(al_nth(int64_t{2}, r), al_head(tps), int64_t{0}); });
    return xa_trmp_method_dets(
      al_tail(recs),
      tps,
      disp,
      ctx,
      al_cons(al_list(
        al_nth(int64_t{0}, r),
        al_nth(int64_t{1}, r),
        al_nth(int64_t{2}, r),
        al_nth(int64_t{3}, r),
        al_nth(int64_t{4}, r),
        idx,
        xa_nth_safe(int64_t{6}, r),
        xa_nth_safe(int64_t{7}, r),
        dets
      ), acc)
    );
  }
}

/// Determinacy entries of one method: the first parameter whose type mentions each trait parameter, nil when only
/// the return type mentions it, and the Section 2.9 diagnostic when neither does.
[[nodiscard]] AlVal xa_trmp_dets_of(auto tps, auto ps, auto ret, auto mdisp, auto disp, auto ctx, auto acc) {
  if (al_is_null(tps)) {
    return al_reverse(acc);
  } else {
    const auto tp = al_head(tps);
    const auto i = xa_trmp_param_mention(ps, tp, int64_t{0}, ctx);
    [[maybe_unused]] const auto _m = [&]() -> AlVal {
      if ((i >= int64_t{0}) || al_truthy(xa_trmp_mentions_p(ret, tp, ctx))) {
        return true;
      } else {
        throw std::runtime_error(al_str(al_cat("Trait error: method ", al_cat(mdisp, al_cat(" of trait ", al_cat(disp, al_cat(" does not mention type parameter ", tp)))))));
      }
    }();
    return xa_trmp_dets_of(
      al_tail(tps),
      ps,
      ret,
      mdisp,
      disp,
      ctx,
      al_cons(al_cons(tp, al_if((i >= int64_t{0}), [&]() { return i; }, [&]() { return nullptr; })), acc)
    );
  }
}

/// Index of the first `(name . type)` parameter whose type mentions `tp` outside projections, or -1.
[[nodiscard]] AlVal xa_trmp_param_mention(auto ps, auto tp, auto i, auto ctx) {
  if (al_is_null(al_is_pair(ps))) {
    return int64_t{-1};
  } else if (al_truthy(xa_trmp_mentions_p(al_tail(al_head(ps)), tp, ctx))) {
    return i;
  } else {
    return xa_trmp_param_mention(al_tail(ps), tp, (i + int64_t{1}), ctx);
  }
}

/// Tests whether a type expression mentions the type variable `tp` outside the arguments of a projection.
[[nodiscard]] AlVal xa_trmp_mentions_p(auto ty, auto tp, auto ctx) {
  return xa_trmp_mentions_loop(al_list(ty), tp, ctx);
}

/// Explicit-stack walk of `xa-trmp-mentions-p`.
[[nodiscard]] AlVal xa_trmp_mentions_loop(auto stk, auto tp, auto ctx) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_null(x)) {
      return xa_trmp_mentions_loop(rem, tp, ctx);
    } else if (al_is_sym(x)) {
      if (al_equal(al_string_downcase(al_str(x)), tp)) {
        return true;
      } else {
        return xa_trmp_mentions_loop(rem, tp, ctx);
      }
    } else if (al_is_pair(x) && al_truthy(xa_trat_proj_p(x, ctx))) {
      return xa_trmp_mentions_loop(rem, tp, ctx);
    } else if (al_is_pair(x)) {
      return xa_trmp_mentions_loop(al_cons(al_head(x), al_cons(al_tail(x), rem)), tp, ctx);
    } else {
      return xa_trmp_mentions_loop(rem, tp, ctx);
    }
  }
}

/// Environment mode of `xa-tr-subst-tp` (a nil type parameter): with a `" ?bare"` entry the bare associated type
/// names of the map it holds are expanded, otherwise every trait parameter is substituted at once through the
/// AVL map `env`, which is how an impl of a multi-parameter trait instantiates its signatures and default bodies.
[[nodiscard]] AlVal xa_trmp_subst_mode(auto ty, auto env) {
  const auto h = xa_avl_get(" ?bare", env);
  const auto nm = xa_avl_get(" ?norm", env);
  if (!al_is_null(h)) {
    return xa_trat_bare_ty(ty, al_tail(h));
  } else if (al_is_null(nm)) {
    return xa_tr_subst_env(ty, env);
  } else {
    const auto n = al_tail(nm);
    return xa_trat_normalize(
      xa_tr_subst_env(ty, env),
      al_nth(int64_t{0}, n),
      al_list(al_nth(int64_t{1}, n), al_nth(int64_t{2}, n), al_nth(int64_t{3}, n))
    );
  }
}

/// Tests whether an `(impl X Y ...)` form is parameterized: `Y` is a proper list headed by a symbol that is no
/// definition keyword (`def`, `defun`, `def-`, `defun-local`, by base name) and no keyword such as `:type`. Every
/// reader of impl headers shares this rule, so `(impl (T i64) (def- m ...))` is a concrete impl everywhere.
[[nodiscard]] AlVal xa_trmp_pimpl_form_p(auto f) {
  return al_and(
    al_is_pair(al_tail(f)),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(al_tail(al_tail(f))),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(al_nth(int64_t{1}, f)),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(al_nth(int64_t{2}, f)),
                [&]() -> AlVal {
                  return al_and(
                    xa_proper_list_p(al_nth(int64_t{2}, f)),
                    [&]() -> AlVal {
                      return (al_is_sym(al_head(al_nth(int64_t{2}, f))) &&
                        (!(al_is_null(al_head(al_nth(int64_t{2}, f))))) &&
                        al_is_null(xa_trmp_kw_p(al_head(al_nth(int64_t{2}, f)))) &&
                        al_is_null(xa_str_in(
                          xa_tr_base_name(al_string_downcase(al_str(al_head(al_nth(int64_t{2}, f))))),
                          "def",
                          "defun",
                          "def-",
                          "defun-local"
                        )));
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

/// Trait application header of an impl form (`(Trait T ...)`), whichever of the two shapes it takes.
[[nodiscard]] AlVal xa_trmp_impl_hdr(auto f) {
  if (al_truthy(xa_trmp_pimpl_form_p(f))) {
    return xa_tref_strip_app(al_nth(int64_t{2}, f));
  } else if (al_is_pair(al_tail(f))) {
    return xa_tref_strip_app(al_nth(int64_t{1}, f));
  } else {
    return nullptr;
  }
}

/// Target types of an impl form, `(T1 ... Tn)`.
[[nodiscard]] AlVal xa_trmp_impl_targets(auto f) {
  const auto h = xa_trmp_impl_hdr(f);
  if (al_is_pair(h)) {
    return al_tail(h);
  } else {
    return nullptr;
  }
}

/// Wave-T15 A+B: rejects an impl any of whose target positions is a structural record type, written directly or
/// through a type alias (impl variables shadow aliases of the same name). Records are not impl targets this wave.
[[nodiscard]] AlVal xa_trmp_chk_rec_targets(auto f, auto ctx) {
  const auto ivs = al_if(al_truthy(xa_trmp_pimpl_form_p(f)), [&]() { return xa_trmp_rec_ivars(al_nth(int64_t{1}, f), nullptr); }, [&]() { return nullptr; });
  return xa_trmp_chk_rec_targets_loop(xa_trmp_impl_targets(f), ivs, ctx);
}

/// Walks the target positions of `xa-trmp-chk-rec-targets`, expanding aliases before the record test.
[[nodiscard]] AlVal xa_trmp_chk_rec_targets_loop(auto tys, auto ivs, auto ctx) {
  if (al_is_null(al_is_pair(tys))) {
    return true;
  } else if (al_truthy(xa_rec_type_p(al_head(tys))) ||
    (((al_is_sym(al_head(tys)) && (!al_is_null(al_head(tys)))) ||
        (al_is_pair(al_head(tys)) &&
          al_truthy(xa_proper_list_p(al_head(tys))) &&
          al_is_sym(al_head(al_head(tys))))) &&
      al_truthy(xa_rec_type_p(xa_tr_exp_ty(al_head(tys), ivs, ctx))))) {
    throw std::runtime_error(al_str("Impl error: a structural record type cannot be an impl target; wrap it in a struct"));
  } else {
    return xa_trmp_chk_rec_targets_loop(al_tail(tys), ivs, ctx);
  }
}

/// Lowercase names of a parameterized impl's variables, from `(a (b Trait ...) ...)`; malformed entries are skipped
/// here and reported by the impl's own validation.
[[nodiscard]] AlVal xa_trmp_rec_ivars(auto xs, auto acc) {
  if (al_is_null(al_is_pair(xs))) {
    return al_reverse(acc);
  } else if (al_is_sym(al_head(xs)) && (!al_is_null(al_head(xs)))) {
    return xa_trmp_rec_ivars(al_tail(xs), al_cons(al_string_downcase(al_str(al_head(xs))), acc));
  } else if (al_is_pair(al_head(xs)) &&
    al_is_sym(al_head(al_head(xs))) &&
    (!al_is_null(al_head(al_head(xs))))) {
    return xa_trmp_rec_ivars(
      al_tail(xs),
      al_cons(al_string_downcase(al_str(al_head(al_head(xs)))), acc)
    );
  } else {
    return xa_trmp_rec_ivars(al_tail(xs), acc);
  }
}

/// Tests whether an impl form takes the Wave-T15 lowering: its trait is a Wave-T15 trait, or its body binds an
/// associated type (rejected there when the trait declares none).
[[nodiscard]] AlVal xa_trmp_impl_form_p(auto f, auto ctx) {
  const auto h = xa_trmp_impl_hdr(f);
  const auto trec = al_if((al_is_pair(h) && al_is_sym(al_head(h)) && (!al_is_null(al_head(h)))), [&]() { return xa_trmp_trec(al_string_downcase(al_str(al_head(h))), ctx); }, [&]() { return nullptr; });
  return al_or(
    al_and(trec, [&]() -> AlVal { return xa_trmp_mp_trec_p(trec); }),
    [&]() -> AlVal {
      return xa_trmp_has_assoc_p(al_if(al_truthy(xa_trmp_pimpl_form_p(f)), [&]() { return al_tail(al_tail(al_tail(f))); }, [&]() { return al_tail(al_tail(f)); }));
    }
  );
}

/// Parses one target position of an impl into its pattern; `ivs` names the impl's own variables.
[[nodiscard]] AlVal xa_trmp_parse_pattern(auto ty, auto ivs, auto tdisp, auto tydisp, auto ctx) {
  const auto nm = xa_tr_tyname(ty);
  if (al_truthy(nm) && al_truthy(xa_str_in_list_p(nm, ivs))) {
    return al_list(al_sym("v"), nm);
  } else if (al_truthy(nm) &&
    (al_truthy(xa_tr_prim_type_p(nm)) || al_truthy(xa_sb_has_p(al_cat("ty:", nm), ctx)))) {
    return al_list(al_sym("c"), ty);
  } else if (al_is_pair(ty) &&
    al_truthy(xa_proper_list_p(ty)) &&
    al_is_sym(al_head(ty)) &&
    (!al_is_null(al_head(ty))) &&
    al_is_pair(al_tail(ty)) &&
    al_is_pair(ivs)) {
    const auto h = al_string_downcase(al_str(al_head(ty)));
    const auto vs = xa_tr_lows(al_tail(ty), nullptr);
    [[maybe_unused]] const auto _ok = [&]() -> AlVal {
      if (al_equal(xa_list_len(vs), xa_list_len(al_tail(ty))) &&
        al_truthy(xa_trmp_all_in_p(vs, ivs))) {
        return true;
      } else {
        throw std::runtime_error(al_str(al_cat("Impl error: target ", al_cat(tydisp, al_cat(" of trait ", al_cat(tdisp, " must apply each constructor to distinct impl variables"))))));
      }
    }();
    [[maybe_unused]] const auto _ca = xa_tr_chk_ctor(h, xa_list_len(vs), tdisp, tydisp, ctx);
    return al_cons(al_sym("k"), al_cons(h, vs));
  } else {
    throw std::runtime_error(al_str(al_cat("Impl error: invalid target type ", al_cat(xa_tr_ty_show(ty), al_cat(" for trait ", al_cat(tdisp, (al_is_pair(ivs) ? "" : "; a structured target is implemented by (impl ((a Trait) ...) (Trait (C a ...)) ...)")))))));
  }
}

/// Tests whether every name of `xs` occurs in `ys`.
[[nodiscard]] AlVal xa_trmp_all_in_p(auto xs, auto ys) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_truthy(xa_str_in_list_p(al_head(xs), ys))) {
    return xa_trmp_all_in_p(al_tail(xs), ys);
  } else {
    return nullptr;
  }
}

/// Parses every target position of an impl into patterns.
[[nodiscard]] AlVal xa_trmp_parse_patterns(auto tys, auto ivs, auto tdisp, auto tydisp, auto ctx, auto acc) {
  if (al_is_null(al_is_pair(tys))) {
    return al_reverse(acc);
  } else {
    return xa_trmp_parse_patterns(
      al_tail(tys),
      ivs,
      tdisp,
      tydisp,
      ctx,
      al_cons(xa_trmp_parse_pattern(al_head(tys), ivs, tdisp, tydisp, ctx), acc)
    );
  }
}

/// Impl variables a list of patterns mentions, in order and with repeats.
[[nodiscard]] AlVal xa_trmp_pattern_vars(auto pats, auto acc) {
  if (al_is_null(pats)) {
    return al_reverse(acc);
  } else if (al_eq(al_head(al_head(pats)), al_sym("v"))) {
    return xa_trmp_pattern_vars(al_tail(pats), al_cons(al_nth(int64_t{1}, al_head(pats)), acc));
  } else if (al_eq(al_head(al_head(pats)), al_sym("k"))) {
    return xa_trmp_pattern_vars(
      al_tail(pats),
      xa_tr_rev_onto(al_reverse(al_tail(al_tail(al_head(pats)))), acc)
    );
  } else {
    return xa_trmp_pattern_vars(al_tail(pats), acc);
  }
}

/// Linearity: no impl variable occurs twice across the target positions.
[[nodiscard]] AlVal xa_trmp_chk_linear(auto vs, auto seen, auto tdisp) {
  if (al_is_null(vs)) {
    return true;
  } else if (al_truthy(xa_sb_has_p(al_head(vs), seen))) {
    throw std::runtime_error(al_str(al_cat("Impl error: impl variable ", al_cat(al_head(vs), al_cat(" occurs twice in the target of trait ", tdisp)))));
  } else {
    return xa_trmp_chk_linear(al_tail(vs), xa_avl_put(al_head(vs), true, seen), tdisp);
  }
}

/// Every declared impl variable must occur in the target, which is what binds it at an instance.
[[nodiscard]] AlVal xa_trmp_chk_used(auto ivs, auto vs, auto tdisp) {
  if (al_is_null(ivs)) {
    return true;
  } else if (al_truthy(xa_str_in_list_p(al_head(ivs), vs))) {
    return xa_trmp_chk_used(al_tail(ivs), vs, tdisp);
  } else {
    throw std::runtime_error(al_str(al_cat("Impl error: impl variable ", al_cat(al_head(ivs), al_cat(" does not occur in the target of trait ", tdisp)))));
  }
}

/// Anchoring: a parameterized impl needs at least one concrete or constructor position.
[[nodiscard]] AlVal xa_trmp_chk_anchor(auto pats, auto tdisp) {
  if (al_is_null(pats)) {
    throw std::runtime_error(al_str(al_cat("Impl error: impl of ", al_cat(tdisp, " must anchor at least one position"))));
  } else if (al_eq(al_head(al_head(pats)), al_sym("v"))) {
    return xa_trmp_chk_anchor(al_tail(pats), tdisp);
  } else {
    return true;
  }
}

/// Mangled component of one pattern: a concrete type's component, a constructor's z-encoded head, or `zv`.
[[nodiscard]] AlVal xa_trmp_pattern_comp(auto p) {
  if (al_eq(al_head(p), al_sym("c"))) {
    return xa_tr_ty_comp(al_nth(int64_t{1}, p));
  } else if (al_eq(al_head(p), al_sym("k"))) {
    return xa_tr_zenc(al_nth(int64_t{1}, p));
  } else {
    return "zv";
  }
}

/// Component of a pattern tuple: per-position components joined by `__`.
[[nodiscard]] AlVal xa_trmp_patterns_comp(auto pats, auto acc) {
  if (al_is_null(pats)) {
    return acc;
  } else {
    return xa_trmp_patterns_comp(
      al_tail(pats),
      al_if(al_is_null(acc), [&]() { return xa_trmp_pattern_comp(al_head(pats)); }, [&]() { return al_cat(acc, al_cat("__", xa_trmp_pattern_comp(al_head(pats)))); })
    );
  }
}

/// Tests whether two target patterns unify: a variable unifies with anything, two concrete types iff equal, two
/// constructor patterns iff their heads (and arities) agree; a concrete named type never unifies with one.
[[nodiscard]] AlVal xa_trmp_pat_overlap_p(auto p, auto q) {
  if (al_eq(al_head(p), al_sym("v")) || al_eq(al_head(q), al_sym("v"))) {
    return true;
  } else if (al_eq(al_head(p), al_sym("c")) && al_eq(al_head(q), al_sym("c"))) {
    return al_equal(xa_tr_ty_key(al_nth(int64_t{1}, p)), xa_tr_ty_key(al_nth(int64_t{1}, q)));
  } else if (al_eq(al_head(p), al_sym("k")) && al_eq(al_head(q), al_sym("k"))) {
    return (al_equal(al_nth(int64_t{1}, p), al_nth(int64_t{1}, q)) &&
      al_equal(xa_list_len(p), xa_list_len(q)));
  } else {
    return nullptr;
  }
}

/// Tests whether two pattern tuples overlap position-wise (O(N)).
[[nodiscard]] AlVal xa_trmp_overlap_p(auto ps, auto qs) {
  if (al_is_null(ps) || al_is_null(qs)) {
    return true;
  } else if (al_truthy(xa_trmp_pat_overlap_p(al_head(ps), al_head(qs)))) {
    return xa_trmp_overlap_p(al_tail(ps), al_tail(qs));
  } else {
    return nullptr;
  }
}

/// Impl targets of one trait registered so far, `((patterns . tuple-display) ...)` (local and seeded).
[[nodiscard]] AlVal xa_trmp_ip_of(auto tlow, auto ctx) {
  const auto h = xa_avl_get(al_cat("ip:", tlow), ctx);
  if (al_is_null(h)) {
    return nullptr;
  } else {
    return al_tail(h);
  }
}

/// Local coherence: rejects an impl whose target tuple unifies with one already registered for the trait.
[[nodiscard]] AlVal xa_trmp_chk_overlap(auto pats, auto tydisp, auto tdisp, auto ips) {
  if (al_is_null(ips)) {
    return true;
  } else if (al_truthy(xa_trmp_overlap_p(pats, al_head(al_head(ips))))) {
    throw std::runtime_error(al_str(al_cat("Impl error: overlapping impls of trait ", al_cat(tdisp, al_cat(" for ", al_cat(al_tail(al_head(ips)), al_cat(" and ", tydisp)))))));
  } else {
    return xa_trmp_chk_overlap(pats, tydisp, tdisp, al_tail(ips));
  }
}

/// Registers one impl target for the overlap check.
[[nodiscard]] AlVal xa_trmp_note_ip(auto tlow, auto pats, auto tydisp, auto ctx) {
  return xa_avl_put(
    al_cat("ip:", tlow),
    al_cons(al_cons(pats, tydisp), xa_trmp_ip_of(tlow, ctx)),
    ctx
  );
}

/// Names of an impl's `((name trait ...) ...)` variable declarations.
[[nodiscard]] AlVal xa_trmp_cars(auto xs, auto acc) {
  if (al_is_null(al_is_pair(xs))) {
    return al_reverse(acc);
  } else {
    return xa_trmp_cars(al_tail(xs), al_cons(al_head(al_head(xs)), acc));
  }
}

/// Substitution an impl of a Wave-T15 trait instantiates the trait's signatures with: every trait parameter
/// bound to its target type, plus the `" ?norm"` entry through which `xa-trmp-subst-mode` normalizes the
/// projections the substitution exposes (this impl's own bindings first, then every registered impl).
[[nodiscard]] AlVal xa_trmp_impl_env(auto tps, auto targets, auto tlow, auto pats, auto binds, auto ctx) {
  return xa_avl_put(
    " ?norm",
    al_list(ctx, tlow, pats, binds),
    xa_trmp_zip_avl(tps, targets, nullptr)
  );
}

/// Validates and lowers one impl of a Wave-T15 trait, concrete `(impl (T A B) ...)` or parameterized
/// `(impl (a (b Show)) (T (pair a b) str) ...)`, returning `(lowered-defs . ctx)`.
[[nodiscard]] AlVal xa_trmp_lower_impl(auto f, auto ctx) {
  const auto pimpl = xa_trmp_pimpl_form_p(f);
  const auto hdr = xa_trmp_impl_hdr(f);
  [[maybe_unused]] const auto _sh = [&]() -> AlVal {
    if (al_truthy(xa_proper_list_p(f)) &&
      al_is_pair(hdr) &&
      al_truthy(xa_proper_list_p(hdr)) &&
      al_is_sym(al_head(hdr)) &&
      (!al_is_null(al_head(hdr))) &&
      al_is_pair(al_tail(hdr))) {
      return true;
    } else {
      throw std::runtime_error(al_str("Impl error: expected (impl (Trait T ...) (def method ((x T) ...) -> R body) ...)"));
    }
  }();
  const auto tdisp = al_str(al_head(hdr));
  const auto tlow = al_string_downcase(tdisp);
  const auto trec = xa_trmp_trec(tlow, ctx);
  [[maybe_unused]] const auto _tk = [&]() -> AlVal {
    if (al_is_null(trec)) {
      throw std::runtime_error(al_str(al_cat("Impl error: unknown trait ", tdisp)));
    } else {
      return true;
    }
  }();
  const auto targets = al_tail(hdr);
  [[maybe_unused]] const auto _ar = xa_trmp_chk_arity(tdisp, xa_trmp_trec_n(trec), xa_list_len(targets));
  const auto psplit = al_if(al_truthy(pimpl), [&]() { return xa_tref_pimpl_split(al_nth(int64_t{1}, f), tdisp, nullptr, nullptr, nullptr); }, [&]() { return nullptr; });
  const auto ivars0 = al_if(al_truthy(pimpl), [&]() { return xa_tr_pimpl_tps(al_head(psplit), tdisp, nullptr, nullptr); }, [&]() { return nullptr; });
  [[maybe_unused]] const auto _ct = xa_tr_chk_pimpl_tps(ivars0, tdisp, ctx);
  [[maybe_unused]] const auto _cs = xa_tref_chk_shorthand(ivars0, al_cat("impl of trait ", tdisp), ctx);
  const auto ivs = xa_trmp_cars(ivars0, nullptr);
  const auto tydisp = al_if(al_is_null(al_tail(targets)), [&]() { return xa_tr_ty_show(al_head(targets)); }, [&]() { return xa_trmp_tuple_show(targets); });
  const auto ie = xa_tref_impl_eff(
    f,
    trec,
    tdisp,
    tydisp,
    pimpl,
    al_nth(int64_t{1}, psplit),
    al_nth(int64_t{2}, psplit),
    ctx
  );
  const auto ivars = xa_tref_merge_ivars(ivars0, al_nth(int64_t{3}, ie), nullptr);
  const auto srecs = al_if(al_is_null(al_nth(int64_t{0}, ie)), [&]() { return al_nth(int64_t{2}, trec); }, [&]() { return xa_tref_sigma_recs(al_nth(int64_t{2}, trec), al_nth(int64_t{0}, ie), nullptr); });
  const auto pats = xa_trmp_parse_patterns(targets, ivs, tdisp, tydisp, ctx, nullptr);
  const auto pvs = xa_trmp_pattern_vars(pats, nullptr);
  [[maybe_unused]] const auto _ln = xa_trmp_chk_linear(pvs, nullptr, tdisp);
  [[maybe_unused]] const auto _us = xa_trmp_chk_used(ivs, pvs, tdisp);
  [[maybe_unused]] const auto _an = al_if(al_truthy(pimpl), [&]() { return xa_trmp_chk_anchor(pats, tdisp); }, [&]() { return true; });
  [[maybe_unused]] const auto _ov = xa_trmp_chk_overlap(pats, tydisp, tdisp, xa_trmp_ip_of(tlow, ctx));
  const auto sa = xa_trmp_split_assocs(
    al_if(al_truthy(pimpl), [&]() { return al_tail(al_tail(al_tail(f))); }, [&]() { return al_tail(al_tail(f)); }),
    nullptr,
    nullptr
  );
  const auto binds = xa_trat_parse_bindings(al_head(sa), trec, tdisp, tydisp, ivs, ctx, nullptr);
  const auto ds = xa_trat_expand_bare_ms(al_tail(sa), xa_trmp_trec_assocs(trec), nullptr, binds);
  const auto env = xa_trmp_impl_env(xa_trmp_trec_tps(trec), targets, tlow, pats, binds, ctx);
  const auto tycomp = al_if(al_truthy(pimpl), [&]() { return xa_trmp_patterns_comp(pats, nullptr); }, [&]() { return xa_trmp_tuple_comp(targets, nullptr); });
  const auto hps = [&]() -> AlVal {
    if (al_truthy(pimpl)) {
      return xa_tref_pimpl_hps(
        xa_tr_pimpl_hps(ivars0, nullptr),
        al_nth(int64_t{1}, psplit),
        al_nth(int64_t{2}, psplit)
      );
    } else {
      return nullptr;
    }
  }();
  const auto lr = xa_tr_lower_methods(
    ds,
    al_list(tdisp, nullptr, srecs),
    tlow,
    tdisp,
    tycomp,
    tydisp,
    env,
    hps,
    nullptr,
    nullptr,
    ctx
  );
  [[maybe_unused]] const auto _sdf = xa_trmp_chk_seeded_defaults(
    xa_nth_safe(int64_t{7}, trec),
    al_tail(lr),
    tdisp,
    tlow,
    ctx
  );
  const auto inh = xa_tr_inherit_methods(
    srecs,
    al_tail(lr),
    tlow,
    nullptr,
    tdisp,
    tycomp,
    tydisp,
    env,
    hps,
    ctx,
    nullptr
  );
  const auto info = al_list(tlow, tdisp, pats, targets, tydisp, ivars, binds, tycomp);
  return al_cons(xa_append_fast(al_head(lr), inh), xa_trmp_note_dc(
    inh,
    xa_trmp_cons_of(al_cons(tlow, targets), ivars, ctx),
    xa_tr_note_inherited(
      inh,
      xa_tr_name_mod(tlow),
      xa_tref_reg(
        tlow,
        trec,
        pimpl,
        xa_trmp_tuple_ident(targets),
        tycomp,
        ie,
        xa_trmp_reg_impl(info, trec, ctx)
      )
    )
  ));
}

/// Registers one lowered Wave-T15 impl: its target for the overlap check, its concrete tuple (`i:`, `im:`,
/// `ab:`) or parameterized record (`pp:`, and `p:` for a single-parameter trait so Wave-T11 dispatch finds it),
/// and a note for the supertrait check that runs once the whole top level is lowered.
[[nodiscard]] AlVal xa_trmp_reg_impl(auto info, auto trec, auto ctx) {
  const auto tlow = al_nth(int64_t{0}, info);
  const auto pats = al_nth(int64_t{2}, info);
  const auto targets = al_nth(int64_t{3}, info);
  const auto tydisp = al_nth(int64_t{4}, info);
  const auto ivars = al_nth(int64_t{5}, info);
  const auto ctx1 = xa_avl_put(
    " ?mpimpls",
    al_cons(info, xa_trmp_notes(ctx)),
    xa_trmp_note_ip(tlow, pats, tydisp, ctx)
  );
  if (al_is_null(ivars)) {
    const auto ident = xa_trmp_tuple_ident(targets);
    return xa_avl_put(
      al_cat("ab:", xa_tr_k2(tlow, ident)),
      al_nth(int64_t{6}, info),
      xa_tr_reg_impl_methods(
        al_nth(int64_t{2}, trec),
        tlow,
        ident,
        al_nth(int64_t{7}, info),
        xa_avl_put(al_cat("i:", xa_tr_k2(tlow, ident)), tydisp, ctx1)
      )
    );
  } else {
    return xa_trmp_reg_pimpl(info, ctx1);
  }
}

/// Registers a parameterized Wave-T15 impl under `pp:<trait>` as `(patterns ivars tydisp binds comp targets)`.
[[nodiscard]] AlVal xa_trmp_reg_pimpl(auto info, auto ctx) {
  const auto tlow = al_nth(int64_t{0}, info);
  const auto pats = al_nth(int64_t{2}, info);
  const auto rec = al_list(
    pats,
    al_nth(int64_t{5}, info),
    al_nth(int64_t{4}, info),
    al_nth(int64_t{6}, info),
    al_nth(int64_t{7}, info),
    al_nth(int64_t{3}, info)
  );
  const auto old = xa_avl_get(al_cat("pp:", tlow), ctx);
  const auto ctx1 = xa_avl_put(
    al_cat("pp:", tlow),
    al_cons(rec, al_if(al_is_null(old), [&]() { return nullptr; }, [&]() { return al_tail(old); })),
    ctx
  );
  const auto p0 = al_head(pats);
  if (al_is_null(al_tail(pats)) &&
    al_eq(al_head(p0), al_sym("k")) &&
    al_truthy(al_nth(int64_t{7}, info))) {
    return xa_avl_put(
      al_cat("p:", xa_tr_k2(tlow, al_nth(int64_t{1}, p0))),
      al_list(
        al_nth(int64_t{5}, info),
        al_tail(al_tail(p0)),
        al_head(al_nth(int64_t{3}, info)),
        al_nth(int64_t{4}, info),
        al_nth(int64_t{6}, info)
      ),
      ctx1
    );
  } else {
    return ctx1;
  }
}

/// Wave-T15 impls noted for the supertrait check.
[[nodiscard]] AlVal xa_trmp_notes(auto ctx) {
  const auto h = xa_avl_get(" ?mpimpls", ctx);
  if (al_is_null(h)) {
    return nullptr;
  } else {
    return al_tail(h);
  }
}

/// Records the in-scope constraints of each inherited default method (`dc:<helper>`), which Section 2.6 step 3
/// resolves its still-undetermined trait calls against.
[[nodiscard]] AlVal xa_trmp_note_dc(auto ds, auto cl, auto ctx) {
  if (al_is_null(ds)) {
    return ctx;
  } else {
    const auto nm = xa_tr_def_name(al_head(ds));
    return xa_trmp_note_dc(
      al_tail(ds),
      cl,
      al_if(al_is_null(nm), [&]() { return ctx; }, [&]() { return xa_avl_put(al_cat("dc:", nm), cl, ctx); })
    );
  }
}

/// Closed constraint set of an impl: its own trait application, the unary bounds of its variables, and the
/// supertrait closure of both, as `((trait-low . args) ...)`.
[[nodiscard]] AlVal xa_trmp_cons_of(auto self, auto ivars, auto ctx) {
  return xa_trmp_close_cons(al_cons(self, xa_trmp_unary_cons(ivars, nullptr)), ctx);
}

/// Constraints `(trait-low var)` of `((var Trait ...) ...)` bound declarations.
[[nodiscard]] AlVal xa_trmp_unary_cons(auto cps, auto acc) {
  if (al_is_null(cps)) {
    return al_reverse(acc);
  } else {
    return xa_trmp_unary_cons(
      al_tail(cps),
      xa_trmp_unary_cons_1(al_head(al_head(cps)), al_tail(al_head(cps)), acc)
    );
  }
}

/// Pushes `(trait-low var)` for each trait of one variable's bound list.
[[nodiscard]] AlVal xa_trmp_unary_cons_1(auto v, auto ts, auto acc) {
  if (al_is_null(ts)) {
    return acc;
  } else {
    return xa_trmp_unary_cons_1(
      v,
      al_tail(ts),
      al_cons(al_list(al_string_downcase(al_head(ts)), al_sym(v)), acc)
    );
  }
}

/// Supertrait closure of a constraint list through the index maps, each constraint kept once and the walk
/// bounded by `xa-tr-super-cap`.
[[nodiscard]] AlVal xa_trmp_close_cons(auto cs, auto ctx) {
  return xa_trmp_close_loop(cs, ctx, nullptr, nullptr, int64_t{0});
}

/// Work-list walk of `xa-trmp-close-cons`.
[[nodiscard]] AlVal xa_trmp_close_loop(auto work, auto ctx, auto seen, auto acc, auto n) {
  if (al_is_null(work) || (n > xa_tr_super_cap())) {
    return al_reverse(acc);
  } else if (al_truthy(xa_sb_has_p(xa_trmp_con_key(al_head(work)), seen))) {
    return xa_trmp_close_loop(al_tail(work), ctx, seen, acc, (n + int64_t{1}));
  } else {
    const auto c = al_head(work);
    const auto r = xa_trmp_trec(al_head(c), ctx);
    const auto more = al_if(al_is_null(r), [&]() { return nullptr; }, [&]() { return xa_trmp_super_insts(xa_trmp_trec_smaps(r), al_tail(c), nullptr); });
    return xa_trmp_close_loop(
      xa_append_fast(al_tail(work), more),
      ctx,
      xa_avl_put(xa_trmp_con_key(c), true, seen),
      al_cons(c, acc),
      (n + int64_t{1})
    );
  }
}

/// Key of one constraint: its trait and the structural keys of its arguments.
[[nodiscard]] AlVal xa_trmp_con_key(auto c) {
  return xa_tr_k2(al_head(c), al_format_sexp(xa_trmp_keys(al_tail(c), nullptr)));
}

/// The supertrait constraints one constraint's arguments induce through a trait's index maps.
[[nodiscard]] AlVal xa_trmp_super_insts(auto sm, auto args, auto acc) {
  if (al_is_null(sm)) {
    return al_reverse(acc);
  } else {
    return xa_trmp_super_insts(
      al_tail(sm),
      args,
      al_cons(al_cons(al_head(al_head(sm)), xa_trmp_pick(args, al_tail(al_head(sm)), nullptr)), acc)
    );
  }
}

/// Checks the supertrait obligations of every Wave-T15 impl the unit lowered, once the whole top level is lowered.
[[nodiscard]] AlVal xa_trmp_chk_supers(auto notes, auto ctx) {
  if (al_is_null(notes)) {
    return true;
  } else {
    const auto info = al_head(notes);
    const auto trec = xa_trmp_trec(al_nth(int64_t{0}, info), ctx);
    [[maybe_unused]] const auto _c = xa_trmp_chk_super_list(xa_trmp_trec_smaps(trec), info, ctx);
    [[maybe_unused]] const auto _b = xa_trmp_chk_assoc_bounds(xa_trmp_trec_assocs(trec), info, ctx);
    return xa_trmp_chk_supers(al_tail(notes), ctx);
  }
}

/// Section 3.3 item 5: the type an impl binds each associated type to implements every bound the trait declares
/// on it (a bare impl variable through the impl's own constraints), checked once every impl is registered.
[[nodiscard]] AlVal xa_trmp_chk_assoc_bounds(auto assocs, auto info, auto ctx) {
  if (al_is_null(al_is_pair(assocs))) {
    return true;
  } else {
    const auto a = al_head(assocs);
    const auto b = xa_trat_bind_of_base(al_head(a), al_nth(int64_t{6}, info));
    const auto bad = al_if(al_is_null(b), [&]() { return nullptr; }, [&]() { return xa_trmp_first_unmet(al_nth(int64_t{2}, a), b, al_nth(int64_t{5}, info), ctx); });
    if (al_is_null(bad)) {
      return xa_trmp_chk_assoc_bounds(al_tail(assocs), info, ctx);
    } else {
      throw std::runtime_error(al_str(al_cat("Impl error: associated type ", al_cat(al_nth(int64_t{1}, a), al_cat(" of impl of trait ", al_cat(al_nth(int64_t{1}, info), al_cat(" for ", al_cat(al_nth(int64_t{4}, info), al_cat(" is bound to ", al_cat(xa_tr_ty_show(b), al_cat(", which does not implement its bound ", xa_tr_trait_disp(bad, ctx))))))))))));
    }
  }
}

/// The first trait of `trs` the type `ty` is not known to implement under the impl constraints `cps`, or nil.
[[nodiscard]] AlVal xa_trmp_first_unmet(auto trs, auto ty, auto cps, auto ctx) {
  if (al_is_null(al_is_pair(trs))) {
    return nullptr;
  } else if (al_truthy(xa_trmp_entail_ty(al_list(al_head(trs)), ty, cps, ctx))) {
    return xa_trmp_first_unmet(al_tail(trs), ty, cps, ctx);
  } else {
    return al_head(trs);
  }
}

/// Supertrait obligation of one Wave-T15 impl: a concrete impl needs a real impl of the required tuple (element
/// constraints of a matching parameterized impl included); a parameterized impl needs an impl whose own element
/// constraints its bounds entail (Section 2.4, mirroring `xa-tr-psuper-ok-p`).
[[nodiscard]] AlVal xa_trmp_super_ok_p(auto slow, auto req, auto info, auto ctx) {
  if (al_is_null(al_nth(int64_t{5}, info))) {
    return xa_trmp_has_impl_p(slow, req, ctx, int64_t{0});
  } else if (al_truthy(xa_trmp_closed_tuple_p(req)) &&
    al_truthy(xa_sb_has_p(al_cat("i:", xa_tr_k2(slow, xa_trmp_tuple_ident(req))), ctx))) {
    return true;
  } else {
    const auto pm = xa_trmp_match_pimpl(req, xa_trmp_pp_of(slow, ctx));
    return al_and(
      pm,
      [&]() -> AlVal {
        return xa_trmp_entail_pcps(
          al_nth(int64_t{1}, al_head(pm)),
          al_tail(pm),
          al_nth(int64_t{5}, info),
          ctx
        );
      }
    );
  }
}

/// Tests that every element constraint `(var trait ...)` of a matched parameterized impl holds for the type its
/// variable is bound to, under the requiring impl's own constraints `cps`.
[[nodiscard]] AlVal xa_trmp_entail_pcps(auto scps, auto env, auto cps, auto ctx) {
  if (al_is_null(al_is_pair(scps))) {
    return true;
  } else if (al_truthy(xa_trmp_entail_ty(
    al_tail(al_head(scps)),
    al_tail(xa_avl_get(al_head(al_head(scps)), env)),
    cps,
    ctx
  ))) {
    return xa_trmp_entail_pcps(al_tail(scps), env, cps, ctx);
  } else {
    return nullptr;
  }
}

/// Tests that a type implements every trait of `need`: an impl variable through the bounds `cps` declares for it
/// (supertrait closure included), a closed type through a real impl; any other open type entails nothing.
[[nodiscard]] AlVal xa_trmp_entail_ty(auto need, auto ty, auto cps, auto ctx) {
  const auto nm = al_if((al_is_sym(ty) && (!al_is_null(ty))), [&]() { return al_string_downcase(al_str(ty)); }, [&]() { return nullptr; });
  if (al_is_null(ty)) {
    return nullptr;
  } else if (al_truthy(nm) && al_truthy(xa_tr_cp_assoc(nm, cps))) {
    return xa_tr_entail_one(need, ty, cps, ctx);
  } else if (al_truthy(xa_trmp_mentions_cps_p(ty, cps))) {
    return nullptr;
  } else {
    return xa_tr_has_traits_p(need, ty, ctx, int64_t{0});
  }
}

/// Tests whether a type mentions a variable some constraint entry of `cps` declares.
[[nodiscard]] AlVal xa_trmp_mentions_cps_p(auto ty, auto cps) {
  if (al_is_null(al_is_pair(cps))) {
    return nullptr;
  } else if (al_truthy(xa_trmp_ty_mentions_p(al_list(ty), al_head(al_head(cps))))) {
    return true;
  } else {
    return xa_trmp_mentions_cps_p(ty, al_tail(cps));
  }
}

/// Explicit-stack test of whether a symbol named `nm` (lowercase) occurs in a list of types.
[[nodiscard]] AlVal xa_trmp_ty_mentions_p(auto stk, auto nm) {
  if (al_is_null(stk)) {
    return nullptr;
  } else if (al_is_sym(al_head(stk))) {
    if (al_truthy(al_head(stk)) && al_equal(al_string_downcase(al_str(al_head(stk))), nm)) {
      return true;
    } else {
      return xa_trmp_ty_mentions_p(al_tail(stk), nm);
    }
  } else if (al_is_pair(al_head(stk))) {
    return xa_trmp_ty_mentions_p(
      al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))),
      nm
    );
  } else {
    return xa_trmp_ty_mentions_p(al_tail(stk), nm);
  }
}

/// Fails closed when one Wave-T15 impl's target tuple lacks an impl of one of its trait's direct supertraits.
[[nodiscard]] AlVal xa_trmp_chk_super_list(auto sm, auto info, auto ctx) {
  if (al_is_null(sm)) {
    return true;
  } else {
    const auto slow = al_head(al_head(sm));
    const auto req = xa_trmp_pick(al_nth(int64_t{3}, info), al_tail(al_head(sm)), nullptr);
    const auto srec = xa_trmp_trec(slow, ctx);
    const auto ok = [&]() -> AlVal {
      if (al_is_null(srec)) {
        return nullptr;
      } else if (al_truthy(xa_trmp_mp_trec_p(srec))) {
        return xa_trmp_super_ok_p(slow, req, info, ctx);
      } else if (al_is_null(al_nth(int64_t{5}, info))) {
        return xa_tr_has_any_impl_p(slow, al_head(req), ctx);
      } else {
        return xa_tr_psuper_ok_p(slow, al_head(req), al_nth(int64_t{5}, info), ctx);
      }
    }();
    if (al_truthy(ok)) {
      return xa_trmp_chk_super_list(al_tail(sm), info, ctx);
    } else {
      throw std::runtime_error(al_str(al_cat("Impl error: ", al_cat((al_is_null(al_tail(req)) ? "type " : "types "), al_cat(al_if(al_is_null(al_tail(req)), [&]() { return xa_tr_ty_show(al_head(req)); }, [&]() { return xa_trmp_tuple_show(req); }), al_cat(" must implement supertrait ", al_cat(xa_tr_trait_disp(slow, ctx), al_cat(" required by ", al_nth(int64_t{1}, info)))))))));
    }
  }
}

/// Parameterized impl records of a Wave-T15 trait, `((patterns ivars tydisp binds comp targets) ...)`.
[[nodiscard]] AlVal xa_trmp_pp_of(auto tlow, auto ctx) {
  const auto h = xa_avl_get(al_cat("pp:", tlow), ctx);
  if (al_is_null(h)) {
    return nullptr;
  } else {
    return al_tail(h);
  }
}

/// Tests whether every type of a tuple has a canonical identity (no unknown position).
[[nodiscard]] AlVal xa_trmp_closed_tuple_p(auto tys) {
  if (al_is_null(tys)) {
    return true;
  } else if (al_is_null(xa_tr_ty_ident(al_head(tys)))) {
    return nullptr;
  } else {
    return xa_trmp_closed_tuple_p(al_tail(tys));
  }
}

/// Matches a pattern tuple against a type tuple, returning the AVL binding of the impl variables or `'fail`.
[[nodiscard]] AlVal xa_trmp_pats_match(auto pats, auto tys, auto env) {
  if (al_is_null(pats) && al_is_null(tys)) {
    return env;
  } else if (al_is_null(pats) || al_is_null(al_is_pair(tys))) {
    return al_sym("fail");
  } else {
    const auto p = al_head(pats);
    const auto ty = al_head(tys);
    const auto env1 = [&]() -> AlVal {
      if (al_is_null(ty)) {
        return al_sym("fail");
      } else if (al_eq(al_head(p), al_sym("v"))) {
        return xa_avl_put(al_nth(int64_t{1}, p), ty, env);
      } else if (al_eq(al_head(p), al_sym("c"))) {
        if (al_equal(xa_tr_ty_key(al_nth(int64_t{1}, p)), xa_tr_ty_key(ty))) {
          return env;
        } else {
          return al_sym("fail");
        }
      } else if (al_is_pair(ty) &&
        al_truthy(xa_proper_list_p(ty)) &&
        al_equal(xa_tr_ty_head(ty), al_nth(int64_t{1}, p)) &&
        al_equal(xa_list_len(al_tail(ty)), xa_list_len(al_tail(al_tail(p))))) {
        return xa_trmp_zip_avl(al_tail(al_tail(p)), al_tail(ty), env);
      } else {
        return al_sym("fail");
      }
    }();
    if (al_eq(env1, al_sym("fail"))) {
      return al_sym("fail");
    } else {
      return xa_trmp_pats_match(al_tail(pats), al_tail(tys), env1);
    }
  }
}

/// The unique parameterized impl of a trait whose patterns match a tuple, as `(record . env)`, or nil.
[[nodiscard]] AlVal xa_trmp_match_pimpl(auto tys, auto pps) {
  if (al_is_null(pps)) {
    return nullptr;
  } else {
    const auto env = xa_trmp_pats_match(al_head(al_head(pps)), tys, nullptr);
    if (al_eq(env, al_sym("fail"))) {
      return xa_trmp_match_pimpl(tys, al_tail(pps));
    } else {
      return al_cons(al_head(pps), env);
    }
  }
}

/// Wildcard marker an expected type carries for a callee type variable it cannot fix (`" ?want"` hygiene).
[[nodiscard]] AlVal xa_trmp_wild() {
  return al_sym("__xat_w");
}

/// Expected type of the expression being rewritten, or nil.
[[nodiscard]] AlVal xa_trmp_want_get(auto tps) {
  const auto h = xa_avl_get(" ?want", tps);
  if (al_is_null(h)) {
    return nullptr;
  } else {
    return al_tail(h);
  }
}

/// The mode map with `w` as the expected type (unchanged when both are nil, so want-free code pays nothing).
[[nodiscard]] AlVal xa_trmp_want_put(auto tps, auto w) {
  if (al_is_null(w) && al_is_null(xa_trmp_want_get(tps))) {
    return tps;
  } else {
    return xa_avl_put(" ?want", w, tps);
  }
}

/// The mode map with the expected type cleared.
[[nodiscard]] AlVal xa_trmp_want_clear(auto tps) {
  return xa_trmp_want_put(tps, nullptr);
}

/// Replaces every callee type variable of `tpset` still free in an expected type by the wildcard, so a caller
/// variable can never be captured by a callee parameter of the same name.
[[nodiscard]] AlVal xa_trmp_want_hyg(auto ty, auto tpset) {
  if (al_is_null(ty)) {
    return ty;
  } else if (al_is_sym(ty)) {
    if (al_truthy(xa_sb_has_p(al_string_downcase(al_str(ty)), tpset))) {
      return xa_trmp_wild();
    } else {
      return ty;
    }
  } else if (al_is_pair(ty)) {
    return al_cons(xa_trmp_want_hyg1(al_head(ty), tpset), xa_trmp_want_hyg1(al_tail(ty), tpset));
  } else {
    return ty;
  }
}

/// Indirection keeping `xa-trmp-want-hyg` free of non-tail direct self-recursion.
[[nodiscard]] AlVal xa_trmp_want_hyg1(auto ty, auto tpset) {
  return xa_trmp_want_hyg(ty, tpset);
}

/// Tests whether an inferred or expected type is imprecise and binds nothing: unknown, `any`, the wildcard, or a
/// bare container name.
[[nodiscard]] AlVal xa_trmp_wild_p(auto ty) {
  return al_or(
    al_is_null(ty),
    [&]() -> AlVal {
      return al_or(
        al_eq(ty, int64_t{0}),
        [&]() -> AlVal {
          return al_and(
            al_is_sym(ty),
            [&]() -> AlVal {
              return xa_str_in(
                al_string_downcase(al_str(ty)),
                "any",
                "__xat_w",
                "map",
                "vec",
                "list",
                "pvec"
              );
            }
          );
        }
      );
    }
  );
}

/// Declared parameter types of a `((x T) ...)` / `(x ...)` binder list, nil for an untyped one.
[[nodiscard]] AlVal xa_trmp_ptys(auto ps, auto acc) {
  if (al_is_null(al_is_pair(ps))) {
    return al_reverse(acc);
  } else {
    return xa_trmp_ptys(
      al_tail(ps),
      al_cons(al_if((al_is_pair(al_head(ps)) && al_is_pair(al_tail(al_head(ps)))), [&]() { return al_nth(int64_t{1}, al_head(ps)); }, [&]() { return nullptr; }), acc)
    );
  }
}

/// Expected types of the arguments of a constructor under the expected type `w` of the whole call (Section 2.6
/// table): `cons` / `list` / `vec` / `values` / `map` / `?` and struct or ADT constructors; nil when none.
[[nodiscard]] AlVal xa_trmp_want_ctor(auto hn0, auto n, auto w0, auto ctx) {
  const auto hn = xa_bi_name(hn0);
  const auto w = xa_trmp_unopt(w0);
  const auto wh = al_if((al_is_pair(w) && al_is_sym(al_head(w))), [&]() { return al_string_downcase(al_str(al_head(w))); }, [&]() { return nullptr; });
  const auto wa = al_if(al_is_pair(w), [&]() { return al_tail(w); }, [&]() { return nullptr; });
  if (al_is_null(w)) {
    return nullptr;
  } else if (al_equal(hn, "cons")) {
    if (al_equal(wh, "pair")) {
      return al_list(al_nth(int64_t{0}, wa), xa_nth_safe(int64_t{1}, wa));
    } else if (al_equal(wh, "list")) {
      return al_list(al_head(wa), w);
    } else {
      return nullptr;
    }
  } else if (al_truthy(xa_str_in(hn, "list", "vec"))) {
    if (al_truthy(xa_str_in(wh, "list", "vec", "pvec"))) {
      return xa_trmp_repeat(al_head(wa), n, nullptr);
    } else if (al_equal(wh, "tuple")) {
      return wa;
    } else {
      return nullptr;
    }
  } else if (al_equal(hn, "values")) {
    if (al_equal(wh, "values")) {
      return wa;
    } else {
      return nullptr;
    }
  } else if (al_equal(hn, "map")) {
    if (al_equal(wh, "map")) {
      return xa_trmp_map_wants(xa_nth_safe(int64_t{1}, wa), n, int64_t{0}, nullptr);
    } else {
      return nullptr;
    }
  } else if (al_equal(hn, "map-put")) {
    if (al_equal(wh, "map")) {
      return al_list(w, nullptr, xa_nth_safe(int64_t{1}, wa));
    } else {
      return nullptr;
    }
  } else {
    return xa_trmp_want_fields(hn0, w, ctx);
  }
}

/// `n` copies of one expected type.
[[nodiscard]] AlVal xa_trmp_repeat(auto x, auto n, auto acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    return xa_trmp_repeat(x, (n - int64_t{1}), al_cons(x, acc));
  }
}

/// Expected types of a `(map k v ...)` literal's arguments: nothing for each key, `v` for each value.
[[nodiscard]] AlVal xa_trmp_map_wants(auto v, auto n, auto i, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    return xa_trmp_map_wants(
      v,
      n,
      (i + int64_t{1}),
      al_cons(al_if(al_equal((i - (int64_t{2} * al_div(i, int64_t{2}))), int64_t{1}), [&]() { return v; }, [&]() { return nullptr; }), acc)
    );
  }
}

/// Expected types of the arguments of a struct constructor `make-T` or ADT variant: the declared field types,
/// with the owner's type parameters bound from the expected type and any other left as the wildcard.
[[nodiscard]] AlVal xa_trmp_want_fields(auto hn, auto w, auto ctx) {
  const auto h = al_or(
    xa_avl_get(al_cat("mkf:", hn), ctx),
    [&]() -> AlVal {
      return xa_avl_get(al_cat("vf:", hn), ctx);
    }
  );
  if (al_is_null(h) || al_is_null(xa_trmp_want_owner_p(al_head(al_tail(h)), w))) {
    return nullptr;
  } else {
    const auto tvs = al_head(al_tail(al_tail(h)));
    const auto env = xa_trmp_zip_avl(
      tvs,
      al_if(al_is_pair(w), [&]() { return al_tail(w); }, [&]() { return nullptr; }),
      nullptr
    );
    return xa_trmp_want_hyg_list(
      al_tail(al_tail(al_tail(h))),
      env,
      xa_str_list_to_avl(tvs, nullptr),
      nullptr
    );
  }
}

/// Tests whether an expected type names the type a constructor builds (its head or bare name), so an unrelated
/// expected type (a union, another struct) never lends the constructor its arguments.
[[nodiscard]] AlVal xa_trmp_want_owner_p(auto owner, auto w) {
  const auto wh = [&]() -> AlVal {
    if (al_is_sym(w) && (!al_is_null(w))) {
      return w;
    } else if (al_is_pair(w) && al_is_sym(al_head(w)) && (!al_is_null(al_head(w)))) {
      return al_head(w);
    } else {
      return nullptr;
    }
  }();
  return al_and(wh, [&]() -> AlVal { return al_equal(al_string_downcase(al_str(wh)), owner); });
}

/// The payload type of an optional `(? T)` expected type; any other type unchanged.
[[nodiscard]] AlVal xa_trmp_unopt(auto w) {
  if (al_is_pair(w) &&
    al_is_sym(al_head(w)) &&
    al_equal(al_str(al_head(w)), "?") &&
    al_is_pair(al_tail(w))) {
    return al_nth(int64_t{1}, w);
  } else {
    return w;
  }
}

/// Instantiates and sanitizes each declared field type of `xa-trmp-want-fields`.
[[nodiscard]] AlVal xa_trmp_want_hyg_list(auto tys, auto env, auto tpset, auto acc) {
  if (al_is_null(al_is_pair(tys))) {
    return al_reverse(acc);
  } else {
    return xa_trmp_want_hyg_list(
      al_tail(tys),
      env,
      tpset,
      al_cons(xa_trmp_want_hyg(xa_tr_subst_env(al_head(tys), env), tpset), acc)
    );
  }
}

/// Records the ordered field types of a struct constructor or ADT variant (`mkf:` / `vf:`) for constructor wants.
[[nodiscard]] AlVal xa_trmp_note_fields(auto key, auto owner, auto tvs, auto fields, auto ctx) {
  return xa_avl_put(
    key,
    al_cons(owner, al_cons(tvs, xa_trmp_field_tys(
      fields,
      tvs,
      al_equal(al_sub(key, int64_t{0}, int64_t{3}), "vf:"),
      ctx,
      nullptr
    ))),
    ctx
  );
}

/// Declared types of `(f T)` field entries, after alias expansion; nil for an untyped field. An ADT variant (`adt`)
/// may also list positional types.
[[nodiscard]] AlVal xa_trmp_field_tys(auto fs, auto tvs, auto adt, auto ctx, auto acc) {
  if (al_is_null(al_is_pair(fs))) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(fs);
    return xa_trmp_field_tys(
      al_tail(fs),
      tvs,
      adt,
      ctx,
      al_cons([&]() -> AlVal {
        if (al_is_pair(f) &&
          al_is_pair(al_tail(f)) &&
          (al_is_null(adt) || al_is_null(xa_trmp_field_ty_head_p(al_head(f), ctx)))) {
          return xa_tr_exp_ty(xa_nt_strip_marker(al_nth(int64_t{1}, f)), tvs, ctx);
        } else if (al_is_pair(f) && al_is_pair(al_tail(f))) {
          return xa_tr_exp_ty(f, tvs, ctx);
        } else if (al_truthy(adt) &&
          al_is_sym(f) &&
          (!al_is_null(f)) &&
          (al_truthy(xa_prim_type_name_p(al_string_downcase(al_str(f)))) ||
            al_truthy(xa_str_in_list_p(al_string_downcase(al_str(f)), tvs)) ||
            al_truthy(xa_sb_has_p(al_cat("ty:", al_string_downcase(al_str(f))), ctx)))) {
          return xa_tr_exp_ty(f, tvs, ctx);
        } else {
          return nullptr;
        }
      }(), acc)
    );
  }
}

/// Tests whether the head of a field entry names a type constructor, so `(list i64)` is a positional ADT field type
/// rather than a field named `list`.
[[nodiscard]] AlVal xa_trmp_field_ty_head_p(auto h, auto ctx) {
  return al_and(
    al_is_sym(h),
    [&]() -> AlVal {
      return al_and(
        (!al_is_null(h)),
        [&]() -> AlVal {
          return al_or(
            xa_builtin_type_ctor_p(al_string_downcase(al_str(h))),
            [&]() -> AlVal {
              return xa_sb_has_p(al_cat("ty:", al_string_downcase(al_str(h))), ctx);
            }
          );
        }
      );
    }
  );
}

/// Rewrites call arguments left to right, giving argument `i` the expected type of declared type `i` instantiated
/// with the bindings the earlier arguments gave the callee's type variables `tpset` (best effort, never failing);
/// returns `(arguments types state)` like `xa-tr-rw-args`.
[[nodiscard]] AlVal xa_trmp_rw_args_w(auto xs, auto dts, auto tpset, auto ienv, auto env, auto tps, auto ctx, auto st, auto acc, auto tacc) {
  if (al_is_null(al_is_pair(xs))) {
    return al_list(al_reverse(acc), al_reverse(tacc), st);
  } else {
    const auto dt = al_if(al_is_pair(dts), [&]() { return al_head(dts); }, [&]() { return nullptr; });
    const auto w = al_if(al_is_null(dt), [&]() { return nullptr; }, [&]() { return xa_tr_subst_env(xa_trmp_want_hyg_unbound(dt, tpset, ienv), ienv); });
    const auto r = xa_tr_rw_expr(al_head(xs), env, xa_trmp_want_put(tps, w), ctx, st);
    const auto ienv1 = al_if((al_is_null(dt) || al_is_null(tpset)), [&]() { return ienv; }, [&]() { return xa_tr_unify(dt, al_nth(int64_t{1}, r), tpset, ienv); });
    return xa_trmp_rw_args_w(
      al_tail(xs),
      al_if(al_is_pair(dts), [&]() { return al_tail(dts); }, [&]() { return nullptr; }),
      tpset,
      ienv1,
      env,
      tps,
      ctx,
      al_nth(int64_t{2}, r),
      al_cons(al_nth(int64_t{0}, r), acc),
      al_cons(al_nth(int64_t{1}, r), tacc)
    );
  }
}

/// Replaces each callee type variable of `tpset` that `ienv` does not bind yet by the wildcard, before the
/// bound ones are substituted, so a caller variable sharing a callee parameter's name is never wildcarded.
[[nodiscard]] AlVal xa_trmp_want_hyg_unbound(auto ty, auto tpset, auto ienv) {
  if (al_is_null(ty)) {
    return ty;
  } else if (al_is_sym(ty)) {
    const auto nm = al_string_downcase(al_str(ty));
    if (al_truthy(xa_sb_has_p(nm, tpset)) && al_is_null(xa_avl_get(nm, ienv))) {
      return xa_trmp_wild();
    } else {
      return ty;
    }
  } else if (al_is_pair(ty)) {
    return al_cons(xa_trmp_want_hyg_unbound1(al_head(ty), tpset, ienv), xa_trmp_want_hyg_unbound1(al_tail(ty), tpset, ienv));
  } else {
    return ty;
  }
}

/// Indirection keeping `xa-trmp-want-hyg-unbound` free of non-tail direct self-recursion.
[[nodiscard]] AlVal xa_trmp_want_hyg_unbound1(auto ty, auto tpset, auto ienv) {
  return xa_trmp_want_hyg_unbound(ty, tpset, ienv);
}

/// Rewrites the arguments of one call with the expected types its callee gives them: an ordinary or plain generic
/// function's declared parameters, a trait method's parameters over the trait's type parameters, a constrained
/// generic's parameters, or a constructor's components under the call's own expected type.
[[nodiscard]] AlVal xa_trmp_rw_call_args(auto hn, auto xs, auto env, auto tps, auto ctx, auto st) {
  const auto tc = xa_trmp_want_clear(tps);
  const auto w = xa_trmp_want_get(tps);
  const auto fh = al_if(al_truthy(xa_tr_env_has_p(hn, env)), [&]() { return nullptr; }, [&]() { return xa_avl_get(al_cat("f:", hn), ctx); });
  const auto mh = al_if((al_truthy(fh) || al_truthy(xa_tr_env_has_p(hn, env))), [&]() { return nullptr; }, [&]() { return xa_avl_get(al_cat("m:", hn), ctx); });
  const auto gh = al_if((al_truthy(fh) || al_truthy(mh) || al_truthy(xa_tr_env_has_p(hn, env))), [&]() { return nullptr; }, [&]() { return xa_avl_get(al_cat("g:", hn), ctx); });
  if (al_truthy(xa_tr_env_has_p(hn, env))) {
    return xa_tr_rw_args(xs, env, tc, ctx, st, nullptr, nullptr);
  } else if (al_truthy(xa_sb_has_p(al_cat("mkf:", hn), ctx)) ||
    al_truthy(xa_sb_has_p(al_cat("vf:", hn), ctx))) {
    return xa_trmp_rw_args_w(
      xs,
      xa_trmp_want_fields(hn, xa_trmp_unopt(w), ctx),
      nullptr,
      nullptr,
      env,
      tc,
      ctx,
      st,
      nullptr,
      nullptr
    );
  } else if (al_truthy(fh)) {
    return xa_trmp_rw_args_w(
      xs,
      xa_trmp_ptys(al_nth(int64_t{0}, al_tail(fh)), nullptr),
      al_nth(int64_t{2}, al_tail(fh)),
      nullptr,
      env,
      tc,
      ctx,
      st,
      nullptr,
      nullptr
    );
  } else if (al_truthy(mh)) {
    const auto trec = xa_trmp_trec(al_tail(mh), ctx);
    const auto mrec = xa_tr_find_method(al_nth(int64_t{2}, trec), hn);
    return xa_trmp_rw_args_w(
      xs,
      xa_trmp_pair_tys(al_nth(int64_t{2}, mrec), nullptr),
      xa_str_list_to_avl(xa_trmp_trec_tps(trec), nullptr),
      nullptr,
      env,
      tc,
      ctx,
      st,
      nullptr,
      nullptr
    );
  } else if (al_truthy(gh)) {
    return xa_trmp_rw_args_w(
      xs,
      xa_trmp_ptys(al_nth(int64_t{2}, al_tail(gh)), nullptr),
      al_nth(int64_t{9}, al_tail(gh)),
      nullptr,
      env,
      tc,
      ctx,
      st,
      nullptr,
      nullptr
    );
  } else {
    return xa_trmp_rw_args_w(
      xs,
      xa_trmp_want_ctor(hn, xa_list_len(xs), w, ctx),
      nullptr,
      nullptr,
      env,
      tc,
      ctx,
      st,
      nullptr,
      nullptr
    );
  }
}

/// Declared types of a trait method's `(name . type)` parameter pairs.
[[nodiscard]] AlVal xa_trmp_pair_tys(auto ps, auto acc) {
  if (al_is_null(al_is_pair(ps))) {
    return al_reverse(acc);
  } else {
    return xa_trmp_pair_tys(al_tail(ps), al_cons(al_tail(al_head(ps)), acc));
  }
}

/// Matches a declared type over the parameter set `tpset` against an inferred type. Unlike `xa-tr-unify` it fails
/// (returning `'fail`) on a constructor mismatch, an arity mismatch or a second binding of one parameter to a
/// different type key; imprecise inferred types are wildcards, and projections are skipped (matched last by the
/// caller once their arguments are bound). Returns the extended AVL environment.
[[nodiscard]] AlVal xa_trmp_match(auto pat, auto ty, auto tpset, auto env, auto ctx) {
  return xa_trmp_match_loop(al_list(al_cons(pat, ty)), tpset, env, ctx);
}

/// Explicit-stack loop of `xa-trmp-match` over `(pattern . type)` pairs.
[[nodiscard]] AlVal xa_trmp_match_loop(auto stk, auto tpset, auto env, auto ctx) {
  if (al_is_null(stk)) {
    return env;
  } else {
    const auto pat = al_head(al_head(stk));
    const auto ty = al_tail(al_head(stk));
    const auto rem = al_tail(stk);
    if (al_is_null(pat) || al_truthy(xa_trmp_wild_p(ty))) {
      return xa_trmp_match_loop(rem, tpset, env, ctx);
    } else if (al_is_int(pat) && al_equal(pat, ty)) {
      return xa_trmp_match_loop(rem, tpset, env, ctx);
    } else if (al_is_pair(pat) && al_truthy(xa_trat_proj_p(pat, ctx))) {
      return xa_trmp_match_loop(rem, tpset, env, ctx);
    } else if (al_truthy(xa_tref_effarg_p(pat))) {
      return xa_trmp_match_loop(rem, tpset, env, ctx);
    } else if (al_is_sym(pat)) {
      return xa_trmp_match_sym(pat, ty, rem, tpset, env, ctx);
    } else if (al_truthy(xa_tr_struct_ref_p(pat))) {
      return xa_trmp_match_loop(al_cons(al_cons(al_nth(int64_t{1}, pat), ty), rem), tpset, env, ctx);
    } else if (al_truthy(xa_rec_type_p(pat)) && al_truthy(xa_rec_type_p(ty))) {
      const auto prs = xa_trmp_rec_pairs(pat, ty, true);
      if (al_eq(prs, al_sym("fail"))) {
        return al_sym("fail");
      } else {
        return xa_trmp_match_loop(xa_tr_rev_onto(prs, rem), tpset, env, ctx);
      }
    } else if (al_is_pair(pat) &&
      al_is_pair(ty) &&
      al_truthy(xa_proper_list_p(pat)) &&
      al_truthy(xa_proper_list_p(ty)) &&
      al_equal(xa_tr_ty_head(pat), xa_tr_ty_head(ty)) &&
      al_equal(xa_list_len(pat), xa_list_len(ty))) {
      return xa_trmp_match_loop(xa_trmp_zip_pairs(al_tail(pat), al_tail(ty), rem), tpset, env, ctx);
    } else {
      return al_sym("fail");
    }
  }
}

/// One symbol position of the checked matcher: binds or checks a parameter, or compares a concrete name.
[[nodiscard]] AlVal xa_trmp_match_sym(auto pat, auto ty, auto rem, auto tpset, auto env, auto ctx) {
  const auto s = al_string_downcase(al_str(pat));
  const auto h = al_if(al_truthy(xa_sb_has_p(s, tpset)), [&]() { return xa_avl_get(s, env); }, [&]() { return nullptr; });
  if (al_truthy(xa_sb_has_p(s, tpset)) && al_is_null(h)) {
    return xa_trmp_match_loop(rem, tpset, xa_avl_put(s, ty, env), ctx);
  } else if (al_truthy(xa_sb_has_p(s, tpset))) {
    if (al_truthy(xa_trmp_wild_p(al_tail(h))) ||
      al_equal(xa_tr_ty_key(al_tail(h)), xa_tr_ty_key(ty))) {
      return xa_trmp_match_loop(
        rem,
        tpset,
        al_if(al_truthy(xa_trmp_wild_p(al_tail(h))), [&]() { return xa_avl_put(s, ty, env); }, [&]() { return env; }),
        ctx
      );
    } else {
      return al_sym("fail");
    }
  } else if (al_equal(s, xa_tr_ty_key(ty))) {
    return xa_trmp_match_loop(rem, tpset, env, ctx);
  } else if (al_equal(s, "any")) {
    return xa_trmp_match_loop(rem, tpset, env, ctx);
  } else {
    return al_sym("fail");
  }
}

/// Pushes the position-wise `(pattern . type)` pairs of two argument lists onto the stack.
[[nodiscard]] AlVal xa_trmp_zip_pairs(auto ps, auto ts, auto rem) {
  if (al_is_null(al_is_pair(ps)) || al_is_null(al_is_pair(ts))) {
    return rem;
  } else {
    return xa_trmp_zip_pairs(
      al_tail(ps),
      al_tail(ts),
      al_cons(al_cons(al_head(ps), al_head(ts)), rem)
    );
  }
}

/// Structural records are order-insensitive: the `(pattern-field-type . field-type)` pairs of two record types
/// aligned by key label. With `strict` (the checked matcher) it is `'fail` on a different head, a required pattern
/// field the type lacks, or a closed pattern the type has extra fields for; otherwise only shared labels pair.
[[nodiscard]] AlVal xa_trmp_rec_pairs(auto pat, auto ty, auto strict) {
  const auto pp = xa_rec_parse(pat);
  const auto tfs = xa_rec_p_fields(xa_rec_parse(ty));
  const auto r = xa_trmp_rec_pairs_loop(xa_rec_p_fields(pp), tfs, strict, int64_t{0}, nullptr);
  if (al_is_null(strict)) {
    return al_tail(r);
  } else if (al_eq(al_head(r), al_sym("fail")) ||
    al_is_null(al_equal(xa_rec_head_name(pat), xa_rec_head_name(ty)))) {
    return al_sym("fail");
  } else if (al_is_null(xa_rec_p_open(pp)) && (al_head(r) < xa_list_len(tfs))) {
    return al_sym("fail");
  } else {
    return al_tail(r);
  }
}

/// Walk of `xa-trmp-rec-pairs` over the pattern's fields, returning `(matched-count . pairs)` or `('fail . nil)`.
[[nodiscard]] AlVal xa_trmp_rec_pairs_loop(auto pfs, auto tfs, auto strict, auto n, auto acc) {
  if (al_is_null(pfs)) {
    return al_cons(n, al_reverse(acc));
  } else {
    const auto f = xa_rec_field_of(tfs, al_head(al_head(pfs)));
    if (!al_is_null(f)) {
      return xa_trmp_rec_pairs_loop(
        al_tail(pfs),
        tfs,
        strict,
        (n + int64_t{1}),
        al_cons(al_cons(al_nth(int64_t{2}, al_head(pfs)), al_nth(int64_t{2}, f)), acc)
      );
    } else if (al_truthy(strict) && al_truthy(al_nth(int64_t{1}, al_head(pfs)))) {
      return al_cons(al_sym("fail"), nullptr);
    } else {
      return xa_trmp_rec_pairs_loop(al_tail(pfs), tfs, strict, n, acc);
    }
  }
}

/// Matches every argument of a call against its declared parameter type, failing at the first contradiction with
/// the Section 2.9 argument diagnostic; projection-typed parameters are checked afterwards.
[[nodiscard]] AlVal xa_trmp_match_args(auto ps, auto tys, auto tpset, auto env, auto mdisp, auto i, auto ctx) {
  if (al_is_null(al_is_pair(ps)) || al_is_null(al_is_pair(tys))) {
    return env;
  } else {
    const auto env1 = xa_trmp_match(al_tail(al_head(ps)), al_head(tys), tpset, env, ctx);
    if (al_eq(env1, al_sym("fail"))) {
      throw std::runtime_error(al_str(al_cat("Type error: argument ", al_cat(al_str((i + int64_t{1})), al_cat(" of trait method ", al_cat(mdisp, al_cat(" expects ", al_cat(xa_tr_ty_show(xa_tr_subst_env(al_tail(al_head(ps)), env)), al_cat(" but got ", xa_tr_ty_show(al_head(tys)))))))))));
    } else {
      return xa_trmp_match_args(al_tail(ps), al_tail(tys), tpset, env1, mdisp, (i + int64_t{1}), ctx);
    }
  }
}

/// Step 2: binds still-unbound parameters from the expected type against the declared return type; a mismatch
/// binds nothing (the typechecker reports it).
[[nodiscard]] AlVal xa_trmp_match_want(auto ret, auto want, auto tpset, auto env, auto ctx) {
  if (al_is_null(want) || al_is_null(ret)) {
    return env;
  } else {
    const auto w = al_if((al_truthy(xa_trmp_opt_ty_p(want)) && al_is_null(xa_trmp_opt_ty_p(ret))), [&]() { return al_nth(int64_t{1}, want); }, [&]() { return want; });
    const auto env1 = xa_trmp_match(ret, w, tpset, env, ctx);
    if (al_eq(env1, al_sym("fail"))) {
      return env;
    } else {
      return env1;
    }
  }
}

/// Tests whether a type is a `(? T)` nullable type: its value position expects `T` (Section 2.6 table).
[[nodiscard]] AlVal xa_trmp_opt_ty_p(auto ty) {
  return (al_is_pair(ty) &&
    al_is_sym(al_head(ty)) &&
    al_equal(al_str(al_head(ty)), "?") &&
    al_is_pair(al_tail(ty)));
}

/// Names of the parameters of `tps` that `env` leaves unbound or bound only to a wildcard, in order.
[[nodiscard]] AlVal xa_trmp_unbound(auto tps, auto env, auto acc) {
  if (al_is_null(tps)) {
    return al_reverse(acc);
  } else if (al_truthy([&]() -> AlVal {
    const auto h = xa_avl_get(al_head(tps), env);
    return al_or(al_is_null(h), [&]() -> AlVal { return xa_trmp_wild_p(al_tail(h)); });
  }())) {
    return xa_trmp_unbound(al_tail(tps), env, al_cons(al_head(tps), acc));
  } else {
    return xa_trmp_unbound(al_tail(tps), env, acc);
  }
}

/// Step 3: the unique in-scope constraint (`" ?cons"`) of trait `tlow` whose already-known positions match the
/// call binds the remaining parameters; zero or several matches leave them unbound.
[[nodiscard]] AlVal xa_trmp_scope_resolve(auto tlow, auto ttps, auto env, auto tps) {
  const auto h = xa_avl_get(" ?cons", tps);
  if (al_is_null(h) || al_is_null(xa_trmp_unbound(ttps, env, nullptr))) {
    return env;
  } else {
    const auto hits = xa_trmp_scope_hits(tlow, ttps, env, al_tail(h), nullptr);
    if (al_is_pair(hits) && al_is_null(al_tail(hits))) {
      return xa_trmp_zip_avl(ttps, al_tail(al_head(hits)), env);
    } else {
      return env;
    }
  }
}

/// Constraints of trait `tlow` whose arguments agree with every bound parameter (distinct by key).
[[nodiscard]] AlVal xa_trmp_scope_hits(auto tlow, auto ttps, auto env, auto cs, auto acc) {
  if (al_is_null(cs)) {
    return acc;
  } else if (al_equal(al_head(al_head(cs)), tlow) &&
    al_truthy(xa_trmp_agree_p(ttps, al_tail(al_head(cs)), env)) &&
    al_is_null(xa_trmp_con_in_p(al_head(cs), acc))) {
    return xa_trmp_scope_hits(tlow, ttps, env, al_tail(cs), al_cons(al_head(cs), acc));
  } else {
    return xa_trmp_scope_hits(tlow, ttps, env, al_tail(cs), acc);
  }
}

/// Tests whether a constraint (by key) is in a list.
[[nodiscard]] AlVal xa_trmp_con_in_p(auto c, auto cs) {
  if (al_is_null(cs)) {
    return nullptr;
  } else if (al_equal(xa_trmp_con_key(c), xa_trmp_con_key(al_head(cs)))) {
    return true;
  } else {
    return xa_trmp_con_in_p(c, al_tail(cs));
  }
}

/// Tests whether every parameter `env` binds agrees with the constraint argument in its position.
[[nodiscard]] AlVal xa_trmp_agree_p(auto ttps, auto args, auto env) {
  if (al_is_null(ttps)) {
    return true;
  } else if (al_is_null(al_is_pair(args))) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto h = xa_avl_get(al_head(ttps), env);
    return al_or(
      al_is_null(h),
      [&]() -> AlVal {
        return al_or(
          xa_trmp_wild_p(al_tail(h)),
          [&]() -> AlVal {
            return al_equal(xa_tr_ty_key(al_tail(h)), xa_tr_ty_key(al_head(args)));
          }
        );
      }
    );
  }())) {
    return xa_trmp_agree_p(al_tail(ttps), al_tail(args), env);
  } else {
    return nullptr;
  }
}

/// Step 4: the bound tuple of the trait's parameters, or the determinacy diagnostic for the first unbound one.
[[nodiscard]] AlVal xa_trmp_tuple_of(auto ttps, auto env, auto tdisp, auto mdisp) {
  const auto ub = xa_trmp_unbound(ttps, env, nullptr);
  if (al_is_pair(ub)) {
    throw std::runtime_error(al_str(al_cat("Type error: cannot determine type parameter ", al_cat(al_head(ub), al_cat(" of trait ", al_cat(tdisp, al_cat(" at call to ", al_cat(mdisp, "; annotate the expected result type"))))))));
  } else {
    return xa_trmp_env_vals(ttps, env, nullptr);
  }
}

/// Values `env` binds for each name, in order.
[[nodiscard]] AlVal xa_trmp_env_vals(auto ns, auto env, auto acc) {
  if (al_is_null(ns)) {
    return al_reverse(acc);
  } else {
    return xa_trmp_env_vals(al_tail(ns), env, al_cons(al_tail(xa_avl_get(al_head(ns), env)), acc));
  }
}

/// Name of the definition being rewritten (diagnostics), from the mode map.
[[nodiscard]] AlVal xa_trmp_cur_fn(auto tps) {
  const auto h = xa_avl_get(" ?fn", tps);
  if (al_is_null(h)) {
    return "this definition";
  } else {
    return al_tail(h);
  }
}

/// Tests whether a type tuple mentions a type variable of the definition being rewritten.
[[nodiscard]] AlVal xa_trmp_tuple_open_p(auto tys, auto tps) {
  if (al_is_null(tys)) {
    return nullptr;
  } else if (al_truthy(xa_tr_ty_open_p(al_head(tys), tps))) {
    return true;
  } else {
    return xa_trmp_tuple_open_p(al_tail(tys), tps);
  }
}

/// Display of a constraint `(Trait T ...)`.
[[nodiscard]] AlVal xa_trmp_con_show(auto tdisp, auto tys) {
  return al_format_sexp(al_cons(al_sym(tdisp), tys));
}

/// Entailment of an open constraint inside a template: an in-scope constraint with the same key, or a
/// parameterized impl whose patterns match it and whose element constraints are themselves entailed.
[[nodiscard]] AlVal xa_trmp_chk_entailed(auto tlow, auto tdisp, auto tys, auto tps, auto ctx) {
  if (al_truthy(xa_trmp_entailed_p(tlow, tys, tps, ctx, int64_t{0}))) {
    return true;
  } else {
    throw std::runtime_error(al_str(al_cat("Type error: constraint ", al_cat(xa_trmp_con_show(tdisp, tys), al_cat(" is not entailed in ", xa_trmp_cur_fn(tps))))));
  }
}

/// Tests whether a constraint `(tlow tys ...)` holds inside a template: in scope, closed and implemented, or
/// matched by a parameterized impl of a Wave-T15 trait whose element constraints hold in turn (bounded depth).
[[nodiscard]] AlVal xa_trmp_entailed_p(auto tlow, auto tys, auto tps, auto ctx, auto d) {
  const auto h = xa_avl_get(" ?cons", tps);
  const auto trec = xa_trmp_trec(tlow, ctx);
  if (d > xa_tr_depth_cap()) {
    return nullptr;
  } else if (al_truthy(h) && al_truthy(xa_trmp_con_in_p(al_cons(tlow, tys), al_tail(h)))) {
    return true;
  } else if (al_is_null(xa_trmp_tuple_open_p(tys, tps))) {
    return xa_trmp_has_impl_p(tlow, tys, ctx, int64_t{0});
  } else if (al_is_null(trec) || al_is_null(xa_trmp_mp_trec_p(trec))) {
    return xa_trmp_entail_unary(tlow, al_head(tys), tps, ctx, (d + int64_t{1}));
  } else {
    const auto pm = xa_trmp_match_pimpl(tys, xa_trmp_pp_of(tlow, ctx));
    return al_and(
      pm,
      [&]() -> AlVal {
        return xa_trmp_entail_tcps(
          al_nth(int64_t{1}, al_head(pm)),
          al_tail(pm),
          tps,
          ctx,
          (d + int64_t{1})
        );
      }
    );
  }
}

/// Each element constraint `(var trait ...)` of a matched parameterized impl, entailed at its bound type.
[[nodiscard]] AlVal xa_trmp_entail_tcps(auto cps, auto env, auto tps, auto ctx, auto d) {
  if (al_is_null(al_is_pair(cps))) {
    return true;
  } else if (al_truthy(xa_trmp_entail_traits(
    al_tail(al_head(cps)),
    al_tail(xa_avl_get(al_head(al_head(cps)), env)),
    tps,
    ctx,
    d
  ))) {
    return xa_trmp_entail_tcps(al_tail(cps), env, tps, ctx, d);
  } else {
    return nullptr;
  }
}

/// Each trait of a list entailed for one type inside a template.
[[nodiscard]] AlVal xa_trmp_entail_traits(auto trs, auto ty, auto tps, auto ctx, auto d) {
  if (al_is_null(al_is_pair(trs))) {
    return true;
  } else if (al_truthy(xa_trmp_entailed_p1(al_string_downcase(al_head(trs)), al_list(ty), tps, ctx, d))) {
    return xa_trmp_entail_traits(al_tail(trs), ty, tps, ctx, d);
  } else {
    return nullptr;
  }
}

/// Indirection keeping `xa-trmp-entailed-p` free of non-tail direct self-recursion.
[[nodiscard]] AlVal xa_trmp_entailed_p1(auto tlow, auto tys, auto tps, auto ctx, auto d) {
  return xa_trmp_entailed_p(tlow, tys, tps, ctx, d);
}

/// Entailment of an open single-parameter (Wave-T11) constraint the scope does not list: the parameterized impl of
/// the type's constructor (`p:`), or a matching Wave-T15 parameterized impl, exists AND each of its element
/// constraints is entailed in turn at the type arguments it binds.
[[nodiscard]] AlVal xa_trmp_entail_unary(auto tlow, auto ty, auto tps, auto ctx, auto d) {
  const auto head = al_if((al_is_pair(ty) && al_truthy(xa_proper_list_p(ty))), [&]() { return xa_tr_ty_head(ty); }, [&]() { return nullptr; });
  const auto pr = al_if(al_is_null(head), [&]() { return nullptr; }, [&]() { return xa_avl_get(al_cat("p:", xa_tr_k2(tlow, head)), ctx); });
  const auto pm = al_if(al_is_null(pr), [&]() { return xa_trmp_match_pimpl(al_list(ty), xa_trmp_pp_of(tlow, ctx)); }, [&]() { return nullptr; });
  if (!al_is_null(pr)) {
    return al_and(
      al_equal(xa_list_len(al_nth(int64_t{1}, al_tail(pr))), xa_list_len(al_tail(ty))),
      [&]() -> AlVal {
        return xa_trmp_entail_tcps(
          al_nth(int64_t{0}, al_tail(pr)),
          xa_trmp_zip_avl(al_nth(int64_t{1}, al_tail(pr)), al_tail(ty), nullptr),
          tps,
          ctx,
          d
        );
      }
    );
  } else if (!al_is_null(pm)) {
    return xa_trmp_entail_tcps(al_nth(int64_t{1}, al_head(pm)), al_tail(pm), tps, ctx, d);
  } else {
    return nullptr;
  }
}

/// Checks the projection-typed parameters of a resolved call once every trait parameter is bound.
[[nodiscard]] AlVal xa_trmp_chk_proj_args(auto ps, auto tys, auto env, auto tps, auto ctx, auto mdisp, auto i) {
  if (al_is_null(al_is_pair(ps)) || al_is_null(al_is_pair(tys))) {
    return true;
  } else {
    const auto dt = al_tail(al_head(ps));
    const auto want = al_if(al_truthy(xa_trat_has_proj_p(dt, ctx)), [&]() { return xa_trat_fix_ty(xa_tr_subst_env(dt, env), tps, ctx); }, [&]() { return nullptr; });
    const auto got = al_head(tys);
    if (al_truthy(want) &&
      al_is_null(xa_trat_has_proj_p(want, ctx)) &&
      al_is_null(xa_trmp_wild_p(got)) &&
      al_is_null(al_equal(xa_tr_ty_key(want), xa_tr_ty_key(got)))) {
      throw std::runtime_error(al_str(al_cat("Type error: argument ", al_cat(al_str((i + int64_t{1})), al_cat(" of trait method ", al_cat(mdisp, al_cat(" expects ", al_cat(xa_tr_ty_show(want), al_cat(" but got ", xa_tr_ty_show(got))))))))));
    } else {
      return xa_trmp_chk_proj_args(al_tail(ps), al_tail(tys), env, tps, ctx, mdisp, (i + int64_t{1}));
    }
  }
}

/// Instantiates every declared parameter type of a method at the trait parameter binding `env`, projections fixed.
[[nodiscard]] AlVal xa_trmp_inst_ptys(auto ps, auto env, auto tps, auto ctx, auto acc) {
  if (al_is_null(al_is_pair(ps))) {
    return al_reverse(acc);
  } else {
    return xa_trmp_inst_ptys(
      al_tail(ps),
      env,
      tps,
      ctx,
      al_cons(xa_trat_fix_ty(xa_tr_subst_env(al_tail(al_head(ps)), env), tps, ctx), acc)
    );
  }
}

/// Resolves one call of a Wave-T15 trait method: checked matching of the arguments, the expected type, in-scope
/// constraints, then a concrete impl, the unique matching parameterized impl, or (inside a template, on an open
/// tuple) a typed stub. Returns `(form type state)` like `xa-tr-rw-method`.
[[nodiscard]] AlVal xa_trmp_rw_method(auto hn, auto args, auto tys, auto tps, auto ctx, auto st) {
  const auto tlow = al_tail(xa_avl_get(al_cat("m:", hn), ctx));
  const auto trec = xa_trmp_trec(tlow, ctx);
  const auto tdisp = al_nth(int64_t{0}, trec);
  const auto ttps = xa_trmp_trec_tps(trec);
  const auto mrec = xa_tr_find_method(al_nth(int64_t{2}, trec), hn);
  const auto ps = al_nth(int64_t{2}, mrec);
  const auto mdisp = al_nth(int64_t{1}, mrec);
  [[maybe_unused]] const auto _ar = [&]() -> AlVal {
    if (al_equal(xa_list_len(args), xa_list_len(ps))) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("Type error: trait method ", al_cat(mdisp, al_cat(" expects ", al_cat(al_str(xa_list_len(ps)), " arguments"))))));
    }
  }();
  const auto tpset = xa_str_list_to_avl(ttps, nullptr);
  const auto env0 = xa_trmp_match_args(ps, tys, tpset, nullptr, mdisp, int64_t{0}, ctx);
  const auto env1 = xa_trmp_match_want(al_nth(int64_t{3}, mrec), xa_trmp_want_get(tps), tpset, env0, ctx);
  const auto env2 = xa_trmp_scope_resolve(tlow, ttps, env1, tps);
  const auto tuple = xa_trmp_tuple_of(ttps, env2, tdisp, mdisp);
  [[maybe_unused]] const auto _pj = xa_trmp_chk_proj_args(ps, tys, env2, tps, ctx, mdisp, int64_t{0});
  const auto rty = xa_trat_fix_ty(xa_tr_subst_env(al_nth(int64_t{3}, mrec), env2), tps, ctx);
  if (al_is_null(xa_trmp_tuple_open_p(tuple, tps))) {
    return xa_trmp_rw_conc(hn, args, tlow, tdisp, trec, tuple, rty, ctx, st);
  } else if (al_truthy(xa_tr_abs_p(tps))) {
    [[maybe_unused]] const auto _e = xa_trmp_chk_entailed(tlow, tdisp, tuple, tps, ctx);
    return xa_tref_stub(
      tlow,
      trec,
      mrec,
      xa_trmp_inst_ptys(ps, env2, tps, ctx, nullptr),
      rty,
      args,
      tuple,
      tps,
      ctx,
      st
    );
  } else {
    return xa_trmp_rw_open_live(hn, args, tlow, tdisp, trec, tuple, rty, tps, ctx, st, mdisp);
  }
}

/// An open tuple in live code (an unconstrained generic, a row-polymorphic function, or a specialization that keeps
/// a free parameter) is compiled once for every instantiation, so it must never become a runtime stub: it resolves
/// to the unique parameterized impl that covers every instantiation (instantiated with each impl variable bound to
/// an open type erased to `any`), or is rejected at compile time.
[[nodiscard]] AlVal xa_trmp_rw_open_live(auto hn, auto args, auto tlow, auto tdisp, auto trec, auto tuple, auto rty, auto tps, auto ctx, auto st, auto mdisp) {
  const auto pm = xa_trmp_match_pimpl(tuple, xa_trmp_pp_of(tlow, ctx));
  const auto env = [&]() -> AlVal {
    if (al_is_null(pm)) {
      return al_sym("fail");
    } else {
      return xa_trmp_erase_env(
        al_head(al_head(pm)),
        al_nth(int64_t{1}, al_head(pm)),
        tuple,
        al_tail(pm),
        tps
      );
    }
  }();
  if (al_eq(env, al_sym("fail"))) {
    throw std::runtime_error(al_str(al_cat("Type error: trait method ", al_cat(mdisp, al_cat(" cannot be resolved at open type ", al_cat(xa_trmp_con_show(tdisp, tuple), al_cat(" in ", al_cat(xa_trmp_cur_fn(tps), "; no impl covers every instantiation, so add a :where constraint"))))))));
  } else {
    return xa_trmp_rw_conc(
      hn,
      args,
      tlow,
      tdisp,
      trec,
      xa_trmp_pats_inst(al_head(al_head(pm)), env, nullptr),
      rty,
      ctx,
      st
    );
  }
}

/// Checks that a parameterized impl matched against an open tuple holds for every instantiation of the open
/// variables (no concrete position meets an open type, no constrained impl variable is bound to one) and returns
/// its binding with every open-bound impl variable erased to `any`; `'fail` otherwise.
[[nodiscard]] AlVal xa_trmp_erase_env(auto pats, auto ivars, auto tys, auto env, auto tps) {
  if (al_truthy(xa_trmp_open_c_p(pats, tys, tps))) {
    return al_sym("fail");
  } else {
    return xa_trmp_erase_loop(ivars, env, tps);
  }
}

/// Tests whether some concrete pattern position of a match meets an open type.
[[nodiscard]] AlVal xa_trmp_open_c_p(auto pats, auto tys, auto tps) {
  if (al_is_null(pats) || al_is_null(al_is_pair(tys))) {
    return nullptr;
  } else if (al_eq(al_head(al_head(pats)), al_sym("c")) &&
    al_truthy(xa_tr_ty_open_p(al_head(tys), tps))) {
    return true;
  } else {
    return xa_trmp_open_c_p(al_tail(pats), al_tail(tys), tps);
  }
}

/// Erases each impl variable bound to an open type to `any`, failing when that variable carries element constraints.
[[nodiscard]] AlVal xa_trmp_erase_loop(auto ivars, auto env, auto tps) {
  if (al_is_null(ivars)) {
    return env;
  } else {
    const auto nm = al_head(al_head(ivars));
    const auto h = xa_avl_get(nm, env);
    if (al_is_null(h) || al_is_null(xa_tr_ty_open_p(al_tail(h), tps))) {
      return xa_trmp_erase_loop(al_tail(ivars), env, tps);
    } else if (al_is_pair(al_tail(al_head(ivars)))) {
      return al_sym("fail");
    } else {
      return xa_trmp_erase_loop(al_tail(ivars), xa_avl_put(nm, al_sym("any"), env), tps);
    }
  }
}

/// Concrete tuple a pattern tuple denotes at an impl-variable binding (constructor heads as lowercase symbols).
[[nodiscard]] AlVal xa_trmp_pats_inst(auto pats, auto env, auto acc) {
  if (al_is_null(pats)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(pats);
    return xa_trmp_pats_inst(
      al_tail(pats),
      env,
      al_cons([&]() -> AlVal {
        if (al_eq(al_head(p), al_sym("v"))) {
          return al_tail(xa_avl_get(al_nth(int64_t{1}, p), env));
        } else if (al_eq(al_head(p), al_sym("c"))) {
          return al_nth(int64_t{1}, p);
        } else {
          return al_cons(al_sym(al_nth(int64_t{1}, p)), xa_trmp_env_vals(al_tail(al_tail(p)), env, nullptr));
        }
      }(), acc)
    );
  }
}

/// Typed stub of a trait call on an open tuple inside a template's abstract check copy (`xa-tr-stub-call` with
/// the parameter types already instantiated).
[[nodiscard]] AlVal xa_trmp_stub_call(auto mrec, auto ptys, auto rty, auto args) {
  const auto fty = al_list(al_sym("fn"), ptys, rty, xa_tr_stub_caps(al_nth(int64_t{4}, mrec)));
  const auto lam = al_list(
    al_sym("lambda"),
    xa_tr_stub_params(ptys, int64_t{0}, nullptr),
    al_sym("->"),
    rty,
    al_list(
      al_sym("error"),
      al_cat("unreachable trait method stub ", al_nth(int64_t{1}, mrec))
    )
  );
  const auto tmps = xa_tr_stub_tmps(args, int64_t{0}, nullptr);
  return al_list(
    al_sym("let"),
    tmps,
    al_list(
      al_sym("let"),
      al_list(
        al_list(
          al_sym("__xat_stub"),
          al_list(al_sym("__xa_uniq"), nullptr, lam, al_list(al_sym("quote"), fty))
        )
      ),
      al_cons(al_sym("funcall"), al_cons(al_sym("__xat_stub"), xa_tr_binder_syms(tmps, nullptr)))
    )
  );
}

/// Concrete resolution of a fully bound tuple: the concrete impl helper, else an instance of the unique matching
/// parameterized impl (element constraints and supertrait obligations checked per instance).
[[nodiscard]] AlVal xa_trmp_rw_conc(auto hn, auto args, auto tlow, auto tdisp, auto trec, auto tuple, auto rty, auto ctx, auto st) {
  const auto ident = xa_trmp_tuple_ident(tuple);
  const auto im = al_if(al_is_null(ident), [&]() { return nullptr; }, [&]() { return xa_avl_get(al_cat("im:", xa_tr_k3(tlow, ident, hn)), ctx); });
  const auto pm = al_if(al_truthy(im), [&]() { return nullptr; }, [&]() { return xa_trmp_match_pimpl(tuple, xa_trmp_pp_of(tlow, ctx)); });
  if (!al_is_null(im)) {
    return al_list(al_cons(al_sym(al_tail(im)), args), rty, st);
  } else if (al_is_null(pm)) {
    return xa_trmp_no_impl(tdisp, tuple, ctx);
  } else {
    const auto rec = al_head(pm);
    [[maybe_unused]] const auto _sd = xa_trmp_chk_not_seeded(rec, tdisp, tlow, ctx);
    const auto ivars = al_nth(int64_t{1}, rec);
    const auto itys = xa_tr_env_tys(ivars, al_tail(pm), nullptr);
    [[maybe_unused]] const auto _el = xa_tr_chk_impls(ivars, itys, ctx);
    [[maybe_unused]] const auto _sp = xa_trmp_chk_conc_supers(xa_trmp_trec_smaps(trec), tuple, tdisp, ctx);
    const auto comp = xa_trmp_tuple_comp(tuple, nullptr);
    [[maybe_unused]] const auto _c = [&]() -> AlVal {
      if (al_is_null(comp)) {
        throw std::runtime_error(al_str(al_cat("Type error: types ", al_cat(xa_trmp_tuple_show(tuple), al_cat(" cannot instantiate trait ", tdisp)))));
      } else {
        return true;
      }
    }();
    const auto tmpl = xa_tr_bimpl_name(tlow, al_nth(int64_t{4}, rec), hn);
    const auto own = xa_avl_get(al_cat("io:", tmpl), ctx);
    const auto spec = xa_tr_impl_name_c(tlow, comp, hn);
    const auto st1 = xa_tr_enqueue(
      tmpl,
      spec,
      al_list(ident),
      itys,
      al_tail(pm),
      al_if(al_is_null(own), [&]() { return nullptr; }, [&]() { return al_tail(own); }),
      st
    );
    return al_list(al_cons(al_sym(spec), args), rty, st1);
  }
}

/// Section 2.9 missing-impl diagnostic.
[[nodiscard]] AlVal xa_trmp_no_impl(auto tdisp, auto tuple, auto ctx) {
  if (al_is_null(al_tail(tuple))) {
    throw std::runtime_error(al_str(al_cat("Type error: type ", al_cat(xa_tr_ty_disp_of(al_head(tuple), ctx), al_cat(" does not implement trait ", tdisp)))));
  } else {
    throw std::runtime_error(al_str(al_cat("Type error: types ", al_cat(xa_trmp_tuple_show(tuple), al_cat(" do not implement trait ", tdisp)))));
  }
}

/// Tests whether a concrete tuple implements a trait: a concrete impl, or the unique matching parameterized impl
/// whose element constraints hold in turn (the Wave-T11 test for a trait that is not a Wave-T15 trait).
[[nodiscard]] AlVal xa_trmp_has_impl_p(auto tlow, auto tys, auto ctx, auto d) {
  const auto trec = xa_trmp_trec(tlow, ctx);
  if (al_is_null(trec)) {
    return nullptr;
  } else if (al_is_null(xa_trmp_mp_trec_p(trec))) {
    return al_and(
      al_is_null(al_tail(tys)),
      [&]() -> AlVal {
        return xa_tr_has_impl_p(tlow, al_head(tys), ctx, d);
      }
    );
  } else if (d > xa_tr_depth_cap()) {
    return nullptr;
  } else if (al_truthy(xa_sb_has_p(al_cat("i:", xa_tr_k2(tlow, xa_trmp_tuple_ident(tys))), ctx))) {
    return true;
  } else {
    const auto pm = xa_trmp_match_pimpl(tys, xa_trmp_pp_of(tlow, ctx));
    return al_and(
      pm,
      [&]() -> AlVal {
        return xa_tr_has_cps_p(
          al_nth(int64_t{1}, al_head(pm)),
          xa_tr_env_tys(al_nth(int64_t{1}, al_head(pm)), al_tail(pm), nullptr),
          ctx,
          (d + int64_t{1})
        );
      }
    );
  }
}

/// Re-checks the supertrait obligations of a trait at the concrete tuple one parameterized impl is instantiated at.
[[nodiscard]] AlVal xa_trmp_chk_conc_supers(auto sm, auto tuple, auto tdisp, auto ctx) {
  if (al_is_null(sm)) {
    return true;
  } else {
    const auto req = xa_trmp_pick(tuple, al_tail(al_head(sm)), nullptr);
    if (al_truthy(xa_trmp_has_impl_p(al_head(al_head(sm)), req, ctx, int64_t{0}))) {
      return xa_trmp_chk_conc_supers(al_tail(sm), tuple, tdisp, ctx);
    } else {
      throw std::runtime_error(al_str(al_cat("Type error: ", al_cat((al_is_null(al_tail(req)) ? "type " : "types "), al_cat(al_if(al_is_null(al_tail(req)), [&]() { return xa_tr_ty_show(al_head(req)); }, [&]() { return xa_trmp_tuple_show(req); }), al_cat(" must implement supertrait ", al_cat(xa_tr_trait_disp(al_head(al_head(sm)), ctx), al_cat(" required by ", tdisp))))))));
    }
  }
}

/// The constraint tail of a generic header after `:where`, or nil.
[[nodiscard]] AlVal xa_trmp_split_where(auto ps) {
  if (al_is_null(al_is_pair(ps))) {
    return nullptr;
  } else if (al_is_sym(al_head(ps)) &&
    (!al_is_null(al_head(ps))) &&
    al_equal(al_string_downcase(al_str(al_head(ps))), ":where")) {
    return al_tail(ps);
  } else {
    return xa_trmp_split_where(al_tail(ps));
  }
}

/// Tests whether a constraint is an equality constraint `(= (Assoc T ...) T)`.
[[nodiscard]] AlVal xa_trmp_eq_con_p(auto c) {
  return (al_is_pair(c) &&
    al_is_sym(al_head(c)) &&
    (!al_is_null(al_head(c))) &&
    al_equal(al_str(al_head(c)), "="));
}

/// Parses the `:where` constraints of a header against the generic's type parameters `alltp`: returns
/// `(unary multi eqs)` where `unary` lists `(var trait-disp)` for a single-parameter constraint on a bare header
/// variable (the shorthand's meaning), `multi` every other trait constraint as `(trait-low . args)` and `eqs` the
/// equality constraints as `(projection . type)`.
[[nodiscard]] AlVal xa_trmp_where_cons(auto cs, auto fname, auto alltp, auto ctx, auto un, auto mu, auto eqs) {
  if (al_is_null(al_is_pair(cs))) {
    return al_list(al_reverse(un), al_reverse(mu), al_reverse(eqs));
  } else {
    const auto c = al_head(cs);
    if (al_truthy(xa_trmp_eq_con_p(c))) {
      if (al_truthy(xa_proper_list_p(c)) &&
        al_equal(xa_list_len(c), int64_t{3}) &&
        al_truthy(xa_trat_proj_p(al_nth(int64_t{1}, c), ctx))) {
        return xa_trmp_where_cons(
          al_tail(cs),
          fname,
          alltp,
          ctx,
          un,
          mu,
          al_cons(al_cons(al_nth(int64_t{1}, c), al_nth(int64_t{2}, c)), eqs)
        );
      } else {
        throw std::runtime_error(al_str(al_cat("Type error: malformed equality constraint ", al_cat(al_format_sexp(c), al_cat(" in ", fname)))));
      }
    } else if (al_is_null(al_and(
      al_is_pair(c),
      [&]() -> AlVal {
        return al_and(
          xa_proper_list_p(c),
          [&]() -> AlVal {
            return (al_is_sym(al_head(c)) && (!al_is_null(al_head(c))) && al_is_pair(al_tail(c)));
          }
        );
      }
    ))) {
      throw std::runtime_error(al_str(al_cat("Type error: invalid constraint ", al_cat(al_format_sexp(c), al_cat(" in ", fname)))));
    } else {
      const auto c_2 = al_cons(al_head(c), al_head(xa_tref_split_args(al_tail(c))));
      const auto tdisp = al_str(al_head(c_2));
      const auto tlow = al_string_downcase(tdisp);
      const auto trec = xa_trmp_trec(tlow, ctx);
      [[maybe_unused]] const auto _k = [&]() -> AlVal {
        if (al_is_null(trec)) {
          throw std::runtime_error(al_str(al_cat("Type error: unknown trait ", al_cat(tdisp, al_cat(" in constraint of ", fname)))));
        } else {
          return true;
        }
      }();
      [[maybe_unused]] const auto _a = xa_trmp_chk_arity(tdisp, xa_trmp_trec_n(trec), xa_list_len(al_tail(c_2)));
      const auto a1 = al_nth(int64_t{1}, c_2);
      const auto unary = al_and(
        al_is_null(al_tail(al_tail(c_2))),
        [&]() -> AlVal {
          return al_and(
            al_is_sym(a1),
            [&]() -> AlVal {
              return al_and(
                (!al_is_null(a1)),
                [&]() -> AlVal {
                  return xa_str_in_list_p(al_string_downcase(al_str(a1)), alltp);
                }
              );
            }
          );
        }
      );
      if (al_truthy(unary)) {
        return xa_trmp_where_cons(
          al_tail(cs),
          fname,
          alltp,
          ctx,
          al_cons(al_list(al_string_downcase(al_str(a1)), tdisp), un),
          mu,
          eqs
        );
      } else {
        return xa_trmp_where_cons(
          al_tail(cs),
          fname,
          alltp,
          ctx,
          un,
          al_cons(al_cons(tlow, al_tail(c_2)), mu),
          eqs
        );
      }
    }
  }
}

/// Header type variables a constraint list mentions (anywhere in its arguments).
[[nodiscard]] AlVal xa_trmp_cons_vars(auto cs, auto alltp, auto acc) {
  if (al_is_null(cs)) {
    return acc;
  } else {
    return xa_trmp_cons_vars(
      al_tail(cs),
      alltp,
      xa_trmp_vars_in(al_list(al_tail(al_head(cs))), alltp, acc)
    );
  }
}

/// Header type variables occurring in a list of type expressions, accumulated into `acc` (no duplicates).
[[nodiscard]] AlVal xa_trmp_vars_in(auto stk, auto alltp, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else if (al_is_sym(al_head(stk))) {
    const auto s = al_if(al_is_null(al_head(stk)), [&]() { return ""; }, [&]() { return al_string_downcase(al_str(al_head(stk))); });
    return xa_trmp_vars_in(
      al_tail(stk),
      alltp,
      al_if((al_truthy(xa_str_in_list_p(s, alltp)) && al_is_null(xa_str_in_list_p(s, acc))), [&]() { return al_cons(s, acc); }, [&]() { return acc; })
    );
  } else if (al_is_pair(al_head(stk))) {
    return xa_trmp_vars_in(
      al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))),
      alltp,
      acc
    );
  } else {
    return xa_trmp_vars_in(al_tail(stk), alltp, acc);
  }
}

/// Merges the shorthand constraints, the unary `:where` constraints and the variables the other constraints
/// mention into one `((var trait-disp ...) ...)` list in header declaration order: the constrained parameters a
/// specialization is keyed by.
[[nodiscard]] AlVal xa_trmp_merge_cps(auto alltp, auto cps0, auto un, auto mvars, auto acc) {
  if (al_is_null(alltp)) {
    return al_reverse(acc);
  } else {
    const auto v = al_head(alltp);
    const auto h = xa_tr_cp_assoc(v, cps0);
    const auto ts = xa_append_fast(
      al_if(al_is_null(h), [&]() { return nullptr; }, [&]() { return al_tail(h); }),
      xa_trmp_un_traits(v, un, nullptr)
    );
    return xa_trmp_merge_cps(
      al_tail(alltp),
      cps0,
      un,
      mvars,
      al_if((al_truthy(h) || al_is_pair(ts) || al_truthy(xa_str_in_list_p(v, mvars))), [&]() { return al_cons(al_cons(v, ts), acc); }, [&]() { return acc; })
    );
  }
}

/// Trait names the unary `:where` constraints give one variable.
[[nodiscard]] AlVal xa_trmp_un_traits(auto v, auto un, auto acc) {
  if (al_is_null(un)) {
    return al_reverse(acc);
  } else if (al_equal(v, al_head(al_head(un)))) {
    return xa_trmp_un_traits(v, al_tail(un), al_cons(al_nth(int64_t{1}, al_head(un)), acc));
  } else {
    return xa_trmp_un_traits(v, al_tail(un), acc);
  }
}

/// Header ambiguity check (Decision A10): every header type variable of a constrained generic must occur in a
/// parameter type or the return type outside projection arguments.
[[nodiscard]] AlVal xa_trmp_chk_hdr_determined(auto alltp, auto ptys, auto ret, auto fname, auto ctx) {
  if (al_is_null(alltp)) {
    return true;
  } else if (al_truthy(xa_trmp_mentions_p(ptys, al_head(alltp), ctx)) ||
    al_truthy(xa_trmp_mentions_p(ret, al_head(alltp), ctx))) {
    return xa_trmp_chk_hdr_determined(al_tail(alltp), ptys, ret, fname, ctx);
  } else {
    throw std::runtime_error(al_str(al_cat("Type error: type parameter ", al_cat(al_head(alltp), al_cat(" of ", al_cat(fname, " is not determined by its parameters or result (it appears only in :where or inside projections)"))))));
  }
}

/// Projection entailment of a signature: every projection over header variables needs a constraint (with its
/// supertrait closure) of the trait owning the associated type at the same arguments.
[[nodiscard]] AlVal xa_trmp_chk_proj_entail(auto stk, auto cl, auto alltp, auto ctx) {
  if (al_is_null(stk)) {
    return true;
  } else if (al_is_null(al_is_pair(al_head(stk)))) {
    return xa_trmp_chk_proj_entail(al_tail(stk), cl, alltp, ctx);
  } else if (al_truthy(xa_trat_proj_p(al_head(stk), ctx)) &&
    al_is_pair(xa_trmp_vars_in(al_list(al_tail(al_head(stk))), alltp, nullptr))) {
    const auto p = al_head(stk);
    const auto tlow = xa_trat_owner(al_string_downcase(al_str(al_head(p))), ctx);
    if (al_truthy(xa_trmp_con_in_p(al_cons(tlow, al_tail(p)), cl))) {
      return xa_trmp_chk_proj_entail(al_cons(al_tail(p), al_tail(stk)), cl, alltp, ctx);
    } else {
      throw std::runtime_error(al_str(al_cat("Type error: projection ", al_cat(al_string_downcase(al_format_sexp(p)), al_cat(" requires a ", al_cat(xa_trmp_con_show(xa_tr_trait_disp(tlow, ctx), al_tail(p)), al_cat(" constraint on ", xa_tr_ty_show(al_nth(int64_t{1}, p)))))))));
    }
  } else {
    return xa_trmp_chk_proj_entail(
      al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))),
      cl,
      alltp,
      ctx
    );
  }
}

/// Rejects a projection in a signature outside a trait-constrained scope (a plain definition).
[[nodiscard]] AlVal xa_trmp_chk_no_proj(auto ptys, auto ret, [[maybe_unused]] auto fname, auto ctx) {
  const auto p = xa_trmp_first_proj(al_list(ptys, ret), ctx);
  if (al_is_null(p)) {
    return true;
  } else {
    throw std::runtime_error(al_str(al_cat("Type error: projection ", al_cat(al_string_downcase(al_format_sexp(p)), " used outside a trait-constrained scope"))));
  }
}

/// First projection inside a list of type expressions, or nil.
[[nodiscard]] AlVal xa_trmp_first_proj(auto stk, auto ctx) {
  if (al_is_null(stk)) {
    return nullptr;
  } else if (al_is_null(al_is_pair(al_head(stk)))) {
    return xa_trmp_first_proj(al_tail(stk), ctx);
  } else if (al_truthy(xa_trat_proj_p(al_head(stk), ctx))) {
    return al_head(stk);
  } else {
    return xa_trmp_first_proj(
      al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))),
      ctx
    );
  }
}

/// Signature analysis of one constrained generic `(def (f a b :where ...) ...)`: returns `(cps multi eqs)` with
/// `cps` the merged constrained parameters, after the ambiguity and projection-entailment checks.
[[nodiscard]] AlVal xa_trmp_generic_cons(auto hdr, auto fname, auto alltp, auto cps0, auto ps, auto ret, auto ctx) {
  if (al_is_null(xa_sb_has_p(" ?hasat", ctx)) &&
    al_is_null(al_and(al_is_pair(hdr), [&]() -> AlVal { return xa_trmp_split_where(al_tail(hdr)); }))) {
    [[maybe_unused]] const auto _hd = al_if(al_is_null(cps0), [&]() { return true; }, [&]() { return xa_trmp_chk_hdr_determined(alltp, xa_trmp_ptys(ps, nullptr), ret, fname, ctx); });
    return al_list(cps0, nullptr, nullptr);
  } else {
    return xa_trmp_generic_cons_1(hdr, fname, alltp, cps0, ps, ret, ctx);
  }
}

/// Full path of `xa-trmp-generic-cons` for a header with `:where` constraints or a program with associated types.
[[nodiscard]] AlVal xa_trmp_generic_cons_1(auto hdr, auto fname, auto alltp, auto cps0, auto ps, auto ret, auto ctx) {
  const auto wc = xa_trmp_where_cons(
    al_if(al_is_pair(hdr), [&]() { return xa_trmp_split_where(al_tail(hdr)); }, [&]() { return nullptr; }),
    fname,
    alltp,
    ctx,
    nullptr,
    nullptr,
    nullptr
  );
  const auto mu = al_nth(int64_t{1}, wc);
  const auto eqs = al_nth(int64_t{2}, wc);
  const auto mvars = xa_trmp_vars_in(
    al_list(xa_trmp_eq_types(eqs, nullptr)),
    alltp,
    xa_trmp_cons_vars(mu, alltp, nullptr)
  );
  const auto cps = xa_trmp_merge_cps(alltp, cps0, al_nth(int64_t{0}, wc), mvars, nullptr);
  const auto ptys = xa_trmp_ptys(ps, nullptr);
  if (al_is_null(cps)) {
    [[maybe_unused]] const auto _np = xa_trmp_chk_no_proj(ptys, ret, fname, ctx);
    return al_list(nullptr, nullptr, nullptr);
  } else {
    [[maybe_unused]] const auto _hd = xa_trmp_chk_hdr_determined(alltp, ptys, ret, fname, ctx);
    const auto cl = xa_trmp_close_cons(xa_append_fast(xa_trmp_unary_cons(cps, nullptr), mu), ctx);
    [[maybe_unused]] const auto _pe = xa_trmp_chk_proj_entail(
      al_list(ptys, ret, xa_trmp_eq_types(eqs, nullptr)),
      cl,
      alltp,
      ctx
    );
    return al_list(cps, mu, eqs);
  }
}

/// Both sides of every equality constraint, as one list of types.
[[nodiscard]] AlVal xa_trmp_eq_types(auto eqs, auto acc) {
  if (al_is_null(eqs)) {
    return acc;
  } else {
    return xa_trmp_eq_types(
      al_tail(eqs),
      al_cons(al_head(al_head(eqs)), al_cons(al_tail(al_head(eqs)), acc))
    );
  }
}

/// Rewrites the arguments of an `if`: the test with no expected type, both branches with the form's own.
[[nodiscard]] AlVal xa_trmp_rw_if_args(auto args, auto env, auto tps, auto ctx, auto st) {
  if (al_is_null(al_is_pair(args))) {
    return al_list(args, nullptr, st);
  } else {
    const auto rt = xa_tr_rw_expr(al_head(args), env, xa_trmp_want_clear(tps), ctx, st);
    const auto rb = xa_trmp_rw_keep(al_tail(args), env, tps, ctx, al_nth(int64_t{2}, rt), nullptr, nullptr);
    return al_list(
      al_cons(al_nth(int64_t{0}, rt), al_nth(int64_t{0}, rb)),
      al_cons(al_nth(int64_t{1}, rt), al_nth(int64_t{1}, rb)),
      al_nth(int64_t{2}, rb)
    );
  }
}

/// Expected type of a `bind` / `mv-let` producer: `(values T1 ...)` when every binder is typed, else nil.
[[nodiscard]] AlVal xa_trmp_values_want(auto bnds) {
  const auto ts = al_if(al_truthy(xa_proper_list_p(bnds)), [&]() { return xa_trmp_ptys(bnds, nullptr); }, [&]() { return nullptr; });
  if (al_is_pair(ts) && al_is_null(xa_str_in_list_p("nil", xa_trmp_nil_marks(ts, nullptr)))) {
    return al_cons(al_sym("values"), ts);
  } else {
    return nullptr;
  }
}

/// Marks each element of a type list `"nil"` when absent, for the all-typed test.
[[nodiscard]] AlVal xa_trmp_nil_marks(auto ts, auto acc) {
  if (al_is_null(ts)) {
    return acc;
  } else {
    return xa_trmp_nil_marks(al_tail(ts), al_cons((al_is_null(al_head(ts)) ? "nil" : "t"), acc));
  }
}

/// Rewrites each expression of a list under the same mode map (expected type kept): the branches of an `if`.
[[nodiscard]] AlVal xa_trmp_rw_keep(auto xs, auto env, auto tps, auto ctx, auto st, auto acc, auto tacc) {
  if (al_is_null(al_is_pair(xs))) {
    return al_list(al_reverse(acc), al_reverse(tacc), st);
  } else {
    const auto r = xa_tr_rw_expr(al_head(xs), env, tps, ctx, st);
    return xa_trmp_rw_keep(
      al_tail(xs),
      env,
      tps,
      ctx,
      al_nth(int64_t{2}, r),
      al_cons(al_nth(int64_t{0}, r), acc),
      al_cons(al_nth(int64_t{1}, r), tacc)
    );
  }
}

/// Checked matching of a constrained generic's arguments (used when it carries `:where` multi-parameter or
/// equality constraints), failing at the first contradiction.
[[nodiscard]] AlVal xa_trmp_match_gargs(auto ps, auto tys, auto tpset, auto env, auto fname, auto i, auto ctx) {
  if (al_is_null(al_is_pair(ps)) || al_is_null(al_is_pair(tys))) {
    return env;
  } else {
    const auto dt = al_if((al_is_pair(al_head(ps)) && al_is_pair(al_tail(al_head(ps)))), [&]() { return al_nth(int64_t{1}, al_head(ps)); }, [&]() { return nullptr; });
    const auto env1 = xa_trmp_match(dt, al_head(tys), tpset, env, ctx);
    if (al_eq(env1, al_sym("fail"))) {
      throw std::runtime_error(al_str(al_cat("Type error: argument ", al_cat(al_str((i + int64_t{1})), al_cat(" of constrained generic ", al_cat(fname, al_cat(" expects ", al_cat(xa_tr_ty_show(xa_tr_subst_env(dt, env)), al_cat(" but got ", xa_tr_ty_show(al_head(tys)))))))))));
    } else {
      return xa_trmp_match_gargs(
        al_tail(ps),
        al_tail(tys),
        tpset,
        env1,
        fname,
        (i + int64_t{1}),
        ctx
      );
    }
  }
}

/// Checks the multi-parameter and equality constraints of one constrained generic call at the binding `benv`:
/// inside a template an open constraint must be entailed, otherwise each must have an impl; each equality
/// constraint must hold after projection normalization.
[[nodiscard]] AlVal xa_trmp_chk_gcons(auto mu, auto eqs, auto benv, auto tps, auto ctx, auto fname) {
  [[maybe_unused]] const auto _m = xa_trmp_chk_gcons_mu(mu, benv, tps, ctx);
  return xa_trmp_chk_gcons_eq(eqs, benv, tps, ctx, fname);
}

/// Multi-parameter constraint loop of `xa-trmp-chk-gcons`.
[[nodiscard]] AlVal xa_trmp_chk_gcons_mu(auto mu, auto benv, auto tps, auto ctx) {
  if (al_is_null(mu)) {
    return true;
  } else {
    const auto tlow = al_head(al_head(mu));
    const auto tdisp = xa_tr_trait_disp(tlow, ctx);
    const auto args = xa_trmp_fix_list(al_tail(al_head(mu)), benv, tps, ctx, nullptr);
    [[maybe_unused]] const auto _c = [&]() -> AlVal {
      if (al_truthy(xa_trmp_tuple_open_p(args, tps))) {
        return xa_trmp_chk_entailed(tlow, tdisp, args, tps, ctx);
      } else if (al_truthy(xa_trmp_has_impl_p(tlow, args, ctx, int64_t{0}))) {
        return true;
      } else {
        return xa_trmp_no_impl(tdisp, args, ctx);
      }
    }();
    return xa_trmp_chk_gcons_mu(al_tail(mu), benv, tps, ctx);
  }
}

/// Instantiates each type of a list at `benv` and fixes its projections.
[[nodiscard]] AlVal xa_trmp_fix_list(auto tys, auto benv, auto tps, auto ctx, auto acc) {
  if (al_is_null(al_is_pair(tys))) {
    return al_reverse(acc);
  } else {
    return xa_trmp_fix_list(
      al_tail(tys),
      benv,
      tps,
      ctx,
      al_cons(xa_trat_fix_ty(xa_tr_subst_env(al_head(tys), benv), tps, ctx), acc)
    );
  }
}

/// Equality constraint loop of `xa-trmp-chk-gcons`.
[[nodiscard]] AlVal xa_trmp_chk_gcons_eq(auto eqs, auto benv, auto tps, auto ctx, auto fname) {
  if (al_is_null(eqs)) {
    return true;
  } else {
    const auto raw = xa_tr_subst_env(al_head(al_head(eqs)), benv);
    const auto lhs = xa_trat_fix_ty(raw, tps, ctx);
    const auto rhs = xa_trat_fix_ty(xa_tr_subst_env(al_tail(al_head(eqs)), benv), tps, ctx);
    if (al_equal(xa_tr_ty_key(lhs), xa_tr_ty_key(rhs))) {
      return xa_trmp_chk_gcons_eq(al_tail(eqs), benv, tps, ctx, fname);
    } else {
      throw std::runtime_error(al_str(al_cat("Type error: ", al_cat(xa_tr_ty_show(raw), al_cat(" is ", al_cat(xa_tr_ty_show(lhs), al_cat(", but ", al_cat(fname, al_cat(" requires ", xa_tr_ty_show(rhs))))))))));
    }
  }
}

/// True when every synthetic Skolem symbol `__xat_at_*` occurring inside `stk` is declared in caller mode map `tps`.
[[nodiscard]] AlVal xa_trmp_skolems_bound_p(auto stk, auto tps) {
  if (al_is_null(stk)) {
    return true;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_null(x)) {
      return xa_trmp_skolems_bound_p(rem, tps);
    } else if (al_is_sym(x)) {
      const auto nm = al_string_downcase(al_str(x));
      if (al_string_eq_at(nm, int64_t{0}, xa_trat_skolem_pfx()) && al_is_null(xa_sb_has_p(nm, tps))) {
        return nullptr;
      } else {
        return xa_trmp_skolems_bound_p(rem, tps);
      }
    } else if (al_is_pair(x)) {
      return xa_trmp_skolems_bound_p(al_cons(al_head(x), al_cons(al_tail(x), rem)), tps);
    } else {
      return xa_trmp_skolems_bound_p(rem, tps);
    }
  }
}

/// Resolves a call of a constrained generic to its monomorphized instance (or, inside a check copy, to the
/// callee's check copy): Wave-T11 unification, or checked matching when the generic carries `:where`
/// multi-parameter or equality constraints; then the expected type fixes still-unbound (return-only) parameters.
/// In abstract mode (`__xat__chk`), preserves associated-type and return-only return types via `__xa_uniq` so `gtyp`
/// never erases unbound callee Skolem or return-only parameters to gradual `any`.
[[nodiscard]] AlVal xa_trmp_rw_generic(auto hn, auto args, auto tys, auto tps, auto ctx, auto st) {
  const auto g = al_tail(xa_avl_get(al_cat("g:", hn), ctx));
  const auto ps = al_nth(int64_t{2}, g);
  const auto cps = al_nth(int64_t{8}, g);
  const auto tpset = al_nth(int64_t{9}, g);
  const auto mu = xa_nth_safe(int64_t{12}, g);
  const auto eqs = xa_nth_safe(int64_t{13}, g);
  [[maybe_unused]] const auto _ar = [&]() -> AlVal {
    if (al_equal(xa_list_len(args), xa_list_len(ps))) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("Type error: constrained generic ", al_cat(hn, al_cat(" expects ", al_cat(al_str(xa_list_len(ps)), " arguments"))))));
    }
  }();
  const auto tyenv0 = al_if((al_truthy(mu) || al_truthy(eqs)), [&]() { return xa_trmp_match_gargs(ps, tys, tpset, nullptr, hn, int64_t{0}, ctx); }, [&]() { return xa_tr_unify_params(ps, tys, tpset, nullptr); });
  const auto wset = al_if((al_truthy(mu) || al_truthy(eqs)), [&]() { return tpset; }, [&]() { return xa_trmp_ret_only_set(al_nth(int64_t{10}, g), xa_trmp_ptys(ps, nullptr), ctx, nullptr); });
  const auto tyenv = al_if((al_truthy(al_nth(int64_t{3}, g)) && al_truthy(wset)), [&]() { return xa_trmp_match_want(al_nth(int64_t{4}, g), xa_trmp_want_get(tps), wset, tyenv0, ctx); }, [&]() { return tyenv0; });
  const auto tyargs = xa_tr_cp_types(cps, tyenv, hn, nullptr);
  const auto rty = xa_trat_fix_ty(
    al_if(al_truthy(al_nth(int64_t{3}, g)), [&]() { return xa_tr_inst_ty(al_nth(int64_t{4}, g), tyenv, tpset); }, [&]() { return nullptr; }),
    tps,
    ctx
  );
  const auto benv = xa_tr_bind_cps(cps, tyargs, nullptr);
  if (al_truthy(xa_tr_abs_p(tps))) {
    [[maybe_unused]] const auto _en = xa_tr_chk_entail(cps, tyargs, tps, ctx, hn);
    [[maybe_unused]] const auto _mu = xa_trmp_chk_gcons(mu, eqs, benv, tps, ctx, hn);
    const auto econs = xa_nth_safe(int64_t{14}, g);
    const auto esig = al_if(al_is_null(econs), [&]() { return nullptr; }, [&]() { return xa_tref_gen_sigma(econs, benv, tps, ctx, nullptr); });
    const auto rty1 = al_if((al_is_null(rty) || al_is_null(esig)), [&]() { return rty; }, [&]() { return xa_tref_subst(rty, esig); });
    const auto call = xa_tref_wrap_charge(
      xa_tref_gen_charge(g, benv, tps, ctx),
      al_cons(al_sym(xa_tr_chk_name(hn)), args)
    );
    const auto need_ty = al_and(
      rty1,
      [&]() -> AlVal {
        return al_and(
          al_nth(int64_t{3}, g),
          [&]() -> AlVal {
            return al_and(
              (!(al_is_pair(rty1) &&
                al_is_sym(al_head(rty1)) &&
                al_equal(al_string_downcase(al_str(al_head(rty1))), "values"))),
              [&]() -> AlVal {
                return al_and(
                  xa_trmp_skolems_bound_p(al_list(rty1), tps),
                  [&]() -> AlVal {
                    return al_or(
                      xa_trat_has_proj_p(al_nth(int64_t{4}, g), ctx),
                      [&]() -> AlVal {
                        return (!(al_is_null(xa_trmp_ret_only_set(al_nth(int64_t{10}, g), xa_trmp_ptys(ps, nullptr), ctx, nullptr))));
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
    return al_list(
      al_if(al_truthy(need_ty), [&]() { return al_list(al_sym("__xa_uniq"), nullptr, call, al_list(al_sym("quote"), rty1)); }, [&]() { return call; }),
      rty1,
      st
    );
  } else {
    const auto idents = xa_tr_cp_idents(tyargs, cps, hn, nullptr);
    [[maybe_unused]] const auto _im = xa_tr_chk_impls(cps, tyargs, ctx);
    [[maybe_unused]] const auto _mu = xa_trmp_chk_gcons(mu, eqs, benv, tps, ctx, hn);
    const auto effenv = xa_tref_spec_effenv(
      xa_nth_safe(int64_t{14}, g),
      xa_tref_bang_names(al_nth(int64_t{11}, g), nullptr),
      xa_trmp_spec_env(tyenv, ctx),
      hn,
      ctx
    );
    const auto rty1 = al_if((al_is_null(rty) || al_is_null(effenv)), [&]() { return rty; }, [&]() { return xa_tref_subst(rty, effenv); });
    const auto spec = xa_tr_spec_name(hn, xa_tr_cp_comps(tyargs, cps, hn, nullptr));
    const auto st1 = xa_tr_enqueue(hn, spec, idents, tyargs, nullptr, xa_trxu_gen_owner(hn, ctx), st);
    return al_list(al_cons(al_sym(spec), args), rty1, st1);
  }
}

/// Type parameters no parameter type mentions (return-only), as an AVL set: the only ones the expected type may
/// fix for a generic whose constraints are all single-parameter (Section 2.6.1 N = 1 parity).
[[nodiscard]] AlVal xa_trmp_ret_only_set(auto alltp, auto ptys, auto ctx, auto acc) {
  if (al_is_null(alltp)) {
    return acc;
  } else if (al_truthy(xa_trmp_mentions_p(ptys, al_head(alltp), ctx))) {
    return xa_trmp_ret_only_set(al_tail(alltp), ptys, ctx, acc);
  } else {
    return xa_trmp_ret_only_set(al_tail(alltp), ptys, ctx, xa_avl_put(al_head(alltp), true, acc));
  }
}

/// Closed in-scope constraints of a template or default copy: its unary bounds, its multi-parameter constraints
/// and the `dc:` constraints Pass A recorded for an inherited default method, under the supertrait closure.
[[nodiscard]] AlVal xa_trmp_scope_cons(auto fnlow, auto g, auto ctx) {
  const auto dc = xa_avl_get(al_cat("dc:", fnlow), ctx);
  return xa_trmp_close_cons(
    xa_append_fast(
      [&]() -> AlVal {
        if (al_is_null(g)) {
          return nullptr;
        } else {
          return xa_append_fast(
            xa_trmp_unary_cons(al_nth(int64_t{8}, g), nullptr),
            xa_nth_safe(int64_t{12}, g)
          );
        }
      }(),
      al_if(al_is_null(dc), [&]() { return nullptr; }, [&]() { return al_tail(dc); })
    ),
    ctx
  );
}

/// Puts one entry into a mode map only when its value is non-nil.
[[nodiscard]] AlVal xa_trmp_put_some(auto k, auto v, auto tps) {
  if (al_is_null(v)) {
    return tps;
  } else {
    return xa_avl_put(k, v, tps);
  }
}

/// Mode map of an ordinary definition: its name for diagnostics and, for an inherited default method, the
/// in-scope constraints of its impl (Section 2.6 step 3).
[[nodiscard]] AlVal xa_trmp_def_tps(auto fnlow, auto tps, auto ctx) {
  const auto dc = xa_avl_get(al_cat("dc:", fnlow), ctx);
  return xa_trmp_put_some(
    " ?cons",
    al_if(al_is_null(dc), [&]() { return nullptr; }, [&]() { return al_tail(dc); }),
    xa_avl_put(" ?fn", fnlow, tps)
  );
}

/// Equality constraints as `((normalized-projection-key . type) ...)`, the shape `xa-trat-skolemize` reads.
[[nodiscard]] AlVal xa_trmp_eq_keys(auto eqs, auto tps, auto ctx, auto acc) {
  if (al_is_null(eqs)) {
    return al_reverse(acc);
  } else {
    return xa_trmp_eq_keys(
      al_tail(eqs),
      tps,
      ctx,
      al_cons(al_cons(xa_tr_ty_key(xa_trmp_norm_prot(al_head(al_head(eqs)), tps, ctx)), al_tail(al_head(eqs))), acc)
    );
  }
}

/// Mode map of a template's abstract check copy: diagnostics name, in-scope constraints, equality constraints,
/// the synthetic parameters of its open projections (with their bounds) and a `" ?sub"` whose `" ?fix"` entry
/// skolemizes local annotations. Returns `(mode-map . synthetic-header-symbols)`.
[[nodiscard]] AlVal xa_trmp_chk_tps(auto fnlow, auto g, auto tps0, auto ctx) {
  const auto tps1 = xa_trmp_put_some(
    " ?cons",
    xa_trmp_scope_cons(fnlow, g, ctx),
    xa_avl_put(" ?fn", fnlow, tps0)
  );
  if (al_is_null(xa_sb_has_p(" ?hasat", ctx))) {
    return al_cons(tps1, nullptr);
  } else {
    const auto tps2 = xa_trmp_put_some(
      " ?eqs",
      xa_trmp_eq_keys(xa_nth_safe(int64_t{13}, g), tps1, ctx, nullptr),
      tps1
    );
    const auto projs = xa_trat_collect_projs(
      al_list(
        al_nth(int64_t{2}, g),
        al_nth(int64_t{4}, g),
        al_nth(int64_t{7}, g),
        xa_trmp_cons_projs(al_tail(xa_avl_get(" ?cons", tps1)), ctx, nullptr),
        xa_trmp_eq_rhs(xa_nth_safe(int64_t{13}, g), nullptr)
      ),
      tps2,
      ctx,
      nullptr,
      nullptr
    );
    const auto sk = xa_trat_add_skolems(xa_trmp_norm_list(projs, tps2, ctx, nullptr), tps2, ctx, nullptr);
    return al_cons(xa_avl_put(
      " ?sub",
      xa_avl_put(" ?fix", al_cons(ctx, al_head(sk)), nullptr),
      al_head(sk)
    ), al_tail(sk));
  }
}

/// Every projection `(Assoc T ...)` an in-scope constraint induces (one per associated type of its trait), so a
/// check copy declares a synthetic parameter for a projection a called method returns without the template ever
/// writing it.
[[nodiscard]] AlVal xa_trmp_cons_projs(auto cs, auto ctx, auto acc) {
  if (al_is_null(al_is_pair(cs))) {
    return acc;
  } else {
    const auto r = xa_trmp_trec(al_head(al_head(cs)), ctx);
    return xa_trmp_cons_projs(
      al_tail(cs),
      ctx,
      al_if(al_is_null(r), [&]() { return acc; }, [&]() { return xa_trmp_assoc_apps(xa_trmp_trec_assocs(r), al_tail(al_head(cs)), acc); })
    );
  }
}

/// `(assoc . args)` for each associated type declaration of a list.
[[nodiscard]] AlVal xa_trmp_assoc_apps(auto as, auto args, auto acc) {
  if (al_is_null(al_is_pair(as))) {
    return acc;
  } else {
    return xa_trmp_assoc_apps(
      al_tail(as),
      args,
      al_cons(al_cons(al_sym(al_head(al_head(as))), args), acc)
    );
  }
}

/// Right-hand sides of equality constraints `((projection . T) ...)`.
[[nodiscard]] AlVal xa_trmp_eq_rhs(auto eqs, auto acc) {
  if (al_is_null(al_is_pair(eqs))) {
    return acc;
  } else {
    return xa_trmp_eq_rhs(al_tail(eqs), al_cons(al_tail(al_head(eqs)), acc));
  }
}

/// Normalizes each type of a list, the type parameters of `tps` protected (`xa-trmp-norm-prot`).
[[nodiscard]] AlVal xa_trmp_norm_list(auto tys, auto tps, auto ctx, auto acc) {
  if (al_is_null(tys)) {
    return al_reverse(acc);
  } else {
    return xa_trmp_norm_list(
      al_tail(tys),
      tps,
      ctx,
      al_cons(xa_trmp_norm_prot(al_head(tys), tps, ctx), acc)
    );
  }
}

/// Normalizes a type's projections with every bound type parameter of `tps` protected: a parameter is hidden behind
/// a reserved placeholder while impls are selected, so `(Elem a)` over a generic `a` never resolves against the impl
/// of a declared type `A` (type names are case-insensitive), then restored.
[[nodiscard]] AlVal xa_trmp_norm_prot(auto ty, auto tps, auto ctx) {
  if (al_truthy(xa_tr_ty_open_p(ty, tps))) {
    return xa_trmp_tv_unhide(xa_trat_normalize(xa_trmp_tv_hide(ty, tps), ctx, nullptr));
  } else {
    return xa_trat_normalize(ty, ctx, nullptr);
  }
}

/// Reserved placeholder prefix of a protected type parameter (`__xat_` names are reserved to the compiler).
[[nodiscard]] AlVal xa_trmp_tv_pfx() {
  return "__xat_tv_";
}

/// Replaces each type parameter of `tps` inside a type by its placeholder; a `(struct X)` reference names a
/// declared type and is kept.
[[nodiscard]] AlVal xa_trmp_tv_hide(auto ty, auto tps) {
  if (al_is_null(ty)) {
    return ty;
  } else if (al_is_sym(ty)) {
    const auto s = al_str(ty);
    if ((al_len(s) > int64_t{0}) &&
      al_is_null(al_equal(al_at_c<0>(s), int64_t{32})) &&
      al_truthy(xa_sb_has_p(al_string_downcase(s), tps))) {
      return al_sym(al_cat(xa_trmp_tv_pfx(), s));
    } else {
      return ty;
    }
  } else if (al_truthy(xa_tr_struct_ref_p(ty))) {
    return ty;
  } else if (al_is_pair(ty)) {
    return al_cons(xa_trmp_tv_hide1(al_head(ty), tps), xa_trmp_tv_hide1(al_tail(ty), tps));
  } else {
    return ty;
  }
}

/// Indirection keeping `xa-trmp-tv-hide` free of non-tail direct self-recursion.
[[nodiscard]] AlVal xa_trmp_tv_hide1(auto ty, auto tps) {
  return xa_trmp_tv_hide(ty, tps);
}

/// Restores every placeholder of `xa-trmp-tv-hide` to its type parameter.
[[nodiscard]] AlVal xa_trmp_tv_unhide(auto ty) {
  if (al_is_null(ty)) {
    return ty;
  } else if (al_is_sym(ty)) {
    const auto s = al_str(ty);
    const auto n = al_len(xa_trmp_tv_pfx());
    if ((al_len(s) > n) && al_equal(al_sub(s, int64_t{0}, n), xa_trmp_tv_pfx())) {
      return al_sym(al_sub(s, n, al_len(s)));
    } else {
      return ty;
    }
  } else if (al_is_pair(ty)) {
    return al_cons(xa_trmp_tv_unhide1(al_head(ty)), xa_trmp_tv_unhide1(al_tail(ty)));
  } else {
    return ty;
  }
}

/// Indirection keeping `xa-trmp-tv-unhide` free of non-tail direct self-recursion.
[[nodiscard]] AlVal xa_trmp_tv_unhide1(auto ty) {
  return xa_trmp_tv_unhide(ty);
}

/// Fixes the projections of every declared parameter type of a binder list.
[[nodiscard]] AlVal xa_trmp_fix_params(auto ps, auto tps, auto ctx, auto acc) {
  if (al_is_null(al_is_pair(ps))) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    return xa_trmp_fix_params(
      al_tail(ps),
      tps,
      ctx,
      al_cons(al_if((al_is_pair(p) && al_is_pair(al_tail(p))), [&]() { return al_cons(al_head(p), al_cons(xa_trat_fix_ty(al_nth(int64_t{1}, p), tps, ctx), al_tail(al_tail(p)))); }, [&]() { return p; }), acc)
    );
  }
}

/// Substitution map of a specialization, with the `" ?fix"` entry normalizing the projections it exposes when
/// the program declares associated types.
[[nodiscard]] AlVal xa_trmp_spec_env(auto tyenv, auto ctx) {
  if (al_truthy(xa_sb_has_p(" ?hasat", ctx))) {
    return xa_avl_put(" ?fix", al_cons(ctx, nullptr), tyenv);
  } else {
    return tyenv;
  }
}

/// Mode map of a specialization's body: substitution, diagnostics name and in-scope constraints instantiated.
[[nodiscard]] AlVal xa_trmp_spec_tps(auto fnlow, auto g, auto tyenv, auto tps0, auto ctx) {
  return xa_trmp_put_some(
    " ?cons",
    xa_trmp_subst_cons(xa_trmp_scope_cons(fnlow, g, ctx), tyenv, nullptr),
    xa_avl_put(" ?fn", fnlow, xa_avl_put(" ?sub", tyenv, tps0))
  );
}

/// Instantiates the arguments of each constraint of a list at a substitution.
[[nodiscard]] AlVal xa_trmp_subst_cons(auto cs, auto env, auto acc) {
  if (al_is_null(cs)) {
    return al_reverse(acc);
  } else {
    return xa_trmp_subst_cons(
      al_tail(cs),
      env,
      al_cons(al_cons(al_head(al_head(cs)), xa_trmp_subst_all(al_tail(al_head(cs)), env, nullptr)), acc)
    );
  }
}

/// Substitutes every type of a list.
[[nodiscard]] AlVal xa_trmp_subst_all(auto tys, auto env, auto acc) {
  if (al_is_null(al_is_pair(tys))) {
    return al_reverse(acc);
  } else {
    return xa_trmp_subst_all(al_tail(tys), env, al_cons(xa_trat_subst_sub(al_head(tys), env), acc));
  }
}

/// Metadata record of a Wave-T15 trait the unit declares, from its validated trait table record.
[[nodiscard]] AlVal xa_trmp_meta2_trait(auto tlow, auto trec) {
  return xa_append_fast(
    al_list(
      al_sym("__xa_trait_meta2"),
      tlow,
      al_nth(int64_t{0}, trec),
      xa_trmp_trec_tps(trec),
      xa_trmp_meta2_methods(al_nth(int64_t{2}, trec), nullptr),
      xa_trmp_trec_smaps(trec),
      xa_trmp_meta2_assocs(xa_trmp_trec_assocs(trec), nullptr),
      xa_trmp_defaulted(al_nth(int64_t{2}, trec), nullptr)
    ),
    xa_tref_meta2_trait_slot(trec)
  );
}

/// Method tuples of a meta2 trait record (the contract slot always present).
[[nodiscard]] AlVal xa_trmp_meta2_methods(auto recs, auto acc) {
  if (al_is_null(recs)) {
    return al_reverse(acc);
  } else {
    const auto r = al_head(recs);
    return xa_trmp_meta2_methods(
      al_tail(recs),
      al_cons(al_list(
        al_nth(int64_t{1}, r),
        xa_tr_meta_params(al_nth(int64_t{2}, r), nullptr),
        al_nth(int64_t{3}, r),
        al_nth(int64_t{4}, r),
        xa_nth_safe(int64_t{6}, r)
      ), acc)
    );
  }
}

/// Associated type tuples `("<assoc>" ("<bound>" ...))` of a meta2 trait record.
[[nodiscard]] AlVal xa_trmp_meta2_assocs(auto as, auto acc) {
  if (al_is_null(as)) {
    return al_reverse(acc);
  } else {
    return xa_trmp_meta2_assocs(
      al_tail(as),
      al_cons(al_list(al_head(al_head(as)), al_nth(int64_t{2}, al_head(as))), acc)
    );
  }
}

/// Names of the methods of a trait that carry a default body.
[[nodiscard]] AlVal xa_trmp_defaulted(auto recs, auto acc) {
  if (al_is_null(recs)) {
    return al_reverse(acc);
  } else if (al_is_null(xa_nth_safe(int64_t{7}, al_head(recs)))) {
    return xa_trmp_defaulted(al_tail(recs), acc);
  } else {
    return xa_trmp_defaulted(al_tail(recs), al_cons(al_nth(int64_t{0}, al_head(recs)), acc));
  }
}

/// Tests whether an impl form publishes a meta2 record: several target positions, an associated type binding, a
/// bare-variable position, a Wave-T15 trait known to this unit, or a Wave-T18 effect slot. The last test reads the
/// impl form alone, so an effectful impl of a trait a sibling unit declares keeps its effects in the interface
/// instead of the effect-free Wave-T11 record, which importers would read as pure.
[[nodiscard]] AlVal xa_trmp_meta2_impl_p(auto f, auto ctx) {
  const auto h = xa_trmp_impl_hdr(f);
  const auto trec = al_if((al_is_pair(h) && al_is_sym(al_head(h)) && (!al_is_null(al_head(h)))), [&]() { return xa_trmp_trec(al_string_downcase(al_str(al_head(h))), ctx); }, [&]() { return nullptr; });
  return al_and(
    al_is_pair(h),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(al_tail(h)),
        [&]() -> AlVal {
          return al_or(
            al_is_pair(al_tail(al_tail(h))),
            [&]() -> AlVal {
              return al_or(
                al_and(trec, [&]() -> AlVal { return xa_trmp_mp_trec_p(trec); }),
                [&]() -> AlVal {
                  return al_or(
                    xa_trmp_has_assoc_p(al_if(al_truthy(xa_trmp_pimpl_form_p(f)), [&]() { return al_tail(al_tail(al_tail(f))); }, [&]() { return al_tail(al_tail(f)); })),
                    [&]() -> AlVal {
                      return al_or(
                        al_and(xa_trmp_pimpl_form_p(f), [&]() -> AlVal { return al_is_sym(al_nth(int64_t{1}, h)); }),
                        [&]() -> AlVal {
                          return al_is_pair(xa_tref_meta2_impl_slot(f));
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

/// Declaration-only discovery of one impl's record (`xa-xif-discover-traits-impls`): patterns, published method
/// names, variable constraints and associated type bindings, read from the impl form alone (no trait or type
/// reference is resolved, so a sibling's trait or type stays a plain name).
[[nodiscard]] AlVal xa_trmp_meta2_impl(auto f, auto ctx) {
  const auto pimpl = xa_trmp_pimpl_form_p(f);
  const auto h = xa_trmp_impl_hdr(f);
  const auto tlow = al_string_downcase(al_str(al_head(h)));
  const auto ivars = al_if(al_truthy(pimpl), [&]() { return xa_trmp_iface_ivars(xa_tref_pimpl_tparams(al_nth(int64_t{1}, f)), nullptr); }, [&]() { return nullptr; });
  const auto ivs = xa_trmp_cars(ivars, nullptr);
  const auto pats = xa_trmp_iface_pats(al_tail(h), ivs, nullptr);
  const auto comp = al_if(al_truthy(pimpl), [&]() { return xa_trmp_iface_pcomp(pats, nullptr); }, [&]() { return xa_trmp_tuple_comp(al_tail(h), nullptr); });
  const auto body = al_if(al_truthy(pimpl), [&]() { return al_tail(al_tail(al_tail(f))); }, [&]() { return al_tail(al_tail(f)); });
  const auto sa = xa_trmp_split_assocs(body, nullptr, nullptr);
  if (al_is_null(comp)) {
    return nullptr;
  } else {
    return xa_append_fast(
      al_list(
        al_sym("__xa_impl_meta2"),
        tlow,
        pats,
        xa_trmp_iface_inh_methods(
          xa_trmp_iface_methods(al_tail(sa), tlow, comp, pimpl, nullptr),
          tlow,
          comp,
          pimpl,
          ctx
        ),
        ivars,
        xa_trmp_iface_binds(al_head(sa), nullptr)
      ),
      xa_tref_meta2_impl_slot(f)
    );
  }
}

/// A concrete impl's published method list extended with the trait's defaulted methods the impl inherits (their
/// helpers are compiled in this unit too); a parameterized impl's inherited methods are per-instance templates.
[[nodiscard]] AlVal xa_trmp_iface_inh_methods(auto ms, auto tlow, auto comp, auto pimpl, auto ctx) {
  const auto r = al_if(al_truthy(pimpl), [&]() { return nullptr; }, [&]() { return xa_trmp_trec(tlow, ctx); });
  if (al_is_null(r)) {
    return ms;
  } else {
    return xa_trmp_inh_loop(xa_trmp_defaulted(al_nth(int64_t{2}, r), nullptr), ms, tlow, comp, ms);
  }
}

/// Appends `(name helper)` for each defaulted method name the method list lacks.
[[nodiscard]] AlVal xa_trmp_inh_loop(auto dfs, auto ms, auto tlow, auto comp, auto acc) {
  if (al_is_null(al_is_pair(dfs))) {
    return acc;
  } else if (al_truthy(xa_trmp_ms_has_p(xa_tr_base_name(al_head(dfs)), ms))) {
    return xa_trmp_inh_loop(al_tail(dfs), ms, tlow, comp, acc);
  } else {
    return xa_trmp_inh_loop(
      al_tail(dfs),
      ms,
      tlow,
      comp,
      xa_append_fast(
        acc,
        al_list(
          al_list(
            xa_tr_base_name(al_head(dfs)),
            xa_tr_impl_name_c(tlow, comp, xa_tr_base_name(al_head(dfs)))
          )
        )
      )
    );
  }
}

/// Tests whether a published method list names a method.
[[nodiscard]] AlVal xa_trmp_ms_has_p(auto nm, auto ms) {
  if (al_is_null(al_is_pair(ms))) {
    return nullptr;
  } else if (al_equal(al_head(al_head(ms)), nm)) {
    return true;
  } else {
    return xa_trmp_ms_has_p(nm, al_tail(ms));
  }
}

/// Interface `def`s of a unit's impls plus, for each concrete Wave-T15 impl of a trait declared in the same unit,
/// one `def` per defaulted method it inherits, at its helper name with the trait's parameters instantiated at the
/// impl's targets, so a sibling calling an inherited method links against a published `S` stub.
[[nodiscard]] AlVal xa_trmp_iface_add_inherited(auto forms, auto defs) {
  return xa_trmp_inh_defs(forms, forms, defs);
}

/// Walk of `xa-trmp-iface-add-inherited`.
[[nodiscard]] AlVal xa_trmp_inh_defs(auto fs, auto forms, auto acc) {
  if (al_is_null(al_is_pair(fs))) {
    return acc;
  } else {
    const auto f = al_head(fs);
    const auto ok = al_and(
      xa_trm_impl_form_p(f),
      [&]() -> AlVal {
        return al_and(
          xa_trmp_iface_mp_impl_p(f),
          [&]() -> AlVal {
            return al_is_null(xa_trmp_pimpl_form_p(f));
          }
        );
      }
    );
    const auto h = al_if(al_truthy(ok), [&]() { return xa_trmp_impl_hdr(f); }, [&]() { return nullptr; });
    const auto tf = al_if((al_truthy(h) && al_is_sym(al_head(h))), [&]() { return xa_trmp_find_trait_form(al_string_downcase(al_str(al_head(h))), forms); }, [&]() { return nullptr; });
    return xa_trmp_inh_defs(
      al_tail(fs),
      forms,
      al_if(al_is_null(tf), [&]() { return acc; }, [&]() { return xa_append_fast(acc, xa_trmp_inh_stubs(f, h, tf)); })
    );
  }
}

/// The `(trait ...)` form of a unit declaring a trait, or nil.
[[nodiscard]] AlVal xa_trmp_find_trait_form(auto tlow, auto fs) {
  if (al_is_null(al_is_pair(fs))) {
    return nullptr;
  } else if (al_is_pair(al_head(fs)) &&
    al_is_sym(al_head(al_head(fs))) &&
    al_equal(al_string_downcase(al_str(al_head(al_head(fs)))), "trait") &&
    al_is_pair(al_tail(al_head(fs))) &&
    al_is_pair(al_nth(int64_t{1}, al_head(fs))) &&
    al_is_sym(al_head(al_nth(int64_t{1}, al_head(fs)))) &&
    al_equal(al_string_downcase(al_str(al_head(al_nth(int64_t{1}, al_head(fs))))), tlow)) {
    return al_head(fs);
  } else {
    return xa_trmp_find_trait_form(tlow, al_tail(fs));
  }
}

/// Inherited-method `def`s of one concrete impl `f` (header `h`) of the trait form `tf`: the trait's parameters and
/// the impl's `(:type Assoc T)` bindings are both substituted, so a stub never names an associated type, and the
/// trait's effect parameters are instantiated at the impl's effect arguments (`xa-tref-sig-tail`).
[[nodiscard]] AlVal xa_trmp_inh_stubs(auto f, auto h, auto tf) {
  const auto tlow = al_string_downcase(al_str(al_head(h)));
  const auto comp = xa_trmp_tuple_comp(al_tail(h), nullptr);
  const auto env0 = xa_trmp_zip_avl(
    xa_tr_lows(xa_tref_hdr_types(al_tail(al_nth(int64_t{1}, tf)), nullptr), nullptr),
    al_tail(h),
    nullptr
  );
  const auto env = xa_trmp_bind_env(
    xa_trmp_iface_binds(
      al_head(xa_trmp_split_assocs(al_tail(al_tail(f)), nullptr, nullptr)),
      nullptr
    ),
    env0
  );
  const auto have = xa_trmp_iface_methods(al_tail(al_tail(f)), tlow, comp, nullptr, nullptr);
  const auto sg = xa_trxu_impl_sigma(f, xa_tref_hdr_evars(al_tail(al_nth(int64_t{1}, tf)), nullptr));
  if (al_is_null(comp)) {
    return nullptr;
  } else {
    return xa_trmp_inh_stub_loop(al_tail(al_tail(tf)), have, tlow, comp, env, sg, nullptr);
  }
}

/// Adds each `("<assoc>" T)` binding to a substitution under its lowercase name and its unqualified base name.
[[nodiscard]] AlVal xa_trmp_bind_env(auto bs, auto env) {
  if (al_is_null(bs)) {
    return env;
  } else {
    return xa_trmp_bind_env(
      al_tail(bs),
      xa_avl_put(
        xa_tr_base_name(al_head(al_head(bs))),
        al_nth(int64_t{1}, al_head(bs)),
        xa_avl_put(al_head(al_head(bs)), al_nth(int64_t{1}, al_head(bs)), env)
      )
    );
  }
}

/// One `def` per default member of a trait body the impl does not define.
[[nodiscard]] AlVal xa_trmp_inh_stub_loop(auto ms, auto have, auto tlow, auto comp, auto env, auto sg, auto acc) {
  if (al_is_null(al_is_pair(ms))) {
    return al_reverse(acc);
  } else {
    const auto d = al_head(ms);
    const auto nm = [&]() -> AlVal {
      if (al_is_pair(d) &&
        al_is_sym(al_head(d)) &&
        al_truthy(xa_proper_list_p(d)) &&
        al_is_pair(al_tail(d)) &&
        al_is_pair(al_tail(al_tail(d))) &&
        al_truthy(xa_trm_def_head_p(al_string_downcase(al_str(al_head(d)))))) {
        return xa_tr_base_name(al_string_downcase(al_str(xa_def_hdr_name(al_nth(int64_t{1}, d)))));
      } else {
        return nullptr;
      }
    }();
    return xa_trmp_inh_stub_loop(
      al_tail(ms),
      have,
      tlow,
      comp,
      env,
      sg,
      al_if((al_is_null(nm) || al_truthy(xa_trmp_ms_has_p(nm, have))), [&]() { return acc; }, [&]() { return al_cons(al_cons(al_sym("def"), al_cons(al_sym(xa_tr_impl_name_c(tlow, comp, nm)), xa_tref_sig_tail(xa_tr_subst_env(al_tail(al_tail(d)), env), sg))), acc); })
    );
  }
}

/// `("<var>" "<trait>" ...)` entries of an impl's variable declarations, lowercased.
[[nodiscard]] AlVal xa_trmp_iface_ivars(auto ps, auto acc) {
  if (al_is_null(al_is_pair(ps))) {
    return al_reverse(acc);
  } else if (al_is_sym(al_head(ps)) && (!al_is_null(al_head(ps)))) {
    return xa_trmp_iface_ivars(
      al_tail(ps),
      al_cons(al_list(al_string_downcase(al_str(al_head(ps)))), acc)
    );
  } else if (al_is_pair(al_head(ps)) &&
    al_truthy(xa_proper_list_p(al_head(ps))) &&
    al_is_sym(al_head(al_head(ps)))) {
    return xa_trmp_iface_ivars(al_tail(ps), al_cons(xa_tr_lows(al_head(ps), nullptr), acc));
  } else {
    return xa_trmp_iface_ivars(al_tail(ps), acc);
  }
}

/// Published patterns of an impl's targets: a variable symbol, a `(ctor var ...)` list, or a concrete key string.
[[nodiscard]] AlVal xa_trmp_iface_pats(auto tys, auto ivs, auto acc) {
  if (al_is_null(al_is_pair(tys))) {
    return al_reverse(acc);
  } else {
    const auto ty = al_head(tys);
    const auto nm = xa_tr_tyname(ty);
    return xa_trmp_iface_pats(
      al_tail(tys),
      ivs,
      al_cons([&]() -> AlVal {
        if (al_truthy(nm) && al_truthy(xa_str_in_list_p(nm, ivs))) {
          return al_sym(nm);
        } else if (al_is_pair(ty) && al_is_pair(ivs) && al_is_sym(al_head(ty))) {
          return xa_tr_syms(xa_tr_lows(ty, nullptr), nullptr);
        } else {
          return xa_tr_ty_key(ty);
        }
      }(), acc)
    );
  }
}

/// Mangled component of published patterns, the parameterized-impl naming contract.
[[nodiscard]] AlVal xa_trmp_iface_pcomp(auto pats, auto acc) {
  if (al_is_null(pats)) {
    return acc;
  } else {
    const auto p = al_head(pats);
    const auto c = [&]() -> AlVal {
      if (al_is_str(p)) {
        return xa_tr_zenc(p);
      } else if (al_is_pair(p)) {
        return xa_tr_zenc(al_str(al_head(p)));
      } else {
        return "zv";
      }
    }();
    return xa_trmp_iface_pcomp(
      al_tail(pats),
      al_if(al_is_null(acc), [&]() { return c; }, [&]() { return al_cat(acc, al_cat("__", c)); })
    );
  }
}

/// `("<method>" "<mangled>")` pairs of the methods an impl block defines.
[[nodiscard]] AlVal xa_trmp_iface_methods(auto ds, auto tlow, auto comp, auto pimpl, auto acc) {
  if (al_is_null(al_is_pair(ds))) {
    return al_reverse(acc);
  } else {
    const auto d = al_head(ds);
    const auto nm = [&]() -> AlVal {
      if (al_is_pair(d) &&
        al_is_sym(al_head(d)) &&
        al_is_pair(al_tail(d)) &&
        al_is_sym(al_nth(int64_t{1}, d)) &&
        (!(al_is_null(al_nth(int64_t{1}, d)))) &&
        al_truthy(xa_trm_def_head_p(al_string_downcase(al_str(al_head(d)))))) {
        return xa_tr_base_name(al_string_downcase(al_str(al_nth(int64_t{1}, d))));
      } else {
        return nullptr;
      }
    }();
    return xa_trmp_iface_methods(
      al_tail(ds),
      tlow,
      comp,
      pimpl,
      [&]() -> AlVal {
        if (al_is_null(nm)) {
          return acc;
        } else {
          return al_cons(al_list(
            nm,
            al_if(al_truthy(pimpl), [&]() { return xa_tr_bimpl_name(tlow, comp, nm); }, [&]() { return xa_tr_impl_name_c(tlow, comp, nm); })
          ), acc);
        }
      }()
    );
  }
}

/// `("<assoc>" <type>)` pairs of an impl's associated type bindings.
[[nodiscard]] AlVal xa_trmp_iface_binds(auto es, auto acc) {
  if (al_is_null(es)) {
    return al_reverse(acc);
  } else if (al_truthy(xa_proper_list_p(al_head(es))) &&
    al_equal(xa_list_len(al_head(es)), int64_t{3}) &&
    al_is_sym(al_nth(int64_t{1}, al_head(es)))) {
    return xa_trmp_iface_binds(
      al_tail(es),
      al_cons(al_list(
        al_string_downcase(al_str(al_nth(int64_t{1}, al_head(es)))),
        al_nth(int64_t{2}, al_head(es))
      ), acc)
    );
  } else {
    return xa_trmp_iface_binds(al_tail(es), acc);
  }
}

/// Metadata record of one impl form: meta2 when it qualifies, else the Wave-T11 record.
[[nodiscard]] AlVal xa_trmp_impl_meta_any(auto f, auto hdr, auto ctx) {
  if (al_truthy(xa_trmp_meta2_impl_p(f, ctx))) {
    return xa_trmp_meta2_impl(f, ctx);
  } else {
    return xa_tr_impl_any_meta(f, hdr);
  }
}

/// Metadata record of one trait the unit declares: meta2 for a Wave-T15 trait, else the Wave-T11 record.
[[nodiscard]] AlVal xa_trmp_trait_meta_any(auto tlow, auto ctx) {
  const auto trec = xa_trmp_trec(tlow, ctx);
  if (al_truthy(trec) && al_truthy(xa_trmp_mp_trec_p(trec))) {
    return xa_trmp_meta2_trait(tlow, trec);
  } else {
    return xa_tr_trait_meta(tlow, ctx);
  }
}

/// Tests whether a metadata list carries a meta2 record.
[[nodiscard]] AlVal xa_trmp_has_meta2_p(auto ms) {
  if (al_is_null(al_is_pair(ms))) {
    return nullptr;
  } else if (al_is_pair(al_head(ms)) &&
    al_is_sym(al_head(al_head(ms))) &&
    al_truthy(xa_str_in(
      al_string_downcase(al_str(al_head(al_head(ms)))),
      "__xa_trait_meta2",
      "__xa_impl_meta2"
    ))) {
    return true;
  } else {
    return xa_trmp_has_meta2_p(al_tail(ms));
  }
}

/// Rebuilds a Wave-T15 trait record (and its member names) from a sibling unit's `__xa_trait_meta2` record. The
/// defaulted-method list rides in slot 7: those bodies are unit-local, so an impl here must define each of them.
[[nodiscard]] AlVal xa_trmp_seed_trait2(auto f, auto ctx) {
  const auto tlow = al_nth(int64_t{1}, f);
  const auto tps = al_nth(int64_t{3}, f);
  const auto recs = xa_trmp_seed_methods2(al_nth(int64_t{4}, f), tps, nullptr);
  const auto smaps = al_nth(int64_t{5}, f);
  const auto assocs = xa_trmp_seed_assocs(al_nth(int64_t{6}, f), nullptr);
  const auto rec = xa_tref_trec_with_eff(
    al_list(
      al_nth(int64_t{2}, f),
      al_head(tps),
      recs,
      xa_trmp_ident_names(smaps, xa_list_len(tps), nullptr),
      tps,
      smaps,
      assocs,
      al_nth(int64_t{7}, f)
    ),
    al_if(al_is_pair(xa_nth_safe(int64_t{8}, f)), [&]() { return al_tail(al_nth(int64_t{8}, f)); }, [&]() { return nullptr; })
  );
  return xa_trat_add_names(
    assocs,
    tlow,
    xa_tr_add_methods(recs, tlow, xa_avl_put(al_cat("t:", tlow), rec, ctx))
  );
}

/// Method records of a seeded meta2 trait.
[[nodiscard]] AlVal xa_trmp_seed_methods2(auto ms, auto tps, auto acc) {
  if (al_is_null(ms)) {
    return al_reverse(acc);
  } else {
    const auto m = al_head(ms);
    const auto ps = xa_tr_seed_params(al_nth(int64_t{1}, m), nullptr);
    return xa_trmp_seed_methods2(
      al_tail(ms),
      tps,
      al_cons(al_list(
        al_string_downcase(al_nth(int64_t{0}, m)),
        al_nth(int64_t{0}, m),
        ps,
        al_nth(int64_t{2}, m),
        al_nth(int64_t{3}, m),
        xa_tr_disp_idx(ps, al_head(tps), int64_t{0}),
        xa_nth_safe(int64_t{4}, m),
        nullptr,
        nullptr
      ), acc)
    );
  }
}

/// Associated type declarations of a seeded meta2 trait.
[[nodiscard]] AlVal xa_trmp_seed_assocs(auto as, auto acc) {
  if (al_is_null(as)) {
    return al_reverse(acc);
  } else {
    return xa_trmp_seed_assocs(
      al_tail(as),
      al_cons(al_list(al_head(al_head(as)), al_head(al_head(as)), al_nth(int64_t{1}, al_head(as))), acc)
    );
  }
}

/// Internal pattern of one published pattern.
[[nodiscard]] AlVal xa_trmp_unpub_pat(auto p) {
  if (al_is_str(p)) {
    return al_list(al_sym("c"), al_sym(p));
  } else if (al_is_pair(p)) {
    return al_cons(al_sym("k"), xa_tr_lows(p, nullptr));
  } else {
    return al_list(al_sym("v"), al_string_downcase(al_str(p)));
  }
}

/// Internal patterns of a published pattern list.
[[nodiscard]] AlVal xa_trmp_unpub_pats(auto ps, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    return xa_trmp_unpub_pats(al_tail(ps), al_cons(xa_trmp_unpub_pat(al_head(ps)), acc));
  }
}

/// Target type expression one published pattern stands for (display and component computation).
[[nodiscard]] AlVal xa_trmp_pat_type(auto p) {
  if (al_is_str(p)) {
    return al_sym(p);
  } else if (al_is_pair(p)) {
    return p;
  } else {
    return p;
  }
}

/// Display tuple of published patterns.
[[nodiscard]] AlVal xa_trmp_pat_types(auto ps, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    return xa_trmp_pat_types(al_tail(ps), al_cons(xa_trmp_pat_type(al_head(ps)), acc));
  }
}

/// Registers a sibling unit's `__xa_impl_meta2` record: a concrete tuple dispatches like a local impl (its
/// helpers named by the shared contract), a parameterized one is recorded for coherence and rejected at
/// instantiation, since its templates are not published; both join the local overlap check.
[[nodiscard]] AlVal xa_trmp_seed_impl2(auto f, auto ctx) {
  const auto tlow = al_nth(int64_t{1}, f);
  const auto trec = xa_trmp_trec(tlow, ctx);
  const auto pats = xa_trmp_unpub_pats(al_nth(int64_t{2}, f), nullptr);
  const auto tys = xa_trmp_pat_types(al_nth(int64_t{2}, f), nullptr);
  const auto tydisp = al_if(al_is_null(al_tail(tys)), [&]() { return xa_tr_ty_show(al_head(tys)); }, [&]() { return xa_trmp_tuple_show(tys); });
  const auto binds = xa_trmp_seed_binds(al_nth(int64_t{5}, f), nullptr);
  const auto ctx1 = xa_tref_seed_impl(f, tlow, trec, pats, tys, xa_trmp_note_ip(tlow, pats, tydisp, ctx));
  if (al_is_null(trec)) {
    return ctx1;
  } else if (al_is_pair(al_nth(int64_t{4}, f))) {
    return xa_trmp_reg_pimpl(
      al_list(
        tlow,
        al_nth(int64_t{0}, trec),
        pats,
        tys,
        tydisp,
        xa_trmp_seed_ivars(al_nth(int64_t{4}, f), nullptr),
        binds,
        nullptr
      ),
      ctx1
    );
  } else {
    const auto ident = xa_trmp_tuple_ident(tys);
    return xa_avl_put(
      al_cat("ab:", xa_tr_k2(tlow, ident)),
      binds,
      xa_tr_reg_impl_methods(
        al_nth(int64_t{2}, trec),
        tlow,
        ident,
        xa_trmp_tuple_comp(tys, nullptr),
        xa_avl_put(al_cat("i:", xa_tr_k2(tlow, ident)), tydisp, ctx1)
      )
    );
  }
}

/// Lowercase supertrait names of one `:super` spec: a bare name, an applied `(Eq a)` header, or a list of applied
/// headers `((Convert a b) (Convert b a))`, prepended to `acc` (interface triggers).
[[nodiscard]] AlVal xa_trmp_super_spec_names(auto sp, auto acc) {
  if (al_is_sym(sp) && (!al_is_null(sp))) {
    return al_cons(al_string_downcase(al_str(sp)), acc);
  } else if (al_is_pair(sp) && al_is_sym(al_head(sp)) && (!al_is_null(al_head(sp)))) {
    return al_cons(al_string_downcase(al_str(al_head(sp))), acc);
  } else if (al_is_pair(sp) && al_is_pair(al_head(sp))) {
    return xa_trmp_super_spec_list(sp, acc);
  } else {
    return acc;
  }
}

/// Names of each applied header of a supertrait list.
[[nodiscard]] AlVal xa_trmp_super_spec_list(auto es, auto acc) {
  if (al_is_null(al_is_pair(es))) {
    return acc;
  } else if (al_is_pair(al_head(es)) &&
    al_is_sym(al_head(al_head(es))) &&
    (!al_is_null(al_head(al_head(es))))) {
    return xa_trmp_super_spec_list(
      al_tail(es),
      al_cons(al_string_downcase(al_str(al_head(al_head(es)))), acc)
    );
  } else {
    return xa_trmp_super_spec_list(al_tail(es), acc);
  }
}

/// An old-shape `__xa_impl_meta` record of a sibling (published before the sibling saw the trait's record) for a
/// Wave-T15 trait still joins that trait's overlap and supertrait target list.
[[nodiscard]] AlVal xa_trmp_seed_note_old(auto f, auto trec, auto ctx) {
  if (al_truthy(xa_trmp_mp_trec_p(trec))) {
    return xa_trmp_note_ip(
      al_nth(int64_t{1}, f),
      al_list(al_list(al_sym("c"), al_sym(al_nth(int64_t{2}, f)))),
      al_nth(int64_t{2}, f),
      ctx
    );
  } else {
    return ctx;
  }
}

/// `((var trait-disp ...) ...)` declarations of a seeded parameterized impl.
[[nodiscard]] AlVal xa_trmp_seed_ivars(auto es, auto acc) {
  if (al_is_null(es)) {
    return al_reverse(acc);
  } else {
    return xa_trmp_seed_ivars(
      al_tail(es),
      al_cons(al_cons(al_head(al_head(es)), al_tail(al_head(es))), acc)
    );
  }
}

/// `((assoc . type) ...)` bindings of a seeded impl.
[[nodiscard]] AlVal xa_trmp_seed_binds(auto es, auto acc) {
  if (al_is_null(es)) {
    return al_reverse(acc);
  } else {
    return xa_trmp_seed_binds(
      al_tail(es),
      al_cons(al_cons(al_head(al_head(es)), al_nth(int64_t{1}, al_head(es))), acc)
    );
  }
}

/// Fails when a call would instantiate a parameterized impl seeded from a sibling unit that published no template
/// (`__xa_pimpl_meta`) for it, with the sibling's refusal reason when it recorded one.
[[nodiscard]] AlVal xa_trmp_chk_not_seeded(auto rec, auto tdisp, auto tlow, auto ctx) {
  if (al_is_null(al_nth(int64_t{4}, rec))) {
    const auto why = xa_trxu_pimpl_refusal(
      tlow,
      xa_trmp_patterns_comp(al_nth(int64_t{0}, rec), nullptr),
      ctx
    );
    if (al_truthy(why)) {
      return xa_trxu_refused(tdisp, al_nth(int64_t{2}, rec), why);
    } else {
      throw std::runtime_error(al_str(al_cat("Type error: ", al_cat(tdisp, al_cat(" ", al_cat(al_nth(int64_t{2}, rec), " from a sibling unit is a template; instantiating it here needs template transport"))))));
    }
  } else {
    return true;
  }
}

/// Cross-unit default rule: an impl of a seeded trait defines every defaulted method itself unless the trait's unit
/// published the default (`__xa_tdef_meta`, inherited through `xa-trxu-inherit-x`).
[[nodiscard]] AlVal xa_trmp_chk_seeded_defaults(auto dl, auto seen, auto tdisp, auto tlow, auto ctx) {
  if (al_is_null(al_is_pair(dl))) {
    return true;
  } else if (al_truthy(xa_sb_has_p(al_head(dl), seen)) ||
    al_truthy(xa_trxu_tdef_known_p(tlow, al_head(dl), ctx)) ||
    al_truthy(xa_sb_has_p(al_cat("tdn:", xa_tr_k2(tlow, xa_tr_base_name(al_head(dl)))), ctx))) {
    return xa_trmp_chk_seeded_defaults(al_tail(dl), seen, tdisp, tlow, ctx);
  } else {
    throw std::runtime_error(al_str(al_cat("Impl error: default method ", al_cat(al_head(dl), al_cat(" of trait ", al_cat(tdisp, " is defined in another unit; define it in this impl"))))));
  }
}

