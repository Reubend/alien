// [Alien pure view (cpp) | 162 fns, 0 structs | 0 effectful]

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
template <typename K, typename C> inline AlVal al_assoc(const K&, const C&) { return nullptr; }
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

[[nodiscard]] AlVal xa_mac_pt_compound(auto hn, auto args, auto vexpr, auto allow_adt, auto kstk, auto stbl, auto gid);
[[nodiscard]] AlVal xa_mac_pt_compound_sym(auto hn, auto args, auto vs, auto allow_adt, auto kstk, auto stbl, auto gid);
[[nodiscard]] AlVal xa_mac_pt_cont(auto val, auto allow_adt, auto kstk, auto stbl, auto gid);
[[nodiscard]] AlVal xa_mac_mfld_hint(auto rawt, auto tname, auto tps, auto vs, auto stbl);
[[nodiscard]] AlVal xa_mac_ty_opaque_p(auto stk, auto stbl);
[[nodiscard]] AlVal xa_mac_ty_subst_eval(auto rt, auto tps, auto targs, auto kstk);
[[nodiscard]] AlVal xa_mac_ty_subst_cont(auto val, auto tps, auto targs, auto kstk);
[[nodiscard]] AlVal xa_mac_pb_compound(auto hn, auto args, auto ve, auto rem, auto allow_adt, auto bnds, auto stbl, auto gid);
[[nodiscard]] AlVal xa_mac_pb_compound_sym(auto hn, auto args, auto vs, auto rem, auto allow_adt, auto bnds, auto stbl, auto gid);
[[nodiscard]] AlVal xa_mac_pat_plug_ctx(auto val, auto ctx);
[[nodiscard]] AlVal xa_mac_pat_find_or_cont(auto val, auto ctx, auto stk);
[[nodiscard]] AlVal xa_mac_proper_list_p(auto xs);
[[nodiscard]] AlVal xa_mac_fn_tparam_p(auto s, auto stbl);
[[nodiscard]] AlVal xa_mac_mat_targ_for(auto s, auto rt, auto tps, auto targs);
[[nodiscard]] AlVal xa_mac_mat_subst_cont(auto val, auto tps, auto targs, auto kstk);
[[nodiscard]] AlVal xa_mac_adt_ung_subs_rows(auto subs, auto acc);
[[nodiscard]] AlVal xa_mac_adt_collect_subs(auto vcls, auto vname, auto acc);
[[nodiscard]] AlVal xa_mac_adt_fields_eval(auto fargs, auto vsym, auto idx, auto stbl, auto gid, auto tests);
[[nodiscard]] AlVal xa_mac_adt_sub_or_vals(auto rfpats, auto vsym, auto succ_vals, auto stbl, auto gid, auto acc);
[[nodiscard]] AlVal xa_mac_count_nodes_lim(auto stk, auto cnt, auto maxcnt);
[[nodiscard]] AlVal xa_mac_sbx_chk(auto expr, auto stbl);
[[nodiscard]] AlVal xa_mac_subst_sym_cont(auto val, auto target, auto rep, auto kstk);
[[nodiscard]] AlVal xa_mac_expand_match_base(auto scrut, auto clauses, auto stbl0, auto gid0);
[[nodiscard]] AlVal xa_mac_rw_clauses_mode(auto cls, auto pat_p, auto kstk, auto stbl, auto gid);

/// Wraps multiple forms in `progn`, returning `nil` or the single form directly when no wrapper is needed.
[[nodiscard]] AlVal xa_mac_mk_progn(auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_is_null(al_tail(xs))) {
    return al_head(xs);
  } else {
    return al_cons(al_sym("progn"), xs);
  }
}

/// Right-folds a reversed list of test expressions into nested binary `(and ...)` forms.
[[nodiscard]] AlVal xa_mac_mk_and_loop(auto rxs, auto acc) {
  if (al_is_null(rxs)) {
    return acc;
  } else {
    return xa_mac_mk_and_loop(al_tail(rxs), al_list(al_sym("and"), al_head(rxs), acc));
  }
}

/// Conjoins pattern test expressions into nested `and` forms (`t` when empty).
[[nodiscard]] AlVal xa_mac_mk_and(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_null(al_tail(xs))) {
    return al_head(xs);
  } else {
    const auto rxs = al_reverse(xs);
    return xa_mac_mk_and_loop(al_tail(rxs), al_head(rxs));
  }
}

/// Checks whether any disjunct is constant `t` so `xa-mac-mk-or` can collapse the whole disjunction to `t`.
[[nodiscard]] AlVal xa_mac_has_true_p(auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_eq(al_head(xs), true)) {
    return true;
  } else {
    return xa_mac_has_true_p(al_tail(xs));
  }
}

/// Right-folds a reversed list of test expressions into nested binary `(or ...)` forms.
[[nodiscard]] AlVal xa_mac_mk_or_loop(auto rxs, auto acc) {
  if (al_is_null(rxs)) {
    return acc;
  } else {
    return xa_mac_mk_or_loop(al_tail(rxs), al_list(al_sym("or"), al_head(rxs), acc));
  }
}

/// Disjoins pattern test expressions into nested `or` forms, collapsing to `t` if any branch is trivially true.
[[nodiscard]] AlVal xa_mac_mk_or(auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_truthy(xa_mac_has_true_p(xs))) {
    return true;
  } else if (al_is_null(al_tail(xs))) {
    return al_head(xs);
  } else {
    const auto rxs = al_reverse(xs);
    return xa_mac_mk_or_loop(al_tail(rxs), al_head(rxs));
  }
}

/// Right-folds reversed `(list ...)` pattern elements into nested `(cons ... nil)` patterns.
[[nodiscard]] AlVal xa_mac_desugar_list_loop(auto rpats, auto acc) {
  if (al_is_null(rpats)) {
    return acc;
  } else {
    return xa_mac_desugar_list_loop(al_tail(rpats), al_list(al_sym("cons"), al_head(rpats), acc));
  }
}

/// Lowers a `(list p1 ... pn)` match pattern into nested `cons` patterns.
[[nodiscard]] AlVal xa_mac_desugar_list(auto pats) {
  return xa_mac_desugar_list_loop(al_reverse(pats), nullptr);
}

/// Tests whether a pattern atom is a binding variable (excluding wildcard `_` and literals `nil`, `t`); `else`
/// binds like any name, only a bare top-level `else` clause head is a catch-all (`xa-mac-norm-top-else`).
[[nodiscard]] AlVal xa_mac_pat_is_var_p(auto pat) {
  if (al_is_null(al_is_sym(pat))) {
    return nullptr;
  } else {
    const auto nm = al_string_downcase(al_str(pat));
    return ((!(al_equal(nm, "_"))) && (!(al_equal(nm, "nil"))) && (!(al_equal(nm, "t"))));
  }
}

/// Explicit-stack walk testing whether a pattern contains any binding variables outside quoted literals.
[[nodiscard]] AlVal xa_mac_pat_has_vars_loop(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto p = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_truthy(xa_mac_pat_is_var_p(p))) {
      return true;
    } else if (al_is_null(al_is_pair(p))) {
      return xa_mac_pat_has_vars_loop(rem);
    } else {
      const auto hd = al_head(p);
      if (al_is_sym(hd) &&
        (al_equal(al_string_downcase(al_str(hd)), "quote") || al_equal(al_str(hd), "__xa_vec_lit"))) {
        return xa_mac_pat_has_vars_loop(rem);
      } else {
        return xa_mac_pat_has_vars_loop(xa_rev_prepend(al_tail(p), rem));
      }
    }
  }
}

/// Predicate reporting whether a match pattern binds at least one variable.
[[nodiscard]] AlVal xa_mac_pat_has_vars_p(auto pat) {
  return xa_mac_pat_has_vars_loop(al_list(pat));
}

/// The user-form preflight reserves __xa_ binders before match expansion.
/// Generated tests and projections can therefore call __xa_b_ aliases directly.
/// Pairs each vector, struct, or ADT subpattern with its `__xa_b_vec-ref` projection expression.
[[nodiscard]] AlVal xa_mac_pt_vec_items(auto args, auto vs, auto idx, auto acc) {
  if (al_is_null(args)) {
    return al_reverse(acc);
  } else {
    return xa_mac_pt_vec_items(
      al_tail(args),
      vs,
      (idx + int64_t{1}),
      al_cons(al_cons(al_head(args), al_list(al_sym("__xa_b_vec-ref"), vs, idx)), acc)
    );
  }
}

/// Pairs every alternative of an `or`-pattern with the same scrutinee symbol for test compilation.
[[nodiscard]] AlVal xa_mac_pt_or_items(auto args, auto vs, auto acc) {
  if (al_is_null(args)) {
    return al_reverse(acc);
  } else {
    return xa_mac_pt_or_items(al_tail(args), vs, al_cons(al_cons(al_head(args), vs), acc));
  }
}

/// Emits the tightest equality test (`__xa_b_null`, `__xa_b_eq` for symbols/fixnums, else `__xa_b_equal`)
/// for a quote pattern.
[[nodiscard]] AlVal xa_mac_pt_quote(auto pat, auto qv, auto vexpr) {
  if (al_is_null(qv)) {
    return al_list(al_sym("__xa_b_null"), vexpr);
  } else if (al_is_sym(qv) || (al_is_int(qv) && al_truthy(xa_fixnum_fits(qv)))) {
    return al_list(al_sym("__xa_b_eq"), vexpr, pat);
  } else {
    return al_list(al_sym("__xa_b_equal"), vexpr, pat);
  }
}

/// Explicit-stack continuation compiler lowering a `match` pattern to a boolean predicate over a scrutinee.
[[nodiscard]] AlVal xa_mac_pt_eval(auto pat, auto vexpr, auto allow_adt, auto kstk, auto stbl, auto gid) {
  if (al_is_null(pat)) {
    return xa_mac_pt_cont(al_list(al_sym("__xa_b_null"), vexpr), allow_adt, kstk, stbl, gid);
  } else if (al_eq(pat, true)) {
    return xa_mac_pt_cont(
      al_list(al_sym("__xa_b_eq"), vexpr, al_list(al_sym("quote"), true)),
      allow_adt,
      kstk,
      stbl,
      gid
    );
  } else if (al_is_int(pat)) {
    if (al_truthy(xa_fixnum_fits(pat))) {
      return xa_mac_pt_cont(al_list(al_sym("__xa_b_eq"), vexpr, pat), allow_adt, kstk, stbl, gid);
    } else {
      return xa_mac_pt_cont(al_list(al_sym("__xa_b_equal"), vexpr, pat), allow_adt, kstk, stbl, gid);
    }
  } else if (al_is_str(pat)) {
    return xa_mac_pt_cont(al_list(al_sym("__xa_b_equal"), vexpr, pat), allow_adt, kstk, stbl, gid);
  } else if (al_is_sym(pat)) {
    const auto nm = al_string_downcase(al_str(pat));
    if (al_equal(nm, "nil")) {
      return xa_mac_pt_cont(al_list(al_sym("__xa_b_null"), vexpr), allow_adt, kstk, stbl, gid);
    } else if (al_equal(nm, "t")) {
      return xa_mac_pt_cont(
        al_list(al_sym("__xa_b_eq"), vexpr, al_list(al_sym("quote"), true)),
        allow_adt,
        kstk,
        stbl,
        gid
      );
    } else {
      const auto vhit = al_if(al_truthy(allow_adt), [&]() { return xa_avl_get(al_cat("__data_var:", nm), stbl); }, [&]() { return nullptr; });
      if (al_is_null(vhit)) {
        return xa_mac_pt_cont(true, allow_adt, kstk, stbl, gid);
      } else {
        const auto vrec = al_tail(vhit);
        const auto nf = xa_list_len(al_nth(int64_t{3}, vrec));
        if (!(al_equal(nf, int64_t{0}))) {
          throw std::runtime_error(al_str(al_cat("Match error: variant ", al_cat(nm, al_cat(" expects ", al_cat(al_str(nf), " fields, got 0"))))));
        } else {
          const auto tagk = al_nth(int64_t{2}, vrec);
          if (al_is_sym(vexpr)) {
            return xa_mac_pt_cont(
              al_list(
                al_sym("and"),
                al_list(al_sym("__xa_b_vecp"), vexpr),
                al_list(
                  al_sym("and"),
                  al_list(al_sym("__xa_b_fx="), al_list(al_sym("__xa_b_vec-len"), vexpr), int64_t{1}),
                  al_list(al_sym("__xa_b_eq"), al_list(al_sym("__xa_b_vec-ref"), vexpr, int64_t{0}), tagk)
                )
              ),
              allow_adt,
              kstk,
              stbl,
              gid
            );
          } else {
            const auto gp = xa_mac_gensym(gid);
            const auto vs = al_head(gp);
            const auto gid1 = al_tail(gp);
            const auto hdr = al_list(
              al_sym("and"),
              al_list(al_sym("__xa_b_vecp"), vs),
              al_list(
                al_sym("and"),
                al_list(al_sym("__xa_b_fx="), al_list(al_sym("__xa_b_vec-len"), vs), int64_t{1}),
                al_list(al_sym("__xa_b_eq"), al_list(al_sym("__xa_b_vec-ref"), vs, int64_t{0}), tagk)
              )
            );
            return xa_mac_pt_cont(
              hdr,
              allow_adt,
              al_cons(al_list(int64_t{2}, vs, vexpr), kstk),
              stbl,
              gid1
            );
          }
        }
      }
    }
  } else if (al_is_null(al_is_pair(pat))) {
    return xa_mac_pt_cont(al_list(al_sym("__xa_b_equal"), vexpr, pat), allow_adt, kstk, stbl, gid);
  } else {
    const auto hd = al_head(pat);
    const auto args = al_tail(pat);
    if (al_is_null(al_is_sym(hd))) {
      throw std::runtime_error(al_str("match: invalid pattern"));
    } else {
      const auto hn = al_string_downcase(al_str(hd));
      if (al_equal(hn, "quote")) {
        if (al_is_pair(args) && al_is_null(al_tail(args))) {
          return xa_mac_pt_cont(xa_mac_pt_quote(pat, al_head(args), vexpr), allow_adt, kstk, stbl, gid);
        } else {
          throw std::runtime_error(al_str("Match error: quote pattern expects 1 argument"));
        }
      } else if (al_equal(hn, "__xa_vec_lit")) {
        return xa_mac_pt_cont(al_list(al_sym("__xa_b_equal"), vexpr, pat), allow_adt, kstk, stbl, gid);
      } else if (al_equal(hn, "list")) {
        return xa_mac_pt_eval(xa_mac_desugar_list(args), vexpr, allow_adt, kstk, stbl, gid);
      } else {
        return xa_mac_pt_compound(hn, args, vexpr, allow_adt, kstk, stbl, gid);
      }
    }
  }
}

/// Hoists a non-symbol scrutinee into a fresh gensym before compiling compound pattern tests so it evaluates once.
[[nodiscard]] AlVal xa_mac_pt_compound(auto hn, auto args, auto vexpr, auto allow_adt, auto kstk, auto stbl, auto gid) {
  if (al_is_sym(vexpr)) {
    return xa_mac_pt_compound_sym(hn, args, vexpr, allow_adt, kstk, stbl, gid);
  } else {
    const auto gp = xa_mac_gensym(gid);
    const auto vs = al_head(gp);
    const auto gid1 = al_tail(gp);
    return xa_mac_pt_compound_sym(
      hn,
      args,
      vs,
      allow_adt,
      al_cons(al_list(int64_t{2}, vs, vexpr), kstk),
      stbl,
      gid1
    );
  }
}

/// Compiles structural predicates for `cons`, `vec`, `or`, struct, and ADT variant patterns with arity checking.
[[nodiscard]] AlVal xa_mac_pt_compound_sym(auto hn, auto args, auto vs, auto allow_adt, auto kstk, auto stbl, auto gid) {
  if (al_equal(hn, "cons")) {
    if (!(al_equal(xa_list_len(args), int64_t{2}))) {
      throw std::runtime_error(al_str("match: cons pattern expects 2 args"));
    } else {
      const auto p1 = al_head(args);
      const auto p2 = al_nth(int64_t{1}, args);
      const auto fr = al_list(
        int64_t{0},
        al_list(al_list(al_sym("__xa_b_pairp"), vs)),
        al_list(al_cons(p2, al_list(al_sym("__xa_b_cdr"), vs)))
      );
      return xa_mac_pt_eval(
        p1,
        al_list(al_sym("__xa_b_car"), vs),
        allow_adt,
        al_cons(fr, kstk),
        stbl,
        gid
      );
    }
  } else if (al_equal(hn, "vec")) {
    const auto k = xa_list_len(args);
    const auto hdr = al_list(
      al_sym("and"),
      al_list(al_sym("__xa_b_vecp"), vs),
      al_list(al_sym("__xa_b_fx="), al_list(al_sym("__xa_b_vec-len"), vs), k)
    );
    if (al_is_null(args)) {
      return xa_mac_pt_cont(hdr, allow_adt, kstk, stbl, gid);
    } else {
      const auto items = xa_mac_pt_vec_items(args, vs, int64_t{0}, nullptr);
      const auto fr = al_list(int64_t{0}, al_list(hdr), al_tail(items));
      return xa_mac_pt_eval(
        al_head(al_head(items)),
        al_tail(al_head(items)),
        allow_adt,
        al_cons(fr, kstk),
        stbl,
        gid
      );
    }
  } else if (al_equal(hn, "or")) {
    if (al_is_null(args)) {
      return xa_mac_pt_cont(nullptr, allow_adt, kstk, stbl, gid);
    } else {
      const auto items = xa_mac_pt_or_items(args, vs, nullptr);
      const auto fr = al_list(int64_t{1}, nullptr, al_tail(items));
      return xa_mac_pt_eval(
        al_head(al_head(items)),
        al_tail(al_head(items)),
        allow_adt,
        al_cons(fr, kstk),
        stbl,
        gid
      );
    }
  } else {
    const auto shit = xa_avl_get(al_string_downcase(hn), stbl);
    if (al_is_null(shit)) {
      const auto vhit = xa_avl_get(al_cat("__data_var:", al_string_downcase(hn)), stbl);
      if (al_is_null(vhit)) {
        throw std::runtime_error(al_str(al_cat("match: unknown pattern head: ", hn)));
      } else {
        const auto vrec = al_tail(vhit);
        const auto tagk = al_nth(int64_t{2}, vrec);
        const auto nf = xa_list_len(al_nth(int64_t{3}, vrec));
        if (!(al_equal(xa_list_len(args), nf))) {
          throw std::runtime_error(al_str(al_cat("Match error: variant ", al_cat(al_string_downcase(hn), al_cat(" expects ", al_cat(al_str(nf), al_cat(" fields, got ", al_str(xa_list_len(args)))))))));
        } else {
          const auto hdr = al_list(
            al_sym("and"),
            al_list(al_sym("__xa_plain_vec_p"), vs),
            al_list(
              al_sym("and"),
              al_list(al_sym("__xa_b_fx="), al_list(al_sym("__xa_b_vec-len"), vs), (nf + int64_t{1})),
              al_list(al_sym("__xa_b_eq"), al_list(al_sym("__xa_b_vec-ref"), vs, int64_t{0}), tagk)
            )
          );
          if (al_is_null(args)) {
            return xa_mac_pt_cont(hdr, allow_adt, kstk, stbl, gid);
          } else {
            const auto items = xa_mac_pt_vec_items(args, vs, int64_t{1}, nullptr);
            const auto fr = al_list(int64_t{0}, al_list(hdr), al_tail(items));
            return xa_mac_pt_eval(
              al_head(al_head(items)),
              al_tail(al_head(items)),
              allow_adt,
              al_cons(fr, kstk),
              stbl,
              gid
            );
          }
        }
      }
    } else {
      const auto tag = al_head(al_tail(shit));
      const auto nf = al_tail(al_tail(shit));
      const auto rhit = xa_avl_get(al_cat("__struct_raw:", al_string_downcase(hn)), stbl);
      const auto rk = al_if(al_is_null(rhit), [&]() { return nullptr; }, [&]() { return al_tail(rhit); });
      if (!(al_equal(xa_list_len(args), nf))) {
        throw std::runtime_error(al_str(al_cat("match: wrong arity for struct ", hn)));
      } else {
        const auto hdr = [&]() -> AlVal {
          if (al_eq(rk, al_sym("f64"))) {
            return al_list(al_sym("__xa_raw_f64_struct_p"), vs, nf, al_list(al_sym("quote"), tag));
          } else if (al_eq(rk, al_sym("i64"))) {
            return al_list(al_sym("__xa_raw_i64_struct_p"), vs, nf, al_list(al_sym("quote"), tag));
          } else {
            return al_list(
              al_sym("and"),
              al_list(al_sym("__xa_plain_vec_p"), vs),
              al_list(
                al_sym("and"),
                al_list(al_sym("__xa_b_fx="), al_list(al_sym("__xa_b_vec-len"), vs), (nf + int64_t{1})),
                al_list(
                  al_sym("__xa_b_eq"),
                  al_list(al_sym("__xa_b_vec-ref"), vs, int64_t{0}),
                  al_list(al_sym("quote"), tag)
                )
              )
            );
          }
        }();
        if (al_is_null(args)) {
          return xa_mac_pt_cont(hdr, allow_adt, kstk, stbl, gid);
        } else {
          const auto items = xa_mac_pt_vec_items(args, vs, int64_t{1}, nullptr);
          const auto fr = al_list(int64_t{0}, al_list(hdr), al_tail(items));
          return xa_mac_pt_eval(
            al_head(al_head(items)),
            al_tail(al_head(items)),
            allow_adt,
            al_cons(fr, kstk),
            stbl,
            gid
          );
        }
      }
    }
  }
}

/// Continuation handler for `xa-mac-pt-eval` combining tests with `and`, `or`, or hoisted scrutinee `let` bindings.
[[nodiscard]] AlVal xa_mac_pt_cont(auto val, auto allow_adt, auto kstk, auto stbl, auto gid) {
  if (al_is_null(kstk)) {
    return al_cons(val, gid);
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    const auto kind = al_head(fr);
    if (al_equal(kind, int64_t{0})) {
      const auto done = al_nth(int64_t{1}, fr);
      const auto todo = al_nth(int64_t{2}, fr);
      const auto ndone = al_if(al_eq(val, true), [&]() { return done; }, [&]() { return al_cons(val, done); });
      if (al_is_null(todo)) {
        return xa_mac_pt_cont(xa_mac_mk_and(al_reverse(ndone)), allow_adt, rem, stbl, gid);
      } else {
        const auto nxt = al_head(todo);
        return xa_mac_pt_eval(
          al_head(nxt),
          al_tail(nxt),
          allow_adt,
          al_cons(al_list(int64_t{0}, ndone, al_tail(todo)), rem),
          stbl,
          gid
        );
      }
    } else if (al_equal(kind, int64_t{1})) {
      const auto done = al_nth(int64_t{1}, fr);
      const auto todo = al_nth(int64_t{2}, fr);
      const auto ndone = al_cons(val, done);
      if (al_is_null(todo)) {
        return xa_mac_pt_cont(xa_mac_mk_or(al_reverse(ndone)), allow_adt, rem, stbl, gid);
      } else {
        const auto nxt = al_head(todo);
        return xa_mac_pt_eval(
          al_head(nxt),
          al_tail(nxt),
          allow_adt,
          al_cons(al_list(int64_t{1}, ndone, al_tail(todo)), rem),
          stbl,
          gid
        );
      }
    } else {
      const auto vs = al_nth(int64_t{1}, fr);
      const auto vexpr = al_nth(int64_t{2}, fr);
      const auto wrapped = al_if(al_eq(val, true), [&]() { return true; }, [&]() { return al_list(al_sym("let"), al_list(al_list(vs, vexpr)), val); });
      return xa_mac_pt_cont(wrapped, allow_adt, rem, stbl, gid);
    }
  }
}

/// Pushes variable-bearing vector/struct/variant subpatterns onto the binding worklist with `__xa_b_vec-ref`
/// projections.
[[nodiscard]] AlVal xa_mac_pb_push_vec(auto pats, auto vs, auto idx, auto stk) {
  if (al_is_null(pats)) {
    return stk;
  } else {
    const auto p = al_head(pats);
    const auto nstk = al_if(al_truthy(xa_mac_pat_has_vars_p(p)), [&]() { return al_cons(al_cons(p, al_list(al_sym("__xa_b_vec-ref"), vs, idx)), stk); }, [&]() { return stk; });
    return xa_mac_pb_push_vec(al_tail(pats), vs, (idx - int64_t{1}), nstk);
  }
}

/// Field read of slot `idx` (1-based) of a matched ADT variant `vname` held in `vs`. A field with a declared type
/// reads through a 4-slot `(__xa_uniq nil read nil (quote (accessor type)))` marker: `xa-gtyp-eval-uniq` types the
/// binder exactly like the accessor call `(<variant>-<field> vs)`, and the annotation strip drops it before codegen.
[[nodiscard]] AlVal xa_mac_adt_fld_proj(auto vs, auto idx, auto vname, auto stbl) {
  const auto proj = al_list(al_sym("__xa_b_vec-ref"), vs, idx);
  const auto vrec = al_if((al_is_null(vname) || al_is_null(al_is_sym(vs))), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(al_cat("__data_var:", vname), stbl); });
  const auto fnm = al_if(al_is_null(vrec), [&]() { return nullptr; }, [&]() { return xa_nth_safe((idx - int64_t{1}), al_nth(int64_t{3}, vrec)); });
  const auto drec = al_if(al_is_null(fnm), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(al_cat("__data_type:", al_nth(int64_t{0}, vrec)), stbl); });
  const auto raws = al_if(al_is_null(drec), [&]() { return nullptr; }, [&]() { return al_tail(al_assoc(vname, al_nth(int64_t{5}, drec))); });
  const auto rawt = al_if(al_is_pair(raws), [&]() { return xa_nth_safe((idx - int64_t{1}), raws); }, [&]() { return int64_t{0}; });
  if (al_is_null(fnm) || al_is_null(rawt) || al_equal(rawt, int64_t{0})) {
    return proj;
  } else {
    const auto acc = al_sym(al_cat(vname, al_cat("-", al_string_downcase(al_str(fnm)))));
    const auto hint = al_if(al_is_null(al_nth(int64_t{4}, drec)), [&]() { return nullptr; }, [&]() { return xa_mac_mfld_hint(rawt, al_nth(int64_t{0}, vrec), al_nth(int64_t{4}, drec), vs, stbl); });
    return al_list(
      al_sym("__xa_uniq"),
      nullptr,
      proj,
      nullptr,
      al_list(
        al_sym("quote"),
        al_if(al_is_null(hint), [&]() { return al_list(acc, al_nth(int64_t{0}, vrec)); }, [&]() { return al_list(acc, al_nth(int64_t{0}, vrec), hint); })
      )
    );
  }
}

/// Instantiated raw field type of a generic ADT's field for the legacy mono pass, which cannot instantiate generic
/// accessors: the ADT parameters are replaced by the matched value's declared type arguments (` ?mvty:<v>`); nil when
/// any parameter stays unknown or the type mentions an effect token (only the generic checker models effects).
[[nodiscard]] AlVal xa_mac_mfld_hint(auto rawt, auto tname, auto tps, auto vs, auto stbl) {
  const auto srt = xa_sb_get_val(al_cat(" ?mvty:", al_str(vs)), stbl);
  const auto targs = [&]() -> AlVal {
    if (al_is_pair(srt) &&
      al_is_sym(al_head(srt)) &&
      (!al_is_null(al_head(srt))) &&
      al_equal(al_string_downcase(al_str(al_head(srt))), tname)) {
      return al_tail(srt);
    } else {
      return nullptr;
    }
  }();
  const auto h = xa_mac_ty_subst_eval(rawt, tps, targs, nullptr);
  if (al_truthy(xa_mac_ty_opaque_p(al_list(h), stbl))) {
    return nullptr;
  } else {
    return h;
  }
}

/// True when a raw type worklist holds an unknown (0) slot, an effect token, or a type parameter of the enclosing
/// definition (a trait specialization rewrites those only inside type annotations) outside a quoted symbol.
[[nodiscard]] AlVal xa_mac_ty_opaque_p(auto stk, auto stbl) {
  if (al_is_null(stk)) {
    return nullptr;
  } else if (al_equal(al_head(stk), int64_t{0})) {
    return true;
  } else if (al_is_sym(al_head(stk)) &&
    (!al_is_null(al_head(stk))) &&
    (al_equal(al_at_c<0>(al_str(al_head(stk))), int64_t{33}) ||
      al_truthy(xa_mac_fn_tparam_p(al_string_downcase(al_str(al_head(stk))), stbl)))) {
    return true;
  } else if (al_is_pair(al_head(stk)) && al_equal(al_head(al_head(stk)), al_sym("quote"))) {
    return xa_mac_ty_opaque_p(al_tail(stk), stbl);
  } else if (al_is_pair(al_head(stk))) {
    return xa_mac_ty_opaque_p(
      al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))),
      stbl
    );
  } else {
    return xa_mac_ty_opaque_p(al_tail(stk), stbl);
  }
}

/// Explicit-stack substitution of ADT type parameters `tps` by `targs` at every position of a raw type (an
/// unbound parameter becomes 0); quoted symbols are left alone.
[[nodiscard]] AlVal xa_mac_ty_subst_eval(auto rt, auto tps, auto targs, auto kstk) {
  if (al_is_sym(rt) && (!al_is_null(rt))) {
    return xa_mac_ty_subst_cont(
      xa_mac_mat_targ_for(al_string_downcase(al_str(rt)), rt, tps, targs),
      tps,
      targs,
      kstk
    );
  } else if (al_is_pair(rt) && al_equal(al_head(rt), al_sym("quote"))) {
    return xa_mac_ty_subst_cont(rt, tps, targs, kstk);
  } else if (al_is_pair(rt)) {
    return xa_mac_ty_subst_eval(
      al_head(rt),
      tps,
      targs,
      al_cons(al_list(nullptr, al_tail(rt)), kstk)
    );
  } else {
    return xa_mac_ty_subst_cont(rt, tps, targs, kstk);
  }
}

/// Continuation step of `xa-mac-ty-subst-eval` rebuilding each list once its elements are substituted.
[[nodiscard]] AlVal xa_mac_ty_subst_cont(auto val, auto tps, auto targs, auto kstk) {
  if (al_is_null(kstk)) {
    return val;
  } else {
    const auto fr = al_head(kstk);
    const auto ndone = al_cons(val, al_nth(int64_t{0}, fr));
    const auto todo = al_nth(int64_t{1}, fr);
    if (al_is_pair(todo)) {
      return xa_mac_ty_subst_eval(
        al_head(todo),
        tps,
        targs,
        al_cons(al_list(ndone, al_tail(todo)), al_tail(kstk))
      );
    } else {
      return xa_mac_ty_subst_cont(xa_rev_prepend(ndone, todo), tps, targs, al_tail(kstk));
    }
  }
}

/// Records the declared raw type of a bound match value `vs` as ` ?mvty:<vs>` (from a typed scrutinee parameter or
/// from a field-read marker's instantiated hint), so nested field reads can instantiate generic field types.
[[nodiscard]] AlVal xa_mac_mvty_note(auto vs, auto ve, auto stbl) {
  const auto spec = al_if((al_is_pair(ve) && al_equal(al_head(ve), al_sym("__xa_uniq"))), [&]() { return xa_gtyp_mfld_spec(al_tail(ve)); }, [&]() { return nullptr; });
  if (al_is_pair(spec) && al_is_pair(al_tail(al_tail(spec)))) {
    return xa_avl_put(al_cat(" ?mvty:", al_str(vs)), al_nth(int64_t{2}, spec), stbl);
  } else {
    return stbl;
  }
}

/// Pushes variable-bearing ADT variant field subpatterns (last field first) paired with typed field reads.
[[nodiscard]] AlVal xa_mac_pb_push_adt(auto pats, auto vs, auto idx, auto vname, auto stbl, auto stk) {
  if (al_is_null(pats)) {
    return stk;
  } else {
    const auto p = al_head(pats);
    const auto nstk = al_if(al_truthy(xa_mac_pat_has_vars_p(p)), [&]() { return al_cons(al_cons(p, xa_mac_adt_fld_proj(vs, idx, vname, stbl)), stk); }, [&]() { return stk; });
    return xa_mac_pb_push_adt(al_tail(pats), vs, (idx - int64_t{1}), vname, stbl, nstk);
  }
}

/// Explicit-stack extractor producing `let*` variable bindings from a matched pattern without re-testing structure.
[[nodiscard]] AlVal xa_mac_pb_loop(auto stk, auto allow_adt, auto bnds, auto stbl, auto gid) {
  if (al_is_null(stk)) {
    return al_cons(al_reverse(bnds), gid);
  } else {
    const auto top = al_head(stk);
    const auto rem = al_tail(stk);
    const auto p = al_head(top);
    const auto ve = al_tail(top);
    if (al_truthy([&]() -> AlVal {
      if (al_truthy(xa_mac_pat_is_var_p(p))) {
        return (al_is_null(allow_adt) ||
          al_is_null(xa_sb_has_p(al_cat("__data_var:", al_string_downcase(al_str(p))), stbl)));
      } else {
        return nullptr;
      }
    }())) {
      return xa_mac_pb_loop(rem, allow_adt, al_cons(al_list(p, ve), bnds), stbl, gid);
    } else if (al_is_null(al_is_pair(p))) {
      return xa_mac_pb_loop(rem, allow_adt, bnds, stbl, gid);
    } else {
      const auto hd = al_head(p);
      const auto args = al_tail(p);
      if (al_is_null(al_is_sym(hd))) {
        return xa_mac_pb_loop(rem, allow_adt, bnds, stbl, gid);
      } else {
        const auto hn = al_string_downcase(al_str(hd));
        if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit") || al_equal(hn, "or")) {
          return xa_mac_pb_loop(rem, allow_adt, bnds, stbl, gid);
        } else if (al_equal(hn, "list")) {
          return xa_mac_pb_loop(
            al_cons(al_cons(xa_mac_desugar_list(args), ve), rem),
            allow_adt,
            bnds,
            stbl,
            gid
          );
        } else if (al_is_null(xa_mac_pat_has_vars_p(p))) {
          return xa_mac_pb_loop(rem, allow_adt, bnds, stbl, gid);
        } else {
          return xa_mac_pb_compound(hn, args, ve, rem, allow_adt, bnds, stbl, gid);
        }
      }
    }
  }
}

/// Binds a non-symbol projection expression to a gensym before destructuring its subpatterns.
[[nodiscard]] AlVal xa_mac_pb_compound(auto hn, auto args, auto ve, auto rem, auto allow_adt, auto bnds, auto stbl, auto gid) {
  if (al_is_sym(ve)) {
    return xa_mac_pb_compound_sym(hn, args, ve, rem, allow_adt, bnds, stbl, gid);
  } else {
    const auto gp = xa_mac_gensym(gid);
    const auto vs = al_head(gp);
    const auto gid1 = al_tail(gp);
    return xa_mac_pb_compound_sym(
      hn,
      args,
      vs,
      rem,
      allow_adt,
      al_cons(al_list(vs, ve), bnds),
      xa_mac_mvty_note(vs, ve, stbl),
      gid1
    );
  }
}

/// Dispatches subpattern binding extraction for `cons`, `vec`, struct, and ADT variant patterns.
[[nodiscard]] AlVal xa_mac_pb_compound_sym(auto hn, auto args, auto vs, auto rem, auto allow_adt, auto bnds, auto stbl, auto gid) {
  if (al_equal(hn, "cons")) {
    const auto p1 = al_head(args);
    const auto p2 = al_nth(int64_t{1}, args);
    const auto s1 = al_if(al_truthy(xa_mac_pat_has_vars_p(p2)), [&]() { return al_cons(al_cons(p2, al_list(al_sym("__xa_b_cdr"), vs)), rem); }, [&]() { return rem; });
    const auto s2 = al_if(al_truthy(xa_mac_pat_has_vars_p(p1)), [&]() { return al_cons(al_cons(p1, al_list(al_sym("__xa_b_car"), vs)), s1); }, [&]() { return s1; });
    return xa_mac_pb_loop(s2, allow_adt, bnds, stbl, gid);
  } else if (al_equal(hn, "vec")) {
    const auto k = xa_list_len(args);
    const auto s1 = xa_mac_pb_push_vec(al_reverse(args), vs, (k - int64_t{1}), rem);
    return xa_mac_pb_loop(s1, allow_adt, bnds, stbl, gid);
  } else {
    const auto shit = xa_avl_get(al_string_downcase(hn), stbl);
    if (al_is_null(shit)) {
      const auto vhit = xa_avl_get(al_cat("__data_var:", al_string_downcase(hn)), stbl);
      if (al_is_null(vhit)) {
        return xa_mac_pb_loop(rem, allow_adt, bnds, stbl, gid);
      } else {
        const auto nf = xa_list_len(al_nth(int64_t{3}, al_tail(vhit)));
        const auto s1 = xa_mac_pb_push_adt(al_reverse(args), vs, nf, al_string_downcase(hn), stbl, rem);
        return xa_mac_pb_loop(s1, allow_adt, bnds, stbl, gid);
      }
    } else {
      const auto nf = al_tail(al_tail(shit));
      const auto s1 = xa_mac_pb_push_vec(al_reverse(args), vs, nf, rem);
      return xa_mac_pb_loop(s1, allow_adt, bnds, stbl, gid);
    }
  }
}

/// Wraps a match arm body in a `let*` for all bindings of an `or`-free pattern (no-op when no variables are bound).
[[nodiscard]] AlVal xa_mac_bind_simple(auto pat, auto vsym, auto allow_adt, auto body, auto stbl, auto gid) {
  if (al_is_null(xa_mac_pat_has_vars_p(pat))) {
    return al_cons(body, gid);
  } else {
    const auto res = xa_mac_pb_loop(al_list(al_cons(pat, vsym)), allow_adt, nullptr, stbl, gid);
    const auto bnds = al_head(res);
    const auto gid1 = al_tail(res);
    if (al_is_null(bnds)) {
      return al_cons(body, gid1);
    } else {
      return al_cons(al_list(al_sym("let*"), bnds, body), gid1);
    }
  }
}

/// Rewrites a bare top-level `else` clause head to the non-binding wildcard `_` (in every `match` and
/// `recv-match`); an `else` nested inside a pattern stays an ordinary binding variable.
[[nodiscard]] AlVal xa_mac_norm_top_else(auto pat) {
  if (al_is_sym(pat) && (!al_is_null(pat)) && al_equal(al_string_downcase(al_str(pat)), "else")) {
    return al_sym("_");
  } else {
    return pat;
  }
}

/// Splits a `match` clause `(pat [:when guard] body...)` into `(pat has-guard guard body)` and validates its shape.
[[nodiscard]] AlVal xa_mac_split_match_clause(auto cl) {
  if (al_is_null(al_is_pair(cl)) || al_is_null(xa_mac_proper_list_p(cl))) {
    throw std::runtime_error(al_str("Match error: invalid match clause"));
  } else {
    const auto pat = xa_mac_norm_top_else(al_head(cl));
    const auto crest = al_tail(cl);
    if (al_is_pair(crest) &&
      al_is_sym(al_head(crest)) &&
      al_equal(al_string_downcase(al_str(al_head(crest))), ":when")) {
      if (al_is_null(al_is_pair(al_tail(crest)))) {
        throw std::runtime_error(al_str("Match error: :when expects guard expression"));
      } else if (al_is_null(al_is_pair(al_tail(al_tail(crest))))) {
        throw std::runtime_error(al_str("Match error: missing body after :when guard"));
      } else {
        return al_list(pat, true, al_nth(int64_t{1}, crest), al_tail(al_tail(crest)));
      }
    } else {
      return al_list(pat, nullptr, true, crest);
    }
  }
}

/// Checks whether every key in a list is present in an AVL set for `or`-pattern binder equality verification.
[[nodiscard]] AlVal xa_mac_avl_subset_p(auto ks, auto b) {
  if (al_is_null(ks)) {
    return true;
  } else if (al_is_null(xa_sb_has_p(al_head(ks), b))) {
    return nullptr;
  } else {
    return xa_mac_avl_subset_p(al_tail(ks), b);
  }
}

/// Tests whether two AVL variable sets contain identical keys.
[[nodiscard]] AlVal xa_mac_avl_set_eq_p(auto a, auto b) {
  const auto la = (al_is_null(a) ? int64_t{0} : al_len(a));
  const auto lb = (al_is_null(b) ? int64_t{0} : al_len(b));
  if (!(la == lb)) {
    return nullptr;
  } else if (la == int64_t{0}) {
    return true;
  } else {
    return xa_mac_avl_subset_p(al_map_keys(a), b);
  }
}

/// Distinguishes a pattern binding variable from a nullary ADT variant constructor name.
[[nodiscard]] AlVal xa_mac_pat_var_sym_p(auto p, auto allow_adt, auto stbl) {
  if (al_truthy(xa_mac_pat_is_var_p(p))) {
    if (al_truthy(allow_adt)) {
      return al_is_null(xa_sb_has_p(al_cat("__data_var:", al_string_downcase(al_str(p))), stbl));
    } else {
      return true;
    }
  } else {
    return nullptr;
  }
}

/// Collects the AVL set of variables bound by a pattern (sampling the first alternative of each `or`-pattern).
[[nodiscard]] AlVal xa_mac_pat_flat_vars_loop(auto stk, auto allow_adt, auto stbl, auto vset) {
  if (al_is_null(stk)) {
    return vset;
  } else {
    const auto p = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_truthy(xa_mac_pat_var_sym_p(p, allow_adt, stbl))) {
      return xa_mac_pat_flat_vars_loop(
        rem,
        allow_adt,
        stbl,
        xa_avl_put(al_string_downcase(al_str(p)), al_str(p), vset)
      );
    } else if (al_is_null(al_is_pair(p))) {
      return xa_mac_pat_flat_vars_loop(rem, allow_adt, stbl, vset);
    } else {
      const auto hd = al_head(p);
      if (al_is_null(al_is_sym(hd))) {
        return xa_mac_pat_flat_vars_loop(rem, allow_adt, stbl, vset);
      } else {
        const auto hn = al_string_downcase(al_str(hd));
        if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
          return xa_mac_pat_flat_vars_loop(rem, allow_adt, stbl, vset);
        } else if (al_equal(hn, "or")) {
          if (al_is_pair(al_tail(p))) {
            return xa_mac_pat_flat_vars_loop(al_cons(al_head(al_tail(p)), rem), allow_adt, stbl, vset);
          } else {
            return xa_mac_pat_flat_vars_loop(rem, allow_adt, stbl, vset);
          }
        } else {
          return xa_mac_pat_flat_vars_loop(xa_rev_prepend(al_tail(p), rem), allow_adt, stbl, vset);
        }
      }
    }
  }
}

/// Prepends all values for the given key list from a map/tree onto the accumulator for `xa-mac-avl-vals-stk`.
[[nodiscard]] AlVal xa_mac_avl_vals_collect(auto ks, auto tr, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    return xa_mac_avl_vals_collect(al_tail(ks), tr, al_cons(al_get(tr, al_head(ks)), acc));
  }
}

/// Explicit-stack traversal returning all values stored in an AVL tree.
[[nodiscard]] AlVal xa_mac_avl_vals_stk(auto stk, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto tr = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_null(tr)) {
      return xa_mac_avl_vals_stk(rem, acc);
    } else {
      return xa_mac_avl_vals_stk(rem, xa_mac_avl_vals_collect(al_map_keys(tr), tr, acc));
    }
  }
}

/// Explicit-stack scan collecting the alternative lists of every `or`-subpattern for binder consistency checks.
[[nodiscard]] AlVal xa_mac_collect_ors_loop(auto stk, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto p = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_null(al_is_pair(p)) || al_is_null(al_is_sym(al_head(p)))) {
      return xa_mac_collect_ors_loop(rem, acc);
    } else {
      const auto hn = al_string_downcase(al_str(al_head(p)));
      if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
        return xa_mac_collect_ors_loop(rem, acc);
      } else {
        const auto nacc = al_if(al_equal(hn, "or"), [&]() { return al_cons(al_tail(p), acc); }, [&]() { return acc; });
        return xa_mac_collect_ors_loop(xa_rev_prepend(al_tail(p), rem), nacc);
      }
    }
  }
}

/// Verifies every remaining alternative of an `or`-pattern binds the exact same variable set as the first.
[[nodiscard]] AlVal xa_mac_check_or_alts_loop(auto alts, auto ref, auto allow_adt, auto stbl) {
  if (al_is_null(alts)) {
    return true;
  } else {
    const auto vi = xa_mac_pat_flat_vars_loop(al_list(al_head(alts)), allow_adt, stbl, nullptr);
    if (al_truthy(xa_mac_avl_set_eq_p(ref, vi))) {
      return xa_mac_check_or_alts_loop(al_tail(alts), ref, allow_adt, stbl);
    } else {
      throw std::runtime_error(al_str("Match error: or-pattern alternatives must bind identical variables"));
    }
  }
}

/// Validates one `or`-pattern is a non-empty proper list whose alternatives all bind identical variables.
[[nodiscard]] AlVal xa_mac_check_one_or(auto args, auto allow_adt, auto stbl) {
  if (al_is_null(xa_mac_proper_list_p(args)) || al_is_null(args)) {
    throw std::runtime_error(al_str("Match error: invalid or-pattern"));
  } else {
    const auto ref = xa_mac_pat_flat_vars_loop(al_list(al_head(args)), allow_adt, stbl, nullptr);
    return xa_mac_check_or_alts_loop(al_tail(args), ref, allow_adt, stbl);
  }
}

/// Iteratively validates all `or`-subpatterns collected from a match arm.
[[nodiscard]] AlVal xa_mac_check_or_list_loop(auto ors, auto allow_adt, auto stbl) {
  if (al_is_null(ors)) {
    return true;
  } else {
    [[maybe_unused]] const auto _ok = xa_mac_check_one_or(al_head(ors), allow_adt, stbl);
    return xa_mac_check_or_list_loop(al_tail(ors), allow_adt, stbl);
  }
}

/// Enforces the invariant that all alternatives of every `or`-pattern in a clause bind the same variables.
[[nodiscard]] AlVal xa_mac_check_or_vars_pat(auto pat, auto allow_adt, auto stbl) {
  return xa_mac_check_or_list_loop(
    xa_mac_collect_ors_loop(al_list(pat), nullptr),
    allow_adt,
    stbl
  );
}

/// Explicit-stack scan detecting whether any `or`-subpattern binds variables.
[[nodiscard]] AlVal xa_mac_pat_has_or_vars_loop(auto stk, auto allow_adt, auto stbl) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto p = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_null(al_is_pair(p)) || al_is_null(al_is_sym(al_head(p)))) {
      return xa_mac_pat_has_or_vars_loop(rem, allow_adt, stbl);
    } else {
      const auto hn = al_string_downcase(al_str(al_head(p)));
      if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
        return xa_mac_pat_has_or_vars_loop(rem, allow_adt, stbl);
      } else if (al_equal(hn, "or")) {
        if (!(al_is_null(xa_mac_pat_flat_vars_loop(al_list(p), allow_adt, stbl, nullptr)))) {
          return true;
        } else {
          return xa_mac_pat_has_or_vars_loop(rem, allow_adt, stbl);
        }
      } else {
        return xa_mac_pat_has_or_vars_loop(xa_rev_prepend(al_tail(p), rem), allow_adt, stbl);
      }
    }
  }
}

/// Predicate deciding whether a pattern needs `or`-pattern binding distribution.
[[nodiscard]] AlVal xa_mac_pat_has_or_vars_p(auto pat, auto allow_adt, auto stbl) {
  return xa_mac_pat_has_or_vars_loop(al_list(pat), allow_adt, stbl);
}

/// Substitutes each alternative of a located `or`-subpattern back into its surrounding zipper context.
[[nodiscard]] AlVal xa_mac_pat_plug_or_alts(auto alts, auto ctx, auto acc) {
  if (al_is_null(alts)) {
    return al_reverse(acc);
  } else {
    return xa_mac_pat_plug_or_alts(
      al_tail(alts),
      ctx,
      al_cons(xa_mac_pat_plug_ctx(al_head(alts), ctx), acc)
    );
  }
}

/// Rebuilds a pattern by zipping a replacement subpattern back through its enclosing list frames.
[[nodiscard]] AlVal xa_mac_pat_plug_ctx(auto val, auto ctx) {
  if (al_is_null(ctx)) {
    return val;
  } else {
    const auto fr = al_head(ctx);
    const auto done = al_nth(int64_t{0}, fr);
    const auto todo = al_nth(int64_t{1}, fr);
    return xa_mac_pat_plug_ctx(xa_rev_prepend(done, al_cons(val, todo)), al_tail(ctx));
  }
}

/// Explicit-zipper search finding the leftmost `or`-subpattern and returning its one-step distributed expansion.
[[nodiscard]] AlVal xa_mac_pat_find_or(auto cur, auto ctx, auto stk) {
  if (al_is_pair(cur)) {
    const auto hd = al_head(cur);
    if (al_is_sym(hd) &&
      (al_equal(al_string_downcase(al_str(hd)), "quote") || al_equal(al_str(hd), "__xa_vec_lit"))) {
      return xa_mac_pat_find_or_cont(cur, ctx, stk);
    } else if (al_is_sym(hd) && al_equal(al_string_downcase(al_str(hd)), "or")) {
      return xa_mac_pat_plug_or_alts(al_tail(cur), ctx, nullptr);
    } else {
      return xa_mac_pat_find_or(al_head(cur), al_cons(al_list(nullptr, al_tail(cur)), ctx), stk);
    }
  } else {
    return xa_mac_pat_find_or_cont(cur, ctx, stk);
  }
}

/// Continuation step of `xa-mac-pat-find-or` moving across sibling pattern elements and ascending zipper frames.
[[nodiscard]] AlVal xa_mac_pat_find_or_cont(auto val, auto ctx, auto stk) {
  if (al_is_null(ctx)) {
    return nullptr;
  } else {
    const auto fr = al_head(ctx);
    const auto ndone = al_cons(val, al_nth(int64_t{0}, fr));
    const auto todo = al_nth(int64_t{1}, fr);
    if (al_is_pair(todo)) {
      return xa_mac_pat_find_or(
        al_head(todo),
        al_cons(al_list(ndone, al_tail(todo)), al_tail(ctx)),
        stk
      );
    } else {
      return xa_mac_pat_find_or_cont(al_reverse(ndone), al_tail(ctx), stk);
    }
  }
}

/// Distributes nested `or`-patterns into a flat disjunct list, rejecting expansions exceeding 128 branches.
[[nodiscard]] AlVal xa_mac_pat_dist_ors(auto todo, auto done, auto cnt) {
  if (al_is_null(todo)) {
    return al_reverse(done);
  } else {
    const auto p = al_head(todo);
    const auto expanded = xa_mac_pat_find_or(p, nullptr, nullptr);
    if (al_is_null(expanded)) {
      return xa_mac_pat_dist_ors(al_tail(todo), al_cons(p, done), cnt);
    } else {
      const auto nc = (cnt + xa_list_len(expanded));
      if (nc > int64_t{128}) {
        throw std::runtime_error(al_str("Match error: or-pattern expansion exceeds 128 branches"));
      } else {
        return xa_mac_pat_dist_ors(xa_append_fast(expanded, al_tail(todo)), done, nc);
      }
    }
  }
}

/// Converts a list of variable-name strings into symbols for multi-value `or`-pattern bindings.
[[nodiscard]] AlVal xa_mac_strs_to_syms(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xa_mac_strs_to_syms(al_tail(xs), al_cons(al_sym(al_head(xs)), acc));
  }
}

/// Constructs a list of `n` `nil` values used as failure defaults in `mv-let` `or`-pattern matching.
[[nodiscard]] AlVal xa_mac_mk_nils(auto n, auto acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    return xa_mac_mk_nils((n - int64_t{1}), al_cons(nullptr, acc));
  }
}

/// Builds `let` bindings unpacking matched `or`-pattern variables from a boxed vector when > 7 variables are bound.
[[nodiscard]] AlVal xa_mac_vec_pack_bnds(auto vsyms, auto pkgsym, auto idx, auto acc) {
  if (al_is_null(vsyms)) {
    return al_reverse(acc);
  } else {
    return xa_mac_vec_pack_bnds(
      al_tail(vsyms),
      pkgsym,
      (idx + int64_t{1}),
      al_cons(al_list(al_head(vsyms), al_list(al_sym("__xa_b_vec-ref"), pkgsym, idx)), acc)
    );
  }
}

/// Generates an `if` cascade testing each `or` disjunct and returning bound variables on the first match.
[[nodiscard]] AlVal xa_mac_or_vals_loop(auto rdisjs, auto vsym, auto allow_adt, auto succ_vals, auto stbl, auto gid, auto acc) {
  if (al_is_null(rdisjs)) {
    return al_cons(acc, gid);
  } else {
    const auto dj = al_head(rdisjs);
    const auto tr = xa_mac_pt_eval(dj, vsym, allow_adt, nullptr, stbl, gid);
    const auto tst = al_head(tr);
    const auto gid1 = al_tail(tr);
    const auto br = xa_mac_bind_simple(dj, vsym, allow_adt, succ_vals, stbl, gid1);
    const auto bexpr = al_head(br);
    const auto gid2 = al_tail(br);
    const auto nacc = al_if(al_eq(tst, true), [&]() { return bexpr; }, [&]() { return al_list(al_sym("if"), tst, bexpr, acc); });
    return xa_mac_or_vals_loop(al_tail(rdisjs), vsym, allow_adt, succ_vals, stbl, gid2, nacc);
  }
}

/// Compiles a disjunction of variable-free ADT variant field tests into a single boolean predicate.
[[nodiscard]] AlVal xa_mac_adt_or_tests(auto disjs, auto vsym, auto stbl, auto gid, auto acc) {
  if (al_is_null(disjs)) {
    return al_cons(xa_mac_mk_or(al_reverse(acc)), gid);
  } else {
    const auto fr = xa_mac_adt_fields_eval(al_head(disjs), vsym, int64_t{1}, stbl, gid, nullptr);
    return xa_mac_adt_or_tests(al_tail(disjs), vsym, stbl, al_tail(fr), al_cons(al_head(fr), acc));
  }
}

/// Gives each selected pattern value a hidden slot so fallthrough retains the enclosing lexical scope.
[[nodiscard]] AlVal xa_mac_or_mv_slots(auto vars, auto gid, auto slots, auto bnds) {
  if (al_is_null(vars)) {
    return al_list(al_reverse(slots), al_reverse(bnds), gid);
  } else {
    const auto gp = xa_mac_gensym(gid);
    return xa_mac_or_mv_slots(
      al_tail(vars),
      al_tail(gp),
      al_cons(al_head(gp), slots),
      al_cons(al_list(al_head(vars), al_head(gp)), bnds)
    );
  }
}

/// Projects the immutable bindings for the guard and accepted body while keeping both continuations in tail position.
[[nodiscard]] AlVal xa_mac_or_selected_arm(auto ok, auto bnds, auto hasg, auto guard, auto body, auto fallback) {
  const auto test = al_if(al_truthy(hasg), [&]() { return al_list(al_sym("if"), ok, al_list(al_sym("let"), bnds, guard), nullptr); }, [&]() { return ok; });
  return al_list(al_sym("if"), test, al_list(al_sym("let"), bnds, body), fallback);
}

/// Compiles a variable-bearing `or`-pattern without duplicating the arm body (`mv-let` for <= 7 vars, packed vec above).
[[nodiscard]] AlVal xa_mac_or_bind_once(auto disjs, auto vsym, auto allow_adt, auto vnames, auto hasg, auto guard, auto body, auto next_acc, auto stbl, auto gid, auto isadt) {
  const auto vsyms = xa_mac_strs_to_syms(vnames, nullptr);
  if (al_is_null(vsyms)) {
    const auto tr = [&]() -> AlVal {
      if (al_truthy(isadt)) {
        return xa_mac_adt_or_tests(disjs, vsym, stbl, gid, nullptr);
      } else {
        return xa_mac_pt_eval(
          al_if(al_is_null(al_tail(disjs)), [&]() { return al_head(disjs); }, [&]() { return al_cons(al_sym("or"), disjs); }),
          vsym,
          allow_adt,
          nullptr,
          stbl,
          gid
        );
      }
    }();
    const auto tst = al_head(tr);
    const auto gid1 = al_tail(tr);
    const auto ft = [&]() -> AlVal {
      if (al_truthy(hasg)) {
        if (al_eq(tst, true)) {
          return guard;
        } else {
          return al_list(al_sym("and"), tst, guard);
        }
      } else {
        return tst;
      }
    }();
    return al_cons(al_if(al_eq(ft, true), [&]() { return body; }, [&]() { return al_list(al_sym("if"), ft, body, next_acc); }), gid1);
  } else if (xa_list_len(vsyms) <= int64_t{7}) {
    const auto gp = xa_mac_gensym(gid);
    const auto oksym = al_head(gp);
    const auto gid1 = al_tail(gp);
    const auto defvals = al_cons(al_sym("values"), xa_mac_mk_nils((xa_list_len(vsyms) + int64_t{1}), nullptr));
    const auto succvals = al_cons(al_sym("values"), al_cons(al_list(al_sym("quote"), true), vsyms));
    const auto mr = al_if(al_truthy(isadt), [&]() { return xa_mac_adt_sub_or_vals(al_reverse(disjs), vsym, succvals, stbl, gid1, defvals); }, [&]() { return xa_mac_or_vals_loop(al_reverse(disjs), vsym, allow_adt, succvals, stbl, gid1, defvals); });
    const auto slots = xa_mac_or_mv_slots(vsyms, al_tail(mr), nullptr, nullptr);
    const auto arm = xa_mac_or_selected_arm(oksym, al_nth(int64_t{1}, slots), hasg, guard, body, next_acc);
    return al_cons(al_list(al_sym("mv-let"), al_cons(oksym, al_head(slots)), al_head(mr), arm), al_nth(int64_t{2}, slots));
  } else {
    const auto gp = xa_mac_gensym(gid);
    const auto pkgsym = al_head(gp);
    const auto gid1 = al_tail(gp);
    const auto succpkg = al_cons(al_sym("__xa_b_vec"), al_cons(al_list(al_sym("quote"), true), vsyms));
    const auto mr = al_if(al_truthy(isadt), [&]() { return xa_mac_adt_sub_or_vals(al_reverse(disjs), vsym, succpkg, stbl, gid1, nullptr); }, [&]() { return xa_mac_or_vals_loop(al_reverse(disjs), vsym, allow_adt, succpkg, stbl, gid1, nullptr); });
    const auto bnds = xa_mac_vec_pack_bnds(vsyms, pkgsym, int64_t{1}, nullptr);
    return al_cons(al_list(
      al_sym("let"),
      al_list(al_list(pkgsym, al_head(mr))),
      xa_mac_or_selected_arm(pkgsym, bnds, hasg, guard, body, next_acc)
    ), al_tail(mr));
  }
}

/// Top-level pattern binder for `bind` and match arms, routing variable-bearing `or`-patterns through
/// `xa-mac-or-bind-once`.
[[nodiscard]] AlVal xa_mac_pat_bind(auto pat, auto vsym, auto allow_adt, auto body, auto stbl, auto gid) {
  if (al_is_null(xa_mac_pat_has_vars_p(pat))) {
    return al_cons(body, gid);
  } else if (al_truthy(xa_mac_pat_has_or_vars_p(pat, allow_adt, stbl))) {
    const auto disjs = xa_mac_pat_dist_ors(al_list(pat), nullptr, int64_t{0});
    const auto vnames = al_reverse(xa_mac_avl_vals_stk(
      al_list(xa_mac_pat_flat_vars_loop(al_list(pat), allow_adt, stbl, nullptr)),
      nullptr
    ));
    return xa_mac_or_bind_once(
      disjs,
      vsym,
      allow_adt,
      vnames,
      nullptr,
      true,
      body,
      nullptr,
      stbl,
      gid,
      nullptr
    );
  } else {
    return xa_mac_bind_simple(pat, vsym, allow_adt, body, stbl, gid);
  }
}

/// Compiles one `match` arm (plain, `:when`-guarded, or variable-bearing `or`-pattern) into an `if`/`let*` branch.
[[nodiscard]] AlVal xa_mac_match_clause_one(auto pat, auto hasg, auto guard, auto body, auto vsym, auto allow_adt, auto stbl, auto gid, auto next_acc) {
  if (al_is_null(xa_mac_pat_has_or_vars_p(pat, allow_adt, stbl))) {
    const auto tr = xa_mac_pt_eval(pat, vsym, allow_adt, nullptr, stbl, gid);
    const auto tst = al_head(tr);
    const auto gid1 = al_tail(tr);
    if (al_is_null(hasg)) {
      const auto br = xa_mac_pat_bind(pat, vsym, allow_adt, body, stbl, gid1);
      const auto bexpr = al_head(br);
      const auto gid2 = al_tail(br);
      return al_cons(al_if(al_eq(tst, true), [&]() { return bexpr; }, [&]() { return al_list(al_sym("if"), tst, bexpr, next_acc); }), gid2);
    } else {
      const auto res = xa_mac_pb_loop(al_list(al_cons(pat, vsym)), allow_adt, nullptr, stbl, gid1);
      const auto bnds = al_head(res);
      const auto gid2 = al_tail(res);
      if (al_is_null(bnds)) {
        const auto ft = al_if(al_eq(tst, true), [&]() { return guard; }, [&]() { return al_list(al_sym("and"), tst, guard); });
        return al_cons(al_list(al_sym("if"), ft, body, next_acc), gid2);
      } else {
        const auto gc = al_list(al_sym("let*"), bnds, al_list(al_sym("if"), guard, true, nullptr));
        const auto ft = al_if(al_eq(tst, true), [&]() { return gc; }, [&]() { return al_list(al_sym("if"), tst, gc, nullptr); });
        const auto tb = al_list(al_sym("let*"), bnds, body);
        return al_cons(al_list(al_sym("if"), ft, tb, next_acc), gid2);
      }
    }
  } else {
    const auto disjs = xa_mac_pat_dist_ors(al_list(pat), nullptr, int64_t{0});
    const auto vnames = al_reverse(xa_mac_avl_vals_stk(
      al_list(xa_mac_pat_flat_vars_loop(al_list(pat), allow_adt, stbl, nullptr)),
      nullptr
    ));
    return xa_mac_or_bind_once(
      disjs,
      vsym,
      allow_adt,
      vnames,
      hasg,
      guard,
      body,
      next_acc,
      stbl,
      gid,
      nullptr
    );
  }
}

/// Right-folds reversed split `match` clauses into an `if` chain while enforcing sandbox AST size caps per arm.
[[nodiscard]] AlVal xa_mac_match_scls_loop(auto rscls, auto vsym, auto allow_adt, auto stbl, auto gid, auto acc) {
  if (al_is_null(rscls)) {
    return al_cons(acc, gid);
  } else {
    const auto scl = al_head(rscls);
    const auto pat = al_nth(int64_t{0}, scl);
    const auto hasg = al_nth(int64_t{1}, scl);
    const auto guard = al_nth(int64_t{2}, scl);
    const auto body = xa_mac_mk_progn(al_nth(int64_t{3}, scl));
    const auto mr = xa_mac_match_clause_one(pat, hasg, guard, body, vsym, allow_adt, stbl, gid, acc);
    [[maybe_unused]] const auto _chk = xa_mac_sbx_chk(al_head(mr), stbl);
    return xa_mac_match_scls_loop(al_tail(rscls), vsym, allow_adt, stbl, al_tail(mr), al_head(mr));
  }
}

/// Pre-parses all raw `match` clauses into `(pat has-guard guard body)` tuples.
[[nodiscard]] AlVal xa_mac_split_all_clauses(auto clauses, auto acc) {
  if (al_is_null(clauses)) {
    return al_reverse(acc);
  } else {
    return xa_mac_split_all_clauses(
      al_tail(clauses),
      al_cons(xa_mac_split_match_clause(al_head(clauses)), acc)
    );
  }
}

/// Tail-recursive proper-list predicate used across `match` and ADT pattern validation.
[[nodiscard]] AlVal xa_mac_proper_list_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs)) {
    return xa_mac_proper_list_p(al_tail(xs));
  } else {
    return nullptr;
  }
}

/// Explicit-stack scan finding whether a top-level pattern (including `or` branches) names an ADT variant.
[[nodiscard]] AlVal xa_mac_adt_detect_pat(auto stk, auto stbl) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto pat = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_pair(pat) && al_is_sym(al_head(pat))) {
      const auto hn = al_string_downcase(al_str(al_head(pat)));
      if (al_equal(hn, "or")) {
        return xa_mac_adt_detect_pat(
          xa_append_fast(
            al_if(al_truthy(xa_mac_proper_list_p(al_tail(pat))), [&]() { return al_tail(pat); }, [&]() { return nullptr; }),
            rem
          ),
          stbl
        );
      } else {
        const auto vhit = xa_avl_get(al_cat("__data_var:", hn), stbl);
        if (al_is_null(vhit)) {
          return xa_mac_adt_detect_pat(rem, stbl);
        } else {
          const auto vrec = al_tail(vhit);
          return al_list(al_head(vrec), al_nth(int64_t{5}, vrec));
        }
      }
    } else if (al_is_sym(pat)) {
      const auto sn = al_string_downcase(al_str(pat));
      if (al_equal(sn, "_") || al_equal(sn, "else") || al_equal(sn, "t") || al_equal(sn, "nil")) {
        return xa_mac_adt_detect_pat(rem, stbl);
      } else {
        const auto vhit = xa_avl_get(al_cat("__data_var:", sn), stbl);
        if (al_is_null(vhit)) {
          return xa_mac_adt_detect_pat(rem, stbl);
        } else {
          const auto vrec = al_tail(vhit);
          return al_list(al_head(vrec), al_nth(int64_t{5}, vrec));
        }
      }
    } else {
      return xa_mac_adt_detect_pat(rem, stbl);
    }
  }
}

/// Detects whether a `match` targets an ADT so exhaustiveness checking and `case` jump-table lowering can run.
[[nodiscard]] AlVal xa_mac_adt_detect(auto clauses, auto stbl) {
  if (al_is_null(clauses)) {
    return nullptr;
  } else {
    const auto cl = al_head(clauses);
    const auto hit = al_if(al_is_pair(cl), [&]() { return xa_mac_adt_detect_pat(al_list(al_head(cl)), stbl); }, [&]() { return nullptr; });
    if (al_is_null(hit)) {
      return xa_mac_adt_detect(al_tail(clauses), stbl);
    } else {
      return hit;
    }
  }
}

/// Explicit-stack scan checking whether an ADT variant appears at any depth inside a pattern.
[[nodiscard]] AlVal xa_mac_has_any_adt_pat(auto stk, auto stbl) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto pat = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_pair(pat) && al_is_sym(al_head(pat))) {
      const auto hn = al_string_downcase(al_str(al_head(pat)));
      if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
        return xa_mac_has_any_adt_pat(rem, stbl);
      } else if (!(al_is_null(xa_sb_has_p(al_cat("__data_var:", hn), stbl)))) {
        return true;
      } else {
        return xa_mac_has_any_adt_pat(
          xa_append_fast(
            al_if(al_truthy(xa_mac_proper_list_p(al_tail(pat))), [&]() { return al_tail(pat); }, [&]() { return nullptr; }),
            rem
          ),
          stbl
        );
      }
    } else if (al_is_sym(pat)) {
      const auto sn = al_string_downcase(al_str(pat));
      if (al_equal(sn, "_") || al_equal(sn, "else") || al_equal(sn, "t") || al_equal(sn, "nil")) {
        return xa_mac_has_any_adt_pat(rem, stbl);
      } else if (!(al_is_null(xa_sb_has_p(al_cat("__data_var:", sn), stbl)))) {
        return true;
      } else {
        return xa_mac_has_any_adt_pat(rem, stbl);
      }
    } else {
      return xa_mac_has_any_adt_pat(rem, stbl);
    }
  }
}

/// Reports whether any clause in a `match` mentions an ADT variant anywhere inside its pattern.
[[nodiscard]] AlVal xa_mac_has_any_adt_p(auto clauses, auto stbl) {
  if (al_is_null(clauses)) {
    return nullptr;
  } else {
    const auto cl = al_head(clauses);
    if (al_is_pair(cl) && al_truthy(xa_mac_has_any_adt_pat(al_list(al_head(cl)), stbl))) {
      return true;
    } else {
      return xa_mac_has_any_adt_p(al_tail(clauses), stbl);
    }
  }
}

/// Reports whether any parsed `recv-match` clause mentions an ADT variant anywhere inside its pattern.
[[nodiscard]] AlVal xa_mac_has_any_adt_recv(auto pcls, auto stbl) {
  if (al_is_null(pcls)) {
    return nullptr;
  } else {
    const auto cl = al_head(pcls);
    if (al_is_pair(cl) &&
      al_is_pair(al_head(cl)) &&
      al_truthy(xa_mac_has_any_adt_pat(al_list(al_head(al_head(cl))), stbl))) {
      return true;
    } else {
      return xa_mac_has_any_adt_recv(al_tail(pcls), stbl);
    }
  }
}

/// Structural equality check detecting duplicate unguarded ADT variant patterns in earlier match arms.
[[nodiscard]] AlVal xa_mac_adt_pat_in_list_p(auto p, auto ps) {
  if (al_is_null(ps)) {
    return nullptr;
  } else if (al_equal(p, al_head(ps))) {
    return true;
  } else {
    return xa_mac_adt_pat_in_list_p(p, al_tail(ps));
  }
}

/// Checks whether an ADT variant pattern's fields are all plain variables/wildcards (no literals or nested
/// constructors).
[[nodiscard]] AlVal xa_mac_adt_simple_fields_p(auto pats, auto stbl) {
  if (al_is_null(pats)) {
    return true;
  } else {
    const auto p = al_head(pats);
    if (al_is_sym(p)) {
      const auto nm = al_string_downcase(al_str(p));
      if (al_equal(nm, "nil") || al_equal(nm, "t")) {
        return nullptr;
      } else if (!(al_is_null(xa_sb_has_p(al_cat("__data_var:", nm), stbl)))) {
        return nullptr;
      } else {
        return xa_mac_adt_simple_fields_p(al_tail(pats), stbl);
      }
    } else {
      return nullptr;
    }
  }
}

/// Normalizes top-level `t`/`else` catch-all patterns in an ADT `match` to `_` before validation and
/// exhaustiveness checks.
[[nodiscard]] AlVal xa_mac_adt_norm_scls(auto scls, auto acc) {
  if (al_is_null(scls)) {
    return al_reverse(acc);
  } else {
    const auto scl = al_head(scls);
    const auto pat = al_nth(int64_t{0}, scl);
    const auto npat = [&]() -> AlVal {
      if (al_is_sym(pat) &&
        (al_equal(al_string_downcase(al_str(pat)), "t") ||
          al_equal(al_string_downcase(al_str(pat)), "else"))) {
        return al_sym("_");
      } else {
        return pat;
      }
    }();
    return xa_mac_adt_norm_scls(
      al_tail(scls),
      al_cons(al_list(npat, al_nth(int64_t{1}, scl), al_nth(int64_t{2}, scl), al_nth(int64_t{3}, scl)), acc)
    );
  }
}

/// Generates `let` bindings projecting each non-wildcard field of a simple ADT variant pattern via typed field reads.
[[nodiscard]] AlVal xa_mac_adt_build_bnds(auto pats, auto vsym, auto idx, auto vname, auto stbl, auto acc) {
  if (al_is_null(pats)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(pats);
    const auto nacc = al_if(al_equal(al_str(p), "_"), [&]() { return acc; }, [&]() { return al_cons(al_list(p, xa_mac_adt_fld_proj(vsym, idx, vname, stbl)), acc); });
    return xa_mac_adt_build_bnds(al_tail(pats), vsym, (idx + int64_t{1}), vname, stbl, nacc);
  }
}

/// Tests whether a Maranget pattern-matrix cell is a wildcard/binding variable rather than a literal or nullary variant.
[[nodiscard]] AlVal xa_mac_mat_is_wild_p(auto p, auto stbl) {
  if (al_is_sym(p)) {
    const auto sn = al_string_downcase(al_str(p));
    if (al_equal(sn, "_")) {
      return true;
    } else if (al_equal(sn, "nil") || al_equal(sn, "t")) {
      return nullptr;
    } else {
      return al_is_null(xa_sb_has_p(al_cat("__data_var:", sn), stbl));
    }
  } else {
    return nullptr;
  }
}

/// Checks whether every cell in a pattern-matrix row is a wildcard, making that row unconditionally matching.
[[nodiscard]] AlVal xa_mac_mat_row_wild_p(auto row, auto stbl) {
  if (al_is_null(row)) {
    return true;
  } else if (al_truthy(xa_mac_mat_is_wild_p(al_head(row), stbl))) {
    return xa_mac_mat_row_wild_p(al_tail(row), stbl);
  } else {
    return nullptr;
  }
}

/// Reports whether a pattern matrix contains an all-wildcard row that satisfies exhaustiveness.
[[nodiscard]] AlVal xa_mac_mat_any_wild_row_p(auto rows, auto stbl) {
  if (al_is_null(rows)) {
    return nullptr;
  } else if (al_truthy(xa_mac_mat_row_wild_p(al_head(rows), stbl))) {
    return true;
  } else {
    return xa_mac_mat_any_wild_row_p(al_tail(rows), stbl);
  }
}

/// Builds `n` `_` wildcards used when specializing a wildcard cell for an `n`-ary ADT constructor.
[[nodiscard]] AlVal xa_mac_mat_mk_wilds(auto n, auto acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    return xa_mac_mat_mk_wilds((n - int64_t{1}), al_cons(al_sym("_"), acc));
  }
}

/// Replaces column `c` in a pattern-matrix row with a subpattern list during specialization or `or` expansion.
[[nodiscard]] AlVal xa_mac_mat_replace_col(auto row, auto c, auto sub, auto acc) {
  if (al_is_null(row)) {
    return al_reverse(acc);
  } else if (al_equal(c, int64_t{0})) {
    return xa_mac_mat_replace_col(al_tail(row), (c - int64_t{1}), sub, xa_rev_prepend(sub, acc));
  } else {
    return xa_mac_mat_replace_col(al_tail(row), (c - int64_t{1}), sub, al_cons(al_head(row), acc));
  }
}

/// Flattens nested `(or ...)` patterns in a matrix cell into a flat list of alternatives.
[[nodiscard]] AlVal xa_mac_mat_flat_ors(auto stk, auto acc) {
  if (al_is_null(stk)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_pair(p) &&
      al_is_sym(al_head(p)) &&
      al_equal(al_string_downcase(al_str(al_head(p))), "or")) {
      return xa_mac_mat_flat_ors(xa_append_fast(al_tail(p), rem), acc);
    } else {
      return xa_mac_mat_flat_ors(rem, al_cons(p, acc));
    }
  }
}

/// Duplicates a pattern-matrix row once per flattened `or`-alternative at column `c`.
[[nodiscard]] AlVal xa_mac_mat_expand_col_alts(auto row, auto c, auto alts, auto acc) {
  if (al_is_null(alts)) {
    return acc;
  } else {
    return xa_mac_mat_expand_col_alts(
      row,
      c,
      al_tail(alts),
      al_cons(xa_mac_mat_replace_col(row, c, al_list(al_head(alts)), nullptr), acc)
    );
  }
}

/// Expands all `or`-patterns in column `c` across a pattern matrix prior to constructor specialization.
[[nodiscard]] AlVal xa_mac_mat_expand_col_rows(auto rows, auto c, auto acc) {
  if (al_is_null(rows)) {
    return al_reverse(acc);
  } else {
    const auto row = al_head(rows);
    const auto pc = al_nth(c, row);
    if (al_is_pair(pc) &&
      al_is_sym(al_head(pc)) &&
      al_equal(al_string_downcase(al_str(al_head(pc))), "or")) {
      const auto alts = xa_mac_mat_flat_ors(al_tail(pc), nullptr);
      return xa_mac_mat_expand_col_rows(
        al_tail(rows),
        c,
        xa_mac_mat_expand_col_alts(row, c, al_reverse(alts), acc)
      );
    } else {
      return xa_mac_mat_expand_col_rows(al_tail(rows), c, al_cons(row, acc));
    }
  }
}

/// Checks whether column `c` of a pattern matrix contains at least one non-wildcard constructor.
[[nodiscard]] AlVal xa_mac_mat_col_has_nonwild_p(auto rows, auto c, auto stbl) {
  if (al_is_null(rows)) {
    return nullptr;
  } else if (al_truthy(xa_mac_mat_is_wild_p(al_nth(c, al_head(rows)), stbl))) {
    return xa_mac_mat_col_has_nonwild_p(al_tail(rows), c, stbl);
  } else {
    return true;
  }
}

/// Picks the leftmost column with a non-wildcard pattern for Maranget matrix splitting (or `-1` if all wild).
[[nodiscard]] AlVal xa_mac_mat_find_col(auto rows, auto c, auto ncols, auto stbl) {
  if (c >= ncols) {
    return int64_t{-1};
  } else if (al_truthy(xa_mac_mat_col_has_nonwild_p(rows, c, stbl))) {
    return c;
  } else {
    return xa_mac_mat_find_col(rows, (c + int64_t{1}), ncols, stbl);
  }
}

/// Tests whether a name is an explicit type parameter of the enclosing function (`(def (name tp ...) ...)`), recorded
/// under "__fn_tparams" in the definition-scoped macro table.
[[nodiscard]] AlVal xa_mac_fn_tparam_p(auto s, auto stbl) {
  const auto h = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return xa_avl_get("__fn_tparams", stbl); });
  if (al_is_null(h)) {
    return nullptr;
  } else {
    return (!(al_is_null(xa_sb_has_p(s, al_tail(h)))));
  }
}

/// Resolves an instantiated raw (or normalized "struct:") column type to `(data-record . type-args)` for a declared
/// ADT; type variables, builtins, structs and unknown instantiations (0) yield nil, an open domain.
[[nodiscard]] AlVal xa_mac_mat_resolve(auto rt, auto stbl) {
  if (al_is_null(rt)) {
    return nullptr;
  } else if (al_is_sym(rt)) {
    const auto s = al_string_downcase(al_str(rt));
    if (al_truthy(xa_all_tparams_type_p(s, stbl, nullptr)) ||
      al_truthy(xa_mac_fn_tparam_p(s, stbl))) {
      return nullptr;
    } else {
      const auto d = xa_sb_get_val(al_cat("__data_type:", s), stbl);
      if (al_is_null(d)) {
        return nullptr;
      } else {
        return al_cons(d, nullptr);
      }
    }
  } else if (al_is_pair(rt) &&
    al_is_sym(al_head(rt)) &&
    (!al_is_null(al_head(rt))) &&
    al_truthy(xa_proper_list_p(rt))) {
    const auto d = xa_sb_get_val(al_cat("__data_type:", al_string_downcase(al_str(al_head(rt)))), stbl);
    if (al_is_null(d)) {
      return nullptr;
    } else {
      return al_cons(d, al_tail(rt));
    }
  } else if (al_truthy(xa_typ_is_struct_p(rt))) {
    const auto d = xa_sb_get_val(al_cat("__data_type:", al_sub(rt, int64_t{7}, al_len(rt))), stbl);
    if (al_is_null(d)) {
      return nullptr;
    } else {
      return al_cons(d, nullptr);
    }
  } else {
    return nullptr;
  }
}

/// Returns the type argument bound to the ADT type parameter `s` (0 when the instantiation is unknown), or
/// `rt` unchanged when `s` is not one of the ADT's parameters.
[[nodiscard]] AlVal xa_mac_mat_targ_for(auto s, auto rt, auto tps, auto targs) {
  if (al_is_null(tps)) {
    return rt;
  } else if (al_equal(s, al_head(tps))) {
    if (al_is_pair(targs)) {
      return al_head(targs);
    } else {
      return int64_t{0};
    }
  } else {
    return xa_mac_mat_targ_for(
      s,
      rt,
      al_tail(tps),
      al_if(al_is_pair(targs), [&]() { return al_tail(targs); }, [&]() { return nullptr; })
    );
  }
}

/// Explicit-stack substitution of an ADT's type parameters inside a raw field type, so nested generic fields
/// carry the scrutinee's instantiation (an unknown parameter becomes 0, an open domain).
[[nodiscard]] AlVal xa_mac_mat_subst_eval(auto rt, auto tps, auto targs, auto kstk) {
  if (al_is_sym(rt) && (!al_is_null(rt))) {
    return xa_mac_mat_subst_cont(
      xa_mac_mat_targ_for(al_string_downcase(al_str(rt)), rt, tps, targs),
      tps,
      targs,
      kstk
    );
  } else if (al_is_pair(rt) && al_is_pair(al_tail(rt)) && al_truthy(xa_proper_list_p(rt))) {
    return xa_mac_mat_subst_eval(
      al_head(al_tail(rt)),
      tps,
      targs,
      al_cons(al_list(al_head(rt), nullptr, al_tail(al_tail(rt))), kstk)
    );
  } else {
    return xa_mac_mat_subst_cont(rt, tps, targs, kstk);
  }
}

/// Continuation step of `xa-mac-mat-subst-eval` rebuilding substituted `(Head arg...)` type applications.
[[nodiscard]] AlVal xa_mac_mat_subst_cont(auto val, auto tps, auto targs, auto kstk) {
  if (al_is_null(kstk)) {
    return val;
  } else {
    const auto fr = al_head(kstk);
    const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
    const auto todo = al_nth(int64_t{2}, fr);
    if (al_is_null(todo)) {
      return xa_mac_mat_subst_cont(
        al_cons(al_nth(int64_t{0}, fr), al_reverse(ndone)),
        tps,
        targs,
        al_tail(kstk)
      );
    } else {
      return xa_mac_mat_subst_eval(
        al_head(todo),
        tps,
        targs,
        al_cons(al_list(al_nth(int64_t{0}, fr), ndone, al_tail(todo)), al_tail(kstk))
      );
    }
  }
}

/// Instantiates a variant's field domains for the exhaustiveness matrix from its raw field types under the
/// column's type arguments, falling back to the normalized field type when no raw type was recorded.
[[nodiscard]] AlVal xa_mac_mat_field_domains(auto types, auto raw, auto tps, auto targs, auto acc) {
  if (al_is_null(types)) {
    return al_reverse(acc);
  } else {
    return xa_mac_mat_field_domains(
      al_tail(types),
      al_if(al_is_pair(raw), [&]() { return al_tail(raw); }, [&]() { return nullptr; }),
      tps,
      targs,
      al_cons(al_if(al_is_pair(raw), [&]() { return xa_mac_mat_subst_eval(al_head(raw), tps, targs, nullptr); }, [&]() { return al_head(types); }), acc)
    );
  }
}

/// Specializes a pattern matrix on column `c` for one ADT variant, keeping matching rows and expanding wildcards.
[[nodiscard]] AlVal xa_mac_mat_spec_rows(auto rows, auto c, auto vname, auto varity, auto stbl, auto acc) {
  if (al_is_null(rows)) {
    return al_reverse(acc);
  } else {
    const auto row = al_head(rows);
    const auto pc = al_nth(c, row);
    if (al_truthy(xa_mac_mat_is_wild_p(pc, stbl))) {
      const auto nr = xa_mac_mat_replace_col(row, c, xa_mac_mat_mk_wilds(varity, nullptr), nullptr);
      return xa_mac_mat_spec_rows(al_tail(rows), c, vname, varity, stbl, al_cons(nr, acc));
    } else if (al_truthy(vname) &&
      al_is_pair(pc) &&
      al_is_sym(al_head(pc)) &&
      al_equal(al_string_downcase(al_str(al_head(pc))), vname) &&
      al_equal(xa_list_len(al_tail(pc)), varity)) {
      const auto nr = xa_mac_mat_replace_col(row, c, al_tail(pc), nullptr);
      return xa_mac_mat_spec_rows(al_tail(rows), c, vname, varity, stbl, al_cons(nr, acc));
    } else if (al_truthy(vname) &&
      al_is_sym(pc) &&
      al_equal(al_string_downcase(al_str(pc)), vname) &&
      al_equal(varity, int64_t{0})) {
      const auto nr = xa_mac_mat_replace_col(row, c, nullptr, nullptr);
      return xa_mac_mat_spec_rows(al_tail(rows), c, vname, varity, stbl, al_cons(nr, acc));
    } else {
      return xa_mac_mat_spec_rows(al_tail(rows), c, vname, varity, stbl, acc);
    }
  }
}

/// Pushes each constructor's specialized rows with the corresponding field types.
[[nodiscard]] AlVal xa_mac_mat_push_vmeta(auto vmeta, auto drec, auto targs, auto rows, auto types, auto c, auto stbl, auto work) {
  if (al_is_null(vmeta)) {
    return work;
  } else {
    const auto vent = al_head(vmeta);
    const auto raw = al_tail(al_assoc(al_head(vent), al_nth(int64_t{5}, drec)));
    const auto fields = xa_mac_mat_field_domains(
      al_nth(int64_t{3}, vent),
      raw,
      al_nth(int64_t{4}, drec),
      targs,
      nullptr
    );
    const auto srows = xa_mac_mat_spec_rows(rows, c, al_head(vent), xa_list_len(fields), stbl, nullptr);
    const auto stypes = xa_mac_mat_replace_col(types, c, fields, nullptr);
    return xa_mac_mat_push_vmeta(
      al_tail(vmeta),
      drec,
      targs,
      rows,
      types,
      c,
      stbl,
      al_cons(al_cons(srows, stypes), work)
    );
  }
}

/// Proves nested ADT coverage over declared field domains using a pattern-matrix worklist.
[[nodiscard]] AlVal xa_mac_mat_exhaust_loop(auto work, auto stbl) {
  if (al_is_null(work)) {
    return true;
  } else {
    const auto rows = al_head(al_head(work));
    const auto types = al_tail(al_head(work));
    const auto rem = al_tail(work);
    if (al_is_null(rows)) {
      return nullptr;
    } else if (al_truthy(xa_mac_mat_any_wild_row_p(rows, stbl))) {
      return xa_mac_mat_exhaust_loop(rem, stbl);
    } else {
      const auto c = xa_mac_mat_find_col(rows, int64_t{0}, xa_list_len(types), stbl);
      const auto erows = xa_mac_mat_expand_col_rows(rows, c, nullptr);
      const auto dr = xa_mac_mat_resolve(al_nth(c, types), stbl);
      if (al_truthy(dr)) {
        return xa_mac_mat_exhaust_loop(
          xa_mac_mat_push_vmeta(
            al_nth(int64_t{2}, al_head(dr)),
            al_head(dr),
            al_tail(dr),
            erows,
            types,
            c,
            stbl,
            rem
          ),
          stbl
        );
      } else {
        const auto defaults = xa_mac_mat_spec_rows(erows, c, nullptr, int64_t{0}, stbl, nullptr);
        const auto stypes = xa_mac_mat_replace_col(types, c, nullptr, nullptr);
        return xa_mac_mat_exhaust_loop(al_cons(al_cons(defaults, stypes), rem), stbl);
      }
    }
  }
}

/// Gathers unguarded field-pattern rows for one ADT variant to prove exhaustiveness of nested subpatterns.
[[nodiscard]] AlVal xa_mac_adt_ung_vrows(auto scls, auto vn, auto acc) {
  if (al_is_null(scls)) {
    return al_reverse(acc);
  } else {
    const auto scl = al_head(scls);
    if (al_truthy(al_nth(int64_t{1}, scl))) {
      return xa_mac_adt_ung_vrows(al_tail(scls), vn, acc);
    } else {
      const auto subs = xa_mac_adt_collect_subs(al_list(scl), vn, nullptr);
      return xa_mac_adt_ung_vrows(al_tail(scls), vn, xa_mac_adt_ung_subs_rows(subs, acc));
    }
  }
}

/// Extracts field-pattern lists from collected unguarded variant sub-clauses into pattern-matrix rows.
[[nodiscard]] AlVal xa_mac_adt_ung_subs_rows(auto subs, auto acc) {
  if (al_is_null(subs)) {
    return acc;
  } else {
    return xa_mac_adt_ung_subs_rows(al_tail(subs), al_cons(al_nth(int64_t{0}, al_head(subs)), acc));
  }
}

/// Declared raw type of a scrutinee naming a typed, never-rebound parameter of the enclosing definition (see
/// `xa-mac-def-scope-stbl`), or nil.
[[nodiscard]] AlVal xa_mac_scrut_rawt(auto scrut, auto stbl) {
  const auto pm = al_if((al_is_sym(scrut) && (!al_is_null(scrut))), [&]() { return xa_sb_get_val(" ?mtparams", stbl); }, [&]() { return nullptr; });
  if (al_is_null(pm)) {
    return nullptr;
  } else {
    return xa_sb_get_val(al_string_downcase(al_str(scrut)), pm);
  }
}

/// Finds the declared type arguments of a scrutinee naming a typed, never-rebound parameter of the enclosing
/// definition (see `xa-mac-def-scope-stbl`) whose type is the matched ADT; nil leaves type parameters open.
[[nodiscard]] AlVal xa_mac_scrut_targs(auto scrut, auto tname, auto stbl) {
  const auto pm = al_if((al_is_sym(scrut) && (!al_is_null(scrut))), [&]() { return xa_sb_get_val(" ?mtparams", stbl); }, [&]() { return nullptr; });
  if (al_is_null(pm)) {
    return nullptr;
  } else {
    const auto rt = xa_sb_get_val(al_string_downcase(al_str(scrut)), pm);
    if (al_is_pair(rt) &&
      al_is_sym(al_head(rt)) &&
      (!al_is_null(al_head(rt))) &&
      al_equal(al_string_downcase(al_str(al_head(rt))), tname)) {
      return al_tail(rt);
    } else {
      return nullptr;
    }
  }
}

/// Enforces ADT match exhaustiveness across all declared variants via direct hits or Maranget matrix solving.
/// `targs` are the scrutinee's declared type arguments (nil when unknown, leaving type-parameter fields open).
[[nodiscard]] AlVal xa_mac_adt_check_exhaust(auto vmeta, auto seen, auto tname, auto scls, auto targs, auto stbl) {
  if (al_is_null(vmeta)) {
    return true;
  } else {
    const auto vn = al_head(al_head(vmeta));
    if (!(al_is_null(xa_sb_has_p(vn, seen)))) {
      return xa_mac_adt_check_exhaust(al_tail(vmeta), seen, tname, scls, targs, stbl);
    } else {
      const auto rows = xa_mac_adt_ung_vrows(scls, vn, nullptr);
      const auto drec = xa_sb_get_val(al_cat("__data_type:", tname), stbl);
      const auto raw = al_tail(al_assoc(vn, al_nth(int64_t{5}, drec)));
      const auto types = xa_mac_mat_field_domains(
        al_nth(int64_t{3}, al_head(vmeta)),
        raw,
        al_nth(int64_t{4}, drec),
        targs,
        nullptr
      );
      if ((!al_is_null(rows)) &&
        al_truthy(xa_mac_mat_exhaust_loop(al_list(al_cons(rows, types)), stbl))) {
        return xa_mac_adt_check_exhaust(al_tail(vmeta), seen, tname, scls, targs, stbl);
      } else {
        throw std::runtime_error(al_str(al_cat("Non-exhaustive match on ", al_cat(tname, al_cat(": missing variant ", vn)))));
      }
    }
  }
}

/// Validates ADT `or`-pattern branches for variant membership, field arity, duplicates, and wildcard mixing.
[[nodiscard]] AlVal xa_mac_adt_or_check2(auto stk, auto tname, auto stbl, auto hasg, auto preseen, auto seen, auto seenpats, auto owild, auto ohasvar) {
  if (al_is_null(stk)) {
    return al_list(seen, seenpats, owild, ohasvar);
  } else {
    const auto p = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_null(p) || (al_is_sym(p) && al_equal(al_string_downcase(al_str(p)), "nil"))) {
      throw std::runtime_error(al_str("Match error: invalid nil pattern in data match"));
    } else if (al_is_pair(p) && al_is_sym(al_head(p))) {
      const auto hn = al_string_downcase(al_str(al_head(p)));
      const auto fargs = al_tail(p);
      if (al_is_null(xa_mac_proper_list_p(fargs))) {
        throw std::runtime_error(al_str("Match error: invalid pattern list in data match"));
      } else if (al_equal(hn, "or")) {
        if (al_is_null(fargs)) {
          throw std::runtime_error(al_str("Match error: empty or-pattern in data match"));
        } else {
          return xa_mac_adt_or_check2(
            xa_append_fast(fargs, rem),
            tname,
            stbl,
            hasg,
            preseen,
            seen,
            seenpats,
            owild,
            ohasvar
          );
        }
      } else {
        const auto vhit = xa_avl_get(al_cat("__data_var:", hn), stbl);
        if (al_is_null(vhit)) {
          throw std::runtime_error(al_str(al_cat("Match error: unknown variant ", hn)));
        } else {
          const auto vrec = al_tail(vhit);
          const auto vtname = al_head(vrec);
          if (!(al_equal(vtname, tname))) {
            throw std::runtime_error(al_str(al_cat("Match error: variant ", al_cat(hn, al_cat(" does not belong to data type ", tname)))));
          } else {
            const auto exp_ = xa_list_len(al_nth(int64_t{3}, vrec));
            const auto got = xa_list_len(fargs);
            if (!(al_equal(got, exp_))) {
              throw std::runtime_error(al_str(al_cat("Match error: variant ", al_cat(hn, al_cat(" expects ", al_cat(al_str(exp_), al_cat(" fields, got ", al_str(got))))))));
            } else if (!(al_is_null(xa_sb_has_p(hn, preseen)))) {
              throw std::runtime_error(al_str(al_cat("Match error: duplicate pattern for variant ", hn)));
            } else if (al_is_null(hasg) && al_truthy(xa_mac_adt_pat_in_list_p(p, seenpats))) {
              throw std::runtime_error(al_str(al_cat("Match error: duplicate pattern for variant ", hn)));
            } else {
              const auto nseen = al_if((al_is_null(hasg) && al_truthy(xa_mac_adt_simple_fields_p(fargs, stbl))), [&]() { return xa_avl_put(hn, true, seen); }, [&]() { return seen; });
              const auto nspats = al_if(al_truthy(hasg), [&]() { return seenpats; }, [&]() { return al_cons(p, seenpats); });
              return xa_mac_adt_or_check2(rem, tname, stbl, hasg, preseen, nseen, nspats, owild, true);
            }
          }
        }
      }
    } else if (al_is_sym(p)) {
      const auto sn = al_string_downcase(al_str(p));
      if (al_equal(sn, "t")) {
        return xa_mac_adt_or_check2(rem, tname, stbl, hasg, preseen, seen, seenpats, owild, ohasvar);
      } else {
        const auto vhit = xa_avl_get(al_cat("__data_var:", sn), stbl);
        if (al_is_null(vhit)) {
          return xa_mac_adt_or_check2(rem, tname, stbl, hasg, preseen, seen, seenpats, true, ohasvar);
        } else {
          const auto vrec = al_tail(vhit);
          const auto vtname = al_head(vrec);
          if (!(al_equal(vtname, tname))) {
            throw std::runtime_error(al_str(al_cat("Match error: variant ", al_cat(sn, al_cat(" does not belong to data type ", tname)))));
          } else {
            const auto exp_ = xa_list_len(al_nth(int64_t{3}, vrec));
            if (!(al_equal(exp_, int64_t{0}))) {
              throw std::runtime_error(al_str(al_cat("Match error: variant ", al_cat(sn, al_cat(" expects ", al_cat(al_str(exp_), " fields, got 0"))))));
            } else if (!(al_is_null(xa_sb_has_p(sn, preseen)))) {
              throw std::runtime_error(al_str(al_cat("Match error: duplicate pattern for variant ", sn)));
            } else if (al_is_null(hasg) && al_truthy(xa_mac_adt_pat_in_list_p(p, seenpats))) {
              throw std::runtime_error(al_str(al_cat("Match error: duplicate pattern for variant ", sn)));
            } else {
              const auto nseen = al_if(al_truthy(hasg), [&]() { return seen; }, [&]() { return xa_avl_put(sn, true, seen); });
              const auto nspats = al_if(al_truthy(hasg), [&]() { return seenpats; }, [&]() { return al_cons(p, seenpats); });
              return xa_mac_adt_or_check2(rem, tname, stbl, hasg, preseen, nseen, nspats, owild, true);
            }
          }
        }
      }
    } else {
      throw std::runtime_error(al_str("Match error: invalid pattern in data match"));
    }
  }
}

/// Validates ADT `match` clauses (forbidding `nil`, foreign variants, duplicates, unreachable arms) and
/// jump-table eligibility.
[[nodiscard]] AlVal xa_mac_adt_validate_scls(auto scls, auto tname, auto stbl, auto seen, auto seenpats, auto haswild, auto sawgwild, auto canjtbl) {
  if (al_is_null(scls)) {
    return al_list(seen, haswild, canjtbl);
  } else if (al_truthy(haswild)) {
    throw std::runtime_error(al_str("Match error: unreachable arm after wildcard"));
  } else {
    const auto scl = al_head(scls);
    const auto pat = al_nth(int64_t{0}, scl);
    const auto hasg = al_nth(int64_t{1}, scl);
    if (al_is_null(pat) || (al_is_sym(pat) && al_equal(al_string_downcase(al_str(pat)), "nil"))) {
      throw std::runtime_error(al_str("Match error: invalid nil pattern in data match"));
    } else if (al_is_pair(pat) && al_is_sym(al_head(pat))) {
      const auto hn = al_string_downcase(al_str(al_head(pat)));
      const auto fargs = al_tail(pat);
      if (al_is_null(xa_mac_proper_list_p(fargs))) {
        throw std::runtime_error(al_str("Match error: invalid pattern list in data match"));
      } else if (al_equal(hn, "or")) {
        if (al_is_null(fargs)) {
          throw std::runtime_error(al_str("Match error: empty or-pattern in data match"));
        } else {
          const auto ores = xa_mac_adt_or_check2(fargs, tname, stbl, hasg, seen, seen, seenpats, nullptr, nullptr);
          const auto nseen = al_nth(int64_t{0}, ores);
          const auto nseenpats = al_nth(int64_t{1}, ores);
          const auto owild = al_nth(int64_t{2}, ores);
          const auto ohasvar = al_nth(int64_t{3}, ores);
          const auto nj = al_if((al_truthy(sawgwild) || (al_truthy(owild) && al_truthy(ohasvar))), [&]() { return nullptr; }, [&]() { return canjtbl; });
          const auto nsgw = al_or(sawgwild, [&]() -> AlVal { return al_and(hasg, [&]() -> AlVal { return owild; }); });
          const auto nhw = al_if((al_is_null(hasg) && al_truthy(owild)), [&]() { return true; }, [&]() { return haswild; });
          return xa_mac_adt_validate_scls(al_tail(scls), tname, stbl, nseen, nseenpats, nhw, nsgw, nj);
        }
      } else {
        const auto vhit = xa_avl_get(al_cat("__data_var:", hn), stbl);
        if (al_is_null(vhit)) {
          throw std::runtime_error(al_str(al_cat("Match error: unknown variant ", hn)));
        } else {
          const auto vrec = al_tail(vhit);
          const auto vtname = al_head(vrec);
          if (!(al_equal(vtname, tname))) {
            throw std::runtime_error(al_str(al_cat("Match error: variant ", al_cat(hn, al_cat(" does not belong to data type ", tname)))));
          } else {
            const auto exp_ = xa_list_len(al_nth(int64_t{3}, vrec));
            const auto got = xa_list_len(fargs);
            if (!(al_equal(got, exp_))) {
              throw std::runtime_error(al_str(al_cat("Match error: variant ", al_cat(hn, al_cat(" expects ", al_cat(al_str(exp_), al_cat(" fields, got ", al_str(got))))))));
            } else if (!(al_is_null(xa_sb_has_p(hn, seen)))) {
              throw std::runtime_error(al_str(al_cat("Match error: duplicate pattern for variant ", hn)));
            } else if (al_is_null(hasg) && al_truthy(xa_mac_adt_pat_in_list_p(pat, seenpats))) {
              throw std::runtime_error(al_str(al_cat("Match error: duplicate pattern for variant ", hn)));
            } else {
              const auto nj = al_if(al_truthy(sawgwild), [&]() { return nullptr; }, [&]() { return canjtbl; });
              const auto nseen = al_if((al_is_null(hasg) && al_truthy(xa_mac_adt_simple_fields_p(fargs, stbl))), [&]() { return xa_avl_put(hn, true, seen); }, [&]() { return seen; });
              const auto nspats = al_if(al_truthy(hasg), [&]() { return seenpats; }, [&]() { return al_cons(pat, seenpats); });
              return xa_mac_adt_validate_scls(
                al_tail(scls),
                tname,
                stbl,
                nseen,
                nspats,
                haswild,
                sawgwild,
                nj
              );
            }
          }
        }
      }
    } else if (al_is_sym(pat)) {
      const auto sn = al_string_downcase(al_str(pat));
      if (al_equal(sn, "_") || al_equal(sn, "else") || al_equal(sn, "t")) {
        if (al_truthy(hasg)) {
          return xa_mac_adt_validate_scls(
            al_tail(scls),
            tname,
            stbl,
            seen,
            seenpats,
            haswild,
            true,
            canjtbl
          );
        } else {
          return xa_mac_adt_validate_scls(
            al_tail(scls),
            tname,
            stbl,
            seen,
            seenpats,
            true,
            sawgwild,
            canjtbl
          );
        }
      } else {
        const auto vhit = xa_avl_get(al_cat("__data_var:", sn), stbl);
        if (al_is_null(vhit)) {
          if (al_truthy(hasg)) {
            return xa_mac_adt_validate_scls(
              al_tail(scls),
              tname,
              stbl,
              seen,
              seenpats,
              haswild,
              true,
              canjtbl
            );
          } else {
            return xa_mac_adt_validate_scls(
              al_tail(scls),
              tname,
              stbl,
              seen,
              seenpats,
              true,
              sawgwild,
              canjtbl
            );
          }
        } else {
          const auto vrec = al_tail(vhit);
          const auto vtname = al_head(vrec);
          if (!(al_equal(vtname, tname))) {
            throw std::runtime_error(al_str(al_cat("Match error: variant ", al_cat(sn, al_cat(" does not belong to data type ", tname)))));
          } else {
            const auto exp_ = xa_list_len(al_nth(int64_t{3}, vrec));
            if (!(al_equal(exp_, int64_t{0}))) {
              throw std::runtime_error(al_str(al_cat("Match error: variant ", al_cat(sn, al_cat(" expects ", al_cat(al_str(exp_), " fields, got 0"))))));
            } else if (!(al_is_null(xa_sb_has_p(sn, seen)))) {
              throw std::runtime_error(al_str(al_cat("Match error: duplicate pattern for variant ", sn)));
            } else if (al_is_null(hasg) && al_truthy(xa_mac_adt_pat_in_list_p(pat, seenpats))) {
              throw std::runtime_error(al_str(al_cat("Match error: duplicate pattern for variant ", sn)));
            } else {
              const auto nj = al_if(al_truthy(sawgwild), [&]() { return nullptr; }, [&]() { return canjtbl; });
              const auto nseen = al_if(al_truthy(hasg), [&]() { return seen; }, [&]() { return xa_avl_put(sn, true, seen); });
              const auto nspats = al_if(al_truthy(hasg), [&]() { return seenpats; }, [&]() { return al_cons(pat, seenpats); });
              return xa_mac_adt_validate_scls(
                al_tail(scls),
                tname,
                stbl,
                nseen,
                nspats,
                haswild,
                sawgwild,
                nj
              );
            }
          }
        }
      }
    } else {
      throw std::runtime_error(al_str("Match error: invalid pattern in data match"));
    }
  }
}

/// Checks whether a top-level ADT pattern (or any `or` branch inside it) acts as a wildcard catch-all.
[[nodiscard]] AlVal xa_mac_adt_pat_has_wild_loop(auto stk, auto stbl) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto p = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(p)) {
      const auto sn = al_string_downcase(al_str(p));
      if (al_equal(sn, "_") ||
        al_equal(sn, "else") ||
        al_equal(sn, "t") ||
        al_is_null(xa_sb_has_p(al_cat("__data_var:", sn), stbl))) {
        return true;
      } else {
        return xa_mac_adt_pat_has_wild_loop(rem, stbl);
      }
    } else if (al_is_pair(p) &&
      al_is_sym(al_head(p)) &&
      al_equal(al_string_downcase(al_str(al_head(p))), "or")) {
      return xa_mac_adt_pat_has_wild_loop(xa_append_fast(al_tail(p), rem), stbl);
    } else {
      return xa_mac_adt_pat_has_wild_loop(rem, stbl);
    }
  }
}

/// Splits ADT `match` clauses at the first wildcard into leading variant arms (for `case`) and trailing fallbacks.
[[nodiscard]] AlVal xa_mac_adt_split_wilds(auto scls, auto stbl, auto vacc) {
  if (al_is_null(scls)) {
    return al_cons(al_reverse(vacc), nullptr);
  } else {
    const auto scl = al_head(scls);
    if (al_truthy(xa_mac_adt_pat_has_wild_loop(al_list(al_nth(int64_t{0}, scl)), stbl))) {
      return al_cons(al_reverse(vacc), scls);
    } else {
      return xa_mac_adt_split_wilds(al_tail(scls), stbl, al_cons(scl, vacc));
    }
  }
}

/// Flattens an `or`-pattern in an ADT arm and extracts field sub-clauses belonging to one variant.
[[nodiscard]] AlVal xa_mac_adt_collect_sub_or(auto alts, auto vname, auto hasg, auto guard, auto body, auto acc) {
  if (al_is_null(alts)) {
    return acc;
  } else {
    const auto p = al_head(alts);
    if (al_is_pair(p) &&
      al_is_sym(al_head(p)) &&
      al_equal(al_string_downcase(al_str(al_head(p))), "or")) {
      return xa_mac_adt_collect_sub_or(
        xa_append_fast(al_tail(p), al_tail(alts)),
        vname,
        hasg,
        guard,
        body,
        acc
      );
    } else if (al_is_pair(p) &&
      al_is_sym(al_head(p)) &&
      al_equal(al_string_downcase(al_str(al_head(p))), vname)) {
      return xa_mac_adt_collect_sub_or(
        al_tail(alts),
        vname,
        hasg,
        guard,
        body,
        al_cons(al_list(al_tail(p), hasg, guard, body), acc)
      );
    } else if (al_is_sym(p) && al_equal(al_string_downcase(al_str(p)), vname)) {
      return xa_mac_adt_collect_sub_or(
        al_tail(alts),
        vname,
        hasg,
        guard,
        body,
        al_cons(al_list(nullptr, hasg, guard, body), acc)
      );
    } else {
      return xa_mac_adt_collect_sub_or(al_tail(alts), vname, hasg, guard, body, acc);
    }
  }
}

/// Collects all variant-prefix sub-clauses matching a specific ADT variant name.
[[nodiscard]] AlVal xa_mac_adt_collect_subs(auto vcls, auto vname, auto acc) {
  if (al_is_null(vcls)) {
    return al_reverse(acc);
  } else {
    const auto scl = al_head(vcls);
    const auto pat = al_nth(int64_t{0}, scl);
    const auto hasg = al_nth(int64_t{1}, scl);
    const auto guard = al_nth(int64_t{2}, scl);
    const auto body = al_nth(int64_t{3}, scl);
    if (al_is_pair(pat) && al_is_sym(al_head(pat))) {
      const auto hn = al_string_downcase(al_str(al_head(pat)));
      if (al_equal(hn, "or")) {
        return xa_mac_adt_collect_subs(
          al_tail(vcls),
          vname,
          xa_mac_adt_collect_sub_or(al_tail(pat), vname, hasg, guard, body, acc)
        );
      } else if (al_equal(hn, vname)) {
        return xa_mac_adt_collect_subs(
          al_tail(vcls),
          vname,
          al_cons(al_list(al_tail(pat), hasg, guard, body), acc)
        );
      } else {
        return xa_mac_adt_collect_subs(al_tail(vcls), vname, acc);
      }
    } else if (al_is_sym(pat) && al_equal(al_string_downcase(al_str(pat)), vname)) {
      return xa_mac_adt_collect_subs(
        al_tail(vcls),
        vname,
        al_cons(al_list(nullptr, hasg, guard, body), acc)
      );
    } else {
      return xa_mac_adt_collect_subs(al_tail(vcls), vname, acc);
    }
  }
}

/// Compiles conjunctive field-pattern predicates for an ADT variant arm over `__xa_b_vec-ref` slots starting at 1.
[[nodiscard]] AlVal xa_mac_adt_fields_eval(auto fargs, auto vsym, auto idx, auto stbl, auto gid, auto tests) {
  if (al_is_null(fargs)) {
    return al_cons(xa_mac_mk_and(al_reverse(tests)), gid);
  } else {
    const auto tr = xa_mac_pt_eval(
      al_head(fargs),
      al_list(al_sym("__xa_b_vec-ref"), vsym, idx),
      true,
      nullptr,
      stbl,
      gid
    );
    const auto ntests = al_if(al_eq(al_head(tr), true), [&]() { return tests; }, [&]() { return al_cons(al_head(tr), tests); });
    return xa_mac_adt_fields_eval(
      al_tail(fargs),
      vsym,
      (idx + int64_t{1}),
      stbl,
      al_tail(tr),
      ntests
    );
  }
}

/// Pushes variable-bearing ADT field subpatterns onto the binding worklist paired with typed field reads.
[[nodiscard]] AlVal xa_mac_adt_fields_push(auto fargs, auto vsym, auto idx, auto vname, auto stbl, auto stk) {
  if (al_is_null(fargs)) {
    return stk;
  } else {
    const auto fa = al_head(fargs);
    const auto nstk = al_if(al_truthy(xa_mac_pat_has_vars_p(fa)), [&]() { return al_cons(al_cons(fa, xa_mac_adt_fld_proj(vsym, idx, vname, stbl)), stk); }, [&]() { return stk; });
    return xa_mac_adt_fields_push(al_tail(fargs), vsym, (idx + int64_t{1}), vname, stbl, nstk);
  }
}

/// Extracts `let*` variable bindings for all fields of the matched ADT variant that `xa-mac-adt-build-arms`
/// records under `" ?mvar"`.
[[nodiscard]] AlVal xa_mac_adt_fields_bnds(auto fargs, auto vsym, auto stbl, auto gid) {
  const auto stk = al_reverse(xa_mac_adt_fields_push(
    fargs,
    vsym,
    int64_t{1},
    xa_sb_get_val(" ?mvar", stbl),
    stbl,
    nullptr
  ));
  if (al_is_null(stk)) {
    return al_cons(nullptr, gid);
  } else {
    return xa_mac_pb_loop(stk, true, nullptr, stbl, gid);
  }
}

/// Checks whether any field pattern of an ADT variant arm contains a variable-bearing `or`-pattern.
[[nodiscard]] AlVal xa_mac_adt_fields_has_or_vars_p(auto fargs, auto stbl) {
  if (al_is_null(fargs)) {
    return nullptr;
  } else if (al_truthy(xa_mac_pat_has_or_vars_p(al_head(fargs), true, stbl))) {
    return true;
  } else {
    return xa_mac_adt_fields_has_or_vars_p(al_tail(fargs), stbl);
  }
}

/// Compiles one `or`-free ADT variant sub-clause (with optional `:when` guard) into a conditional branch.
[[nodiscard]] AlVal xa_mac_adt_sub_one_flat(auto fargs, auto hasg, auto guard, auto body, auto vsym, auto stbl, auto gid, auto next_acc) {
  const auto fr = xa_mac_adt_fields_eval(fargs, vsym, int64_t{1}, stbl, gid, nullptr);
  const auto tst = al_head(fr);
  const auto gid1 = al_tail(fr);
  const auto br = xa_mac_adt_fields_bnds(fargs, vsym, stbl, gid1);
  const auto bnds = al_head(br);
  const auto gid2 = al_tail(br);
  if (al_is_null(hasg)) {
    const auto bexpr = al_if(al_is_null(bnds), [&]() { return body; }, [&]() { return al_list(al_sym("let*"), bnds, body); });
    return al_cons(al_if(al_eq(tst, true), [&]() { return bexpr; }, [&]() { return al_list(al_sym("if"), tst, bexpr, next_acc); }), gid2);
  } else if (al_is_null(bnds)) {
    const auto ft = al_if(al_eq(tst, true), [&]() { return guard; }, [&]() { return al_list(al_sym("and"), tst, guard); });
    return al_cons(al_list(al_sym("if"), ft, body, next_acc), gid2);
  } else {
    const auto gc = al_list(al_sym("let*"), bnds, al_list(al_sym("if"), guard, true, nullptr));
    const auto ft = al_if(al_eq(tst, true), [&]() { return gc; }, [&]() { return al_list(al_sym("if"), tst, gc, nullptr); });
    const auto tb = al_list(al_sym("let*"), bnds, body);
    return al_cons(al_list(al_sym("if"), ft, tb, next_acc), gid2);
  }
}

/// Builds an `if` cascade over distributed ADT field-pattern disjuncts returning matched bindings on first hit.
[[nodiscard]] AlVal xa_mac_adt_sub_or_vals(auto rfpats, auto vsym, auto succ_vals, auto stbl, auto gid, auto acc) {
  if (al_is_null(rfpats)) {
    return al_cons(acc, gid);
  } else {
    const auto fa = al_head(rfpats);
    const auto fr = xa_mac_adt_fields_eval(fa, vsym, int64_t{1}, stbl, gid, nullptr);
    const auto tst = al_head(fr);
    const auto gid1 = al_tail(fr);
    const auto br = xa_mac_adt_fields_bnds(fa, vsym, stbl, gid1);
    const auto bnds = al_head(br);
    const auto gid2 = al_tail(br);
    const auto bexpr = al_if(al_is_null(bnds), [&]() { return succ_vals; }, [&]() { return al_list(al_sym("let*"), bnds, succ_vals); });
    const auto nacc = al_if(al_eq(tst, true), [&]() { return bexpr; }, [&]() { return al_list(al_sym("if"), tst, bexpr, acc); });
    return xa_mac_adt_sub_or_vals(al_tail(rfpats), vsym, succ_vals, stbl, gid2, nacc);
  }
}

/// Strips the temporary `__xa_flds` wrapper symbol from distributed ADT field-list disjuncts.
[[nodiscard]] AlVal xa_mac_adt_sub_disj_args(auto fdisjs, auto acc) {
  if (al_is_null(fdisjs)) {
    return al_reverse(acc);
  } else {
    return xa_mac_adt_sub_disj_args(al_tail(fdisjs), al_cons(al_tail(al_head(fdisjs)), acc));
  }
}

/// Lowers one ADT variant sub-clause, routing variable-bearing field `or`-patterns through `xa-mac-or-bind-once`.
[[nodiscard]] AlVal xa_mac_adt_sub_one(auto fargs, auto hasg, auto guard, auto body, auto vsym, auto stbl, auto gid, auto next_acc) {
  if (al_is_null(xa_mac_adt_fields_has_or_vars_p(fargs, stbl))) {
    return xa_mac_adt_sub_one_flat(fargs, hasg, guard, body, vsym, stbl, gid, next_acc);
  } else {
    const auto fpat = al_cons(al_sym("__xa_flds"), fargs);
    const auto fdisjs = xa_mac_adt_sub_disj_args(
      xa_mac_pat_dist_ors(al_list(fpat), nullptr, int64_t{0}),
      nullptr
    );
    const auto vnames = al_reverse(xa_mac_avl_vals_stk(
      al_list(xa_mac_pat_flat_vars_loop(fargs, true, stbl, nullptr)),
      nullptr
    ));
    return xa_mac_or_bind_once(
      fdisjs,
      vsym,
      true,
      vnames,
      hasg,
      guard,
      body,
      next_acc,
      stbl,
      gid,
      true
    );
  }
}

/// Bounded AST node counter. Walk each cdr spine directly and queue only nested pair heads.
[[nodiscard]] AlVal xa_mac_count_nodes_spine(auto e, auto stk, auto cnt, auto maxcnt) {
  if (cnt > maxcnt) {
    return cnt;
  } else if (!al_is_pair(e)) {
    return xa_mac_count_nodes_lim(stk, (cnt + int64_t{1}), maxcnt);
  } else if (al_is_pair(al_head(e))) {
    return xa_mac_count_nodes_spine(
      al_tail(e),
      al_cons(al_head(e), stk),
      (cnt + int64_t{1}),
      maxcnt
    );
  } else {
    return xa_mac_count_nodes_spine(al_tail(e), stk, (cnt + int64_t{2}), maxcnt);
  }
}

/// Bounded explicit-stack AST node counter used to short-circuit sandbox size checks.
[[nodiscard]] AlVal xa_mac_count_nodes_lim(auto stk, auto cnt, auto maxcnt) {
  if (al_is_null(stk)) {
    return cnt;
  } else if (cnt > maxcnt) {
    return cnt;
  } else {
    return xa_mac_count_nodes_spine(al_head(stk), al_tail(stk), cnt, maxcnt);
  }
}

/// Enforces the sandbox expansion size limit (`__sbx_nodelim`) to block exponential macro-expansion bombs.
[[nodiscard]] AlVal xa_mac_sbx_chk(auto expr, auto stbl) {
  const auto hit = xa_avl_get("__sbx_nodelim", stbl);
  if (al_is_null(hit)) {
    return true;
  } else {
    const auto lim = al_tail(hit);
    if (xa_mac_count_nodes_lim(al_list(expr), int64_t{0}, lim) > lim) {
      throw std::runtime_error(al_str("Sandbox error: expanded expression too large"));
    } else {
      return true;
    }
  }
}

/// Right-folds multiple sub-clauses for the same ADT variant into a fallback chain ending at `elsebody`.
[[nodiscard]] AlVal xa_mac_adt_subchain_loop(auto rsubs, auto vsym, auto stbl, auto gid, auto acc) {
  if (al_is_null(rsubs)) {
    return al_cons(acc, gid);
  } else {
    const auto sc = al_head(rsubs);
    const auto fargs = al_nth(int64_t{0}, sc);
    const auto hasg = al_nth(int64_t{1}, sc);
    const auto guard = al_nth(int64_t{2}, sc);
    const auto body = xa_mac_mk_progn(al_nth(int64_t{3}, sc));
    const auto sr = xa_mac_adt_sub_one(fargs, hasg, guard, body, vsym, stbl, gid, acc);
    [[maybe_unused]] const auto _chk = xa_mac_sbx_chk(al_head(sr), stbl);
    return xa_mac_adt_subchain_loop(al_tail(rsubs), vsym, stbl, al_tail(sr), al_head(sr));
  }
}

/// Emits `case` jump-table arms per ADT variant with runtime arity-corruption guards and fast direct `let` bindings.
[[nodiscard]] AlVal xa_mac_adt_build_arms(auto vmeta, auto vcls, auto vsym, auto stbl, auto elsebody, auto gid, auto arms) {
  if (al_is_null(vmeta)) {
    return al_cons(al_reverse(arms), gid);
  } else {
    const auto vent = al_head(vmeta);
    const auto vname = al_nth(int64_t{0}, vent);
    const auto tagk = al_nth(int64_t{1}, vent);
    const auto exp_ = xa_list_len(al_nth(int64_t{2}, vent));
    const auto subs = xa_mac_adt_collect_subs(vcls, vname, nullptr);
    if (al_is_null(subs)) {
      return xa_mac_adt_build_arms(al_tail(vmeta), vcls, vsym, stbl, elsebody, gid, arms);
    } else {
      const auto s0 = al_head(subs);
      if (al_is_null(al_tail(subs)) &&
        al_is_null(al_nth(int64_t{1}, s0)) &&
        al_truthy(xa_mac_adt_simple_fields_p(al_nth(int64_t{0}, s0), stbl))) {
        const auto bnds = xa_mac_adt_build_bnds(al_nth(int64_t{0}, s0), vsym, int64_t{1}, vname, stbl, nullptr);
        const auto bexpr = xa_mac_mk_progn(al_nth(int64_t{3}, s0));
        const auto armbody0 = al_if(al_is_null(bnds), [&]() { return bexpr; }, [&]() { return al_list(al_sym("let"), bnds, bexpr); });
        const auto armbody = al_list(
          al_sym("if"),
          al_list(
            al_sym("__xa_b_fx="),
            al_list(al_sym("__xa_b_vec-len"), vsym),
            (exp_ + int64_t{1})
          ),
          armbody0,
          al_list(al_sym("__xa_b_error"), "Match error: corrupted ADT arity")
        );
        const auto arm = al_list(al_list(tagk), armbody);
        return xa_mac_adt_build_arms(
          al_tail(vmeta),
          vcls,
          vsym,
          stbl,
          elsebody,
          gid,
          al_cons(arm, arms)
        );
      } else {
        const auto cr = xa_mac_adt_subchain_loop(
          al_reverse(subs),
          vsym,
          xa_avl_put(" ?mvar", vname, stbl),
          gid,
          elsebody
        );
        const auto armbody = al_list(
          al_sym("if"),
          al_list(
            al_sym("__xa_b_fx="),
            al_list(al_sym("__xa_b_vec-len"), vsym),
            (exp_ + int64_t{1})
          ),
          al_head(cr),
          al_list(al_sym("__xa_b_error"), "Match error: corrupted ADT arity")
        );
        const auto arm = al_list(al_list(tagk), armbody);
        return xa_mac_adt_build_arms(
          al_tail(vmeta),
          vcls,
          vsym,
          stbl,
          elsebody,
          al_tail(cr),
          al_cons(arm, arms)
        );
      }
    }
  }
}

/// Pushes `or`-pattern alternatives onto the duplicate-variable checker worklist, capping expansion at 64 branches.
[[nodiscard]] AlVal xa_mac_pat_dup_push_or(auto args, auto rem, auto seen, auto alts, auto brcnt) {
  if (al_is_null(args)) {
    return al_cons(alts, brcnt);
  } else {
    const auto nb = (brcnt + int64_t{1});
    if (nb > int64_t{64}) {
      throw std::runtime_error(al_str("Match error: pattern or-expansion limit exceeded"));
    } else {
      return xa_mac_pat_dup_push_or(
        al_tail(args),
        rem,
        seen,
        al_cons(al_cons(al_cons(al_head(args), rem), seen), alts),
        nb
      );
    }
  }
}

/// Explicit-stack checker verifying no match pattern binds the same variable twice along any `or` path.
[[nodiscard]] AlVal xa_mac_pat_dup_loop(auto stk, auto seen, auto alts, auto allow_adt, auto stbl, auto brcnt, auto orsteps, auto steps) {
  if (steps > int64_t{65536}) {
    throw std::runtime_error(al_str("Match pattern complexity limit exceeded"));
  } else {
    const auto nsteps = (steps + int64_t{1});
    if (al_is_null(stk)) {
      if (al_is_null(alts)) {
        return true;
      } else {
        const auto nx = al_head(alts);
        return xa_mac_pat_dup_loop(
          al_head(nx),
          al_tail(nx),
          al_tail(alts),
          allow_adt,
          stbl,
          brcnt,
          orsteps,
          nsteps
        );
      }
    } else {
      const auto p = al_head(stk);
      const auto rem = al_tail(stk);
      if (al_truthy([&]() -> AlVal {
        if (al_truthy(xa_mac_pat_is_var_p(p))) {
          if (al_truthy(allow_adt)) {
            return al_is_null(xa_sb_has_p(al_cat("__data_var:", al_string_downcase(al_str(p))), stbl));
          } else {
            return true;
          }
        } else {
          return nullptr;
        }
      }())) {
        const auto nm = al_str(p);
        const auto low = al_string_downcase(nm);
        if (!(al_is_null(xa_sb_has_p(low, seen)))) {
          throw std::runtime_error(al_str(al_cat("Match error: duplicate pattern variable ", nm)));
        } else {
          return xa_mac_pat_dup_loop(
            rem,
            xa_avl_put(low, true, seen),
            alts,
            allow_adt,
            stbl,
            brcnt,
            orsteps,
            nsteps
          );
        }
      } else if (al_is_null(al_is_pair(p))) {
        return xa_mac_pat_dup_loop(rem, seen, alts, allow_adt, stbl, brcnt, orsteps, nsteps);
      } else {
        const auto hd = al_head(p);
        if (al_is_null(al_is_sym(hd))) {
          return xa_mac_pat_dup_loop(rem, seen, alts, allow_adt, stbl, brcnt, orsteps, nsteps);
        } else {
          const auto hn = al_string_downcase(al_str(hd));
          if (al_is_null(xa_proper_list_p(al_tail(p)))) {
            throw std::runtime_error(al_str((al_equal(hn, "or") ? "match: invalid or pattern" : "match: invalid pattern list")));
          } else if (al_equal(hn, "quote")) {
            if (al_is_pair(al_tail(p)) && al_is_null(al_tail(al_tail(p)))) {
              return xa_mac_pat_dup_loop(rem, seen, alts, allow_adt, stbl, brcnt, orsteps, nsteps);
            } else {
              throw std::runtime_error(al_str("Match error: quote pattern expects 1 argument"));
            }
          } else if (al_equal(hn, "__xa_vec_lit")) {
            return xa_mac_pat_dup_loop(rem, seen, alts, allow_adt, stbl, brcnt, orsteps, nsteps);
          } else if (al_equal(hn, "or")) {
            const auto nos = (orsteps + int64_t{1});
            if (nos > int64_t{512}) {
              throw std::runtime_error(al_str("Match error: pattern or-expansion limit exceeded"));
            } else if (al_is_null(al_tail(p))) {
              return xa_mac_pat_dup_loop(rem, seen, alts, allow_adt, stbl, brcnt, nos, nsteps);
            } else {
              const auto pr = xa_mac_pat_dup_push_or(al_tail(al_tail(p)), rem, seen, alts, brcnt);
              return xa_mac_pat_dup_loop(
                al_cons(al_head(al_tail(p)), rem),
                seen,
                al_head(pr),
                allow_adt,
                stbl,
                al_tail(pr),
                nos,
                nsteps
              );
            }
          } else {
            return xa_mac_pat_dup_loop(
              xa_rev_prepend(al_tail(p), rem),
              seen,
              alts,
              allow_adt,
              stbl,
              brcnt,
              orsteps,
              nsteps
            );
          }
        }
      }
    }
  }
}

/// Enforces duplicate-variable and `or`-variable-consistency invariants across every clause of a `match`.
[[nodiscard]] AlVal xa_mac_check_clause_dups(auto scls, auto allow_adt, auto stbl) {
  if (al_is_null(scls)) {
    return true;
  } else {
    const auto cl = al_head(scls);
    [[maybe_unused]] const auto _ok = [&]() -> AlVal {
      if (al_is_pair(cl)) {
        return xa_mac_pat_dup_loop(
          al_list(al_head(cl)),
          nullptr,
          nullptr,
          allow_adt,
          stbl,
          int64_t{1},
          int64_t{0},
          int64_t{0}
        );
      } else {
        return true;
      }
    }();
    [[maybe_unused]] const auto _orok = al_if(al_is_pair(cl), [&]() { return xa_mac_check_or_vars_pat(al_head(cl), allow_adt, stbl); }, [&]() { return true; });
    return xa_mac_check_clause_dups(al_tail(scls), allow_adt, stbl);
  }
}

/// Tests whether an ADT `or`-pattern spans more than one variant, disabling single-variant `case` grouping.
[[nodiscard]] AlVal xa_mac_adt_or_multi_p(auto alts, auto seen) {
  if (al_is_null(alts)) {
    return nullptr;
  } else {
    const auto p = al_head(alts);
    if (al_is_pair(p) && al_is_sym(al_head(p))) {
      const auto hn = al_string_downcase(al_str(al_head(p)));
      if (al_equal(hn, "or")) {
        return xa_mac_adt_or_multi_p(xa_append_fast(al_tail(p), al_tail(alts)), seen);
      } else if (al_is_null(seen)) {
        return xa_mac_adt_or_multi_p(al_tail(alts), hn);
      } else if (al_equal(hn, seen)) {
        return xa_mac_adt_or_multi_p(al_tail(alts), seen);
      } else {
        return true;
      }
    } else if (al_is_sym(p)) {
      const auto sn = al_string_downcase(al_str(p));
      if (al_is_null(seen)) {
        return xa_mac_adt_or_multi_p(al_tail(alts), sn);
      } else if (al_equal(sn, seen)) {
        return xa_mac_adt_or_multi_p(al_tail(alts), seen);
      } else {
        return true;
      }
    } else {
      return true;
    }
  }
}

/// Forces sequential lowering when grouping an OR arm by tag could change its guard or alternative order.
[[nodiscard]] AlVal xa_mac_adt_needs_sequential_or_p(auto vcls, auto stbl) {
  if (al_is_null(vcls)) {
    return nullptr;
  } else {
    const auto pat = al_nth(int64_t{0}, al_head(vcls));
    if (al_is_pair(pat) &&
      al_is_sym(al_head(pat)) &&
      al_equal(al_string_downcase(al_str(al_head(pat))), "or")) {
      if (al_truthy(al_nth(int64_t{1}, al_head(vcls))) ||
        al_truthy(xa_mac_adt_or_multi_p(al_tail(pat), nullptr))) {
        return true;
      } else {
        return xa_mac_adt_needs_sequential_or_p(al_tail(vcls), stbl);
      }
    } else {
      return xa_mac_adt_needs_sequential_or_p(al_tail(vcls), stbl);
    }
  }
}

/// Counts unquoted occurrences of a placeholder symbol to check whether `case` arms fall back to the `else` expression.
[[nodiscard]] AlVal xa_mac_count_sym_loop(auto stk, auto target, auto cnt) {
  if (al_is_null(stk)) {
    return cnt;
  } else {
    const auto e = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_eq(e, target)) {
      return xa_mac_count_sym_loop(rem, target, (cnt + int64_t{1}));
    } else if (al_is_pair(e)) {
      const auto hd = al_head(e);
      if (al_is_sym(hd) &&
        (al_equal(al_string_downcase(al_str(hd)), "quote") || al_equal(al_str(hd), "__xa_vec_lit"))) {
        return xa_mac_count_sym_loop(rem, target, cnt);
      } else {
        return xa_mac_count_sym_loop(al_cons(al_head(e), al_cons(al_tail(e), rem)), target, cnt);
      }
    } else {
      return xa_mac_count_sym_loop(rem, target, cnt);
    }
  }
}

/// Explicit-stack rewriter substituting the `else` placeholder symbol inside generated ADT `case` arms.
[[nodiscard]] AlVal xa_mac_subst_sym_eval(auto expr, auto target, auto rep, auto kstk) {
  if (al_eq(expr, target)) {
    return xa_mac_subst_sym_cont(rep, target, rep, kstk);
  } else if (al_is_pair(expr)) {
    const auto hd = al_head(expr);
    if (al_is_sym(hd) &&
      (al_equal(al_string_downcase(al_str(hd)), "quote") || al_equal(al_str(hd), "__xa_vec_lit"))) {
      return xa_mac_subst_sym_cont(expr, target, rep, kstk);
    } else {
      return xa_mac_subst_sym_eval(
        hd,
        target,
        rep,
        al_cons(al_list(int64_t{0}, al_tail(expr)), kstk)
      );
    }
  } else {
    return xa_mac_subst_sym_cont(expr, target, rep, kstk);
  }
}

/// Continuation step of `xa-mac-subst-sym-eval` rebuilding cons cells bottom-up.
[[nodiscard]] AlVal xa_mac_subst_sym_cont(auto val, auto target, auto rep, auto kstk) {
  if (al_is_null(kstk)) {
    return val;
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    if (al_equal(al_head(fr), int64_t{0})) {
      return xa_mac_subst_sym_eval(
        al_nth(int64_t{1}, fr),
        target,
        rep,
        al_cons(al_list(int64_t{1}, val), rem)
      );
    } else {
      return xa_mac_subst_sym_cont(al_cons(al_nth(int64_t{1}, fr), val), target, rep, rem);
    }
  }
}

/// Main `match` macro expander: typed matches and arms with record or type patterns go to `xa-mpat-expand-match`;
/// every other match expands exactly as before through `xa-mac-expand-match-base`.
[[nodiscard]] AlVal xa_mac_expand_match(auto scrut, auto clauses, auto stbl, auto gid) {
  const auto scls = xa_mac_split_all_clauses(clauses, nullptr);
  const auto kind = xa_mpat_match_kind(scls, stbl);
  if (al_is_null(kind)) {
    return xa_mac_expand_match_base(scrut, xa_mpat_desyn_clauses(clauses, nullptr), stbl, gid);
  } else {
    return xa_mpat_expand_match(scrut, scls, stbl, gid, kind);
  }
}

/// Untyped `match` expander: validates patterns, checks ADT exhaustiveness, and emits a tag `case` table
/// or `if` chain.
[[nodiscard]] AlVal xa_mac_expand_match_base(auto scrut, auto clauses, auto stbl0, auto gid0) {
  const auto scls0 = xa_mac_split_all_clauses(clauses, nullptr);
  const auto adt = xa_mac_adt_detect(clauses, stbl0);
  const auto allow_adt = al_or((!al_is_null(adt)), [&]() -> AlVal { return xa_mac_has_any_adt_p(clauses, stbl0); });
  [[maybe_unused]] const auto _dup = xa_mac_check_clause_dups(scls0, allow_adt, stbl0);
  const auto gp = xa_mac_gensym(gid0);
  const auto vsym = al_head(gp);
  const auto gid1 = al_tail(gp);
  const auto srt = xa_mac_scrut_rawt(scrut, stbl0);
  const auto stbl = al_if(al_is_null(srt), [&]() { return stbl0; }, [&]() { return xa_avl_put(al_cat(" ?mvty:", al_str(vsym)), srt, stbl0); });
  const auto res = [&]() -> AlVal {
    if (al_is_null(adt)) {
      const auto cr = xa_mac_match_scls_loop(al_reverse(scls0), vsym, allow_adt, stbl, gid1, nullptr);
      return al_cons(al_list(al_sym("let"), al_list(al_list(vsym, scrut)), al_head(cr)), al_tail(cr));
    } else {
      const auto tname = al_head(adt);
      const auto vmeta = al_nth(int64_t{1}, adt);
      const auto scls = xa_mac_adt_norm_scls(scls0, nullptr);
      const auto vres = xa_mac_adt_validate_scls(scls, tname, stbl, nullptr, nullptr, nullptr, nullptr, true);
      const auto seen = al_nth(int64_t{0}, vres);
      const auto haswild = al_nth(int64_t{1}, vres);
      const auto canjtbl = al_nth(int64_t{2}, vres);
      const auto targs = xa_mac_scrut_targs(scrut, tname, stbl);
      [[maybe_unused]] const auto _ok = al_if(al_is_null(haswild), [&]() { return xa_mac_adt_check_exhaust(vmeta, seen, tname, scls, targs, stbl); }, [&]() { return true; });
      const auto sp = al_if(al_truthy(canjtbl), [&]() { return xa_mac_adt_split_wilds(scls, stbl, nullptr); }, [&]() { return nullptr; });
      if (al_is_null(canjtbl) || al_truthy(xa_mac_adt_needs_sequential_or_p(al_head(sp), stbl))) {
        const auto cr = xa_mac_match_scls_loop(
          al_reverse(scls),
          vsym,
          true,
          stbl,
          gid1,
          al_if(al_truthy(haswild), [&]() { return nullptr; }, [&]() { return al_list(al_sym("__xa_b_error"), "Match failure"); })
        );
        return al_cons(al_list(al_sym("let"), al_list(al_list(vsym, scrut)), al_head(cr)), al_tail(cr));
      } else {
        const auto vcls = al_head(sp);
        const auto wcls = al_tail(sp);
        const auto egp = xa_mac_gensym(gid1);
        const auto esym = al_head(egp);
        const auto ar = xa_mac_adt_build_arms(vmeta, vcls, vsym, stbl, esym, al_tail(egp), nullptr);
        const auto scnt = xa_mac_count_sym_loop(al_list(al_head(ar)), esym, int64_t{0});
        if ((scnt > int64_t{0}) && (!al_is_null(wcls))) {
          const auto cr = xa_mac_match_scls_loop(
            al_reverse(scls),
            vsym,
            true,
            stbl,
            al_tail(egp),
            al_if(al_truthy(haswild), [&]() { return nullptr; }, [&]() { return al_list(al_sym("__xa_b_error"), "Match failure"); })
          );
          return al_cons(al_list(al_sym("let"), al_list(al_list(vsym, scrut)), al_head(cr)), al_tail(cr));
        } else {
          const auto er = [&]() -> AlVal {
            if (al_is_null(wcls)) {
              return al_cons(al_list(al_sym("__xa_b_error"), "Match failure"), al_tail(ar));
            } else {
              return xa_mac_match_scls_loop(
                al_reverse(wcls),
                vsym,
                true,
                stbl,
                al_tail(ar),
                al_if(al_truthy(haswild), [&]() { return nullptr; }, [&]() { return al_list(al_sym("__xa_b_error"), "Match failure"); })
              );
            }
          }();
          const auto elsebody = al_head(er);
          const auto arms2 = al_if(al_equal(scnt, int64_t{0}), [&]() { return al_head(ar); }, [&]() { return xa_mac_subst_sym_eval(al_head(ar), esym, elsebody, nullptr); });
          const auto tagexpr = al_list(
            al_sym("if"),
            al_list(
              al_sym("and"),
              al_list(al_sym("__xa_b_vecp"), vsym),
              al_list(al_sym("__xa_b_fx>="), al_list(al_sym("__xa_b_vec-len"), vsym), int64_t{1})
            ),
            al_list(al_sym("__xa_b_vec-ref"), vsym, int64_t{0}),
            int64_t{-1}
          );
          const auto caseexpr = al_cons(al_sym("case"), al_cons(tagexpr, xa_append_fast(arms2, al_list(al_list(al_sym("else"), elsebody)))));
          return al_cons(al_list(al_sym("let"), al_list(al_list(vsym, scrut)), caseexpr), al_tail(er));
        }
      }
    }
  }();
  [[maybe_unused]] const auto _chk = xa_mac_sbx_chk(al_head(res), stbl);
  return res;
}

/// Explicit-stack continuation helper recursively macro-expanding every element of a list.
[[nodiscard]] AlVal xa_mac_rw_list(auto xs, auto kstk, auto stbl, auto gid) {
  if (al_is_null(xs)) {
    return xa_mac_rw_cont(nullptr, kstk, stbl, gid);
  } else {
    return xa_mac_rw_eval(
      al_head(xs),
      al_cons(al_list(int64_t{0}, nullptr, al_tail(xs)), kstk),
      stbl,
      gid
    );
  }
}

/// Explicit-stack continuation helper macro-expanding `case` clause bodies while leaving key datums intact.
/// Delegates to `xa-mac-rw-clauses-mode` with `pat-p` nil so literal `case` datum keys never shadow `map`.
[[nodiscard]] AlVal xa_mac_rw_clauses(auto cls, auto kstk, auto stbl, auto gid) {
  if (al_is_null(cls)) {
    return xa_mac_rw_cont(nullptr, kstk, stbl, gid);
  } else {
    return xa_mac_rw_clauses_mode(cls, nullptr, kstk, stbl, gid);
  }
}

/// Validates a typed `let`/`let*` binder `((x T) init)` and returns `(unique-base . raw-type)` so macro
/// expansion preserves the declared type for `xa-gtyp-*` checking.
/// Strips a leading `!` from a unique container type symbol or parameterized form (for `(? !T)` binders).
// local
[[nodiscard]] AlVal xa_strip_uniq_type(auto typ) {
  if (al_is_sym(typ)) {
    return al_sym(al_sub(al_str(typ), int64_t{1}, al_len(al_str(typ))));
  } else if (al_is_pair(typ) && al_is_sym(al_head(typ))) {
    return al_cons(al_sym(al_sub(al_str(al_head(typ)), int64_t{1}, al_len(al_str(al_head(typ))))), al_tail(typ));
  } else {
    return typ;
  }
}

/// Validates a typed `let`/`let*` binder `((x T) init)` and returns `(cons utyp stripped-type)` (`utyp` is the
/// base container name for `!T` and `(? !T)`, else nil).
[[nodiscard]] AlVal xa_mac_rw_bnd_type_in(auto b, auto stbl) {
  if (al_is_pair(b) && al_is_pair(al_head(b))) {
    const auto lhs = al_head(b);
    if (al_is_null(al_is_sym(al_head(lhs))) ||
      al_is_null(al_is_pair(al_tail(lhs))) ||
      (!al_is_null(al_tail(al_tail(lhs))))) {
      throw std::runtime_error(al_str("Invalid typed binding in let/let*"));
    } else {
      const auto rawt = al_nth(int64_t{1}, lhs);
      [[maybe_unused]] const auto _vchk = xa_chk_not_values_type(rawt);
      const auto fntp = [&]() -> AlVal {
        if (al_is_null(stbl)) {
          return nullptr;
        } else {
          const auto h = xa_avl_get("__fn_tparams", stbl);
          if (al_is_null(h)) {
            return nullptr;
          } else {
            return al_tail(h);
          }
        }
      }();
      const auto opt_u = al_and(
        al_is_pair(rawt),
        [&]() -> AlVal {
          return al_and(
            al_is_sym(al_head(rawt)),
            [&]() -> AlVal {
              return al_and(
                al_equal(al_str(al_head(rawt)), "?"),
                [&]() -> AlVal {
                  return al_and(
                    al_is_pair(al_tail(rawt)),
                    [&]() -> AlVal {
                      return al_and(
                        al_is_null(al_tail(al_tail(rawt))),
                        [&]() -> AlVal {
                          return xa_type_is_unique_p(al_nth(int64_t{1}, rawt));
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
      const auto chk_t = al_if(al_truthy(opt_u), [&]() { return al_list(al_sym("?"), xa_strip_uniq_type(al_nth(int64_t{1}, rawt))); }, [&]() { return rawt; });
      [[maybe_unused]] const auto _chk = xa_norm_type_val_in(chk_t, stbl, nullptr, fntp, true);
      [[maybe_unused]] const auto _bchk = xa_bor_chk_not_here(rawt);
      const auto utyp = [&]() -> AlVal {
        if (al_truthy(opt_u)) {
          return xa_type_unique_base(al_nth(int64_t{1}, rawt));
        } else if (al_truthy(xa_type_is_unique_p(rawt))) {
          return xa_type_unique_base(rawt);
        } else {
          return nullptr;
        }
      }();
      return al_cons(utyp, chk_t);
    }
  } else {
    return nullptr;
  }
}

/// Validates a typed `let`/`let*` binder `((x T) init)` and returns the base container name when `T` is `!T`.
[[nodiscard]] AlVal xa_mac_rw_bnd_unique_in(auto b, auto stbl) {
  const auto ti = xa_mac_rw_bnd_type_in(b, stbl);
  if (al_is_null(ti)) {
    return nullptr;
  } else {
    return al_head(ti);
  }
}

/// Explicit-stack macro rewriter for `let`/`let*` that strips/checks binder types and tags `!T` bindings
/// with `__xa_uniq`.
[[nodiscard]] AlVal xa_mac_rw_let(auto hd, auto args, auto kstk, auto stbl, auto gid) {
  const auto bnds = al_head(args);
  const auto body = al_tail(args);
  if (al_is_null(bnds)) {
    return xa_mac_rw_list(
      body,
      al_cons(al_list(int64_t{1}, al_list(hd, nullptr)), kstk),
      stbl,
      gid
    );
  } else {
    const auto b0 = al_head(bnds);
    return xa_mac_rw_eval(
      al_nth(int64_t{1}, b0),
      al_cons(al_list(
        int64_t{2},
        hd,
        nullptr,
        al_tail(bnds),
        body,
        xa_mac_bnd_var(b0),
        xa_mac_rw_bnd_type_in(b0, stbl)
      ), kstk),
      stbl,
      gid
    );
  }
}

/// Explicit-stack macro rewriter expanding all test and body expressions of a `cond` form.
[[nodiscard]] AlVal xa_mac_rw_cond(auto hd, auto args, auto kstk, auto stbl, auto gid) {
  if (al_is_null(args)) {
    return xa_mac_rw_cont(al_list(hd), kstk, stbl, gid);
  } else {
    const auto k1 = al_cons(al_list(int64_t{1}, al_list(hd)), kstk);
    return xa_mac_rw_list(
      al_head(args),
      al_cons(al_list(int64_t{3}, nullptr, al_tail(args)), k1),
      stbl,
      gid
    );
  }
}

/// Parses `recv-match` clauses (patterns, `:when` guards, and final `((:after ms) ...)` timeout) with syntax checks.
[[nodiscard]] AlVal xa_mac_parse_recv_raw(auto clauses, auto seen_after, auto pcls, auto after_spec) {
  if (al_is_null(clauses)) {
    if (al_is_null(pcls) && al_is_null(seen_after)) {
      throw std::runtime_error(al_str("recv-match: expected at least one clause"));
    } else {
      return al_list(al_reverse(pcls), seen_after, after_spec);
    }
  } else if (al_is_null(al_is_pair(clauses))) {
    throw std::runtime_error(al_str("Malformed recv-match: improper argument list"));
  } else {
    const auto cl = al_head(clauses);
    if (al_is_null(al_is_pair(cl)) || al_is_null(xa_proper_list_p(cl))) {
      throw std::runtime_error(al_str("recv-match: invalid clause"));
    } else if (al_truthy(seen_after)) {
      throw std::runtime_error(al_str("recv-match: :after clause must be last"));
    } else {
      const auto c0 = al_head(cl);
      if (al_is_sym(c0) && al_equal(al_string_downcase(al_str(c0)), ":after")) {
        throw std::runtime_error(al_str("recv-match: :after clause must be ((:after timeout-ms) body...)"));
      } else if (al_is_pair(c0) &&
        al_is_sym(al_head(c0)) &&
        al_equal(al_string_downcase(al_str(al_head(c0))), ":after")) {
        if (al_is_null(al_is_pair(al_tail(c0))) || (!al_is_null(al_tail(al_tail(c0))))) {
          throw std::runtime_error(al_str("recv-match: :after expects 1 timeout expression"));
        } else {
          return xa_mac_parse_recv_raw(
            al_tail(clauses),
            true,
            pcls,
            al_cons(al_nth(int64_t{1}, c0), al_tail(cl))
          );
        }
      } else {
        const auto crest = al_tail(cl);
        if (al_is_pair(crest) &&
          al_is_sym(al_head(crest)) &&
          al_equal(al_string_downcase(al_str(al_head(crest))), ":when")) {
          if (al_is_null(al_is_pair(al_tail(crest)))) {
            throw std::runtime_error(al_str("recv-match: :when expects guard expression"));
          } else {
            const auto item = al_list(
              xa_mac_norm_top_else(c0),
              true,
              al_nth(int64_t{1}, crest),
              al_tail(al_tail(crest))
            );
            return xa_mac_parse_recv_raw(al_tail(clauses), nullptr, al_cons(item, pcls), after_spec);
          }
        } else {
          const auto item = al_list(xa_mac_norm_top_else(c0), nullptr, true, crest);
          return xa_mac_parse_recv_raw(al_tail(clauses), nullptr, al_cons(item, pcls), after_spec);
        }
      }
    }
  }
}

/// Encodes parsed `recv-match` clauses as pseudo-clauses so `xa-mac-rw-clauses` expands guards and bodies uniformly.
[[nodiscard]] AlVal xa_mac_recv_to_clauses_loop(auto pcls, auto acc) {
  if (al_is_null(pcls)) {
    return al_reverse(acc);
  } else {
    const auto cl = al_head(pcls);
    const auto enc = al_cons(al_list(al_head(cl), al_nth(int64_t{1}, cl)), al_cons(al_nth(int64_t{2}, cl), al_nth(int64_t{3}, cl)));
    return xa_mac_recv_to_clauses_loop(al_tail(pcls), al_cons(enc, acc));
  }
}

/// Appends any `:after` timeout arm under `__xa_after_tag` onto the encoded `recv-match` clause list.
[[nodiscard]] AlVal xa_mac_recv_to_clauses(auto parsed) {
  const auto base = xa_mac_recv_to_clauses_loop(al_head(parsed), nullptr);
  if (al_truthy(al_nth(int64_t{1}, parsed))) {
    return xa_append_fast(
      base,
      al_list(al_cons(al_list(al_sym("__xa_after_tag")), al_nth(int64_t{2}, parsed)))
    );
  } else {
    return base;
  }
}

/// Scans `recv-match` pattern heads for ADT variants to enable ADT pattern matching on mailbox messages.
[[nodiscard]] AlVal xa_mac_adt_detect_recv(auto pcls, auto stbl) {
  if (al_is_null(pcls)) {
    return nullptr;
  } else {
    const auto cl = al_head(pcls);
    const auto hit = xa_mac_adt_detect_pat(al_list(al_head(al_head(cl))), stbl);
    if (al_is_null(hit)) {
      return xa_mac_adt_detect_recv(al_tail(pcls), stbl);
    } else {
      return hit;
    }
  }
}

/// Separates expanded `recv-match` pattern clauses from the optional `__xa_after_tag` timeout arm.
[[nodiscard]] AlVal xa_mac_recv_split_after(auto rws, auto pacc) {
  if (al_is_null(rws)) {
    return al_list(al_reverse(pacc), nullptr, nullptr);
  } else {
    const auto cl = al_head(rws);
    if (al_equal(al_head(al_head(cl)), al_sym("__xa_after_tag"))) {
      return al_list(al_reverse(pacc), true, al_tail(cl));
    } else {
      return xa_mac_recv_split_after(al_tail(rws), al_cons(cl, pacc));
    }
  }
}

/// Emits the AST loop restoring skipped message envelopes to the actor stash in original arrival order.
[[nodiscard]] AlVal xa_mac_recv_stash_expr(auto qsym, auto sksym) {
  return al_list(
    al_sym("progn"),
    al_list(
      al_sym("__xa_while"),
      al_list(al_sym("__xa_b_pairp"), sksym),
      al_list(
        al_sym("progn"),
        al_list(
          al_sym("__xa_setq"),
          qsym,
          al_list(al_sym("__xa_b_cons"), al_list(al_sym("__xa_b_car"), sksym), qsym)
        ),
        al_list(al_sym("__xa_setq"), sksym, al_list(al_sym("__xa_b_cdr"), sksym))
      )
    ),
    al_list(al_sym("__xa_recv_stash_put"), qsym)
  );
}

/// Wraps a `recv-match` `:when` guard: installs the skipped, peeked and remaining stash envelopes in `TLS[65480]` FIFO
/// order (enveloping an MPSC message once), then reconciles the post-guard stash purely by envelope identity. The
/// installed view is cached in the view symbol (rsyms 10) and reused while it stays exact (skipping a message keeps
/// its content), so a scan of N messages whose guards all run builds the view once instead of N times.
[[nodiscard]] AlVal xa_mac_recv_guard_wrap(auto rguard, auto rsyms, auto gid) {
  const auto mgsym = al_nth(int64_t{0}, rsyms);
  const auto qsym = al_nth(int64_t{1}, rsyms);
  const auto sksym = al_nth(int64_t{2}, rsyms);
  const auto stlsym = al_nth(int64_t{5}, rsyms);
  const auto q0oksym = al_nth(int64_t{7}, rsyms);
  const auto mesym = al_nth(int64_t{9}, rsyms);
  const auto vwsym = al_nth(int64_t{10}, rsyms);
  const auto g0 = xa_mac_gensym(gid);
  const auto accsym = al_head(g0);
  const auto g1 = xa_mac_gensym(al_tail(g0));
  const auto tmpsym = al_head(g1);
  const auto g2 = xa_mac_gensym(al_tail(g1));
  const auto savedsym = al_head(g2);
  const auto g3 = xa_mac_gensym(al_tail(g2));
  const auto gvsym = al_head(g3);
  const auto g4 = xa_mac_gensym(al_tail(g3));
  const auto postsym = al_head(g4);
  const auto g5 = xa_mac_gensym(al_tail(g4));
  const auto sfsym = al_head(g5);
  const auto g6 = xa_mac_gensym(al_tail(g5));
  const auto cursym = al_head(g6);
  const auto g7 = xa_mac_gensym(al_tail(g6));
  const auto nsksym = al_head(g7);
  const auto build_saved = al_list(
    al_sym("let"),
    al_list(
      al_list(accsym, al_list(al_sym("__xa_b_cons"), mesym, qsym)),
      al_list(tmpsym, sksym)
    ),
    al_list(
      al_sym("__xa_while"),
      al_list(al_sym("__xa_b_pairp"), tmpsym),
      al_list(
        al_sym("progn"),
        al_list(
          al_sym("__xa_setq"),
          accsym,
          al_list(al_sym("__xa_b_cons"), al_list(al_sym("__xa_b_car"), tmpsym), accsym)
        ),
        al_list(al_sym("__xa_setq"), tmpsym, al_list(al_sym("__xa_b_cdr"), tmpsym))
      )
    ),
    accsym
  );
  const auto reconcile = al_list(
    al_sym("let"),
    al_list(al_list(sfsym, savedsym), al_list(cursym, postsym), al_list(nsksym, nullptr)),
    al_list(al_sym("__xa_setq"), q0oksym, nullptr),
    al_list(al_sym("__xa_setq"), vwsym, nullptr),
    al_list(
      al_sym("__xa_while"),
      al_list(
        al_sym("and"),
        al_list(al_sym("__xa_b_pairp"), cursym),
        al_list(
          al_sym("__xa_b_not"),
          al_list(al_sym("__xa_b_eq"), al_list(al_sym("__xa_b_car"), sfsym), mesym)
        )
      ),
      al_list(
        al_sym("if"),
        al_list(
          al_sym("__xa_b_eq"),
          al_list(al_sym("__xa_b_car"), cursym),
          al_list(al_sym("__xa_b_car"), sfsym)
        ),
        al_list(
          al_sym("progn"),
          al_list(
            al_sym("__xa_setq"),
            nsksym,
            al_list(al_sym("__xa_b_cons"), al_list(al_sym("__xa_b_car"), cursym), nsksym)
          ),
          al_list(al_sym("__xa_setq"), cursym, al_list(al_sym("__xa_b_cdr"), cursym)),
          al_list(al_sym("__xa_setq"), sfsym, al_list(al_sym("__xa_b_cdr"), sfsym))
        ),
        al_list(al_sym("__xa_setq"), sfsym, al_list(al_sym("__xa_b_cdr"), sfsym))
      )
    ),
    al_list(al_sym("__xa_setq"), sksym, nsksym),
    al_list(
      al_sym("if"),
      al_list(
        al_sym("and"),
        al_list(al_sym("__xa_b_pairp"), cursym),
        al_list(al_sym("__xa_b_eq"), al_list(al_sym("__xa_b_car"), cursym), mesym)
      ),
      al_list(al_sym("__xa_setq"), qsym, al_list(al_sym("__xa_b_cdr"), cursym)),
      al_list(
        al_sym("progn"),
        al_list(al_sym("__xa_setq"), stlsym, true),
        al_list(al_sym("__xa_setq"), qsym, cursym)
      )
    )
  );
  const auto wrapped = al_list(
    al_sym("progn"),
    al_list(
      al_sym("if"),
      mesym,
      nullptr,
      al_list(al_sym("__xa_setq"), mesym, al_list(al_sym("__xa_b_cons"), mgsym, nullptr))
    ),
    al_list(
      al_sym("let"),
      al_list(
        al_list(
          savedsym,
          al_list(
            al_sym("progn"),
            al_list(al_sym("if"), vwsym, nullptr, al_list(al_sym("__xa_setq"), vwsym, build_saved)),
            vwsym
          )
        )
      ),
      al_list(al_sym("__xa_recv_stash_put"), savedsym),
      al_list(
        al_sym("let"),
        al_list(al_list(gvsym, rguard)),
        al_list(
          al_sym("let"),
          al_list(al_list(postsym, al_list(al_sym("__xa_recv_stash_take")))),
          al_list(
            al_sym("if"),
            al_list(al_sym("__xa_b_eq"), postsym, savedsym),
            nullptr,
            reconcile
          )
        ),
        gvsym
      )
    )
  );
  return al_cons(wrapped, al_tail(g7));
}

/// Checks whether any parsed `recv-match` pattern clause carries a `:when` guard.
[[nodiscard]] AlVal xa_mac_recv_has_guard_p(auto pcls) {
  if (al_is_null(pcls)) {
    return nullptr;
  } else if (al_truthy(al_nth(int64_t{1}, al_head(al_head(pcls))))) {
    return true;
  } else {
    return xa_mac_recv_has_guard_p(al_tail(pcls));
  }
}

/// Returns list of pattern variable symbols for a `recv-match` pattern.
[[nodiscard]] AlVal xa_mac_recv_pvars(auto pat, auto allow_adt, auto stbl) {
  return xa_mac_strs_to_syms(
    al_reverse(xa_mac_avl_vals_stk(
      al_list(xa_mac_pat_flat_vars_loop(al_list(pat), allow_adt, stbl, nullptr)),
      nullptr
    )),
    nullptr
  );
}

/// Generates gensym capture temporaries for each pattern variable.
[[nodiscard]] AlVal xa_mac_recv_gen_caps(auto pvars, auto gid, auto acc) {
  if (al_is_null(pvars)) {
    return al_cons(al_reverse(acc), gid);
  } else {
    const auto g = xa_mac_gensym(gid);
    return xa_mac_recv_gen_caps(al_tail(pvars), al_tail(g), al_cons(al_head(g), acc));
  }
}

/// Builds `__xa_setq` capture chain copying pattern variables into their capture temps.
[[nodiscard]] AlVal xa_mac_recv_cap_setqs(auto pvars, auto caps, auto acc) {
  if (al_is_null(pvars)) {
    return al_reverse(acc);
  } else {
    return xa_mac_recv_cap_setqs(
      al_tail(pvars),
      al_tail(caps),
      al_cons(al_list(al_sym("__xa_setq"), al_head(caps), al_head(pvars)), acc)
    );
  }
}

/// Accumulates `(cap nil)` let-bindings for capture temporaries.
[[nodiscard]] AlVal xa_mac_recv_acc_capbnds(auto caps, auto acc) {
  if (al_is_null(caps)) {
    return acc;
  } else {
    return xa_mac_recv_acc_capbnds(al_tail(caps), al_cons(al_list(al_head(caps), nullptr), acc));
  }
}

/// Zips pattern variable symbols and capture temps into `((v1 cap1) ...)` let-bindings.
[[nodiscard]] AlVal xa_mac_recv_zip_bnds(auto pvars, auto caps, auto acc) {
  if (al_is_null(pvars)) {
    return al_reverse(acc);
  } else {
    return xa_mac_recv_zip_bnds(
      al_tail(pvars),
      al_tail(caps),
      al_cons(al_list(al_head(pvars), al_head(caps)), acc)
    );
  }
}

/// Wraps a clause body in a `let` rebinding pattern variables from their capture temporaries.
[[nodiscard]] AlVal xa_mac_recv_rebind_body(auto pvars, auto caps, auto bexpr) {
  if (al_is_null(pvars)) {
    return bexpr;
  } else {
    return al_list(al_sym("let"), xa_mac_recv_zip_bnds(pvars, caps, nullptr), bexpr);
  }
}

/// Tail-recursively folds reversed dispatch entries into an `if`-chain dispatching on `armsym`.
[[nodiscard]] AlVal xa_mac_recv_build_dispatch_loop(auto rdinfo, auto armsym, auto acc) {
  if (al_is_null(rdinfo)) {
    return acc;
  } else {
    const auto entry = al_head(rdinfo);
    const auto aidx = al_head(entry);
    const auto pvars = al_nth(int64_t{1}, entry);
    const auto caps = al_nth(int64_t{2}, entry);
    const auto bexpr = al_nth(int64_t{3}, entry);
    const auto rbody = xa_mac_recv_rebind_body(pvars, caps, bexpr);
    return xa_mac_recv_build_dispatch_loop(
      al_tail(rdinfo),
      armsym,
      al_list(al_sym("if"), al_list(al_sym("__xa_b_eq"), armsym, aidx), rbody, acc)
    );
  }
}

/// Builds an `if`-chain dispatching on `armsym` to evaluate each clause body in tail position.
/// When `has-fb` is nil, the last arm becomes the unconditional else branch (no dead-nil residual).
[[nodiscard]] AlVal xa_mac_recv_build_dispatch(auto dinfo, auto armsym, auto has_fb, auto fallback) {
  if (al_is_null(dinfo)) {
    return fallback;
  } else {
    const auto rd = al_reverse(dinfo);
    if (al_truthy(has_fb)) {
      return xa_mac_recv_build_dispatch_loop(rd, armsym, fallback);
    } else {
      const auto last_e = al_head(rd);
      const auto last_body = xa_mac_recv_rebind_body(
        al_nth(int64_t{1}, last_e),
        al_nth(int64_t{2}, last_e),
        al_nth(int64_t{3}, last_e)
      );
      return xa_mac_recv_build_dispatch_loop(al_tail(rd), armsym, last_body);
    }
  }
}

/// Compiles `recv-match` arms with TCO: pattern tests capture variables and set an arm index inside the loop,
/// then clause bodies execute in tail position after the loop via dispatch on the arm index.
[[nodiscard]] AlVal xa_mac_recv_clauses_loop(auto rcls, auto rsyms, auto any_g, auto allow_adt, auto stbl, auto gid, auto acc, auto aidx, auto dacc, auto capbnds) {
  if (al_is_null(rcls)) {
    const auto mexpr = [&]() -> AlVal {
      if (al_is_null(acc)) {
        return nullptr;
      } else if (al_is_null(al_tail(acc))) {
        return al_head(acc);
      } else {
        return al_cons(al_sym("or"), acc);
      }
    }();
    return al_list(mexpr, gid, al_reverse(dacc), al_reverse(capbnds));
  } else {
    const auto mgsym = al_nth(int64_t{0}, rsyms);
    const auto qsym = al_nth(int64_t{1}, rsyms);
    const auto sksym = al_nth(int64_t{2}, rsyms);
    const auto rssym = al_nth(int64_t{3}, rsyms);
    const auto dnsym = al_nth(int64_t{4}, rsyms);
    const auto stlsym = al_nth(int64_t{5}, rsyms);
    const auto q0sym = al_nth(int64_t{6}, rsyms);
    const auto q0oksym = al_nth(int64_t{7}, rsyms);
    const auto fromqsym = al_nth(int64_t{8}, rsyms);
    const auto cl = al_head(rcls);
    const auto hdr = al_head(cl);
    const auto pat = al_head(hdr);
    const auto hasg = al_nth(int64_t{1}, hdr);
    const auto rguard0 = al_head(al_tail(cl));
    const auto rbody = al_tail(al_tail(cl));
    [[maybe_unused]] const auto _dup = xa_mac_pat_dup_loop(
      al_list(pat),
      nullptr,
      nullptr,
      allow_adt,
      stbl,
      int64_t{1},
      int64_t{0},
      int64_t{0}
    );
    [[maybe_unused]] const auto _orok = xa_mac_check_or_vars_pat(pat, allow_adt, stbl);
    const auto bexpr0 = xa_mac_mk_progn(rbody);
    const auto pvars = xa_mac_recv_pvars(pat, allow_adt, stbl);
    const auto gc = xa_mac_recv_gen_caps(pvars, gid, nullptr);
    const auto caps = al_head(gc);
    const auto gid1 = al_tail(gc);
    const auto cap_setqs = xa_mac_recv_cap_setqs(pvars, caps, nullptr);
    const auto act = al_cons(al_sym("progn"), al_cons(al_list(
      al_sym("if"),
      al_list(al_sym("and"), al_list(al_sym("__xa_b_not"), fromqsym), q0oksym),
      al_list(al_sym("__xa_recv_stash_put"), q0sym),
      xa_mac_recv_stash_expr(qsym, sksym)
    ), xa_append_fast(
      cap_setqs,
      al_list(
        al_list(al_sym("__xa_setq"), rssym, aidx),
        al_list(al_sym("__xa_setq"), dnsym, true),
        true
      )
    )));
    const auto gw = al_if(al_truthy(hasg), [&]() { return xa_mac_recv_guard_wrap(rguard0, rsyms, gid1); }, [&]() { return al_cons(rguard0, gid1); });
    const auto mr = xa_mac_match_clause_one(
      pat,
      hasg,
      al_head(gw),
      act,
      mgsym,
      allow_adt,
      stbl,
      al_tail(gw),
      nullptr
    );
    const auto cl_expr = al_if(al_truthy(any_g), [&]() { return al_list(al_sym("if"), stlsym, nullptr, al_head(mr)); }, [&]() { return al_head(mr); });
    const auto dentry = al_list(aidx, pvars, caps, bexpr0);
    const auto new_capbnds = xa_mac_recv_acc_capbnds(caps, capbnds);
    return xa_mac_recv_clauses_loop(
      al_tail(rcls),
      rsyms,
      any_g,
      allow_adt,
      stbl,
      al_tail(mr),
      al_cons(cl_expr, acc),
      (aidx + int64_t{1}),
      al_cons(dentry, dacc),
      new_capbnds
    );
  }
}

/// Emits the guarded `recv-match` mailbox drain run after each blocking pull: it invalidates the cached guard view and
/// moves up to 64 + (messages drained so far) further already-queued messages into the scan queue as envelopes, so the
/// view is rebuilt once per batch rather than once per message. Draining stops at an empty mailbox (never blocks).
[[nodiscard]] AlVal xa_mac_recv_drain_exprs(auto qsym, auto q0oksym, auto vwsym, auto dtsym, auto dasym, auto dcsym, auto dmsym, auto dgsym) {
  return al_list(
    al_list(al_sym("__xa_setq"), vwsym, nullptr),
    al_list(
      al_sym("let"),
      al_list(al_list(dasym, nullptr), al_list(dcsym, int64_t{0}), al_list(dmsym, true)),
      al_list(
        al_sym("__xa_while"),
        dmsym,
        al_list(
          al_sym("if"),
          al_list(al_sym("__xa_b_fx<"), dcsym, al_list(al_sym("__xa_b_fx+"), dtsym, int64_t{64})),
          al_list(
            al_sym("let"),
            al_list(al_list(dgsym, al_list(al_sym("__xa_recv_mbox_raw"), int64_t{0}))),
            al_list(
              al_sym("if"),
              al_list(al_sym("__xa_b_null"), dgsym),
              al_list(al_sym("__xa_setq"), dmsym, nullptr),
              al_list(
                al_sym("progn"),
                al_list(
                  al_sym("__xa_setq"),
                  dasym,
                  al_list(
                    al_sym("__xa_b_cons"),
                    al_list(al_sym("__xa_b_cons"), al_list(al_sym("__xa_b_cdr"), dgsym), nullptr),
                    dasym
                  )
                ),
                al_list(al_sym("__xa_setq"), dcsym, al_list(al_sym("__xa_b_fx+"), dcsym, int64_t{1}))
              )
            )
          ),
          al_list(al_sym("__xa_setq"), dmsym, nullptr)
        )
      ),
      al_list(
        al_sym("if"),
        al_list(al_sym("__xa_b_null"), dasym),
        nullptr,
        al_list(
          al_sym("progn"),
          al_list(al_sym("__xa_setq"), qsym, al_list(al_sym("__xa_b_reverse"), dasym)),
          al_list(al_sym("__xa_setq"), q0oksym, nullptr),
          al_list(al_sym("__xa_setq"), dtsym, al_list(al_sym("__xa_b_fx+"), dtsym, dcsym))
        )
      )
    )
  );
}

/// Lowers `recv-match` into an actor mailbox-scanning `__xa_while` loop with TCO: clause bodies execute in tail
/// position after the loop via arm-index dispatch, enabling self-recursive actor loops without stack overflow.
[[nodiscard]] AlVal xa_mac_expand_recv_match(auto rws, auto stbl, auto gid) {
  const auto sp = xa_mac_recv_split_after(rws, nullptr);
  const auto pcls = al_head(sp);
  const auto hasafter = al_nth(int64_t{1}, sp);
  const auto aspec = al_nth(int64_t{2}, sp);
  const auto any_g = xa_mac_recv_has_guard_p(pcls);
  const auto allow_adt = al_or(
    (!(al_is_null(xa_mac_adt_detect_recv(pcls, stbl)))),
    [&]() -> AlVal {
      return xa_mac_has_any_adt_recv(pcls, stbl);
    }
  );
  const auto g0 = xa_mac_gensym(gid);
  const auto dlsym = al_head(g0);
  const auto g1 = xa_mac_gensym(al_tail(g0));
  const auto q0sym = al_head(g1);
  const auto g2 = xa_mac_gensym(al_tail(g1));
  const auto qsym = al_head(g2);
  const auto g3 = xa_mac_gensym(al_tail(g2));
  const auto q0oksym = al_head(g3);
  const auto g4 = xa_mac_gensym(al_tail(g3));
  const auto fromqsym = al_head(g4);
  const auto g5 = xa_mac_gensym(al_tail(g4));
  const auto sksym = al_head(g5);
  const auto g6 = xa_mac_gensym(al_tail(g5));
  const auto rssym = al_head(g6);
  const auto g7 = xa_mac_gensym(al_tail(g6));
  const auto dnsym = al_head(g7);
  const auto g8 = xa_mac_gensym(al_tail(g7));
  const auto hvsym = al_head(g8);
  const auto g9 = xa_mac_gensym(al_tail(g8));
  const auto mgsym = al_head(g9);
  const auto g10 = xa_mac_gensym(al_tail(g9));
  const auto gotsym = al_head(g10);
  const auto g11 = xa_mac_gensym(al_tail(g10));
  const auto stlsym = al_head(g11);
  const auto g12 = xa_mac_gensym(al_tail(g11));
  const auto mesym = al_head(g12);
  const auto g13 = al_if(al_truthy(any_g), [&]() { return xa_mac_gensym(al_tail(g12)); }, [&]() { return g12; });
  const auto vwsym = al_if(al_truthy(any_g), [&]() { return al_head(g13); }, [&]() { return nullptr; });
  const auto rsyms = al_list(
    mgsym,
    qsym,
    sksym,
    rssym,
    dnsym,
    stlsym,
    q0sym,
    q0oksym,
    fromqsym,
    mesym,
    vwsym
  );
  const auto cr = xa_mac_recv_clauses_loop(
    al_reverse(pcls),
    rsyms,
    any_g,
    allow_adt,
    stbl,
    al_tail(g13),
    nullptr,
    int64_t{1},
    nullptr,
    nullptr
  );
  const auto match_expr = al_head(cr);
  const auto gd0 = al_if(al_truthy(any_g), [&]() { return xa_mac_gensym(al_nth(int64_t{1}, cr)); }, [&]() { return nullptr; });
  const auto dtsym = al_if(al_truthy(any_g), [&]() { return al_head(gd0); }, [&]() { return nullptr; });
  const auto gd1 = al_if(al_truthy(any_g), [&]() { return xa_mac_gensym(al_tail(gd0)); }, [&]() { return nullptr; });
  const auto dasym = al_if(al_truthy(any_g), [&]() { return al_head(gd1); }, [&]() { return nullptr; });
  const auto gd2 = al_if(al_truthy(any_g), [&]() { return xa_mac_gensym(al_tail(gd1)); }, [&]() { return nullptr; });
  const auto dcsym = al_if(al_truthy(any_g), [&]() { return al_head(gd2); }, [&]() { return nullptr; });
  const auto gd3 = al_if(al_truthy(any_g), [&]() { return xa_mac_gensym(al_tail(gd2)); }, [&]() { return nullptr; });
  const auto dmsym = al_if(al_truthy(any_g), [&]() { return al_head(gd3); }, [&]() { return nullptr; });
  const auto gd4 = al_if(al_truthy(any_g), [&]() { return xa_mac_gensym(al_tail(gd3)); }, [&]() { return nullptr; });
  const auto dgsym = al_if(al_truthy(any_g), [&]() { return al_head(gd4); }, [&]() { return nullptr; });
  const auto gid_f = al_if(al_truthy(any_g), [&]() { return al_tail(gd4); }, [&]() { return al_nth(int64_t{1}, cr); });
  const auto dispatch_info = al_nth(int64_t{2}, cr);
  const auto capture_bnds = al_nth(int64_t{3}, cr);
  const auto ams = al_if(al_truthy(hasafter), [&]() { return al_head(aspec); }, [&]() { return nullptr; });
  const auto abody = al_if(al_truthy(hasafter), [&]() { return xa_mac_mk_progn(al_tail(aspec)); }, [&]() { return nullptr; });
  const auto after_fallback = al_if(al_truthy(hasafter), [&]() { return abody; }, [&]() { return nullptr; });
  const auto dispatch = xa_mac_recv_build_dispatch(dispatch_info, rssym, hasafter, after_fallback);
  const auto to_act = al_list(
    al_sym("progn"),
    al_list(
      al_sym("__xa_recv_stash_put"),
      al_list(
        al_sym("if"),
        q0oksym,
        q0sym,
        al_list(
          al_sym("if"),
          al_list(al_sym("__xa_b_null"), sksym),
          nullptr,
          al_list(al_sym("__xa_b_reverse"), sksym)
        )
      )
    ),
    al_list(al_sym("__xa_setq"), rssym, int64_t{0}),
    al_list(al_sym("__xa_setq"), hvsym, nullptr),
    al_list(al_sym("__xa_setq"), dnsym, true)
  );
  const auto pop_or_wait = al_list(
    al_sym("if"),
    al_list(al_sym("__xa_b_pairp"), qsym),
    al_list(
      al_sym("progn"),
      al_list(al_sym("__xa_setq"), mesym, al_list(al_sym("__xa_b_car"), qsym)),
      al_list(al_sym("__xa_setq"), mgsym, al_list(al_sym("__xa_b_car"), mesym)),
      al_list(al_sym("__xa_setq"), qsym, al_list(al_sym("__xa_b_cdr"), qsym)),
      al_list(al_sym("__xa_setq"), fromqsym, true),
      al_list(al_sym("__xa_setq"), stlsym, nullptr),
      al_list(al_sym("__xa_setq"), hvsym, true)
    ),
    al_list(
      al_sym("let"),
      al_list(al_list(gotsym, al_list(al_sym("__xa_recv_mbox_raw"), dlsym))),
      al_list(
        al_sym("if"),
        al_list(al_sym("__xa_b_null"), gotsym),
        to_act,
        xa_append_fast(
          al_list(
            al_sym("progn"),
            al_list(al_sym("__xa_setq"), mgsym, al_list(al_sym("__xa_b_cdr"), gotsym)),
            al_list(al_sym("__xa_setq"), mesym, nullptr),
            al_list(al_sym("__xa_setq"), fromqsym, nullptr),
            al_list(al_sym("__xa_setq"), stlsym, nullptr),
            al_list(al_sym("__xa_setq"), hvsym, true)
          ),
          al_if(al_truthy(any_g), [&]() { return xa_mac_recv_drain_exprs(qsym, q0oksym, vwsym, dtsym, dasym, dcsym, dmsym, dgsym); }, [&]() { return nullptr; })
        )
      )
    )
  );
  const auto skip_act = al_list(
    al_sym("progn"),
    al_list(al_sym("if"), fromqsym, nullptr, al_list(al_sym("__xa_setq"), q0oksym, nullptr)),
    al_list(
      al_sym("__xa_setq"),
      sksym,
      al_list(
        al_sym("__xa_b_cons"),
        al_list(al_sym("if"), mesym, mesym, al_list(al_sym("__xa_b_cons"), mgsym, nullptr)),
        sksym
      )
    )
  );
  const auto disp = [&]() -> AlVal {
    if (al_is_null(match_expr)) {
      return skip_act;
    } else {
      return al_list(
        al_sym("if"),
        match_expr,
        nullptr,
        al_if(al_truthy(any_g), [&]() { return al_list(al_sym("if"), stlsym, nullptr, skip_act); }, [&]() { return skip_act; })
      );
    }
  }();
  const auto wloop = al_list(
    al_sym("__xa_while"),
    al_list(al_sym("__xa_b_not"), dnsym),
    al_list(al_sym("progn"), pop_or_wait, al_list(al_sym("if"), hvsym, disp, nullptr))
  );
  const auto form = al_list(
    al_sym("let"),
    al_list(
      al_list(dlsym, al_list(al_sym("__xa_recv_deadline"), ams)),
      al_list(q0sym, al_list(al_sym("__xa_recv_stash_take")))
    ),
    al_list(
      al_sym("let"),
      xa_append_fast(
        al_list(
          al_list(qsym, q0sym),
          al_list(q0oksym, true),
          al_list(fromqsym, nullptr),
          al_list(sksym, nullptr),
          al_list(dnsym, nullptr),
          al_list(rssym, nullptr),
          al_list(hvsym, nullptr),
          al_list(mgsym, nullptr),
          al_list(mesym, nullptr),
          al_list(stlsym, nullptr)
        ),
        xa_append_fast(
          al_if(al_truthy(any_g), [&]() { return al_list(al_list(vwsym, q0sym), al_list(dtsym, int64_t{0})); }, [&]() { return nullptr; }),
          capture_bnds
        )
      ),
      wloop,
      dispatch
    )
  );
  [[maybe_unused]] const auto _chk = xa_mac_sbx_chk(form, stbl);
  return al_cons(form, gid_f);
}

/// Validates `par-let` binding list shapes and any typed/`!T` binder annotations before thunk generation.
[[nodiscard]] AlVal xa_mac_par_validate_bnds(auto bnds, auto stbl) {
  if (al_is_null(bnds)) {
    return true;
  } else {
    const auto b = al_head(bnds);
    if (al_is_null(al_is_pair(b)) ||
      al_is_null(xa_proper_list_p(b)) ||
      al_is_null(al_is_pair(al_tail(b))) ||
      (!al_is_null(al_tail(al_tail(b))))) {
      throw std::runtime_error(al_str("par-let: expected bindings and body"));
    } else {
      const auto lhs = al_head(b);
      if (al_is_sym(lhs)) {
        return xa_mac_par_validate_bnds(al_tail(bnds), stbl);
      } else if (al_is_pair(lhs)) {
        [[maybe_unused]] const auto _chk = xa_mac_rw_bnd_unique_in(b, stbl);
        return xa_mac_par_validate_bnds(al_tail(bnds), stbl);
      } else {
        throw std::runtime_error(al_str("par-let: expected bindings and body"));
      }
    }
  }
}

/// Wraps each `par-let` initializer in a zero-arg lambda thunk (preserving `__xa_uniq` wrappers) for `__xa_par_run`.
[[nodiscard]] AlVal xa_mac_par_build_thunks(auto lhss, auto vals, auto stbl, auto acc) {
  if (al_is_null(lhss)) {
    return al_reverse(acc);
  } else {
    const auto lhs = al_head(lhss);
    const auto val0 = al_head(vals);
    const auto tinfo = xa_mac_rw_bnd_type_in(al_list(lhs, nullptr), stbl);
    const auto tbody = [&]() -> AlVal {
      if (al_is_null(tinfo)) {
        return val0;
      } else {
        return al_list(
          al_sym("__xa_uniq"),
          al_head(tinfo),
          val0,
          al_list(al_sym("quote"), al_tail(tinfo))
        );
      }
    }();
    return xa_mac_par_build_thunks(
      al_tail(lhss),
      al_tail(vals),
      stbl,
      al_cons(al_list(al_sym("lambda"), nullptr, tbody), acc)
    );
  }
}

/// Builds `let` bindings extracting each `par-let` result via `__xa_par_ref` and re-applying `__xa_uniq` tags.
[[nodiscard]] AlVal xa_mac_par_build_extracts(auto lhss, auto gsym, auto idx, auto stbl, auto acc) {
  if (al_is_null(lhss)) {
    return al_reverse(acc);
  } else {
    const auto lhs = al_head(lhss);
    const auto rawrhs = al_list(al_sym("__xa_par_ref"), gsym, idx);
    const auto tinfo = xa_mac_rw_bnd_type_in(al_list(lhs, nullptr), stbl);
    const auto bvar = xa_mac_bnd_var(al_list(lhs, nullptr));
    const auto vrhs = [&]() -> AlVal {
      if (al_is_null(tinfo)) {
        return rawrhs;
      } else {
        return al_list(
          al_sym("__xa_uniq"),
          al_head(tinfo),
          rawrhs,
          al_list(al_sym("quote"), al_tail(tinfo))
        );
      }
    }();
    return xa_mac_par_build_extracts(
      al_tail(lhss),
      gsym,
      (idx + int64_t{1}),
      stbl,
      al_cons(al_list(bvar, vrhs), acc)
    );
  }
}

/// Explicit-stack macro rewriter lowering `par-let` into parallel thunk execution via `__xa_par_run`.
[[nodiscard]] AlVal xa_mac_rw_par_let(auto args, auto kstk, auto stbl, auto gid) {
  if (al_is_null(al_is_pair(args)) ||
    al_is_null(xa_proper_list_p(args)) ||
    al_is_null(al_is_pair(al_tail(args))) ||
    al_is_null(xa_proper_list_p(al_head(args)))) {
    throw std::runtime_error(al_str("par-let: expected bindings and body"));
  } else {
    const auto bnds = al_head(args);
    const auto body = al_tail(args);
    [[maybe_unused]] const auto _ok = xa_mac_par_validate_bnds(bnds, stbl);
    if (al_is_null(bnds)) {
      return xa_mac_rw_list(body, al_cons(al_list(int64_t{12}, nullptr, nullptr), kstk), stbl, gid);
    } else {
      const auto b0 = al_head(bnds);
      return xa_mac_rw_eval(
        al_nth(int64_t{1}, b0),
        al_cons(al_list(int64_t{11}, nullptr, al_tail(bnds), al_list(al_head(b0)), body), kstk),
        stbl,
        gid
      );
    }
  }
}

/// Explicit-stack macro rewriter validating 1-arg `(future e)` and lowering it to `(__xa_future (lambda () e))`.
[[nodiscard]] AlVal xa_mac_rw_future(auto args, auto kstk, auto stbl, auto gid) {
  if (al_is_null(al_is_pair(args)) ||
    al_is_null(xa_proper_list_p(args)) ||
    (!al_is_null(al_tail(args)))) {
    throw std::runtime_error(al_str("future expects 1 argument"));
  } else {
    return xa_mac_rw_eval(al_head(args), al_cons(al_list(int64_t{10}), kstk), stbl, gid);
  }
}

/// Rejects special forms and macro/definition heads as `->>` pipeline steps (preserving One Reader parity).
[[nodiscard]] AlVal xa_mac_thread_bad_head_p(auto hn) {
  return xa_str_in(
    hn,
    "quote",
    "__xa_vec_lit",
    "if",
    "cond",
    "case",
    "match",
    "recv-match",
    "let",
    "let*",
    "par-let",
    "mv-let",
    "bind",
    "lambda",
    "progn",
    "and",
    "or",
    "def",
    "defun",
    "def-",
    "defun-local",
    "struct",
    "defstruct",
    "data",
    "module",
    "import",
    "export",
    "setq",
    "defvar",
    "while",
    "with-arena",
    "catch-return",
    "return-val",
    "values",
    "future",
    "map",
    "->>",
    "quasiquote",
    "unquote",
    "unquote-splicing",
    "defmacro",
    "if-some",
    "when-some",
    "if-match",
    "when-match",
    "pack-dyn",
    "newtype"
  );
}

/// Validates every `->>` pipeline step is a callable symbol or proper list with a non-special-form head.
[[nodiscard]] AlVal xa_chk_shape_thread_steps(auto steps) {
  if (al_is_null(steps)) {
    return true;
  } else {
    const auto st = al_head(steps);
    if (al_is_sym(st)) {
      if (al_is_null(st) || al_truthy(xa_mac_thread_bad_head_p(al_string_downcase(al_str(st))))) {
        throw std::runtime_error(al_str(al_cat("Invalid ->> step: ", al_format_sexp(st))));
      } else {
        return xa_chk_shape_thread_steps(al_tail(steps));
      }
    } else if (al_is_pair(st) && (xa_chk_plen(st, int64_t{0}) > int64_t{0})) {
      const auto shd = al_head(st);
      if (al_is_pair(shd) ||
        (al_is_sym(shd) && al_is_null(xa_mac_thread_bad_head_p(al_string_downcase(al_str(shd)))))) {
        return xa_chk_shape_thread_steps(al_tail(steps));
      } else {
        throw std::runtime_error(al_str(al_cat("Invalid ->> step: ", al_format_sexp(st))));
      }
    } else {
      throw std::runtime_error(al_str(al_cat("Invalid ->> step: ", al_format_sexp(st))));
    }
  }
}

/// Appends the threaded temp after the shape pass has validated every pipeline step.
[[nodiscard]] AlVal xa_mac_thread_apply(auto step, auto tsym) {
  if (al_is_sym(step)) {
    return al_list(step, tsym);
  } else {
    return xa_append_fast(step, al_list(tsym));
  }
}

/// Builds the `let*` chain threading a single hygienic `__th_` variable left-to-right through `->>` steps.
[[nodiscard]] AlVal xa_mac_thread_build(auto steps, auto tsym, auto acc) {
  if (al_is_null(al_tail(steps))) {
    return al_list(al_sym("let*"), al_reverse(acc), xa_mac_thread_apply(al_head(steps), tsym));
  } else {
    return xa_mac_thread_build(
      al_tail(steps),
      tsym,
      al_cons(al_list(tsym, xa_mac_thread_apply(al_head(steps), tsym)), acc)
    );
  }
}

/// Expands `->>` thread-last pipelines with sandbox size checks and recursively expands the result.
[[nodiscard]] AlVal xa_mac_rw_thread(auto args, auto kstk, auto stbl, auto gid) {
  if (al_is_null(al_is_pair(args)) || al_is_null(xa_proper_list_p(args))) {
    throw std::runtime_error(al_str("Syntax error: ->> requires at least 1 argument"));
  } else {
    [[maybe_unused]] const auto _chk = xa_chk_shape_thread_steps(al_tail(args));
    if (al_is_null(al_tail(args))) {
      return xa_mac_rw_eval(al_head(args), kstk, stbl, gid);
    } else {
      const auto gs = xa_mac_gensym_pfx("__th_", gid);
      const auto tsym = al_head(gs);
      const auto gid1 = al_tail(gs);
      const auto form = xa_mac_thread_build(al_tail(args), tsym, al_list(al_list(tsym, al_head(args))));
      [[maybe_unused]] const auto _sbx = xa_mac_sbx_chk(form, stbl);
      return xa_mac_rw_eval(form, kstk, stbl, gid1);
    }
  }
}

/// Continuation helper for `case` (`pat-p` nil) and `match`/`recv-match` (`pat-p` t) clauses; when a pattern
/// binds `map`, shadows `map` for that clause's guard and body while restoring the outer `stbl` before the next clause.
[[nodiscard]] AlVal xa_mac_rw_clauses_mode(auto cls, auto pat_p, auto kstk, auto stbl, auto gid) {
  if (al_is_null(cls)) {
    return xa_mac_rw_cont(nullptr, kstk, stbl, gid);
  } else {
    const auto cl0 = al_head(cls);
    const auto k1 = al_cons(al_list(int64_t{4}, nullptr, al_tail(cls), al_head(cl0), pat_p), kstk);
    const auto sc = xa_mac_with_map_shad(
      al_and(pat_p, [&]() -> AlVal { return xa_mac_pat_binds_map_p(al_head(cl0)); }),
      stbl,
      k1
    );
    return xa_mac_rw_list(al_tail(cl0), al_tail(sc), al_head(sc), gid);
  }
}

