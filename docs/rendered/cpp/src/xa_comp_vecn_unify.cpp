// [Alien pure view (cpp) | 89 fns, 0 structs | 0 effectful]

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
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}

[[nodiscard]] AlVal xa_vlu_subst_work_n(auto slot, auto subst, auto depth);
[[nodiscard]] AlVal xa_vlu_subst_terms(auto ts, auto subst, auto depth, auto acc);
[[nodiscard]] AlVal xa_vlu_fresh_terms(auto ts, auto tmap, auto uvmap, auto gid, auto wacc);
[[nodiscard]] AlVal xa_vlu_inst_poly_terms(auto ts, auto min_gid, auto uvmap, auto gid, auto wacc);
[[nodiscard]] AlVal xa_vlu_terms_uv_ge_p(auto ts, auto min_gid);
[[nodiscard]] AlVal xa_vlu_terms_uv_in_p(auto ts, auto uvset);
[[nodiscard]] AlVal xa_vlu_tmap_names_loop(auto ks, auto tmap, auto acc);
[[nodiscard]] AlVal xa_vlu_has_vn_loop(auto stk, auto subst, auto n);
[[nodiscard]] AlVal xa_vlu_widen_vn_eval(auto t0, auto uvset, auto kstk);
[[nodiscard]] AlVal xa_vlu_widen_vn_cont(auto val, auto uvset, auto kstk);
[[nodiscard]] AlVal xa_vlu_ret_or_facts(auto ms, auto acc);
[[nodiscard]] AlVal xa_vlu_tx_absorb_terms(auto ts, auto abs);
[[nodiscard]] AlVal xa_vlu_tx_absorb_loop(auto stk, auto subst, auto abs, auto n);
[[nodiscard]] AlVal xa_vlu_abs_merge_ks(auto ks, auto dst);
[[nodiscard]] AlVal xa_vlu_le_eval(auto expr, auto env, auto state, auto subst, auto depth, auto nodes, auto kstk);
[[nodiscard]] AlVal xa_vlu_le_cont(auto w, auto env, auto state, auto subst, auto depth, auto nodes, auto kstk);
[[nodiscard]] AlVal xa_vlu_vec_info(auto t0, auto subst);
[[nodiscard]] AlVal xa_vlu_tuple_elem(auto es, auto subst);
[[nodiscard]] AlVal xa_vlu_tuple_elem_loop(auto es, auto e0, auto subst);
[[nodiscard]] AlVal xa_vlu_push_chk_elem(auto fam, auto elem, auto empty0, auto tx, auto state, auto dyn);
[[nodiscard]] AlVal xa_vlu_tp_operands(auto hn, auto argc, auto arg_vals, auto subst);
[[nodiscard]] AlVal xa_vlu_tp_neg_chk(auto hn, auto tps, auto state, auto dyn);

/// Expands a length slot under `subst` into a bounded work form `(list c0 terms)`
/// for solving and canonicalization; returns `nil` on budget overflow or unknown `nil`.
[[nodiscard]] AlVal xa_vlu_subst_work(auto slot, auto subst) {
  return xa_vlu_subst_work_n(slot, subst, int64_t{16});
}

/// Depth-bounded worker of `xa-vlu-subst-work` following flexible variable chains safely.
[[nodiscard]] AlVal xa_vlu_subst_work_n(auto slot, auto subst, auto depth) {
  if (al_is_null(slot) || (depth <= int64_t{0})) {
    return nullptr;
  } else if (al_truthy(xa_vecn_int_lit_p(slot))) {
    if (al_truthy(xa_vlin_in_bound_p(slot, int64_t{1073741824}))) {
      return al_list(slot, nullptr);
    } else {
      return nullptr;
    }
  } else if (al_truthy(xa_vecn_len_rigid_p(slot))) {
    return al_list(int64_t{0}, al_list(al_cons(slot, int64_t{1})));
  } else if (al_truthy(xa_vecn_len_var_p(slot))) {
    const auto d = xa_gtyp_deref(slot, subst);
    if (al_is_null(d)) {
      return nullptr;
    } else if (al_truthy(xa_vecn_len_var_p(d))) {
      return al_list(int64_t{0}, al_list(al_cons(d, int64_t{1})));
    } else {
      return xa_vlu_subst_work_n(d, subst, (depth - int64_t{1}));
    }
  } else if (al_truthy(xa_vlin_p(slot))) {
    const auto c0 = al_nth(int64_t{1}, slot);
    if (al_truthy(xa_vlin_in_bound_p(c0, int64_t{1073741824}))) {
      return xa_vlu_subst_terms(
        al_nth(int64_t{2}, slot),
        subst,
        (depth - int64_t{1}),
        al_list(c0, nullptr)
      );
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Accumulates substituted linear terms into a work form using intermediate work arithmetic.
[[nodiscard]] AlVal xa_vlu_subst_terms(auto ts, auto subst, auto depth, auto acc) {
  if (al_is_null(acc)) {
    return nullptr;
  } else if (al_is_null(ts)) {
    return acc;
  } else {
    const auto it = al_head(ts);
    const auto vw = xa_vlu_subst_work_n(al_head(it), subst, depth);
    const auto sw = xa_vlin_work_scale(vw, al_tail(it));
    return xa_vlu_subst_terms(al_tail(ts), subst, depth, xa_vlin_work_add(acc, sw));
  }
}

/// Dereferences any canonical length slot under `subst`, folding bound variables inside `"lin"`
/// and returning `nil` if a length variable resolved to `any` or overflowed the canonical bound.
[[nodiscard]] AlVal xa_vlu_deref_len(auto l, auto subst) {
  if (al_truthy(xa_vecn_int_lit_p(l))) {
    return l;
  } else if (al_truthy(xa_vecn_len_rigid_p(l))) {
    return l;
  } else if (al_truthy(xa_vecn_len_var_p(l))) {
    const auto d = xa_gtyp_deref(l, subst);
    if (al_is_null(d)) {
      return nullptr;
    } else if (al_truthy(xa_vlin_p(d))) {
      return xa_vlin_work_slot(xa_vlu_subst_work(d, subst));
    } else {
      return d;
    }
  } else if (al_truthy(xa_vlin_p(l))) {
    return xa_vlin_work_slot(xa_vlu_subst_work(l, subst));
  } else {
    return l;
  }
}

/// Refreshes every variable inside a `"lin"` slot via `tmap` and `uvmap`, returning `(slot uvmap gid)`.
[[nodiscard]] AlVal xa_vlu_fresh_len(auto l, auto tmap, auto uvmap, auto gid) {
  return xa_vlu_fresh_terms(
    al_nth(int64_t{2}, l),
    tmap,
    uvmap,
    gid,
    al_list(al_nth(int64_t{1}, l), nullptr)
  );
}

/// Worker of `xa-vlu-fresh-len` threading `uvmap`, `gid`, and the accumulated work form.
[[nodiscard]] AlVal xa_vlu_fresh_terms(auto ts, auto tmap, auto uvmap, auto gid, auto wacc) {
  if (al_is_null(wacc)) {
    return al_list(nullptr, uvmap, gid);
  } else if (al_is_null(ts)) {
    return al_list(xa_vlin_work_slot(wacc), uvmap, gid);
  } else {
    const auto it = al_head(ts);
    const auto fr = xa_vecn_fresh_len(al_head(it), tmap, uvmap, gid);
    const auto fw = xa_vlin_parts(al_nth(int64_t{0}, fr));
    const auto sw = xa_vlin_work_scale(fw, al_tail(it));
    return xa_vlu_fresh_terms(
      al_tail(ts),
      tmap,
      al_nth(int64_t{1}, fr),
      al_nth(int64_t{2}, fr),
      xa_vlin_work_add(wacc, sw)
    );
  }
}

/// Instantiates lambda-local length UVs (`uid >= min_gid`) inside an atomic or compound length slot.
[[nodiscard]] AlVal xa_vlu_inst_poly_len(auto l, auto min_gid, auto uvmap, auto gid) {
  if (al_truthy(xa_vecn_len_var_p(l)) && (al_nth(int64_t{1}, l) >= min_gid)) {
    const auto uk = al_str(al_nth(int64_t{1}, l));
    const auto uh = xa_avl_get(uk, uvmap);
    if (!al_is_null(uh)) {
      return al_list(al_tail(uh), uvmap, gid);
    } else {
      const auto nv = al_list("uv", gid);
      return al_list(nv, xa_avl_put(uk, nv, uvmap), (gid + int64_t{1}));
    }
  } else if (al_truthy(xa_vlin_p(l))) {
    return xa_vlu_inst_poly_terms(
      al_nth(int64_t{2}, l),
      min_gid,
      uvmap,
      gid,
      al_list(al_nth(int64_t{1}, l), nullptr)
    );
  } else {
    return al_list(l, uvmap, gid);
  }
}

/// Worker of `xa-vlu-inst-poly-len` over `"lin"` coefficient terms.
[[nodiscard]] AlVal xa_vlu_inst_poly_terms(auto ts, auto min_gid, auto uvmap, auto gid, auto wacc) {
  if (al_is_null(wacc)) {
    return al_list(nullptr, uvmap, gid);
  } else if (al_is_null(ts)) {
    return al_list(xa_vlin_work_slot(wacc), uvmap, gid);
  } else {
    const auto it = al_head(ts);
    const auto ir = xa_vlu_inst_poly_len(al_head(it), min_gid, uvmap, gid);
    const auto sw = xa_vlin_work_scale(xa_vlin_parts(al_nth(int64_t{0}, ir)), al_tail(it));
    return xa_vlu_inst_poly_terms(
      al_tail(ts),
      min_gid,
      al_nth(int64_t{1}, ir),
      al_nth(int64_t{2}, ir),
      xa_vlin_work_add(wacc, sw)
    );
  }
}

/// Tests whether a length slot contains any unbound flexible variable with `uid >= min_gid`.
[[nodiscard]] AlVal xa_vlu_len_has_uv_ge_p(auto l, auto min_gid, auto subst) {
  const auto d = xa_vlu_deref_len(l, subst);
  if (al_truthy(xa_vecn_len_var_p(d))) {
    return (al_nth(int64_t{1}, d) >= min_gid);
  } else if (al_truthy(xa_vlin_p(d))) {
    return xa_vlu_terms_uv_ge_p(al_nth(int64_t{2}, d), min_gid);
  } else {
    return nullptr;
  }
}

/// Worker of `xa-vlu-len-has-uv-ge-p` scanning canonical `"lin"` terms.
[[nodiscard]] AlVal xa_vlu_terms_uv_ge_p(auto ts, auto min_gid) {
  if (al_is_null(ts)) {
    return nullptr;
  } else if (al_truthy(xa_vecn_len_var_p(al_head(al_head(ts)))) &&
    (al_nth(int64_t{1}, al_head(al_head(ts))) >= min_gid)) {
    return true;
  } else {
    return xa_vlu_terms_uv_ge_p(al_tail(ts), min_gid);
  }
}

/// Tests whether a length slot mentions any flexible variable whose id string is in `uvset`.
[[nodiscard]] AlVal xa_vlu_len_has_uv_in_p(auto l, auto uvset) {
  if (al_is_null(uvset)) {
    return nullptr;
  } else if (al_truthy(xa_vecn_len_var_p(l))) {
    return (!(al_is_null(xa_sb_has_p(al_str(al_nth(int64_t{1}, l)), uvset))));
  } else if (al_truthy(xa_vlin_p(l))) {
    return xa_vlu_terms_uv_in_p(al_nth(int64_t{2}, l), uvset);
  } else {
    return nullptr;
  }
}

/// Worker of `xa-vlu-len-has-uv-in-p` scanning `"lin"` terms.
[[nodiscard]] AlVal xa_vlu_terms_uv_in_p(auto ts, auto uvset) {
  if (al_is_null(ts)) {
    return nullptr;
  } else if (al_truthy(xa_vecn_len_var_p(al_head(al_head(ts)))) &&
    (!(al_is_null(xa_sb_has_p(al_str(al_nth(int64_t{1}, al_head(al_head(ts)))), uvset))))) {
    return true;
  } else {
    return xa_vlu_terms_uv_in_p(al_tail(ts), uvset);
  }
}

/// Pushes every variable term of a `"lin"` alist onto an explicit traversal stack.
[[nodiscard]] AlVal xa_vlu_push_vars(auto ts, auto rem) {
  if (al_is_null(ts)) {
    return rem;
  } else {
    return xa_vlu_push_vars(al_tail(ts), al_cons(al_head(al_head(ts)), rem));
  }
}

/// Records `uv-key -> param-name` entries from a call's `tmap` for C4/C5/C6 diagnostic spelling.
[[nodiscard]] AlVal xa_vlu_tmap_names(auto tmap, auto acc) {
  if (al_is_null(tmap)) {
    return acc;
  } else {
    return xa_vlu_tmap_names_loop(al_map_keys(tmap), tmap, acc);
  }
}

/// Worker of `xa-vlu-tmap-names` iterating over `tmap` keys.
[[nodiscard]] AlVal xa_vlu_tmap_names_loop(auto ks, auto tmap, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto nm = al_head(ks);
    const auto v = al_get(tmap, nm);
    return xa_vlu_tmap_names_loop(
      al_tail(ks),
      tmap,
      al_if(al_truthy(xa_vecn_len_var_p(v)), [&]() { return xa_avl_put(xa_gtyp_uv_key(al_nth(int64_t{1}, v)), xa_gtyp_lr_plain(nm), acc); }, [&]() { return acc; })
    );
  }
}

/// Merges `tmap` length display names into `subst`'s `" ?vlnames"` map when `tmap` is non-empty.
[[nodiscard]] AlVal xa_vlu_note_tmap_names(auto tmap, auto subst) {
  if (al_is_null(tmap)) {
    return subst;
  } else {
    const auto nm = xa_vlu_tmap_names(
      tmap,
      al_if(al_is_null(subst), [&]() { return nullptr; }, [&]() { return al_get(subst, " ?vlnames"); })
    );
    if (al_is_null(nm)) {
      return subst;
    } else {
      return xa_avl_put(" ?vlnames", nm, subst);
    }
  }
}

/// Looks up the diagnostic display name of a flexible variable, falling back to `"_"`.
[[nodiscard]] AlVal xa_vlu_uv_disp_name(auto u, auto names) {
  const auto hit = al_if(al_is_null(names), [&]() { return nullptr; }, [&]() { return xa_avl_get(xa_gtyp_uv_key(al_nth(int64_t{1}, u)), names); });
  if (!al_is_null(hit)) {
    return al_tail(hit);
  } else {
    return "_";
  }
}

/// Replaces flexible variables inside a `"lin"` term list with their display strings for printing.
[[nodiscard]] AlVal xa_vlu_map_disp_terms(auto ts, auto names, auto acc) {
  if (al_is_null(ts)) {
    return al_reverse(acc);
  } else {
    const auto it = al_head(ts);
    const auto v = al_head(it);
    const auto nv = [&]() -> AlVal {
      if (al_truthy(xa_vecn_len_var_p(v))) {
        return xa_vlu_uv_disp_name(v, names);
      } else if (al_truthy(xa_vecn_len_rigid_p(v))) {
        return al_nth(int64_t{1}, v);
      } else {
        return v;
      }
    }();
    return xa_vlu_map_disp_terms(al_tail(ts), names, al_cons(al_cons(nv, al_tail(it)), acc));
  }
}

/// Formats a canonical length slot for user diagnostics, preserving signed ints and named variables.
[[nodiscard]] AlVal xa_vlu_fmt_slot(auto slot, auto names) {
  if (al_is_null(slot)) {
    return "_";
  } else if (al_truthy(xa_vecn_int_lit_p(slot))) {
    return al_str(slot);
  } else if (al_truthy(xa_vecn_len_rigid_p(slot))) {
    return al_nth(int64_t{1}, slot);
  } else if (al_truthy(xa_vecn_len_var_p(slot))) {
    return xa_vlu_uv_disp_name(slot, names);
  } else if (al_truthy(xa_vlin_p(slot))) {
    const auto mapped = xa_vlu_map_disp_terms(al_nth(int64_t{2}, slot), names, nullptr);
    return xa_vlin_fmt_user(al_list("lin", al_nth(int64_t{1}, slot), mapped));
  } else {
    return al_str(slot);
  }
}

/// Formats a length slot after dereferencing under `subst`, keeping `_` for unbound flexible vars
/// to preserve Wave-T12 argument diagnostics while printing `"lin"` slots in user-facing form.
[[nodiscard]] AlVal xa_vlu_fmt_len(auto l, auto subst) {
  return xa_vlu_fmt_slot(xa_vlu_deref_len(l, subst), nullptr);
}

/// Tests whether a generic type term contains any `"vn"` length-indexed vector (bounded explicit stack).
[[nodiscard]] AlVal xa_vlu_type_has_vn_p(auto tp, auto subst) {
  return xa_vlu_has_vn_loop(al_list(tp), subst, int64_t{0});
}

/// Worker of `xa-vlu-type-has-vn-p` walking compound generic type constructors.
[[nodiscard]] AlVal xa_vlu_has_vn_loop(auto stk, auto subst, auto n) {
  if (al_is_null(stk) || (n > int64_t{256})) {
    return nullptr;
  } else {
    const auto t0 = xa_gtyp_deref(al_head(stk), subst);
    const auto rem = al_tail(stk);
    const auto n1 = (n + int64_t{1});
    if (!al_is_pair(t0)) {
      return xa_vlu_has_vn_loop(rem, subst, n1);
    } else if (al_equal(al_head(t0), "vn")) {
      return true;
    } else if (al_equal(al_head(t0), "g") || al_equal(al_head(t0), "m")) {
      return xa_vlu_has_vn_loop(xa_rev_prepend(al_nth(int64_t{2}, t0), rem), subst, n1);
    } else if (al_equal(al_head(t0), "fn")) {
      return xa_vlu_has_vn_loop(
        al_cons(al_nth(int64_t{2}, t0), xa_rev_prepend(al_nth(int64_t{1}, t0), rem)),
        subst,
        n1
      );
    } else if (al_equal(al_head(t0), "or") || al_equal(al_head(t0), "values")) {
      return xa_vlu_has_vn_loop(xa_rev_prepend(al_nth(int64_t{1}, t0), rem), subst, n1);
    } else if (al_equal(al_head(t0), "?")) {
      return xa_vlu_has_vn_loop(al_cons(al_nth(int64_t{1}, t0), rem), subst, n1);
    } else if (al_equal(al_head(t0), "u")) {
      return xa_vlu_has_vn_loop(
        al_cons(al_nth(int64_t{1}, t0), al_cons(al_nth(int64_t{2}, t0), rem)),
        subst,
        n1
      );
    } else {
      return xa_vlu_has_vn_loop(rem, subst, n1);
    }
  }
}

/// Widens any `"vn"` in a call result `r0` whose length still mentions an unbound UV from `terms`,
/// so an expected return type at the caller can never bind or invent a callee length variable.
[[nodiscard]] AlVal xa_vlu_widen_call_ret(auto r0, auto terms) {
  if (!al_is_pair(r0)) {
    return r0;
  } else {
    const auto uvset = xa_gtyp_collect_uvs_loop(terms, nullptr);
    if (al_is_null(uvset)) {
      return r0;
    } else {
      return xa_vlu_widen_vn_eval(r0, uvset, nullptr);
    }
  }
}

/// Explicit-stack walker widening only `"vn"` slots whose length contains a UV in `uvset`.
[[nodiscard]] AlVal xa_vlu_widen_vn_eval(auto t0, auto uvset, auto kstk) {
  if (!al_is_pair(t0)) {
    return xa_vlu_widen_vn_cont(t0, uvset, kstk);
  } else if (al_equal(al_head(t0), "vn")) {
    const auto len0 = al_if(al_truthy(xa_vlu_len_has_uv_in_p(al_nth(int64_t{3}, t0), uvset)), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{3}, t0); });
    return xa_vlu_widen_vn_eval(
      al_nth(int64_t{2}, t0),
      uvset,
      al_cons(al_list(int64_t{10}, al_nth(int64_t{1}, t0), len0, xa_nth_safe(int64_t{4}, t0)), kstk)
    );
  } else if (al_equal(al_head(t0), "g") || al_equal(al_head(t0), "m")) {
    const auto as = al_nth(int64_t{2}, t0);
    if (al_is_null(as)) {
      return xa_vlu_widen_vn_cont(t0, uvset, kstk);
    } else {
      return xa_vlu_widen_vn_eval(
        al_head(as),
        uvset,
        al_cons(al_list(int64_t{0}, al_head(t0), al_nth(int64_t{1}, t0), nullptr, al_tail(as)), kstk)
      );
    }
  } else if (al_equal(al_head(t0), "fn")) {
    const auto ps = al_nth(int64_t{1}, t0);
    const auto rt = al_nth(int64_t{2}, t0);
    const auto ef = xa_gtyp_fn_eff(t0);
    if (al_is_null(ps)) {
      return xa_vlu_widen_vn_eval(rt, uvset, al_cons(al_list(int64_t{2}, nullptr, ef), kstk));
    } else {
      return xa_vlu_widen_vn_eval(
        al_head(ps),
        uvset,
        al_cons(al_list(int64_t{1}, nullptr, al_tail(ps), rt, ef), kstk)
      );
    }
  } else if (al_equal(al_head(t0), "values")) {
    const auto ts = al_nth(int64_t{1}, t0);
    if (al_is_null(ts)) {
      return xa_vlu_widen_vn_cont(t0, uvset, kstk);
    } else {
      return xa_vlu_widen_vn_eval(
        al_head(ts),
        uvset,
        al_cons(al_list(int64_t{5}, nullptr, al_tail(ts), xa_nth_safe(int64_t{2}, t0)), kstk)
      );
    }
  } else if (al_equal(al_head(t0), "?")) {
    return xa_vlu_widen_vn_eval(al_nth(int64_t{1}, t0), uvset, al_cons(al_list(int64_t{6}), kstk));
  } else if (al_truthy(xa_gtyp_or_p(t0))) {
    const auto ms = al_nth(int64_t{1}, t0);
    return xa_vlu_widen_vn_eval(
      al_head(ms),
      uvset,
      al_cons(al_list(int64_t{9}, nullptr, al_tail(ms), xa_nth_safe(int64_t{2}, t0)), kstk)
    );
  } else if (al_equal(al_head(t0), "u")) {
    return xa_vlu_widen_vn_eval(
      al_nth(int64_t{1}, t0),
      uvset,
      al_cons(al_list(int64_t{3}, al_nth(int64_t{2}, t0)), kstk)
    );
  } else {
    return xa_vlu_widen_vn_cont(t0, uvset, kstk);
  }
}

/// Continuation dispatcher for `xa-vlu-widen-vn-eval`.
[[nodiscard]] AlVal xa_vlu_widen_vn_cont(auto val, auto uvset, auto kstk) {
  if (al_is_null(kstk)) {
    return val;
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    const auto kind = al_head(fr);
    if (al_equal(kind, int64_t{0})) {
      const auto ndone = al_cons(val, al_nth(int64_t{3}, fr));
      const auto rest = al_nth(int64_t{4}, fr);
      if (al_is_null(rest)) {
        return xa_vlu_widen_vn_cont(
          al_list(al_nth(int64_t{1}, fr), al_nth(int64_t{2}, fr), al_reverse(ndone)),
          uvset,
          rem
        );
      } else {
        return xa_vlu_widen_vn_eval(
          al_head(rest),
          uvset,
          al_cons(al_list(
            int64_t{0},
            al_nth(int64_t{1}, fr),
            al_nth(int64_t{2}, fr),
            ndone,
            al_tail(rest)
          ), rem)
        );
      }
    } else if (al_equal(kind, int64_t{1})) {
      const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
      const auto rest = al_nth(int64_t{2}, fr);
      if (al_is_null(rest)) {
        return xa_vlu_widen_vn_eval(
          al_nth(int64_t{3}, fr),
          uvset,
          al_cons(al_list(int64_t{2}, al_reverse(ndone), al_nth(int64_t{4}, fr)), rem)
        );
      } else {
        return xa_vlu_widen_vn_eval(
          al_head(rest),
          uvset,
          al_cons(al_list(
            int64_t{1},
            ndone,
            al_tail(rest),
            al_nth(int64_t{3}, fr),
            al_nth(int64_t{4}, fr)
          ), rem)
        );
      }
    } else if (al_equal(kind, int64_t{2})) {
      return xa_vlu_widen_vn_cont(
        xa_gtyp_mk_fn(al_nth(int64_t{1}, fr), val, al_nth(int64_t{2}, fr)),
        uvset,
        rem
      );
    } else if (al_equal(kind, int64_t{3})) {
      return xa_vlu_widen_vn_eval(
        al_nth(int64_t{1}, fr),
        uvset,
        al_cons(al_list(int64_t{4}, val), rem)
      );
    } else if (al_equal(kind, int64_t{4})) {
      return xa_vlu_widen_vn_cont(al_list("u", al_nth(int64_t{1}, fr), val), uvset, rem);
    } else if (al_equal(kind, int64_t{5})) {
      const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
      const auto rest = al_nth(int64_t{2}, fr);
      const auto expl = al_nth(int64_t{3}, fr);
      if (al_is_null(rest)) {
        return xa_vlu_widen_vn_cont(
          al_if(al_truthy(expl), [&]() { return al_list("values", al_reverse(ndone), true); }, [&]() { return al_list("values", al_reverse(ndone)); }),
          uvset,
          rem
        );
      } else {
        return xa_vlu_widen_vn_eval(
          al_head(rest),
          uvset,
          al_cons(al_list(int64_t{5}, ndone, al_tail(rest), expl), rem)
        );
      }
    } else if (al_equal(kind, int64_t{9})) {
      const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
      const auto rest = al_nth(int64_t{2}, fr);
      const auto inf = al_nth(int64_t{3}, fr);
      if (al_is_null(rest)) {
        return xa_vlu_widen_vn_cont(xa_gtyp_mk_or_k(al_reverse(ndone), inf), uvset, rem);
      } else {
        return xa_vlu_widen_vn_eval(
          al_head(rest),
          uvset,
          al_cons(al_list(int64_t{9}, ndone, al_tail(rest), inf), rem)
        );
      }
    } else if (al_equal(kind, int64_t{10})) {
      return xa_vlu_widen_vn_cont(
        [&]() -> AlVal {
          if (al_is_null(al_nth(int64_t{2}, fr))) {
            if (al_equal(al_nth(int64_t{1}, fr), "vec")) {
              return al_list("g", "vec", al_list(val));
            } else {
              return al_nth(int64_t{1}, fr);
            }
          } else {
            return xa_gtyp_mk_vn_k(
              al_nth(int64_t{1}, fr),
              val,
              al_nth(int64_t{2}, fr),
              al_nth(int64_t{3}, fr)
            );
          }
        }(),
        uvset,
        rem
      );
    } else {
      return xa_vlu_widen_vn_cont(xa_gtyp_mk_opt(val), uvset, rem);
    }
  }
}

/// Returns the list of non-negativity length facts established by the enclosing function's entry guards.
[[nodiscard]] AlVal xa_vlu_facts(auto subst) {
  if (al_is_null(subst)) {
    return nullptr;
  } else {
    return al_get(subst, " ?vlfacts");
  }
}

/// Adds `l` to `acc` only when it is a compound length whose non-negativity is not already syntactic.
[[nodiscard]] AlVal xa_vlu_add_fact(auto l, auto acc) {
  if (al_truthy(xa_vlin_p(l)) && al_is_null(xa_vlin_nonneg_syn_p(l))) {
    return al_cons(l, acc);
  } else {
    return acc;
  }
}

/// Collects guaranteed non-negativity facts from top-level non-nullable `"vn"` parameter types.
[[nodiscard]] AlVal xa_vlu_param_facts(auto pts, auto acc) {
  if (al_is_null(pts)) {
    return acc;
  } else {
    const auto p = al_head(pts);
    return xa_vlu_param_facts(
      al_tail(pts),
      al_if(al_truthy(xa_gtyp_vn_p(p)), [&]() { return xa_vlu_add_fact(al_nth(int64_t{3}, p), acc); }, [&]() { return acc; })
    );
  }
}

/// Collects guaranteed non-negativity facts from a function's return type (guarded at entry).
[[nodiscard]] AlVal xa_vlu_ret_facts(auto ret, auto acc) {
  if (al_truthy(xa_gtyp_vn_p(ret))) {
    return xa_vlu_add_fact(al_nth(int64_t{3}, ret), acc);
  } else if (al_is_pair(ret) && al_equal(al_head(ret), "?")) {
    return xa_vlu_ret_facts(al_nth(int64_t{1}, ret), acc);
  } else if (al_truthy(xa_gtyp_or_p(ret))) {
    return xa_vlu_ret_or_facts(al_nth(int64_t{1}, ret), acc);
  } else {
    return acc;
  }
}

/// Collects guaranteed non-negativity facts from every `"vn"` member of a union return type.
[[nodiscard]] AlVal xa_vlu_ret_or_facts(auto ms, auto acc) {
  if (al_is_null(ms)) {
    return acc;
  } else {
    return xa_vlu_ret_or_facts(al_tail(ms), xa_vlu_ret_facts(al_head(ms), acc));
  }
}

/// Attaches the enclosing definition's entry-guarded length facts to `dyn` under `" ?vlfacts"`.
[[nodiscard]] AlVal xa_vlu_with_facts(auto dyn, auto ptypes, auto ret) {
  const auto fs = xa_vlu_ret_facts(ret, xa_vlu_param_facts(ptypes, nullptr));
  if (al_is_null(fs)) {
    return dyn;
  } else {
    return al_cons(xa_avl_put(" ?vlfacts", fs, al_head(dyn)), al_tail(dyn));
  }
}

/// Opens a new call-level length transaction on `dyn`, saving any outer transaction for restoration.
[[nodiscard]] AlVal xa_vlu_tx_open(auto dyn) {
  const auto s0 = al_head(dyn);
  const auto outer = al_if(al_is_null(s0), [&]() { return nullptr; }, [&]() { return al_get(s0, " ?vltx"); });
  return al_cons(xa_avl_put(" ?vltx", al_list(nullptr, nullptr, outer, nullptr), s0), al_tail(dyn));
}

/// Restores the outer transaction slot after a transaction finishes or rolls back.
[[nodiscard]] AlVal xa_vlu_tx_restore(auto subst, auto outer) {
  return xa_avl_put(" ?vltx", outer, subst);
}

/// Records one length equation `(actual expected)` into the active transaction in `subst`.
[[nodiscard]] AlVal xa_vlu_tx_add(auto l1, auto l2, auto subst) {
  const auto tx = al_get(subst, " ?vltx");
  return xa_avl_put(
    " ?vltx",
    al_list(
      al_cons(al_list(l1, l2), al_nth(int64_t{0}, tx)),
      al_nth(int64_t{1}, tx),
      al_nth(int64_t{2}, tx),
      al_nth(int64_t{3}, tx)
    ),
    subst
  );
}

/// Marks every flexible variable inside length slot `l` as absorbed by a gradual argument.
[[nodiscard]] AlVal xa_vlu_tx_absorb_len(auto l, auto abs) {
  if (al_truthy(xa_vecn_len_var_p(l))) {
    return xa_avl_put(xa_gtyp_uv_key(al_nth(int64_t{1}, l)), true, abs);
  } else if (al_truthy(xa_vlin_p(l))) {
    return xa_vlu_tx_absorb_terms(al_nth(int64_t{2}, l), abs);
  } else {
    return abs;
  }
}

/// Worker of `xa-vlu-tx-absorb-len` over `"lin"` terms.
[[nodiscard]] AlVal xa_vlu_tx_absorb_terms(auto ts, auto abs) {
  if (al_is_null(ts)) {
    return abs;
  } else {
    return xa_vlu_tx_absorb_terms(al_tail(ts), xa_vlu_tx_absorb_len(al_head(al_head(ts)), abs));
  }
}

/// Marks flexible length variables inside a single length slot `l` as absorbed when a tx is active.
[[nodiscard]] AlVal xa_vlu_tx_absorb_slot(auto l, auto subst) {
  const auto tx = al_if(al_is_null(subst), [&]() { return nullptr; }, [&]() { return al_get(subst, " ?vltx"); });
  if (al_is_null(tx)) {
    return subst;
  } else {
    const auto abs1 = xa_vlu_tx_absorb_len(xa_vlu_deref_len(l, subst), al_nth(int64_t{1}, tx));
    return xa_avl_put(
      " ?vltx",
      al_list(al_nth(int64_t{0}, tx), abs1, al_nth(int64_t{2}, tx), al_nth(int64_t{3}, tx)),
      subst
    );
  }
}

/// Marks every flexible length variable in `tk` as absorbed when a length transaction is active.
[[nodiscard]] AlVal xa_vlu_tx_absorb_type(auto tk, auto subst) {
  const auto tx = al_if(al_is_null(subst), [&]() { return nullptr; }, [&]() { return al_get(subst, " ?vltx"); });
  if (al_is_null(tx)) {
    return subst;
  } else {
    const auto abs1 = xa_vlu_tx_absorb_loop(al_list(tk), subst, al_nth(int64_t{1}, tx), int64_t{0});
    return xa_avl_put(
      " ?vltx",
      al_list(al_nth(int64_t{0}, tx), abs1, al_nth(int64_t{2}, tx), al_nth(int64_t{3}, tx)),
      subst
    );
  }
}

/// Explicit-stack walker recording all `"vn"` length variables inside a skipped gradual parameter type.
[[nodiscard]] AlVal xa_vlu_tx_absorb_loop(auto stk, auto subst, auto abs, auto n) {
  if (al_is_null(stk) || (n > int64_t{256})) {
    return abs;
  } else {
    const auto t0 = xa_gtyp_deref(al_head(stk), subst);
    const auto rem = al_tail(stk);
    const auto n1 = (n + int64_t{1});
    if (!al_is_pair(t0)) {
      return xa_vlu_tx_absorb_loop(rem, subst, abs, n1);
    } else if (al_equal(al_head(t0), "vn")) {
      return xa_vlu_tx_absorb_loop(
        al_cons(al_nth(int64_t{2}, t0), rem),
        subst,
        xa_vlu_tx_absorb_len(xa_vlu_deref_len(al_nth(int64_t{3}, t0), subst), abs),
        n1
      );
    } else if (al_equal(al_head(t0), "g") || al_equal(al_head(t0), "m")) {
      return xa_vlu_tx_absorb_loop(xa_rev_prepend(al_nth(int64_t{2}, t0), rem), subst, abs, n1);
    } else if (al_equal(al_head(t0), "fn")) {
      return xa_vlu_tx_absorb_loop(
        al_cons(al_nth(int64_t{2}, t0), xa_rev_prepend(al_nth(int64_t{1}, t0), rem)),
        subst,
        abs,
        n1
      );
    } else if (al_equal(al_head(t0), "or") || al_equal(al_head(t0), "values")) {
      return xa_vlu_tx_absorb_loop(xa_rev_prepend(al_nth(int64_t{1}, t0), rem), subst, abs, n1);
    } else if (al_equal(al_head(t0), "?")) {
      return xa_vlu_tx_absorb_loop(al_cons(al_nth(int64_t{1}, t0), rem), subst, abs, n1);
    } else if (al_equal(al_head(t0), "u")) {
      return xa_vlu_tx_absorb_loop(
        al_cons(al_nth(int64_t{1}, t0), al_cons(al_nth(int64_t{2}, t0), rem)),
        subst,
        abs,
        n1
      );
    } else {
      return xa_vlu_tx_absorb_loop(rem, subst, abs, n1);
    }
  }
}

/// Exact integer division of signed `x` by positive `d > 0`, returning `nil` when `d` does not divide `x`.
[[nodiscard]] AlVal xa_vlu_div_exact(auto x, auto d) {
  if (al_equal(x, int64_t{0})) {
    return int64_t{0};
  } else if (x > int64_t{0}) {
    const auto q = al_div(x, d);
    if (al_equal((q * d), x)) {
      return q;
    } else {
      return nullptr;
    }
  } else {
    const auto ax = (int64_t{0} - x);
    const auto q = al_div(ax, d);
    if (al_equal((q * d), ax)) {
      return (int64_t{0} - q);
    } else {
      return nullptr;
    }
  }
}

/// Divides every coefficient in `ts` by positive `d > 0`, returning `(t . quotients)` or `nil`.
[[nodiscard]] AlVal xa_vlu_div_terms(auto ts, auto d, auto acc) {
  if (al_is_null(ts)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto it = al_head(ts);
    const auto q = xa_vlu_div_exact(al_tail(it), d);
    if (al_is_null(q)) {
      return nullptr;
    } else {
      return xa_vlu_div_terms(al_tail(ts), d, al_cons(al_cons(al_head(it), q), acc));
    }
  }
}

/// Partitions work-form terms into `(flex-terms . rigid-terms)`.
[[nodiscard]] AlVal xa_vlu_split_flex(auto ts, auto flex, auto rest) {
  if (al_is_null(ts)) {
    return al_cons(al_reverse(flex), al_reverse(rest));
  } else {
    const auto it = al_head(ts);
    if (al_truthy(xa_vecn_len_var_p(al_head(it)))) {
      return xa_vlu_split_flex(al_tail(ts), al_cons(it, flex), rest);
    } else {
      return xa_vlu_split_flex(al_tail(ts), flex, al_cons(it, rest));
    }
  }
}

/// Solves `a * u + (c0 + rest) = 0` for the single unbound flexible variable `u`, enforcing
/// exact divisibility, canonical bounds, and non-negativity under `facts`.
[[nodiscard]] AlVal xa_vlu_solve_one_var(auto c0, auto u, auto a, auto rest, auto facts) {
  const auto d = al_if((a > int64_t{0}), [&]() { return a; }, [&]() { return (int64_t{0} - a); });
  const auto rhs = xa_vlin_work_scale(al_list(c0, rest), ((a > int64_t{0}) ? int64_t{-1} : int64_t{1}));
  const auto qc = al_if(al_is_null(rhs), [&]() { return nullptr; }, [&]() { return xa_vlu_div_exact(al_head(rhs), d); });
  const auto qt = al_if(al_is_null(qc), [&]() { return nullptr; }, [&]() { return xa_vlu_div_terms(al_nth(int64_t{1}, rhs), d, nullptr); });
  if (al_is_null(rhs)) {
    return al_list(al_sym("budget"));
  } else if (al_is_null(qc) || al_is_null(qt)) {
    return al_list(al_sym("mismatch"));
  } else {
    const auto sol = xa_vlin_work_slot(al_list(qc, al_tail(qt)));
    if (al_is_null(sol)) {
      return al_list(al_sym("budget"));
    } else if (al_truthy(xa_vlin_nonneg_p(sol, facts))) {
      return al_list(al_sym("bind"), u, sol);
    } else {
      return al_list(al_sym("neg"), sol, u);
    }
  }
}

/// Runs one elimination pass over pending equations, binding every 1-variable equation found.
[[nodiscard]] AlVal xa_vlu_solve_pass(auto eqs, auto subst, auto facts, auto rem, auto prog) {
  if (al_is_null(eqs)) {
    return al_list(al_sym("pass"), subst, al_reverse(rem), prog);
  } else {
    const auto eq0 = al_head(eqs);
    const auto l1 = al_nth(int64_t{0}, eq0);
    const auto l2 = al_nth(int64_t{1}, eq0);
    const auto w1 = xa_vlu_subst_work(l1, subst);
    const auto w2 = xa_vlu_subst_work(l2, subst);
    const auto diff = al_if((al_truthy(w1) && al_truthy(w2)), [&]() { return xa_vlin_work_add(w1, xa_vlin_work_scale(w2, int64_t{-1})); }, [&]() { return nullptr; });
    if (al_is_null(diff)) {
      return al_list(al_sym("budget"), l1, l2);
    } else {
      const auto sp = xa_vlu_split_flex(al_nth(int64_t{1}, diff), nullptr, nullptr);
      const auto fl = al_head(sp);
      const auto rg = al_tail(sp);
      const auto c0 = al_head(diff);
      if (al_is_null(fl)) {
        if (al_equal(c0, int64_t{0}) && al_is_null(rg)) {
          return xa_vlu_solve_pass(al_tail(eqs), subst, facts, rem, prog);
        } else {
          const auto s1 = xa_vlin_work_slot(w1);
          const auto s2 = xa_vlin_work_slot(w2);
          return al_list(
            al_sym("mismatch"),
            al_if(al_is_null(s1), [&]() { return l1; }, [&]() { return s1; }),
            al_if(al_is_null(s2), [&]() { return l2; }, [&]() { return s2; })
          );
        }
      } else if (al_is_null(al_tail(fl))) {
        const auto u = al_head(al_head(fl));
        const auto a = al_tail(al_head(fl));
        const auto sr = xa_vlu_solve_one_var(c0, u, a, rg, facts);
        const auto tag = al_head(sr);
        if (al_eq(tag, al_sym("bind"))) {
          return xa_vlu_solve_pass(
            al_tail(eqs),
            xa_vecn_bind_len(al_nth(int64_t{1}, sr), al_nth(int64_t{2}, sr), subst),
            facts,
            rem,
            true
          );
        } else if (al_eq(tag, al_sym("neg"))) {
          return al_list(al_sym("neg"), al_nth(int64_t{1}, sr), al_nth(int64_t{2}, sr));
        } else {
          const auto s1 = xa_vlin_work_slot(w1);
          const auto s2 = xa_vlin_work_slot(w2);
          return al_list(
            tag,
            al_if(al_is_null(s1), [&]() { return l1; }, [&]() { return s1; }),
            al_if(al_is_null(s2), [&]() { return l2; }, [&]() { return s2; })
          );
        }
      } else {
        return xa_vlu_solve_pass(al_tail(eqs), subst, facts, al_cons(eq0, rem), prog);
      }
    }
  }
}

/// Repeats one-variable elimination to a fixed point, returning `(ok subst rem)` or an error tuple.
[[nodiscard]] AlVal xa_vlu_solve_fix(auto eqs, auto subst, auto facts) {
  const auto pr = xa_vlu_solve_pass(eqs, subst, facts, nullptr, nullptr);
  if (!(al_eq(al_head(pr), al_sym("pass")))) {
    return pr;
  } else {
    const auto s1 = al_nth(int64_t{1}, pr);
    const auto rem = al_nth(int64_t{2}, pr);
    const auto prog = al_nth(int64_t{3}, pr);
    if (al_is_null(rem) || al_is_null(prog)) {
      return al_list(al_sym("ok"), s1, rem);
    } else {
      return xa_vlu_solve_fix(rem, s1, facts);
    }
  }
}

/// Tests whether any flexible variable in `fl` was touched by a gradual argument in `absorbed`.
[[nodiscard]] AlVal xa_vlu_any_absorbed_p(auto fl, auto absorbed) {
  if (al_is_null(fl) || al_is_null(absorbed)) {
    return nullptr;
  } else if (!(al_is_null(xa_sb_has_p(xa_gtyp_uv_key(al_nth(int64_t{1}, al_head(al_head(fl)))), absorbed)))) {
    return true;
  } else {
    return xa_vlu_any_absorbed_p(al_tail(fl), absorbed);
  }
}

/// Checks remaining equations after fixed point: absorbs equations touching gradual arguments
/// and reports C4 for underdetermined equations among fully indexed arguments.
[[nodiscard]] AlVal xa_vlu_chk_rem(auto rem, auto subst, auto absorbed) {
  if (al_is_null(rem)) {
    return al_list(al_sym("ok"));
  } else {
    const auto eq0 = al_head(rem);
    const auto l1 = al_nth(int64_t{0}, eq0);
    const auto l2 = al_nth(int64_t{1}, eq0);
    const auto w1 = xa_vlu_subst_work(l1, subst);
    const auto w2 = xa_vlu_subst_work(l2, subst);
    const auto diff = al_if((al_truthy(w1) && al_truthy(w2)), [&]() { return xa_vlin_work_add(w1, xa_vlin_work_scale(w2, int64_t{-1})); }, [&]() { return nullptr; });
    if (al_is_null(diff)) {
      return al_list(al_sym("budget"), l1, l2);
    } else {
      const auto fl = al_head(xa_vlu_split_flex(al_nth(int64_t{1}, diff), nullptr, nullptr));
      if (al_truthy(xa_vlu_any_absorbed_p(fl, absorbed))) {
        return xa_vlu_chk_rem(al_tail(rem), subst, absorbed);
      } else {
        return al_list(
          al_sym("underdet"),
          xa_vlin_work_slot(w1),
          xa_vlin_work_slot(w2),
          al_head(al_nth(int64_t{0}, fl)),
          al_head(al_nth(int64_t{1}, fl))
        );
      }
    }
  }
}

/// Tests whether any union member in `ms` contains a length-indexed `"vn"` vector.
[[nodiscard]] AlVal xa_vlu_or_has_vn_p(auto ms, auto subst) {
  if (al_is_null(ms)) {
    return nullptr;
  } else if (al_truthy(xa_vlu_type_has_vn_p(al_head(ms), subst))) {
    return true;
  } else {
    return xa_vlu_or_has_vn_p(al_tail(ms), subst);
  }
}

/// Merges all keys from absorbed-UV map `src` into `dst`.
[[nodiscard]] AlVal xa_vlu_abs_merge(auto src, auto dst) {
  if (al_is_null(src)) {
    return dst;
  } else if (al_is_null(dst)) {
    return src;
  } else {
    return xa_vlu_abs_merge_ks(al_map_keys(src), dst);
  }
}

/// Worker of `xa-vlu-abs-merge`.
[[nodiscard]] AlVal xa_vlu_abs_merge_ks(auto ks, auto dst) {
  if (al_is_null(ks)) {
    return dst;
  } else {
    return xa_vlu_abs_merge_ks(al_tail(ks), xa_avl_put(al_head(ks), true, dst));
  }
}

/// Strips probe substitutions from collected union branches, leaving `(eqs abs disjs t1 m)`.
[[nodiscard]] AlVal xa_vlu_strip_branches(auto bs, auto acc) {
  if (al_is_null(bs)) {
    return al_reverse(acc);
  } else {
    const auto b = al_head(bs);
    return xa_vlu_strip_branches(
      al_tail(bs),
      al_cons(al_list(
        al_nth(int64_t{0}, b),
        al_nth(int64_t{1}, b),
        al_nth(int64_t{2}, b),
        al_nth(int64_t{4}, b),
        al_nth(int64_t{5}, b)
      ), acc)
    );
  }
}

/// Probes every member of an expected union `(or ...)` under `" ?vlrec"` recording mode,
/// keeping only branches that unify and stay locally feasible against `outer-eqs`.
[[nodiscard]] AlVal xa_vlu_or_some_probe(auto t1, auto ms, auto subst, auto outer_eqs, auto n, auto acc) {
  if (al_is_null(ms)) {
    return al_reverse(acc);
  } else {
    [[maybe_unused]] const auto _c = xa_gtyp_size_chk(n, (int64_t{4} * xa_gtyp_size_lim()));
    const auto m = al_head(ms);
    const auto sprobe = xa_avl_put(
      " ?vlrec",
      true,
      xa_avl_put(" ?vltx", al_list(nullptr, nullptr, nullptr, nullptr), subst)
    );
    const auto r = xa_gtyp_unify_loop_n(al_list(al_cons(t1, m)), sprobe, n);
    if (al_is_null(al_head(r))) {
      return xa_vlu_or_some_probe(t1, al_tail(ms), subst, outer_eqs, (n + int64_t{1}), acc);
    } else {
      const auto bs = al_tail(r);
      const auto btx = al_get(bs, " ?vltx");
      const auto beqs = al_reverse(al_nth(int64_t{0}, btx));
      const auto check_eqs = xa_append_fast(outer_eqs, beqs);
      const auto sbase = xa_avl_put(" ?vlrec", nullptr, xa_vlu_tx_restore(subst, nullptr));
      const auto ok = (al_is_null(check_eqs) ||
        al_eq(al_head(xa_vlu_solve_fix(check_eqs, sbase, xa_vlu_facts(sbase))), al_sym("ok")));
      return xa_vlu_or_some_probe(
        t1,
        al_tail(ms),
        subst,
        outer_eqs,
        (n + int64_t{1}),
        al_if(al_truthy(ok), [&]() { return al_cons(al_list(beqs, al_nth(int64_t{1}, btx), al_nth(int64_t{3}, btx), bs, t1, m), acc); }, [&]() { return acc; })
      );
    }
  }
}

/// Handles `xa-gtyp-unify-or-some` inside an active length transaction: prunes infeasible
/// union members, commits unique surviving members inline, and defers 2+ feasible members as
/// a disjunction in `" ?vltx"` to be resolved by unit propagation and bounded search at commit.
[[nodiscard]] AlVal xa_vlu_or_some(auto t1, auto ms, auto subst, auto n) {
  const auto tx = al_get(subst, " ?vltx");
  const auto outer_eqs = al_reverse(al_nth(int64_t{0}, tx));
  const auto prev_rec = al_get(subst, " ?vlrec");
  const auto bs = xa_vlu_or_some_probe(t1, ms, subst, outer_eqs, n, nullptr);
  if (al_is_null(bs)) {
    return al_cons(nullptr, subst);
  } else if (al_is_null(al_tail(bs))) {
    const auto b = al_head(bs);
    const auto s1 = xa_avl_put(" ?vlrec", prev_rec, al_nth(int64_t{3}, b));
    const auto neqs = xa_rev_prepend(al_nth(int64_t{0}, b), al_nth(int64_t{0}, tx));
    const auto nabs = xa_vlu_abs_merge(al_nth(int64_t{1}, b), al_nth(int64_t{1}, tx));
    const auto ndisjs = xa_append_fast(al_nth(int64_t{2}, b), al_nth(int64_t{3}, tx));
    return al_cons(true, xa_avl_put(" ?vltx", al_list(neqs, nabs, al_nth(int64_t{2}, tx), ndisjs), s1));
  } else {
    const auto d = xa_vlu_strip_branches(bs, nullptr);
    return al_cons(true, xa_avl_put(
      " ?vltx",
      al_list(
        al_nth(int64_t{0}, tx),
        al_nth(int64_t{1}, tx),
        al_nth(int64_t{2}, tx),
        al_cons(d, al_nth(int64_t{3}, tx))
      ),
      subst
    ));
  }
}

/// Filters branches of one disjunction to those locally feasible under `(subst, rem, facts)`.
[[nodiscard]] AlVal xa_vlu_filter_branches(auto bs, auto subst, auto rem, auto facts, auto acc, auto last_err) {
  if (al_is_null(bs)) {
    return al_cons(al_reverse(acc), last_err);
  } else {
    const auto b = al_head(bs);
    const auto res = xa_vlu_solve_fix(xa_append_fast(rem, al_nth(int64_t{0}, b)), subst, facts);
    if (al_eq(al_head(res), al_sym("ok"))) {
      return xa_vlu_filter_branches(al_tail(bs), subst, rem, facts, al_cons(b, acc), last_err);
    } else {
      return xa_vlu_filter_branches(al_tail(bs), subst, rem, facts, acc, res);
    }
  }
}

/// Selects the disjunction with the fewest feasible branches (MRV + unit propagation: 0 prunes
/// immediately, 1 resolves deterministically without branching). Returns `(best-bs others err)`.
[[nodiscard]] AlVal xa_vlu_pick_disj(auto disjs, auto subst, auto rem, auto facts, auto before, auto best_c, auto best_bs, auto best_others, auto last_err) {
  if (al_is_null(disjs)) {
    return al_list(best_bs, best_others, last_err);
  } else {
    const auto d = al_head(disjs);
    const auto fr = xa_vlu_filter_branches(d, subst, rem, facts, nullptr, last_err);
    const auto fbs = al_head(fr);
    const auto err1 = al_tail(fr);
    const auto cnt = xa_list_len(fbs);
    const auto others = xa_append_fast(al_reverse(before), al_tail(disjs));
    if (al_equal(cnt, int64_t{0})) {
      return al_list(nullptr, others, err1);
    } else if ((best_c < int64_t{0}) || (cnt < best_c)) {
      if (al_equal(cnt, int64_t{1})) {
        return al_list(fbs, others, err1);
      } else {
        return xa_vlu_pick_disj(
          al_tail(disjs),
          subst,
          rem,
          facts,
          al_cons(d, before),
          cnt,
          fbs,
          others,
          err1
        );
      }
    } else {
      return xa_vlu_pick_disj(
        al_tail(disjs),
        subst,
        rem,
        facts,
        al_cons(d, before),
        best_c,
        best_bs,
        best_others,
        err1
      );
    }
  }
}

/// Pushes candidate search states for each feasible branch onto `work` in source order.
[[nodiscard]] AlVal xa_vlu_push_branch_states(auto rbs, auto subst, auto rem, auto abs, auto others, auto replays, auto work) {
  if (al_is_null(rbs)) {
    return work;
  } else {
    const auto b = al_head(rbs);
    const auto st = al_list(
      subst,
      xa_append_fast(rem, al_nth(int64_t{0}, b)),
      xa_vlu_abs_merge(al_nth(int64_t{1}, b), abs),
      xa_append_fast(al_nth(int64_t{2}, b), others),
      al_cons(al_cons(al_nth(int64_t{3}, b), al_nth(int64_t{4}, b)), replays)
    );
    return xa_vlu_push_branch_states(
      al_tail(rbs),
      subst,
      rem,
      abs,
      others,
      replays,
      al_cons(st, work)
    );
  }
}

/// Replays value-type unification pairs for every chosen union branch after lengths commit.
[[nodiscard]] AlVal xa_vlu_replay_pairs(auto replays, auto subst) {
  if (al_is_null(replays)) {
    return al_cons(true, subst);
  } else {
    const auto pr = al_head(replays);
    const auto s0 = xa_avl_put(" ?vlrec", nullptr, xa_vlu_tx_restore(subst, nullptr));
    const auto r = xa_gtyp_unify_loop_n(al_list(pr), s0, int64_t{0});
    if (al_truthy(al_head(r))) {
      return xa_vlu_replay_pairs(al_tail(replays), al_tail(r));
    } else {
      return al_cons(nullptr, al_list(al_sym("replay"), al_head(pr), al_tail(pr)));
    }
  }
}

/// Explicit-stack bounded backtracking search with MRV unit propagation over deferred union
/// length disjunctions. Returns `(t . subst')` on the first consistent assignment or `(nil . err)`.
[[nodiscard]] AlVal xa_vlu_search_disjs(auto work, auto budget, auto last_err) {
  if (al_is_null(work)) {
    return al_cons(nullptr, al_if(al_is_null(last_err), [&]() { return al_list(al_sym("mismatch"), nullptr, nullptr); }, [&]() { return last_err; }));
  } else if (budget <= int64_t{0}) {
    return al_cons(nullptr, al_list(al_sym("budget"), nullptr, nullptr));
  } else {
    const auto st = al_head(work);
    const auto rest_work = al_tail(work);
    const auto subst = al_nth(int64_t{0}, st);
    const auto eqs = al_nth(int64_t{1}, st);
    const auto abs = al_nth(int64_t{2}, st);
    const auto disjs = al_nth(int64_t{3}, st);
    const auto replays = al_nth(int64_t{4}, st);
    const auto facts = xa_vlu_facts(subst);
    const auto res = al_if(al_is_null(eqs), [&]() { return al_list(al_sym("ok"), subst, nullptr); }, [&]() { return xa_vlu_solve_fix(eqs, subst, facts); });
    if (!(al_eq(al_head(res), al_sym("ok")))) {
      return xa_vlu_search_disjs(rest_work, (budget - int64_t{1}), res);
    } else {
      const auto s1 = al_nth(int64_t{1}, res);
      const auto rem = al_nth(int64_t{2}, res);
      if (al_is_null(disjs)) {
        const auto cr = xa_vlu_chk_rem(rem, s1, abs);
        if (!(al_eq(al_head(cr), al_sym("ok")))) {
          return xa_vlu_search_disjs(rest_work, (budget - int64_t{1}), cr);
        } else {
          const auto rr = xa_vlu_replay_pairs(al_reverse(replays), s1);
          if (al_truthy(al_head(rr))) {
            return rr;
          } else {
            return xa_vlu_search_disjs(rest_work, (budget - int64_t{1}), al_tail(rr));
          }
        }
      } else {
        const auto pk = xa_vlu_pick_disj(
          disjs,
          s1,
          rem,
          facts,
          nullptr,
          int64_t{-1},
          nullptr,
          nullptr,
          last_err
        );
        if (al_is_null(al_nth(int64_t{0}, pk))) {
          return xa_vlu_search_disjs(rest_work, (budget - int64_t{1}), al_nth(int64_t{2}, pk));
        } else {
          return xa_vlu_search_disjs(
            xa_vlu_push_branch_states(
              al_reverse(al_nth(int64_t{0}, pk)),
              s1,
              rem,
              abs,
              al_nth(int64_t{1}, pk),
              replays,
              rest_work
            ),
            (budget - int64_t{1}),
            al_nth(int64_t{2}, pk)
          );
        }
      }
    }
  }
}

/// Non-raising commit of the active transaction on `dyn`: returns `(t . dyn')` on success or `(nil . err)`.
[[nodiscard]] AlVal xa_vlu_tx_commit(auto dyn) {
  const auto s0 = al_head(dyn);
  const auto tx = al_if(al_is_null(s0), [&]() { return nullptr; }, [&]() { return al_get(s0, " ?vltx"); });
  if (al_is_null(tx)) {
    return al_cons(true, dyn);
  } else {
    const auto eqs = al_nth(int64_t{0}, tx);
    const auto abs = al_nth(int64_t{1}, tx);
    const auto outer = al_nth(int64_t{2}, tx);
    const auto disjs = al_nth(int64_t{3}, tx);
    if (al_is_null(eqs) && al_is_null(disjs)) {
      return al_cons(true, al_cons(xa_vlu_tx_restore(s0, outer), al_tail(dyn)));
    } else if (al_is_null(disjs)) {
      const auto s1 = xa_vlu_tx_restore(s0, outer);
      const auto res = xa_vlu_solve_fix(al_reverse(eqs), s1, xa_vlu_facts(s1));
      if (!(al_eq(al_head(res), al_sym("ok")))) {
        return al_cons(nullptr, res);
      } else {
        const auto cr = xa_vlu_chk_rem(al_nth(int64_t{2}, res), al_nth(int64_t{1}, res), abs);
        if (al_eq(al_head(cr), al_sym("ok"))) {
          return al_cons(true, al_cons(al_nth(int64_t{1}, res), al_tail(dyn)));
        } else {
          return al_cons(nullptr, cr);
        }
      }
    } else {
      const auto s1 = xa_avl_put(" ?vlrec", nullptr, xa_vlu_tx_restore(s0, nullptr));
      const auto sr = xa_vlu_search_disjs(
        al_list(al_list(s1, al_reverse(eqs), abs, al_reverse(disjs), nullptr)),
        int64_t{256},
        nullptr
      );
      if (al_truthy(al_head(sr))) {
        return al_cons(true, al_cons(xa_vlu_tx_restore(al_tail(sr), outer), al_tail(dyn)));
      } else {
        return al_cons(nullptr, al_tail(sr));
      }
    }
  }
}

/// Feasibility check for a single union alternative trial: rejects provably inconsistent,
/// non-divisible, or negative trials while allowing still-underdetermined multi-variable equations.
[[nodiscard]] AlVal xa_vlu_tx_trial_ok_p(auto subst) {
  const auto tx = al_if(al_is_null(subst), [&]() { return nullptr; }, [&]() { return al_get(subst, " ?vltx"); });
  if (al_is_null(tx) || al_is_null(al_nth(int64_t{0}, tx))) {
    return true;
  } else {
    const auto s1 = xa_vlu_tx_restore(subst, nullptr);
    const auto res = xa_vlu_solve_fix(al_reverse(al_nth(int64_t{0}, tx)), s1, xa_vlu_facts(s1));
    return al_eq(al_head(res), al_sym("ok"));
  }
}

/// Raises the exact Wave-T21 C4, C5, C6, or C7 diagnostic for a failed length transaction.
[[nodiscard]] AlVal xa_vlu_tx_raise(auto err, auto subst) {
  const auto tag = al_head(err);
  const auto names = al_if(al_is_null(subst), [&]() { return nullptr; }, [&]() { return al_get(subst, " ?vlnames"); });
  if (al_eq(tag, al_sym("underdet"))) {
    const auto a1 = al_nth(int64_t{1}, err);
    const auto a2 = al_nth(int64_t{2}, err);
    const auto s1 = xa_vlu_fmt_slot(
      al_if(al_truthy(xa_vlin_p(a2)), [&]() { return a2; }, [&]() { return a1; }),
      names
    );
    const auto s2 = xa_vlu_fmt_slot(
      al_if(al_truthy(xa_vlin_p(a2)), [&]() { return a1; }, [&]() { return a2; }),
      names
    );
    const auto u1 = xa_vlu_uv_disp_name(al_nth(int64_t{3}, err), names);
    const auto u2 = xa_vlu_uv_disp_name(al_nth(int64_t{4}, err), names);
    throw std::runtime_error(al_str(al_cat("Type error: underdetermined length: cannot solve ", al_cat(s1, al_cat(" = ", al_cat(s2, al_cat(" for both ", al_cat(u1, al_cat(" and ", al_cat(u2, "; give one argument a known length"))))))))));
  } else if (al_eq(tag, al_sym("neg"))) {
    throw std::runtime_error(al_str(al_cat("Type error: length ", al_cat(xa_vlu_fmt_slot(al_nth(int64_t{1}, err), names), al_cat(" inferred for ", al_cat(xa_vlu_uv_disp_name(al_nth(int64_t{2}, err), names), " may be negative"))))));
  } else if (al_eq(tag, al_sym("budget"))) {
    throw std::runtime_error(al_str(al_cat("Type error: length ", al_cat(xa_vlu_fmt_slot(
  al_if(al_truthy(xa_vlin_p(al_nth(int64_t{2}, err))), [&]() { return al_nth(int64_t{2}, err); }, [&]() { return al_nth(int64_t{1}, err); }),
  names
), " exceeds the length budget"))));
  } else if (al_eq(tag, al_sym("replay"))) {
    throw std::runtime_error(al_str(al_cat("Type error: argument expected ", al_cat(xa_gtyp_fmt_eval(al_nth(int64_t{2}, err), subst, nullptr), al_cat(", got ", xa_gtyp_fmt_eval(al_nth(int64_t{1}, err), subst, nullptr))))));
  } else {
    throw std::runtime_error(al_str(al_cat("Type error: length mismatch: ", al_cat(xa_vlu_fmt_slot(al_nth(int64_t{2}, err), names), al_cat(" vs ", xa_vlu_fmt_slot(al_nth(int64_t{1}, err), names))))));
  }
}

/// Commits the active transaction on `dyn` or raises the exact C4/C5/C6/C7 diagnostic.
[[nodiscard]] AlVal xa_vlu_tx_commit_or_raise(auto dyn) {
  const auto r = xa_vlu_tx_commit(dyn);
  if (al_truthy(al_head(r))) {
    return al_tail(r);
  } else {
    return xa_vlu_tx_raise(al_tail(r), al_head(dyn));
  }
}

/// Runs `xa-gtyp-chk-arg-pairs` with `tmap` display names installed for length diagnostics.
[[nodiscard]] AlVal xa_vlu_chk_arg_pairs_tmap(auto hn, auto args, auto exps, auto tmap, auto state, auto dyn) {
  if (al_is_null(tmap)) {
    return xa_gtyp_chk_arg_pairs(hn, args, exps, state, dyn);
  } else {
    const auto s0 = al_head(dyn);
    const auto prev = al_if(al_is_null(s0), [&]() { return nullptr; }, [&]() { return al_get(s0, " ?vlnames"); });
    const auto dyn1 = al_cons(xa_vlu_note_tmap_names(tmap, s0), al_tail(dyn));
    const auto dyn2 = xa_gtyp_chk_arg_pairs(hn, args, exps, state, dyn1);
    return al_cons(xa_avl_put(" ?vlnames", prev, al_head(dyn2)), al_tail(dyn2));
  }
}

/// Replaces unknown-tail parameter slots carrying `"vn"` (without definite effect claims) with `nil`
/// so gradual absorption handles them cleanly instead of flagging C4 on partial prefix arguments.
[[nodiscard]] AlVal xa_vlu_apply_unk_tail(auto ps, auto npre, auto subst, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    return xa_vlu_apply_unk_tail(
      al_tail(ps),
      (npre - int64_t{1}),
      subst,
      al_cons([&]() -> AlVal {
        if ((npre <= int64_t{0}) &&
          al_truthy(xa_vlu_type_has_vn_p(p, subst)) &&
          al_is_null(xa_gtyp_eff_cast_bad_p(p, subst))) {
          return nullptr;
        } else {
          return p;
        }
      }(), acc)
    );
  }
}

/// Handles `(apply fn ...)` when `ft0` mentions a length-indexed vector: reconstructs exact args
/// when possible and widens unresolved lengths when the spread tail is unknown.
[[nodiscard]] AlVal xa_vlu_apply_vn(auto hn, auto ft0, auto args_orig, auto arg_vals, auto env, auto state, auto dyn) {
  const auto rem_orig = al_if(al_is_pair(args_orig), [&]() { return al_tail(args_orig); }, [&]() { return nullptr; });
  const auto ap = xa_gtyp_apply_args(ft0, al_tail(arg_vals), rem_orig, env, state, dyn);
  if (al_truthy(al_nth(int64_t{3}, ap))) {
    return xa_gtyp_call_fn_type(
      hn,
      ft0,
      al_nth(int64_t{0}, ap),
      al_nth(int64_t{1}, ap),
      env,
      state,
      al_nth(int64_t{2}, ap)
    );
  } else {
    const auto dyn1 = xa_gtyp_chk_apply_claims(
      hn,
      al_tail(arg_vals),
      rem_orig,
      al_nth(int64_t{1}, ft0),
      env,
      state,
      al_nth(int64_t{2}, ap)
    );
    const auto npre = al_if(al_is_pair(al_tail(arg_vals)), [&]() { return (xa_list_len(al_tail(arg_vals)) - int64_t{1}); }, [&]() { return int64_t{0}; });
    const auto av = xa_vlu_apply_unk_tail(al_nth(int64_t{0}, ap), npre, al_head(dyn1), nullptr);
    const auto r = xa_gtyp_call_fn_type(hn, ft0, av, al_nth(int64_t{1}, ap), env, state, dyn1);
    return al_cons(xa_vlu_widen_call_ret(al_head(r), al_list(ft0)), al_tail(r));
  }
}

/// Verifies that `raw-hn` resolves to its builtin identity (not shadowed locally, in module defs,
/// or by an imported function signature).
[[nodiscard]] AlVal xa_vlu_unshadowed_bi_p(auto raw_hn, auto env, auto state) {
  return al_or(
    xa_bi_alias_p(raw_hn),
    [&]() -> AlVal {
      return (al_is_null(xa_avl_get(raw_hn, al_head(env))) &&
        al_is_null(xa_sb_has_p(raw_hn, al_at_c<1>(state))) &&
        al_is_null(xa_gtyp_raw_signature(raw_hn, state)) &&
        al_is_null(xa_sb_has_p(raw_hn, al_at_c<2>(state))));
    }
  );
}

/// Maps a vector-length builtin name to the vector family it measures (`'any` for polymorphic `len`).
[[nodiscard]] AlVal xa_vlu_len_bi_kind(auto bn) {
  if (al_equal(bn, "len")) {
    return al_sym("any");
  } else if (al_equal(bn, "vec-len")) {
    return "vec";
  } else if (al_equal(bn, "f64-vec-len")) {
    return "f64-vec";
  } else if (al_equal(bn, "i64-vec-len")) {
    return "i64-vec";
  } else if (al_equal(bn, "f32-vec-len")) {
    return "f32-vec";
  } else if (al_equal(bn, "i32-vec-len")) {
    return "i32-vec";
  } else if (al_equal(bn, "u8-vec-len")) {
    return "u8-vec";
  } else {
    return nullptr;
  }
}

/// Looks up the indexed length slot of a variable symbol `vsym` when `lk` matches its vector family.
[[nodiscard]] AlVal xa_vlu_var_vec_len(auto vsym, auto lk, auto env, auto subst) {
  if (al_is_null(al_is_sym(vsym)) || al_is_null(vsym)) {
    return nullptr;
  } else {
    const auto bh = xa_avl_get(al_str(vsym), al_head(env));
    if (al_is_null(bh)) {
      return nullptr;
    } else {
      const auto tv = xa_gtyp_deref(al_tail(bh), subst);
      if (al_truthy(xa_gtyp_vn_p(tv)) &&
        (al_eq(lk, al_sym("any")) || al_equal(lk, al_nth(int64_t{1}, tv)))) {
        return xa_vlu_subst_work(al_nth(int64_t{3}, tv), subst);
      } else if (al_is_pair(tv) &&
        al_equal(al_head(tv), "g") &&
        al_equal(al_nth(int64_t{1}, tv), "vec") &&
        (al_eq(lk, al_sym("any")) || al_equal(lk, "vec")) &&
        (!al_is_null(xa_gtyp_vec_lit_len(tv)))) {
        return al_list(xa_gtyp_vec_lit_len(tv), nullptr);
      } else if (al_is_pair(tv) &&
        al_equal(al_head(tv), "g") &&
        al_equal(al_nth(int64_t{1}, tv), "tuple") &&
        (al_eq(lk, al_sym("any")) || al_equal(lk, "vec"))) {
        return al_list(xa_list_len(al_nth(int64_t{2}, tv)), nullptr);
      } else {
        return nullptr;
      }
    }
  }
}

/// Reads a pure `i64` expression as a bounded canonical length slot, or `nil` if unanalyzable.
[[nodiscard]] AlVal xa_vlu_len_expr(auto expr, auto env, auto state, auto subst) {
  return xa_vlin_work_slot(xa_vlu_le_eval(expr, env, state, subst, int64_t{1}, int64_t{0}, nullptr));
}

/// Explicit-stack evaluator for `xa-vlu-len-expr` (bounded at depth <= 8, nodes <= 32).
[[nodiscard]] AlVal xa_vlu_le_eval(auto expr, auto env, auto state, auto subst, auto depth, auto nodes, auto kstk) {
  if ((depth > int64_t{8}) || (nodes >= int64_t{32})) {
    return nullptr;
  } else {
    const auto n1 = (nodes + int64_t{1});
    if (al_truthy(xa_vecn_int_lit_p(expr))) {
      if (al_truthy(xa_vlin_in_bound_p(expr, int64_t{1048576}))) {
        return xa_vlu_le_cont(al_list(expr, nullptr), env, state, subst, depth, n1, kstk);
      } else {
        return nullptr;
      }
    } else if (al_is_sym(expr) && (!al_is_null(expr))) {
      const auto nm = al_str(expr);
      const auto mset = al_at_c<4>(state);
      const auto lh = al_if(al_truthy(xa_sb_has_p(nm, mset)), [&]() { return nullptr; }, [&]() { return xa_avl_get(al_cat(" ?le:", nm), al_tail(env)); });
      if ((!al_is_null(lh)) && (!al_is_null(al_tail(lh)))) {
        return xa_vlu_le_cont(
          xa_vlu_subst_work(al_tail(lh), subst),
          env,
          state,
          subst,
          depth,
          n1,
          kstk
        );
      } else {
        return nullptr;
      }
    } else if (al_is_pair(expr) && al_is_sym(al_head(expr)) && al_truthy(xa_proper_list_p(expr))) {
      const auto raw_hn = al_string_downcase(al_str(al_head(expr)));
      const auto args = al_tail(expr);
      const auto argc = xa_list_len(args);
      if (al_is_null(xa_vlu_unshadowed_bi_p(raw_hn, env, state))) {
        return nullptr;
      } else {
        const auto bn = xa_bi_name(raw_hn);
        const auto lk = al_if(al_equal(argc, int64_t{1}), [&]() { return xa_vlu_len_bi_kind(bn); }, [&]() { return nullptr; });
        if (!al_is_null(lk)) {
          const auto w = xa_vlu_var_vec_len(al_head(args), lk, env, subst);
          if (al_is_null(w)) {
            return nullptr;
          } else {
            return xa_vlu_le_cont(w, env, state, subst, depth, n1, kstk);
          }
        } else if (al_equal(bn, "+") && (argc >= int64_t{2}) && (argc <= int64_t{8})) {
          return xa_vlu_le_eval(
            al_head(args),
            env,
            state,
            subst,
            (depth + int64_t{1}),
            n1,
            al_cons(al_list(al_sym("add"), al_list(int64_t{0}, nullptr), al_tail(args), depth), kstk)
          );
        } else if (al_equal(bn, "-") && al_equal(argc, int64_t{2})) {
          return xa_vlu_le_eval(
            al_head(args),
            env,
            state,
            subst,
            (depth + int64_t{1}),
            n1,
            al_cons(al_list(al_sym("sub1"), al_nth(int64_t{1}, args), depth), kstk)
          );
        } else if (al_equal(bn, "*") && al_equal(argc, int64_t{2})) {
          if (al_truthy(xa_vecn_int_lit_p(al_head(args))) &&
            (al_head(args) >= int64_t{0}) &&
            (al_head(args) <= int64_t{1048576})) {
            return xa_vlu_le_eval(
              al_nth(int64_t{1}, args),
              env,
              state,
              subst,
              (depth + int64_t{1}),
              n1,
              al_cons(al_list(al_sym("mul"), al_head(args), depth), kstk)
            );
          } else if (al_truthy(xa_vecn_int_lit_p(al_nth(int64_t{1}, args))) &&
            (al_nth(int64_t{1}, args) >= int64_t{0}) &&
            (al_nth(int64_t{1}, args) <= int64_t{1048576})) {
            return xa_vlu_le_eval(
              al_head(args),
              env,
              state,
              subst,
              (depth + int64_t{1}),
              n1,
              al_cons(al_list(al_sym("mul"), al_nth(int64_t{1}, args), depth), kstk)
            );
          } else {
            return nullptr;
          }
        } else {
          return nullptr;
        }
      }
    } else {
      return nullptr;
    }
  }
}

/// Continuation step of `xa-vlu-le-eval` combining `+`, `-`, and literal `*` work forms.
[[nodiscard]] AlVal xa_vlu_le_cont(auto w, auto env, auto state, auto subst, [[maybe_unused]] auto depth, auto nodes, auto kstk) {
  if (al_is_null(w)) {
    return nullptr;
  } else if (al_is_null(kstk)) {
    return w;
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    const auto kind = al_head(fr);
    if (al_eq(kind, al_sym("add"))) {
      const auto acc1 = xa_vlin_work_add(al_nth(int64_t{1}, fr), w);
      const auto todo = al_nth(int64_t{2}, fr);
      if (al_is_null(acc1)) {
        return nullptr;
      } else if (al_is_null(todo)) {
        return xa_vlu_le_cont(acc1, env, state, subst, al_nth(int64_t{3}, fr), nodes, rem);
      } else {
        return xa_vlu_le_eval(
          al_head(todo),
          env,
          state,
          subst,
          (al_nth(int64_t{3}, fr) + int64_t{1}),
          nodes,
          al_cons(al_list(al_sym("add"), acc1, al_tail(todo), al_nth(int64_t{3}, fr)), rem)
        );
      }
    } else if (al_eq(kind, al_sym("sub1"))) {
      return xa_vlu_le_eval(
        al_nth(int64_t{1}, fr),
        env,
        state,
        subst,
        (al_nth(int64_t{2}, fr) + int64_t{1}),
        nodes,
        al_cons(al_list(al_sym("sub2"), w, al_nth(int64_t{2}, fr)), rem)
      );
    } else if (al_eq(kind, al_sym("sub2"))) {
      return xa_vlu_le_cont(
        xa_vlin_work_add(al_nth(int64_t{1}, fr), xa_vlin_work_scale(w, int64_t{-1})),
        env,
        state,
        subst,
        al_nth(int64_t{2}, fr),
        nodes,
        rem
      );
    } else {
      return xa_vlu_le_cont(
        xa_vlin_work_scale(w, al_nth(int64_t{1}, fr)),
        env,
        state,
        subst,
        al_nth(int64_t{2}, fr),
        nodes,
        rem
      );
    }
  }
}

/// Records `vn`'s length-expression value in `env` when `vn` is never assigned via `setq`.
[[nodiscard]] AlVal xa_vlu_env_bind_len(auto vn, auto rhs, auto evalenv, auto mset, auto state, auto subst, auto env) {
  if (!(al_is_null(xa_sb_has_p(vn, mset)))) {
    return env;
  } else {
    const auto l = xa_vlu_len_expr(rhs, evalenv, state, subst);
    if (al_is_null(l)) {
      return env;
    } else {
      return al_cons(al_head(env), al_put(al_tail(env), al_cat(" ?le:", vn), l));
    }
  }
}

/// Recognizes the six Wave-T21 length-aware vector builtins at their exact arities.
[[nodiscard]] AlVal xa_vlu_bi_p(auto hn, auto argc) {
  if (al_equal(argc, int64_t{2}) &&
    al_truthy(xa_str_in(hn, "vec-append", "vec-push", "vec-take", "vec-drop"))) {
    return true;
  } else if (al_equal(argc, int64_t{3}) && al_equal(hn, "vec-sub")) {
    return true;
  } else if (al_equal(argc, int64_t{1}) && al_equal(hn, "vec-tail")) {
    return true;
  } else {
    return nullptr;
  }
}

/// Checks whether a closed-union member list consists solely of one vector family, returning `(fam elem nil nil)`.
[[nodiscard]] AlVal xa_vlu_or_vec_info(auto ms, auto subst, auto fam, auto elem) {
  if (al_is_null(ms)) {
    if (al_is_null(fam)) {
      return al_sym("bad");
    } else {
      return al_list(fam, elem, nullptr, nullptr);
    }
  } else {
    const auto mi = xa_vlu_vec_info(xa_gtyp_deref(al_head(ms), subst), subst);
    if (!al_is_pair(mi)) {
      return al_sym("bad");
    } else if (al_is_null(fam)) {
      return xa_vlu_or_vec_info(al_tail(ms), subst, al_nth(int64_t{0}, mi), al_nth(int64_t{1}, mi));
    } else if (!(al_equal(fam, al_nth(int64_t{0}, mi)))) {
      return al_sym("bad");
    } else {
      const auto e1 = [&]() -> AlVal {
        if (al_equal(elem, al_nth(int64_t{1}, mi))) {
          return elem;
        } else if ((!al_is_null(elem)) &&
          (!(al_is_null(al_nth(int64_t{1}, mi)))) &&
          (al_truthy(xa_gtyp_subst_strict_p(subst)) ||
            al_truthy(xa_gtyp_any_typed_pid_p(al_list(elem, al_nth(int64_t{1}, mi)), subst)) ||
            al_truthy(xa_gtyp_type_has_eff_p(al_list(elem, al_nth(int64_t{1}, mi)))) ||
            al_truthy(xa_gtyp_any_neg_p(al_list(elem, al_nth(int64_t{1}, mi)), subst)))) {
          return xa_gtyp_mk_or(xa_gtyp_resolve_list(al_list(elem, al_nth(int64_t{1}, mi)), subst, nullptr));
        } else {
          return nullptr;
        }
      }();
      return xa_vlu_or_vec_info(al_tail(ms), subst, fam, e1);
    }
  }
}

/// Classifies a dereferenced operand for the six vector builtins into `(list fam elem len empty-p)`,
/// `'unk` (gradual/open UV), `'err` (bottom), or `'bad` (provably non-vector).
[[nodiscard]] AlVal xa_vlu_vec_info(auto t0, auto subst) {
  if (al_is_null(t0)) {
    return al_sym("unk");
  } else if (al_equal(t0, "__err__")) {
    return al_sym("err");
  } else if (al_is_pair(t0) && al_equal(al_head(t0), "uv")) {
    return al_sym("unk");
  } else if (al_truthy(xa_gtyp_vn_p(t0))) {
    const auto vl = xa_vlu_deref_len(al_nth(int64_t{3}, t0), subst);
    return al_list(
      al_nth(int64_t{1}, t0),
      al_nth(int64_t{2}, t0),
      vl,
      (al_equal(al_nth(int64_t{1}, t0), "vec") &&
        al_is_null(al_nth(int64_t{2}, t0)) &&
        al_equal(vl, int64_t{0}))
    );
  } else if (al_equal(t0, "vec")) {
    return al_list("vec", nullptr, nullptr, nullptr);
  } else if (al_truthy(xa_vecn_packed_kind_p(t0))) {
    return al_list(t0, xa_vecn_packed_elem(t0), nullptr, nullptr);
  } else if (al_is_pair(t0) &&
    al_equal(al_head(t0), "g") &&
    al_equal(al_nth(int64_t{1}, t0), "vec") &&
    al_equal(xa_list_len(al_nth(int64_t{2}, t0)), int64_t{1})) {
    const auto ll = xa_gtyp_vec_lit_len(t0);
    return al_list(
      "vec",
      al_head(al_nth(int64_t{2}, t0)),
      ll,
      al_eq(xa_nth_safe(int64_t{3}, t0), al_sym("empty"))
    );
  } else if (al_is_pair(t0) && al_equal(al_head(t0), "h") && al_equal(al_nth(int64_t{1}, t0), "vec")) {
    const auto ls = xa_nth_safe(int64_t{2}, t0);
    return al_list(
      "vec",
      al_if(al_is_pair(ls), [&]() { return xa_vlu_tuple_elem(ls, subst); }, [&]() { return nullptr; }),
      al_if(al_is_pair(ls), [&]() { return xa_list_len(ls); }, [&]() { return nullptr; }),
      nullptr
    );
  } else if (al_is_pair(t0) && al_equal(al_head(t0), "g") && al_equal(al_nth(int64_t{1}, t0), "tuple")) {
    const auto es = al_nth(int64_t{2}, t0);
    return al_list("vec", xa_vlu_tuple_elem(es, subst), xa_list_len(es), al_is_null(es));
  } else if (al_is_pair(t0) && al_equal(al_head(t0), "tp") && al_equal(xa_gtyp_tp_ref_kind(t0), "vec")) {
    return al_list("vec", nullptr, nullptr, nullptr);
  } else if (al_truthy(xa_gtyp_or_p(t0))) {
    return xa_vlu_or_vec_info(al_nth(int64_t{1}, t0), subst, nullptr, nullptr);
  } else {
    return al_sym("bad");
  }
}

/// Common element type of a tuple or heterogeneous vector when all slots agree nominally, closing to `(or ...)`
/// under `--strict-types` or when slots carry typed pids/effects/negative obligations, else `nil`.
[[nodiscard]] AlVal xa_vlu_tuple_elem(auto es, auto subst) {
  if (al_is_null(es)) {
    return nullptr;
  } else {
    const auto same = xa_vlu_tuple_elem_loop(al_tail(es), xa_gtyp_deref(al_head(es), subst), subst);
    if (!al_is_null(same)) {
      return same;
    } else if (al_truthy(xa_gtyp_subst_strict_p(subst)) ||
      al_truthy(xa_gtyp_any_typed_pid_p(es, subst)) ||
      al_truthy(xa_gtyp_type_has_eff_p(es)) ||
      al_truthy(xa_gtyp_any_neg_p(es, subst))) {
      return xa_gtyp_mk_or(xa_gtyp_resolve_list(es, subst, nullptr));
    } else {
      return nullptr;
    }
  }
}

/// Worker of `xa-vlu-tuple-elem`.
[[nodiscard]] AlVal xa_vlu_tuple_elem_loop(auto es, auto e0, auto subst) {
  if (al_is_null(es)) {
    return e0;
  } else if (al_equal(xa_gtyp_deref(al_head(es), subst), e0)) {
    return xa_vlu_tuple_elem_loop(al_tail(es), e0, subst);
  } else {
    return nullptr;
  }
}

/// Builds a length-indexed vector type when `len` is valid and non-negativity is entailed, else unindexed.
[[nodiscard]] AlVal xa_vlu_mk_vec_res(auto fam, auto elem, auto len, auto facts) {
  if ((!al_is_null(len)) && al_truthy(xa_vlin_nonneg_p(len, facts))) {
    return xa_gtyp_mk_vn_k(fam, elem, len, al_sym("inf"));
  } else if (!(al_equal(fam, "vec"))) {
    return fam;
  } else if (al_is_null(elem)) {
    return "vec";
  } else {
    return al_list("g", "vec", al_list(elem));
  }
}

/// Unifies two `"vec"` element types nominally and invariantly for `vec-append`, returning `(elem . dyn')`.
[[nodiscard]] AlVal xa_vlu_elem_unify_nom(auto e1, auto e2, auto empty1, auto empty2, auto state, auto dyn) {
  const auto d1 = xa_gtyp_deref(e1, al_head(dyn));
  const auto d2 = xa_gtyp_deref(e2, al_head(dyn));
  if (al_truthy(empty1) && al_is_null(d1)) {
    return al_cons(d2, dyn);
  } else if (al_truthy(empty2) && al_is_null(d2)) {
    return al_cons(d1, dyn);
  } else if (al_is_null(d1) && al_is_null(d2)) {
    return al_cons(nullptr, dyn);
  } else if (al_is_null(d1)) {
    if (al_truthy(xa_gtyp_eff_claim_neg_p(d2, al_head(dyn)))) {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), ": argument to vec-append cannot erase effect obligation"))));
    } else {
      return al_cons(nullptr, dyn);
    }
  } else if (al_is_null(d2)) {
    if (al_truthy(xa_gtyp_eff_claim_neg_p(d1, al_head(dyn)))) {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), ": argument to vec-append cannot erase effect obligation"))));
    } else {
      return al_cons(nullptr, dyn);
    }
  } else {
    const auto u1 = xa_gtyp_unify_one(d1, d2, dyn);
    if (al_is_null(al_head(u1))) {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to vec-append element type mismatch: ", al_cat(xa_gtyp_fmt_eval(d1, al_head(dyn), nullptr), al_cat(" vs ", xa_gtyp_fmt_eval(d2, al_head(dyn), nullptr))))))));
    } else {
      const auto dyn1 = al_tail(u1);
      const auto u2 = xa_gtyp_unify_one(d2, d1, dyn1);
      if (al_truthy(al_head(u2)) &&
        al_truthy(xa_gtyp_inv_eq_loop(al_list(al_cons(d1, d2)), al_head(al_tail(u2))))) {
        const auto dyn2 = al_tail(u2);
        return al_cons(xa_gtyp_resolve_eval(xa_gtyp_bot_keep(d1, d2, al_head(dyn2)), al_head(dyn2), nullptr), dyn2);
      } else {
        throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to vec-append element type mismatch: ", al_cat(xa_gtyp_fmt_eval(d1, al_head(dyn), nullptr), al_cat(" vs ", xa_gtyp_fmt_eval(d2, al_head(dyn), nullptr))))))));
      }
    }
  }
}

/// Types `(vec-append a b)` across all six vector families with nominal invariant element unification.
[[nodiscard]] AlVal xa_vlu_eval_append(auto arg_vals, auto state, auto dyn) {
  const auto subst = al_head(dyn);
  const auto d1 = xa_gtyp_deref(al_nth(int64_t{0}, arg_vals), subst);
  const auto d2 = xa_gtyp_deref(al_nth(int64_t{1}, arg_vals), subst);
  const auto i1 = xa_vlu_vec_info(d1, subst);
  const auto i2 = xa_vlu_vec_info(d2, subst);
  if (al_eq(i1, al_sym("bad"))) {
    throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to vec-append expected vector, got ", xa_gtyp_fmt_eval(d1, subst, nullptr))))));
  } else if (al_eq(i2, al_sym("bad"))) {
    throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to vec-append expected vector, got ", xa_gtyp_fmt_eval(d2, subst, nullptr))))));
  } else if ((!al_is_pair(i1)) && (!al_is_pair(i2))) {
    return al_cons(al_if((al_eq(i1, al_sym("err")) || al_eq(i2, al_sym("err"))), [&]() { return "__err__"; }, [&]() { return nullptr; }), dyn);
  } else if (!al_is_pair(i1)) {
    const auto f2 = al_nth(int64_t{0}, i2);
    if (al_equal(f2, "vec") && al_truthy(xa_gtyp_eff_claim_neg_p(al_nth(int64_t{1}, i2), subst))) {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), ": argument to vec-append cannot erase effect obligation"))));
    } else {
      return al_cons(al_if(al_equal(f2, "vec"), [&]() { return "vec"; }, [&]() { return f2; }), dyn);
    }
  } else if (!al_is_pair(i2)) {
    const auto f1 = al_nth(int64_t{0}, i1);
    if (al_equal(f1, "vec") && al_truthy(xa_gtyp_eff_claim_neg_p(al_nth(int64_t{1}, i1), subst))) {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), ": argument to vec-append cannot erase effect obligation"))));
    } else {
      return al_cons(al_if(al_equal(f1, "vec"), [&]() { return "vec"; }, [&]() { return f1; }), dyn);
    }
  } else if (!(al_equal(al_nth(int64_t{0}, i1), al_nth(int64_t{0}, i2)))) {
    throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to vec-append expected ", al_cat(al_nth(int64_t{0}, i1), al_cat(", got ", xa_gtyp_fmt_eval(d2, subst, nullptr))))))));
  } else {
    const auto fam = al_nth(int64_t{0}, i1);
    const auto er = [&]() -> AlVal {
      if (al_equal(fam, "vec")) {
        return xa_vlu_elem_unify_nom(
          al_nth(int64_t{1}, i1),
          al_nth(int64_t{1}, i2),
          al_nth(int64_t{3}, i1),
          al_nth(int64_t{3}, i2),
          state,
          dyn
        );
      } else {
        return al_cons(al_nth(int64_t{1}, i1), dyn);
      }
    }();
    const auto dyn1 = al_tail(er);
    const auto l1 = al_nth(int64_t{2}, i1);
    const auto l2 = al_nth(int64_t{2}, i2);
    const auto lsum = al_if(((!al_is_null(l1)) && (!al_is_null(l2))), [&]() { return xa_vlin_add(l1, l2); }, [&]() { return nullptr; });
    return al_cons(xa_vlu_mk_vec_res(fam, al_head(er), lsum, xa_vlu_facts(al_head(dyn1))), dyn1);
  }
}

/// Types `(vec-push v x)` across all six vector families, returning `(fam (+ L 1))` when `v` is indexed.
[[nodiscard]] AlVal xa_vlu_eval_push(auto args_orig, auto arg_vals, auto state, auto dyn) {
  const auto subst = al_head(dyn);
  const auto d0 = xa_gtyp_deref(al_nth(int64_t{0}, arg_vals), subst);
  const auto tx = al_nth(int64_t{1}, arg_vals);
  const auto info = xa_vlu_vec_info(d0, subst);
  if (al_eq(info, al_sym("bad"))) {
    throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to vec-push expected vector, got ", xa_gtyp_fmt_eval(d0, subst, nullptr))))));
  } else if (!al_is_pair(info)) {
    [[maybe_unused]] const auto _sl = xa_gtyp_chk_strict_lam_args(args_orig, nullptr, state, dyn);
    return al_cons(al_if(al_eq(info, al_sym("err")), [&]() { return "__err__"; }, [&]() { return nullptr; }), dyn);
  } else {
    const auto fam = al_nth(int64_t{0}, info);
    const auto elem = al_nth(int64_t{1}, info);
    const auto len0 = al_nth(int64_t{2}, info);
    const auto empty0 = al_nth(int64_t{3}, info);
    [[maybe_unused]] const auto _sl = xa_gtyp_chk_strict_lam_args(
      args_orig,
      al_if((al_equal(fam, "vec") && (!al_is_null(elem))), [&]() { return al_list(nullptr, elem); }, [&]() { return nullptr; }),
      state,
      dyn
    );
    const auto er = xa_vlu_push_chk_elem(fam, elem, empty0, tx, state, dyn);
    const auto dyn1 = al_tail(er);
    const auto l1 = al_if(al_is_null(len0), [&]() { return nullptr; }, [&]() { return xa_vlin_add(len0, int64_t{1}); });
    return al_cons(xa_vlu_mk_vec_res(fam, al_head(er), l1, xa_vlu_facts(al_head(dyn1))), dyn1);
  }
}

/// Checks the pushed element `tx` against `fam`/`elem`, returning `(result-elem . dyn')`.
[[nodiscard]] AlVal xa_vlu_push_chk_elem(auto fam, auto elem, auto empty0, auto tx, auto state, auto dyn) {
  const auto dt = xa_gtyp_deref(tx, al_head(dyn));
  if (al_equal(fam, "f64-vec") || al_equal(fam, "f32-vec")) {
    const auto ur = xa_gtyp_compat_one(tx, "num", dyn);
    if (al_truthy(al_head(ur))) {
      return al_cons("f64", al_tail(ur));
    } else {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to vec-push expected num, got ", xa_gtyp_fmt_eval(tx, al_head(dyn), nullptr))))));
    }
  } else if (!(al_equal(fam, "vec"))) {
    const auto ur = xa_gtyp_compat_one(tx, "i64", dyn);
    if (al_truthy(al_head(ur))) {
      return al_cons("i64", al_tail(ur));
    } else {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to vec-push expected i64, got ", xa_gtyp_fmt_eval(tx, al_head(dyn), nullptr))))));
    }
  } else if (al_truthy(empty0) && al_is_null(xa_gtyp_deref(elem, al_head(dyn)))) {
    return al_cons(al_if(al_equal(dt, "__err__"), [&]() { return nullptr; }, [&]() { return dt; }), dyn);
  } else if (al_is_null(xa_gtyp_deref(elem, al_head(dyn)))) {
    if (al_truthy(xa_gtyp_eff_claim_neg_p(tx, al_head(dyn)))) {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), ": argument to vec-push cannot erase effect obligation"))));
    } else {
      return al_cons(nullptr, dyn);
    }
  } else {
    const auto exp_ = xa_gtyp_bot_exp(tx, elem, al_head(dyn));
    const auto ur = xa_gtyp_compat_one(tx, exp_, dyn);
    if (al_truthy(al_head(ur))) {
      const auto dyn1 = al_tail(ur);
      return al_cons(xa_gtyp_resolve_eval(xa_gtyp_bot_keep(tx, elem, al_head(dyn1)), al_head(dyn1), nullptr), dyn1);
    } else {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to vec-push expected ", al_cat(xa_gtyp_fmt_eval(elem, al_head(dyn), nullptr), al_cat(", got ", xa_gtyp_fmt_eval(tx, al_head(dyn), nullptr))))))));
    }
  }
}

/// Verifies an index argument of `vec-sub`/`vec-take`/`vec-drop` fits `i64`.
[[nodiscard]] AlVal xa_vlu_chk_idx_arg(auto hn, auto ta, auto state, auto dyn) {
  const auto ur = xa_gtyp_compat_one(ta, "i64", dyn);
  if (al_truthy(al_head(ur))) {
    return al_tail(ur);
  } else {
    throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to ", al_cat(hn, al_cat(" expected i64, got ", xa_gtyp_fmt_eval(ta, al_head(dyn), nullptr))))))));
  }
}

/// Types `vec-sub`, `vec-take`, `vec-drop`, and `vec-tail`, returning an indexed slice length only
/// when `0 <= lo`, `lo <= hi`, and `hi <= L` are all entailed under body facts.
[[nodiscard]] AlVal xa_vlu_eval_slice(auto hn, [[maybe_unused]] auto argc, auto args_orig, auto arg_vals, auto env, auto state, auto dyn) {
  const auto subst = al_head(dyn);
  const auto d0 = xa_gtyp_deref(al_nth(int64_t{0}, arg_vals), subst);
  const auto info = xa_vlu_vec_info(d0, subst);
  if (al_eq(info, al_sym("bad"))) {
    throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to ", al_cat(hn, al_cat(" expected vector, got ", xa_gtyp_fmt_eval(d0, subst, nullptr))))))));
  } else {
    const auto dyn1 = [&]() -> AlVal {
      if (al_equal(hn, "vec-sub")) {
        return xa_vlu_chk_idx_arg(
          hn,
          al_nth(int64_t{2}, arg_vals),
          state,
          xa_vlu_chk_idx_arg(hn, al_nth(int64_t{1}, arg_vals), state, dyn)
        );
      } else if (al_equal(hn, "vec-take") || al_equal(hn, "vec-drop")) {
        return xa_vlu_chk_idx_arg(hn, al_nth(int64_t{1}, arg_vals), state, dyn);
      } else {
        return dyn;
      }
    }();
    if (!al_is_pair(info)) {
      return al_cons(al_if(al_eq(info, al_sym("err")), [&]() { return "__err__"; }, [&]() { return nullptr; }), dyn1);
    } else {
      const auto fam = al_nth(int64_t{0}, info);
      const auto elem = al_nth(int64_t{1}, info);
      const auto vlen = al_nth(int64_t{2}, info);
      const auto s1 = al_head(dyn1);
      const auto facts = xa_vlu_facts(s1);
      const auto lo = [&]() -> AlVal {
        if (al_equal(hn, "vec-sub")) {
          return xa_vlu_len_expr(al_nth(int64_t{1}, args_orig), env, state, s1);
        } else if (al_equal(hn, "vec-take")) {
          return int64_t{0};
        } else if (al_equal(hn, "vec-drop")) {
          return xa_vlu_len_expr(al_nth(int64_t{1}, args_orig), env, state, s1);
        } else {
          return int64_t{1};
        }
      }();
      const auto hi = [&]() -> AlVal {
        if (al_equal(hn, "vec-sub")) {
          return xa_vlu_len_expr(al_nth(int64_t{2}, args_orig), env, state, s1);
        } else if (al_equal(hn, "vec-take")) {
          return xa_vlu_len_expr(al_nth(int64_t{1}, args_orig), env, state, s1);
        } else {
          return vlen;
        }
      }();
      const auto dres = al_if(((!al_is_null(vlen)) && (!al_is_null(lo)) && (!al_is_null(hi))), [&]() { return xa_vlin_sub(hi, lo); }, [&]() { return nullptr; });
      const auto dtop = al_if(al_is_null(dres), [&]() { return nullptr; }, [&]() { return xa_vlin_sub(vlen, hi); });
      const auto ok = al_and(
        (!al_is_null(dres)),
        [&]() -> AlVal {
          return al_and(
            (!al_is_null(dtop)),
            [&]() -> AlVal {
              return al_and(
                xa_vlin_nonneg_p(lo, facts),
                [&]() -> AlVal {
                  return al_and(
                    xa_vlin_nonneg_p(dres, facts),
                    [&]() -> AlVal {
                      return xa_vlin_nonneg_p(dtop, facts);
                    }
                  );
                }
              );
            }
          );
        }
      );
      return al_cons(xa_vlu_mk_vec_res(
        fam,
        elem,
        al_if(al_truthy(ok), [&]() { return dres; }, [&]() { return nullptr; }),
        facts
      ), dyn1);
    }
  }
}

/// Dispatches the six Wave-T21 length-aware vector builtins in the generic checker. A `vecp`-refined type parameter
/// operand (`("tp" a "vec")`, `xa-vlu-tp-operands`) holds elements nothing types here: one whose instance owes a
/// negative effect obligation is refused as an element read of it is (`xa-vlu-tp-neg-chk`), and under
/// `--strict-types` the result stays an opaque vector derived from the parameter, as `vec-set` keeps it, rather than a
/// bare `vec`.
[[nodiscard]] AlVal xa_vlu_eval_bi(auto hn, auto argc, auto args_orig, auto arg_vals, auto env, auto state, auto dyn) {
  const auto tps = xa_vlu_tp_operands(hn, argc, arg_vals, al_head(dyn));
  [[maybe_unused]] const auto _ng = xa_vlu_tp_neg_chk(hn, tps, state, dyn);
  const auto res = [&]() -> AlVal {
    if (al_equal(hn, "vec-append") && al_equal(argc, int64_t{2})) {
      return xa_vlu_eval_append(arg_vals, state, dyn);
    } else if (al_equal(hn, "vec-push") && al_equal(argc, int64_t{2})) {
      return xa_vlu_eval_push(args_orig, arg_vals, state, dyn);
    } else {
      return xa_vlu_eval_slice(hn, argc, args_orig, arg_vals, env, state, dyn);
    }
  }();
  if (al_is_pair(tps) && al_truthy(al_at_c<10>(state)) && (!(al_equal(al_head(res), "__err__")))) {
    return al_cons(xa_gtyp_tp_derived(al_head(tps), "#vx", "vec"), al_tail(res));
  } else {
    return res;
  }
}

/// The `vecp`-refined type parameter operands (`("tp" a "vec")`) of vector builtin `hn`: its receiver, and the second
/// vector of `vec-append`.
[[nodiscard]] AlVal xa_vlu_tp_operands(auto hn, auto argc, auto arg_vals, auto subst) {
  const auto d0 = xa_gtyp_deref(al_nth(int64_t{0}, arg_vals), subst);
  const auto d1 = al_if((al_equal(hn, "vec-append") && al_equal(argc, int64_t{2})), [&]() { return xa_gtyp_deref(al_nth(int64_t{1}, arg_vals), subst); }, [&]() { return nullptr; });
  const auto r1 = al_if(al_truthy(xa_gtyp_vec_tp_p(d1)), [&]() { return al_list(d1); }, [&]() { return nullptr; });
  if (al_truthy(xa_gtyp_vec_tp_p(d0))) {
    return al_cons(d0, r1);
  } else {
    return r1;
  }
}

/// Refuses vector builtin `hn` copying the elements of a type parameter operand of `tps` whose instance owes a negative
/// effect obligation (`xa-gtyp-vecref-neg-chk`); returns t otherwise.
[[nodiscard]] AlVal xa_vlu_tp_neg_chk(auto hn, auto tps, auto state, auto dyn) {
  if (al_is_null(tps)) {
    return true;
  } else {
    [[maybe_unused]] const auto _r = xa_gtyp_vecref_neg_chk(hn, al_head(tps), nullptr, state, al_cons(nullptr, dyn));
    return xa_vlu_tp_neg_chk(hn, al_tail(tps), state, dyn);
  }
}

/// Maps a mono-checker type code to its vector family string, `'unk`, or `'bad`.
[[nodiscard]] AlVal xa_vlu_mono_vec_kind(auto t0) {
  if (al_equal(t0, int64_t{0}) || al_equal(t0, "__err__")) {
    return al_sym("unk");
  } else if (al_truthy(xa_typ_is_vecn_p(t0))) {
    return xa_typ_vecn_kind(t0);
  } else if (al_truthy(xa_typ_is_tup_p(t0))) {
    return "vec";
  } else if (al_is_str(t0) && (al_equal(t0, "vec") || al_truthy(xa_vecn_packed_kind_p(t0)))) {
    return t0;
  } else if (al_truthy(xa_typ_is_opt_p(t0))) {
    return xa_vlu_mono_vec_kind(xa_typ_opt_inner(t0));
  } else if (al_is_pair(t0) && al_eq(al_head(t0), al_sym("opt"))) {
    return al_sym("unk");
  } else if (al_truthy(xa_norm_or_desc_p(t0))) {
    return al_sym("unk");
  } else {
    return al_sym("bad");
  }
}

/// Validates arguments of the six vector builtins in the default mono checker.
[[nodiscard]] AlVal xa_vlu_mono_chk_bi(auto hn, auto argc, auto args, auto env, auto state) {
  const auto t0 = xa_typ_infer_val(al_nth(int64_t{0}, args), env, state);
  const auto k0 = xa_vlu_mono_vec_kind(t0);
  if (al_eq(k0, al_sym("bad"))) {
    throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_head(state), al_cat(": argument to ", al_cat(hn, al_cat(" expected vector, got ", xa_typ_name(t0))))))));
  } else if (al_equal(hn, "vec-append") && al_equal(argc, int64_t{2})) {
    const auto t1 = xa_typ_infer_val(al_nth(int64_t{1}, args), env, state);
    const auto k1 = xa_vlu_mono_vec_kind(t1);
    if (al_eq(k1, al_sym("bad"))) {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_head(state), al_cat(": argument to vec-append expected vector, got ", xa_typ_name(t1))))));
    } else if (al_is_str(k0) && al_is_str(k1) && (!(al_equal(k0, k1)))) {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_head(state), al_cat(": argument to vec-append expected ", al_cat(k0, al_cat(", got ", xa_typ_name(t1))))))));
    } else {
      return true;
    }
  } else if (al_equal(hn, "vec-push") && al_equal(argc, int64_t{2})) {
    const auto t1 = xa_typ_infer_val(al_nth(int64_t{1}, args), env, state);
    if (al_is_str(k0) &&
      (al_equal(k0, "f64-vec") || al_equal(k0, "f32-vec")) &&
      (!(al_truthy(xa_typ_compat_p(t1, "num"))))) {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_head(state), al_cat(": argument to vec-push expected num, got ", xa_typ_name(t1))))));
    } else if (al_is_str(k0) &&
      (!(al_equal(k0, "vec"))) &&
      (!(al_equal(k0, "f64-vec") || al_equal(k0, "f32-vec"))) &&
      (!(al_truthy(xa_typ_compat_p(t1, int64_t{1}))))) {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_head(state), al_cat(": argument to vec-push expected i64, got ", xa_typ_name(t1))))));
    } else {
      return true;
    }
  } else if (al_equal(hn, "vec-sub") && al_equal(argc, int64_t{3})) {
    const auto t1 = xa_typ_infer_val(al_nth(int64_t{1}, args), env, state);
    const auto t2 = xa_typ_infer_val(al_nth(int64_t{2}, args), env, state);
    if (!(al_truthy(xa_typ_compat_p(t1, int64_t{1})))) {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_head(state), al_cat(": argument to vec-sub expected i64, got ", xa_typ_name(t1))))));
    } else if (!(al_truthy(xa_typ_compat_p(t2, int64_t{1})))) {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_head(state), al_cat(": argument to vec-sub expected i64, got ", xa_typ_name(t2))))));
    } else {
      return true;
    }
  } else if ((al_equal(hn, "vec-take") || al_equal(hn, "vec-drop")) && al_equal(argc, int64_t{2})) {
    const auto t1 = xa_typ_infer_val(al_nth(int64_t{1}, args), env, state);
    if (al_truthy(xa_typ_compat_p(t1, int64_t{1}))) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_head(state), al_cat(": argument to ", al_cat(hn, al_cat(" expected i64, got ", xa_typ_name(t1))))))));
    }
  } else {
    return true;
  }
}

