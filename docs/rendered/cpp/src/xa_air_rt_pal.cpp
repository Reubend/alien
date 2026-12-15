// [Alien pure view (cpp) | 41 fns, 0 structs | 0 effectful]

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
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}

[[nodiscard]] AlVal xa_air_rt_pal_core_routines();
[[nodiscard]] AlVal xa_air_rt_pal_sync_net_routines();
[[nodiscard]] AlVal xa_air_rt_pal_vdso_resolver();
[[nodiscard]] AlVal xa_air_rt_pal_vdso_clock();
[[nodiscard]] AlVal xa_air_rt_pal_compat_routines();
[[nodiscard]] AlVal xa_air_rt_pal_mut_bytes_core();
[[nodiscard]] AlVal xa_air_rt_pal_mut_bytes_write();
[[nodiscard]] AlVal xa_air_rt_pal_lib_trim_routines();

/// Return the canonical PAL open-flag bit for the named flag (for cross-target translation).
[[nodiscard]] AlVal xa_pal_open_flag_bit(auto name) {
  if (al_equal(name, "rdonly")) {
    return int64_t{0};
  } else if (al_equal(name, "wronly")) {
    return int64_t{1};
  } else if (al_equal(name, "rdwr")) {
    return int64_t{2};
  } else if (al_equal(name, "creat")) {
    return int64_t{4};
  } else if (al_equal(name, "trunc")) {
    return int64_t{8};
  } else if (al_equal(name, "append")) {
    return int64_t{16};
  } else if (al_equal(name, "nonblock")) {
    return int64_t{32};
  } else if (al_equal(name, "cloexec")) {
    return int64_t{64};
  } else if (al_equal(name, "nofollow")) {
    return int64_t{128};
  } else if (al_equal(name, "directory")) {
    return int64_t{256};
  } else if (al_equal(name, "excl")) {
    return int64_t{512};
  } else {
    return int64_t{-1};
  }
}

/// Build a list of n zero bytes tail-recursively for static zero-initialized AIR data buffers.
[[nodiscard]] AlVal xa_air_rt_pal_zeros(auto n, auto acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    return xa_air_rt_pal_zeros((n - int64_t{1}), al_cons(int64_t{0}, acc));
  }
}

/// Tail-recursively flatten a list of routine lists into one list in declaration order.
[[nodiscard]] AlVal xa_air_rt_pal_concat_rev(auto groups, auto acc) {
  if (al_is_null(groups)) {
    return acc;
  } else {
    return xa_air_rt_pal_concat_rev(al_tail(groups), xa_rev_prepend(al_head(groups), acc));
  }
}

/// Flatten PAL routine groups preserving declaration order.
[[nodiscard]] AlVal xa_air_rt_pal_concat(auto groups) {
  return al_reverse(xa_air_rt_pal_concat_rev(groups, nullptr));
}

/// Extract k little-endian bytes from an unsigned 64-bit integer for static table emission.
[[nodiscard]] AlVal xa_air_rt_pal_u64_bytes(auto v, auto k, auto acc) {
  if (k <= int64_t{0}) {
    return al_reverse(acc);
  } else {
    const auto q = al_div(v, int64_t{256});
    return xa_air_rt_pal_u64_bytes(q, (k - int64_t{1}), al_cons((v - (q * int64_t{256})), acc));
  }
}

/// Flatten a list of 64-bit unsigned words into contiguous little-endian raw bytes.
[[nodiscard]] AlVal xa_air_rt_pal_u64s_bytes(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto bs = xa_air_rt_pal_u64_bytes(al_head(xs), int64_t{8}, nullptr);
    return xa_air_rt_pal_u64s_bytes(al_tail(xs), xa_rev_prepend(bs, acc));
  }
}

/// Return static AIR data declarations for tracked perm slabs, --lib lifecycle and library-thread state, the Darwin
/// futex table, and FFI errors. Static zero-libc ELF builds never reference (or emit) the non-string PAL globals.
[[nodiscard]] AlVal xa_air_rt_pal_data() {
  return al_list(
    al_list(al_sym("data"), "rt_perm_chunk_head", "raw", int64_t{0}),
    al_list(al_sym("data"), "rt_lib_lifecycle_lock", "raw", int64_t{0}),
    al_list(al_sym("data"), "rt_lib_init_state", "raw", int64_t{0}),
    al_list(al_sym("data"), "rt_lib_err_active", "raw", int64_t{0}),
    al_list(al_sym("data"), "rt_lib_init_owner", "raw", int64_t{0}),
    al_list(al_sym("data"), "rt_lib_tc_count", "raw", int64_t{0}),
    al_list(al_sym("data"), "rt_mut_bytes_gen", "raw", int64_t{0}),
    al_list(al_sym("data"), "rt_lib_tc_key", "raw", int64_t{0}),
    al_list(al_sym("data"), "rt_lib_thr_live", "raw", int64_t{0}),
    al_list(al_sym("data"), "rt_lib_stopping", "raw", int64_t{0}),
    al_list(al_sym("data"), "rt_pool_stop", "raw", int64_t{0}),
    al_list(al_sym("data"), "rt_lib_orphan_msgs", "raw", int64_t{0}),
    al_list(al_sym("data"), "rt_has_fsgsbase", "raw", int64_t{0}),
    al_list(
      al_sym("data"),
      "rt_lib_pool_thr",
      "bytes",
      xa_air_rt_pal_zeros(int64_t{128}, nullptr)
    ),
    al_list(
      al_sym("data"),
      "rt_lib_init_errbuf",
      "bytes",
      xa_air_rt_pal_zeros(int64_t{256}, nullptr)
    ),
    al_list(
      al_sym("data"),
      "rt_pal_futex_table",
      "bytes",
      xa_air_rt_pal_zeros(int64_t{8192}, nullptr)
    ),
    al_list(al_sym("data"), "rt_d_sym_t", "string", "t"),
    al_list(al_sym("data"), "rt_d_pal_no_avx2", "string", "ALIEN_NO_AVX2"),
    al_list(al_sym("data"), "rt_d_pal_no_fma3", "string", "ALIEN_FORCE_NO_FMA3"),
    al_list(al_sym("data"), "rt_d_pal_no_sse42", "string", "ALIEN_NO_SSE42"),
    al_list(al_sym("data"), "rt_d_pal_no_sse41", "string", "ALIEN_NO_SSE41"),
    al_list(al_sym("data"), "rt_d_pal_no_avx512", "string", "ALIEN_NO_AVX512"),
    al_list(al_sym("data"), "rt_d_pal_no_sha_ni", "string", "ALIEN_NO_SHA_NI"),
    al_list(al_sym("data"), "rt_d_ffi_generic_err", "string", "Alien runtime error"),
    al_list(al_sym("data"), "rt_d_ffi_null_ptr", "string", "FFI: null pointer\n"),
    al_list(al_sym("data"), "rt_d_ffi_int_ovf", "string", "FFI: integer out of range\n"),
    al_list(
      al_sym("data"),
      "rt_d_ffi_cstr_nul",
      "string",
      "FFI: string contains interior NUL byte\n"
    ),
    al_list(al_sym("data"), "rt_d_ffi_cstr_term", "string", "FFI: unterminated C string\n"),
    al_list(
      al_sym("data"),
      "rt_d_ffi_oob",
      "string",
      "FFI: length or capacity out of bounds\n"
    ),
    al_list(
      al_sym("data"),
      "rt_d_ffi_not_u8v_or_str",
      "string",
      "FFI: expected u8-vec or str\n"
    ),
    al_list(
      al_sym("data"),
      "rt_d_ffi_ptr_ovf",
      "string",
      "FFI: pointer arithmetic overflow\n"
    ),
    al_list(
      al_sym("data"),
      "rt_d_ffi_state_thread",
      "string",
      "FFI: ffi-state-get/set requires main thread\n"
    ),
    al_list(
      al_sym("data"),
      "rt_d_ffi_handle_thread",
      "string",
      "FFI: ffi-handle-* is not supported on ACR green actors or par-pool workers\n"
    ),
    al_list(
      al_sym("data"),
      "rt_d_mb_revoked",
      "string",
      "mut-bytes: slice revoked after export-c return\n"
    ),
    al_list(al_sym("data"), "rt_d_mb_wrong_thr", "string", "mut-bytes: wrong thread\n"),
    al_list(
      al_sym("data"),
      "rt_d_mb_cap",
      "string",
      "c-mut-bytes: too many active borrowed slices (max 64)\n"
    ),
    al_list(
      al_sym("data"),
      "rt_d_ffi_bmi2_flags",
      "raw",
      sexp(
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
    al_list(
      al_sym("data"),
      "rt_d_lib_pagesz",
      "raw",
      sexp(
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
    al_list(
      al_sym("data"),
      "rt_d_pal_main_stk_top",
      "raw",
      sexp(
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
    al_list(
      al_sym("data"),
      "rt_d_pal_auxv_cache",
      "raw",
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
      )
    ),
    al_list(
      al_sym("data"),
      "rt_d_pow10_16",
      "raw",
      xa_air_rt_pal_u64s_bytes(
        sexp(
          int64_t{4607182418800017408LL},
          int64_t{4621819117588971520LL},
          int64_t{4636737291354636288LL},
          int64_t{4652007308841189376LL},
          int64_t{4666723172467343360LL},
          int64_t{4681608360884174848LL},
          int64_t{4696837146684686336LL},
          int64_t{4711630319722168320LL},
          int64_t{4726483295884279808LL},
          int64_t{4741671816366391296LL},
          int64_t{4756540486875873280LL},
          int64_t{4771362005757984768LL},
          int64_t{4786511204640096256LL},
          int64_t{4801453603149578240LL},
          int64_t{4816244402031689728LL},
          int64_t{4831355200913801216LL}
        ),
        nullptr
      )
    ),
    al_list(
      al_sym("data"),
      "rt_d_lib_init_fail",
      "string",
      "alien_lib_init: initialization failed"
    ),
    al_list(
      al_sym("data"),
      "rt_d_lib_init_reent",
      "string",
      "alien_lib_init: re-entrant call during library initialization"
    ),
    al_list(
      al_sym("data"),
      "rt_d_lib_attach_fail",
      "string",
      "alien_lib: thread TC attach failed"
    ),
    al_list(
      al_sym("data"),
      "rt_d_lib_stopping_msg",
      "string",
      "alien_lib: library is shutting down"
    ),
    al_list(
      al_sym("data"),
      "rt_d_lib_shutdown_msg",
      "string",
      "alien_lib: library has been shut down"
    )
  );
}

/// Fast explicit-stack walk collecting deduplicated `call-ext*` C symbol names via direct pointer `eq` and a `!map`
/// seen set (zero `(str ...)`/`(sub ...)` allocations and zero O(N^2) list scans), preserving exact order.
// local
// !unique: seen: !map
[[nodiscard]] AlVal xa_air_rt_pal_ext_walk(auto cur, auto stk, AlMap seen, auto acc) {
  if (!al_is_pair(cur)) {
    if (al_is_null(stk)) {
      return acc;
    } else {
      return xa_air_rt_pal_ext_walk(al_head(stk), al_tail(stk), seen, acc);
    }
  } else if (al_is_pair(al_head(cur))) {
    const auto f = al_head(cur);
    const auto h = al_head(f);
    const auto ext_p = (al_is_pair(al_tail(f)) &&
      (al_eq(h, al_sym("call-ext-raw")) ||
        al_eq(h, al_sym("call-ext-raw-void")) ||
        al_eq(h, al_sym("call-ext")) ||
        al_eq(h, al_sym("call-ext-void")) ||
        al_eq(h, al_sym("call-ext-ty")) ||
        al_eq(h, al_sym("call-ext-raw-ty"))));
    const auto nm = [&]() -> AlVal {
      if (!al_truthy(ext_p)) {
        return nullptr;
      } else if (al_is_str(al_nth(int64_t{1}, f))) {
        return al_nth(int64_t{1}, f);
      } else if (al_is_pair(al_tail(al_tail(f))) && al_is_str(al_nth(int64_t{2}, f))) {
        return al_nth(int64_t{2}, f);
      } else {
        return nullptr;
      }
    }();
    const auto nstk = al_if(al_is_pair(al_tail(cur)), [&]() { return al_cons(al_tail(cur), stk); }, [&]() { return stk; });
    if (al_is_str(nm) && (!(al_has(seen, nm)))) {
      return xa_air_rt_pal_ext_walk(al_tail(f), nstk, al_put(seen, nm, true), al_cons(nm, acc));
    } else {
      return xa_air_rt_pal_ext_walk(
        al_if(al_is_sym(h), [&]() { return al_tail(f); }, [&]() { return f; }),
        nstk,
        seen,
        acc
      );
    }
  } else {
    return xa_air_rt_pal_ext_walk(al_tail(cur), stk, seen, acc);
  }
}

/// Seed `!map` seen-set from any pre-existing entries in `acc` for `xa-air-rt-pal-ext-names-loop`.
// local
// !unique: m: !map, -> !map
[[nodiscard]] AlMap xa_air_rt_pal_seed_seen(auto xs, AlMap m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    return xa_air_rt_pal_seed_seen(al_tail(xs), al_put(m, al_head(xs), true));
  }
}

/// Collect every C symbol named by a call-ext form inside one PAL form tree (explicit worklist, zero recursion).
/// Untyped forms carry the symbol at index 1, the `-ty` variants at index 2 after the return type.
[[nodiscard]] AlVal xa_air_rt_pal_ext_names_loop(auto stk, auto acc) {
  return xa_air_rt_pal_ext_walk(stk, nullptr, xa_air_rt_pal_seed_seen(acc, {}), acc);
}

/// Return the deduplicated libc/libSystem symbols the runtime itself imports (every PAL call-ext target): the
/// complete set of legitimate non-user external references of a relocatable object, also reserved from export-c.
/// Pure foreign-memory FFI/scan routines contain no `call-ext` forms and are omitted here to avoid redundant expansion.
[[nodiscard]] AlVal xa_air_rt_pal_import_names() {
  return xa_air_rt_pal_ext_names_loop(
    xa_air_rt_pal_concat(
      al_list(
        xa_air_rt_pal_vdso_resolver(),
        xa_air_rt_pal_vdso_clock(),
        xa_air_rt_pal_core_routines(),
        xa_air_rt_pal_fs_routines(),
        xa_air_rt_pal_sync_net_routines(),
        xa_air_rt_pal_compat_routines(),
        xa_air_rt_pal_mut_bytes_core(),
        xa_air_rt_pal_mut_bytes_write(),
        xa_air_rt_pal_lib_trim_routines(),
        xa_air_rt_pal_lib_routines()
      )
    ),
    nullptr
  );
}

/// Probe FSGSBASE and translate PAL open flags to native flag bits.
// local
[[nodiscard]] AlVal xa_air_rt_pal_core_open_flags() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_pal_init_fsgsbase",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("static"), sexp(al_sym("ret"))),
        sexp(
          al_sym("x86-64-linux"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("hw2"),
                al_sym("i64"),
                sexp(al_sym("call-ext-raw"), "getauxval", int64_t{0}, int64_t{26})
              ),
              sexp(
                al_sym("p_no_avx"),
                al_sym("i64"),
                sexp(
                  al_sym("call-ext-raw"),
                  "getenv",
                  int64_t{0},
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_pal_no_avx2")),
                    int64_t{14}
                  )
                )
              ),
              sexp(
                al_sym("p_no_fma"),
                al_sym("i64"),
                sexp(
                  al_sym("call-ext-raw"),
                  "getenv",
                  int64_t{0},
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_pal_no_fma3")),
                    int64_t{14}
                  )
                )
              ),
              sexp(
                al_sym("p_no_sse"),
                al_sym("i64"),
                sexp(
                  al_sym("call-ext-raw"),
                  "getenv",
                  int64_t{0},
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_pal_no_sse42")),
                    int64_t{14}
                  )
                )
              ),
              sexp(
                al_sym("no_avx"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("p_no_avx"), int64_t{0}),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), al_sym("p_no_avx")),
                          int64_t{0}
                        )
                      ),
                      int64_t{49}
                    ),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), al_sym("p_no_avx")),
                          int64_t{1}
                        )
                      ),
                      int64_t{0}
                    )
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("no_fma"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("p_no_fma"), int64_t{0}),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), al_sym("p_no_fma")),
                          int64_t{0}
                        )
                      ),
                      int64_t{49}
                    ),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), al_sym("p_no_fma")),
                          int64_t{1}
                        )
                      ),
                      int64_t{0}
                    )
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("no_sse"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("p_no_sse"), int64_t{0}),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), al_sym("p_no_sse")),
                          int64_t{0}
                        )
                      ),
                      int64_t{49}
                    ),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), al_sym("p_no_sse")),
                          int64_t{1}
                        )
                      ),
                      int64_t{0}
                    )
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_fsgsbase")),
              int64_t{0},
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hw2"), int64_t{2}), int64_t{0}),
                int64_t{1},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("no_sse"), int64_t{0}),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_sse42")),
                int64_t{0},
                int64_t{2}
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("no_avx"), int64_t{0}),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_sse42")),
                  int64_t{0},
                  int64_t{8}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), al_sym("no_avx"), int64_t{0}),
                sexp(al_sym("=="), al_sym("no_fma"), int64_t{0})
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_x64_detect_avx2_fma"),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("p_no_512"),
                      al_sym("i64"),
                      sexp(
                        al_sym("call-ext-raw"),
                        "getenv",
                        int64_t{0},
                        sexp(
                          al_sym("+"),
                          sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_pal_no_avx512")),
                          int64_t{14}
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("=="), al_sym("p_no_512"), int64_t{0}),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i8"),
                            sexp(al_sym("i64->ptr"), al_sym("p_no_512")),
                            int64_t{0}
                          )
                        ),
                        int64_t{49}
                      ),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i8"),
                            sexp(al_sym("i64->ptr"), al_sym("p_no_512")),
                            int64_t{1}
                          )
                        ),
                        int64_t{0}
                      )
                    ),
                    sexp(al_sym("call-void"), "rt_x64_detect_avx512vl_dq")
                  )
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("p_no_s41"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call-ext-raw"),
                    "getenv",
                    int64_t{0},
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_pal_no_sse41")),
                      int64_t{14}
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("p_no_s41"), int64_t{0}),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i8"),
                        sexp(al_sym("i64->ptr"), al_sym("p_no_s41")),
                        int64_t{0}
                      )
                    ),
                    int64_t{49}
                  ),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i8"),
                        sexp(al_sym("i64->ptr"), al_sym("p_no_s41")),
                        int64_t{1}
                      )
                    ),
                    int64_t{0}
                  )
                ),
                sexp(al_sym("call-void"), "rt_x64_detect_sse41")
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_sha_ni")),
              int64_t{0},
              int64_t{0}
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("p_no_sha"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call-ext-raw"),
                    "getenv",
                    int64_t{0},
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_pal_no_sha_ni")),
                      int64_t{14}
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("p_no_sha"), int64_t{0}),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i8"),
                        sexp(al_sym("i64->ptr"), al_sym("p_no_sha")),
                        int64_t{0}
                      )
                    ),
                    int64_t{49}
                  ),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i8"),
                        sexp(al_sym("i64->ptr"), al_sym("p_no_sha")),
                        int64_t{1}
                      )
                    ),
                    int64_t{0}
                  )
                ),
                sexp(al_sym("call-void"), "rt_x64_detect_sha_ni")
              )
            ),
            sexp(al_sym("ret"))
          )
        ),
        sexp(
          al_sym("x86-64-linux-android"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("p_no_avx"),
                al_sym("i64"),
                sexp(
                  al_sym("call-ext-raw"),
                  "getenv",
                  int64_t{0},
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_pal_no_avx2")),
                    int64_t{14}
                  )
                )
              ),
              sexp(
                al_sym("p_no_fma"),
                al_sym("i64"),
                sexp(
                  al_sym("call-ext-raw"),
                  "getenv",
                  int64_t{0},
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_pal_no_fma3")),
                    int64_t{14}
                  )
                )
              ),
              sexp(
                al_sym("p_no_sse"),
                al_sym("i64"),
                sexp(
                  al_sym("call-ext-raw"),
                  "getenv",
                  int64_t{0},
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_pal_no_sse42")),
                    int64_t{14}
                  )
                )
              ),
              sexp(
                al_sym("no_avx"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("p_no_avx"), int64_t{0}),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), al_sym("p_no_avx")),
                          int64_t{0}
                        )
                      ),
                      int64_t{49}
                    ),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), al_sym("p_no_avx")),
                          int64_t{1}
                        )
                      ),
                      int64_t{0}
                    )
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("no_fma"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("p_no_fma"), int64_t{0}),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), al_sym("p_no_fma")),
                          int64_t{0}
                        )
                      ),
                      int64_t{49}
                    ),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), al_sym("p_no_fma")),
                          int64_t{1}
                        )
                      ),
                      int64_t{0}
                    )
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("no_sse"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("p_no_sse"), int64_t{0}),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), al_sym("p_no_sse")),
                          int64_t{0}
                        )
                      ),
                      int64_t{49}
                    ),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), al_sym("p_no_sse")),
                          int64_t{1}
                        )
                      ),
                      int64_t{0}
                    )
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("no_sse"), int64_t{0}),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_sse42")),
                int64_t{0},
                int64_t{2}
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("no_avx"), int64_t{0}),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_sse42")),
                  int64_t{0},
                  int64_t{8}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), al_sym("no_avx"), int64_t{0}),
                sexp(al_sym("=="), al_sym("no_fma"), int64_t{0})
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_x64_detect_avx2_fma"),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("p_no_512"),
                      al_sym("i64"),
                      sexp(
                        al_sym("call-ext-raw"),
                        "getenv",
                        int64_t{0},
                        sexp(
                          al_sym("+"),
                          sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_pal_no_avx512")),
                          int64_t{14}
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("=="), al_sym("p_no_512"), int64_t{0}),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i8"),
                            sexp(al_sym("i64->ptr"), al_sym("p_no_512")),
                            int64_t{0}
                          )
                        ),
                        int64_t{49}
                      ),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i8"),
                            sexp(al_sym("i64->ptr"), al_sym("p_no_512")),
                            int64_t{1}
                          )
                        ),
                        int64_t{0}
                      )
                    ),
                    sexp(al_sym("call-void"), "rt_x64_detect_avx512vl_dq")
                  )
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("p_no_s41"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call-ext-raw"),
                    "getenv",
                    int64_t{0},
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_pal_no_sse41")),
                      int64_t{14}
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("p_no_s41"), int64_t{0}),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i8"),
                        sexp(al_sym("i64->ptr"), al_sym("p_no_s41")),
                        int64_t{0}
                      )
                    ),
                    int64_t{49}
                  ),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i8"),
                        sexp(al_sym("i64->ptr"), al_sym("p_no_s41")),
                        int64_t{1}
                      )
                    ),
                    int64_t{0}
                  )
                ),
                sexp(al_sym("call-void"), "rt_x64_detect_sse41")
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_sha_ni")),
              int64_t{0},
              int64_t{0}
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("p_no_sha"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call-ext-raw"),
                    "getenv",
                    int64_t{0},
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_pal_no_sha_ni")),
                      int64_t{14}
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("p_no_sha"), int64_t{0}),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i8"),
                        sexp(al_sym("i64->ptr"), al_sym("p_no_sha")),
                        int64_t{0}
                      )
                    ),
                    int64_t{49}
                  ),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i8"),
                        sexp(al_sym("i64->ptr"), al_sym("p_no_sha")),
                        int64_t{1}
                      )
                    ),
                    int64_t{0}
                  )
                ),
                sexp(al_sym("call-void"), "rt_x64_detect_sha_ni")
              )
            ),
            sexp(al_sym("ret"))
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret")))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_map_open_flags",
      sexp(sexp(al_sym("pal_flags"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("out"), al_sym("i64"), sexp(al_sym("and"), al_sym("pal_flags"), int64_t{3}))),
        sexp(
          al_sym("impl"),
          sexp(
            al_sym("apple"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pal_flags"), int64_t{4}), int64_t{0}),
              sexp(al_sym("set!"), al_sym("out"), sexp(al_sym("or"), al_sym("out"), int64_t{512}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pal_flags"), int64_t{8}), int64_t{0}),
              sexp(al_sym("set!"), al_sym("out"), sexp(al_sym("or"), al_sym("out"), int64_t{1024}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pal_flags"), int64_t{16}), int64_t{0}),
              sexp(al_sym("set!"), al_sym("out"), sexp(al_sym("or"), al_sym("out"), int64_t{8}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pal_flags"), int64_t{32}), int64_t{0}),
              sexp(al_sym("set!"), al_sym("out"), sexp(al_sym("or"), al_sym("out"), int64_t{4}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pal_flags"), int64_t{64}), int64_t{0}),
              sexp(
                al_sym("set!"),
                al_sym("out"),
                sexp(al_sym("or"), al_sym("out"), int64_t{16777216})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pal_flags"), int64_t{128}), int64_t{0}),
              sexp(al_sym("set!"), al_sym("out"), sexp(al_sym("or"), al_sym("out"), int64_t{256}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pal_flags"), int64_t{256}), int64_t{0}),
              sexp(al_sym("set!"), al_sym("out"), sexp(al_sym("or"), al_sym("out"), int64_t{1048576}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pal_flags"), int64_t{512}), int64_t{0}),
              sexp(al_sym("set!"), al_sym("out"), sexp(al_sym("or"), al_sym("out"), int64_t{2048}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pal_flags"), int64_t{1024}), int64_t{0}),
              sexp(al_sym("set!"), al_sym("out"), sexp(al_sym("or"), al_sym("out"), int64_t{131072}))
            )
          ),
          sexp(
            al_sym("aarch64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pal_flags"), int64_t{4}), int64_t{0}),
              sexp(al_sym("set!"), al_sym("out"), sexp(al_sym("or"), al_sym("out"), int64_t{64}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pal_flags"), int64_t{8}), int64_t{0}),
              sexp(al_sym("set!"), al_sym("out"), sexp(al_sym("or"), al_sym("out"), int64_t{512}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pal_flags"), int64_t{16}), int64_t{0}),
              sexp(al_sym("set!"), al_sym("out"), sexp(al_sym("or"), al_sym("out"), int64_t{1024}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pal_flags"), int64_t{32}), int64_t{0}),
              sexp(al_sym("set!"), al_sym("out"), sexp(al_sym("or"), al_sym("out"), int64_t{2048}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pal_flags"), int64_t{64}), int64_t{0}),
              sexp(al_sym("set!"), al_sym("out"), sexp(al_sym("or"), al_sym("out"), int64_t{524288}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pal_flags"), int64_t{128}), int64_t{0}),
              sexp(al_sym("set!"), al_sym("out"), sexp(al_sym("or"), al_sym("out"), int64_t{32768}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pal_flags"), int64_t{256}), int64_t{0}),
              sexp(al_sym("set!"), al_sym("out"), sexp(al_sym("or"), al_sym("out"), int64_t{16384}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pal_flags"), int64_t{512}), int64_t{0}),
              sexp(al_sym("set!"), al_sym("out"), sexp(al_sym("or"), al_sym("out"), int64_t{128}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pal_flags"), int64_t{1024}), int64_t{0}),
              sexp(al_sym("set!"), al_sym("out"), sexp(al_sym("or"), al_sym("out"), int64_t{256}))
            )
          ),
          sexp(
            al_sym("portable"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pal_flags"), int64_t{4}), int64_t{0}),
              sexp(al_sym("set!"), al_sym("out"), sexp(al_sym("or"), al_sym("out"), int64_t{64}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pal_flags"), int64_t{8}), int64_t{0}),
              sexp(al_sym("set!"), al_sym("out"), sexp(al_sym("or"), al_sym("out"), int64_t{512}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pal_flags"), int64_t{16}), int64_t{0}),
              sexp(al_sym("set!"), al_sym("out"), sexp(al_sym("or"), al_sym("out"), int64_t{1024}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pal_flags"), int64_t{32}), int64_t{0}),
              sexp(al_sym("set!"), al_sym("out"), sexp(al_sym("or"), al_sym("out"), int64_t{2048}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pal_flags"), int64_t{64}), int64_t{0}),
              sexp(al_sym("set!"), al_sym("out"), sexp(al_sym("or"), al_sym("out"), int64_t{524288}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pal_flags"), int64_t{128}), int64_t{0}),
              sexp(al_sym("set!"), al_sym("out"), sexp(al_sym("or"), al_sym("out"), int64_t{131072}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pal_flags"), int64_t{256}), int64_t{0}),
              sexp(al_sym("set!"), al_sym("out"), sexp(al_sym("or"), al_sym("out"), int64_t{65536}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pal_flags"), int64_t{512}), int64_t{0}),
              sexp(al_sym("set!"), al_sym("out"), sexp(al_sym("or"), al_sym("out"), int64_t{128}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pal_flags"), int64_t{1024}), int64_t{0}),
              sexp(al_sym("set!"), al_sym("out"), sexp(al_sym("or"), al_sym("out"), int64_t{256}))
            )
          )
        ),
        sexp(al_sym("ret"), al_sym("out"))
      )
    )
  );
}

/// Normalize host errno values for guarded and raw callers.
// local
[[nodiscard]] AlVal xa_air_rt_pal_core_errno() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_pal_map_os_errno",
      sexp(sexp(al_sym("e"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("if"),
            sexp(al_sym("<="), al_sym("e"), int64_t{0}),
            sexp(al_sym("ret"), int64_t{22})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("e"), int64_t{11}),
            sexp(al_sym("ret"), int64_t{35})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("e"), int64_t{35}),
            sexp(al_sym("ret"), al_sym("e"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("e"), int64_t{35}),
            sexp(al_sym("ret"), int64_t{11})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("e"), int64_t{36}),
            sexp(al_sym("ret"), int64_t{115})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("e"), int64_t{37}),
            sexp(al_sym("ret"), int64_t{114})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("e"), int64_t{38}),
            sexp(al_sym("ret"), int64_t{88})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("e"), int64_t{39}),
            sexp(al_sym("ret"), int64_t{89})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("e"), int64_t{40}),
            sexp(al_sym("ret"), int64_t{90})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("e"), int64_t{41}),
            sexp(al_sym("ret"), int64_t{91})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("e"), int64_t{42}),
            sexp(al_sym("ret"), int64_t{92})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("e"), int64_t{43}),
            sexp(al_sym("ret"), int64_t{93})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("e"), int64_t{44}),
            sexp(al_sym("ret"), int64_t{94})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("e"), int64_t{45}),
            sexp(al_sym("ret"), int64_t{95})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("e"), int64_t{47}),
            sexp(al_sym("ret"), int64_t{97})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("e"), int64_t{48}),
            sexp(al_sym("ret"), int64_t{98})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("e"), int64_t{49}),
            sexp(al_sym("ret"), int64_t{99})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("e"), int64_t{50}),
            sexp(al_sym("ret"), int64_t{100})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("e"), int64_t{51}),
            sexp(al_sym("ret"), int64_t{101})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("e"), int64_t{52}),
            sexp(al_sym("ret"), int64_t{102})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("e"), int64_t{53}),
            sexp(al_sym("ret"), int64_t{103})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("e"), int64_t{54}),
            sexp(al_sym("ret"), int64_t{104})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("e"), int64_t{55}),
            sexp(al_sym("ret"), int64_t{105})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("e"), int64_t{56}),
            sexp(al_sym("ret"), int64_t{106})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("e"), int64_t{57}),
            sexp(al_sym("ret"), int64_t{107})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("e"), int64_t{58}),
            sexp(al_sym("ret"), int64_t{108})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("e"), int64_t{59}),
            sexp(al_sym("ret"), int64_t{109})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("e"), int64_t{60}),
            sexp(al_sym("ret"), int64_t{110})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("e"), int64_t{61}),
            sexp(al_sym("ret"), int64_t{111})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("e"), int64_t{62}),
            sexp(al_sym("ret"), int64_t{40})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("e"), int64_t{63}),
            sexp(al_sym("ret"), int64_t{36})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("e"), int64_t{64}),
            sexp(al_sym("ret"), int64_t{112})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("e"), int64_t{65}),
            sexp(al_sym("ret"), int64_t{113})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("e"), int64_t{66}),
            sexp(al_sym("ret"), int64_t{39})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("e"), int64_t{69}),
            sexp(al_sym("ret"), int64_t{122})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("e"), int64_t{70}),
            sexp(al_sym("ret"), int64_t{116})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("e"), int64_t{77}),
            sexp(al_sym("ret"), int64_t{37})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("e"), int64_t{78}),
            sexp(al_sym("ret"), int64_t{38})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("e"), int64_t{84}),
            sexp(al_sym("ret"), int64_t{75})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("e"), int64_t{89}),
            sexp(al_sym("ret"), int64_t{125})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("e"), int64_t{90}),
            sexp(al_sym("ret"), int64_t{43})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("e"), int64_t{91}),
            sexp(al_sym("ret"), int64_t{42})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("e"), int64_t{92}),
            sexp(al_sym("ret"), int64_t{84})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("e"), int64_t{94}),
            sexp(al_sym("ret"), int64_t{74})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("e"), int64_t{96}),
            sexp(al_sym("ret"), int64_t{61})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("e"), int64_t{100}),
            sexp(al_sym("ret"), int64_t{71})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("e"), int64_t{101}),
            sexp(al_sym("ret"), int64_t{62})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("e"), int64_t{102}),
            sexp(al_sym("ret"), int64_t{95})
          ),
          sexp(al_sym("ret"), int64_t{5})
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("e"), int64_t{0}),
              int64_t{22},
              al_sym("e")
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_neg_errno",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("ep"), al_sym("i64"), sexp(al_sym("call-ext-raw"), "__error", int64_t{0}))),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("ep"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{-22})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("e"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("ep")), int64_t{0})
                  )
                )
              ),
              sexp(
                al_sym("ret"),
                sexp(al_sym("-"), int64_t{0}, sexp(al_sym("call"), "rt_pal_map_os_errno", al_sym("e")))
              )
            )
          )
        ),
        sexp(
          al_sym("android"),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("ep"), al_sym("i64"), sexp(al_sym("call-ext-raw"), "__errno", int64_t{0}))),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("ep"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{-22})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("e"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("ep")), int64_t{0})
                  )
                )
              ),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("-"),
                  int64_t{0},
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<="), al_sym("e"), int64_t{0}),
                    int64_t{22},
                    al_sym("e")
                  )
                )
              )
            )
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret"), int64_t{-22}))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_neg_errno_raw",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("ep"), al_sym("i64"), sexp(al_sym("call-ext-raw"), "__error", int64_t{0}))),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("ep"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{-22})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("e"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("ep")), int64_t{0})
                  )
                )
              ),
              sexp(
                al_sym("ret"),
                sexp(al_sym("-"), int64_t{0}, sexp(al_sym("call"), "rt_pal_map_os_errno", al_sym("e")))
              )
            )
          )
        ),
        sexp(
          al_sym("android"),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("ep"), al_sym("i64"), sexp(al_sym("call-ext-raw"), "__errno", int64_t{0}))),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("ep"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{-22})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("e"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("ep")), int64_t{0})
                  )
                )
              ),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("-"),
                  int64_t{0},
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<="), al_sym("e"), int64_t{0}),
                    int64_t{22},
                    al_sym("e")
                  )
                )
              )
            )
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret"), int64_t{-22}))
      )
    )
  );
}

/// Provide PAL mappings, page advice, protection, and JIT memory primitives.
// local
[[nodiscard]] AlVal xa_air_rt_pal_core_memory() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_pal_mmap_anon",
      sexp(sexp(al_sym("sz"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("m"),
                al_sym("i64"),
                sexp(
                  al_sym("call-ext-raw"),
                  "mmap",
                  int64_t{0},
                  int64_t{0},
                  al_sym("sz"),
                  int64_t{3},
                  int64_t{4098},
                  int64_t{-1},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("m"), int64_t{-1}),
              sexp(al_sym("tailcall"), "rt_pal_neg_errno")
            ),
            sexp(al_sym("ret"), al_sym("m"))
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("m"),
                al_sym("i64"),
                sexp(
                  al_sym("sys"),
                  al_sym("mmap"),
                  int64_t{0},
                  al_sym("sz"),
                  int64_t{3},
                  int64_t{34},
                  int64_t{-1},
                  int64_t{0}
                )
              )
            ),
            sexp(al_sym("ret"), al_sym("m"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_mmap_anon_raw",
      sexp(sexp(al_sym("sz"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("m"),
                al_sym("i64"),
                sexp(
                  al_sym("call-ext-raw"),
                  "mmap",
                  int64_t{0},
                  int64_t{0},
                  al_sym("sz"),
                  int64_t{3},
                  int64_t{4098},
                  int64_t{-1},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("m"), int64_t{-1}),
              sexp(al_sym("tailcall"), "rt_pal_neg_errno_raw")
            ),
            sexp(al_sym("ret"), al_sym("m"))
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("m"),
                al_sym("i64"),
                sexp(
                  al_sym("sys"),
                  al_sym("mmap"),
                  int64_t{0},
                  al_sym("sz"),
                  int64_t{3},
                  int64_t{34},
                  int64_t{-1},
                  int64_t{0}
                )
              )
            ),
            sexp(al_sym("ret"), al_sym("m"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_munmap",
      sexp(sexp(al_sym("addr"), al_sym("i64")), sexp(al_sym("sz"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("trunc"),
                    al_sym("i32"),
                    sexp(al_sym("call-ext-raw"), "munmap", int64_t{0}, al_sym("addr"), al_sym("sz"))
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_pal_neg_errno")
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(al_sym("ret"), sexp(al_sym("sys"), al_sym("munmap"), al_sym("addr"), al_sym("sz")))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_munmap_raw",
      sexp(sexp(al_sym("addr"), al_sym("i64")), sexp(al_sym("sz"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("trunc"),
                    al_sym("i32"),
                    sexp(al_sym("call-ext-raw"), "munmap", int64_t{0}, al_sym("addr"), al_sym("sz"))
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_pal_neg_errno_raw")
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(al_sym("ret"), sexp(al_sym("sys"), al_sym("munmap"), al_sym("addr"), al_sym("sz")))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_mprotect",
      sexp(
        sexp(al_sym("addr"), al_sym("i64")),
        sexp(al_sym("sz"), al_sym("i64")),
        sexp(al_sym("prot"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("trunc"),
                    al_sym("i32"),
                    sexp(
                      al_sym("call-ext-raw"),
                      "mprotect",
                      int64_t{0},
                      al_sym("addr"),
                      al_sym("sz"),
                      al_sym("prot")
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_pal_neg_errno")
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("ret"),
            sexp(al_sym("sys"), al_sym("mprotect"), al_sym("addr"), al_sym("sz"), al_sym("prot"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_madvise",
      sexp(
        sexp(al_sym("addr"), al_sym("i64")),
        sexp(al_sym("sz"), al_sym("i64")),
        sexp(al_sym("advice"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("apple"), sexp(al_sym("ret"), int64_t{0})),
        sexp(al_sym("windows"), sexp(al_sym("ret"), int64_t{0})),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("ret"),
            sexp(al_sym("sys"), al_sym("madvise"), al_sym("addr"), al_sym("sz"), al_sym("advice"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_mlock",
      sexp(sexp(al_sym("addr"), al_sym("i64")), sexp(al_sym("sz"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("apple"), sexp(al_sym("ret"), int64_t{-38})),
        sexp(al_sym("windows"), sexp(al_sym("ret"), int64_t{-38})),
        sexp(
          al_sym("portable"),
          sexp(al_sym("ret"), sexp(al_sym("sys"), al_sym("mlock"), al_sym("addr"), al_sym("sz")))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_mmap_file_ro",
      sexp(sexp(al_sym("fd"), al_sym("i64")), sexp(al_sym("sz"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("m"),
                al_sym("i64"),
                sexp(
                  al_sym("call-ext-raw"),
                  "mmap",
                  int64_t{0},
                  int64_t{0},
                  al_sym("sz"),
                  int64_t{1},
                  int64_t{2},
                  al_sym("fd"),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("m"), int64_t{-1}),
              sexp(al_sym("tailcall"), "rt_pal_neg_errno")
            ),
            sexp(al_sym("ret"), al_sym("m"))
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("sys"),
              al_sym("mmap"),
              int64_t{0},
              al_sym("sz"),
              int64_t{1},
              int64_t{2},
              al_sym("fd"),
              int64_t{0}
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_jit_wx",
      sexp(sexp(al_sym("write_p"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("darwin"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("prot_on"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("write_p"), int64_t{0}),
                  int64_t{0},
                  int64_t{1}
                )
              )
            ),
            sexp(
              al_sym("call-ext-raw-void"),
              "pthread_jit_write_protect_np",
              int64_t{0},
              al_sym("prot_on")
            )
          )
        ),
        sexp(al_sym("ios"), sexp(al_sym("ret"))),
        sexp(al_sym("ios-sim"), sexp(al_sym("ret"))),
        sexp(al_sym("portable"), sexp(al_sym("ret")))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_jit_alloc",
      sexp(sexp(al_sym("sz"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("darwin"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("m"),
                al_sym("i64"),
                sexp(
                  al_sym("call-ext-raw"),
                  "mmap",
                  int64_t{0},
                  int64_t{0},
                  al_sym("sz"),
                  int64_t{7},
                  int64_t{6146},
                  int64_t{-1},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("m"), int64_t{-1}),
              sexp(al_sym("tailcall"), "rt_pal_neg_errno")
            ),
            sexp(al_sym("ret"), al_sym("m"))
          )
        ),
        sexp(al_sym("ios"), sexp(al_sym("ret"), int64_t{-38})),
        sexp(al_sym("ios-sim"), sexp(al_sym("ret"), int64_t{-38})),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("sys"),
              al_sym("mmap"),
              int64_t{0},
              al_sym("sz"),
              int64_t{7},
              int64_t{34},
              int64_t{-1},
              int64_t{0}
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_jit_write_protect",
      sexp(sexp(al_sym("write_p"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("darwin"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("prot_on"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("write_p"), int64_t{0}),
                  int64_t{0},
                  int64_t{1}
                )
              )
            ),
            sexp(
              al_sym("call-ext-raw-void"),
              "pthread_jit_write_protect_np",
              int64_t{0},
              al_sym("prot_on")
            )
          )
        ),
        sexp(al_sym("ios"), sexp(al_sym("ret"))),
        sexp(al_sym("ios-sim"), sexp(al_sym("ret"))),
        sexp(al_sym("portable"), sexp(al_sym("ret")))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_jit_icache_invalidate",
      sexp(sexp(al_sym("addr"), al_sym("i64")), sexp(al_sym("sz"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("darwin"),
          sexp(
            al_sym("call-ext-raw-void"),
            "sys_icache_invalidate",
            int64_t{0},
            al_sym("addr"),
            al_sym("sz")
          )
        ),
        sexp(al_sym("ios"), sexp(al_sym("ret"))),
        sexp(al_sym("ios-sim"), sexp(al_sym("ret"))),
        sexp(al_sym("portable"), sexp(al_sym("ret")))
      )
    )
  );
}

/// Return PAL flag translation, 4-class error normalization, and memory management routines.
[[nodiscard]] AlVal xa_air_rt_pal_core_routines() {
  [[maybe_unused]] const auto _x_th_1 = xa_air_rt_pal_core_memory();
  [[maybe_unused]] const auto _x_th_2 = xa_append_fast(xa_air_rt_pal_core_errno(), _x_th_1);
  return xa_append_fast(xa_air_rt_pal_core_open_flags(), _x_th_2);
}

/// Provide basic thread creation, handle lookup, and joins.
// local
[[nodiscard]] AlVal xa_air_rt_pal_sync_net_threads() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_pal_thread_spawn",
      sexp(
        sexp(al_sym("fn_ptr"), al_sym("i64")),
        sexp(al_sym("arg"), al_sym("i64")),
        sexp(al_sym("out_tid"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("trunc"),
                    al_sym("i32"),
                    sexp(
                      al_sym("call-ext-raw"),
                      "pthread_create",
                      int64_t{0},
                      al_sym("out_tid"),
                      int64_t{0},
                      al_sym("fn_ptr"),
                      al_sym("arg")
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("rc"), int64_t{0}),
              sexp(
                al_sym("ret"),
                sexp(al_sym("-"), int64_t{0}, sexp(al_sym("call"), "rt_pal_map_os_errno", al_sym("rc")))
              )
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_clone_thread",
                  al_sym("fn_ptr"),
                  al_sym("arg"),
                  al_sym("out_tid"),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
              sexp(al_sym("ret"), al_sym("rc"))
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_spawn_thread",
      sexp(
        sexp(al_sym("entry"), al_sym("i64")),
        sexp(al_sym("arg"), al_sym("i64")),
        sexp(al_sym("sbase"), al_sym("i64")),
        sexp(al_sym("ssz"), al_sym("i64")),
        sexp(al_sym("tc"), al_sym("i64")),
        sexp(al_sym("counted"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("static"),
          sexp(
            al_sym("tailcall"),
            "rt_clone_thread",
            al_sym("entry"),
            al_sym("arg"),
            sexp(al_sym("+"), al_sym("sbase"), sexp(al_sym("-"), al_sym("ssz"), int64_t{16})),
            al_sym("tc")
          )
        ),
        sexp(
          al_sym("linux"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("desc"),
                al_sym("i64"),
                sexp(al_sym("+"), al_sym("sbase"), sexp(al_sym("-"), al_sym("ssz"), int64_t{64}))
              ),
              sexp(al_sym("dp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("desc"))),
              sexp(
                al_sym("attr_i"),
                al_sym("i64"),
                sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{128}))
              ),
              sexp(
                al_sym("hout_i"),
                al_sym("i64"),
                sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
              )
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{0}, al_sym("entry")),
            sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{8}, al_sym("arg")),
            sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{16}, al_sym("tc")),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("dp"),
              int64_t{24},
              sexp(al_sym("tc-load"), al_sym("ffi-host-gs"))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("hout_i")),
              int64_t{0},
              int64_t{0}
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("arc"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("trunc"),
                      al_sym("i32"),
                      sexp(al_sym("call-ext-raw"), "pthread_attr_init", int64_t{0}, al_sym("attr_i"))
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("arc"), int64_t{0}),
                sexp(
                  al_sym("ret"),
                  sexp(
                    al_sym("-"),
                    int64_t{0},
                    sexp(al_sym("call"), "rt_pal_map_os_errno", al_sym("arc"))
                  )
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("src"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("trunc"),
                      al_sym("i32"),
                      sexp(
                        al_sym("call-ext-raw"),
                        "pthread_attr_setstack",
                        int64_t{0},
                        al_sym("attr_i"),
                        sexp(al_sym("+"), al_sym("sbase"), int64_t{4096}),
                        sexp(al_sym("-"), al_sym("ssz"), int64_t{4160})
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("src"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-ext-raw-void"), "pthread_attr_destroy", int64_t{0}, al_sym("attr_i")),
                  sexp(
                    al_sym("ret"),
                    sexp(
                      al_sym("-"),
                      int64_t{0},
                      sexp(al_sym("call"), "rt_pal_map_os_errno", al_sym("src"))
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("counted"), int64_t{0}),
              sexp(
                al_sym("xadd"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_thr_live")),
                int64_t{0},
                int64_t{1}
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("crc"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("trunc"),
                      al_sym("i32"),
                      sexp(
                        al_sym("call-ext-raw"),
                        "pthread_create",
                        int64_t{0},
                        al_sym("hout_i"),
                        al_sym("attr_i"),
                        sexp(al_sym("sym-addr"), "rt_thr_pthread_start"),
                        al_sym("desc")
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("call-ext-raw-void"), "pthread_attr_destroy", int64_t{0}, al_sym("attr_i")),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("crc"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("counted"), int64_t{0}),
                    sexp(
                      al_sym("xadd"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_thr_live")),
                      int64_t{0},
                      int64_t{-1}
                    )
                  ),
                  sexp(
                    al_sym("ret"),
                    sexp(
                      al_sym("-"),
                      int64_t{0},
                      sexp(al_sym("call"), "rt_pal_map_os_errno", al_sym("crc"))
                    )
                  )
                )
              ),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("hout_i")),
                  int64_t{0}
                )
              )
            )
          )
        ),
        sexp(
          al_sym("android"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("hout_i"),
                al_sym("i64"),
                sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
              ),
              sexp(
                al_sym("lib_p"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("counted"), int64_t{0}),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("load-acq"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_init_state")),
                        int64_t{0}
                      ),
                      int64_t{0}
                    )
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              ),
              sexp(al_sym("rc"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("hout_i")),
              int64_t{0},
              int64_t{0}
            ),
            sexp(
              al_sym("set!"),
              al_sym("rc"),
              sexp(
                al_sym("call"),
                "rt_pal_thread_spawn_tc_opts",
                al_sym("entry"),
                al_sym("arg"),
                al_sym("tc"),
                al_sym("hout_i"),
                al_sym("lib_p"),
                al_sym("lib_p")
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
              sexp(al_sym("ret"), al_sym("rc"))
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("hout_i")),
                int64_t{0}
              )
            )
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("tailcall"),
            "rt_clone_thread",
            al_sym("entry"),
            al_sym("arg"),
            sexp(al_sym("+"), al_sym("sbase"), sexp(al_sym("-"), al_sym("ssz"), int64_t{16})),
            al_sym("tc")
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_thread_handle",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("static"), sexp(al_sym("ret"), sexp(al_sym("sys"), al_sym("gettid")))),
        sexp(
          al_sym("linux"),
          sexp(al_sym("ret"), sexp(al_sym("call-ext-raw"), "pthread_self", int64_t{0}))
        ),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_init_state")),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("or"),
                sexp(al_sym("call-ext-raw"), "pthread_self", int64_t{0}),
                sexp(al_sym("shl"), int64_t{1}, int64_t{63})
              )
            )
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("android"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_init_state")),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("or"),
                sexp(al_sym("call-ext-raw"), "pthread_self", int64_t{0}),
                sexp(al_sym("shl"), int64_t{1}, int64_t{63})
              )
            )
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret"), sexp(al_sym("sys"), al_sym("gettid"))))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_thread_tryjoin",
      sexp(sexp(al_sym("h"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("static"), sexp(al_sym("ret"), int64_t{0})),
        sexp(
          al_sym("linux"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("sext"),
                al_sym("i64"),
                sexp(
                  al_sym("trunc"),
                  al_sym("i32"),
                  sexp(al_sym("call-ext-raw"), "pthread_tryjoin_np", int64_t{0}, al_sym("h"), int64_t{0})
                )
              ),
              int64_t{0}
            ),
            sexp(al_sym("ret"), int64_t{1})
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret"), int64_t{0}))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_thread_join",
      sexp(sexp(al_sym("h"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("static"), sexp(al_sym("ret"))),
        sexp(
          al_sym("linux"),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("h"), int64_t{0}),
            sexp(al_sym("call-ext-raw-void"), "pthread_join", int64_t{0}, al_sym("h"), int64_t{0})
          ),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("android"),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("h"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("call-ext-raw-void"),
                "pthread_join",
                int64_t{0},
                sexp(al_sym("and"), al_sym("h"), int64_t{9223372036854775807LL}),
                int64_t{0}
              ),
              sexp(al_sym("ret"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("h"), int64_t{0}),
            sexp(al_sym("call-ext-raw-void"), "pthread_join", int64_t{0}, al_sym("h"), int64_t{0})
          ),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("h"), int64_t{0}),
            sexp(
              al_sym("call-ext-raw-void"),
              "pthread_join",
              int64_t{0},
              sexp(al_sym("and"), al_sym("h"), int64_t{9223372036854775807LL}),
              int64_t{0}
            )
          ),
          sexp(al_sym("ret"))
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret")))
      )
    )
  );
}

/// Provide pthread trampoline setup, teardown, and the fail-closed fallback.
// local
[[nodiscard]] AlVal xa_air_rt_pal_sync_net_trampoline() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_pal_pthread_trampoline_prep",
      sexp(sexp(al_sym("pkt"), al_sym("i64")), sexp(al_sym("out_buf"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pkt"))),
              sexp(al_sym("op"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("out_buf"))),
              sexp(
                al_sym("entry_fn"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("pp"), int64_t{0})
              ),
              sexp(
                al_sym("arg"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("pp"), int64_t{8})
              ),
              sexp(
                al_sym("tc"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("pp"), int64_t{16})
              )
            ),
            sexp(al_sym("call-ext-raw-void"), "free", int64_t{0}, al_sym("pkt")),
            sexp(al_sym("store"), al_sym("i64"), al_sym("op"), int64_t{0}, al_sym("entry_fn")),
            sexp(al_sym("store"), al_sym("i64"), al_sym("op"), int64_t{8}, al_sym("arg")),
            sexp(al_sym("store"), al_sym("i64"), al_sym("op"), int64_t{16}, al_sym("tc")),
            sexp(al_sym("store"), al_sym("i64"), al_sym("op"), int64_t{24}, int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("slim"), al_sym("i64"), sexp(al_sym("call"), "rt_pal_stack_limit_raw"))),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{504})),
                int64_t{0},
                al_sym("slim")
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{70072})),
              int64_t{0},
              int64_t{1}
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_init_state")),
                  int64_t{0}
                ),
                int64_t{1}
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("key"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_tc_key")),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("call-ext-raw-void"),
                  "pthread_setspecific",
                  int64_t{0},
                  al_sym("key"),
                  al_sym("tc")
                ),
                sexp(al_sym("store"), al_sym("i64"), al_sym("op"), int64_t{24}, int64_t{1})
              )
            ),
            sexp(al_sym("ret"))
          )
        ),
        sexp(
          al_sym("android"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pkt"))),
              sexp(al_sym("op"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("out_buf"))),
              sexp(
                al_sym("entry_fn"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("pp"), int64_t{0})
              ),
              sexp(
                al_sym("arg"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("pp"), int64_t{8})
              ),
              sexp(
                al_sym("tc"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("pp"), int64_t{16})
              )
            ),
            sexp(al_sym("call-ext-raw-void"), "free", int64_t{0}, al_sym("pkt")),
            sexp(al_sym("store"), al_sym("i64"), al_sym("op"), int64_t{0}, al_sym("entry_fn")),
            sexp(al_sym("store"), al_sym("i64"), al_sym("op"), int64_t{8}, al_sym("arg")),
            sexp(al_sym("store"), al_sym("i64"), al_sym("op"), int64_t{16}, al_sym("tc")),
            sexp(al_sym("store"), al_sym("i64"), al_sym("op"), int64_t{24}, int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("slim"), al_sym("i64"), sexp(al_sym("call"), "rt_pal_stack_limit_raw"))),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{504})),
                int64_t{0},
                al_sym("slim")
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{70072})),
              int64_t{0},
              int64_t{1}
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_init_state")),
                  int64_t{0}
                ),
                int64_t{1}
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("key"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_tc_key")),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("call-ext-raw-void"),
                  "pthread_setspecific",
                  int64_t{0},
                  al_sym("key"),
                  al_sym("tc")
                ),
                sexp(al_sym("store"), al_sym("i64"), al_sym("op"), int64_t{24}, int64_t{1})
              )
            ),
            sexp(al_sym("ret"))
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret")))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_pthread_trampoline_fini",
      sexp(sexp(al_sym("tls_bound"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("tls_bound"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("key"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_tc_key")),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("call-ext-raw-void"),
                "pthread_setspecific",
                int64_t{0},
                al_sym("key"),
                int64_t{0}
              )
            )
          ),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("android"),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("tls_bound"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("key"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_tc_key")),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("call-ext-raw-void"),
                "pthread_setspecific",
                int64_t{0},
                al_sym("key"),
                int64_t{0}
              )
            )
          ),
          sexp(al_sym("ret"))
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret")))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_pthread_trampoline",
      sexp(sexp(al_sym("pkt"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(al_sym("call-ext-raw-void"), "abort", int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("android"),
          sexp(al_sym("call-ext-raw-void"), "abort", int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret"), int64_t{0}))
      )
    )
  );
}

/// Start runtime threads with a thread context and optional join handle.
// local
[[nodiscard]] AlVal xa_air_rt_pal_sync_net_spawn_tc() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_pal_thread_spawn_tc_opts",
      sexp(
        sexp(al_sym("entry_fn"), al_sym("i64")),
        sexp(al_sym("arg"), al_sym("i64")),
        sexp(al_sym("tc"), al_sym("i64")),
        sexp(al_sym("out_tid"), al_sym("i64")),
        sexp(al_sym("joinable"), al_sym("i64")),
        sexp(al_sym("counted"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("=="),
                al_sym("entry_fn"),
                sexp(al_sym("sym-addr"), "rt_pal_pthread_trampoline_prep")
              ),
              sexp(
                al_sym("=="),
                al_sym("entry_fn"),
                sexp(al_sym("sym-addr"), "rt_pal_pthread_trampoline_fini")
              )
            ),
            sexp(al_sym("ret"), int64_t{-22})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("pkt"),
                al_sym("i64"),
                sexp(al_sym("call-ext-raw"), "malloc", int64_t{0}, int64_t{32})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("pkt"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{-12})
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pkt")))),
              sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{0}, al_sym("entry_fn")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("arg")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{16}, al_sym("tc")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{24}, int64_t{0})
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("attr_i"),
                  al_sym("i64"),
                  sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{64}))
                ),
                sexp(
                  al_sym("rc1"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("trunc"),
                      al_sym("i32"),
                      sexp(al_sym("call-ext-raw"), "pthread_attr_init", int64_t{0}, al_sym("attr_i"))
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("rc1"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-ext-raw-void"), "free", int64_t{0}, al_sym("pkt")),
                  sexp(
                    al_sym("ret"),
                    sexp(
                      al_sym("-"),
                      int64_t{0},
                      sexp(al_sym("call"), "rt_pal_map_os_errno", al_sym("rc1"))
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("joinable"), int64_t{0}),
                sexp(
                  al_sym("call-ext-raw-void"),
                  "pthread_attr_setdetachstate",
                  int64_t{0},
                  al_sym("attr_i"),
                  int64_t{2}
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("rc2"),
                    al_sym("i64"),
                    sexp(
                      al_sym("sext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("trunc"),
                        al_sym("i32"),
                        sexp(
                          al_sym("call-ext-raw"),
                          "pthread_attr_setstacksize",
                          int64_t{0},
                          al_sym("attr_i"),
                          int64_t{8388608}
                        )
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("rc2"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("call-ext-raw-void"), "pthread_attr_destroy", int64_t{0}, al_sym("attr_i")),
                    sexp(al_sym("call-ext-raw-void"), "free", int64_t{0}, al_sym("pkt")),
                    sexp(
                      al_sym("ret"),
                      sexp(
                        al_sym("-"),
                        int64_t{0},
                        sexp(al_sym("call"), "rt_pal_map_os_errno", al_sym("rc2"))
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("counted"), int64_t{0}),
                  sexp(
                    al_sym("xadd"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_thr_live")),
                    int64_t{0},
                    int64_t{1}
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("rc3"),
                      al_sym("i64"),
                      sexp(
                        al_sym("sext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("trunc"),
                          al_sym("i32"),
                          sexp(
                            al_sym("call-ext-raw"),
                            "pthread_create",
                            int64_t{0},
                            al_sym("out_tid"),
                            al_sym("attr_i"),
                            sexp(al_sym("sym-addr"), "rt_pal_pthread_trampoline"),
                            al_sym("pkt")
                          )
                        )
                      )
                    )
                  ),
                  sexp(al_sym("call-ext-raw-void"), "pthread_attr_destroy", int64_t{0}, al_sym("attr_i")),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("rc3"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("counted"), int64_t{0}),
                        sexp(
                          al_sym("xadd"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_thr_live")),
                          int64_t{0},
                          int64_t{-1}
                        )
                      ),
                      sexp(al_sym("call-ext-raw-void"), "free", int64_t{0}, al_sym("pkt")),
                      sexp(
                        al_sym("ret"),
                        sexp(
                          al_sym("-"),
                          int64_t{0},
                          sexp(al_sym("call"), "rt_pal_map_os_errno", al_sym("rc3"))
                        )
                      )
                    )
                  ),
                  sexp(al_sym("ret"), int64_t{0})
                )
              )
            )
          )
        ),
        sexp(
          al_sym("android"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("=="),
                al_sym("entry_fn"),
                sexp(al_sym("sym-addr"), "rt_pal_pthread_trampoline_prep")
              ),
              sexp(
                al_sym("=="),
                al_sym("entry_fn"),
                sexp(al_sym("sym-addr"), "rt_pal_pthread_trampoline_fini")
              )
            ),
            sexp(al_sym("ret"), int64_t{-22})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("pkt"),
                al_sym("i64"),
                sexp(al_sym("call-ext-raw"), "malloc", int64_t{0}, int64_t{32})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("pkt"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{-12})
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pkt")))),
              sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{0}, al_sym("entry_fn")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("arg")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{16}, al_sym("tc")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{24}, int64_t{0})
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("attr_i"),
                  al_sym("i64"),
                  sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{64}))
                ),
                sexp(
                  al_sym("rc1"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("trunc"),
                      al_sym("i32"),
                      sexp(al_sym("call-ext-raw"), "pthread_attr_init", int64_t{0}, al_sym("attr_i"))
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("rc1"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-ext-raw-void"), "free", int64_t{0}, al_sym("pkt")),
                  sexp(
                    al_sym("ret"),
                    sexp(
                      al_sym("-"),
                      int64_t{0},
                      sexp(al_sym("call"), "rt_pal_map_os_errno", al_sym("rc1"))
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("joinable"), int64_t{0}),
                  sexp(al_sym("!="), al_sym("entry_fn"), sexp(al_sym("sym-addr"), "rt_pool_worker_entry"))
                ),
                sexp(
                  al_sym("call-ext-raw-void"),
                  "pthread_attr_setdetachstate",
                  int64_t{0},
                  al_sym("attr_i"),
                  int64_t{1}
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("rc2"),
                    al_sym("i64"),
                    sexp(
                      al_sym("sext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("trunc"),
                        al_sym("i32"),
                        sexp(
                          al_sym("call-ext-raw"),
                          "pthread_attr_setstacksize",
                          int64_t{0},
                          al_sym("attr_i"),
                          int64_t{8388608}
                        )
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("rc2"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("call-ext-raw-void"), "pthread_attr_destroy", int64_t{0}, al_sym("attr_i")),
                    sexp(al_sym("call-ext-raw-void"), "free", int64_t{0}, al_sym("pkt")),
                    sexp(
                      al_sym("ret"),
                      sexp(
                        al_sym("-"),
                        int64_t{0},
                        sexp(al_sym("call"), "rt_pal_map_os_errno", al_sym("rc2"))
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("counted"), int64_t{0}),
                  sexp(
                    al_sym("xadd"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_thr_live")),
                    int64_t{0},
                    int64_t{1}
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("rc3"),
                      al_sym("i64"),
                      sexp(
                        al_sym("sext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("trunc"),
                          al_sym("i32"),
                          sexp(
                            al_sym("call-ext-raw"),
                            "pthread_create",
                            int64_t{0},
                            al_sym("out_tid"),
                            al_sym("attr_i"),
                            sexp(al_sym("sym-addr"), "rt_pal_pthread_trampoline"),
                            al_sym("pkt")
                          )
                        )
                      )
                    )
                  ),
                  sexp(al_sym("call-ext-raw-void"), "pthread_attr_destroy", int64_t{0}, al_sym("attr_i")),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("rc3"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("counted"), int64_t{0}),
                        sexp(
                          al_sym("xadd"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_thr_live")),
                          int64_t{0},
                          int64_t{-1}
                        )
                      ),
                      sexp(al_sym("call-ext-raw-void"), "free", int64_t{0}, al_sym("pkt")),
                      sexp(
                        al_sym("ret"),
                        sexp(
                          al_sym("-"),
                          int64_t{0},
                          sexp(al_sym("call"), "rt_pal_map_os_errno", al_sym("rc3"))
                        )
                      )
                    )
                  ),
                  sexp(al_sym("ret"), int64_t{0})
                )
              )
            )
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret"), int64_t{-38}))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_thread_spawn_tc",
      sexp(
        sexp(al_sym("entry_fn"), al_sym("i64")),
        sexp(al_sym("arg"), al_sym("i64")),
        sexp(al_sym("tc"), al_sym("i64")),
        sexp(al_sym("out_tid"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_pal_thread_spawn_tc_opts",
        al_sym("entry_fn"),
        al_sym("arg"),
        al_sym("tc"),
        al_sym("out_tid"),
        int64_t{0},
        int64_t{0}
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_thread_spawn_tc_lib",
      sexp(
        sexp(al_sym("entry_fn"), al_sym("i64")),
        sexp(al_sym("arg"), al_sym("i64")),
        sexp(al_sym("tc"), al_sym("i64")),
        sexp(al_sym("out_tid"), al_sym("i64")),
        sexp(al_sym("counted"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_init_state")),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("tailcall"),
              "rt_pal_thread_spawn_tc_opts",
              al_sym("entry_fn"),
              al_sym("arg"),
              al_sym("tc"),
              al_sym("out_tid"),
              int64_t{1},
              al_sym("counted")
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_pal_thread_spawn_tc_opts",
            al_sym("entry_fn"),
            al_sym("arg"),
            al_sym("tc"),
            al_sym("out_tid"),
            int64_t{0},
            int64_t{0}
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret"), int64_t{-38}))
      )
    )
  );
}

/// Cache OS page size and initial main-stack VMA end from auxv once per process (never reset on shutdown).
// local
[[nodiscard]] AlVal xa_air_rt_pal_sync_net_auxv() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_pal_auxv_query",
      sexp(sexp(al_sym("want_top"), al_sym("i64")), sexp(al_sym("fp"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("static"), sexp(al_sym("ret"), int64_t{0})),
        sexp(al_sym("apple"), sexp(al_sym("ret"), int64_t{0})),
        sexp(al_sym("windows"), sexp(al_sym("ret"), int64_t{0})),
        sexp(
          al_sym("x86-64-linux"),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("want_top"), int64_t{0}),
            sexp(al_sym("ret"), int64_t{4096})
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("tp"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_pal_main_stk_top"))
                )
              ),
              sexp(
                al_sym("ctop"),
                al_sym("i64"),
                sexp(al_sym("load-acq"), al_sym("i64"), al_sym("tp"), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("!="), al_sym("ctop"), int64_t{0}),
                sexp(al_sym("=="), al_sym("want_top"), int64_t{2})
              ),
              sexp(al_sym("ret"), al_sym("ctop"))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("execfn"),
                  al_sym("i64"),
                  sexp(al_sym("call-ext-raw"), "getauxval", int64_t{0}, int64_t{31})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("execfn"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("store-rel"), al_sym("i64"), al_sym("tp"), int64_t{0}, int64_t{1}),
                  sexp(al_sym("ret"), int64_t{1})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("u>"), al_sym("execfn"), al_sym("fp")),
                  sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("execfn"), al_sym("fp")), int64_t{67108864})
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(al_sym("p"), al_sym("i64"), al_sym("execfn")),
                    sexp(al_sym("n"), al_sym("i64"), int64_t{0})
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("<"), al_sym("n"), int64_t{4096}),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{0})
                        ),
                        int64_t{0}
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{1})),
                    sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), int64_t{1}))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("n"), int64_t{4096}),
                    sexp(
                      al_sym("let"),
                      sexp(sexp(al_sym("end"), al_sym("i64"), sexp(al_sym("+"), al_sym("p"), int64_t{1}))),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("u<="), al_sym("end"), int64_t{-4096}),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("top"),
                              al_sym("i64"),
                              sexp(al_sym("and"), sexp(al_sym("+"), al_sym("end"), int64_t{4095}), int64_t{-4096})
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("u>"), al_sym("top"), al_sym("fp")),
                            sexp(
                              al_sym("progn"),
                              sexp(al_sym("store-rel"), al_sym("i64"), al_sym("tp"), int64_t{0}, al_sym("top")),
                              sexp(al_sym("ret"), al_sym("top"))
                            )
                          )
                        )
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("ret"), int64_t{0})
            )
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("cp"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_pal_auxv_cache"))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("want_top"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("cpg"),
                    al_sym("i64"),
                    sexp(al_sym("load-acq"), al_sym("i64"), al_sym("cp"), int64_t{0})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("cpg"), int64_t{0}),
                  sexp(al_sym("ret"), al_sym("cpg"))
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("ctop"),
                    al_sym("i64"),
                    sexp(al_sym("load-acq"), al_sym("i64"), al_sym("cp"), int64_t{8})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("!="), al_sym("ctop"), int64_t{0}),
                    sexp(al_sym("=="), al_sym("want_top"), int64_t{2})
                  ),
                  sexp(al_sym("ret"), al_sym("ctop"))
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("pth"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16})),
                sexp(al_sym("buf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{512})),
                sexp(al_sym("afd"), al_sym("i64"), int64_t{-4}),
                sexp(al_sym("have"), al_sym("i64"), int64_t{0}),
                sexp(al_sym("pg"), al_sym("i64"), int64_t{4096}),
                sexp(al_sym("execfn"), al_sym("i64"), int64_t{0}),
                sexp(al_sym("done"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                al_sym("pth"),
                int64_t{0},
                sexp(al_sym("trunc"), al_sym("i32"), int64_t{1869770799})
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                al_sym("pth"),
                int64_t{4},
                sexp(al_sym("trunc"), al_sym("i32"), int64_t{1702047587})
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                al_sym("pth"),
                int64_t{8},
                sexp(al_sym("trunc"), al_sym("i32"), int64_t{1630496364})
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                al_sym("pth"),
                int64_t{12},
                sexp(al_sym("trunc"), al_sym("i32"), int64_t{7764085})
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("=="), al_sym("afd"), int64_t{-4}),
                sexp(
                  al_sym("set!"),
                  al_sym("afd"),
                  sexp(
                    al_sym("sys"),
                    al_sym("openat"),
                    int64_t{-100},
                    sexp(al_sym("ptr->i64"), al_sym("pth")),
                    int64_t{524288},
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("afd"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("afd"), int64_t{-24}),
                      sexp(al_sym("!="), al_sym("afd"), int64_t{-23}),
                      sexp(al_sym("!="), al_sym("afd"), int64_t{-12})
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("store-rel"), al_sym("i64"), al_sym("cp"), int64_t{0}, int64_t{4096}),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("want_top"), int64_t{0}),
                        sexp(al_sym("store-rel"), al_sym("i64"), al_sym("cp"), int64_t{8}, int64_t{1})
                      )
                    )
                  ),
                  sexp(
                    al_sym("ret"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("want_top"), int64_t{0}),
                      int64_t{4096},
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("=="), al_sym("done"), int64_t{0}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("nr"),
                      al_sym("i64"),
                      sexp(
                        al_sym("sys"),
                        al_sym("read"),
                        al_sym("afd"),
                        sexp(al_sym("+"), sexp(al_sym("ptr->i64"), al_sym("buf")), al_sym("have")),
                        sexp(al_sym("-"), int64_t{512}, al_sym("have"))
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("nr"), int64_t{-4}),
                    sexp(al_sym("continue"))
                  ),
                  sexp(al_sym("if"), sexp(al_sym("<="), al_sym("nr"), int64_t{0}), sexp(al_sym("break"))),
                  sexp(al_sym("set!"), al_sym("have"), sexp(al_sym("+"), al_sym("have"), al_sym("nr"))),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("off"), al_sym("i64"), int64_t{0})),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("<="), sexp(al_sym("+"), al_sym("off"), int64_t{16}), al_sym("have")),
                      sexp(
                        al_sym("let*"),
                        sexp(
                          sexp(
                            al_sym("ep"),
                            al_sym("ptr"),
                            sexp(
                              al_sym("i64->ptr"),
                              sexp(al_sym("+"), sexp(al_sym("ptr->i64"), al_sym("buf")), al_sym("off"))
                            )
                          ),
                          sexp(
                            al_sym("at"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{0})
                          ),
                          sexp(
                            al_sym("av"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{8})
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("at"), int64_t{6}),
                          sexp(al_sym("set!"), al_sym("pg"), al_sym("av"))
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("at"), int64_t{31}),
                          sexp(al_sym("set!"), al_sym("execfn"), al_sym("av"))
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("at"), int64_t{0}),
                          sexp(
                            al_sym("progn"),
                            sexp(al_sym("set!"), al_sym("done"), int64_t{1}),
                            sexp(al_sym("break"))
                          )
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), int64_t{16}))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("done"), int64_t{0}),
                      sexp(
                        al_sym("let"),
                        sexp(sexp(al_sym("rem"), al_sym("i64"), sexp(al_sym("-"), al_sym("have"), al_sym("off")))),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("and"),
                            sexp(al_sym(">"), al_sym("rem"), int64_t{0}),
                            sexp(al_sym(">"), al_sym("off"), int64_t{0})
                          ),
                          sexp(
                            al_sym("memcpy"),
                            al_sym("buf"),
                            sexp(
                              al_sym("i64->ptr"),
                              sexp(al_sym("+"), sexp(al_sym("ptr->i64"), al_sym("buf")), al_sym("off"))
                            ),
                            al_sym("rem")
                          )
                        ),
                        sexp(al_sym("set!"), al_sym("have"), al_sym("rem"))
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("sys-void"), al_sym("close"), al_sym("afd")),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("<"), al_sym("pg"), int64_t{4096}),
                  sexp(al_sym(">"), al_sym("pg"), int64_t{65536}),
                  sexp(
                    al_sym("!="),
                    sexp(al_sym("and"), al_sym("pg"), sexp(al_sym("-"), al_sym("pg"), int64_t{1})),
                    int64_t{0}
                  )
                ),
                sexp(al_sym("set!"), al_sym("pg"), int64_t{4096})
              ),
              sexp(al_sym("store-rel"), al_sym("i64"), al_sym("cp"), int64_t{0}, al_sym("pg")),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("want_top"), int64_t{0}),
                sexp(al_sym("ret"), al_sym("pg"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("execfn"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("store-rel"), al_sym("i64"), al_sym("cp"), int64_t{8}, int64_t{1}),
                  sexp(al_sym("ret"), int64_t{1})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("u>"), al_sym("execfn"), al_sym("fp")),
                  sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("execfn"), al_sym("fp")), int64_t{67108864})
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(al_sym("p"), al_sym("i64"), al_sym("execfn")),
                    sexp(al_sym("n"), al_sym("i64"), int64_t{0})
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("<"), al_sym("n"), int64_t{4096}),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{0})
                        ),
                        int64_t{0}
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{1})),
                    sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), int64_t{1}))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("n"), int64_t{4096}),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(al_sym("end"), al_sym("i64"), sexp(al_sym("+"), al_sym("p"), int64_t{1})),
                        sexp(al_sym("pm"), al_sym("i64"), sexp(al_sym("-"), al_sym("pg"), int64_t{1}))
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("u<="), al_sym("end"), sexp(al_sym("-"), int64_t{-1}, al_sym("pm"))),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("top"),
                              al_sym("i64"),
                              sexp(
                                al_sym("and"),
                                sexp(al_sym("+"), al_sym("end"), al_sym("pm")),
                                sexp(al_sym("xor"), al_sym("pm"), int64_t{-1})
                              )
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("u>"), al_sym("top"), al_sym("fp")),
                            sexp(
                              al_sym("progn"),
                              sexp(al_sym("store-rel"), al_sym("i64"), al_sym("cp"), int64_t{8}, al_sym("top")),
                              sexp(al_sym("ret"), al_sym("top"))
                            )
                          )
                        )
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("ret"), int64_t{0})
            )
          )
        )
      )
    )
  );
}

/// Expose thread identity, stack bounds, and scheduler yield.
// local
[[nodiscard]] AlVal xa_air_rt_pal_sync_net_stack_and_yield() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_pal_tid",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("tid_i"),
                al_sym("i64"),
                sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
              ),
              sexp(
                al_sym("_rc"),
                al_sym("i64"),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("trunc"),
                    al_sym("i32"),
                    sexp(
                      al_sym("call-ext-raw"),
                      "pthread_threadid_np",
                      int64_t{0},
                      int64_t{0},
                      al_sym("tid_i")
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("tid_i")),
                int64_t{0}
              )
            )
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret"), sexp(al_sym("sys"), al_sym("gettid"))))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_stack_limit",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("self"),
                al_sym("i64"),
                sexp(al_sym("call-ext-raw"), "pthread_self", int64_t{0})
              ),
              sexp(
                al_sym("top"),
                al_sym("i64"),
                sexp(al_sym("call-ext-raw"), "pthread_get_stackaddr_np", int64_t{0}, al_sym("self"))
              ),
              sexp(
                al_sym("sz"),
                al_sym("i64"),
                sexp(al_sym("call-ext-raw"), "pthread_get_stacksize_np", int64_t{0}, al_sym("self"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("u>"), al_sym("top"), al_sym("sz")),
                sexp(al_sym("u>="), al_sym("sz"), int64_t{131072})
              ),
              sexp(
                al_sym("ret"),
                sexp(al_sym("+"), sexp(al_sym("-"), al_sym("top"), al_sym("sz")), int64_t{65536})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("u>"), al_sym("top"), al_sym("sz")),
                sexp(al_sym("u>="), al_sym("sz"), int64_t{32768})
              ),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("-"), al_sym("top"), al_sym("sz")),
                  sexp(al_sym("shr"), al_sym("sz"), int64_t{1})
                )
              )
            ),
            sexp(al_sym("ret"), sexp(al_sym("-"), sexp(al_sym("fp-get")), int64_t{524288}))
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("lim"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_main_stk_limit")),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("lim"), int64_t{0}),
              sexp(al_sym("ret"), al_sym("lim"))
            ),
            sexp(al_sym("ret"), sexp(al_sym("-"), sexp(al_sym("fp-get")), int64_t{6291456}))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_stack_limit_raw",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("static"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("lim"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_main_stk_limit")),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("lim"), int64_t{0}),
              sexp(al_sym("ret"), al_sym("lim"))
            ),
            sexp(al_sym("ret"), sexp(al_sym("-"), sexp(al_sym("fp-get")), int64_t{524288}))
          )
        ),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("fp"), al_sym("i64"), sexp(al_sym("fp-get"))),
              sexp(
                al_sym("self"),
                al_sym("i64"),
                sexp(al_sym("call-ext-raw"), "pthread_self", int64_t{0})
              ),
              sexp(
                al_sym("top"),
                al_sym("i64"),
                sexp(al_sym("call-ext-raw"), "pthread_get_stackaddr_np", int64_t{0}, al_sym("self"))
              ),
              sexp(
                al_sym("sz"),
                al_sym("i64"),
                sexp(al_sym("call-ext-raw"), "pthread_get_stacksize_np", int64_t{0}, al_sym("self"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("u>"), al_sym("top"), al_sym("sz")),
                sexp(al_sym("!="), al_sym("sz"), int64_t{0})
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("base"), al_sym("i64"), sexp(al_sym("-"), al_sym("top"), al_sym("sz")))),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("u>"), al_sym("fp"), al_sym("base")),
                    sexp(al_sym("u<"), al_sym("fp"), al_sym("top"))
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u>="), al_sym("sz"), int64_t{131072}),
                      sexp(al_sym("ret"), sexp(al_sym("+"), al_sym("base"), int64_t{65536}))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u>="), al_sym("sz"), int64_t{32768}),
                      sexp(
                        al_sym("ret"),
                        sexp(al_sym("+"), al_sym("base"), sexp(al_sym("shr"), al_sym("sz"), int64_t{1}))
                      )
                    )
                  )
                ),
                sexp(al_sym("ret"), int64_t{-1})
              )
            ),
            sexp(al_sym("ret"), sexp(al_sym("-"), al_sym("fp"), int64_t{524288}))
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("fp"), al_sym("i64"), sexp(al_sym("fp-get"))),
              sexp(
                al_sym("ptop"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_pal_auxv_query", int64_t{2}, int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("ptop"), int64_t{0}),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("u>"), al_sym("ptop"), int64_t{1}),
                  sexp(al_sym("u<"), al_sym("fp"), al_sym("ptop")),
                  sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("ptop"), al_sym("fp")), int64_t{67108864})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("sys"), al_sym("gettid")),
                  sexp(al_sym("sys"), al_sym("getpid"))
                ),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(al_sym("rlim"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16})),
                    sexp(
                      al_sym("rrc"),
                      al_sym("i64"),
                      sexp(
                        al_sym("sys"),
                        al_sym("prlimit64"),
                        int64_t{0},
                        int64_t{3},
                        int64_t{0},
                        sexp(al_sym("ptr->i64"), al_sym("rlim"))
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("rrc"), int64_t{0}),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("slim"),
                          al_sym("i64"),
                          sexp(
                            al_sym("and"),
                            sexp(al_sym("load"), al_sym("i64"), al_sym("rlim"), int64_t{0}),
                            int64_t{-4096}
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("u>="), al_sym("slim"), int64_t{32768}),
                          sexp(al_sym("u<="), al_sym("slim"), int64_t{67108864})
                        ),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("top"),
                              al_sym("i64"),
                              sexp(
                                al_sym("if"),
                                sexp(al_sym("u>"), al_sym("ptop"), int64_t{1}),
                                al_sym("ptop"),
                                sexp(al_sym("call"), "rt_pal_auxv_query", int64_t{1}, al_sym("fp"))
                              )
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("and"),
                              sexp(al_sym("u>"), al_sym("top"), int64_t{1}),
                              sexp(al_sym("u>"), al_sym("top"), al_sym("slim"))
                            ),
                            sexp(
                              al_sym("let"),
                              sexp(sexp(al_sym("bot"), al_sym("i64"), sexp(al_sym("-"), al_sym("top"), al_sym("slim")))),
                              sexp(
                                al_sym("if"),
                                sexp(
                                  al_sym("and"),
                                  sexp(al_sym("u<"), al_sym("fp"), al_sym("top")),
                                  sexp(al_sym("u>"), al_sym("fp"), al_sym("bot"))
                                ),
                                sexp(
                                  al_sym("ret"),
                                  sexp(
                                    al_sym("+"),
                                    al_sym("bot"),
                                    sexp(
                                      al_sym("if"),
                                      sexp(al_sym("u>="), al_sym("slim"), int64_t{131072}),
                                      int64_t{65536},
                                      sexp(al_sym("shr"), al_sym("slim"), int64_t{1})
                                    )
                                  )
                                )
                              )
                            )
                          )
                        )
                      )
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("attr_i"),
                  al_sym("i64"),
                  sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{64}))
                ),
                sexp(
                  al_sym("addr_i"),
                  al_sym("i64"),
                  sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
                ),
                sexp(
                  al_sym("sz_i"),
                  al_sym("i64"),
                  sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
                ),
                sexp(
                  al_sym("self"),
                  al_sym("i64"),
                  sexp(al_sym("call-ext-raw"), "pthread_self", int64_t{0})
                ),
                sexp(
                  al_sym("rc1"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("trunc"),
                      al_sym("i32"),
                      sexp(
                        al_sym("call-ext-raw"),
                        "pthread_getattr_np",
                        int64_t{0},
                        al_sym("self"),
                        al_sym("attr_i")
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("rc1"), int64_t{0}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("rc2"),
                      al_sym("i64"),
                      sexp(
                        al_sym("sext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("trunc"),
                          al_sym("i32"),
                          sexp(
                            al_sym("call-ext-raw"),
                            "pthread_attr_getstack",
                            int64_t{0},
                            al_sym("attr_i"),
                            al_sym("addr_i"),
                            al_sym("sz_i")
                          )
                        )
                      )
                    )
                  ),
                  sexp(al_sym("call-ext-raw-void"), "pthread_attr_destroy", int64_t{0}, al_sym("attr_i")),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("rc2"), int64_t{0}),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("base"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("addr_i")),
                            int64_t{0}
                          )
                        ),
                        sexp(
                          al_sym("sz"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("sz_i")),
                            int64_t{0}
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("!="), al_sym("base"), int64_t{0}),
                          sexp(al_sym("u<="), al_sym("base"), sexp(al_sym("-"), int64_t{-1}, al_sym("sz")))
                        ),
                        sexp(
                          al_sym("let*"),
                          sexp(
                            sexp(al_sym("end"), al_sym("i64"), sexp(al_sym("+"), al_sym("base"), al_sym("sz"))),
                            sexp(
                              al_sym("hi"),
                              al_sym("i64"),
                              sexp(
                                al_sym("if"),
                                sexp(al_sym("u<="), al_sym("end"), int64_t{-4097}),
                                sexp(al_sym("+"), al_sym("end"), int64_t{4096}),
                                int64_t{-1}
                              )
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("and"),
                              sexp(al_sym("u>"), al_sym("fp"), al_sym("base")),
                              sexp(al_sym("u<"), al_sym("fp"), al_sym("hi"))
                            ),
                            sexp(
                              al_sym("progn"),
                              sexp(
                                al_sym("if"),
                                sexp(al_sym("u>="), al_sym("sz"), int64_t{131072}),
                                sexp(al_sym("ret"), sexp(al_sym("+"), al_sym("base"), int64_t{65536}))
                              ),
                              sexp(
                                al_sym("if"),
                                sexp(al_sym("u>="), al_sym("sz"), int64_t{32768}),
                                sexp(
                                  al_sym("ret"),
                                  sexp(al_sym("+"), al_sym("base"), sexp(al_sym("shr"), al_sym("sz"), int64_t{1}))
                                )
                              )
                            )
                          )
                        )
                      ),
                      sexp(al_sym("ret"), int64_t{-1})
                    )
                  )
                )
              ),
              sexp(al_sym("ret"), sexp(al_sym("-"), al_sym("fp"), int64_t{524288}))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sched_yield",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("apple"), sexp(al_sym("call-ext-raw-void"), "sched_yield", int64_t{0})),
        sexp(al_sym("portable"), sexp(al_sym("sys-void"), al_sym("sched_yield")))
      )
    )
  );
}

/// Provide futex setup, teardown, wait, and wake across native ABIs.
// local
[[nodiscard]] AlVal xa_air_rt_pal_sync_net_futex() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_pal_futex_table_init",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("base"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_pal_futex_table")),
              sexp(al_sym("i"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), int64_t{64}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("b"),
                    al_sym("i64"),
                    sexp(al_sym("+"), al_sym("base"), sexp(al_sym("shl"), al_sym("i"), int64_t{7}))
                  ),
                  sexp(
                    al_sym("rc1"),
                    al_sym("i64"),
                    sexp(
                      al_sym("sext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("trunc"),
                        al_sym("i32"),
                        sexp(al_sym("call-ext-raw"), "pthread_mutex_init", int64_t{0}, al_sym("b"), int64_t{0})
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("rc1"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("let"),
                      sexp(sexp(al_sym("j"), al_sym("i64"), sexp(al_sym("-"), al_sym("i"), int64_t{1}))),
                      sexp(
                        al_sym("while"),
                        sexp(al_sym(">="), al_sym("j"), int64_t{0}),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("bj"),
                              al_sym("i64"),
                              sexp(al_sym("+"), al_sym("base"), sexp(al_sym("shl"), al_sym("j"), int64_t{7}))
                            )
                          ),
                          sexp(
                            al_sym("call-ext-raw-void"),
                            "pthread_cond_destroy",
                            int64_t{0},
                            sexp(al_sym("+"), al_sym("bj"), int64_t{64})
                          ),
                          sexp(al_sym("call-ext-raw-void"), "pthread_mutex_destroy", int64_t{0}, al_sym("bj")),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("bj"), int64_t{112})),
                            int64_t{0},
                            int64_t{0}
                          )
                        ),
                        sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("-"), al_sym("j"), int64_t{1}))
                      )
                    ),
                    sexp(
                      al_sym("ret"),
                      sexp(
                        al_sym("-"),
                        int64_t{0},
                        sexp(al_sym("call"), "rt_pal_map_os_errno", al_sym("rc1"))
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("rc2"),
                      al_sym("i64"),
                      sexp(
                        al_sym("sext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("trunc"),
                          al_sym("i32"),
                          sexp(
                            al_sym("call-ext-raw"),
                            "pthread_cond_init",
                            int64_t{0},
                            sexp(al_sym("+"), al_sym("b"), int64_t{64}),
                            int64_t{0}
                          )
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("rc2"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("call-ext-raw-void"), "pthread_mutex_destroy", int64_t{0}, al_sym("b")),
                      sexp(
                        al_sym("let"),
                        sexp(sexp(al_sym("j"), al_sym("i64"), sexp(al_sym("-"), al_sym("i"), int64_t{1}))),
                        sexp(
                          al_sym("while"),
                          sexp(al_sym(">="), al_sym("j"), int64_t{0}),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(
                                al_sym("bj"),
                                al_sym("i64"),
                                sexp(al_sym("+"), al_sym("base"), sexp(al_sym("shl"), al_sym("j"), int64_t{7}))
                              )
                            ),
                            sexp(
                              al_sym("call-ext-raw-void"),
                              "pthread_cond_destroy",
                              int64_t{0},
                              sexp(al_sym("+"), al_sym("bj"), int64_t{64})
                            ),
                            sexp(al_sym("call-ext-raw-void"), "pthread_mutex_destroy", int64_t{0}, al_sym("bj")),
                            sexp(
                              al_sym("store"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("bj"), int64_t{112})),
                              int64_t{0},
                              int64_t{0}
                            )
                          ),
                          sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("-"), al_sym("j"), int64_t{1}))
                        )
                      ),
                      sexp(
                        al_sym("ret"),
                        sexp(
                          al_sym("-"),
                          int64_t{0},
                          sexp(al_sym("call"), "rt_pal_map_os_errno", al_sym("rc2"))
                        )
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("b"), int64_t{112})),
                  int64_t{0},
                  int64_t{1}
                )
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret"), int64_t{0}))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_futex_table_destroy",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("base"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_pal_futex_table")),
              sexp(al_sym("i"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), int64_t{64}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("b"),
                    al_sym("i64"),
                    sexp(al_sym("+"), al_sym("base"), sexp(al_sym("shl"), al_sym("i"), int64_t{7}))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("b"), int64_t{112})),
                      int64_t{0}
                    ),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("call-ext-raw-void"),
                      "pthread_cond_destroy",
                      int64_t{0},
                      sexp(al_sym("+"), al_sym("b"), int64_t{64})
                    ),
                    sexp(al_sym("call-ext-raw-void"), "pthread_mutex_destroy", int64_t{0}, al_sym("b")),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("b"), int64_t{112})),
                      int64_t{0},
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            )
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret")))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_futex_wait",
      sexp(
        sexp(al_sym("addr"), al_sym("i64")),
        sexp(al_sym("expected"), al_sym("i64")),
        sexp(al_sym("timeout_ns"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("idx"),
                al_sym("i64"),
                sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("addr"), int64_t{3}), int64_t{63})
              ),
              sexp(
                al_sym("b"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("sym-addr"), "rt_pal_futex_table"),
                  sexp(al_sym("shl"), al_sym("idx"), int64_t{7})
                )
              ),
              sexp(
                al_sym("rc_lk"),
                al_sym("i64"),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("trunc"),
                    al_sym("i32"),
                    sexp(al_sym("call-ext-raw"), "pthread_mutex_lock", int64_t{0}, al_sym("b"))
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("rc_lk"), int64_t{0}),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("-"),
                  int64_t{0},
                  sexp(al_sym("call"), "rt_pal_map_os_errno", al_sym("rc_lk"))
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("cur"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i32"),
                      sexp(al_sym("i64->ptr"), al_sym("addr")),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("exp32"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(al_sym("trunc"), al_sym("i32"), al_sym("expected"))
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("cur"), al_sym("exp32")),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-ext-raw-void"), "pthread_mutex_unlock", int64_t{0}, al_sym("b")),
                  sexp(al_sym("ret"), int64_t{-11})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("timeout_ns"), int64_t{-1}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-ext-raw-void"), "pthread_mutex_unlock", int64_t{0}, al_sym("b")),
                sexp(al_sym("ret"), int64_t{-22})
              )
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("rc_w"), al_sym("i64"), int64_t{0})),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("timeout_ns"), int64_t{-1}),
                sexp(
                  al_sym("set!"),
                  al_sym("rc_w"),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("trunc"),
                      al_sym("i32"),
                      sexp(
                        al_sym("call-ext-raw"),
                        "pthread_cond_wait",
                        int64_t{0},
                        sexp(al_sym("+"), al_sym("b"), int64_t{64}),
                        al_sym("b")
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("ts_i"),
                      al_sym("i64"),
                      sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
                    ),
                    sexp(al_sym("ts"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("ts_i")))
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("ts"),
                    int64_t{0},
                    sexp(al_sym("sdiv"), al_sym("timeout_ns"), int64_t{1000000000})
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("ts"),
                    int64_t{8},
                    sexp(al_sym("srem"), al_sym("timeout_ns"), int64_t{1000000000})
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("rc_w"),
                    sexp(
                      al_sym("sext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("trunc"),
                        al_sym("i32"),
                        sexp(
                          al_sym("call-ext-raw"),
                          "pthread_cond_timedwait_relative_np",
                          int64_t{0},
                          sexp(al_sym("+"), al_sym("b"), int64_t{64}),
                          al_sym("b"),
                          al_sym("ts_i")
                        )
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("call-ext-raw-void"), "pthread_mutex_unlock", int64_t{0}, al_sym("b")),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("rc_w"), int64_t{0}),
                sexp(al_sym("ret"), int64_t{0})
              ),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("-"),
                  int64_t{0},
                  sexp(al_sym("call"), "rt_pal_map_os_errno", al_sym("rc_w"))
                )
              )
            )
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("timeout_ns"), int64_t{-1}),
            sexp(al_sym("ret"), int64_t{-22})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("timeout_ns"), int64_t{-1}),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("sys"),
                al_sym("futex"),
                al_sym("addr"),
                int64_t{128},
                al_sym("expected"),
                int64_t{0},
                int64_t{0},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(sexp(al_sym("ts"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16}))),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("ts"),
                int64_t{0},
                sexp(al_sym("sdiv"), al_sym("timeout_ns"), int64_t{1000000000})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("ts"),
                int64_t{8},
                sexp(al_sym("srem"), al_sym("timeout_ns"), int64_t{1000000000})
              ),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("sys"),
                  al_sym("futex"),
                  al_sym("addr"),
                  int64_t{128},
                  al_sym("expected"),
                  sexp(al_sym("ptr->i64"), al_sym("ts")),
                  int64_t{0},
                  int64_t{0}
                )
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_futex_wake",
      sexp(sexp(al_sym("addr"), al_sym("i64")), sexp(al_sym("count"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("idx"),
                al_sym("i64"),
                sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("addr"), int64_t{3}), int64_t{63})
              ),
              sexp(
                al_sym("b"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("sym-addr"), "rt_pal_futex_table"),
                  sexp(al_sym("shl"), al_sym("idx"), int64_t{7})
                )
              ),
              sexp(
                al_sym("rc_lk"),
                al_sym("i64"),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("trunc"),
                    al_sym("i32"),
                    sexp(al_sym("call-ext-raw"), "pthread_mutex_lock", int64_t{0}, al_sym("b"))
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("rc_lk"), int64_t{0}),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("-"),
                  int64_t{0},
                  sexp(al_sym("call"), "rt_pal_map_os_errno", al_sym("rc_lk"))
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("rc_w"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("trunc"),
                      al_sym("i32"),
                      sexp(
                        al_sym("call-ext-raw"),
                        "pthread_cond_broadcast",
                        int64_t{0},
                        sexp(al_sym("+"), al_sym("b"), int64_t{64})
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("call-ext-raw-void"), "pthread_mutex_unlock", int64_t{0}, al_sym("b")),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("rc_w"), int64_t{0}),
                sexp(al_sym("ret"), int64_t{0})
              ),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("-"),
                  int64_t{0},
                  sexp(al_sym("call"), "rt_pal_map_os_errno", al_sym("rc_w"))
                )
              )
            )
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("sys"),
              al_sym("futex"),
              al_sym("addr"),
              int64_t{129},
              al_sym("count"),
              int64_t{0},
              int64_t{0},
              int64_t{0}
            )
          )
        )
      )
    )
  );
}

/// Translate socket address buffers between the PAL and Darwin layouts.
// local
[[nodiscard]] AlVal xa_air_rt_pal_sync_net_sockaddr() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_pal_sockaddr_to_darwin",
      sexp(
        sexp(al_sym("src"), al_sym("i64")),
        sexp(al_sym("slen"), al_sym("i64")),
        sexp(al_sym("dst"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("src"), int64_t{0}),
          sexp(al_sym("<"), al_sym("slen"), int64_t{2}),
          sexp(al_sym(">"), al_sym("slen"), int64_t{128})
        ),
        sexp(al_sym("ret"), al_sym("src"))
      ),
      sexp(
        al_sym("memcpy"),
        sexp(al_sym("i64->ptr"), al_sym("dst")),
        sexp(al_sym("i64->ptr"), al_sym("src")),
        al_sym("slen")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("b0"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("dst")), int64_t{0})
            )
          ),
          sexp(
            al_sym("b1"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("dst")), int64_t{1})
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("b1"), int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("b0"), int64_t{1}),
              sexp(al_sym("=="), al_sym("b0"), int64_t{2})
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                sexp(al_sym("i64->ptr"), al_sym("dst")),
                int64_t{0},
                sexp(
                  al_sym("trunc"),
                  al_sym("i8"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("=="), al_sym("b0"), int64_t{1}),
                      sexp(al_sym(">"), al_sym("slen"), int64_t{106})
                    ),
                    int64_t{106},
                    al_sym("slen")
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                sexp(al_sym("i64->ptr"), al_sym("dst")),
                int64_t{1},
                sexp(al_sym("trunc"), al_sym("i8"), al_sym("b0"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("b0"), int64_t{10}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i8"),
                  sexp(al_sym("i64->ptr"), al_sym("dst")),
                  int64_t{0},
                  sexp(al_sym("trunc"), al_sym("i8"), al_sym("slen"))
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i8"),
                  sexp(al_sym("i64->ptr"), al_sym("dst")),
                  int64_t{1},
                  sexp(al_sym("trunc"), al_sym("i8"), int64_t{30})
                )
              )
            )
          )
        )
      ),
      sexp(al_sym("ret"), al_sym("dst"))
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sun_path_too_long",
      sexp(sexp(al_sym("sa"), al_sym("i64")), sexp(al_sym("slen"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("sa"), int64_t{0}),
          sexp(al_sym("<"), al_sym("slen"), int64_t{3})
        ),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("zext"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i16"), sexp(al_sym("i64->ptr"), al_sym("sa")), int64_t{0})
          ),
          int64_t{1}
        ),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("n"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("lim"), al_sym("i64"), sexp(al_sym("-"), al_sym("slen"), int64_t{2}))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("n"), al_sym("lim")),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i8"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sa"), int64_t{2})),
                  al_sym("n")
                )
              ),
              int64_t{0}
            ),
            sexp(al_sym("break"))
          ),
          sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), int64_t{1}))
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("if"), sexp(al_sym(">"), al_sym("n"), int64_t{103}), int64_t{1}, int64_t{0})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sockaddr_len_darwin",
      sexp(sexp(al_sym("sa"), al_sym("i64")), sexp(al_sym("slen"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("sa"), int64_t{0}),
          sexp(al_sym("<"), al_sym("slen"), int64_t{2})
        ),
        sexp(al_sym("ret"), al_sym("slen"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("sa")), int64_t{1})
            ),
            int64_t{1}
          ),
          sexp(al_sym(">"), al_sym("slen"), int64_t{106})
        ),
        sexp(al_sym("ret"), int64_t{106})
      ),
      sexp(al_sym("ret"), al_sym("slen"))
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sockaddr_from_darwin",
      sexp(sexp(al_sym("addr"), al_sym("i64")), sexp(al_sym("addrlen_ptr"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(al_sym("if"), sexp(al_sym("=="), al_sym("addr"), int64_t{0}), sexp(al_sym("ret"))),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("!="), al_sym("addrlen_ptr"), int64_t{0}),
          sexp(
            al_sym("<"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i32"),
                sexp(al_sym("i64->ptr"), al_sym("addrlen_ptr")),
                int64_t{0}
              )
            ),
            int64_t{2}
          )
        ),
        sexp(al_sym("ret"))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("fam"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("addr")), int64_t{1})
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("fam"), int64_t{30}),
          sexp(al_sym("set!"), al_sym("fam"), int64_t{10})
        ),
        sexp(
          al_sym("store"),
          al_sym("i16"),
          sexp(al_sym("i64->ptr"), al_sym("addr")),
          int64_t{0},
          sexp(al_sym("trunc"), al_sym("i16"), al_sym("fam"))
        )
      ),
      sexp(al_sym("ret"))
    )
  );
}

/// Provide socket creation and connection setup on each native ABI.
// local
[[nodiscard]] AlVal xa_air_rt_pal_sync_net_connections() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_pal_socket",
      sexp(
        sexp(al_sym("domain"), al_sym("i64")),
        sexp(al_sym("stype"), al_sym("i64")),
        sexp(al_sym("proto"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("ddom"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("domain"), int64_t{10}),
                  int64_t{30},
                  al_sym("domain")
                )
              ),
              sexp(
                al_sym("base_ty"),
                al_sym("i64"),
                sexp(al_sym("and"), al_sym("stype"), int64_t{255})
              ),
              sexp(
                al_sym("want_nb"),
                al_sym("b1"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("stype"), int64_t{2048}), int64_t{0})
              ),
              sexp(
                al_sym("want_ce"),
                al_sym("b1"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("stype"), int64_t{524288}), int64_t{0})
              ),
              sexp(
                al_sym("fd"),
                al_sym("i64"),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("trunc"),
                    al_sym("i32"),
                    sexp(
                      al_sym("call-ext-raw"),
                      "socket",
                      int64_t{0},
                      al_sym("ddom"),
                      al_sym("base_ty"),
                      al_sym("proto")
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_pal_neg_errno")
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("one_i"),
                  al_sym("i64"),
                  sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                sexp(al_sym("i64->ptr"), al_sym("one_i")),
                int64_t{0},
                sexp(al_sym("trunc"), al_sym("i32"), int64_t{1})
              ),
              sexp(
                al_sym("call-ext-raw-void"),
                "setsockopt",
                int64_t{0},
                al_sym("fd"),
                int64_t{65535},
                int64_t{4130},
                al_sym("one_i"),
                int64_t{4}
              )
            ),
            sexp(
              al_sym("if"),
              al_sym("want_ce"),
              sexp(al_sym("call-void"), "rt_pal_fcntl_cloexec", al_sym("fd"))
            ),
            sexp(
              al_sym("if"),
              al_sym("want_nb"),
              sexp(al_sym("call-void"), "rt_pal_fcntl_nonblock", al_sym("fd"), int64_t{1})
            ),
            sexp(al_sym("ret"), al_sym("fd"))
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("sys"),
              al_sym("socket"),
              al_sym("domain"),
              al_sym("stype"),
              al_sym("proto")
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_bind",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("addr"), al_sym("i64")),
        sexp(al_sym("addrlen"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(al_sym("call"), "rt_pal_sun_path_too_long", al_sym("addr"), al_sym("addrlen")),
              int64_t{0}
            ),
            sexp(al_sym("ret"), int64_t{-36})
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("sa_i"),
                al_sym("i64"),
                sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{128}))
              ),
              sexp(
                al_sym("p"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_pal_sockaddr_to_darwin",
                  al_sym("addr"),
                  al_sym("addrlen"),
                  al_sym("sa_i")
                )
              ),
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("trunc"),
                    al_sym("i32"),
                    sexp(
                      al_sym("call-ext-raw"),
                      "bind",
                      int64_t{0},
                      al_sym("fd"),
                      al_sym("p"),
                      sexp(al_sym("call"), "rt_pal_sockaddr_len_darwin", al_sym("p"), al_sym("addrlen"))
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_pal_neg_errno")
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("ret"),
            sexp(al_sym("sys"), al_sym("bind"), al_sym("fd"), al_sym("addr"), al_sym("addrlen"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_listen",
      sexp(sexp(al_sym("fd"), al_sym("i64")), sexp(al_sym("backlog"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("trunc"),
                    al_sym("i32"),
                    sexp(al_sym("call-ext-raw"), "listen", int64_t{0}, al_sym("fd"), al_sym("backlog"))
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_pal_neg_errno")
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("ret"),
            sexp(al_sym("sys"), al_sym("listen"), al_sym("fd"), al_sym("backlog"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_accept",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("addr"), al_sym("i64")),
        sexp(al_sym("addrlen_ptr"), al_sym("i64")),
        sexp(al_sym("flags"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("cfd"),
                al_sym("i64"),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("trunc"),
                    al_sym("i32"),
                    sexp(
                      al_sym("call-ext-raw"),
                      "accept",
                      int64_t{0},
                      al_sym("fd"),
                      al_sym("addr"),
                      al_sym("addrlen_ptr")
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("cfd"), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_pal_neg_errno")
            ),
            sexp(
              al_sym("call-void"),
              "rt_pal_sockaddr_from_darwin",
              al_sym("addr"),
              al_sym("addrlen_ptr")
            ),
            sexp(al_sym("call-void"), "rt_pal_fcntl_cloexec", al_sym("cfd")),
            sexp(
              al_sym("call-void"),
              "rt_pal_fcntl_nonblock",
              al_sym("cfd"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("flags"), int64_t{2048}), int64_t{0}),
                int64_t{1},
                int64_t{0}
              )
            ),
            sexp(al_sym("ret"), al_sym("cfd"))
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("sys"),
              al_sym("accept4"),
              al_sym("fd"),
              al_sym("addr"),
              al_sym("addrlen_ptr"),
              al_sym("flags")
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_connect",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("addr"), al_sym("i64")),
        sexp(al_sym("addrlen"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(al_sym("call"), "rt_pal_sun_path_too_long", al_sym("addr"), al_sym("addrlen")),
              int64_t{0}
            ),
            sexp(al_sym("ret"), int64_t{-36})
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("sa_i"),
                al_sym("i64"),
                sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{128}))
              ),
              sexp(
                al_sym("p"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_pal_sockaddr_to_darwin",
                  al_sym("addr"),
                  al_sym("addrlen"),
                  al_sym("sa_i")
                )
              ),
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("trunc"),
                    al_sym("i32"),
                    sexp(
                      al_sym("call-ext-raw"),
                      "connect",
                      int64_t{0},
                      al_sym("fd"),
                      al_sym("p"),
                      sexp(al_sym("call"), "rt_pal_sockaddr_len_darwin", al_sym("p"), al_sym("addrlen"))
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_pal_neg_errno")
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("ret"),
            sexp(al_sym("sys"), al_sym("connect"), al_sym("fd"), al_sym("addr"), al_sym("addrlen"))
          )
        )
      )
    )
  );
}

/// Provide socket message I/O and map Darwin socket option numbers.
// local
[[nodiscard]] AlVal xa_air_rt_pal_sync_net_messages() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_pal_sendto",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("buf"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("flags"), al_sym("i64")),
        sexp(al_sym("addr"), al_sym("i64")),
        sexp(al_sym("addrlen"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(al_sym("call"), "rt_pal_sun_path_too_long", al_sym("addr"), al_sym("addrlen")),
              int64_t{0}
            ),
            sexp(al_sym("ret"), int64_t{-36})
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("sa_i"),
                al_sym("i64"),
                sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{128}))
              ),
              sexp(
                al_sym("p"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("addr"), int64_t{0}),
                  sexp(
                    al_sym("call"),
                    "rt_pal_sockaddr_to_darwin",
                    al_sym("addr"),
                    al_sym("addrlen"),
                    al_sym("sa_i")
                  ),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("dfl0"),
                al_sym("i64"),
                sexp(al_sym("and"), al_sym("flags"), int64_t{-16449})
              ),
              sexp(
                al_sym("dfl"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("flags"), int64_t{64}), int64_t{0}),
                  sexp(al_sym("or"), al_sym("dfl0"), int64_t{128}),
                  al_sym("dfl0")
                )
              ),
              sexp(
                al_sym("dlen"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("p"), int64_t{0}),
                  sexp(al_sym("call"), "rt_pal_sockaddr_len_darwin", al_sym("p"), al_sym("addrlen")),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("call-ext-raw"),
                  "sendto",
                  int64_t{0},
                  al_sym("fd"),
                  al_sym("buf"),
                  al_sym("n"),
                  al_sym("dfl"),
                  al_sym("p"),
                  al_sym("dlen")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_pal_neg_errno")
            ),
            sexp(al_sym("ret"), al_sym("rc"))
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("sys"),
              al_sym("sendto"),
              al_sym("fd"),
              al_sym("buf"),
              al_sym("n"),
              al_sym("flags"),
              al_sym("addr"),
              al_sym("addrlen")
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sendmsg",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("mh"), al_sym("i64")),
        sexp(al_sym("flags"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("dfl0"),
                al_sym("i64"),
                sexp(al_sym("and"), al_sym("flags"), int64_t{-16449})
              ),
              sexp(
                al_sym("dfl"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("flags"), int64_t{64}), int64_t{0}),
                  sexp(al_sym("or"), al_sym("dfl0"), int64_t{128}),
                  al_sym("dfl0")
                )
              ),
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("call-ext-raw"),
                  "sendmsg",
                  int64_t{0},
                  al_sym("fd"),
                  al_sym("mh"),
                  al_sym("dfl")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_pal_neg_errno")
            ),
            sexp(al_sym("ret"), al_sym("rc"))
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret"), int64_t{-38}))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_recvfrom",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("buf"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("flags"), al_sym("i64")),
        sexp(al_sym("addr"), al_sym("i64")),
        sexp(al_sym("addrlen_ptr"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("dfl0"), al_sym("i64"), sexp(al_sym("and"), al_sym("flags"), int64_t{-65})),
              sexp(
                al_sym("dfl"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("flags"), int64_t{64}), int64_t{0}),
                  sexp(al_sym("or"), al_sym("dfl0"), int64_t{128}),
                  al_sym("dfl0")
                )
              ),
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("call-ext-raw"),
                  "recvfrom",
                  int64_t{0},
                  al_sym("fd"),
                  al_sym("buf"),
                  al_sym("n"),
                  al_sym("dfl"),
                  al_sym("addr"),
                  al_sym("addrlen_ptr")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_pal_neg_errno")
            ),
            sexp(
              al_sym("call-void"),
              "rt_pal_sockaddr_from_darwin",
              al_sym("addr"),
              al_sym("addrlen_ptr")
            ),
            sexp(al_sym("ret"), al_sym("rc"))
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("sys"),
              al_sym("recvfrom"),
              al_sym("fd"),
              al_sym("buf"),
              al_sym("n"),
              al_sym("flags"),
              al_sym("addr"),
              al_sym("addrlen_ptr")
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_darwin_so_opt",
      sexp(sexp(al_sym("optname"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("optname"), int64_t{1}),
        sexp(al_sym("ret"), int64_t{1})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("optname"), int64_t{2}),
        sexp(al_sym("ret"), int64_t{4})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("optname"), int64_t{3}),
        sexp(al_sym("ret"), int64_t{4104})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("optname"), int64_t{4}),
        sexp(al_sym("ret"), int64_t{4103})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("optname"), int64_t{5}),
        sexp(al_sym("ret"), int64_t{16})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("optname"), int64_t{6}),
        sexp(al_sym("ret"), int64_t{32})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("optname"), int64_t{7}),
        sexp(al_sym("ret"), int64_t{4097})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("optname"), int64_t{8}),
        sexp(al_sym("ret"), int64_t{4098})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("optname"), int64_t{9}),
        sexp(al_sym("ret"), int64_t{8})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("optname"), int64_t{10}),
        sexp(al_sym("ret"), int64_t{256})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("optname"), int64_t{13}),
        sexp(al_sym("ret"), int64_t{4224})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("optname"), int64_t{15}),
        sexp(al_sym("ret"), int64_t{512})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("optname"), int64_t{18}),
        sexp(al_sym("ret"), int64_t{4100})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("optname"), int64_t{19}),
        sexp(al_sym("ret"), int64_t{4099})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("optname"), int64_t{20}),
        sexp(al_sym("ret"), int64_t{4102})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("optname"), int64_t{21}),
        sexp(al_sym("ret"), int64_t{4101})
      ),
      sexp(al_sym("ret"), int64_t{-1})
    )
  );
}

/// Provide socket option access, name queries, shutdown, and polling.
// local
[[nodiscard]] AlVal xa_air_rt_pal_sync_net_options_and_poll() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_pal_setsockopt",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("level"), al_sym("i64")),
        sexp(al_sym("optname"), al_sym("i64")),
        sexp(al_sym("optval"), al_sym("i64")),
        sexp(al_sym("optlen"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("dlvl"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("level"), int64_t{1}),
                  int64_t{65535},
                  al_sym("level")
                )
              ),
              sexp(
                al_sym("dopt"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("level"), int64_t{1}),
                  sexp(al_sym("call"), "rt_pal_darwin_so_opt", al_sym("optname")),
                  al_sym("optname")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("dopt"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{-92})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), al_sym("level"), int64_t{41}),
                sexp(al_sym("=="), al_sym("optname"), int64_t{26})
              ),
              sexp(al_sym("set!"), al_sym("dopt"), int64_t{27})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("rc"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("trunc"),
                      al_sym("i32"),
                      sexp(
                        al_sym("call-ext-raw"),
                        "setsockopt",
                        int64_t{0},
                        al_sym("fd"),
                        al_sym("dlvl"),
                        al_sym("dopt"),
                        al_sym("optval"),
                        al_sym("optlen")
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
                sexp(al_sym("tailcall"), "rt_pal_neg_errno")
              ),
              sexp(al_sym("ret"), int64_t{0})
            )
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("sys"),
              al_sym("setsockopt"),
              al_sym("fd"),
              al_sym("level"),
              al_sym("optname"),
              al_sym("optval"),
              al_sym("optlen")
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_getsockopt",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("level"), al_sym("i64")),
        sexp(al_sym("optname"), al_sym("i64")),
        sexp(al_sym("optval"), al_sym("i64")),
        sexp(al_sym("optlen_ptr"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("dlvl"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("level"), int64_t{1}),
                  int64_t{65535},
                  al_sym("level")
                )
              ),
              sexp(
                al_sym("dopt"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("level"), int64_t{1}),
                  sexp(al_sym("call"), "rt_pal_darwin_so_opt", al_sym("optname")),
                  al_sym("optname")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("dopt"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{-92})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), al_sym("level"), int64_t{41}),
                sexp(al_sym("=="), al_sym("optname"), int64_t{26})
              ),
              sexp(al_sym("set!"), al_sym("dopt"), int64_t{27})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("rc"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("trunc"),
                      al_sym("i32"),
                      sexp(
                        al_sym("call-ext-raw"),
                        "getsockopt",
                        int64_t{0},
                        al_sym("fd"),
                        al_sym("dlvl"),
                        al_sym("dopt"),
                        al_sym("optval"),
                        al_sym("optlen_ptr")
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
                sexp(al_sym("tailcall"), "rt_pal_neg_errno")
              ),
              sexp(al_sym("ret"), int64_t{0})
            )
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("sys"),
              al_sym("getsockopt"),
              al_sym("fd"),
              al_sym("level"),
              al_sym("optname"),
              al_sym("optval"),
              al_sym("optlen_ptr")
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_getsockname",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("addr"), al_sym("i64")),
        sexp(al_sym("addrlen_ptr"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("static"), sexp(al_sym("ret"), int64_t{-38})),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("trunc"),
                    al_sym("i32"),
                    sexp(
                      al_sym("call-ext-raw"),
                      "getsockname",
                      int64_t{0},
                      al_sym("fd"),
                      al_sym("addr"),
                      al_sym("addrlen_ptr")
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_pal_neg_errno")
            ),
            sexp(
              al_sym("call-void"),
              "rt_pal_sockaddr_from_darwin",
              al_sym("addr"),
              al_sym("addrlen_ptr")
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("trunc"),
                    al_sym("i32"),
                    sexp(
                      al_sym("call-ext-raw"),
                      "getsockname",
                      int64_t{0},
                      al_sym("fd"),
                      al_sym("addr"),
                      al_sym("addrlen_ptr")
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_pal_neg_errno")
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_getpeername",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("addr"), al_sym("i64")),
        sexp(al_sym("addrlen_ptr"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("static"), sexp(al_sym("ret"), int64_t{-38})),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("trunc"),
                    al_sym("i32"),
                    sexp(
                      al_sym("call-ext-raw"),
                      "getpeername",
                      int64_t{0},
                      al_sym("fd"),
                      al_sym("addr"),
                      al_sym("addrlen_ptr")
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_pal_neg_errno")
            ),
            sexp(
              al_sym("call-void"),
              "rt_pal_sockaddr_from_darwin",
              al_sym("addr"),
              al_sym("addrlen_ptr")
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("trunc"),
                    al_sym("i32"),
                    sexp(
                      al_sym("call-ext-raw"),
                      "getpeername",
                      int64_t{0},
                      al_sym("fd"),
                      al_sym("addr"),
                      al_sym("addrlen_ptr")
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_pal_neg_errno")
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_shutdown",
      sexp(sexp(al_sym("fd"), al_sym("i64")), sexp(al_sym("how"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("trunc"),
                    al_sym("i32"),
                    sexp(al_sym("call-ext-raw"), "shutdown", int64_t{0}, al_sym("fd"), al_sym("how"))
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_pal_neg_errno")
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("ret"),
            sexp(al_sym("sys"), al_sym("shutdown"), al_sym("fd"), al_sym("how"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_poll",
      sexp(
        sexp(al_sym("fds"), al_sym("i64")),
        sexp(al_sym("nfds"), al_sym("i64")),
        sexp(al_sym("timeout_ms"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("trunc"),
                    al_sym("i32"),
                    sexp(
                      al_sym("call-ext-raw"),
                      "poll",
                      int64_t{0},
                      al_sym("fds"),
                      al_sym("nfds"),
                      al_sym("timeout_ms")
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_pal_neg_errno")
            ),
            sexp(al_sym("ret"), al_sym("rc"))
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("timeout_ms"), int64_t{0}),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("sys"),
                al_sym("ppoll"),
                al_sym("fds"),
                al_sym("nfds"),
                int64_t{0},
                int64_t{0},
                int64_t{8}
              )
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("ts"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16}))),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("ts"),
                int64_t{0},
                sexp(al_sym("sdiv"), al_sym("timeout_ms"), int64_t{1000})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("ts"),
                int64_t{8},
                sexp(
                  al_sym("*"),
                  sexp(al_sym("srem"), al_sym("timeout_ms"), int64_t{1000}),
                  int64_t{1000000}
                )
              ),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("sys"),
                  al_sym("ppoll"),
                  al_sym("fds"),
                  al_sym("nfds"),
                  sexp(al_sym("ptr->i64"), al_sym("ts")),
                  int64_t{0},
                  int64_t{8}
                )
              )
            )
          )
        )
      )
    )
  );
}

/// Return PAL threading, stack bounds, Darwin 64-bucket futex parking table, and socket routines.
[[nodiscard]] AlVal xa_air_rt_pal_sync_net_routines() {
  [[maybe_unused]] const auto _x_th_1 = xa_air_rt_pal_sync_net_options_and_poll();
  [[maybe_unused]] const auto _x_th_2 = xa_append_fast(xa_air_rt_pal_sync_net_messages(), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_append_fast(xa_air_rt_pal_sync_net_connections(), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_append_fast(xa_air_rt_pal_sync_net_sockaddr(), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_append_fast(xa_air_rt_pal_sync_net_futex(), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xa_append_fast(xa_air_rt_pal_sync_net_stack_and_yield(), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xa_append_fast(xa_air_rt_pal_sync_net_auxv(), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = xa_append_fast(xa_air_rt_pal_sync_net_spawn_tc(), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = xa_append_fast(xa_air_rt_pal_sync_net_trampoline(), _x_th_8);
  return xa_append_fast(xa_air_rt_pal_sync_net_threads(), _x_th_9);
}

/// Emit the cold stock Linux ELF64 vDSO resolver. Other targets never call these helpers.
// local
[[nodiscard]] AlVal xa_air_rt_pal_vdso_resolver() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_pal_vdso_ehdr",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_cli_envp")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("p"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("!="),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{0}),
            int64_t{0}
          ),
          sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{8}))
        ),
        sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{8})),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("i"), al_sym("i64"), int64_t{0})),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), int64_t{64}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("tag"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{0})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("tag"), int64_t{0}),
                sexp(al_sym("ret"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("tag"), int64_t{33}),
                sexp(
                  al_sym("ret"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{8})
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1})),
            sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{16}))
          )
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_vdso_copy",
      sexp(
        sexp(al_sym("dst"), al_sym("i64")),
        sexp(al_sym("src"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("fds"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8}))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("sys"),
              al_sym("pipe2"),
              sexp(al_sym("ptr->i64"), al_sym("fds")),
              int64_t{524288}
            ),
            int64_t{0}
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("rd"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i32"), al_sym("fds"), int64_t{0})
              )
            ),
            sexp(
              al_sym("wr"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i32"), al_sym("fds"), int64_t{4})
              )
            ),
            sexp(al_sym("got"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(al_sym("sys"), al_sym("write"), al_sym("wr"), al_sym("src"), al_sym("n")),
              al_sym("n")
            ),
            sexp(
              al_sym("set!"),
              al_sym("got"),
              sexp(al_sym("sys"), al_sym("read"), al_sym("rd"), al_sym("dst"), al_sym("n"))
            )
          ),
          sexp(al_sym("sys-void"), al_sym("close"), al_sym("wr")),
          sexp(al_sym("sys-void"), al_sym("close"), al_sym("rd")),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("got"), al_sym("n")),
              int64_t{1},
              int64_t{0}
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_vdso_symbol",
      sexp(
        sexp(al_sym("page"), al_sym("i64")),
        sexp(al_sym("dyn"), al_sym("i64")),
        sexp(al_sym("dynsz"), al_sym("i64")),
        sexp(al_sym("loadva"), al_sym("i64")),
        sexp(al_sym("filesz"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64"), al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("hash"), al_sym("i64"), int64_t{-1}),
          sexp(al_sym("symtab"), al_sym("i64"), int64_t{-1}),
          sexp(al_sym("strtab"), al_sym("i64"), int64_t{-1}),
          sexp(al_sym("strsz"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("syment"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
          sexp(
            al_sym("limit"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("filesz"), int64_t{4096}),
              al_sym("filesz"),
              int64_t{4096}
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("dynsz")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("ent"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), sexp(al_sym("+"), al_sym("page"), al_sym("dyn")), al_sym("i"))
                )
              ),
              sexp(
                al_sym("tag"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("ent"), int64_t{0})
              ),
              sexp(
                al_sym("v"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("ent"), int64_t{8})
              ),
              sexp(
                al_sym("off"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>="), al_sym("v"), al_sym("loadva")),
                  sexp(al_sym("-"), al_sym("v"), al_sym("loadva")),
                  int64_t{-1}
                )
              )
            ),
            sexp(al_sym("if"), sexp(al_sym("=="), al_sym("tag"), int64_t{0}), sexp(al_sym("break"))),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("tag"), int64_t{4}),
              sexp(al_sym("set!"), al_sym("hash"), al_sym("off"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("tag"), int64_t{5}),
              sexp(al_sym("set!"), al_sym("strtab"), al_sym("off"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("tag"), int64_t{6}),
              sexp(al_sym("set!"), al_sym("symtab"), al_sym("off"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("tag"), int64_t{10}),
              sexp(al_sym("set!"), al_sym("strsz"), al_sym("v"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("tag"), int64_t{11}),
              sexp(al_sym("set!"), al_sym("syment"), al_sym("v"))
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{16}))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("i"), al_sym("dynsz")),
            sexp(al_sym("!="), al_sym("syment"), int64_t{24}),
            sexp(al_sym("<"), al_sym("hash"), int64_t{0}),
            sexp(al_sym(">"), al_sym("hash"), sexp(al_sym("-"), al_sym("limit"), int64_t{8})),
            sexp(al_sym("<"), al_sym("symtab"), int64_t{0}),
            sexp(al_sym(">"), al_sym("symtab"), al_sym("limit")),
            sexp(al_sym("<"), al_sym("strtab"), int64_t{0}),
            sexp(al_sym(">"), al_sym("strtab"), al_sym("limit")),
            sexp(al_sym("<="), al_sym("strsz"), int64_t{0}),
            sexp(al_sym(">"), al_sym("strsz"), sexp(al_sym("-"), al_sym("limit"), al_sym("strtab")))
          ),
          sexp(al_sym("ret"), int64_t{0}, int64_t{0})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("h"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("page"), al_sym("hash")))
            ),
            sexp(
              al_sym("buckets"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i32"), al_sym("h"), int64_t{0})
              )
            ),
            sexp(
              al_sym("n"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i32"), al_sym("h"), int64_t{4})
              )
            ),
            sexp(al_sym("arm"), al_sym("i64"), sexp(al_sym("arch-id"))),
            sexp(
              al_sym("name"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("arm"), int64_t{1}),
                sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_vdso_clock_a64")),
                sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_vdso_clock_x64"))
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<="), al_sym("buckets"), int64_t{0}),
              sexp(al_sym("<="), al_sym("n"), int64_t{1}),
              sexp(
                al_sym(">"),
                sexp(al_sym("*"), sexp(al_sym("+"), al_sym("buckets"), al_sym("n")), int64_t{4}),
                sexp(al_sym("-"), sexp(al_sym("-"), al_sym("limit"), al_sym("hash")), int64_t{8})
              ),
              sexp(
                al_sym(">"),
                sexp(al_sym("*"), al_sym("n"), int64_t{24}),
                sexp(al_sym("-"), al_sym("limit"), al_sym("symtab"))
              )
            ),
            sexp(al_sym("ret"), int64_t{0}, int64_t{0})
          ),
          sexp(al_sym("set!"), al_sym("i"), int64_t{1}),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("n")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("s"),
                  al_sym("ptr"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("+"), al_sym("page"), al_sym("symtab")),
                      sexp(al_sym("*"), al_sym("i"), int64_t{24})
                    )
                  )
                ),
                sexp(
                  al_sym("noff"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i32"), al_sym("s"), int64_t{0})
                  )
                ),
                sexp(
                  al_sym("info"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("s"), int64_t{4})
                  )
                ),
                sexp(
                  al_sym("shndx"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i16"), al_sym("s"), int64_t{6})
                  )
                ),
                sexp(
                  al_sym("va"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("s"), int64_t{8})
                ),
                sexp(
                  al_sym("sz"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("s"), int64_t{16})
                ),
                sexp(
                  al_sym("off"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u>="), al_sym("va"), al_sym("loadva")),
                    sexp(al_sym("-"), al_sym("va"), al_sym("loadva")),
                    int64_t{-1}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("=="), al_sym("info"), int64_t{18}),
                    sexp(al_sym("=="), al_sym("info"), int64_t{34})
                  ),
                  sexp(al_sym(">"), al_sym("shndx"), int64_t{0}),
                  sexp(al_sym("<"), al_sym("shndx"), int64_t{65280}),
                  sexp(al_sym(">"), al_sym("off"), int64_t{0}),
                  sexp(al_sym("<"), al_sym("off"), al_sym("filesz")),
                  sexp(al_sym(">"), al_sym("sz"), int64_t{0}),
                  sexp(al_sym("<="), al_sym("sz"), sexp(al_sym("-"), al_sym("filesz"), al_sym("off"))),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("=="), al_sym("arm"), int64_t{0}),
                    sexp(al_sym("=="), sexp(al_sym("and"), al_sym("off"), int64_t{3}), int64_t{0})
                  ),
                  sexp(al_sym("<"), al_sym("noff"), al_sym("strsz"))
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("ns"),
                      al_sym("i64"),
                      sexp(al_sym("+"), sexp(al_sym("+"), al_sym("page"), al_sym("strtab")), al_sym("noff"))
                    ),
                    sexp(al_sym("j"), al_sym("i64"), int64_t{0})
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("<"), al_sym("j"), sexp(al_sym("-"), al_sym("strsz"), al_sym("noff"))),
                      sexp(al_sym("<"), al_sym("j"), int64_t{24})
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("a"),
                          al_sym("i64"),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("ns")), al_sym("j"))
                          )
                        ),
                        sexp(
                          al_sym("b"),
                          al_sym("i64"),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(
                              al_sym("load"),
                              al_sym("i8"),
                              sexp(al_sym("i64->ptr"), al_sym("name")),
                              al_sym("j")
                            )
                          )
                        )
                      ),
                      sexp(al_sym("if"), sexp(al_sym("!="), al_sym("a"), al_sym("b")), sexp(al_sym("break"))),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("a"), int64_t{0}),
                        sexp(al_sym("ret"), al_sym("off"), al_sym("sz"))
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
                  )
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          ),
          sexp(al_sym("ret"), int64_t{0}, int64_t{0})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_vdso_lookup",
      sexp(sexp(al_sym("base"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("<="), al_sym("base"), int64_t{0}),
          sexp(al_sym(">"), al_sym("base"), int64_t{9223372036854710272LL}),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("base"), int64_t{4095}), int64_t{0})
        ),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("bp"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{4096})),
          sexp(al_sym("page"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("bp")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("call"), "rt_pal_vdso_copy", al_sym("page"), al_sym("base"), int64_t{4096}),
            int64_t{0}
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i32"), al_sym("bp"), int64_t{0})
              ),
              int64_t{1179403647}
            ),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i16"), al_sym("bp"), int64_t{4})
              ),
              int64_t{258}
            ),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i8"), al_sym("bp"), int64_t{6})
              ),
              int64_t{1}
            ),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i16"), al_sym("bp"), int64_t{16})
              ),
              int64_t{3}
            ),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i16"), al_sym("bp"), int64_t{18})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
                int64_t{183},
                int64_t{62}
              )
            ),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i32"), al_sym("bp"), int64_t{20})
              ),
              int64_t{1}
            ),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i16"), al_sym("bp"), int64_t{52})
              ),
              int64_t{64}
            ),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i16"), al_sym("bp"), int64_t{54})
              ),
              int64_t{56}
            )
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("phoff"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("bp"), int64_t{32})
            ),
            sexp(
              al_sym("n"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i16"), al_sym("bp"), int64_t{56})
              )
            ),
            sexp(al_sym("loadva"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("filesz"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("dyn"), al_sym("i64"), int64_t{-1}),
            sexp(al_sym("dynva"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("dynsz"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("phoff"), int64_t{64}),
              sexp(al_sym("<="), al_sym("n"), int64_t{0}),
              sexp(
                al_sym(">"),
                al_sym("phoff"),
                sexp(al_sym("-"), int64_t{4096}, sexp(al_sym("*"), al_sym("n"), int64_t{56}))
              )
            ),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("n")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("p"),
                  al_sym("ptr"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("+"), al_sym("page"), al_sym("phoff")),
                      sexp(al_sym("*"), al_sym("i"), int64_t{56})
                    )
                  )
                ),
                sexp(
                  al_sym("tag"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i32"), al_sym("p"), int64_t{0})
                  )
                ),
                sexp(
                  al_sym("off"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{8})
                ),
                sexp(
                  al_sym("va"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{16})
                ),
                sexp(
                  al_sym("sz"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{32})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("tag"), int64_t{1}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("!="), al_sym("filesz"), int64_t{0}),
                      sexp(al_sym("!="), al_sym("off"), int64_t{0}),
                      sexp(al_sym("<"), al_sym("va"), int64_t{0}),
                      sexp(
                        al_sym("<"),
                        al_sym("sz"),
                        sexp(al_sym("+"), al_sym("phoff"), sexp(al_sym("*"), al_sym("n"), int64_t{56}))
                      ),
                      sexp(al_sym(">"), al_sym("sz"), int64_t{65536}),
                      sexp(
                        al_sym("<"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{40}),
                        al_sym("sz")
                      ),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i32"), al_sym("p"), int64_t{4})
                        ),
                        int64_t{5}
                      )
                    ),
                    sexp(al_sym("ret"), int64_t{0})
                  ),
                  sexp(al_sym("set!"), al_sym("loadva"), al_sym("va")),
                  sexp(al_sym("set!"), al_sym("filesz"), al_sym("sz"))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("tag"), int64_t{2}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("!="), al_sym("dyn"), int64_t{-1}),
                      sexp(al_sym("<"), al_sym("off"), int64_t{64}),
                      sexp(al_sym("<="), al_sym("sz"), int64_t{0}),
                      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("sz"), int64_t{15}), int64_t{0})
                    ),
                    sexp(al_sym("ret"), int64_t{0})
                  ),
                  sexp(al_sym("set!"), al_sym("dyn"), al_sym("off")),
                  sexp(al_sym("set!"), al_sym("dynva"), al_sym("va")),
                  sexp(al_sym("set!"), al_sym("dynsz"), al_sym("sz"))
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("limit"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("filesz"), int64_t{4096}),
                  al_sym("filesz"),
                  int64_t{4096}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("dyn"), int64_t{0}),
                sexp(al_sym(">"), al_sym("dyn"), al_sym("limit")),
                sexp(al_sym("u<"), al_sym("dynva"), al_sym("loadva")),
                sexp(al_sym("!="), sexp(al_sym("-"), al_sym("dynva"), al_sym("loadva")), al_sym("dyn")),
                sexp(al_sym(">"), al_sym("dynsz"), sexp(al_sym("-"), al_sym("limit"), al_sym("dyn")))
              ),
              sexp(al_sym("ret"), int64_t{0})
            )
          ),
          sexp(
            al_sym("let-mv"),
            sexp(sexp(al_sym("off"), al_sym("i64")), sexp(al_sym("size"), al_sym("i64"))),
            sexp(
              al_sym("call"),
              "rt_pal_vdso_symbol",
              al_sym("page"),
              al_sym("dyn"),
              al_sym("dynsz"),
              al_sym("loadva"),
              al_sym("filesz")
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("off"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("p"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("off"), int64_t{4096}),
                    int64_t{4096},
                    sexp(al_sym("and"), al_sym("off"), int64_t{-4096})
                  )
                )
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("p"), sexp(al_sym("+"), al_sym("off"), al_sym("size"))),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("call"),
                      "rt_pal_vdso_copy",
                      al_sym("page"),
                      sexp(al_sym("+"), al_sym("base"), al_sym("p")),
                      int64_t{1}
                    ),
                    int64_t{0}
                  ),
                  sexp(al_sym("ret"), int64_t{0})
                ),
                sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{4096}))
              )
            ),
            sexp(al_sym("ret"), sexp(al_sym("+"), al_sym("base"), al_sym("off")))
          )
        )
      )
    )
  );
}

/// Emit stock clock dispatch and its compiler-visible builtin overrides. Keep all other targets on their old paths.
// local
[[nodiscard]] AlVal xa_air_rt_pal_vdso_clock() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_pal_vdso_probe",
      sexp(sexp(al_sym("entry"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let-mv"),
        sexp(sexp(al_sym("old"), al_sym("i64")), sexp(al_sym("won"), al_sym("b1"))),
        sexp(
          al_sym("cas"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("entry")),
          int64_t{0},
          int64_t{0},
          int64_t{-1}
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("not"), al_sym("won")),
          sexp(al_sym("ret"), al_sym("old"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("fn"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_pal_vdso_lookup", sexp(al_sym("call"), "rt_pal_vdso_ehdr"))
            )
          ),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("entry")),
            int64_t{0},
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("fn"), int64_t{0}),
              int64_t{-2},
              al_sym("fn")
            )
          ),
          sexp(al_sym("ret"), al_sym("fn"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_vdso_gettime",
      sexp(sexp(al_sym("clk"), al_sym("i64")), sexp(al_sym("ts_i"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("static"),
          sexp(al_sym("tailcall"), "rt_pal_vdso_gettime_raw", al_sym("clk"), al_sym("ts_i"))
        ),
        sexp(
          al_sym("linux-glibc"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("sext"),
                al_sym("i64"),
                sexp(
                  al_sym("trunc"),
                  al_sym("i32"),
                  sexp(al_sym("call-ext-raw"), "clock_gettime", int64_t{0}, al_sym("clk"), al_sym("ts_i"))
                )
              ),
              int64_t{0}
            ),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("sys"), al_sym("clock_gettime"), al_sym("clk"), al_sym("ts_i"))
          )
        ),
        sexp(
          al_sym("linux"),
          sexp(al_sym("tailcall"), "rt_pal_vdso_gettime_raw", al_sym("clk"), al_sym("ts_i"))
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("ret"),
            sexp(al_sym("sys"), al_sym("clock_gettime"), al_sym("clk"), al_sym("ts_i"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_vdso_gettime_raw",
      sexp(sexp(al_sym("clk"), al_sym("i64")), sexp(al_sym("ts_i"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("linux"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("clo"),
                al_sym("i64"),
                sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_vdso_clock_clo"))
              ),
              sexp(al_sym("entry"), al_sym("i64"), sexp(al_sym("+"), al_sym("clo"), int64_t{8})),
              sexp(
                al_sym("fn"),
                al_sym("i64"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("entry")),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("fn"), int64_t{0}),
              sexp(
                al_sym("set!"),
                al_sym("fn"),
                sexp(al_sym("call"), "rt_pal_vdso_probe", al_sym("entry"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">"), al_sym("fn"), int64_t{0}),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("trunc"),
                      al_sym("i32"),
                      sexp(
                        al_sym("val->i64"),
                        sexp(
                          al_sym("call-clo"),
                          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("clo"), int64_t{4})),
                          sexp(al_sym("i64->val"), al_sym("clk")),
                          sexp(al_sym("i64->val"), al_sym("ts_i"))
                        )
                      )
                    )
                  ),
                  int64_t{0}
                )
              ),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("sys"), al_sym("clock_gettime"), al_sym("clk"), al_sym("ts_i"))
            )
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("ret"),
            sexp(al_sym("sys"), al_sym("clock_gettime"), al_sym("clk"), al_sym("ts_i"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_sys_time_ns",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{1}),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("tot"), al_sym("i64"), int64_t{0})),
        sexp(
          al_sym("impl"),
          sexp(
            al_sym("apple"),
            sexp(al_sym("set!"), al_sym("tot"), sexp(al_sym("call"), "rt_pal_clock_ns"))
          ),
          sexp(
            al_sym("linux"),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("ts-i"),
                  al_sym("i64"),
                  sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("call"), "rt_pal_vdso_gettime", int64_t{1}, al_sym("ts-i")),
                  int64_t{0}
                ),
                sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{0}))
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("sec"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("ts-i")),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("ns"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("ts-i")),
                      int64_t{8}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("u>"), al_sym("sec"), int64_t{9223372036LL}),
                    sexp(al_sym("u>="), al_sym("ns"), int64_t{1000000000}),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("=="), al_sym("sec"), int64_t{9223372036LL}),
                      sexp(al_sym(">"), al_sym("ns"), int64_t{854775807})
                    )
                  ),
                  sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{0}))
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("tot"),
                  sexp(al_sym("+"), sexp(al_sym("*"), al_sym("sec"), int64_t{1000000000}), al_sym("ns"))
                )
              )
            )
          ),
          sexp(
            al_sym("portable"),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("ts"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16})),
                sexp(
                  al_sym("rc"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sys"),
                    al_sym("clock_gettime"),
                    int64_t{1},
                    sexp(al_sym("ptr->i64"), al_sym("ts"))
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
                sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{0}))
              ),
              sexp(
                al_sym("set!"),
                al_sym("tot"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("*"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("ts"), int64_t{0}),
                    int64_t{1000000000}
                  ),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("ts"), int64_t{8})
                )
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym(">="), al_sym("tot"), int64_t{0}),
            sexp(
              al_sym("=="),
              sexp(al_sym("sar"), sexp(al_sym("shl"), al_sym("tot"), int64_t{3}), int64_t{3}),
              al_sym("tot")
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("tot"), int64_t{3}))
          )
        ),
        sexp(al_sym("ret"), sexp(al_sym("call-rt"), "rt_u64_to_val", al_sym("tot")))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_sys_wall_seconds",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{1}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("ts-i"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("ts-i")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("ts-i")),
          int64_t{8},
          int64_t{0}
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("<"),
            sexp(al_sym("call"), "rt_pal_vdso_gettime", int64_t{0}, al_sym("ts-i")),
            int64_t{0}
          ),
          sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{-8}))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("sec"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("ts-i")),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym(">="), al_sym("sec"), int64_t{0}),
              sexp(
                al_sym("=="),
                sexp(al_sym("sar"), sexp(al_sym("shl"), al_sym("sec"), int64_t{3}), int64_t{3}),
                al_sym("sec")
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("sec"), int64_t{3}))
            )
          ),
          sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{-8}))
        )
      )
    )
  );
}

/// Bridge Linux memory, open, RNG, clock, and futex calls to native APIs.
// local
[[nodiscard]] AlVal xa_air_rt_pal_compat_memory_and_time() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_pal_sys_mmap",
      sexp(
        sexp(al_sym("addr"), al_sym("i64")),
        sexp(al_sym("sz"), al_sym("i64")),
        sexp(al_sym("prot"), al_sym("i64")),
        sexp(al_sym("flags"), al_sym("i64")),
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("off"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("dfl"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("flags"), int64_t{1}), int64_t{0}),
                  int64_t{1},
                  int64_t{2}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("flags"), int64_t{16}), int64_t{0}),
              sexp(al_sym("set!"), al_sym("dfl"), sexp(al_sym("or"), al_sym("dfl"), int64_t{16}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("flags"), int64_t{32}), int64_t{0}),
              sexp(al_sym("set!"), al_sym("dfl"), sexp(al_sym("or"), al_sym("dfl"), int64_t{4096}))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("m"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call-ext-raw"),
                    "mmap",
                    int64_t{0},
                    al_sym("addr"),
                    al_sym("sz"),
                    al_sym("prot"),
                    al_sym("dfl"),
                    al_sym("fd"),
                    al_sym("off")
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("m"), int64_t{-1}),
                sexp(al_sym("tailcall"), "rt_pal_neg_errno")
              ),
              sexp(al_sym("ret"), al_sym("m"))
            )
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("sys"),
              al_sym("mmap"),
              al_sym("addr"),
              al_sym("sz"),
              al_sym("prot"),
              al_sym("flags"),
              al_sym("fd"),
              al_sym("off")
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sys_openat",
      sexp(
        sexp(al_sym("dirfd"), al_sym("i64")),
        sexp(al_sym("path"), al_sym("i64")),
        sexp(al_sym("lfl"), al_sym("i64")),
        sexp(al_sym("mode"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("pfl"), al_sym("i64"), sexp(al_sym("and"), al_sym("lfl"), int64_t{3}))),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("lfl"), int64_t{64}), int64_t{0}),
              sexp(al_sym("set!"), al_sym("pfl"), sexp(al_sym("or"), al_sym("pfl"), int64_t{4}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("lfl"), int64_t{128}), int64_t{0}),
              sexp(al_sym("set!"), al_sym("pfl"), sexp(al_sym("or"), al_sym("pfl"), int64_t{512}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("lfl"), int64_t{512}), int64_t{0}),
              sexp(al_sym("set!"), al_sym("pfl"), sexp(al_sym("or"), al_sym("pfl"), int64_t{8}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("lfl"), int64_t{1024}), int64_t{0}),
              sexp(al_sym("set!"), al_sym("pfl"), sexp(al_sym("or"), al_sym("pfl"), int64_t{16}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("lfl"), int64_t{2048}), int64_t{0}),
              sexp(al_sym("set!"), al_sym("pfl"), sexp(al_sym("or"), al_sym("pfl"), int64_t{32}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("lfl"), int64_t{524288}), int64_t{0}),
              sexp(al_sym("set!"), al_sym("pfl"), sexp(al_sym("or"), al_sym("pfl"), int64_t{64}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("lfl"), int64_t{32768}), int64_t{0}),
              sexp(al_sym("set!"), al_sym("pfl"), sexp(al_sym("or"), al_sym("pfl"), int64_t{128}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("lfl"), int64_t{16384}), int64_t{0}),
              sexp(al_sym("set!"), al_sym("pfl"), sexp(al_sym("or"), al_sym("pfl"), int64_t{256}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("lfl"), int64_t{256}), int64_t{0}),
              sexp(al_sym("set!"), al_sym("pfl"), sexp(al_sym("or"), al_sym("pfl"), int64_t{1024}))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("dfd"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("dirfd"), int64_t{-100}),
                    int64_t{-2},
                    al_sym("dirfd")
                  )
                ),
                sexp(
                  al_sym("os_fl"),
                  al_sym("i64"),
                  sexp(al_sym("call"), "rt_pal_map_open_flags", al_sym("pfl"))
                ),
                sexp(
                  al_sym("fd"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("trunc"),
                      al_sym("i32"),
                      sexp(
                        al_sym("call-ext-raw"),
                        "openat",
                        int64_t{3},
                        al_sym("dfd"),
                        al_sym("path"),
                        al_sym("os_fl"),
                        al_sym("mode")
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
                sexp(al_sym("tailcall"), "rt_pal_neg_errno")
              ),
              sexp(al_sym("ret"), al_sym("fd"))
            )
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("sys"),
              al_sym("openat"),
              al_sym("dirfd"),
              al_sym("path"),
              al_sym("lfl"),
              al_sym("mode")
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sys_getrandom",
      sexp(
        sexp(al_sym("buf"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("flags"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("tailcall"), "rt_pal_getrandom", al_sym("buf"), al_sym("n"))
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sys_clock_gettime",
      sexp(sexp(al_sym("clk"), al_sym("i64")), sexp(al_sym("ts_i"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("dclk"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("clk"), int64_t{1}),
                  int64_t{6},
                  al_sym("clk")
                )
              ),
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("trunc"),
                    al_sym("i32"),
                    sexp(
                      al_sym("call-ext-raw"),
                      "clock_gettime",
                      int64_t{0},
                      al_sym("dclk"),
                      al_sym("ts_i")
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_pal_neg_errno")
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("ret"),
            sexp(al_sym("sys"), al_sym("clock_gettime"), al_sym("clk"), al_sym("ts_i"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sys_nanosleep",
      sexp(sexp(al_sym("req"), al_sym("i64")), sexp(al_sym("rem"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("trunc"),
                    al_sym("i32"),
                    sexp(al_sym("call-ext-raw"), "nanosleep", int64_t{0}, al_sym("req"), al_sym("rem"))
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_pal_neg_errno")
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("ret"),
            sexp(al_sym("sys"), al_sym("nanosleep"), al_sym("req"), al_sym("rem"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sys_futex",
      sexp(
        sexp(al_sym("addr"), al_sym("i64")),
        sexp(al_sym("op"), al_sym("i64")),
        sexp(al_sym("val"), al_sym("i64")),
        sexp(al_sym("ts_i"), al_sym("i64")),
        sexp(al_sym("u2"), al_sym("i64")),
        sexp(al_sym("v3"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("cmd"), al_sym("i64"), sexp(al_sym("and"), al_sym("op"), int64_t{127}))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("cmd"), int64_t{0}),
            sexp(al_sym("=="), al_sym("cmd"), int64_t{9})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("ts_i"), int64_t{0}),
            sexp(
              al_sym("tailcall"),
              "rt_pal_futex_wait",
              al_sym("addr"),
              al_sym("val"),
              int64_t{-1}
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("tp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("ts_i"))),
                sexp(
                  al_sym("sec"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{0})
                ),
                sexp(
                  al_sym("nsec"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{8})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("<"), al_sym("sec"), int64_t{0}),
                  sexp(al_sym("<"), al_sym("nsec"), int64_t{0}),
                  sexp(al_sym(">="), al_sym("nsec"), int64_t{1000000000})
                ),
                sexp(al_sym("ret"), int64_t{-22})
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("ns"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("or"),
                        sexp(al_sym(">"), al_sym("sec"), int64_t{9223372036LL}),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("=="), al_sym("sec"), int64_t{9223372036LL}),
                          sexp(al_sym(">"), al_sym("nsec"), int64_t{854775807})
                        )
                      ),
                      int64_t{9223372036854775807LL},
                      sexp(al_sym("+"), sexp(al_sym("*"), al_sym("sec"), int64_t{1000000000}), al_sym("nsec"))
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("cmd"), int64_t{9}),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("now_ts"),
                        al_sym("i64"),
                        sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
                      ),
                      sexp(
                        al_sym("crc"),
                        al_sym("i64"),
                        sexp(
                          al_sym("call"),
                          "rt_pal_sys_clock_gettime",
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("op"), int64_t{256}), int64_t{0}),
                            int64_t{0},
                            int64_t{1}
                          ),
                          al_sym("now_ts")
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("<"), al_sym("crc"), int64_t{0}),
                      sexp(al_sym("ret"), al_sym("crc"))
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("now"),
                          al_sym("i64"),
                          sexp(
                            al_sym("+"),
                            sexp(
                              al_sym("*"),
                              sexp(
                                al_sym("load"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), al_sym("now_ts")),
                                int64_t{0}
                              ),
                              int64_t{1000000000}
                            ),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("now_ts")),
                              int64_t{8}
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("ns"),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym(">"), al_sym("ns"), al_sym("now")),
                          sexp(al_sym("-"), al_sym("ns"), al_sym("now")),
                          int64_t{0}
                        )
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("tailcall"),
                  "rt_pal_futex_wait",
                  al_sym("addr"),
                  al_sym("val"),
                  al_sym("ns")
                )
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("cmd"), int64_t{1}),
            sexp(al_sym("=="), al_sym("cmd"), int64_t{10})
          ),
          sexp(al_sym("tailcall"), "rt_pal_futex_wake", al_sym("addr"), al_sym("val"))
        ),
        sexp(al_sym("ret"), int64_t{-38})
      )
    )
  );
}

/// Bridge legacy fd, polling, and path operations to native APIs.
// local
[[nodiscard]] AlVal xa_air_rt_pal_compat_fd_and_paths() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_pal_sys_fcntl",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("cmd"), al_sym("i64")),
        sexp(al_sym("arg"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("dcmd"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("cmd"), int64_t{1030}),
                  int64_t{67},
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("=="), al_sym("cmd"), int64_t{0}),
                      sexp(al_sym("=="), al_sym("cmd"), int64_t{1})
                    ),
                    al_sym("cmd"),
                    int64_t{-1}
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("dcmd"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("rc"),
                    al_sym("i64"),
                    sexp(
                      al_sym("sext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("trunc"),
                        al_sym("i32"),
                        sexp(
                          al_sym("call-ext-raw"),
                          "fcntl",
                          int64_t{2},
                          al_sym("fd"),
                          al_sym("dcmd"),
                          al_sym("arg")
                        )
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
                  sexp(al_sym("tailcall"), "rt_pal_neg_errno")
                ),
                sexp(al_sym("ret"), al_sym("rc"))
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("cmd"), int64_t{2}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("rc"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("trunc"),
                      al_sym("i32"),
                      sexp(
                        al_sym("call-ext-raw"),
                        "fcntl",
                        int64_t{2},
                        al_sym("fd"),
                        int64_t{2},
                        sexp(al_sym("and"), al_sym("arg"), int64_t{1})
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
                sexp(al_sym("tailcall"), "rt_pal_neg_errno")
              ),
              sexp(al_sym("ret"), int64_t{0})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("cmd"), int64_t{3}),
              sexp(al_sym("=="), al_sym("cmd"), int64_t{4})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("fl"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("trunc"),
                      al_sym("i32"),
                      sexp(al_sym("call-ext-raw"), "fcntl", int64_t{2}, al_sym("fd"), int64_t{3})
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("fl"), int64_t{0}),
                sexp(al_sym("tailcall"), "rt_pal_neg_errno")
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("cmd"), int64_t{3}),
                sexp(
                  al_sym("ret"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("and"), al_sym("fl"), int64_t{3}),
                    sexp(
                      al_sym("or"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{4}), int64_t{0}),
                        int64_t{2048},
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{8}), int64_t{0}),
                        int64_t{1024},
                        int64_t{0}
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("nfl"),
                    al_sym("i64"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("and"), al_sym("fl"), int64_t{-13}),
                      sexp(
                        al_sym("or"),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("arg"), int64_t{2048}), int64_t{0}),
                          int64_t{4},
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("arg"), int64_t{1024}), int64_t{0}),
                          int64_t{8},
                          int64_t{0}
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("rc"),
                    al_sym("i64"),
                    sexp(
                      al_sym("sext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("trunc"),
                        al_sym("i32"),
                        sexp(
                          al_sym("call-ext-raw"),
                          "fcntl",
                          int64_t{2},
                          al_sym("fd"),
                          int64_t{4},
                          al_sym("nfl")
                        )
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
                  sexp(al_sym("tailcall"), "rt_pal_neg_errno")
                ),
                sexp(al_sym("ret"), int64_t{0})
              )
            )
          ),
          sexp(al_sym("ret"), int64_t{-22})
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("ret"),
            sexp(al_sym("sys"), al_sym("fcntl"), al_sym("fd"), al_sym("cmd"), al_sym("arg"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sys_accept4",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("addr"), al_sym("i64")),
        sexp(al_sym("addrlen"), al_sym("i64")),
        sexp(al_sym("flags"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_pal_accept",
        al_sym("fd"),
        al_sym("addr"),
        al_sym("addrlen"),
        al_sym("flags")
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sys_ppoll",
      sexp(
        sexp(al_sym("fds"), al_sym("i64")),
        sexp(al_sym("nfds"), al_sym("i64")),
        sexp(al_sym("ts_i"), al_sym("i64")),
        sexp(al_sym("sm"), al_sym("i64")),
        sexp(al_sym("ssz"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("ts_i"), int64_t{0}),
        sexp(al_sym("tailcall"), "rt_pal_poll", al_sym("fds"), al_sym("nfds"), int64_t{-1}),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("tp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("ts_i"))),
            sexp(
              al_sym("ms"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("*"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{0}),
                  int64_t{1000}
                ),
                sexp(
                  al_sym("sdiv"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{8}),
                  int64_t{1000000}
                )
              )
            )
          ),
          sexp(al_sym("tailcall"), "rt_pal_poll", al_sym("fds"), al_sym("nfds"), al_sym("ms"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sys_pipe2",
      sexp(sexp(al_sym("fds"), al_sym("i64")), sexp(al_sym("flags"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("trunc"),
                    al_sym("i32"),
                    sexp(al_sym("call-ext-raw"), "pipe", int64_t{0}, al_sym("fds"))
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_pal_neg_errno")
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("rfd"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("fds")), int64_t{0})
                  )
                ),
                sexp(
                  al_sym("wfd"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("fds")), int64_t{4})
                  )
                ),
                sexp(al_sym("err"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("flags"), int64_t{524288}), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("set!"),
                    al_sym("err"),
                    sexp(al_sym("call"), "rt_pal_fcntl_cloexec", al_sym("rfd"))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("err"), int64_t{0}),
                    sexp(
                      al_sym("set!"),
                      al_sym("err"),
                      sexp(al_sym("call"), "rt_pal_fcntl_cloexec", al_sym("wfd"))
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("err"), int64_t{0}),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("flags"), int64_t{2048}), int64_t{0})
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("set!"),
                    al_sym("err"),
                    sexp(al_sym("call"), "rt_pal_fcntl_nonblock", al_sym("rfd"), int64_t{1})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("err"), int64_t{0}),
                    sexp(
                      al_sym("set!"),
                      al_sym("err"),
                      sexp(al_sym("call"), "rt_pal_fcntl_nonblock", al_sym("wfd"), int64_t{1})
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("err"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_pal_close", al_sym("rfd")),
                  sexp(al_sym("call-void"), "rt_pal_close", al_sym("wfd")),
                  sexp(al_sym("ret"), al_sym("err"))
                )
              ),
              sexp(al_sym("ret"), int64_t{0})
            )
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("ret"),
            sexp(al_sym("sys"), al_sym("pipe2"), al_sym("fds"), al_sym("flags"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sys_mkdirat",
      sexp(
        sexp(al_sym("dirfd"), al_sym("i64")),
        sexp(al_sym("path"), al_sym("i64")),
        sexp(al_sym("mode"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("tailcall"), "rt_pal_mkdir", al_sym("path"), al_sym("mode"))
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sys_unlinkat",
      sexp(
        sexp(al_sym("dirfd"), al_sym("i64")),
        sexp(al_sym("path"), al_sym("i64")),
        sexp(al_sym("flags"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("dfd"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("dirfd"), int64_t{-100}),
                  int64_t{-2},
                  al_sym("dirfd")
                )
              ),
              sexp(
                al_sym("dfl"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("flags"), int64_t{512}), int64_t{0}),
                  int64_t{128},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("trunc"),
                    al_sym("i32"),
                    sexp(
                      al_sym("call-ext-raw"),
                      "unlinkat",
                      int64_t{0},
                      al_sym("dfd"),
                      al_sym("path"),
                      al_sym("dfl")
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_pal_neg_errno")
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("sys"),
              al_sym("unlinkat"),
              al_sym("dirfd"),
              al_sym("path"),
              al_sym("flags")
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sys_renameat",
      sexp(
        sexp(al_sym("d1"), al_sym("i64")),
        sexp(al_sym("src"), al_sym("i64")),
        sexp(al_sym("d2"), al_sym("i64")),
        sexp(al_sym("dst"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("tailcall"), "rt_pal_rename", al_sym("src"), al_sym("dst"))
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sys_readlinkat",
      sexp(
        sexp(al_sym("dirfd"), al_sym("i64")),
        sexp(al_sym("path"), al_sym("i64")),
        sexp(al_sym("buf"), al_sym("i64")),
        sexp(al_sym("buflen"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_pal_readlink",
        al_sym("path"),
        al_sym("buf"),
        al_sym("buflen")
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sys_fchmod",
      sexp(sexp(al_sym("fd"), al_sym("i64")), sexp(al_sym("mode"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("trunc"),
                    al_sym("i32"),
                    sexp(al_sym("call-ext-raw"), "fchmod", int64_t{0}, al_sym("fd"), al_sym("mode"))
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_pal_neg_errno")
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(al_sym("ret"), sexp(al_sym("sys"), al_sym("fchmod"), al_sym("fd"), al_sym("mode")))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sys_fchmodat",
      sexp(
        sexp(al_sym("dirfd"), al_sym("i64")),
        sexp(al_sym("path"), al_sym("i64")),
        sexp(al_sym("mode"), al_sym("i64")),
        sexp(al_sym("flags"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("tailcall"), "rt_pal_chmod", al_sym("path"), al_sym("mode"))
    )
  );
}

/// Bridge wait, signal delivery, and descriptor calls; supply ENOSYS stubs.
// local
[[nodiscard]] AlVal xa_air_rt_pal_compat_process() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_pal_sys_wait4",
      sexp(
        sexp(al_sym("pid"), al_sym("i64")),
        sexp(al_sym("st_ptr"), al_sym("i64")),
        sexp(al_sym("opts"), al_sym("i64")),
        sexp(al_sym("ru"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("trunc"),
                    al_sym("i32"),
                    sexp(
                      al_sym("call-ext-raw"),
                      "waitpid",
                      int64_t{0},
                      al_sym("pid"),
                      al_sym("st_ptr"),
                      al_sym("opts")
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_pal_neg_errno")
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">"), al_sym("rc"), int64_t{0}),
                sexp(al_sym("!="), al_sym("st_ptr"), int64_t{0})
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("ws"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i32"),
                        sexp(al_sym("i64->ptr"), al_sym("st_ptr")),
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(al_sym("lo"), al_sym("i64"), sexp(al_sym("and"), al_sym("ws"), int64_t{127}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("lo"), int64_t{127}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("ls"),
                        al_sym("i64"),
                        sexp(
                          al_sym("call"),
                          "rt_pal_unmap_sig",
                          sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("ws"), int64_t{8}), int64_t{255})
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">"), al_sym("ls"), int64_t{0}),
                      sexp(
                        al_sym("store"),
                        al_sym("i32"),
                        sexp(al_sym("i64->ptr"), al_sym("st_ptr")),
                        int64_t{0},
                        sexp(
                          al_sym("trunc"),
                          al_sym("i32"),
                          sexp(
                            al_sym("or"),
                            sexp(al_sym("and"), al_sym("ws"), int64_t{-65281}),
                            sexp(al_sym("shl"), al_sym("ls"), int64_t{8})
                          )
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("lo"), int64_t{0}),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("ls"),
                          al_sym("i64"),
                          sexp(al_sym("call"), "rt_pal_unmap_sig", al_sym("lo"))
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym(">"), al_sym("ls"), int64_t{0}),
                        sexp(
                          al_sym("store"),
                          al_sym("i32"),
                          sexp(al_sym("i64->ptr"), al_sym("st_ptr")),
                          int64_t{0},
                          sexp(
                            al_sym("trunc"),
                            al_sym("i32"),
                            sexp(al_sym("or"), sexp(al_sym("and"), al_sym("ws"), int64_t{-128}), al_sym("ls"))
                          )
                        )
                      )
                    )
                  )
                )
              )
            ),
            sexp(al_sym("ret"), al_sym("rc"))
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("sys"),
              al_sym("wait4"),
              al_sym("pid"),
              al_sym("st_ptr"),
              al_sym("opts"),
              al_sym("ru")
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_waitid_exited_nowait",
      sexp(sexp(al_sym("pid"), al_sym("i64")), sexp(al_sym("si"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("trunc"),
                    al_sym("i32"),
                    sexp(
                      al_sym("call-ext-raw"),
                      "waitid",
                      int64_t{0},
                      int64_t{1},
                      al_sym("pid"),
                      al_sym("si"),
                      int64_t{36}
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_pal_neg_errno")
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret"), int64_t{-38}))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_waitid_exited_nowait_nohang",
      sexp(sexp(al_sym("pid"), al_sym("i64")), sexp(al_sym("si"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("trunc"),
                    al_sym("i32"),
                    sexp(
                      al_sym("call-ext-raw"),
                      "waitid",
                      int64_t{0},
                      int64_t{1},
                      al_sym("pid"),
                      al_sym("si"),
                      int64_t{37}
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_pal_neg_errno")
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret"), int64_t{-38}))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sys_kill",
      sexp(sexp(al_sym("pid"), al_sym("i64")), sexp(al_sym("sig"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("dsig"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("sig"), int64_t{0}),
                  int64_t{0},
                  sexp(al_sym("call"), "rt_pal_map_sig", al_sym("sig"))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("dsig"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{-22})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("rc"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("trunc"),
                      al_sym("i32"),
                      sexp(al_sym("call-ext-raw"), "kill", int64_t{0}, al_sym("pid"), al_sym("dsig"))
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
                sexp(al_sym("tailcall"), "rt_pal_neg_errno")
              ),
              sexp(al_sym("ret"), int64_t{0})
            )
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(al_sym("ret"), sexp(al_sym("sys"), al_sym("kill"), al_sym("pid"), al_sym("sig")))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sys_dup3",
      sexp(
        sexp(al_sym("oldfd"), al_sym("i64")),
        sexp(al_sym("newfd"), al_sym("i64")),
        sexp(al_sym("flags"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("trunc"),
                    al_sym("i32"),
                    sexp(al_sym("call-ext-raw"), "dup2", int64_t{0}, al_sym("oldfd"), al_sym("newfd"))
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_pal_neg_errno")
            ),
            sexp(al_sym("ret"), al_sym("rc"))
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("ret"),
            sexp(al_sym("sys"), al_sym("dup3"), al_sym("oldfd"), al_sym("newfd"), al_sym("flags"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sys_ioctl",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("req"), al_sym("i64")),
        sexp(al_sym("arg"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("trunc"),
                    al_sym("i32"),
                    sexp(
                      al_sym("call-ext-raw"),
                      "ioctl",
                      int64_t{2},
                      al_sym("fd"),
                      al_sym("req"),
                      al_sym("arg")
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_pal_neg_errno")
            ),
            sexp(al_sym("ret"), al_sym("rc"))
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("ret"),
            sexp(al_sym("sys"), al_sym("ioctl"), al_sym("fd"), al_sym("req"), al_sym("arg"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sys_enosys0",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{-38})
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sys_enosys1",
      sexp(sexp(al_sym("a0"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{-38})
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sys_enosys2",
      sexp(sexp(al_sym("a0"), al_sym("i64")), sexp(al_sym("a1"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{-38})
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sys_enosys3",
      sexp(
        sexp(al_sym("a0"), al_sym("i64")),
        sexp(al_sym("a1"), al_sym("i64")),
        sexp(al_sym("a2"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{-38})
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sys_enosys4",
      sexp(
        sexp(al_sym("a0"), al_sym("i64")),
        sexp(al_sym("a1"), al_sym("i64")),
        sexp(al_sym("a2"), al_sym("i64")),
        sexp(al_sym("a3"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{-38})
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sys_enosys5",
      sexp(
        sexp(al_sym("a0"), al_sym("i64")),
        sexp(al_sym("a1"), al_sym("i64")),
        sexp(al_sym("a2"), al_sym("i64")),
        sexp(al_sym("a3"), al_sym("i64")),
        sexp(al_sym("a4"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{-38})
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sys_enosys6",
      sexp(
        sexp(al_sym("a0"), al_sym("i64")),
        sexp(al_sym("a1"), al_sym("i64")),
        sexp(al_sym("a2"), al_sym("i64")),
        sexp(al_sym("a3"), al_sym("i64")),
        sexp(al_sym("a4"), al_sym("i64")),
        sexp(al_sym("a5"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{-38})
    )
  );
}

/// Translate resource IDs, signals, masks, and sigaction layouts.
// local
[[nodiscard]] AlVal xa_air_rt_pal_compat_signal_layout() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_pal_map_rlimit_res",
      sexp(sexp(al_sym("res"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("res"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("res"), int64_t{1}),
        sexp(al_sym("ret"), int64_t{1})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("res"), int64_t{2}),
        sexp(al_sym("ret"), int64_t{2})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("res"), int64_t{3}),
        sexp(al_sym("ret"), int64_t{3})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("res"), int64_t{4}),
        sexp(al_sym("ret"), int64_t{4})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("res"), int64_t{5}),
        sexp(al_sym("ret"), int64_t{5})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("res"), int64_t{6}),
        sexp(al_sym("ret"), int64_t{7})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("res"), int64_t{7}),
        sexp(al_sym("ret"), int64_t{8})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("res"), int64_t{8}),
        sexp(al_sym("ret"), int64_t{6})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("res"), int64_t{9}),
        sexp(al_sym("ret"), int64_t{5})
      ),
      sexp(al_sym("ret"), int64_t{-1})
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_map_sig",
      sexp(sexp(al_sym("sig"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("<"), al_sym("sig"), int64_t{1}),
          sexp(al_sym(">"), al_sym("sig"), int64_t{31})
        ),
        sexp(al_sym("ret"), int64_t{-1})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("sig"), int64_t{7}),
        sexp(al_sym("ret"), int64_t{10})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("sig"), int64_t{10}),
        sexp(al_sym("ret"), int64_t{30})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("sig"), int64_t{12}),
        sexp(al_sym("ret"), int64_t{31})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("sig"), int64_t{16}),
        sexp(al_sym("ret"), int64_t{-1})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("sig"), int64_t{17}),
        sexp(al_sym("ret"), int64_t{20})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("sig"), int64_t{18}),
        sexp(al_sym("ret"), int64_t{19})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("sig"), int64_t{19}),
        sexp(al_sym("ret"), int64_t{17})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("sig"), int64_t{20}),
        sexp(al_sym("ret"), int64_t{18})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("sig"), int64_t{23}),
        sexp(al_sym("ret"), int64_t{16})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("sig"), int64_t{29}),
        sexp(al_sym("ret"), int64_t{23})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("sig"), int64_t{30}),
        sexp(al_sym("ret"), int64_t{-1})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("sig"), int64_t{31}),
        sexp(al_sym("ret"), int64_t{12})
      ),
      sexp(al_sym("ret"), al_sym("sig"))
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_unmap_sig",
      sexp(sexp(al_sym("dsig"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("<"), al_sym("dsig"), int64_t{1}),
          sexp(al_sym(">"), al_sym("dsig"), int64_t{31})
        ),
        sexp(al_sym("ret"), int64_t{-1})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("dsig"), int64_t{7}),
        sexp(al_sym("ret"), int64_t{-1})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("dsig"), int64_t{10}),
        sexp(al_sym("ret"), int64_t{7})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("dsig"), int64_t{12}),
        sexp(al_sym("ret"), int64_t{31})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("dsig"), int64_t{16}),
        sexp(al_sym("ret"), int64_t{23})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("dsig"), int64_t{17}),
        sexp(al_sym("ret"), int64_t{19})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("dsig"), int64_t{18}),
        sexp(al_sym("ret"), int64_t{20})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("dsig"), int64_t{19}),
        sexp(al_sym("ret"), int64_t{18})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("dsig"), int64_t{20}),
        sexp(al_sym("ret"), int64_t{17})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("dsig"), int64_t{23}),
        sexp(al_sym("ret"), int64_t{29})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("dsig"), int64_t{29}),
        sexp(al_sym("ret"), int64_t{-1})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("dsig"), int64_t{30}),
        sexp(al_sym("ret"), int64_t{10})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("dsig"), int64_t{31}),
        sexp(al_sym("ret"), int64_t{12})
      ),
      sexp(al_sym("ret"), al_sym("dsig"))
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_xlate_sigmask",
      sexp(sexp(al_sym("m"), al_sym("i64")), sexp(al_sym("dir"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("out"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("n"), al_sym("i64"), int64_t{1})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<="), al_sym("n"), int64_t{31}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                al_sym("m"),
                sexp(al_sym("shl"), int64_t{1}, sexp(al_sym("-"), al_sym("n"), int64_t{1}))
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("t2"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("dir"), int64_t{0}),
                    sexp(al_sym("call"), "rt_pal_map_sig", al_sym("n")),
                    sexp(al_sym("call"), "rt_pal_unmap_sig", al_sym("n"))
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("t2"), int64_t{0}),
                sexp(
                  al_sym("set!"),
                  al_sym("out"),
                  sexp(
                    al_sym("or"),
                    al_sym("out"),
                    sexp(al_sym("shl"), int64_t{1}, sexp(al_sym("-"), al_sym("t2"), int64_t{1}))
                  )
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), int64_t{1}))
        ),
        sexp(al_sym("ret"), al_sym("out"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sys_sigaction",
      sexp(
        sexp(al_sym("sig"), al_sym("i64")),
        sexp(al_sym("act"), al_sym("i64")),
        sexp(al_sym("oldact"), al_sym("i64")),
        sexp(al_sym("sigsetsize"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("dsig"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_pal_map_sig", al_sym("sig"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("dsig"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{-22})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("dact_i"), al_sym("i64"), int64_t{0}),
                sexp(al_sym("dold_i"), al_sym("i64"), int64_t{0}),
                sexp(al_sym("dact_buf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16})),
                sexp(al_sym("dold_buf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16}))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("act"), int64_t{0}),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(al_sym("ap"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("act"))),
                    sexp(
                      al_sym("h"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("ap"), int64_t{0})
                    ),
                    sexp(
                      al_sym("lf"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("ap"), int64_t{8})
                    ),
                    sexp(
                      al_sym("lm"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("ap"), int64_t{24})
                    ),
                    sexp(al_sym("df"), al_sym("i64"), int64_t{0})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("lf"), int64_t{1}), int64_t{0}),
                    sexp(al_sym("set!"), al_sym("df"), sexp(al_sym("or"), al_sym("df"), int64_t{8}))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("lf"), int64_t{2}), int64_t{0}),
                    sexp(al_sym("set!"), al_sym("df"), sexp(al_sym("or"), al_sym("df"), int64_t{32}))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("lf"), int64_t{4}), int64_t{0}),
                    sexp(al_sym("set!"), al_sym("df"), sexp(al_sym("or"), al_sym("df"), int64_t{64}))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("lf"), int64_t{134217728}), int64_t{0}),
                    sexp(al_sym("set!"), al_sym("df"), sexp(al_sym("or"), al_sym("df"), int64_t{1}))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("lf"), int64_t{268435456}), int64_t{0}),
                    sexp(al_sym("set!"), al_sym("df"), sexp(al_sym("or"), al_sym("df"), int64_t{2}))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("lf"), int64_t{2147483648LL}), int64_t{0}),
                    sexp(al_sym("set!"), al_sym("df"), sexp(al_sym("or"), al_sym("df"), int64_t{4}))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("lf"), int64_t{1073741824}), int64_t{0}),
                    sexp(al_sym("set!"), al_sym("df"), sexp(al_sym("or"), al_sym("df"), int64_t{16}))
                  ),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("dact_buf"), int64_t{0}, al_sym("h")),
                  sexp(
                    al_sym("store"),
                    al_sym("i32"),
                    al_sym("dact_buf"),
                    int64_t{8},
                    sexp(
                      al_sym("trunc"),
                      al_sym("i32"),
                      sexp(al_sym("call"), "rt_pal_xlate_sigmask", al_sym("lm"), int64_t{0})
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i32"),
                    al_sym("dact_buf"),
                    int64_t{12},
                    sexp(al_sym("trunc"), al_sym("i32"), al_sym("df"))
                  ),
                  sexp(al_sym("set!"), al_sym("dact_i"), sexp(al_sym("ptr->i64"), al_sym("dact_buf")))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("oldact"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("memset"),
                    al_sym("dold_buf"),
                    sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
                    int64_t{16}
                  ),
                  sexp(al_sym("set!"), al_sym("dold_i"), sexp(al_sym("ptr->i64"), al_sym("dold_buf")))
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("rc"),
                    al_sym("i64"),
                    sexp(
                      al_sym("sext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("trunc"),
                        al_sym("i32"),
                        sexp(
                          al_sym("call-ext-raw"),
                          "sigaction",
                          int64_t{0},
                          al_sym("dsig"),
                          al_sym("dact_i"),
                          al_sym("dold_i")
                        )
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
                  sexp(al_sym("tailcall"), "rt_pal_neg_errno")
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("oldact"), int64_t{0}),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(al_sym("op"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("oldact"))),
                      sexp(
                        al_sym("df"),
                        al_sym("i64"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i32"), al_sym("dold_buf"), int64_t{12})
                        )
                      ),
                      sexp(al_sym("lf"), al_sym("i64"), int64_t{0})
                    ),
                    sexp(
                      al_sym("memset"),
                      al_sym("op"),
                      sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
                      int64_t{32}
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("op"),
                      int64_t{0},
                      sexp(al_sym("load"), al_sym("i64"), al_sym("dold_buf"), int64_t{0})
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("df"), int64_t{8}), int64_t{0}),
                      sexp(al_sym("set!"), al_sym("lf"), sexp(al_sym("or"), al_sym("lf"), int64_t{1}))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("df"), int64_t{32}), int64_t{0}),
                      sexp(al_sym("set!"), al_sym("lf"), sexp(al_sym("or"), al_sym("lf"), int64_t{2}))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("df"), int64_t{64}), int64_t{0}),
                      sexp(al_sym("set!"), al_sym("lf"), sexp(al_sym("or"), al_sym("lf"), int64_t{4}))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("df"), int64_t{1}), int64_t{0}),
                      sexp(al_sym("set!"), al_sym("lf"), sexp(al_sym("or"), al_sym("lf"), int64_t{134217728}))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("df"), int64_t{2}), int64_t{0}),
                      sexp(al_sym("set!"), al_sym("lf"), sexp(al_sym("or"), al_sym("lf"), int64_t{268435456}))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("df"), int64_t{4}), int64_t{0}),
                      sexp(
                        al_sym("set!"),
                        al_sym("lf"),
                        sexp(al_sym("or"), al_sym("lf"), int64_t{2147483648LL})
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("df"), int64_t{16}), int64_t{0}),
                      sexp(
                        al_sym("set!"),
                        al_sym("lf"),
                        sexp(al_sym("or"), al_sym("lf"), int64_t{1073741824})
                      )
                    ),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("op"), int64_t{8}, al_sym("lf")),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("op"),
                      int64_t{24},
                      sexp(
                        al_sym("call"),
                        "rt_pal_xlate_sigmask",
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i32"), al_sym("dold_buf"), int64_t{8})
                        ),
                        int64_t{1}
                      )
                    )
                  )
                ),
                sexp(al_sym("ret"), int64_t{0})
              )
            )
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("sys"),
              al_sym("rt_sigaction"),
              al_sym("sig"),
              al_sym("act"),
              al_sym("oldact"),
              al_sym("sigsetsize")
            )
          )
        )
      )
    )
  );
}

/// Bridge resource limit queries and Linux stat layouts to native APIs.
// local
[[nodiscard]] AlVal xa_air_rt_pal_compat_limits_and_stat() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_pal_sys_getrlimit",
      sexp(sexp(al_sym("res"), al_sym("i64")), sexp(al_sym("rlim"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("dres"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_pal_map_rlimit_res", al_sym("res"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("dres"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{-22})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("rc"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("trunc"),
                      al_sym("i32"),
                      sexp(al_sym("call-ext-raw"), "getrlimit", int64_t{0}, al_sym("dres"), al_sym("rlim"))
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
                sexp(al_sym("tailcall"), "rt_pal_neg_errno")
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("rp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("rlim"))),
                  sexp(
                    al_sym("cur"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("rp"), int64_t{0})
                  ),
                  sexp(
                    al_sym("mx"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("rp"), int64_t{8})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("cur"), int64_t{9223372036854775807LL}),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("rp"), int64_t{0}, int64_t{-1})
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("mx"), int64_t{9223372036854775807LL}),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("rp"), int64_t{8}, int64_t{-1})
                )
              ),
              sexp(al_sym("ret"), int64_t{0})
            )
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("ret"),
            sexp(al_sym("sys"), al_sym("getrlimit"), al_sym("res"), al_sym("rlim"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sys_prlimit64",
      sexp(
        sexp(al_sym("pid"), al_sym("i64")),
        sexp(al_sym("res"), al_sym("i64")),
        sexp(al_sym("newlim"), al_sym("i64")),
        sexp(al_sym("oldlim"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("pid"), int64_t{0}),
            sexp(al_sym("ret"), int64_t{-38})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("dres"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_pal_map_rlimit_res", al_sym("res"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("dres"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{-22})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("oldlim"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("rc1"),
                    al_sym("i64"),
                    sexp(al_sym("call"), "rt_pal_sys_getrlimit", al_sym("res"), al_sym("oldlim"))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("rc1"), int64_t{0}),
                  sexp(al_sym("ret"), al_sym("rc1"))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("newlim"), int64_t{0}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("np"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("newlim"))),
                  sexp(al_sym("dnew"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16})),
                  sexp(
                    al_sym("cur"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("np"), int64_t{0})
                  ),
                  sexp(
                    al_sym("mx"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("np"), int64_t{8})
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("dnew"),
                  int64_t{0},
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("cur"), int64_t{-1}),
                    int64_t{9223372036854775807LL},
                    al_sym("cur")
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("dnew"),
                  int64_t{8},
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("mx"), int64_t{-1}),
                    int64_t{9223372036854775807LL},
                    al_sym("mx")
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("rc2"),
                      al_sym("i64"),
                      sexp(
                        al_sym("sext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("trunc"),
                          al_sym("i32"),
                          sexp(
                            al_sym("call-ext-raw"),
                            "setrlimit",
                            int64_t{0},
                            al_sym("dres"),
                            sexp(al_sym("ptr->i64"), al_sym("dnew"))
                          )
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("rc2"), int64_t{0}),
                    sexp(al_sym("tailcall"), "rt_pal_neg_errno")
                  )
                )
              )
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("sys"),
              al_sym("prlimit64"),
              al_sym("pid"),
              al_sym("res"),
              al_sym("newlim"),
              al_sym("oldlim")
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sys_fstatat",
      sexp(
        sexp(al_sym("dirfd"), al_sym("i64")),
        sexp(al_sym("path"), al_sym("i64")),
        sexp(al_sym("out_buf"), al_sym("i64")),
        sexp(al_sym("flags"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("ddirfd"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("dirfd"), int64_t{-100}),
                  int64_t{-2},
                  al_sym("dirfd")
                )
              ),
              sexp(
                al_sym("dflags"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("flags"), int64_t{256}), int64_t{0}),
                  int64_t{32},
                  int64_t{0}
                )
              ),
              sexp(al_sym("sb"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{160})),
              sexp(al_sym("sb_i"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("sb"))),
              sexp(
                al_sym("use_fstat"),
                al_sym("b1"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("flags"), int64_t{4096}), int64_t{0}),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("=="), al_sym("path"), int64_t{0}),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("path")), int64_t{0})
                      ),
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  al_sym("use_fstat"),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("trunc"),
                      al_sym("i32"),
                      sexp(al_sym("call-ext-raw"), "fstat", int64_t{0}, al_sym("ddirfd"), al_sym("sb_i"))
                    )
                  ),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("trunc"),
                      al_sym("i32"),
                      sexp(
                        al_sym("call-ext-raw"),
                        "fstatat",
                        int64_t{0},
                        al_sym("ddirfd"),
                        al_sym("path"),
                        al_sym("sb_i"),
                        al_sym("dflags")
                      )
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_pal_neg_errno")
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("out"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("out_buf")))),
              sexp(
                al_sym("memset"),
                al_sym("out"),
                sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
                int64_t{128}
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("out"),
                int64_t{0},
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i32"), al_sym("sb"), int64_t{0})
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("out"),
                int64_t{8},
                sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{8})
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                al_sym("out"),
                int64_t{16},
                sexp(
                  al_sym("zext"),
                  al_sym("i32"),
                  sexp(al_sym("load"), al_sym("i16"), al_sym("sb"), int64_t{4})
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                al_sym("out"),
                int64_t{20},
                sexp(
                  al_sym("zext"),
                  al_sym("i32"),
                  sexp(al_sym("load"), al_sym("i16"), al_sym("sb"), int64_t{6})
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                al_sym("out"),
                int64_t{24},
                sexp(al_sym("load"), al_sym("i32"), al_sym("sb"), int64_t{16})
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                al_sym("out"),
                int64_t{28},
                sexp(al_sym("load"), al_sym("i32"), al_sym("sb"), int64_t{20})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("out"),
                int64_t{48},
                sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{96})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("out"),
                int64_t{72},
                sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{32})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("out"),
                int64_t{80},
                sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{40})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("out"),
                int64_t{88},
                sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{48})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("out"),
                int64_t{96},
                sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{56})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("out"),
                int64_t{104},
                sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{64})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("out"),
                int64_t{112},
                sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{72})
              ),
              sexp(al_sym("ret"), int64_t{0})
            )
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("sys"),
              al_sym("newfstatat"),
              al_sym("dirfd"),
              al_sym("path"),
              al_sym("out_buf"),
              al_sym("flags")
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_sys_statx",
      sexp(
        sexp(al_sym("dirfd"), al_sym("i64")),
        sexp(al_sym("path"), al_sym("i64")),
        sexp(al_sym("flags"), al_sym("i64")),
        sexp(al_sym("mask"), al_sym("i64")),
        sexp(al_sym("out_buf"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("ddirfd"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("dirfd"), int64_t{-100}),
                  int64_t{-2},
                  al_sym("dirfd")
                )
              ),
              sexp(
                al_sym("dflags"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("flags"), int64_t{256}), int64_t{0}),
                  int64_t{32},
                  int64_t{0}
                )
              ),
              sexp(al_sym("sb"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{160})),
              sexp(al_sym("sb_i"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("sb"))),
              sexp(
                al_sym("use_fstat"),
                al_sym("b1"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("flags"), int64_t{4096}), int64_t{0}),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("=="), al_sym("path"), int64_t{0}),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("path")), int64_t{0})
                      ),
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  al_sym("use_fstat"),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("trunc"),
                      al_sym("i32"),
                      sexp(al_sym("call-ext-raw"), "fstat", int64_t{0}, al_sym("ddirfd"), al_sym("sb_i"))
                    )
                  ),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("trunc"),
                      al_sym("i32"),
                      sexp(
                        al_sym("call-ext-raw"),
                        "fstatat",
                        int64_t{0},
                        al_sym("ddirfd"),
                        al_sym("path"),
                        al_sym("sb_i"),
                        al_sym("dflags")
                      )
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_pal_neg_errno")
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("out"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("out_buf"))),
                sexp(
                  al_sym("sdev"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i32"), al_sym("sb"), int64_t{0})
                  )
                )
              ),
              sexp(
                al_sym("memset"),
                al_sym("out"),
                sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
                int64_t{256}
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                al_sym("out"),
                int64_t{0},
                sexp(al_sym("trunc"), al_sym("i32"), int64_t{2047})
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                al_sym("out"),
                int64_t{16},
                sexp(
                  al_sym("zext"),
                  al_sym("i32"),
                  sexp(al_sym("load"), al_sym("i16"), al_sym("sb"), int64_t{6})
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                al_sym("out"),
                int64_t{20},
                sexp(al_sym("load"), al_sym("i32"), al_sym("sb"), int64_t{16})
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                al_sym("out"),
                int64_t{24},
                sexp(al_sym("load"), al_sym("i32"), al_sym("sb"), int64_t{20})
              ),
              sexp(
                al_sym("store"),
                al_sym("i16"),
                al_sym("out"),
                int64_t{28},
                sexp(al_sym("load"), al_sym("i16"), al_sym("sb"), int64_t{4})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("out"),
                int64_t{32},
                sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{8})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("out"),
                int64_t{40},
                sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{96})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("out"),
                int64_t{64},
                sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{32})
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                al_sym("out"),
                int64_t{72},
                sexp(
                  al_sym("trunc"),
                  al_sym("i32"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{40})
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("out"),
                int64_t{80},
                sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{80})
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                al_sym("out"),
                int64_t{88},
                sexp(
                  al_sym("trunc"),
                  al_sym("i32"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{88})
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("out"),
                int64_t{96},
                sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{64})
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                al_sym("out"),
                int64_t{104},
                sexp(
                  al_sym("trunc"),
                  al_sym("i32"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{72})
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("out"),
                int64_t{112},
                sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{48})
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                al_sym("out"),
                int64_t{120},
                sexp(
                  al_sym("trunc"),
                  al_sym("i32"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{56})
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                al_sym("out"),
                int64_t{136},
                sexp(
                  al_sym("trunc"),
                  al_sym("i32"),
                  sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("sdev"), int64_t{24}), int64_t{255})
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                al_sym("out"),
                int64_t{140},
                sexp(
                  al_sym("trunc"),
                  al_sym("i32"),
                  sexp(al_sym("and"), al_sym("sdev"), int64_t{16777215})
                )
              ),
              sexp(al_sym("ret"), int64_t{0})
            )
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("sys"),
              al_sym("statx"),
              al_sym("dirfd"),
              al_sym("path"),
              al_sym("flags"),
              al_sym("mask"),
              al_sym("out_buf")
            )
          )
        )
      )
    )
  );
}

/// Return Apple syscall compatibility bridges used when legacy Linux (sys ...) forms lower on Darwin/iOS.
[[nodiscard]] AlVal xa_air_rt_pal_compat_routines() {
  [[maybe_unused]] const auto _x_th_1 = xa_air_rt_pal_compat_limits_and_stat();
  [[maybe_unused]] const auto _x_th_2 = xa_append_fast(xa_air_rt_pal_compat_signal_layout(), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_append_fast(xa_air_rt_pal_compat_process(), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_append_fast(xa_air_rt_pal_compat_fd_and_paths(), _x_th_3);
  return xa_append_fast(xa_air_rt_pal_compat_memory_and_time(), _x_th_4);
}

/// Return the Apple AArch64 machine-level pthread start routine rt_pal_pthread_trampoline (C ABI, x0 = start
/// packet) as AArch64 ASM IR: saves x19..x30, unpacks the packet through rt_pal_pthread_trampoline_prep, sets
/// x28 = tc, x27 = [tc+16] (hp), x26 = [tc+24] (hl), x19..x22 = nil and a hard-terminated counted frame
/// ([x29] = 0, [x29-8] = 0 slots), calls entry(arg), clears the --lib TLS binding, then publishes [tc+192] = 1
/// (store-release, last: a reaper or shutdown that sees it may free the TC and delete rt_lib_tc_key) and returns NULL.
/// Appended to Apple and Android objects only (never writes TPIDR_EL0, so Bionic's thread pointer stays intact).
[[nodiscard]] AlVal xa_air_rt_pal_a64_pthread_tramp_ir() {
  return al_list(
    al_list(al_sym("lbl"), "rt_pal_pthread_trampoline"),
    al_list(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
    al_list(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
    al_list(al_sym("stp-pre"), int64_t{19}, int64_t{20}, int64_t{31}, int64_t{-2}),
    al_list(al_sym("stp-pre"), int64_t{21}, int64_t{22}, int64_t{31}, int64_t{-2}),
    al_list(al_sym("stp-pre"), int64_t{23}, int64_t{24}, int64_t{31}, int64_t{-2}),
    al_list(al_sym("stp-pre"), int64_t{25}, int64_t{26}, int64_t{31}, int64_t{-2}),
    al_list(al_sym("stp-pre"), int64_t{27}, int64_t{28}, int64_t{31}, int64_t{-2}),
    al_list(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{48}),
    al_list(al_sym("add-i"), int64_t{1}, int64_t{31}, int64_t{0}),
    al_list(al_sym("bl"), "rt_pal_pthread_trampoline_prep"),
    al_list(al_sym("ldr-x"), int64_t{9}, int64_t{31}, int64_t{0}),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{31}, int64_t{8}),
    al_list(al_sym("ldr-x"), int64_t{28}, int64_t{31}, int64_t{16}),
    al_list(al_sym("str-x"), int64_t{28}, int64_t{28}, int64_t{0}),
    al_list(al_sym("ldr-x"), int64_t{27}, int64_t{28}, int64_t{16}),
    al_list(al_sym("ldr-x"), int64_t{26}, int64_t{28}, int64_t{24}),
    al_list(al_sym("movz"), int64_t{19}, int64_t{7}, int64_t{0}),
    al_list(al_sym("movz"), int64_t{20}, int64_t{7}, int64_t{0}),
    al_list(al_sym("movz"), int64_t{21}, int64_t{7}, int64_t{0}),
    al_list(al_sym("movz"), int64_t{22}, int64_t{7}, int64_t{0}),
    al_list(al_sym("add-i"), int64_t{29}, int64_t{31}, int64_t{40}),
    al_list(al_sym("str-x"), int64_t{31}, int64_t{29}, int64_t{0}),
    al_list(al_sym("stur-x"), int64_t{31}, int64_t{29}, int64_t{-8}),
    al_list(al_sym("blr"), int64_t{9}),
    al_list(al_sym("ldr-x"), int64_t{0}, int64_t{31}, int64_t{24}),
    al_list(al_sym("bl"), "rt_pal_pthread_trampoline_fini"),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{31}, int64_t{16}),
    al_list(al_sym("add-i"), int64_t{16}, int64_t{16}, int64_t{192}),
    al_list(al_sym("movz"), int64_t{17}, int64_t{1}, int64_t{0}),
    al_list(al_sym("stlr-x"), int64_t{17}, int64_t{16}),
    al_list(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{48}),
    al_list(al_sym("ldp-post"), int64_t{27}, int64_t{28}, int64_t{31}, int64_t{2}),
    al_list(al_sym("ldp-post"), int64_t{25}, int64_t{26}, int64_t{31}, int64_t{2}),
    al_list(al_sym("ldp-post"), int64_t{23}, int64_t{24}, int64_t{31}, int64_t{2}),
    al_list(al_sym("ldp-post"), int64_t{21}, int64_t{22}, int64_t{31}, int64_t{2}),
    al_list(al_sym("ldp-post"), int64_t{19}, int64_t{20}, int64_t{31}, int64_t{2}),
    al_list(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
    al_list(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
    al_list(al_sym("ret"))
  );
}

/// Return the x86-64 Android (tc-r15) machine-level pthread start routine rt_pal_pthread_trampoline (SysV C ABI, rdi =
/// start packet) as x86-64 IR: saves rbx/rbp/r12..r15, unpacks the packet through rt_pal_pthread_trampoline_prep,
/// sets r15 = tc ([tc] = tc), r12 = [tc+16] (hp), r13 = [tc+24] (hl), rbx/r14 = nil and a terminated counted frame
/// ([rbp] = 0, [rbp-8] = 0 slots), calls entry(arg), clears the --lib TLS binding, then publishes [tc+192] = 1
/// (a plain x86-64 store is a release store; last, since a reaper or shutdown that sees it may free the TC and delete
/// rt_lib_tc_key), restores the callee-saved registers and returns NULL. Never touches %gs, FSGSBASE or arch_prctl (Bionic owns the thread's TLS).
[[nodiscard]] AlVal xa_air_rt_pal_x64_pthread_tramp_ir() {
  return al_list(
    al_list(int64_t{0}, "rt_pal_pthread_trampoline"),
    al_list(int64_t{18}, int64_t{3}),
    al_list(int64_t{18}, int64_t{5}),
    al_list(int64_t{18}, int64_t{12}),
    al_list(int64_t{18}, int64_t{13}),
    al_list(int64_t{18}, int64_t{14}),
    al_list(int64_t{18}, int64_t{15}),
    al_list(int64_t{12}, int64_t{4}, int64_t{40}),
    al_list(int64_t{1}, int64_t{6}, int64_t{4}),
    al_list(int64_t{9}, "rt_pal_pthread_trampoline_prep"),
    al_list(int64_t{2}, int64_t{15}, int64_t{4}, int64_t{16}),
    al_list(int64_t{3}, int64_t{15}, int64_t{0}, int64_t{15}),
    al_list(int64_t{2}, int64_t{12}, int64_t{15}, int64_t{16}),
    al_list(int64_t{2}, int64_t{13}, int64_t{15}, int64_t{24}),
    al_list(int64_t{4}, int64_t{3}, int64_t{7}),
    al_list(int64_t{4}, int64_t{14}, int64_t{7}),
    al_list(int64_t{2}, int64_t{0}, int64_t{4}, int64_t{0}),
    al_list(int64_t{2}, int64_t{7}, int64_t{4}, int64_t{8}),
    al_list(int64_t{20}, int64_t{0}),
    al_list(int64_t{1}, int64_t{5}, int64_t{4}),
    al_list(int64_t{20}, int64_t{0}),
    al_list(int64_t{59}, int64_t{0}),
    al_list(int64_t{11}, int64_t{4}, int64_t{16}),
    al_list(int64_t{2}, int64_t{7}, int64_t{4}, int64_t{24}),
    al_list(int64_t{9}, "rt_pal_pthread_trampoline_fini"),
    al_list(int64_t{2}, int64_t{10}, int64_t{4}, int64_t{16}),
    al_list(int64_t{4}, int64_t{11}, int64_t{1}),
    al_list(int64_t{3}, int64_t{10}, int64_t{192}, int64_t{11}),
    al_list(int64_t{11}, int64_t{4}, int64_t{40}),
    al_list(int64_t{19}, int64_t{15}),
    al_list(int64_t{19}, int64_t{14}),
    al_list(int64_t{19}, int64_t{13}),
    al_list(int64_t{19}, int64_t{12}),
    al_list(int64_t{19}, int64_t{5}),
    al_list(int64_t{19}, int64_t{3}),
    al_list(int64_t{163}, int64_t{0}, int64_t{0}),
    al_list(int64_t{21})
  );
}

/// Drop the fail-closed AIR rt_pal_pthread_trampoline from a lowered runtime function list, for object writers
/// that append the machine-level trampoline (xa-air-rt-pal-a64-pthread-tramp-ir, xa-air-rt-pal-x64-pthread-tramp-ir)
/// under the same label.
[[nodiscard]] AlVal xa_air_rt_pal_drop_fallback_tramp(auto fns, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else if (al_equal(xa_air_fn_name(al_head(fns)), "rt_pal_pthread_trampoline")) {
    return xa_air_rt_pal_drop_fallback_tramp(al_tail(fns), acc);
  } else {
    return xa_air_rt_pal_drop_fallback_tramp(al_tail(fns), al_cons(al_head(fns), acc));
  }
}

/// Zero-copy borrowed mutable output slice (`c-mut-bytes` -> `mut-bytes`, subtag 96) with LIFO TC revocation.
/// Slot table at TC+74240..77311 (64 x 48B): {prev_cleanup @0, sz=1 @8, gen @16, base @24, len @32, idx @40};
/// current stack depth at TC+74224. Automatically revoked on export-c return/trap via TC[70064] (ffi-cleanup-top).
// local
[[nodiscard]] AlVal xa_air_rt_pal_mut_bytes_core() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_ffi_cmutbytes_to_val",
      sexp(sexp(al_sym("p"), al_sym("i64")), sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("<"), al_sym("n"), int64_t{0}),
          sexp(al_sym(">"), al_sym("n"), int64_t{1073741824})
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_oob")),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), al_sym("n"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("p"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("p"), al_sym("n"))
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("tc0"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
          sexp(
            al_sym("d0"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc0"), int64_t{74224})),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>="), al_sym("d0"), int64_t{64}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_mb_cap")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("obj"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", int64_t{32})),
          sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
          sexp(
            al_sym("depth"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{74224})),
              int64_t{0}
            )
          ),
          sexp(al_sym("gen"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>="), al_sym("depth"), int64_t{64}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_mb_cap")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("impl"),
          sexp(
            al_sym("wasm32"),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("gp"),
                  al_sym("ptr"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_mut_bytes_gen"))
                ),
                sexp(
                  al_sym("g1"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("gp"), int64_t{0}),
                    int64_t{1}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("g1"), int64_t{0}),
                sexp(al_sym("set!"), al_sym("g1"), int64_t{1})
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("gp"), int64_t{0}, al_sym("g1")),
              sexp(al_sym("set!"), al_sym("gen"), al_sym("g1"))
            )
          ),
          sexp(
            al_sym("portable"),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("g1"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("xadd"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_mut_bytes_gen")),
                      int64_t{0},
                      int64_t{1}
                    ),
                    int64_t{1}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("g1"), int64_t{0}),
                sexp(
                  al_sym("set!"),
                  al_sym("g1"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("xadd"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_mut_bytes_gen")),
                      int64_t{0},
                      int64_t{1}
                    ),
                    int64_t{1}
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("gen"), al_sym("g1"))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("sp"),
                  al_sym("ptr"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_ext_bytes_state"))
                )
              ),
              sexp(
                al_sym("while"),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("load-acq"), al_sym("i64"), al_sym("sp"), int64_t{0}),
                    int64_t{2}
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("st"),
                      al_sym("i64"),
                      sexp(al_sym("load-acq"), al_sym("i64"), al_sym("sp"), int64_t{0})
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), sexp(al_sym("and"), al_sym("st"), int64_t{8}), int64_t{0}),
                    sexp(
                      al_sym("let-mv"),
                      sexp(sexp(al_sym("_o"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
                      sexp(
                        al_sym("cas"),
                        al_sym("i64"),
                        al_sym("sp"),
                        int64_t{0},
                        al_sym("st"),
                        sexp(al_sym("or"), al_sym("st"), int64_t{2})
                      ),
                      sexp(al_sym("if"), al_sym("ok"), sexp(al_sym("break")))
                    )
                  )
                )
              )
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("slot"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), al_sym("tc"), int64_t{74240}),
                sexp(al_sym("*"), al_sym("depth"), int64_t{48})
              )
            ),
            sexp(al_sym("sp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("slot"))),
            sexp(al_sym("op"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("obj")))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("sp"),
            int64_t{0},
            sexp(al_sym("tc-load"), al_sym("ffi-cleanup-top"))
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{8}, int64_t{1}),
          sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{16}, al_sym("gen")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{24}, al_sym("p")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{32}, al_sym("n")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{40}, al_sym("depth")),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{74224})),
            int64_t{0},
            sexp(al_sym("+"), al_sym("depth"), int64_t{1})
          ),
          sexp(al_sym("tc-store"), al_sym("ffi-cleanup-top"), al_sym("slot")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("op"), int64_t{0}, int64_t{8288}),
          sexp(al_sym("store"), al_sym("i64"), al_sym("op"), int64_t{8}, al_sym("depth")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("op"), int64_t{16}, al_sym("gen")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("op"), int64_t{24}, al_sym("tc")),
          sexp(
            al_sym("ret"),
            sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("obj"), int64_t{5}))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_mut_bytes_resolve",
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64"), al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_sb_cap_err"),
          sexp(al_sym("ret"), int64_t{0}, int64_t{0})
        )
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_type"),
            sexp(al_sym("ret"), int64_t{0}, int64_t{0})
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("op"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5}))
            ),
            sexp(
              al_sym("sub"),
              al_sym("i64"),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{0}),
                int64_t{248}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("sub"), int64_t{96}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_err_type"),
              sexp(al_sym("ret"), int64_t{0}, int64_t{0})
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("sidx"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{8})
              ),
              sexp(
                al_sym("gen"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{16})
              ),
              sexp(
                al_sym("otc"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{24})
              ),
              sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("otc"), al_sym("tc")),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_mb_wrong_thr")),
                sexp(al_sym("ret"), int64_t{0}, int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("gen"), int64_t{0}),
                sexp(al_sym("u>="), al_sym("sidx"), int64_t{64})
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_mb_revoked")),
                sexp(al_sym("ret"), int64_t{0}, int64_t{0})
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("sp"),
                  al_sym("ptr"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("+"), al_sym("tc"), int64_t{74240}),
                      sexp(al_sym("*"), al_sym("sidx"), int64_t{48})
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{16}),
                  al_sym("gen")
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_mb_revoked")),
                  sexp(al_sym("ret"), int64_t{0}, int64_t{0})
                )
              ),
              sexp(
                al_sym("ret"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{24}),
                sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{32})
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_mut_bytes_p",
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                  int64_t{0}
                ),
                int64_t{248}
              ),
              int64_t{96}
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_val_t")),
              int64_t{0}
            )
          ),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_mut_bytes_len",
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let-mv"),
        sexp(sexp(al_sym("base"), al_sym("i64")), sexp(al_sym("blen"), al_sym("i64"))),
        sexp(al_sym("call"), "rt_mut_bytes_resolve", al_sym("v")),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("shl"), al_sym("blen"), int64_t{3}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_mut_bytes_u8_at",
      sexp(sexp(al_sym("v"), al_sym("val")), sexp(al_sym("off_v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("ow"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("off_v")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ow"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("base"), al_sym("i64")), sexp(al_sym("blen"), al_sym("i64"))),
          sexp(al_sym("call"), "rt_mut_bytes_resolve", al_sym("v")),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("off"), al_sym("i64"), sexp(al_sym("sar"), al_sym("ow"), int64_t{3}))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("off"), int64_t{0}),
                sexp(al_sym("<"), al_sym("blen"), int64_t{1}),
                sexp(al_sym("u>"), al_sym("off"), sexp(al_sym("-"), al_sym("blen"), int64_t{1}))
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_prim_oob"),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("i64->val"),
                sexp(
                  al_sym("shl"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i8"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("base"), al_sym("off"))),
                      int64_t{0}
                    )
                  ),
                  int64_t{3}
                )
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_mut_bytes_u16_at",
      sexp(sexp(al_sym("v"), al_sym("val")), sexp(al_sym("off_v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("ow"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("off_v")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ow"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("base"), al_sym("i64")), sexp(al_sym("blen"), al_sym("i64"))),
          sexp(al_sym("call"), "rt_mut_bytes_resolve", al_sym("v")),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("off"), al_sym("i64"), sexp(al_sym("sar"), al_sym("ow"), int64_t{3}))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("off"), int64_t{0}),
                sexp(al_sym("<"), al_sym("blen"), int64_t{2}),
                sexp(al_sym("u>"), al_sym("off"), sexp(al_sym("-"), al_sym("blen"), int64_t{2}))
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_prim_oob"),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("i64->val"),
                sexp(
                  al_sym("shl"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i16"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("base"), al_sym("off"))),
                      int64_t{0}
                    )
                  ),
                  int64_t{3}
                )
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_mut_bytes_u32_at",
      sexp(sexp(al_sym("v"), al_sym("val")), sexp(al_sym("off_v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("ow"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("off_v")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ow"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("base"), al_sym("i64")), sexp(al_sym("blen"), al_sym("i64"))),
          sexp(al_sym("call"), "rt_mut_bytes_resolve", al_sym("v")),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("off"), al_sym("i64"), sexp(al_sym("sar"), al_sym("ow"), int64_t{3}))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("off"), int64_t{0}),
                sexp(al_sym("<"), al_sym("blen"), int64_t{4}),
                sexp(al_sym("u>"), al_sym("off"), sexp(al_sym("-"), al_sym("blen"), int64_t{4}))
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_prim_oob"),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("i64->val"),
                sexp(
                  al_sym("shl"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i32"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("base"), al_sym("off"))),
                      int64_t{0}
                    )
                  ),
                  int64_t{3}
                )
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_mut_bytes_i64_at",
      sexp(sexp(al_sym("v"), al_sym("val")), sexp(al_sym("off_v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("ow"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("off_v")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ow"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("base"), al_sym("i64")), sexp(al_sym("blen"), al_sym("i64"))),
          sexp(al_sym("call"), "rt_mut_bytes_resolve", al_sym("v")),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("off"), al_sym("i64"), sexp(al_sym("sar"), al_sym("ow"), int64_t{3}))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("off"), int64_t{0}),
                sexp(al_sym("<"), al_sym("blen"), int64_t{8}),
                sexp(al_sym("u>"), al_sym("off"), sexp(al_sym("-"), al_sym("blen"), int64_t{8}))
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_prim_oob"),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("tailcall"),
              "rt_i64_to_val",
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("base"), al_sym("off"))),
                int64_t{0}
              )
            )
          )
        )
      )
    )
  );
}

/// Checked LE byte/u16/u32/i64 writers and bulk fill/copy on `mut-bytes` (zero heap allocation, nogc).
// local
[[nodiscard]] AlVal xa_air_rt_pal_mut_bytes_write() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_mut_bytes_set_u8",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("off_v"), al_sym("val")),
        sexp(al_sym("bv_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ow"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("off_v"))),
          sexp(al_sym("bw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("bv_v")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("or"), al_sym("ow"), al_sym("bw")), int64_t{7}),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("base"), al_sym("i64")), sexp(al_sym("blen"), al_sym("i64"))),
          sexp(al_sym("call"), "rt_mut_bytes_resolve", al_sym("v")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("off"), al_sym("i64"), sexp(al_sym("sar"), al_sym("ow"), int64_t{3})),
              sexp(al_sym("bv"), al_sym("i64"), sexp(al_sym("sar"), al_sym("bw"), int64_t{3}))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("off"), int64_t{0}),
                sexp(al_sym("<"), al_sym("blen"), int64_t{1}),
                sexp(al_sym("u>"), al_sym("off"), sexp(al_sym("-"), al_sym("blen"), int64_t{1})),
                sexp(al_sym("u>"), al_sym("bv"), int64_t{255})
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_prim_oob"),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("base"), al_sym("off"))),
              int64_t{0},
              sexp(al_sym("trunc"), al_sym("i8"), al_sym("bv"))
            ),
            sexp(al_sym("ret"), al_sym("v"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_mut_bytes_set_u16",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("off_v"), al_sym("val")),
        sexp(al_sym("wv_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ow"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("off_v"))),
          sexp(al_sym("ww"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("wv_v")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("or"), al_sym("ow"), al_sym("ww")), int64_t{7}),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("base"), al_sym("i64")), sexp(al_sym("blen"), al_sym("i64"))),
          sexp(al_sym("call"), "rt_mut_bytes_resolve", al_sym("v")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("off"), al_sym("i64"), sexp(al_sym("sar"), al_sym("ow"), int64_t{3})),
              sexp(al_sym("wv"), al_sym("i64"), sexp(al_sym("sar"), al_sym("ww"), int64_t{3}))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("off"), int64_t{0}),
                sexp(al_sym("<"), al_sym("blen"), int64_t{2}),
                sexp(al_sym("u>"), al_sym("off"), sexp(al_sym("-"), al_sym("blen"), int64_t{2})),
                sexp(al_sym("u>"), al_sym("wv"), int64_t{65535})
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_prim_oob"),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i16"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("base"), al_sym("off"))),
              int64_t{0},
              sexp(al_sym("trunc"), al_sym("i16"), al_sym("wv"))
            ),
            sexp(al_sym("ret"), al_sym("v"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_mut_bytes_set_u32",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("off_v"), al_sym("val")),
        sexp(al_sym("wv_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ow"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("off_v"))),
          sexp(al_sym("ww"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("wv_v")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("or"), al_sym("ow"), al_sym("ww")), int64_t{7}),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("base"), al_sym("i64")), sexp(al_sym("blen"), al_sym("i64"))),
          sexp(al_sym("call"), "rt_mut_bytes_resolve", al_sym("v")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("off"), al_sym("i64"), sexp(al_sym("sar"), al_sym("ow"), int64_t{3})),
              sexp(al_sym("wv"), al_sym("i64"), sexp(al_sym("sar"), al_sym("ww"), int64_t{3}))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("off"), int64_t{0}),
                sexp(al_sym("<"), al_sym("blen"), int64_t{4}),
                sexp(al_sym("u>"), al_sym("off"), sexp(al_sym("-"), al_sym("blen"), int64_t{4})),
                sexp(al_sym("u>"), al_sym("wv"), int64_t{4294967295LL})
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_prim_oob"),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i32"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("base"), al_sym("off"))),
              int64_t{0},
              sexp(al_sym("trunc"), al_sym("i32"), al_sym("wv"))
            ),
            sexp(al_sym("ret"), al_sym("v"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_mut_bytes_set_i64",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("off_v"), al_sym("val")),
        sexp(al_sym("wv_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("ow"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("off_v")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ow"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("base"), al_sym("i64")), sexp(al_sym("blen"), al_sym("i64"))),
          sexp(al_sym("call"), "rt_mut_bytes_resolve", al_sym("v")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("off"), al_sym("i64"), sexp(al_sym("sar"), al_sym("ow"), int64_t{3})),
              sexp(
                al_sym("raw"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_val_to_raw_i64", al_sym("wv_v"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("off"), int64_t{0}),
                sexp(al_sym("<"), al_sym("blen"), int64_t{8}),
                sexp(al_sym("u>"), al_sym("off"), sexp(al_sym("-"), al_sym("blen"), int64_t{8}))
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_prim_oob"),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("base"), al_sym("off"))),
              int64_t{0},
              al_sym("raw")
            ),
            sexp(al_sym("ret"), al_sym("v"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_mut_bytes_fill",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("off_v"), al_sym("val")),
        sexp(al_sym("cnt_v"), al_sym("val")),
        sexp(al_sym("bv_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ow"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("off_v"))),
          sexp(al_sym("cw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("cnt_v"))),
          sexp(al_sym("bw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("bv_v")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("or"), al_sym("ow"), sexp(al_sym("or"), al_sym("cw"), al_sym("bw"))),
              int64_t{7}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("base"), al_sym("i64")), sexp(al_sym("blen"), al_sym("i64"))),
          sexp(al_sym("call"), "rt_mut_bytes_resolve", al_sym("v")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("off"), al_sym("i64"), sexp(al_sym("sar"), al_sym("ow"), int64_t{3})),
              sexp(al_sym("cnt"), al_sym("i64"), sexp(al_sym("sar"), al_sym("cw"), int64_t{3})),
              sexp(al_sym("bv"), al_sym("i64"), sexp(al_sym("sar"), al_sym("bw"), int64_t{3}))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("off"), int64_t{0}),
                sexp(al_sym("<"), al_sym("cnt"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("off"), al_sym("blen")),
                sexp(al_sym("u>"), al_sym("cnt"), sexp(al_sym("-"), al_sym("blen"), al_sym("off"))),
                sexp(al_sym("u>"), al_sym("bv"), int64_t{255})
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_prim_oob"),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("cnt"), int64_t{0}),
              sexp(
                al_sym("memset"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("base"), al_sym("off"))),
                sexp(al_sym("trunc"), al_sym("i8"), al_sym("bv")),
                al_sym("cnt")
              )
            ),
            sexp(al_sym("ret"), al_sym("v"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_mut_bytes_src_resolve",
      sexp(sexp(al_sym("src"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64"), al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("sw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("src"))),
          sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("sw"), int64_t{7}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
          sexp(
            al_sym("ret"),
            sexp(al_sym("+"), sexp(al_sym("-"), al_sym("sw"), int64_t{2}), int64_t{16}),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("sw"), int64_t{2})),
              int64_t{8}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{5}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("sub"),
                al_sym("i64"),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("sw"), int64_t{5})),
                    int64_t{0}
                  ),
                  int64_t{248}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{248}),
              sexp(
                al_sym("ret"),
                sexp(al_sym("+"), sexp(al_sym("-"), al_sym("sw"), int64_t{5}), int64_t{16}),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("sw"), int64_t{5})),
                  int64_t{8}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{96}),
              sexp(al_sym("tailcall"), "rt_mut_bytes_resolve", al_sym("src"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{64}),
              sexp(al_sym("tailcall"), "rt_ext_bytes_resolve", al_sym("src"))
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_err_type"),
        sexp(al_sym("ret"), int64_t{0}, int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_mut_bytes_copy_from",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("doff_v"), al_sym("val")),
        sexp(al_sym("src"), al_sym("val")),
        sexp(al_sym("soff_v"), al_sym("val")),
        sexp(al_sym("cnt_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("dw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("doff_v"))),
          sexp(al_sym("sw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("soff_v"))),
          sexp(al_sym("cw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("cnt_v")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("or"), al_sym("dw"), sexp(al_sym("or"), al_sym("sw"), al_sym("cw"))),
              int64_t{7}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("dbase"), al_sym("i64")), sexp(al_sym("dlen"), al_sym("i64"))),
          sexp(al_sym("call"), "rt_mut_bytes_resolve", al_sym("v")),
          sexp(
            al_sym("let-mv"),
            sexp(sexp(al_sym("sbase"), al_sym("i64")), sexp(al_sym("slen"), al_sym("i64"))),
            sexp(al_sym("call"), "rt_mut_bytes_src_resolve", al_sym("src")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("doff"), al_sym("i64"), sexp(al_sym("sar"), al_sym("dw"), int64_t{3})),
                sexp(al_sym("soff"), al_sym("i64"), sexp(al_sym("sar"), al_sym("sw"), int64_t{3})),
                sexp(al_sym("cnt"), al_sym("i64"), sexp(al_sym("sar"), al_sym("cw"), int64_t{3}))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("<"), al_sym("doff"), int64_t{0}),
                  sexp(al_sym("<"), al_sym("soff"), int64_t{0}),
                  sexp(al_sym("<"), al_sym("cnt"), int64_t{0}),
                  sexp(al_sym("u>"), al_sym("doff"), al_sym("dlen")),
                  sexp(al_sym("u>"), al_sym("cnt"), sexp(al_sym("-"), al_sym("dlen"), al_sym("doff"))),
                  sexp(al_sym("u>"), al_sym("soff"), al_sym("slen")),
                  sexp(al_sym("u>"), al_sym("cnt"), sexp(al_sym("-"), al_sym("slen"), al_sym("soff")))
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_prim_oob"),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("cnt"), int64_t{0}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(al_sym("dp"), al_sym("i64"), sexp(al_sym("+"), al_sym("dbase"), al_sym("doff"))),
                    sexp(al_sym("sp"), al_sym("i64"), sexp(al_sym("+"), al_sym("sbase"), al_sym("soff")))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("dp"), al_sym("sp")),
                    sexp(al_sym("ret"), al_sym("v"))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("u>"), al_sym("dp"), al_sym("sp")),
                      sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("dp"), al_sym("sp")), al_sym("cnt"))
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(sexp(al_sym("rem"), al_sym("i64"), al_sym("cnt"))),
                      sexp(
                        al_sym("while"),
                        sexp(al_sym(">="), al_sym("rem"), int64_t{8}),
                        sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("rem"), int64_t{8})),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("dp"), al_sym("rem"))),
                          int64_t{0},
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sp"), al_sym("rem"))),
                            int64_t{0}
                          )
                        )
                      ),
                      sexp(
                        al_sym("while"),
                        sexp(al_sym(">"), al_sym("rem"), int64_t{0}),
                        sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("rem"), int64_t{1})),
                        sexp(
                          al_sym("store"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("dp"), al_sym("rem"))),
                          int64_t{0},
                          sexp(
                            al_sym("load"),
                            al_sym("i8"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sp"), al_sym("rem"))),
                            int64_t{0}
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("memcpy"),
                      sexp(al_sym("i64->ptr"), al_sym("dp")),
                      sexp(al_sym("i64->ptr"), al_sym("sp")),
                      al_sym("cnt")
                    )
                  )
                )
              ),
              sexp(al_sym("ret"), al_sym("v"))
            )
          )
        )
      )
    )
  );
}

/// Pure-OSS C-FFI attached-thread RSS/VMA page trimming (`MADV_DONTNEED` / `MADV_FREE`) routines.
// local
[[nodiscard]] AlVal xa_air_rt_pal_lib_trim_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_pal_madvise_dontneed_inward",
      sexp(sexp(al_sym("lo"), al_sym("i64")), sexp(al_sym("hi"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("static"), sexp(al_sym("ret"), int64_t{0})),
        sexp(al_sym("win64"), sexp(al_sym("ret"), int64_t{0})),
        sexp(al_sym("wasm32"), sexp(al_sym("ret"), int64_t{0})),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("a"),
                al_sym("i64"),
                sexp(al_sym("and"), sexp(al_sym("+"), al_sym("lo"), int64_t{65535}), int64_t{-65536})
              ),
              sexp(al_sym("b"), al_sym("i64"), sexp(al_sym("and"), al_sym("hi"), int64_t{-65536}))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("u<"), al_sym("a"), al_sym("lo")),
                sexp(al_sym("u<="), al_sym("b"), al_sym("a"))
              ),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("n"), al_sym("i64"), sexp(al_sym("-"), al_sym("b"), al_sym("a")))),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("trunc"),
                    al_sym("i32"),
                    sexp(
                      al_sym("call-ext-raw"),
                      "madvise",
                      int64_t{0},
                      al_sym("a"),
                      al_sym("n"),
                      int64_t{5}
                    )
                  ),
                  int64_t{0}
                ),
                sexp(al_sym("ret"), al_sym("n")),
                sexp(al_sym("ret"), int64_t{0})
              )
            )
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("a"),
                al_sym("i64"),
                sexp(al_sym("and"), sexp(al_sym("+"), al_sym("lo"), int64_t{65535}), int64_t{-65536})
              ),
              sexp(al_sym("b"), al_sym("i64"), sexp(al_sym("and"), al_sym("hi"), int64_t{-65536}))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("u<"), al_sym("a"), al_sym("lo")),
                sexp(al_sym("u<="), al_sym("b"), al_sym("a"))
              ),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("n"), al_sym("i64"), sexp(al_sym("-"), al_sym("b"), al_sym("a")))),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("sys"), al_sym("madvise"), al_sym("a"), al_sym("n"), int64_t{4}),
                  int64_t{0}
                ),
                sexp(al_sym("ret"), al_sym("n")),
                sexp(al_sym("ret"), int64_t{0})
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_trim_tc_unused",
      sexp(
        sexp(al_sym("tc"), al_sym("i64")),
        sexp(al_sym("hp"), al_sym("i64")),
        sexp(al_sym("keep_floor"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("tc"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("tot"), al_sym("i64"), int64_t{0}),
          sexp(
            al_sym("as0"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{64})),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("ae"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{72})),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("os"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{40})),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("oe"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{48})),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("ob"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{56})),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("ns"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{16})),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("ne"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{24})),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("as"), al_sym("i64"), sexp(al_sym("and"), al_sym("as0"), int64_t{-2}))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("as"), int64_t{0}),
              sexp(al_sym("u>"), al_sym("ae"), al_sym("as"))
            ),
            sexp(
              al_sym("set!"),
              al_sym("tot"),
              sexp(
                al_sym("+"),
                al_sym("tot"),
                sexp(al_sym("call"), "rt_pal_madvise_dontneed_inward", al_sym("as"), al_sym("ae"))
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("os"), int64_t{0}),
            sexp(al_sym("u>="), al_sym("ob"), al_sym("os")),
            sexp(al_sym("u<="), al_sym("ob"), al_sym("oe"))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("ofl"),
                al_sym("i64"),
                sexp(al_sym("+"), al_sym("os"), al_sym("keep_floor"))
              ),
              sexp(
                al_sym("olo"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("u>="), al_sym("ofl"), al_sym("os")),
                    sexp(al_sym("u>"), al_sym("ofl"), al_sym("ob"))
                  ),
                  al_sym("ofl"),
                  al_sym("ob")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>"), al_sym("oe"), al_sym("olo")),
              sexp(
                al_sym("set!"),
                al_sym("tot"),
                sexp(
                  al_sym("+"),
                  al_sym("tot"),
                  sexp(al_sym("call"), "rt_pal_madvise_dontneed_inward", al_sym("olo"), al_sym("oe"))
                )
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
            sexp(al_sym("u>="), al_sym("hp"), al_sym("ns")),
            sexp(al_sym("u<="), al_sym("hp"), al_sym("ne"))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("nfl"),
                al_sym("i64"),
                sexp(al_sym("+"), al_sym("ns"), al_sym("keep_floor"))
              ),
              sexp(
                al_sym("nlo"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("u>="), al_sym("nfl"), al_sym("ns")),
                    sexp(al_sym("u>"), al_sym("nfl"), al_sym("hp"))
                  ),
                  al_sym("nfl"),
                  al_sym("hp")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>"), al_sym("ne"), al_sym("nlo")),
              sexp(
                al_sym("set!"),
                al_sym("tot"),
                sexp(
                  al_sym("+"),
                  al_sym("tot"),
                  sexp(al_sym("call"), "rt_pal_madvise_dontneed_inward", al_sym("nlo"), al_sym("ne"))
                )
              )
            )
          )
        ),
        sexp(al_sym("ret"), al_sym("tot"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_exit_maybe_trim",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("static"), sexp(al_sym("ret"))),
        sexp(al_sym("win64"), sexp(al_sym("ret"))),
        sexp(al_sym("wasm32"), sexp(al_sym("ret"))),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
              sexp(al_sym("hp"), al_sym("i64"), sexp(al_sym("hp-get"))),
              sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
              sexp(al_sym("ne"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end"))),
              sexp(al_sym("os"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-start"))),
              sexp(al_sym("oe"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-end"))),
              sexp(al_sym("ob"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-bump"))),
              sexp(
                al_sym("as"),
                al_sym("i64"),
                sexp(al_sym("and"), sexp(al_sym("tc-load"), al_sym("old-alt-start")), int64_t{-2})
              ),
              sexp(al_sym("ae"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-alt-end"))),
              sexp(
                al_sym("u_nur"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
                    sexp(al_sym("u>="), al_sym("hp"), al_sym("ns")),
                    sexp(al_sym("u<="), al_sym("hp"), al_sym("ne"))
                  ),
                  sexp(al_sym("-"), al_sym("hp"), al_sym("ns")),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("u_old"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("os"), int64_t{0}),
                    sexp(al_sym("u>="), al_sym("ob"), al_sym("os")),
                    sexp(al_sym("u<="), al_sym("ob"), al_sym("oe"))
                  ),
                  sexp(al_sym("-"), al_sym("ob"), al_sym("os")),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("f_nur"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
                    sexp(al_sym("u>="), al_sym("hp"), al_sym("ns")),
                    sexp(al_sym("u<="), al_sym("hp"), al_sym("ne"))
                  ),
                  sexp(al_sym("-"), al_sym("ne"), al_sym("hp")),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("f_old"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("os"), int64_t{0}),
                    sexp(al_sym("u>="), al_sym("ob"), al_sym("os")),
                    sexp(al_sym("u<="), al_sym("ob"), al_sym("oe"))
                  ),
                  sexp(al_sym("-"), al_sym("oe"), al_sym("ob")),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("f_alt"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("as"), int64_t{0}),
                    sexp(al_sym("u>"), al_sym("ae"), al_sym("as"))
                  ),
                  sexp(al_sym("-"), al_sym("ae"), al_sym("as")),
                  int64_t{0}
                )
              ),
              sexp(al_sym("live0"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("gc-bytes-live"))),
              sexp(
                al_sym("thr0"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>"), al_sym("live0"), int64_t{4611686018427387903LL}),
                  int64_t{4611686018427387903LL},
                  sexp(al_sym("shl"), al_sym("live0"), int64_t{1})
                )
              ),
              sexp(
                al_sym("thr"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>"), al_sym("thr0"), int64_t{8388608}),
                  al_sym("thr0"),
                  int64_t{8388608}
                )
              ),
              sexp(
                al_sym("delta_old"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>"), al_sym("u_old"), al_sym("live0")),
                  sexp(al_sym("-"), al_sym("u_old"), al_sym("live0")),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("delta_tot"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("u>"),
                    al_sym("u_nur"),
                    sexp(al_sym("-"), int64_t{9223372036854775807LL}, al_sym("delta_old"))
                  ),
                  int64_t{9223372036854775807LL},
                  sexp(al_sym("+"), al_sym("u_nur"), al_sym("delta_old"))
                )
              ),
              sexp(
                al_sym("need_gc"),
                al_sym("b1"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
                  sexp(al_sym("u>"), al_sym("delta_tot"), al_sym("thr"))
                )
              ),
              sexp(
                al_sym("ep"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("tc-load"), al_sym("gc-minor-cnt")),
                    sexp(al_sym("tc-load"), al_sym("gc-major-cnt"))
                  ),
                  int64_t{1}
                )
              ),
              sexp(
                al_sym("need_trim"),
                al_sym("b1"),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("!="),
                    al_sym("ep"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{70136})),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("u>"), al_sym("f_nur"), int64_t{8388608}),
                    sexp(al_sym("u>"), al_sym("f_old"), int64_t{8388608}),
                    sexp(al_sym("u>"), al_sym("f_alt"), int64_t{8388608})
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("not"), al_sym("need_gc")),
                sexp(al_sym("not"), al_sym("need_trim"))
              ),
              sexp(al_sym("ret"))
            ),
            sexp(
              al_sym("if"),
              al_sym("need_gc"),
              sexp(
                al_sym("progn"),
                sexp(al_sym("tc-store"), al_sym("is-major"), int64_t{1}),
                sexp(al_sym("call-void"), "rt_gc_run")
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("_n"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_lib_trim_tc_unused",
                    al_sym("tc"),
                    sexp(al_sym("hp-get")),
                    int64_t{2097152}
                  )
                ),
                sexp(
                  al_sym("ep2"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("tc-load"), al_sym("gc-minor-cnt")),
                      sexp(al_sym("tc-load"), al_sym("gc-major-cnt"))
                    ),
                    int64_t{1}
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{70136})),
                int64_t{0},
                al_sym("ep2")
              ),
              sexp(al_sym("ret"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_lib_thread_trim",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("static"), sexp(al_sym("ret"), int64_t{0})),
        sexp(al_sym("win64"), sexp(al_sym("ret"), int64_t{0})),
        sexp(al_sym("wasm32"), sexp(al_sym("ret"), int64_t{0})),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_init_state")),
                int64_t{0}
              ),
              int64_t{1}
            ),
            sexp(al_sym("ret"), int64_t{-1})
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("key"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_tc_key")),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("tc"),
                al_sym("i64"),
                sexp(al_sym("call-ext-raw"), "pthread_getspecific", int64_t{0}, al_sym("key"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("tc"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{70040})),
                    int64_t{0}
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{70072})),
                    int64_t{0}
                  ),
                  int64_t{0}
                )
              ),
              sexp(al_sym("ret"), int64_t{-1})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("hp"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{70016})),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("call"),
                  "rt_lib_trim_tc_unused",
                  al_sym("tc"),
                  al_sym("hp"),
                  int64_t{1048576}
                )
              )
            )
          )
        )
      )
    )
  );
}

/// Return the complete list of Alien-S v2 PAL, FFI, and --lib lifecycle runtime routines.
[[nodiscard]] AlVal xa_air_rt_pal_routines() {
  return xa_air_rt_pal_concat(
    al_list(
      xa_air_rt_pal_vdso_resolver(),
      xa_air_rt_pal_vdso_clock(),
      xa_air_rt_pal_core_routines(),
      xa_air_rt_pal_fs_routines(),
      xa_air_rt_pal_sync_net_routines(),
      xa_air_rt_pal_compat_routines(),
      xa_air_rt_pal_ffi_routines(),
      xa_air_rt_pal_ffi_scan_routines(),
      xa_air_rt_pal_mut_bytes_core(),
      xa_air_rt_pal_mut_bytes_write(),
      xa_air_rt_pal_lib_trim_routines(),
      xa_air_rt_pal_lib_routines()
    )
  );
}

