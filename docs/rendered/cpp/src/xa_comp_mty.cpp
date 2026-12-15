// [Alien pure view (cpp) | 158 fns, 0 structs | 0 effectful]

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
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}

[[nodiscard]] AlVal xa_mty_nt_classes(auto n, auto st0);
[[nodiscard]] AlVal xa_mty_nt_cls_loop(auto cs, auto st0, auto acc);
[[nodiscard]] AlVal xa_mty_nt_base_str(auto c);
[[nodiscard]] AlVal xa_mty_nt_test_all_p(auto c);
[[nodiscard]] AlVal xa_mty_nt_rt_member(auto m, auto st0);
[[nodiscard]] AlVal xa_mty_rt_nom_loop(auto cs, auto nm);
[[nodiscard]] AlVal xa_mty_nt_member_p(auto m, auto st0);
[[nodiscard]] AlVal xa_mty_strip_iref_cont(auto val, auto kstk);
[[nodiscard]] AlVal xa_mty_holes_p(auto stk, auto subst, auto n);
[[nodiscard]] AlVal xa_mty_field_types(auto fs, auto rem);
[[nodiscard]] AlVal xa_mty_hdr_mems_p(auto ms, auto hk, auto st0);
[[nodiscard]] AlVal xa_mty_hdr_cls_p(auto cs, auto hk);
[[nodiscard]] AlVal xa_mty_str_may_p(auto tm, auto m, auto cls, auto cx);
[[nodiscard]] AlVal xa_mty_lacks_req_p(auto fs, auto fv);
[[nodiscard]] AlVal xa_mty_sing_clash_p(auto as, auto bs, auto subst);
[[nodiscard]] AlVal xa_mty_omits_req_p(auto rfs, auto fs);
[[nodiscard]] AlVal xa_mty_pat_key_clash_p(auto fs, auto fv, auto cx);
[[nodiscard]] AlVal xa_mty_err(auto cx, auto msg);
[[nodiscard]] AlVal xa_mty_sum_may_p(auto s, auto m, auto cls, auto cx);
[[nodiscard]] AlVal xa_mty_sum_covers_p(auto s, auto m, auto cls, auto cx);
[[nodiscard]] AlVal xa_mty_ty_covers_all_p(auto rawt, auto d, auto cx);
[[nodiscard]] AlVal xa_mty_covers_atoms_p(auto atoms, auto ms, auto tms, auto ex, auto cx);
[[nodiscard]] AlVal xa_mty_rec_covers_p(auto closed, auto fs, auto m, auto cls, auto cx);
[[nodiscard]] AlVal xa_mty_adm_loop(auto res, auto tms, auto term, auto ex, auto rawt, auto ms, auto st, auto cx);
[[nodiscard]] AlVal xa_mty_adm_bad_p(auto m, auto cls, auto tms, auto term, auto ex, auto cx);
[[nodiscard]] AlVal xa_mty_tms_forge_p(auto tms, auto m, auto cls, auto cx);
[[nodiscard]] AlVal xa_mty_tm_forge_p(auto tm, auto m, auto cls, auto cx);
[[nodiscard]] AlVal xa_mty_rec_fld_bad_p(auto tm, auto m, auto cx);
[[nodiscard]] AlVal xa_mty_rec_fld_loop(auto fs, auto m, auto cx);
[[nodiscard]] AlVal xa_mty_key_type(auto m, auto k, auto cx);
[[nodiscard]] AlVal xa_mty_type_adm_bad_p(auto tk, auto kt, auto cx);
[[nodiscard]] AlVal xa_mty_atoms_adm_bad_p(auto atoms, auto ms, auto tms, auto tk, auto ex, auto cx);
[[nodiscard]] AlVal xa_mty_adm_hint(auto m, auto nt, auto cx);
[[nodiscard]] AlVal xa_mty_nt_tms_may_p(auto tms, auto m, auto cls, auto cx);
[[nodiscard]] AlVal xa_mty_nom_nt_hit(auto stk, auto res, auto ms, auto cx);
[[nodiscard]] AlVal xa_mty_rec_nt_atom(auto s, auto res, auto ms, auto cx);
[[nodiscard]] AlVal xa_mty_nom_nt_atom(auto s, auto res, auto ms, auto cx);
[[nodiscard]] AlVal xa_mty_nom_forge_p(auto s, auto m, auto cls, auto cx);
[[nodiscard]] AlVal xa_mty_forge_p(auto nm, auto v, auto m, auto cls, auto cx);
[[nodiscard]] AlVal xa_mty_payload_p(auto nm, auto v, auto cx);
[[nodiscard]] AlVal xa_mty_vars_payload_p(auto vs, auto v);
[[nodiscard]] AlVal xa_mty_raw_struct_p(auto nm, auto cx);
[[nodiscard]] AlVal xa_mty_rigid_p(auto m);
[[nodiscard]] AlVal xa_mty_vec_forge_bad_p(auto nm, auto v, auto m, auto cx);
[[nodiscard]] AlVal xa_mty_vars_bad_p(auto vs, auto v, auto tps, auto m, auto cx, auto hit);
[[nodiscard]] AlVal xa_mty_flds_bad_p(auto raws, auto tps, auto m, auto cx);
[[nodiscard]] AlVal xa_mty_vec_slots(auto m, auto n, auto cx);
[[nodiscard]] AlVal xa_mty_rep_n(auto x, auto n, auto acc);
[[nodiscard]] AlVal xa_mty_het_slots(auto ds, auto i, auto n, auto acc);
[[nodiscard]] AlVal xa_mty_slots_ok_p(auto ss, auto fs, auto cx);
[[nodiscard]] AlVal xa_mty_slot_ok_p(auto s, auto f, auto cx);
[[nodiscard]] AlVal xa_mty_chk_rec_opt_only(auto fs, auto r, auto cx);
[[nodiscard]] AlVal xa_mty_nt_over_loop(auto ms, auto nm, auto cx);
[[nodiscard]] AlVal xa_mty_cx(auto state, auto dyn);
[[nodiscard]] AlVal xa_mty_join_raw(auto ts, auto dflt, auto dyn);
[[nodiscard]] AlVal xa_mty_join_fold(auto ts, auto dyn, auto bail_p);
[[nodiscard]] AlVal xa_mty_join_lossy_p(auto r, auto ts, auto subst);
[[nodiscard]] AlVal xa_mty_all_same_p(auto ts, auto rr, auto subst);
[[nodiscard]] AlVal xa_mty_loose_p(auto t0, auto subst);
[[nodiscard]] AlVal xa_mty_open_or_inf_p(auto stk, auto subst, auto n);
[[nodiscard]] AlVal xa_mty_clip_unk_eval(auto t0, auto subst, auto kstk);
[[nodiscard]] AlVal xa_mty_clip_unk_cont(auto val, auto subst, auto kstk);
[[nodiscard]] AlVal xa_mty_chk_widen(auto m, auto term, auto cx);
[[nodiscard]] AlVal xa_mty_same_adt_p(auto m, auto term, auto cx);
[[nodiscard]] AlVal xa_mty_open_adt(auto term, auto cx);
[[nodiscard]] AlVal xa_mty_no_eff_params_p(auto ps);
[[nodiscard]] AlVal xa_mty_nils(auto n, auto acc);
[[nodiscard]] AlVal xa_mty_open_field(auto m, auto k, auto cx);
[[nodiscard]] AlVal xa_mty_may_map_p(auto m, auto cx);
[[nodiscard]] AlVal xa_mty_cls_map_p(auto cs);
[[nodiscard]] AlVal xa_mty_unk_field(auto m, auto cx);
[[nodiscard]] AlVal xa_mty_tp_field(auto m, auto mode, auto cx);
[[nodiscard]] AlVal xa_mty_nt_field(auto m, auto cx);

/// Marker spec heads the checker types itself.
[[nodiscard]] AlVal xa_mty_spec_p(auto q) {
  return al_and(
    al_is_pair(q),
    [&]() -> AlVal {
      return al_and(
        al_is_sym(al_head(q)),
        [&]() -> AlVal {
          return al_and(
            (!al_is_null(al_head(q))),
            [&]() -> AlVal {
              return xa_str_in(
                al_str(al_head(q)),
                "__xa_many",
                "__xa_mty",
                "__xa_msrc",
                "__xa_mexh",
                "__xa_nn",
                "__xa_mdflt",
                "__xa_mfld",
                "__xa_mchk",
                "__xa_mor"
              );
            }
          );
        }
      );
    }
  );
}

/// Spec of a Wave-T18 marker `(__xa_uniq nil e nil (quote spec))` given its argument list, else nil.
[[nodiscard]] AlVal xa_mty_marker_spec(auto args) {
  if (al_is_pair(args) &&
    al_is_null(al_head(args)) &&
    al_is_pair(al_tail(args)) &&
    al_is_pair(al_tail(al_tail(args))) &&
    al_is_null(al_nth(int64_t{2}, args)) &&
    al_is_pair(al_tail(al_tail(al_tail(args)))) &&
    al_is_null(al_tail(al_tail(al_tail(al_tail(args)))))) {
    const auto q = al_nth(int64_t{3}, args);
    if (al_is_pair(q) &&
      al_equal(al_head(q), al_sym("quote")) &&
      al_is_pair(al_tail(q)) &&
      al_truthy(xa_mty_spec_p(al_nth(int64_t{1}, q)))) {
      return al_nth(int64_t{1}, q);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// True for a marker whose wrapped code the legacy mono pass types as written (a typed match chain, a field
/// default, or an or-pattern binder cascade); the other markers wrap compiler reads the legacy pass leaves unknown.
[[nodiscard]] AlVal xa_mty_legacy_inner_p(auto args) {
  const auto spec = xa_mty_marker_spec(args);
  return al_and(
    al_is_pair(spec),
    [&]() -> AlVal {
      return xa_str_in(al_str(al_head(spec)), "__xa_mexh", "__xa_mdflt", "__xa_mor");
    }
  );
}

/// Explicit-stack flattening of a type into its members: `or`, `?` and the two-sided fold union `("u" init ret)` (whose
/// value is either side) are spread, `?` adds `"nil"`; `any` is nil.
[[nodiscard]] AlVal xa_mty_members_loop(auto stk, auto subst, auto acc) {
  if (al_is_null(stk)) {
    return al_reverse(acc);
  } else {
    const auto d = xa_gtyp_deref(al_head(stk), subst);
    const auto rem = al_tail(stk);
    if (al_is_pair(d) && al_equal(al_head(d), "?")) {
      return xa_mty_members_loop(al_cons(al_nth(int64_t{1}, d), al_cons("nil", rem)), subst, acc);
    } else if (al_is_pair(d) && al_equal(al_head(d), "or") && al_is_pair(al_nth(int64_t{1}, d))) {
      return xa_mty_members_loop(xa_append_fast(al_nth(int64_t{1}, d), rem), subst, acc);
    } else if (al_is_pair(d) && al_equal(al_head(d), "u")) {
      return xa_mty_members_loop(
        al_cons(al_nth(int64_t{1}, d), al_cons(al_nth(int64_t{2}, d), rem)),
        subst,
        acc
      );
    } else if (al_truthy(xa_air_h2l_bce_mem_p(d, acc))) {
      return xa_mty_members_loop(rem, subst, acc);
    } else {
      return xa_mty_members_loop(rem, subst, al_cons(d, acc));
    }
  }
}

/// Members of type `t0`.
[[nodiscard]] AlVal xa_mty_members(auto t0, auto subst) {
  return xa_mty_members_loop(al_list(t0), subst, nullptr);
}

/// Nominal (struct or ADT) name a member denotes, else nil.
[[nodiscard]] AlVal xa_mty_nom(auto m) {
  if (al_is_str(m) && al_truthy(xa_typ_is_struct_p(m))) {
    return al_sub(m, int64_t{7}, al_len(m));
  } else if (al_is_pair(m) &&
    al_equal(al_head(m), "g") &&
    al_is_str(al_nth(int64_t{1}, m)) &&
    al_is_null(xa_gtrec_name_p(al_nth(int64_t{1}, m))) &&
    al_is_null(xa_str_in(
      al_nth(int64_t{1}, m),
      "vec",
      "list",
      "pvec",
      "map",
      "pair",
      "tuple",
      "pid",
      "future"
    ))) {
    return al_nth(int64_t{1}, m);
  } else {
    return nullptr;
  }
}

/// Variant classes `"D:<variant>"` of an ADT's raw variant list.
[[nodiscard]] AlVal xa_mty_var_classes(auto rawvars, auto acc) {
  if (al_is_null(rawvars)) {
    return al_reverse(acc);
  } else {
    const auto v = al_head(rawvars);
    return xa_mty_var_classes(
      al_tail(rawvars),
      al_cons(al_cat("D:", al_string_downcase(al_str(al_if(al_is_pair(v), [&]() { return al_head(v); }, [&]() { return v; })))), acc)
    );
  }
}

/// Classes of a nominal: one per variant for an ADT, `"S"` for a struct.
[[nodiscard]] AlVal xa_mty_nom_classes(auto nm, auto st0) {
  const auto tm = xa_sb_get_val(al_cat(" ?typmeta:", nm), st0);
  if (al_is_pair(tm) && al_truthy(al_nth(int64_t{3}, tm))) {
    return xa_mty_var_classes(al_nth(int64_t{2}, tm), nullptr);
  } else {
    return al_list("S");
  }
}

/// Classes a base-type string occupies (`"__unk__"` is an opaque unknown value of any runtime class).
[[nodiscard]] AlVal xa_mty_base_classes(auto m, auto st0) {
  if (al_equal(m, "__unk__")) {
    return al_list("ANY");
  } else if (al_truthy(xa_nt_code_p(m))) {
    return xa_mty_nt_classes(xa_nt_code_name(m), st0);
  } else if (al_truthy(xa_str_in(m, "i64", "fixnum"))) {
    return al_list("FIX");
  } else if (al_truthy(xa_str_in(m, "int", "integer"))) {
    return al_list("FIX", "BIG");
  } else if (al_truthy(xa_str_in(m, "num", "number"))) {
    return al_list("FIX", "BIG", "F64");
  } else if (al_equal(m, "f64")) {
    return al_list("F64");
  } else if (al_equal(m, "str")) {
    return al_list("STR");
  } else if (al_equal(m, "sym")) {
    return al_list("SYM", "T");
  } else if (al_truthy(xa_sym_lit_p(m))) {
    return al_list(al_cat("SYM:", xa_sym_lit_name(m)));
  } else if (al_equal(m, "bool")) {
    return al_list("T", "NIL");
  } else if (al_equal(m, "nil")) {
    return al_list("NIL");
  } else if (al_equal(m, "list")) {
    return al_list("NIL", "PAIR");
  } else if (al_equal(m, "pair")) {
    return al_list("PAIR");
  } else if (al_truthy(xa_str_in(m, "vec", "tuple"))) {
    return al_list("VEC");
  } else if (al_equal(m, "pvec")) {
    return al_list("PVEC");
  } else if (al_equal(m, "map")) {
    return al_list("MAP");
  } else if (al_truthy(xa_typ_is_struct_p(m))) {
    return xa_mty_nom_classes(al_sub(m, int64_t{7}, al_len(m)), st0);
  } else {
    return al_list(al_cat("K:", m));
  }
}

/// Classes of a newtype member: those of its erased base (a newtype has no runtime identity of its own), member by
/// member (`xa-nt-members` spreads a nullable or union base), so a newtype over a record is a map.
[[nodiscard]] AlVal xa_mty_nt_classes(auto n, auto st0) {
  return xa_mty_nt_cls_loop(xa_nt_members(xa_nte_name_code(n, st0)), st0, nullptr);
}

/// Classes of erased base member codes `cs`; an unknown, parametric or compound member is `"ANY"`.
[[nodiscard]] AlVal xa_mty_nt_cls_loop(auto cs, auto st0, auto acc) {
  if (al_is_null(cs)) {
    return acc;
  } else {
    const auto s = xa_mty_nt_base_str(al_head(cs));
    return xa_mty_nt_cls_loop(
      al_tail(cs),
      st0,
      al_if(al_is_null(s), [&]() { return al_cons("ANY", acc); }, [&]() { return xa_append_fast(xa_mty_base_classes(s, st0), acc); })
    );
  }
}

/// Base-type string the class and kind tables read for one erased newtype base member (a mono code): `i64` for the
/// fixnum code, `map` for a record, `tuple` for a tuple, the kind of a length-indexed vector; nil when unknown,
/// parametric, nullable or compound.
[[nodiscard]] AlVal xa_mty_nt_base_str(auto c) {
  if (al_equal(c, int64_t{1})) {
    return "i64";
  } else if (al_is_null(al_is_str(c))) {
    return nullptr;
  } else if (al_truthy(xa_typ_rec_code_p(c))) {
    return "map";
  } else if (al_truthy(xa_typ_is_tup_p(c))) {
    return "tuple";
  } else if (al_truthy(xa_typ_is_vecn_p(c))) {
    return xa_typ_vecn_kind(c);
  } else if (al_truthy(xa_typ_is_opt_p(c))) {
    return nullptr;
  } else {
    return c;
  }
}

/// Whether newtype pattern member `n` may accept class `cls`: exactly when its erased base's test does. The base test
/// sees the member's runtime value, so a newtype member is read through its own erased base; a base the runtime test
/// cannot check (`xa-mty-nt-test-all-p`) passes every value.
[[nodiscard]] AlVal xa_mty_nt_may_p(auto n, auto m, auto cls, auto cx) {
  const auto c = xa_nte_name_code(n, al_nth(int64_t{1}, cx));
  const auto rm = xa_mty_nt_rt_member(m, al_nth(int64_t{1}, cx));
  if (al_truthy(xa_mty_nt_test_all_p(c))) {
    return true;
  } else if (al_equal(c, int64_t{1})) {
    return xa_mty_str_may_p("i64", rm, cls, cx);
  } else {
    return xa_mty_str_may_p(c, rm, cls, cx);
  }
}

/// True when the runtime test of a newtype over erased base code `c` (`xa-nt-rep-test`) is `t`: the base has no
/// primitive guard and is no struct or ADT (a record, tuple, `bool`, nullable, union or parametric base).
[[nodiscard]] AlVal xa_mty_nt_test_all_p(auto c) {
  if (al_equal(c, int64_t{1})) {
    return nullptr;
  } else if (al_is_str(c)) {
    return (al_is_null(xa_air_l_cmod_prim_guard_expr(al_sym("v"), c)) &&
      al_is_null(xa_typ_is_struct_p(c)));
  } else {
    return true;
  }
}

/// Runtime view of a member for a base test: a newtype member (nominal code or generic term) carries no identity of
/// its own, so it reads as its erased base code (`P2` over struct `Pt` reads as `struct:pt`); other members are kept.
[[nodiscard]] AlVal xa_mty_nt_rt_member(auto m, auto st0) {
  if (al_truthy(xa_mty_nt_member_p(m, st0))) {
    return xa_nte_name_code(
      al_if(al_is_str(m), [&]() { return xa_nt_code_name(m); }, [&]() { return al_nth(int64_t{1}, m); }),
      st0
    );
  } else {
    return m;
  }
}

/// True when a value of member `m` may carry the runtime identity of struct or ADT `nm`, the member read through its
/// runtime view (`xa-mty-nt-rt-member`) with every nullable or union member of it spread (`xa-nt-members`), so a
/// newtype over `(? Pt)` or `(or Pt str)` carries `Pt` exactly as one over `Pt` does; an unknown base (`0`, a
/// parametric one included) may carry any.
[[nodiscard]] AlVal xa_mty_rt_nom_p(auto m, auto nm, auto st0) {
  return xa_mty_rt_nom_loop(xa_nt_members(xa_mty_nt_rt_member(m, st0)), nm);
}

/// True when some member code of `cs` denotes the struct or ADT `nm` or is unknown.
[[nodiscard]] AlVal xa_mty_rt_nom_loop(auto cs, auto nm) {
  if (al_is_null(cs)) {
    return nullptr;
  } else if (al_equal(al_head(cs), int64_t{0}) || al_equal(xa_mty_nom(al_head(cs)), nm)) {
    return true;
  } else {
    return xa_mty_rt_nom_loop(al_tail(cs), nm);
  }
}

/// True for a newtype member, a nominal code or a generic newtype term: it is erased to its base, so every test of
/// that base (a type, struct or variant pattern, a predicate) passes its values as it passes the base's own.
[[nodiscard]] AlVal xa_mty_nt_member_p(auto m, auto st0) {
  return al_or(
    xa_nt_code_p(m),
    [&]() -> AlVal {
      return (al_is_pair(m) &&
        al_equal(al_head(m), "g") &&
        al_is_str(al_nth(int64_t{1}, m)) &&
        (!(al_is_null(xa_nt_rep(al_nth(int64_t{1}, m), st0)))));
    }
  );
}

/// Runtime classes of one member; unknown and parametric members are `"ANY"`.
[[nodiscard]] AlVal xa_mty_classes(auto m, auto st0) {
  if (al_is_null(m)) {
    return al_list("ANY");
  } else if (al_is_str(m)) {
    return xa_mty_base_classes(m, st0);
  } else if (al_is_pair(m) && (al_equal(al_head(m), "g") || al_equal(al_head(m), "m"))) {
    const auto nm = al_nth(int64_t{1}, m);
    if (!(al_is_null(xa_nt_rep(nm, st0)))) {
      return xa_mty_nt_classes(nm, st0);
    } else if (al_truthy(xa_gtrec_name_p(nm))) {
      return al_list("R");
    } else if (al_equal(nm, "list")) {
      return al_list("NIL", "PAIR");
    } else if (al_equal(nm, "pair")) {
      return al_list("PAIR");
    } else if (al_truthy(xa_str_in(nm, "vec", "tuple"))) {
      return al_list("VEC");
    } else if (al_equal(nm, "pvec")) {
      return al_list("PVEC");
    } else if (al_equal(nm, "map")) {
      return al_list("MAP");
    } else if (al_truthy(xa_str_in(nm, "pid", "future"))) {
      return al_list(al_cat("K:", nm));
    } else {
      return xa_mty_nom_classes(nm, st0);
    }
  } else if (al_is_pair(m) && al_equal(al_head(m), "h")) {
    if (al_equal(al_nth(int64_t{1}, m), "vec")) {
      return al_list("VEC");
    } else {
      return al_list("NIL", "PAIR");
    }
  } else if (al_is_pair(m) && al_equal(al_head(m), "vn")) {
    if (al_equal(al_nth(int64_t{1}, m), "vec")) {
      return al_list("VEC");
    } else {
      return al_list(al_cat("K:", al_nth(int64_t{1}, m)));
    }
  } else if (al_is_pair(m) && al_equal(al_head(m), "fn")) {
    return al_list("K:fn");
  } else {
    return al_list("ANY");
  }
}

/// Atoms `(index . class)` of members `ms`.
[[nodiscard]] AlVal xa_mty_atoms(auto ms, auto i, auto st0, auto acc) {
  if (al_is_null(ms)) {
    return al_reverse(acc);
  } else {
    return xa_mty_atoms(
      al_tail(ms),
      (i + int64_t{1}),
      st0,
      xa_air_rt_qval_push_elems(xa_mty_classes(al_head(ms), st0), i, acc)
    );
  }
}

/// True when an atom list holds an `"ANY"` atom.
[[nodiscard]] AlVal xa_mty_has_any_p(auto atoms) {
  if (al_is_null(atoms)) {
    return nullptr;
  } else if (al_equal(al_tail(al_head(atoms)), "ANY")) {
    return true;
  } else {
    return xa_mty_has_any_p(al_tail(atoms));
  }
}

/// True when string `s` starts with `pfx`.
[[nodiscard]] AlVal xa_mty_pfx_p(auto s, auto pfx) {
  return (al_is_str(s) && (al_len(s) >= al_len(pfx)) && al_string_eq_at(s, int64_t{0}, pfx));
}

/// True when any raw type on worklist `stk` (outside quotes) contains an inline refinement spec `(Base binder pred ...)`.
[[nodiscard]] AlVal xa_mty_has_inline_ref_p(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else if (al_is_null(al_is_pair(al_head(stk)))) {
    return xa_mty_has_inline_ref_p(al_tail(stk));
  } else if (al_equal(xa_mpat_hn(al_head(stk)), "quote")) {
    return xa_mty_has_inline_ref_p(al_tail(stk));
  } else if (al_truthy(xa_mpat_refine_form_p(al_head(stk)))) {
    return true;
  } else if (al_truthy(xa_asm_proper_list_p(al_head(stk)))) {
    return xa_mty_has_inline_ref_p(xa_append_fast(al_tail(al_head(stk)), al_tail(stk)));
  } else {
    return xa_mty_has_inline_ref_p(al_tail(stk));
  }
}

/// Explicit-stack stripper replacing inline refinement specs `(Base binder pred ...)` with `Base` (outside quotes).
[[nodiscard]] AlVal xa_mty_strip_iref_eval(auto rt, auto kstk) {
  if (al_is_null(al_is_pair(rt))) {
    return xa_mty_strip_iref_cont(rt, kstk);
  } else if (al_equal(xa_mpat_hn(rt), "quote")) {
    return xa_mty_strip_iref_cont(rt, kstk);
  } else if (al_truthy(xa_mpat_refine_form_p(rt))) {
    return xa_mty_strip_iref_cont(al_head(rt), kstk);
  } else if (al_truthy(xa_asm_proper_list_p(rt)) && al_is_pair(al_tail(rt))) {
    return xa_mty_strip_iref_eval(
      al_nth(int64_t{1}, rt),
      al_cons(al_list(al_list(al_head(rt)), al_tail(al_tail(rt))), kstk)
    );
  } else {
    return xa_mty_strip_iref_cont(rt, kstk);
  }
}

/// Continuation step of `xa-mty-strip-iref-eval` rebuilding stripped compound raw types.
[[nodiscard]] AlVal xa_mty_strip_iref_cont(auto val, auto kstk) {
  if (al_is_null(kstk)) {
    return val;
  } else {
    const auto fr = al_head(kstk);
    const auto ndone = al_cons(val, al_nth(int64_t{0}, fr));
    const auto todo = al_nth(int64_t{1}, fr);
    if (al_is_pair(todo)) {
      return xa_mty_strip_iref_eval(
        al_head(todo),
        al_cons(al_list(ndone, al_tail(todo)), al_tail(kstk))
      );
    } else {
      return xa_mty_strip_iref_cont(al_reverse(ndone), al_tail(kstk));
    }
  }
}

/// Evaluates a raw pattern type into `(term . refined-p)`; the expander wraps types naming a refined alias in
/// `(__xa_refined T)`, and inline refinement specs `(Base binder pred ...)` strip to `Base` while marking `refined-p`.
[[nodiscard]] AlVal xa_mty_ty_term(auto rawt, auto cx) {
  if (al_equal(xa_mpat_hn(rawt), "__xa_refined")) {
    return al_cons(xa_gtyp_deref(
      xa_gtyp_raw_eval(
        al_nth(int64_t{1}, rawt),
        al_nth(int64_t{2}, cx),
        al_nth(int64_t{1}, cx),
        nullptr
      ),
      nullptr
    ), true);
  } else if (al_truthy(xa_mty_has_inline_ref_p(al_list(rawt)))) {
    return al_cons(xa_gtyp_deref(
      xa_gtyp_raw_eval(
        xa_mty_strip_iref_eval(rawt, nullptr),
        al_nth(int64_t{2}, cx),
        al_nth(int64_t{1}, cx),
        nullptr
      ),
      nullptr
    ), true);
  } else {
    return al_cons(xa_gtyp_deref(
      xa_gtyp_raw_eval(rawt, al_nth(int64_t{2}, cx), al_nth(int64_t{1}, cx), nullptr),
      nullptr
    ), nullptr);
  }
}

/// True when member `m` is statically a subtype of `tm`. `any` is never a subtype of a narrower type, and neither is a
/// member with an `any` hole (`(vec any)`, `(fn (any) i64)`) unless it equals `tm`: gradual unification would accept
/// it, but the runtime test checks no element, so the pattern would launder `any` into the narrower type.
[[nodiscard]] AlVal xa_mty_sub_p(auto m, auto tm, auto cx) {
  if (al_is_null(tm) || al_truthy(xa_gtyp_ea_p(tm))) {
    return true;
  } else if (al_is_null(m) || al_truthy(xa_gtyp_ea_p(m)) || al_equal(m, "__unk__")) {
    return nullptr;
  } else if (al_equal(m, tm)) {
    return true;
  } else if (al_truthy(xa_mty_holes_p(al_list(m), al_nth(int64_t{0}, cx), int64_t{0}))) {
    return nullptr;
  } else {
    return (!(al_is_null(al_head(xa_gtyp_unify_one(m, tm, al_nth(int64_t{3}, cx))))));
  }
}

/// True when a type term holds an `any` (nil), heterogeneous (`"__het__"`) or unresolved variable slot below its top
/// level (a length-indexed vector's element included), or is a bare container (`vec`, `list`, `map`, `fn`, ...)
/// whose elements are unknown.
[[nodiscard]] AlVal xa_mty_holes_p(auto stk, auto subst, auto n) {
  if (al_is_null(stk) || (n > int64_t{4096})) {
    return nullptr;
  } else {
    const auto d = xa_gtyp_deref(al_head(stk), subst);
    const auto rem = al_tail(stk);
    if ((n > int64_t{0}) && al_is_null(d)) {
      return true;
    } else if (al_is_pair(d) &&
      al_truthy(xa_str_in(al_head(d), "g", "h", "m")) &&
      al_is_pair(al_tail(d)) &&
      al_is_pair(al_tail(al_tail(d)))) {
      if (al_truthy(xa_air_dual_str_mem_p(nullptr, al_nth(int64_t{2}, d))) ||
        al_truthy(xa_air_dual_str_mem_p("__het__", al_nth(int64_t{2}, d)))) {
        return true;
      } else {
        return xa_mty_holes_p(xa_append_fast(al_nth(int64_t{2}, d), rem), subst, (n + int64_t{1}));
      }
    } else if (al_is_pair(d) && al_equal(al_head(d), "fn")) {
      if (al_truthy(xa_air_dual_str_mem_p(nullptr, al_nth(int64_t{1}, d))) ||
        al_is_null(al_nth(int64_t{2}, d))) {
        return true;
      } else {
        return xa_mty_holes_p(
          al_cons(al_nth(int64_t{2}, d), xa_append_fast(al_nth(int64_t{1}, d), rem)),
          subst,
          (n + int64_t{1})
        );
      }
    } else if (al_truthy(xa_gtyp_vn_p(d))) {
      if (al_is_null(xa_gtyp_deref(al_nth(int64_t{2}, d), subst)) ||
        al_equal(al_nth(int64_t{2}, d), "__het__")) {
        return true;
      } else {
        return xa_mty_holes_p(al_cons(al_nth(int64_t{2}, d), rem), subst, (n + int64_t{1}));
      }
    } else if (al_is_pair(d) && al_truthy(xa_str_in(al_head(d), "?", "or", "u"))) {
      return xa_mty_holes_p(xa_append_fast(xa_mty_members(d, subst), rem), subst, (n + int64_t{1}));
    } else if (al_is_pair(d) && al_equal(al_head(d), "uv")) {
      return true;
    } else if (al_is_str(d) &&
      al_truthy(xa_str_in(d, "vec", "list", "map", "pvec", "pair", "tuple", "fn", "pid", "future"))) {
      return true;
    } else {
      return xa_mty_holes_p(rem, subst, (n + int64_t{1}));
    }
  }
}

/// True when a type carries an effect claim of either polarity (what a runtime test cannot check).
[[nodiscard]] AlVal xa_mty_claim_p(auto t0, auto subst) {
  return al_or(
    xa_gtyp_eff_claim_pol_p(al_list(al_cons(t0, true)), subst, int64_t{0}),
    [&]() -> AlVal {
      return xa_gtyp_eff_claim_pol_p(al_list(al_cons(t0, nullptr)), subst, int64_t{0});
    }
  );
}

/// Explicit-stack exactness: passing the emitted test implies membership. Scalars, strict `bool`, singletons,
/// `any`, bare containers and monomorphic nominals are exact; records are exact when closed or anonymously open
/// with exact fields; parameterized types and row-variable records are not. A nominal's header test still passes a
/// plain vector or tuple forging its header, judged member by member (`xa-mty-forge-p`).
[[nodiscard]] AlVal xa_mty_exact_loop(auto stk, auto cx) {
  if (al_is_null(stk)) {
    return true;
  } else {
    const auto d = xa_gtyp_deref(al_head(stk), al_nth(int64_t{0}, cx));
    const auto rem = al_tail(stk);
    if (al_is_null(d)) {
      return xa_mty_exact_loop(rem, cx);
    } else if (al_is_pair(d) && al_truthy(xa_str_in(al_head(d), "?", "or", "u"))) {
      return xa_mty_exact_loop(xa_append_fast(xa_mty_members(d, al_nth(int64_t{0}, cx)), rem), cx);
    } else if (al_truthy(xa_nt_code_p(d))) {
      return nullptr;
    } else if (al_is_pair(d) &&
      al_equal(al_head(d), "g") &&
      (!(al_is_null(xa_nt_rep(al_nth(int64_t{1}, d), al_nth(int64_t{1}, cx)))))) {
      return nullptr;
    } else if (al_is_str(d)) {
      if (al_truthy(xa_typ_is_struct_p(d))) {
        const auto tm = xa_sb_get_val(
          al_cat(" ?typmeta:", al_sub(d, int64_t{7}, al_len(d))),
          al_nth(int64_t{1}, cx)
        );
        if (al_is_null(tm) || al_equal(al_nth(int64_t{0}, tm), int64_t{0})) {
          return xa_mty_exact_loop(rem, cx);
        } else {
          return nullptr;
        }
      } else {
        return xa_mty_exact_loop(rem, cx);
      }
    } else if (al_is_pair(d) &&
      al_equal(al_head(d), "g") &&
      al_truthy(xa_gtrec_name_p(al_nth(int64_t{1}, d)))) {
      const auto fv = xa_gtrec_flat(d, al_nth(int64_t{0}, cx));
      if (al_is_null(xa_gtrec_f_row(fv))) {
        return xa_mty_exact_loop(xa_mty_field_types(xa_gtrec_f_fields(fv), rem), cx);
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Pushes the types of record fields onto a worklist.
[[nodiscard]] AlVal xa_mty_field_types(auto fs, auto rem) {
  if (al_is_null(fs)) {
    return rem;
  } else {
    return xa_mty_field_types(al_tail(fs), al_cons(al_nth(int64_t{2}, al_head(fs)), rem));
  }
}

/// Exactness of a pattern type term (claims make any type inexact).
[[nodiscard]] AlVal xa_mty_exact_p(auto tm, auto refined, auto cx) {
  return al_and(
    al_is_null(refined),
    [&]() -> AlVal {
      return al_and(
        al_is_null(xa_mty_claim_p(tm, al_nth(int64_t{0}, cx))),
        [&]() -> AlVal {
          return xa_mty_exact_loop(al_list(tm), cx);
        }
      );
    }
  );
}

/// Classes the plain-vector predicate `vecp` passes.
[[nodiscard]] AlVal xa_mty_vecp_cls_p(auto cls) {
  return al_or(
    al_equal(cls, "VEC"),
    [&]() -> AlVal {
      return al_or(
        al_equal(cls, "S"),
        [&]() -> AlVal {
          return al_or(al_equal(cls, "PVEC"), [&]() -> AlVal { return xa_mty_pfx_p(cls, "D:"); });
        }
      );
    }
  );
}

/// True when a vector member's slot 0 may hold the header of a nominal of header kind `hk` (`xa-mty-hdr-kind`), so a
/// forged value of it may hide in it: some member of the slot's type has a runtime class such a header may occupy
/// (`xa-mty-hdr-cls-p`), an erased newtype (`Tag0` over `i64`, `(Wrap i64)`, one over `(? i64)`) read through its base
/// as `xa-mty-classes` reads it, since its values are the base's own. A newtype member over a vector carries type
/// arguments, not slots, so it may hold one.
[[nodiscard]] AlVal xa_mty_vec_sym_p(auto m, auto hk, auto cx) {
  if (al_is_pair(m) &&
    al_equal(al_head(m), "g") &&
    al_is_pair(al_nth(int64_t{2}, m)) &&
    al_is_null(xa_mty_nt_member_p(m, al_nth(int64_t{1}, cx)))) {
    return xa_mty_hdr_mems_p(
      xa_mty_members(al_head(al_nth(int64_t{2}, m)), al_nth(int64_t{0}, cx)),
      hk,
      al_nth(int64_t{1}, cx)
    );
  } else if (al_is_pair(m) && al_equal(al_head(m), "vn") && al_equal(al_nth(int64_t{1}, m), "vec")) {
    return xa_mty_hdr_mems_p(
      xa_mty_members(al_nth(int64_t{2}, m), al_nth(int64_t{0}, cx)),
      hk,
      al_nth(int64_t{1}, cx)
    );
  } else {
    return true;
  }
}

/// True when some member of `ms` may hold a header of kind `hk`: a heterogeneous slot, or one whose runtime classes may.
[[nodiscard]] AlVal xa_mty_hdr_mems_p(auto ms, auto hk, auto st0) {
  if (al_is_null(ms)) {
    return nullptr;
  } else if (al_equal(al_head(ms), "__het__") ||
    al_truthy(xa_mty_hdr_cls_p(xa_mty_classes(al_head(ms), st0), hk))) {
    return true;
  } else {
    return xa_mty_hdr_mems_p(al_tail(ms), hk, st0);
  }
}

/// True when class list `cs` holds a class a header of kind `hk` may occupy: an unknown value, a symbol (`t` and
/// singletons included) for a struct's tag (`"S"`), an integer for an ADT's variant tag (`"D"`), either for `"B"`.
[[nodiscard]] AlVal xa_mty_hdr_cls_p(auto cs, auto hk) {
  if (al_is_null(cs)) {
    return nullptr;
  } else if (al_equal(al_head(cs), "ANY") ||
    ((!(al_equal(hk, "D"))) &&
      (al_truthy(xa_str_in(al_head(cs), "SYM", "T")) ||
        al_truthy(xa_mty_pfx_p(al_head(cs), "SYM:")))) ||
    ((!(al_equal(hk, "S"))) && al_truthy(xa_str_in(al_head(cs), "FIX", "BIG")))) {
    return true;
  } else {
    return xa_mty_hdr_cls_p(al_tail(cs), hk);
  }
}

/// Header kind of nominal `nm`, as its emitted tests compare slot 0 with `eq`: `"S"` for a struct (its tag symbol),
/// `"D"` for an ADT (an integer variant tag), `"B"` (both) when the nominal is unknown.
[[nodiscard]] AlVal xa_mty_hdr_kind(auto nm, auto cx) {
  const auto tm = xa_sb_get_val(al_cat(" ?typmeta:", nm), al_nth(int64_t{1}, cx));
  if (al_is_null(al_is_pair(tm))) {
    return "B";
  } else if (al_truthy(al_nth(int64_t{3}, tm))) {
    return "D";
  } else {
    return "S";
  }
}

/// Nominal predicate inclusion: the nominal's own atoms (a newtype member read through its erased base, as the
/// runtime test sees it), plus plain vectors that may hold its header (forgeries).
[[nodiscard]] AlVal xa_mty_nom_may_p(auto nm, auto m, auto cls, auto cx) {
  return al_or(
    al_and(
      al_equal(cls, "VEC"),
      [&]() -> AlVal {
        return xa_mty_vec_sym_p(m, xa_mty_hdr_kind(nm, cx), cx);
      }
    ),
    [&]() -> AlVal {
      return al_and(
        xa_mty_rt_nom_p(m, nm, al_nth(int64_t{1}, cx)),
        [&]() -> AlVal {
          return al_or(al_equal(cls, "S"), [&]() -> AlVal { return xa_mty_pfx_p(cls, "D:"); });
        }
      );
    }
  );
}

/// Predicate inclusion for a base-type string member `tm` of a pattern type.
[[nodiscard]] AlVal xa_mty_str_may_p(auto tm, auto m, auto cls, auto cx) {
  if (al_truthy(xa_nt_code_p(tm))) {
    return xa_mty_nt_may_p(xa_nt_code_name(tm), m, cls, cx);
  } else if (al_truthy(xa_str_in(tm, "i64", "fixnum"))) {
    return al_equal(cls, "FIX");
  } else if (al_truthy(xa_str_in(tm, "int", "integer"))) {
    return xa_str_in(cls, "FIX", "BIG");
  } else if (al_truthy(xa_str_in(tm, "num", "number"))) {
    return xa_str_in(cls, "FIX", "BIG", "F64");
  } else if (al_equal(tm, "f64")) {
    return al_equal(cls, "F64");
  } else if (al_equal(tm, "str")) {
    return al_equal(cls, "STR");
  } else if (al_equal(tm, "sym")) {
    return al_or(
      al_equal(cls, "SYM"),
      [&]() -> AlVal {
        return al_or(al_equal(cls, "T"), [&]() -> AlVal { return xa_mty_pfx_p(cls, "SYM:"); });
      }
    );
  } else if (al_truthy(xa_sym_lit_p(tm))) {
    return (al_equal(cls, "SYM") || al_equal(cls, al_cat("SYM:", xa_sym_lit_name(tm))));
  } else if (al_equal(tm, "bool")) {
    return xa_str_in(cls, "T", "NIL");
  } else if (al_equal(tm, "nil")) {
    return al_equal(cls, "NIL");
  } else if (al_equal(tm, "list")) {
    return xa_str_in(cls, "NIL", "PAIR");
  } else if (al_equal(tm, "pair")) {
    return al_equal(cls, "PAIR");
  } else if (al_truthy(xa_str_in(tm, "vec", "tuple"))) {
    return xa_mty_vecp_cls_p(cls);
  } else if (al_equal(tm, "pvec")) {
    return al_equal(cls, "PVEC");
  } else if (al_equal(tm, "map")) {
    return xa_str_in(cls, "MAP", "R");
  } else if (al_truthy(xa_typ_is_struct_p(tm))) {
    return xa_mty_nom_may_p(al_sub(tm, int64_t{7}, al_len(tm)), m, cls, cx);
  } else {
    return al_equal(cls, al_cat("K:", tm));
  }
}

/// True when a record type member `tm` and a record member `m` are provably disjoint: a closed side lacks a key the
/// other requires, or a shared key carries two different singleton symbol types.
[[nodiscard]] AlVal xa_mty_recs_disjoint_p(auto tm, auto m, auto cx) {
  const auto a = xa_gtrec_flat(tm, al_nth(int64_t{0}, cx));
  const auto b = xa_gtrec_flat(m, al_nth(int64_t{0}, cx));
  return al_or(
    xa_mty_lacks_req_p(xa_gtrec_f_fields(a), b),
    [&]() -> AlVal {
      return al_or(
        xa_mty_lacks_req_p(xa_gtrec_f_fields(b), a),
        [&]() -> AlVal {
          return xa_mty_sing_clash_p(xa_gtrec_f_fields(a), xa_gtrec_f_fields(b), al_nth(int64_t{0}, cx));
        }
      );
    }
  );
}

/// True when closed record view `fv` lacks a key that field list `fs` requires.
[[nodiscard]] AlVal xa_mty_lacks_req_p(auto fs, auto fv) {
  if (al_truthy(xa_gtrec_f_open(fv))) {
    return nullptr;
  } else if (al_is_null(fs)) {
    return nullptr;
  } else if (al_truthy(al_nth(int64_t{1}, al_head(fs))) &&
    al_is_null(xa_air_opt_bw_head_group(xa_gtrec_f_fields(fv), al_head(al_head(fs))))) {
    return true;
  } else {
    return xa_mty_lacks_req_p(al_tail(fs), fv);
  }
}

/// True when some key of `as` and `bs` has two different singleton symbol types.
[[nodiscard]] AlVal xa_mty_sing_clash_p(auto as, auto bs, auto subst) {
  if (al_is_null(as)) {
    return nullptr;
  } else {
    const auto f = al_head(as);
    const auto g = xa_air_opt_bw_head_group(bs, al_head(f));
    const auto x = xa_gtyp_deref(al_nth(int64_t{2}, f), subst);
    const auto y = al_if(al_is_null(g), [&]() { return nullptr; }, [&]() { return xa_gtyp_deref(al_nth(int64_t{2}, g), subst); });
    if (al_truthy(xa_sym_lit_p(x)) && al_truthy(xa_sym_lit_p(y)) && (!(al_equal(x, y)))) {
      return true;
    } else {
      return xa_mty_sing_clash_p(al_tail(as), bs, subst);
    }
  }
}

/// Predicate inclusion for one member `tm` of a pattern type against atom `(m . cls)`.
[[nodiscard]] AlVal xa_mty_tm_may_p(auto tm, auto m, auto cls, auto cx) {
  if (al_truthy(xa_trdyn_mty_opaque_p(tm, m))) {
    return xa_mty_err(
      cx,
      al_cat("dyn values are opaque; call a trait method of ", xa_trdyn_mty_trait(m))
    );
  } else if (al_is_null(tm)) {
    return true;
  } else if (al_equal(cls, "ANY")) {
    return true;
  } else if (al_is_str(tm)) {
    return xa_mty_str_may_p(tm, m, cls, cx);
  } else if (al_is_pair(tm) && al_equal(al_head(tm), "g")) {
    const auto nm = al_nth(int64_t{1}, tm);
    if (al_truthy(xa_gtrec_name_p(nm))) {
      return (al_equal(cls, "MAP") ||
        (al_equal(cls, "R") && al_is_null(xa_mty_recs_disjoint_p(tm, m, cx))));
    } else if (al_equal(nm, "list")) {
      return xa_str_in(cls, "NIL", "PAIR");
    } else if (al_equal(nm, "pair")) {
      return al_equal(cls, "PAIR");
    } else if (al_truthy(xa_str_in(nm, "vec", "tuple"))) {
      return xa_mty_vecp_cls_p(cls);
    } else if (al_equal(nm, "pvec")) {
      return al_equal(cls, "PVEC");
    } else if (al_equal(nm, "map")) {
      return xa_str_in(cls, "MAP", "R");
    } else if (al_truthy(xa_str_in(nm, "pid", "future"))) {
      return al_equal(cls, al_cat("K:", nm));
    } else if (!(al_is_null(xa_nt_rep(nm, al_nth(int64_t{1}, cx))))) {
      return xa_mty_nt_may_p(nm, m, cls, cx);
    } else {
      return xa_mty_nom_may_p(nm, m, cls, cx);
    }
  } else if (al_is_pair(tm) && al_equal(al_head(tm), "vn")) {
    if (al_equal(al_nth(int64_t{1}, tm), "vec")) {
      return xa_mty_vecp_cls_p(cls);
    } else {
      return al_equal(cls, al_cat("K:", al_nth(int64_t{1}, tm)));
    }
  } else if (al_is_pair(tm) && al_equal(al_head(tm), "fn")) {
    return al_equal(cls, "K:fn");
  } else {
    return true;
  }
}

/// True when every value of atom `(m . cls)` passes member `tm`'s test and is a value of `tm` (`ex`: `t` exact,
/// `nil` non-refined inexact, `'ref` refined alias or inline refinement). Exactness never covers a newtype member,
/// and a refined pattern whose predicate was erased never covers any atom.
[[nodiscard]] AlVal xa_mty_tm_covers_p(auto tm, auto m, auto cls, auto ex, auto cx) {
  if (al_eq(ex, al_sym("ref"))) {
    return nullptr;
  } else if (al_is_null(tm)) {
    return true;
  } else if (al_equal(cls, "ANY")) {
    return nullptr;
  } else if (al_is_null(xa_mty_tm_may_p(tm, m, cls, cx))) {
    return nullptr;
  } else if (al_equal(cls, "R")) {
    return xa_mty_sub_p(m, tm, cx);
  } else if (al_equal(cls, "SYM") && al_truthy(xa_sym_lit_p(tm))) {
    return nullptr;
  } else if (al_equal(cls, "VEC") && (!al_is_null(xa_mty_nom(tm)))) {
    return nullptr;
  } else if (al_equal(cls, "MAP") &&
    al_is_pair(tm) &&
    al_equal(al_head(tm), "g") &&
    al_truthy(xa_gtrec_name_p(al_nth(int64_t{1}, tm)))) {
    return nullptr;
  } else {
    return al_or(
      (al_eq(ex, true) && al_is_null(xa_mty_nt_member_p(m, al_nth(int64_t{1}, cx)))),
      [&]() -> AlVal {
        return xa_mty_sub_p(m, tm, cx);
      }
    );
  }
}

/// True when some member of `tms` satisfies `xa-mty-tm-may-p`.
[[nodiscard]] AlVal xa_mty_tms_may_p(auto tms, auto m, auto cls, auto cx) {
  if (al_is_null(tms)) {
    return nullptr;
  } else if (al_truthy(xa_mty_tm_may_p(al_head(tms), m, cls, cx))) {
    return true;
  } else {
    return xa_mty_tms_may_p(al_tail(tms), m, cls, cx);
  }
}

/// True when some member of `tms` covers the atom.
[[nodiscard]] AlVal xa_mty_tms_covers_p(auto tms, auto m, auto cls, auto ex, auto cx) {
  if (al_is_null(tms)) {
    return nullptr;
  } else if (al_truthy(xa_mty_tm_covers_p(al_head(tms), m, cls, ex, cx))) {
    return true;
  } else {
    return xa_mty_tms_covers_p(al_tail(tms), m, cls, ex, cx);
  }
}

/// `(members . exactness)` of a raw pattern type (`'ref` when refined, else `t`/`nil`).
[[nodiscard]] AlVal xa_mty_ty_info(auto rawt, auto cx) {
  const auto tr = xa_mty_ty_term(rawt, cx);
  return al_cons(xa_mty_members(al_head(tr), al_nth(int64_t{0}, cx)), al_if(al_truthy(al_tail(tr)), [&]() { return al_sym("ref"); }, [&]() { return xa_mty_exact_p(al_head(tr), nullptr, cx); }));
}

/// True when a record pattern summary (fields `fs`, closed flag) can never match record member `m`.
[[nodiscard]] AlVal xa_mty_pat_rec_disjoint_p(auto closed, auto fs, auto m, auto cx) {
  const auto fv = xa_gtrec_flat(m, al_nth(int64_t{0}, cx));
  return al_or(
    al_and(closed, [&]() -> AlVal { return xa_mty_omits_req_p(xa_gtrec_f_fields(fv), fs); }),
    [&]() -> AlVal {
      return xa_mty_pat_key_clash_p(fs, fv, cx);
    }
  );
}

/// True when a closed pattern's field summaries `fs` omit a required key of record fields `rfs`.
[[nodiscard]] AlVal xa_mty_omits_req_p(auto rfs, auto fs) {
  if (al_is_null(rfs)) {
    return nullptr;
  } else if (al_truthy(al_nth(int64_t{1}, al_head(rfs))) &&
    al_is_null(al_assoc(al_head(al_head(rfs)), fs))) {
    return true;
  } else {
    return xa_mty_omits_req_p(al_tail(rfs), fs);
  }
}

/// True when a required pattern key is missing from a closed record, or a singleton literal sub-pattern meets a
/// different singleton field type.
[[nodiscard]] AlVal xa_mty_pat_key_clash_p(auto fs, auto fv, auto cx) {
  if (al_is_null(fs)) {
    return nullptr;
  } else {
    const auto pf = al_head(fs);
    const auto rf = xa_air_opt_bw_head_group(xa_gtrec_f_fields(fv), al_head(pf));
    const auto sub = al_nth(int64_t{2}, pf);
    const auto ft = al_if(al_is_null(rf), [&]() { return nullptr; }, [&]() { return xa_gtyp_deref(al_nth(int64_t{2}, rf), al_nth(int64_t{0}, cx)); });
    if (al_is_null(rf) &&
      al_is_null(xa_gtrec_f_open(fv)) &&
      al_equal(al_nth(int64_t{1}, pf), "req")) {
      return true;
    } else if (al_equal(al_head(sub), "sym") &&
      al_truthy(xa_sym_lit_p(ft)) &&
      (!(al_equal(ft, al_cat("sym:", al_nth(int64_t{1}, sub)))))) {
      return true;
    } else {
      return xa_mty_pat_key_clash_p(al_tail(fs), fv, cx);
    }
  }
}

/// Raises a checker diagnostic in the current function.
[[nodiscard]] AlVal xa_mty_err(auto cx, auto msg) {
  throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_nth(int64_t{4}, cx), al_cat(": ", msg)))));
}

/// Display of a raw pattern type (a refined alias shows its own name).
[[nodiscard]] AlVal xa_mty_raw_disp(auto rawt) {
  if (al_equal(xa_mpat_hn(rawt), "__xa_refined") &&
    al_is_pair(al_tail(al_tail(rawt))) &&
    al_is_str(al_nth(int64_t{2}, rawt))) {
    return al_nth(int64_t{2}, rawt);
  } else {
    return al_format_sexp(rawt);
  }
}

/// Display of a checker type term.
[[nodiscard]] AlVal xa_mty_fmt(auto t0, auto cx) {
  if (al_is_null(t0)) {
    return "any";
  } else {
    return xa_gtyp_fmt_eval(t0, al_nth(int64_t{0}, cx), nullptr);
  }
}

/// Predicate inclusion for a literal pattern of kind `k`.
[[nodiscard]] AlVal xa_mty_lit_may_p(auto k, auto cls) {
  if (al_equal(k, "str")) {
    return al_equal(cls, "STR");
  } else if (al_equal(k, "fix")) {
    return al_equal(cls, "FIX");
  } else if (al_equal(k, "big")) {
    return al_equal(cls, "BIG");
  } else if (al_equal(k, "f64")) {
    return al_equal(cls, "F64");
  } else if (al_equal(k, "vec")) {
    return xa_mty_vecp_cls_p(cls);
  } else {
    return true;
  }
}

/// True when some summary of `ss` may match the atom.
[[nodiscard]] AlVal xa_mty_sums_may_p(auto ss, auto m, auto cls, auto cx) {
  if (al_is_null(ss)) {
    return nullptr;
  } else if (al_truthy(xa_mty_sum_may_p(al_head(ss), m, cls, cx))) {
    return true;
  } else {
    return xa_mty_sums_may_p(al_tail(ss), m, cls, cx);
  }
}

/// True when a value of atom `(m . cls)` may match an arm with summary `s`.
[[nodiscard]] AlVal xa_mty_sum_may_p(auto s, auto m, auto cls, auto cx) {
  const auto k = al_head(s);
  if (al_equal(k, "or")) {
    return xa_mty_sums_may_p(al_nth(int64_t{1}, s), m, cls, cx);
  } else if (al_equal(k, "w")) {
    return true;
  } else if (al_equal(cls, "ANY")) {
    return true;
  } else if (al_equal(k, "nil")) {
    return al_equal(cls, "NIL");
  } else if (al_equal(k, "t")) {
    return al_equal(cls, "T");
  } else if (al_equal(k, "sym")) {
    return (al_equal(cls, "SYM") || al_equal(cls, al_cat("SYM:", al_nth(int64_t{1}, s))));
  } else if (al_equal(k, "lit")) {
    return xa_mty_lit_may_p(al_nth(int64_t{1}, s), cls);
  } else if (al_equal(k, "pair")) {
    return al_equal(cls, "PAIR");
  } else if (al_equal(k, "vec")) {
    return xa_mty_vecp_cls_p(cls);
  } else if (al_equal(k, "ty")) {
    return xa_mty_tms_may_p(al_head(xa_mty_ty_info(al_nth(int64_t{1}, s), cx)), m, cls, cx);
  } else if (al_equal(k, "rec")) {
    return (al_equal(cls, "MAP") ||
      (al_equal(cls, "R") &&
        al_is_null(xa_mty_pat_rec_disjoint_p(al_nth(int64_t{1}, s), al_nth(int64_t{2}, s), m, cx))));
  } else if (al_equal(k, "var")) {
    return al_or(
      al_and(al_equal(cls, "VEC"), [&]() -> AlVal { return xa_mty_vec_sym_p(m, "D", cx); }),
      [&]() -> AlVal {
        return al_and(
          al_equal(cls, al_cat("D:", al_nth(int64_t{2}, s))),
          [&]() -> AlVal {
            return xa_mty_rt_nom_p(m, al_nth(int64_t{1}, s), al_nth(int64_t{1}, cx));
          }
        );
      }
    );
  } else if (al_equal(k, "struct")) {
    return al_or(
      al_and(al_equal(cls, "VEC"), [&]() -> AlVal { return xa_mty_vec_sym_p(m, "S", cx); }),
      [&]() -> AlVal {
        return al_and(
          al_equal(cls, "S"),
          [&]() -> AlVal {
            return xa_mty_rt_nom_p(m, al_nth(int64_t{1}, s), al_nth(int64_t{1}, cx));
          }
        );
      }
    );
  } else {
    return true;
  }
}

/// True when some summary of `ss` covers the atom.
[[nodiscard]] AlVal xa_mty_sums_covers_p(auto ss, auto m, auto cls, auto cx) {
  if (al_is_null(ss)) {
    return nullptr;
  } else if (al_truthy(xa_mty_sum_covers_p(al_head(ss), m, cls, cx))) {
    return true;
  } else {
    return xa_mty_sums_covers_p(al_tail(ss), m, cls, cx);
  }
}

/// True when every value of atom `(m . cls)` matches an (unguarded) arm with summary `s`.
[[nodiscard]] AlVal xa_mty_sum_covers_p(auto s, auto m, auto cls, auto cx) {
  const auto k = al_head(s);
  if (al_equal(k, "or")) {
    return xa_mty_sums_covers_p(al_nth(int64_t{1}, s), m, cls, cx);
  } else if (al_equal(k, "w")) {
    return true;
  } else if (al_equal(k, "nil")) {
    return al_equal(cls, "NIL");
  } else if (al_equal(k, "t")) {
    return al_equal(cls, "T");
  } else if (al_equal(k, "sym")) {
    return al_equal(cls, al_cat("SYM:", al_nth(int64_t{1}, s)));
  } else if (al_equal(k, "pair")) {
    return al_and(al_nth(int64_t{1}, s), [&]() -> AlVal { return al_equal(cls, "PAIR"); });
  } else if (al_equal(k, "ty")) {
    return al_and(
      al_nth(int64_t{2}, s),
      [&]() -> AlVal {
        return [&]() -> AlVal {
          const auto ti = xa_mty_ty_info(al_nth(int64_t{1}, s), cx);
          return xa_mty_tms_covers_p(al_head(ti), m, cls, al_tail(ti), cx);
        }();
      }
    );
  } else if (al_equal(k, "rec")) {
    return xa_mty_rec_covers_p(al_nth(int64_t{1}, s), al_nth(int64_t{2}, s), m, cls, cx);
  } else if (al_equal(k, "var")) {
    return al_and(
      al_nth(int64_t{3}, s),
      [&]() -> AlVal {
        return (al_equal(cls, al_cat("D:", al_nth(int64_t{2}, s))) &&
          al_equal(xa_mty_nom(m), al_nth(int64_t{1}, s)));
      }
    );
  } else if (al_equal(k, "struct")) {
    return al_and(
      al_nth(int64_t{2}, s),
      [&]() -> AlVal {
        return (al_equal(cls, "S") && al_equal(xa_mty_nom(m), al_nth(int64_t{1}, s)));
      }
    );
  } else {
    return nullptr;
  }
}

/// True when a record field sub-pattern summary accepts every value of field type `ft`.
[[nodiscard]] AlVal xa_mty_sub_ok_p(auto sub, auto ft, auto cx) {
  const auto d = xa_gtyp_deref(ft, al_nth(int64_t{0}, cx));
  if (al_equal(al_head(sub), "w")) {
    return true;
  } else if (al_equal(al_head(sub), "sym")) {
    return al_equal(d, al_cat("sym:", al_nth(int64_t{1}, sub)));
  } else if (al_equal(al_head(sub), "nil")) {
    return al_equal(d, "nil");
  } else if (al_equal(al_head(sub), "rec")) {
    return al_and(
      xa_gtrec_term_p(d),
      [&]() -> AlVal {
        return xa_mty_rec_covers_p(al_nth(int64_t{1}, sub), al_nth(int64_t{2}, sub), d, "R", cx);
      }
    );
  } else if (al_equal(al_head(sub), "ty")) {
    return al_and(
      al_nth(int64_t{2}, sub),
      [&]() -> AlVal {
        return xa_mty_ty_covers_all_p(al_nth(int64_t{1}, sub), d, cx);
      }
    );
  } else {
    return nullptr;
  }
}

/// True when type pattern `rawt` covers every atom of type `d` (a nested type pattern on a record field).
[[nodiscard]] AlVal xa_mty_ty_covers_all_p(auto rawt, auto d, auto cx) {
  const auto ti = xa_mty_ty_info(rawt, cx);
  const auto ms = xa_mty_members(d, al_nth(int64_t{0}, cx));
  return xa_mty_covers_atoms_p(
    xa_mty_atoms(ms, int64_t{0}, al_nth(int64_t{1}, cx), nullptr),
    ms,
    al_head(ti),
    al_tail(ti),
    cx
  );
}

/// True when every atom is covered by some member of `tms`.
[[nodiscard]] AlVal xa_mty_covers_atoms_p(auto atoms, auto ms, auto tms, auto ex, auto cx) {
  if (al_is_null(atoms)) {
    return true;
  } else if (al_truthy(xa_mty_tms_covers_p(
    tms,
    al_nth(al_head(al_head(atoms)), ms),
    al_tail(al_head(atoms)),
    ex,
    cx
  ))) {
    return xa_mty_covers_atoms_p(al_tail(atoms), ms, tms, ex, cx);
  } else {
    return nullptr;
  }
}

/// True when every pattern field summary matches every value of record view `fv`.
[[nodiscard]] AlVal xa_mty_rec_fields_ok_p(auto fs, auto fv, auto cx) {
  if (al_is_null(fs)) {
    return true;
  } else {
    const auto pf = al_head(fs);
    const auto mode = al_nth(int64_t{1}, pf);
    const auto rf = xa_air_opt_bw_head_group(xa_gtrec_f_fields(fv), al_head(pf));
    const auto ok = [&]() -> AlVal {
      if (al_is_null(rf)) {
        return (al_equal(mode, "dflt") ||
          (al_equal(mode, "opt") &&
            (al_equal(al_head(al_nth(int64_t{2}, pf)), "w") ||
              (al_equal(al_head(al_nth(int64_t{2}, pf)), "nil") && al_is_null(xa_gtrec_f_open(fv))))));
      } else if (al_truthy(al_nth(int64_t{1}, rf))) {
        return xa_mty_sub_ok_p(al_nth(int64_t{2}, pf), al_nth(int64_t{2}, rf), cx);
      } else if (al_equal(mode, "req")) {
        return nullptr;
      } else if (al_equal(mode, "dflt")) {
        return true;
      } else {
        return (al_equal(al_head(al_nth(int64_t{2}, pf)), "w") && true);
      }
    }();
    return al_and(ok, [&]() -> AlVal { return xa_mty_rec_fields_ok_p(al_tail(fs), fv, cx); });
  }
}

/// True when every key of record fields `rfs` is listed in pattern fields `fs`.
[[nodiscard]] AlVal xa_mty_all_listed_p(auto rfs, auto fs) {
  if (al_is_null(rfs)) {
    return true;
  } else if (al_is_null(al_assoc(al_head(al_head(rfs)), fs))) {
    return nullptr;
  } else {
    return xa_mty_all_listed_p(al_tail(rfs), fs);
  }
}

/// Record pattern coverage: a closed pattern listing every key of a closed record, or an open pattern listing only
/// keys the record declares, with irrefutable (or the field's singleton) sub-patterns; `(record &open)` covers maps.
[[nodiscard]] AlVal xa_mty_rec_covers_p(auto closed, auto fs, auto m, auto cls, auto cx) {
  if (al_equal(cls, "MAP")) {
    return ((!al_truthy(closed)) && al_is_null(fs));
  } else if (al_equal(cls, "R")) {
    const auto fv = xa_gtrec_flat(m, al_nth(int64_t{0}, cx));
    return al_and(
      al_or(
        (!al_truthy(closed)),
        [&]() -> AlVal {
          return al_and(
            al_is_null(xa_gtrec_f_open(fv)),
            [&]() -> AlVal {
              return xa_mty_all_listed_p(xa_gtrec_f_fields(fv), fs);
            }
          );
        }
      ),
      [&]() -> AlVal {
        return xa_mty_rec_fields_ok_p(fs, fv, cx);
      }
    );
  } else {
    return nullptr;
  }
}

/// Atoms of `atoms` not covered by any summary of `sums`.
[[nodiscard]] AlVal xa_mty_uncovered(auto atoms, auto sums, auto ms, auto cx, auto acc) {
  if (al_is_null(atoms)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(atoms);
    return xa_mty_uncovered(
      al_tail(atoms),
      sums,
      ms,
      cx,
      al_if(al_truthy(xa_mty_sums_covers_p(sums, al_nth(al_head(a), ms), al_tail(a), cx)), [&]() { return acc; }, [&]() { return al_cons(a, acc); })
    );
  }
}

/// True when summary `s` may match some atom of `atoms`.
[[nodiscard]] AlVal xa_mty_any_may_p(auto s, auto atoms, auto ms, auto cx) {
  if (al_is_null(atoms)) {
    return nullptr;
  } else if (al_truthy(xa_mty_sum_may_p(s, al_nth(al_head(al_head(atoms)), ms), al_tail(al_head(atoms)), cx))) {
    return true;
  } else {
    return xa_mty_any_may_p(s, al_tail(atoms), ms, cx);
  }
}

/// Display of an atom for the exhaustiveness diagnostic.
[[nodiscard]] AlVal xa_mty_atom_disp(auto a, auto ms, auto cx) {
  const auto cls = al_tail(a);
  const auto m = al_nth(al_head(a), ms);
  if (al_equal(cls, "FIX")) {
    return "i64";
  } else if (al_equal(cls, "BIG")) {
    return "int outside i64";
  } else if (al_equal(cls, "F64")) {
    return "f64";
  } else if (al_equal(cls, "STR")) {
    return "str";
  } else if (al_equal(cls, "SYM")) {
    return "sym";
  } else if (al_equal(cls, "T")) {
    return "t";
  } else if (al_equal(cls, "NIL")) {
    return "nil";
  } else if (al_equal(cls, "PAIR")) {
    return "non-empty list";
  } else if (al_truthy(xa_mty_pfx_p(cls, "SYM:"))) {
    return al_cat("'", al_sub(cls, int64_t{4}, al_len(cls)));
  } else if (al_truthy(xa_mty_pfx_p(cls, "D:"))) {
    return al_cat("variant ", al_cat(al_sub(cls, int64_t{2}, al_len(cls)), al_cat(" of ", xa_mty_fmt(m, cx))));
  } else {
    return xa_mty_fmt(m, cx);
  }
}

/// Admissibility (rule 2) of a top-level type pattern against the residual atoms.
[[nodiscard]] AlVal xa_mty_chk_admissible(auto s, auto res, auto ms, auto st, auto cx) {
  const auto tr = xa_mty_ty_term(al_nth(int64_t{1}, s), cx);
  const auto tms = xa_mty_members(al_head(tr), al_nth(int64_t{0}, cx));
  const auto ex = al_if(al_truthy(al_tail(tr)), [&]() { return al_sym("ref"); }, [&]() { return xa_mty_exact_p(al_head(tr), nullptr, cx); });
  return xa_mty_adm_loop(res, tms, al_head(tr), ex, al_nth(int64_t{1}, s), ms, st, cx);
}

/// Walks the residual atoms for `xa-mty-chk-admissible`; an exact pattern decides every member but a newtype one,
/// whose erased values pass the test without being values of the pattern type, and a forgery of a nominal member of
/// the pattern (`xa-mty-tms-forge-p`).
[[nodiscard]] AlVal xa_mty_adm_loop(auto res, auto tms, auto term, auto ex, auto rawt, auto ms, auto st, auto cx) {
  if (al_is_null(res)) {
    return true;
  } else {
    const auto a = al_head(res);
    const auto m = al_nth(al_head(a), ms);
    const auto cls = al_tail(a);
    if (al_truthy(xa_mty_adm_bad_p(m, cls, tms, term, ex, cx))) {
      return xa_mty_err(
        cx,
        al_cat("type pattern ", al_cat(xa_mty_raw_disp(rawt), al_cat(" cannot be decided against ", al_cat(xa_mty_fmt(st, cx), al_cat(": ", al_cat(xa_mty_fmt(m, cx), al_cat(" passes the same runtime test", xa_mty_adm_hint(
          m,
          al_or(
            xa_mty_nt_member_p(m, al_nth(int64_t{1}, cx)),
            [&]() -> AlVal {
              return xa_mty_nt_tms_may_p(tms, m, cls, cx);
            }
          ),
          cx
        ))))))))
      );
    } else {
      return xa_mty_adm_loop(al_tail(res), tms, term, ex, rawt, ms, st, cx);
    }
  }
}

/// True when atom `(m . cls)` passes the test of pattern members `tms` (of type `term`, exact when `ex` is `t`,
/// refined when `ex` is `'ref`) without being a value of it: an erased refined pattern never decides any passing atom.
[[nodiscard]] AlVal xa_mty_adm_bad_p(auto m, auto cls, auto tms, auto term, auto ex, auto cx) {
  return al_and(
    xa_mty_tms_may_p(tms, m, cls, cx),
    [&]() -> AlVal {
      return al_and(
        (al_eq(ex, al_sym("ref")) || al_equal(cls, "ANY") || al_is_null(xa_mty_sub_p(m, term, cx))),
        [&]() -> AlVal {
          return al_or(
            (!(al_eq(ex, true))),
            [&]() -> AlVal {
              return al_or(
                xa_mty_nt_member_p(m, al_nth(int64_t{1}, cx)),
                [&]() -> AlVal {
                  return xa_mty_tms_forge_p(tms, m, cls, cx);
                }
              );
            }
          );
        }
      );
    }
  );
}

/// True when atom `(m . cls)` passes the test of a struct or ADT member of pattern members `tms` as a forgery of it
/// (`xa-mty-forge-p`, every variant of an ADT considered), which no exactness of the pattern decides, or the test of a
/// record member holding such a field (`xa-mty-rec-fld-bad-p`).
[[nodiscard]] AlVal xa_mty_tms_forge_p(auto tms, auto m, auto cls, auto cx) {
  if (al_is_null(tms)) {
    return nullptr;
  } else if (al_truthy(xa_mty_tm_forge_p(al_head(tms), m, cls, cx))) {
    return true;
  } else {
    return xa_mty_tms_forge_p(al_tail(tms), m, cls, cx);
  }
}

/// `xa-mty-tms-forge-p` for one pattern member `tm` whose test the atom may pass: a nominal (no newtype), or a record.
[[nodiscard]] AlVal xa_mty_tm_forge_p(auto tm, auto m, auto cls, auto cx) {
  const auto nm = xa_mty_nom(tm);
  if (al_truthy(xa_mty_nt_member_p(tm, al_nth(int64_t{1}, cx)))) {
    return nullptr;
  } else if (al_is_null(xa_mty_tm_may_p(tm, m, cls, cx))) {
    return nullptr;
  } else if (!al_is_null(nm)) {
    return xa_mty_forge_p(nm, nullptr, m, cls, cx);
  } else if (al_is_pair(tm) &&
    al_equal(al_head(tm), "g") &&
    al_truthy(xa_gtrec_name_p(al_nth(int64_t{1}, tm)))) {
    return xa_mty_rec_fld_bad_p(tm, m, cx);
  } else {
    return nullptr;
  }
}

/// True when the record type pattern member `tm` (exact, so every field type is) would read a field of member `m` its
/// test does not decide: the field's type is not admissible (`xa-mty-adm-bad-p`) against the type `m` gives the key
/// (`xa-mty-key-type`), so `(: r (record (:d DO)))` cannot read a forging `(tuple i64 UserId)`, a type parameter or a
/// newtype over `DO` under `:d` as a `DO`, exactly as `(record (:d (: d DO)))` cannot.
[[nodiscard]] AlVal xa_mty_rec_fld_bad_p(auto tm, auto m, auto cx) {
  return xa_mty_rec_fld_loop(xa_gtrec_f_fields(xa_gtrec_flat(tm, al_nth(int64_t{0}, cx))), m, cx);
}

/// Worker of `xa-mty-rec-fld-bad-p` over the pattern's fields `(key required type)`.
[[nodiscard]] AlVal xa_mty_rec_fld_loop(auto fs, auto m, auto cx) {
  if (al_is_null(fs)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto kt = xa_mty_key_type(m, al_head(al_head(fs)), cx);
    return al_and(
      (!(al_eq(kt, al_sym("none")))),
      [&]() -> AlVal {
        return xa_mty_type_adm_bad_p(al_nth(int64_t{2}, al_head(fs)), kt, cx);
      }
    );
  }())) {
    return true;
  } else {
    return xa_mty_rec_fld_loop(al_tail(fs), m, cx);
  }
}

/// Value type member `m` gives key `k` under a record test: a record's declared field type (`'none` when a closed one
/// lacks the key or `m` is a length-indexed vector, never a map), a typed map's value type, a rigid member itself, and
/// for a key an open record does not declare a rigid unknown (its value may be anything, as `xa-mty-open-field` has
/// it, never a gradual `any`), else `any`.
[[nodiscard]] AlVal xa_mty_key_type(auto m, auto k, auto cx) {
  if (al_is_null(m)) {
    return nullptr;
  } else if (al_is_pair(m) &&
    al_equal(al_head(m), "g") &&
    al_truthy(xa_gtrec_name_p(al_nth(int64_t{1}, m)))) {
    const auto fv = xa_gtrec_flat(m, al_nth(int64_t{0}, cx));
    const auto rf = xa_air_opt_bw_head_group(xa_gtrec_f_fields(fv), k);
    if (!al_is_null(rf)) {
      return al_nth(int64_t{2}, rf);
    } else if (al_truthy(xa_gtrec_f_open(fv))) {
      return al_list("tp", "__xa_open_key");
    } else {
      return al_sym("none");
    }
  } else if (al_is_pair(m) &&
    al_truthy(xa_str_in(al_head(m), "g", "m")) &&
    al_equal(al_nth(int64_t{1}, m), "map") &&
    al_is_pair(al_tail(al_nth(int64_t{2}, m)))) {
    if (al_equal(xa_gtyp_deref(al_nth(int64_t{1}, al_nth(int64_t{2}, m)), al_nth(int64_t{0}, cx)), "__het__")) {
      return nullptr;
    } else {
      return al_nth(int64_t{1}, al_nth(int64_t{2}, m));
    }
  } else if (al_is_pair(m) && al_equal(al_head(m), "vn")) {
    return al_sym("none");
  } else if (al_truthy(xa_mty_rigid_p(m))) {
    return m;
  } else {
    return nullptr;
  }
}

/// True when pattern type `tk` is not admissible against some atom of type `kt` (`xa-mty-adm-bad-p`).
[[nodiscard]] AlVal xa_mty_type_adm_bad_p(auto tk, auto kt, auto cx) {
  const auto ms = xa_mty_members(kt, al_nth(int64_t{0}, cx));
  return xa_mty_atoms_adm_bad_p(
    xa_mty_atoms(ms, int64_t{0}, al_nth(int64_t{1}, cx), nullptr),
    ms,
    xa_mty_members(tk, al_nth(int64_t{0}, cx)),
    tk,
    xa_mty_exact_p(tk, nullptr, cx),
    cx
  );
}

/// Worker of `xa-mty-type-adm-bad-p` over the atoms of `ms`.
[[nodiscard]] AlVal xa_mty_atoms_adm_bad_p(auto atoms, auto ms, auto tms, auto tk, auto ex, auto cx) {
  if (al_is_null(atoms)) {
    return nullptr;
  } else if (al_truthy(xa_mty_adm_bad_p(
    al_nth(al_head(al_head(atoms)), ms),
    al_tail(al_head(atoms)),
    tms,
    tk,
    ex,
    cx
  ))) {
    return true;
  } else {
    return xa_mty_atoms_adm_bad_p(al_tail(atoms), ms, tms, tk, ex, cx);
  }
}

/// Advice closing an admissibility diagnostic for member `m`: a newtype on either side (`nt`) shares its base's
/// representation, so no runtime test separates them; a type parameter or a length-indexed vector may hold any
/// representation (`xa-mty-rigid-p`); an `any` value may be a vector forging the header; otherwise an earlier arm or an
/// element test does.
[[nodiscard]] AlVal xa_mty_adm_hint(auto m, auto nt, auto cx) {
  if (al_truthy(nt)) {
    return " (a newtype is erased to its base representation, so no runtime test tells them apart)";
  } else if (al_truthy(xa_mty_rigid_p(m))) {
    return " (its values may have any representation, so no runtime test tells them apart)";
  } else if (al_is_null(m) || al_equal(m, "__unk__")) {
    return " (an any value may be a vector forging its header, so no runtime test decides it; give the value a precise type)";
  } else {
    return al_cat(" (match ", al_cat(xa_mty_fmt(m, cx), " first or test the elements)"));
  }
}

/// True when a newtype member of pattern members `tms` may accept atom `(m . cls)`.
[[nodiscard]] AlVal xa_mty_nt_tms_may_p(auto tms, auto m, auto cls, auto cx) {
  if (al_is_null(tms)) {
    return nullptr;
  } else if (al_truthy(xa_mty_nt_member_p(al_head(tms), al_nth(int64_t{1}, cx))) &&
    al_truthy(xa_mty_tm_may_p(al_head(tms), m, cls, cx))) {
    return true;
  } else {
    return xa_mty_nt_tms_may_p(al_tail(tms), m, cls, cx);
  }
}

/// Admissibility of a struct, variant or record arm (summary `s`, an `or` of them included) against the residual atoms
/// `res`: a newtype member over that nominal (`(or P2 Pt)` for `(Pt a b)`, `(or Sh Shape)` for `(Circle r)`), or over a
/// map, record or unknown base for a record arm (`(or FakeRec (record (:f Port)))`), passes the arm's test exactly as
/// the base's own values do, so the arm could neither tell them apart nor keep its identity; a plain vector or an
/// unknown value forging the nominal's header is refused as a type pattern of that nominal is (`xa-mty-nom-forge-p`).
[[nodiscard]] AlVal xa_mty_chk_nom_adm(auto s, auto pat, auto res, auto ms, auto st, auto cx) {
  const auto a = xa_mty_nom_nt_hit(al_list(s), res, ms, cx);
  if (al_is_null(a)) {
    return true;
  } else {
    const auto m = al_nth(al_head(a), ms);
    return xa_mty_err(
      cx,
      al_cat("pattern ", al_cat(al_format_sexp(pat), al_cat(" cannot be decided against ", al_cat(xa_mty_fmt(st, cx), al_cat(": ", al_cat(xa_mty_fmt(m, cx), al_cat(" passes the same runtime test", xa_mty_adm_hint(m, xa_mty_nt_member_p(m, al_nth(int64_t{1}, cx)), cx))))))))
    );
  }
}

/// First residual atom a struct, variant or record summary on the worklist `stk` (an `or` spread) cannot decide (a
/// newtype member matching through its erased base, or a forgery), else nil; an atom, so an `any` member is a hit too.
[[nodiscard]] AlVal xa_mty_nom_nt_hit(auto stk, auto res, auto ms, auto cx) {
  if (al_is_null(stk)) {
    return nullptr;
  } else if (al_equal(al_head(al_head(stk)), "or") && al_is_pair(al_nth(int64_t{1}, al_head(stk)))) {
    return xa_mty_nom_nt_hit(
      xa_append_fast(al_nth(int64_t{1}, al_head(stk)), al_tail(stk)),
      res,
      ms,
      cx
    );
  } else if (al_truthy(xa_str_in(al_head(al_head(stk)), "struct", "var", "rec"))) {
    const auto a = al_if(al_equal(al_head(al_head(stk)), "rec"), [&]() { return xa_mty_rec_nt_atom(al_head(stk), res, ms, cx); }, [&]() { return xa_mty_nom_nt_atom(al_head(stk), res, ms, cx); });
    if (al_is_null(a)) {
      return xa_mty_nom_nt_hit(al_tail(stk), res, ms, cx);
    } else {
      return a;
    }
  } else {
    return xa_mty_nom_nt_hit(al_tail(stk), res, ms, cx);
  }
}

/// First atom of `res` with a newtype member that record summary `s` may match (its erased base is a map, a record or
/// unknown, `xa-mty-nt-classes`), else nil.
[[nodiscard]] AlVal xa_mty_rec_nt_atom(auto s, auto res, auto ms, auto cx) {
  if (al_is_null(res)) {
    return nullptr;
  } else {
    const auto m = al_nth(al_head(al_head(res)), ms);
    if (al_truthy(xa_mty_nt_member_p(m, al_nth(int64_t{1}, cx))) &&
      al_truthy(xa_mty_sum_may_p(s, m, al_tail(al_head(res)), cx))) {
      return al_head(res);
    } else {
      return xa_mty_rec_nt_atom(s, al_tail(res), ms, cx);
    }
  }
}

/// First atom of `res` that struct or variant summary `s` cannot decide: a newtype member whose erased base is the
/// nominal of `s` at the atom class `s` tests (`"S"`, or `"D:<variant>"`) or is unknown (an `"ANY"` atom: a parametric
/// base, a generic newtype over `(? (D a))` included), or a forgery of the nominal (`xa-mty-nom-forge-p`), else nil.
[[nodiscard]] AlVal xa_mty_nom_nt_atom(auto s, auto res, auto ms, auto cx) {
  if (al_is_null(res)) {
    return nullptr;
  } else {
    const auto m = al_nth(al_head(al_head(res)), ms);
    const auto cls = al_tail(al_head(res));
    if ((al_truthy(xa_mty_nt_member_p(m, al_nth(int64_t{1}, cx))) &&
        (al_equal(cls, "ANY") ||
          (al_truthy(xa_mty_rt_nom_p(m, al_nth(int64_t{1}, s), al_nth(int64_t{1}, cx))) &&
            al_truthy((al_equal(al_head(s), "var") ? al_equal(cls, al_cat("D:", al_nth(int64_t{2}, s))) : al_equal(cls, "S")))))) ||
      al_truthy(xa_mty_nom_forge_p(s, m, cls, cx))) {
      return al_head(res);
    } else {
      return xa_mty_nom_nt_atom(s, al_tail(res), ms, cx);
    }
  }
}

/// True when atom `(m . cls)` may forge the nominal of struct or variant summary `s` (`xa-mty-forge-p`, for the
/// summary's own variant).
[[nodiscard]] AlVal xa_mty_nom_forge_p(auto s, auto m, auto cls, auto cx) {
  return xa_mty_forge_p(
    al_nth(int64_t{1}, s),
    al_if(al_equal(al_head(s), "var"), [&]() { return al_nth(int64_t{2}, s); }, [&]() { return nullptr; }),
    m,
    cls,
    cx
  );
}

/// True when atom `(m . cls)` may pass the header test of struct or ADT `nm` (of its variant `v`, of any variant when
/// `v` is nil) without being a value of it, so a pattern of `nm` would type what it reads as the declared fields: a
/// plain vector that may hold the header (`xa-mty-vec-sym-p`) when `nm` is inexact (parameterized, or holding a refined
/// newtype or an effect claim) or its slots do not soundly fill the fields (`xa-mty-vec-forge-bad-p`; the header test
/// checks the tag and the length, never a field, while no plain vector passes the test of a raw unboxed struct,
/// `xa-mty-raw-struct-p`), a value of a known type whose classes are unknown (`xa-mty-rigid-p`), or an `any` / `"__unk__"`
/// value when no unknown value may be cast to `nm` (`xa-gtyp-eff-cast-bad-p`), when `m` is `"__unk__"` on a boxed nominal,
/// or under `--strict-types` when a boxed nominal pattern would type a declared field (`xa-mty-payload-p`). Unboxed raw
/// structs are exempt for both `any` and `"__unk__"` because their module-qualified raw tag cannot be forged by a vector.
[[nodiscard]] AlVal xa_mty_forge_p(auto nm, auto v, auto m, auto cls, auto cx) {
  const auto nt = xa_mty_open_adt(al_cat("struct:", nm), cx);
  if (al_equal(cls, "VEC")) {
    return al_and(
      xa_mty_vec_sym_p(m, xa_mty_hdr_kind(nm, cx), cx),
      [&]() -> AlVal {
        return al_or(
          al_is_null(xa_mty_exact_p(nt, nullptr, cx)),
          [&]() -> AlVal {
            return al_and(
              al_is_null(xa_mty_raw_struct_p(nm, cx)),
              [&]() -> AlVal {
                return xa_mty_vec_forge_bad_p(nm, v, m, cx);
              }
            );
          }
        );
      }
    );
  } else if (al_equal(cls, "ANY")) {
    return al_or(
      xa_mty_rigid_p(m),
      [&]() -> AlVal {
        return al_or(
          (al_equal(m, "__unk__") && al_is_null(xa_mty_raw_struct_p(nm, cx))),
          [&]() -> AlVal {
            return al_or(
              xa_gtyp_eff_cast_bad_p(nt, al_nth(int64_t{0}, cx)),
              [&]() -> AlVal {
                return al_and(
                  al_is_null(m),
                  [&]() -> AlVal {
                    return al_and(
                      al_is_null(xa_mty_raw_struct_p(nm, cx)),
                      [&]() -> AlVal {
                        return al_and(
                          xa_gtyp_subst_strict_p(al_nth(int64_t{0}, cx)),
                          [&]() -> AlVal {
                            return xa_mty_payload_p(nm, v, cx);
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
}

/// True when a pattern of nominal `nm` types a declared field: its variant `v` has one (an unknown variant fails
/// closed), some variant has one when `v` is nil, the struct has one; an unknown nominal fails closed.
[[nodiscard]] AlVal xa_mty_payload_p(auto nm, auto v, auto cx) {
  const auto tm = xa_sb_get_val(al_cat(" ?typmeta:", nm), al_nth(int64_t{1}, cx));
  if (al_is_null(al_is_pair(tm))) {
    return true;
  } else if (al_truthy(al_nth(int64_t{3}, tm))) {
    return xa_mty_vars_payload_p(al_nth(int64_t{2}, tm), v);
  } else {
    return al_is_pair(al_nth(int64_t{2}, tm));
  }
}

/// Worker of `xa-mty-payload-p` over an ADT's raw variants `(name T ...)` (a nullary one lists no type).
[[nodiscard]] AlVal xa_mty_vars_payload_p(auto vs, auto v) {
  if (al_is_null(vs)) {
    return (!al_is_null(v));
  } else if ((!al_is_null(v)) &&
    (!(al_equal(al_string_downcase(al_str(al_if(al_is_pair(al_head(vs)), [&]() { return al_head(al_head(vs)); }, [&]() { return al_head(vs); }))), v)))) {
    return xa_mty_vars_payload_p(al_tail(vs), v);
  } else if (al_is_pair(al_head(vs)) && al_is_pair(al_tail(al_head(vs)))) {
    return true;
  } else if (al_is_null(v)) {
    return xa_mty_vars_payload_p(al_tail(vs), v);
  } else {
    return nullptr;
  }
}

/// True when struct `nm` has the unboxed raw `f64` or `i64` representation codegen picks (a monomorphic struct of one to
/// six such fields, `xa-typ-all-f64-fields-p`, `xa-typ-all-i64-fields-p`), whose header test no plain vector passes.
[[nodiscard]] AlVal xa_mty_raw_struct_p(auto nm, auto cx) {
  const auto rec = xa_sb_get_val(al_cat("struct:", nm), al_nth(int64_t{1}, cx));
  return al_and(
    al_is_pair(rec),
    [&]() -> AlVal {
      return al_and(
        al_is_int(al_head(rec)),
        [&]() -> AlVal {
          return al_and(
            (al_head(rec) >= int64_t{0}),
            [&]() -> AlVal {
              return al_and(
                al_is_null(xa_typ_stypes_generic_p(al_cat("struct:", nm), al_nth(int64_t{1}, cx))),
                [&]() -> AlVal {
                  return al_or(
                    xa_typ_all_f64_fields_p(al_tail(rec)),
                    [&]() -> AlVal {
                      return xa_typ_all_i64_fields_p(al_tail(rec));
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

/// True for a member of a known type whose runtime classes are unknown (a rigid type parameter `("tp" a)`, a
/// length-indexed vector): unlike `any`, which casts gradually, its values are never values of a nominal, yet any of
/// them may pass the nominal's test (a type parameter may stand for a forging tuple, or for the nominal at other type
/// arguments). An unbound inference variable is gradual; applications, heterogeneous vectors and functions have
/// classes of their own (`xa-mty-classes`).
[[nodiscard]] AlVal xa_mty_rigid_p(auto m) {
  return (al_is_pair(m) && (!(al_truthy(xa_str_in(al_head(m), "uv", "g", "m", "h", "fn", "vn")))));
}

/// True when vector member `m` may pass the header test of a variant `v` of the claim-free monomorphic nominal `nm` (of
/// every variant when `v` is nil, of the struct itself) holding slots that do not soundly fill the variant's declared
/// fields (`xa-mty-slots-ok-p`), which a pattern of it would read at their declared types; an unknown nominal fails
/// closed.
[[nodiscard]] AlVal xa_mty_vec_forge_bad_p(auto nm, auto v, auto m, auto cx) {
  const auto tm = xa_sb_get_val(al_cat(" ?typmeta:", nm), al_nth(int64_t{1}, cx));
  if (al_is_null(al_is_pair(tm))) {
    return true;
  } else if (al_truthy(al_nth(int64_t{3}, tm))) {
    return xa_mty_vars_bad_p(al_nth(int64_t{2}, tm), v, al_nth(int64_t{1}, tm), m, cx, nullptr);
  } else {
    return xa_mty_flds_bad_p(al_nth(int64_t{2}, tm), al_nth(int64_t{1}, tm), m, cx);
  }
}

/// Worker of `xa-mty-vec-forge-bad-p` over an ADT's raw variants `(name T ...)` (a nullary one lists no type); `hit`
/// records that variant `v` was met, so a variant missing from the declaration fails closed.
[[nodiscard]] AlVal xa_mty_vars_bad_p(auto vs, auto v, auto tps, auto m, auto cx, auto hit) {
  if (al_is_null(vs)) {
    return ((!al_is_null(v)) && al_is_null(hit));
  } else if (al_is_pair(al_head(vs)) &&
    (al_is_null(v) || al_equal(al_string_downcase(al_str(al_head(al_head(vs)))), v))) {
    if (al_truthy(xa_mty_flds_bad_p(al_tail(al_head(vs)), tps, m, cx))) {
      return true;
    } else {
      return xa_mty_vars_bad_p(al_tail(vs), v, tps, m, cx, true);
    }
  } else {
    return xa_mty_vars_bad_p(al_tail(vs), v, tps, m, cx, hit);
  }
}

/// True when vector member `m` may hold `n + 1` slots for the `n` raw field types `raws` (declared under parameters
/// `tps`, read as the claim tables read declarations) and its slots do not soundly fill them.
[[nodiscard]] AlVal xa_mty_flds_bad_p(auto raws, auto tps, auto m, auto cx) {
  const auto ss = xa_mty_vec_slots(m, xa_list_len(raws), cx);
  if (al_eq(ss, al_sym("none"))) {
    return nullptr;
  } else if (al_eq(ss, al_sym("bad"))) {
    return true;
  } else {
    return al_is_null(xa_mty_slots_ok_p(
      ss,
      xa_gtyp_raw_list(
        raws,
        xa_gtyp_claim_tmap(tps, nullptr),
        al_nth(int64_t{1}, cx),
        nullptr
      ),
      cx
    ));
  }
}

/// Types of slots 1..`n` of a value of vector member `m` with the `n + 1` slots a header test for `n` fields requires:
/// a `(vec T)` repeats `T`, a tuple or a heterogeneous vector gives its own slots (an unknown one, and every slot of a
/// bare vector, is `any`); `'none` when no value of `m` has that length (a tuple of another arity), `'bad` for an erased
/// newtype, whose base slots are not read here.
[[nodiscard]] AlVal xa_mty_vec_slots(auto m, auto n, auto cx) {
  if (al_truthy(xa_mty_nt_member_p(m, al_nth(int64_t{1}, cx)))) {
    return al_sym("bad");
  } else if (al_is_pair(m) &&
    al_truthy(xa_str_in(al_head(m), "g", "m")) &&
    al_equal(al_nth(int64_t{1}, m), "vec") &&
    al_is_pair(al_nth(int64_t{2}, m))) {
    return xa_mty_rep_n(al_head(al_nth(int64_t{2}, m)), n, nullptr);
  } else if (al_is_pair(m) &&
    al_truthy(xa_str_in(al_head(m), "g", "m")) &&
    al_equal(al_nth(int64_t{1}, m), "tuple") &&
    al_is_pair(al_nth(int64_t{2}, m))) {
    if (al_equal(xa_list_len(al_nth(int64_t{2}, m)), (n + int64_t{1}))) {
      return al_tail(al_nth(int64_t{2}, m));
    } else {
      return al_sym("none");
    }
  } else if (al_is_pair(m) && al_equal(al_head(m), "vn") && al_equal(al_nth(int64_t{1}, m), "vec")) {
    const auto ln = xa_vlu_deref_len(al_nth(int64_t{3}, m), al_nth(int64_t{0}, cx));
    if (al_is_int(ln) && (!(al_equal(ln, (n + int64_t{1}))))) {
      return al_sym("none");
    } else {
      return xa_mty_rep_n(al_nth(int64_t{2}, m), n, nullptr);
    }
  } else if (al_is_pair(m) && al_equal(al_head(m), "h")) {
    return xa_mty_het_slots(
      al_if(al_is_pair(al_tail(al_tail(m))), [&]() { return al_nth(int64_t{2}, m); }, [&]() { return nullptr; }),
      int64_t{1},
      n,
      nullptr
    );
  } else {
    return xa_mty_rep_n(nullptr, n, nullptr);
  }
}

/// A list of `n` copies of `x`.
[[nodiscard]] AlVal xa_mty_rep_n(auto x, auto n, auto acc) {
  if (n > int64_t{0}) {
    return xa_mty_rep_n(x, (n - int64_t{1}), al_cons(x, acc));
  } else {
    return acc;
  }
}

/// Slots `i`..`n` of heterogeneous slot types `ds` (`any` past its end).
[[nodiscard]] AlVal xa_mty_het_slots(auto ds, auto i, auto n, auto acc) {
  if (i > n) {
    return al_reverse(acc);
  } else {
    return xa_mty_het_slots(ds, (i + int64_t{1}), n, al_cons(xa_nth_safe(i, ds), acc));
  }
}

/// True when slot types `ss` soundly fill field types `fs`, position by position (`xa-mty-slot-ok-p`).
[[nodiscard]] AlVal xa_mty_slots_ok_p(auto ss, auto fs, auto cx) {
  if (al_is_null(ss) || al_is_null(fs)) {
    return true;
  } else if (al_truthy(xa_mty_slot_ok_p(al_head(ss), al_head(fs), cx))) {
    return xa_mty_slots_ok_p(al_tail(ss), al_tail(fs), cx);
  } else {
    return nullptr;
  }
}

/// True when every value of slot type `s` is a value of field type `f` (`xa-mty-sub-p`), or, outside `--strict-types`,
/// `s` is unknown or holds an `any` hole and unifies with `f` gradually (refused for a field making a claim, as an `any`
/// value cast to the nominal itself is).
[[nodiscard]] AlVal xa_mty_slot_ok_p(auto s, auto f, auto cx) {
  return al_or(
    xa_mty_sub_p(s, f, cx),
    [&]() -> AlVal {
      return al_and(
        al_is_null(xa_gtyp_subst_strict_p(al_nth(int64_t{0}, cx))),
        [&]() -> AlVal {
          return al_and(
            al_or(
              al_is_null(xa_gtyp_deref(s, al_nth(int64_t{0}, cx))),
              [&]() -> AlVal {
                return xa_mty_holes_p(al_list(s), al_nth(int64_t{0}, cx), int64_t{0});
              }
            ),
            [&]() -> AlVal {
              return (!(al_is_null(al_head(xa_gtyp_unify_one(s, f, al_nth(int64_t{3}, cx))))));
            }
          );
        }
      );
    }
  );
}

/// Record members of `ms`.
[[nodiscard]] AlVal xa_mty_rec_members(auto ms, auto acc) {
  if (al_is_null(ms)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(ms)) &&
    al_equal(al_head(al_head(ms)), "g") &&
    al_truthy(xa_gtrec_name_p(al_nth(int64_t{1}, al_head(ms))))) {
    return xa_mty_rec_members(al_tail(ms), al_cons(al_head(ms), acc));
  } else {
    return xa_mty_rec_members(al_tail(ms), acc);
  }
}

/// Record pattern rules (rule 5) against a scrutinee with exactly one record member `r`: unknown keys and
/// `:opt` on a required key.
[[nodiscard]] AlVal xa_mty_chk_rec_single(auto fs, auto r, auto cx) {
  if (al_is_null(fs)) {
    return true;
  } else {
    const auto pf = al_head(fs);
    const auto fv = xa_gtrec_flat(r, al_nth(int64_t{0}, cx));
    const auto rf = xa_air_opt_bw_head_group(xa_gtrec_f_fields(fv), al_head(pf));
    if (al_is_null(rf) && al_is_null(xa_gtrec_f_open(fv))) {
      return xa_mty_err(
        cx,
        al_cat("record pattern key ", al_cat(al_head(pf), al_cat(" is not a key of ", xa_mty_fmt(r, cx))))
      );
    } else if ((!al_is_null(rf)) &&
      al_truthy(al_nth(int64_t{1}, rf)) &&
      (!(al_equal(al_nth(int64_t{1}, pf), "req")))) {
      return xa_mty_err(
        cx,
        al_cat("key ", al_cat(al_head(pf), al_cat(" is required in ", al_cat(xa_mty_fmt(r, cx), "; drop :opt"))))
      );
    } else {
      return xa_mty_chk_rec_single(al_tail(fs), r, cx);
    }
  }
}

/// Rule 5 for a top-level record arm `i`.
[[nodiscard]] AlVal xa_mty_chk_rec_arm(auto s, [[maybe_unused]] auto pat, [[maybe_unused]] auto i, auto atoms, auto ms, [[maybe_unused]] auto st, auto cx) {
  const auto rms = xa_mty_rec_members(ms, nullptr);
  if (al_is_pair(rms) &&
    al_is_null(al_tail(rms)) &&
    al_is_null(xa_mty_has_any_p(atoms)) &&
    al_equal(xa_list_len(ms), int64_t{1})) {
    return xa_mty_chk_rec_single(al_nth(int64_t{2}, s), al_head(rms), cx);
  } else if (al_is_pair(rms) && al_is_null(al_tail(rms))) {
    return xa_mty_chk_rec_opt_only(al_nth(int64_t{2}, s), al_head(rms), cx);
  } else {
    return true;
  }
}

/// `:opt` on a key the single record member requires.
[[nodiscard]] AlVal xa_mty_chk_rec_opt_only(auto fs, auto r, auto cx) {
  if (al_is_null(fs)) {
    return true;
  } else {
    const auto pf = al_head(fs);
    const auto rf = xa_air_opt_bw_head_group(
      xa_gtrec_f_fields(xa_gtrec_flat(r, al_nth(int64_t{0}, cx))),
      al_head(pf)
    );
    if ((!al_is_null(rf)) &&
      al_truthy(al_nth(int64_t{1}, rf)) &&
      (!(al_equal(al_nth(int64_t{1}, pf), "req")))) {
      return xa_mty_err(
        cx,
        al_cat("key ", al_cat(al_head(pf), al_cat(" is required in ", al_cat(xa_mty_fmt(r, cx), "; drop :opt"))))
      );
    } else {
      return xa_mty_chk_rec_opt_only(al_tail(fs), r, cx);
    }
  }
}

/// Reachability (rule 8) and the never-matching arm diagnostic (rule 5).
[[nodiscard]] AlVal xa_mty_chk_reach(auto s, auto pat, auto i, auto res, auto atoms, auto ms, auto st, auto cx) {
  if (al_truthy(xa_mty_any_may_p(s, res, ms, cx))) {
    return true;
  } else if (al_is_null(xa_mty_any_may_p(s, atoms, ms, cx))) {
    return xa_mty_err(
      cx,
      al_cat("match arm ", al_cat(al_str(i), al_cat(" (", al_cat(al_format_sexp(pat), al_cat(") can never match ", xa_mty_fmt(st, cx))))))
    );
  } else {
    return xa_mty_err(
      cx,
      al_cat("unreachable match arm ", al_cat(al_str(i), al_cat(" (", al_cat(al_format_sexp(pat), "): every value it matches is matched by an earlier arm"))))
    );
  }
}

/// Missing variants recorded by the expander's matrix for data type `d`, or `'all` when `d` has no entry.
[[nodiscard]] AlVal xa_mty_info_missing(auto d, auto info) {
  if (al_is_null(info)) {
    return al_sym("all");
  } else if (al_equal(al_head(al_head(info)), d)) {
    return al_nth(int64_t{2}, al_head(info));
  } else {
    return xa_mty_info_missing(d, al_tail(info));
  }
}

/// True when an atom list holds a gradual `any` member (plain `any`, explicit `("ea")`, or an unbound inference
/// variable) rather than a rigid type parameter `("tp" ...)` or opaque `"__unk__"`.
[[nodiscard]] AlVal xa_mty_gradual_any_p(auto atoms, auto ms) {
  if (al_is_null(atoms)) {
    return nullptr;
  } else if (al_equal(al_tail(al_head(atoms)), "ANY") &&
    al_truthy([&]() -> AlVal {
      const auto m = al_nth(al_head(al_head(atoms)), ms);
      return al_or(
        al_is_null(m),
        [&]() -> AlVal {
          return al_or(
            xa_gtyp_ea_p(m),
            [&]() -> AlVal {
              return (al_is_pair(m) && al_equal(al_head(m), "uv"));
            }
          );
        }
      );
    }())) {
    return true;
  } else {
    return xa_mty_gradual_any_p(al_tail(atoms), ms);
  }
}

/// Exhaustiveness (rule 7): every residual atom must be covered by the variant matrix, unless a gradual `any` atom
/// exists outside `--strict-types` (rigid type parameters `("tp" ...)` and opaque `"__unk__"` always require coverage).
[[nodiscard]] AlVal xa_mty_chk_exhaust(auto res, auto atoms, auto ms, auto st, auto info, auto cx) {
  if (al_is_null(xa_gtyp_subst_strict_p(al_nth(int64_t{0}, cx))) &&
    al_truthy(xa_mty_gradual_any_p(atoms, ms))) {
    return true;
  } else if (al_is_null(res)) {
    return true;
  } else {
    const auto a = al_head(res);
    const auto cls = al_tail(a);
    const auto miss = al_if(al_truthy(xa_mty_pfx_p(cls, "D:")), [&]() { return xa_mty_info_missing(xa_mty_nom(al_nth(al_head(a), ms)), info); }, [&]() { return al_sym("all"); });
    if ((!(al_eq(miss, al_sym("all")))) &&
      al_is_null(xa_air_dual_str_mem_p(al_sub(cls, int64_t{2}, al_len(cls)), miss))) {
      return xa_mty_chk_exhaust(al_tail(res), atoms, ms, st, info, cx);
    } else {
      return xa_mty_err(
        cx,
        al_cat("non-exhaustive match on ", al_cat(xa_mty_fmt(st, cx), al_cat(": missing ", xa_mty_atom_disp(a, ms, cx))))
      );
    }
  }
}

/// Applies rule 5 (`xa-mty-chk-rec-arm`) to a top-level record summary and every record leaf inside a top-level `or`.
[[nodiscard]] AlVal xa_mty_chk_rec_arms(auto stk, auto pat, auto i, auto atoms, auto ms, auto st, auto cx) {
  if (al_is_null(stk)) {
    return true;
  } else if (al_equal(al_head(al_head(stk)), "or") && al_is_pair(al_nth(int64_t{1}, al_head(stk)))) {
    return xa_mty_chk_rec_arms(
      xa_append_fast(al_nth(int64_t{1}, al_head(stk)), al_tail(stk)),
      pat,
      i,
      atoms,
      ms,
      st,
      cx
    );
  } else if (al_equal(al_head(al_head(stk)), "rec")) {
    [[maybe_unused]] const auto _ok = xa_mty_chk_rec_arm(al_head(stk), pat, i, atoms, ms, st, cx);
    return xa_mty_chk_rec_arms(al_tail(stk), pat, i, atoms, ms, st, cx);
  } else {
    return xa_mty_chk_rec_arms(al_tail(stk), pat, i, atoms, ms, st, cx);
  }
}

/// Walks the arms of a typed match: admissibility, record rules, reachability, then exhaustiveness.
[[nodiscard]] AlVal xa_mty_arm_loop(auto arms, auto i, auto res, auto atoms, auto ms, auto st, auto info, auto cx) {
  if (al_is_null(arms)) {
    return xa_mty_chk_exhaust(res, atoms, ms, st, info, cx);
  } else {
    const auto a = al_head(arms);
    const auto pat = al_nth(int64_t{0}, a);
    const auto s = al_nth(int64_t{1}, a);
    [[maybe_unused]] const auto _adm = al_if(al_equal(al_head(s), "ty"), [&]() { return xa_mty_chk_admissible(s, res, ms, st, cx); }, [&]() { return true; });
    [[maybe_unused]] const auto _nom = al_if(al_truthy(xa_str_in(al_head(s), "struct", "var", "or", "rec")), [&]() { return xa_mty_chk_nom_adm(s, pat, res, ms, st, cx); }, [&]() { return true; });
    [[maybe_unused]] const auto _rec = al_if(al_truthy(xa_str_in(al_head(s), "rec", "or")), [&]() { return xa_mty_chk_rec_arms(al_list(s), pat, i, atoms, ms, st, cx); }, [&]() { return true; });
    [[maybe_unused]] const auto _reach = al_if(al_truthy(al_nth(int64_t{3}, a)), [&]() { return true; }, [&]() { return xa_mty_chk_reach(s, pat, i, res, atoms, ms, st, cx); });
    const auto nres = al_if(al_truthy(al_nth(int64_t{2}, a)), [&]() { return res; }, [&]() { return xa_mty_uncovered(res, al_list(s), ms, cx, nullptr); });
    return xa_mty_arm_loop(al_tail(arms), (i + int64_t{1}), nres, atoms, ms, st, info, cx);
  }
}

/// Analysis of a typed match over scrutinee type `st`.
[[nodiscard]] AlVal xa_mty_analyze(auto st, auto arms, auto info, auto cx) {
  const auto ms = xa_mty_members(st, al_nth(int64_t{0}, cx));
  const auto atoms = xa_mty_atoms(ms, int64_t{0}, al_nth(int64_t{1}, cx), nullptr);
  return xa_mty_arm_loop(arms, int64_t{1}, atoms, atoms, ms, st, info, cx);
}

/// First newtype member of type `t0` erased to the struct or ADT named `nm` (its values pass every pattern of `nm`),
/// else nil.
[[nodiscard]] AlVal xa_mty_nt_over_nom(auto t0, auto nm, auto cx) {
  return xa_mty_nt_over_loop(xa_mty_members(t0, al_nth(int64_t{0}, cx)), nm, cx);
}

/// Worker of `xa-mty-nt-over-nom` over the members `ms`.
[[nodiscard]] AlVal xa_mty_nt_over_loop(auto ms, auto nm, auto cx) {
  if (al_is_null(ms)) {
    return nullptr;
  } else if (al_truthy(xa_mty_nt_member_p(al_head(ms), al_nth(int64_t{1}, cx))) &&
    al_truthy(xa_mty_rt_nom_p(al_head(ms), nm, al_nth(int64_t{1}, cx)))) {
    return al_head(ms);
  } else {
    return xa_mty_nt_over_loop(al_tail(ms), nm, cx);
  }
}

/// Admissibility of a plain variant `match` arm of data type `nm` over a value of static type `t0` (the legacy match a
/// typed one is not, read at its field binders): a newtype over `nm` among the members passes the arm's test like the
/// base's own values, so the arm is refused as `xa-mty-chk-nom-adm` refuses one in a typed match.
[[nodiscard]] AlVal xa_mty_chk_nom_member(auto t0, auto nm, auto cx) {
  const auto m = xa_mty_nt_over_nom(t0, nm, cx);
  if (al_is_null(m)) {
    return true;
  } else {
    return xa_mty_err(
      cx,
      al_cat("a ", al_cat(nm, al_cat(" variant pattern cannot be decided against ", al_cat(xa_mty_fmt(t0, cx), al_cat(": ", al_cat(xa_mty_fmt(m, cx), al_cat(" passes the same runtime test", xa_mty_adm_hint(m, true, cx))))))))
    );
  }
}

/// Resolves an ADT discriminant integer `tagk` to `(adt-name . variant-name)` via `st0`, or nil when unknown.
[[nodiscard]] AlVal xa_mty_tag_var_info(auto tagk, auto st0) {
  const auto dt = xa_sb_get_val(al_cat("datatag:", al_str(tagk)), st0);
  if (al_is_str(dt) && al_truthy(xa_typ_is_struct_p(dt))) {
    const auto adt = al_sub(dt, int64_t{7}, al_len(dt));
    const auto dhit = xa_sb_get_val(al_cat("data:", adt), st0);
    const auto tm = xa_sb_get_val(al_cat(" ?typmeta:", adt), st0);
    if (al_is_pair(dhit) &&
      al_is_int(al_head(dhit)) &&
      al_is_pair(tm) &&
      al_is_pair(al_nth(int64_t{2}, tm))) {
      const auto idx = (tagk - al_head(dhit));
      const auto rvs = al_nth(int64_t{2}, tm);
      if ((idx >= int64_t{0}) && (idx < xa_list_len(rvs))) {
        const auto v = al_nth(idx, rvs);
        return al_cons(adt, al_string_downcase(al_str(al_if(al_is_pair(v), [&]() { return al_head(v); }, [&]() { return v; }))));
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

/// Runs `xa-mty-chk-nom-adm` for a legacy struct/variant pattern when local `vnm` contains opaque `"__unk__"`.
[[nodiscard]] AlVal xa_mty_chk_legacy_unk_nom(auto vnm, auto sum, auto pat, auto env, auto state, auto dyn) {
  const auto hit = xa_avl_get(vnm, al_head(env));
  if (al_is_null(hit)) {
    return true;
  } else {
    const auto st = xa_gtyp_deref(al_tail(hit), al_head(dyn));
    const auto ms = xa_mty_members(st, al_head(dyn));
    if (al_is_null(xa_air_dual_str_mem_p("__unk__", ms))) {
      return true;
    } else {
      const auto cx = xa_mty_cx(state, dyn);
      const auto atoms = xa_mty_atoms(ms, int64_t{0}, al_nth(int64_t{1}, cx), nullptr);
      return xa_mty_chk_nom_adm(sum, pat, atoms, ms, st, cx);
    }
  }
}

/// Admissibility check for a legacy `match` boxed-struct or ADT-variant header `and`-test against `"__unk__"`,
/// emitting the clean typed-match diagnostic before the lowered `vec-len`/`vec-ref` checks run.
[[nodiscard]] AlVal xa_mty_chk_legacy_and(auto expr, auto env, auto state, auto dyn) {
  const auto spr = xa_struct_match_test_pair(expr);
  if (!al_is_null(spr)) {
    return xa_mty_chk_legacy_unk_nom(
      al_head(spr),
      al_list("struct", al_tail(spr), true),
      al_sym(al_tail(spr)),
      env,
      state,
      dyn
    );
  } else if (al_equal(xa_list_len(al_tail(expr)), int64_t{2}) &&
    al_is_pair(al_nth(int64_t{1}, expr)) &&
    al_equal(xa_list_len(al_tail(al_nth(int64_t{1}, expr))), int64_t{1}) &&
    al_is_sym(al_nth(int64_t{1}, al_nth(int64_t{1}, expr))) &&
    al_is_pair(al_nth(int64_t{2}, expr)) &&
    al_is_sym(al_head(al_nth(int64_t{2}, expr))) &&
    al_equal(al_str(al_head(al_nth(int64_t{2}, expr))), "and") &&
    al_equal(xa_list_len(al_tail(al_nth(int64_t{2}, expr))), int64_t{2})) {
    const auto p2b = al_nth(int64_t{2}, al_nth(int64_t{2}, expr));
    if (al_is_pair(p2b) &&
      al_is_sym(al_head(p2b)) &&
      al_equal(al_str(al_head(p2b)), "__xa_b_eq") &&
      al_equal(xa_list_len(al_tail(p2b)), int64_t{2}) &&
      al_is_int(al_nth(int64_t{2}, p2b))) {
      const auto vi = xa_mty_tag_var_info(al_nth(int64_t{2}, p2b), al_at_c<3>(state));
      if (al_is_null(vi)) {
        return true;
      } else {
        return xa_mty_chk_legacy_unk_nom(
          al_str(al_nth(int64_t{1}, al_nth(int64_t{1}, expr))),
          al_list("var", al_head(vi), al_tail(vi), true),
          al_sym(al_tail(vi)),
          env,
          state,
          dyn
        );
      }
    } else {
      return true;
    }
  } else {
    return true;
  }
}

/// Tail-recursive arm loop for `xa-mty-chk-legacy-case` checking each numeric ADT tag clause against `"__unk__"`.
[[nodiscard]] AlVal xa_mty_chk_legacy_case_arms(auto cls, auto atoms, auto ms, auto st, auto cx) {
  if (al_is_null(cls)) {
    return true;
  } else {
    const auto cl = al_head(cls);
    const auto ks = al_if(al_is_pair(cl), [&]() { return al_head(cl); }, [&]() { return nullptr; });
    if (al_is_pair(ks) && al_is_null(al_tail(ks)) && al_is_int(al_head(ks))) {
      const auto vi = xa_mty_tag_var_info(al_head(ks), al_nth(int64_t{1}, cx));
      [[maybe_unused]] const auto _c = [&]() -> AlVal {
        if (al_is_null(vi)) {
          return true;
        } else {
          return xa_mty_chk_nom_adm(
            al_list("var", al_head(vi), al_tail(vi), true),
            al_sym(al_tail(vi)),
            atoms,
            ms,
            st,
            cx
          );
        }
      }();
      return xa_mty_chk_legacy_case_arms(al_tail(cls), atoms, ms, st, cx);
    } else {
      return xa_mty_chk_legacy_case_arms(al_tail(cls), atoms, ms, st, cx);
    }
  }
}

/// Admissibility check for a legacy `match` ADT jump-table `case` against `"__unk__"`, emitting the clean typed-match
/// diagnostic before the lowered `vec-len`/`vec-ref` tag probe runs.
[[nodiscard]] AlVal xa_mty_chk_legacy_case(auto scrut, auto cls, auto env, auto state, auto dyn) {
  if (al_is_pair(scrut) &&
    al_equal(al_head(scrut), al_sym("if")) &&
    al_equal(xa_list_len(al_tail(scrut)), int64_t{3}) &&
    al_equal(al_nth(int64_t{3}, scrut), int64_t{-1})) {
    const auto vref = al_nth(int64_t{2}, scrut);
    if (al_is_pair(vref) &&
      al_is_sym(al_head(vref)) &&
      al_equal(al_str(al_head(vref)), "__xa_b_vec-ref") &&
      al_equal(xa_list_len(al_tail(vref)), int64_t{2}) &&
      al_is_sym(al_nth(int64_t{1}, vref)) &&
      al_equal(al_nth(int64_t{2}, vref), int64_t{0})) {
      const auto hit = xa_avl_get(al_str(al_nth(int64_t{1}, vref)), al_head(env));
      if (al_is_null(hit)) {
        return true;
      } else {
        const auto st = xa_gtyp_deref(al_tail(hit), al_head(dyn));
        const auto ms = xa_mty_members(st, al_head(dyn));
        if (al_is_null(xa_air_dual_str_mem_p("__unk__", ms))) {
          return true;
        } else {
          const auto cx = xa_mty_cx(state, dyn);
          const auto atoms = xa_mty_atoms(ms, int64_t{0}, al_nth(int64_t{1}, cx), nullptr);
          return xa_mty_chk_legacy_case_arms(cls, atoms, ms, st, cx);
        }
      }
    } else {
      return true;
    }
  } else {
    return true;
  }
}

/// Analysis context from the checker state and the current `dyn`.
[[nodiscard]] AlVal xa_mty_cx(auto state, auto dyn) {
  return al_list(al_head(dyn), al_at_c<3>(state), al_at_c<7>(state), dyn, al_at_c<0>(state));
}

/// Distinct member indices of `atoms` whose atom passes `pred` over `(m cls)` (`kind` selects the predicate).
[[nodiscard]] AlVal xa_mty_res_idx(auto atoms, auto ms, auto tms, auto cx, auto acc) {
  if (al_is_null(atoms)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(atoms);
    return xa_mty_res_idx(
      al_tail(atoms),
      ms,
      tms,
      cx,
      [&]() -> AlVal {
        if (al_is_null(xa_air_dual_str_mem_p(al_head(a), acc)) &&
          al_truthy(xa_mty_tms_may_p(tms, al_nth(al_head(a), ms), al_tail(a), cx))) {
          return al_cons(al_head(a), acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Join of candidate types; a `nil` candidate makes the join of the others optional (`str` + `nil` = `(? str)`)
/// rather than leaving it to the gradual join.
[[nodiscard]] AlVal xa_mty_join_all(auto ts, auto dflt, auto dyn) {
  if (al_truthy(xa_air_dual_str_mem_p("nil", ts))) {
    const auto r = xa_mty_join_raw(xa_gtyp_drop_nil_loop(ts, nullptr), "nil", dyn);
    return al_cons(al_if(al_equal(al_head(r), "nil"), [&]() { return "nil"; }, [&]() { return xa_gtyp_mk_opt(al_head(r)); }), al_tail(r));
  } else {
    return xa_mty_join_raw(ts, dflt, dyn);
  }
}

/// Joins a list of types into one `(type . dyn)`; an empty list yields `dflt`. The gradual join stands only when it
/// keeps every candidate's precision; a lossy one (`xa-mty-join-lossy-p`) gives way to the closed union of the
/// candidates, so a later pattern, field read or call still sees each member (a tuple forging a nominal, a type
/// parameter, an erased newtype, a field type) instead of an `any` it would admit. When some candidate is already `any`,
/// the full gradual fold runs without early bailout so a negative-obligation candidate still keeps its obligation.
[[nodiscard]] AlVal xa_mty_join_raw(auto ts, auto dflt, auto dyn) {
  if (al_is_null(ts)) {
    return al_cons(dflt, dyn);
  } else if (al_is_null(al_tail(ts))) {
    return al_cons(al_head(ts), dyn);
  } else if (al_truthy(xa_gtyp_any_nil_p(ts, al_head(dyn)))) {
    return xa_mty_join_fold(ts, dyn, nullptr);
  } else {
    const auto r = xa_mty_join_fold(ts, dyn, true);
    if (al_truthy(xa_mty_join_lossy_p(al_head(r), ts, al_head(al_tail(r))))) {
      return al_cons(xa_gtyp_mk_or(ts), dyn);
    } else {
      return r;
    }
  }
}

/// Gradual join (`xa-gtyp-join2`) of two or more candidates, left to right; returns `(type . dyn)`. When `bail-p` holds
/// (no input candidate is `any`), an `any` or loose partial join (`xa-mty-loose-p`) with candidates left gives `any`, so
/// the caller keeps their closed union: a later step can drop the loose mark (an inferred `(vec T 2)` joined with
/// `(vec T 3)` or `(vec T)` is a plain `(vec T)`) or wash `any` into a negative-obligation candidate
/// (`xa-gtyp-join-any-claim`).
[[nodiscard]] AlVal xa_mty_join_fold(auto ts, auto dyn, auto bail_p) {
  if (al_is_null(al_tail(ts))) {
    return al_cons(al_head(ts), dyn);
  } else {
    const auto r = xa_gtyp_join2(al_head(ts), al_nth(int64_t{1}, ts), dyn);
    if (al_truthy(bail_p) &&
      al_is_pair(al_tail(al_tail(ts))) &&
      (al_is_null(xa_gtyp_deref(al_head(r), al_head(al_tail(r)))) ||
        al_truthy(xa_mty_loose_p(al_head(r), al_head(al_tail(r)))))) {
      return al_cons(nullptr, al_tail(r));
    } else {
      return xa_mty_join_fold(al_cons(al_head(r), al_tail(al_tail(ts))), al_tail(r), bail_p);
    }
  }
}

/// True when the gradual join `r` of candidates `ts`, none of them `any`, loses precision: `r` is `any`, or is loose
/// (`xa-mty-loose-p`: an `any` slot or field, a bare container, an open record tail, an inferred vector index) while
/// some candidate is not that same type (`(tuple i64 UserId)` with `DO` is `any`, `(record (:d UserId))` with
/// `(record (:d i64))` is `(record (:d any))`, `(vec i64)` with a bare `vec` is `any`, `(vec OrderId 2)` with a bare
/// `vec` is the inferred `(vec OrderId 2)` the bare member never promised).
[[nodiscard]] AlVal xa_mty_join_lossy_p(auto r, auto ts, auto subst) {
  if (al_truthy(xa_gtyp_any_nil_p(ts, subst))) {
    return nullptr;
  } else if (al_is_null(xa_gtyp_deref(r, subst))) {
    return true;
  } else if (al_is_null(xa_mty_loose_p(r, subst))) {
    return nullptr;
  } else {
    return (!(al_truthy(xa_mty_all_same_p(ts, xa_gtyp_resolve_eval(r, subst, nullptr), subst))));
  }
}

/// True when every candidate of `ts` resolves to the resolved type `rr`.
[[nodiscard]] AlVal xa_mty_all_same_p(auto ts, auto rr, auto subst) {
  if (al_is_null(ts)) {
    return true;
  } else if (al_equal(xa_gtyp_resolve_eval(al_head(ts), subst, nullptr), rr)) {
    return xa_mty_all_same_p(al_tail(ts), rr, subst);
  } else {
    return nullptr;
  }
}

/// True when type `t0` is loose: it holds a hole (`xa-mty-holes-p`), an open record or an inferred vector index at any
/// depth (`xa-mty-open-or-inf-p`).
[[nodiscard]] AlVal xa_mty_loose_p(auto t0, auto subst) {
  return al_or(
    xa_mty_holes_p(al_list(t0), subst, int64_t{0}),
    [&]() -> AlVal {
      return xa_mty_open_or_inf_p(al_list(t0), subst, int64_t{0});
    }
  );
}

/// True when a type term holds an open record (an anonymous tail or a row variable) or an inferred length-indexed
/// vector (`("vn" kind elem len 'inf)`): a record join with an open side drops into the tail every key one side alone
/// declares (`xa-gtrec-join-common`), and a later pattern reads it untyped; a join of `(vec T N)` with its bare kind
/// gives the bare side `T` and `N` (`xa-gtyp-join-vn-one`), which no runtime test checks for an erased `T`.
[[nodiscard]] AlVal xa_mty_open_or_inf_p(auto stk, auto subst, auto n) {
  if (al_is_null(stk) || (n > int64_t{4096})) {
    return nullptr;
  } else {
    const auto d = xa_gtyp_deref(al_head(stk), subst);
    const auto rem = al_tail(stk);
    if (al_truthy(xa_gtrec_term_p(d)) && al_truthy(xa_gtrec_f_open(xa_gtrec_flat(d, subst)))) {
      return true;
    } else if (al_truthy(xa_gtyp_vn_p(d))) {
      if (al_truthy(xa_gtyp_vn_inferred_p(d))) {
        return true;
      } else {
        return xa_mty_open_or_inf_p(al_cons(al_nth(int64_t{2}, d), rem), subst, (n + int64_t{1}));
      }
    } else if (al_is_pair(d) &&
      al_truthy(xa_str_in(al_head(d), "g", "h", "m")) &&
      al_is_pair(al_tail(d)) &&
      al_is_pair(al_tail(al_tail(d))) &&
      al_is_pair(al_nth(int64_t{2}, d))) {
      return xa_mty_open_or_inf_p(
        xa_append_fast(al_nth(int64_t{2}, d), rem),
        subst,
        (n + int64_t{1})
      );
    } else if (al_is_pair(d) &&
      al_equal(al_head(d), "fn") &&
      al_is_pair(al_tail(d)) &&
      al_is_pair(al_tail(al_tail(d)))) {
      return xa_mty_open_or_inf_p(
        al_cons(al_nth(int64_t{2}, d), xa_append_fast(al_nth(int64_t{1}, d), rem)),
        subst,
        (n + int64_t{1})
      );
    } else if (al_is_pair(d) && al_truthy(xa_str_in(al_head(d), "?", "or", "u"))) {
      return xa_mty_open_or_inf_p(
        xa_append_fast(xa_mty_members(d, subst), rem),
        subst,
        (n + int64_t{1})
      );
    } else {
      return xa_mty_open_or_inf_p(rem, subst, (n + int64_t{1}));
    }
  }
}

/// Clips each candidate member to the pattern type: a member already a subtype keeps its type, an opaque `"__unk__"`
/// keeps unknown payloads on bare containers/callables/pids, else the type must keep every obligation the member owes.
[[nodiscard]] AlVal xa_mty_clip(auto idxs, auto ms, auto term, auto cx, auto acc) {
  if (al_is_null(idxs)) {
    return al_reverse(acc);
  } else {
    const auto m = al_nth(al_head(idxs), ms);
    return xa_mty_clip(
      al_tail(idxs),
      ms,
      term,
      cx,
      al_cons([&]() -> AlVal {
        if (al_truthy(xa_mty_sub_p(m, term, cx)) || al_truthy(xa_mty_same_adt_p(m, term, cx))) {
          return m;
        } else if (al_equal(m, "__unk__")) {
          return xa_mty_clip_unk_eval(term, al_nth(int64_t{0}, cx), nullptr);
        } else {
          return xa_mty_chk_widen(m, term, cx);
        }
      }(), acc)
    );
  }
}

/// Explicit-stack specialization of pattern type `t0` when clipping opaque `"__unk__"`: preserves `"__unk__"` inside
/// bare containers (`vec`/`tuple`/`pair`/`list`/`map`/`pvec`/`future`), record `any` fields, `fn`, and `pid`.
[[nodiscard]] AlVal xa_mty_clip_unk_eval(auto t0, auto subst, auto kstk) {
  const auto d = xa_gtyp_deref(t0, subst);
  if (al_is_null(d)) {
    return xa_mty_clip_unk_cont("__unk__", subst, kstk);
  } else if (al_truthy(xa_str_in(d, "vec", "tuple"))) {
    return xa_mty_clip_unk_cont(al_list("g", "vec", al_list("__unk__")), subst, kstk);
  } else if (al_equal(d, "pair")) {
    return xa_mty_clip_unk_cont(al_list("g", "pair", al_list("__unk__", "__unk__")), subst, kstk);
  } else if (al_equal(d, "list")) {
    return xa_mty_clip_unk_cont(al_list("g", "list", al_list("__unk__")), subst, kstk);
  } else if (al_equal(d, "map")) {
    return xa_mty_clip_unk_cont(al_list("g", "map", al_list("__unk__", "__unk__")), subst, kstk);
  } else if (al_equal(d, "pvec")) {
    return xa_mty_clip_unk_cont(al_list("g", "pvec", al_list("__unk__")), subst, kstk);
  } else if (al_equal(d, "future")) {
    return xa_mty_clip_unk_cont(al_list("g", "future", al_list("__unk__")), subst, kstk);
  } else if (al_truthy(xa_str_in(d, "fn", "pid"))) {
    return xa_mty_clip_unk_cont("__unk__", subst, kstk);
  } else if (al_is_pair(d) && al_equal(al_head(d), "?") && al_is_pair(al_tail(d))) {
    return xa_mty_clip_unk_eval(
      al_nth(int64_t{1}, d),
      subst,
      al_cons(al_list(al_sym("opt")), kstk)
    );
  } else if (al_is_pair(d) &&
    al_equal(al_head(d), "or") &&
    al_is_pair(al_tail(d)) &&
    al_is_pair(al_nth(int64_t{1}, d))) {
    const auto ms = al_nth(int64_t{1}, d);
    return xa_mty_clip_unk_eval(
      al_head(ms),
      subst,
      al_cons(al_list(al_sym("or"), nullptr, al_tail(ms)), kstk)
    );
  } else if (al_truthy(xa_gtrec_term_p(d))) {
    const auto fv = xa_gtrec_flat(d, subst);
    const auto fs = xa_gtrec_f_fields(fv);
    if (al_is_null(fs)) {
      return xa_mty_clip_unk_cont(d, subst, kstk);
    } else {
      return xa_mty_clip_unk_eval(
        al_nth(int64_t{2}, al_head(fs)),
        subst,
        al_cons(al_list(al_sym("rec"), al_head(fs), nullptr, al_tail(fs), fv), kstk)
      );
    }
  } else {
    return xa_mty_clip_unk_cont(d, subst, kstk);
  }
}

/// Continuation for `xa-mty-clip-unk-eval` rebuilding optional, union, and record pattern types over `"__unk__"`.
[[nodiscard]] AlVal xa_mty_clip_unk_cont(auto val, auto subst, auto kstk) {
  if (al_is_null(kstk)) {
    return val;
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    const auto kind = al_head(fr);
    if (al_eq(kind, al_sym("opt"))) {
      return xa_mty_clip_unk_cont(xa_gtyp_mk_opt(val), subst, rem);
    } else if (al_eq(kind, al_sym("or"))) {
      const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
      const auto todo = al_nth(int64_t{2}, fr);
      if (al_is_null(todo)) {
        return xa_mty_clip_unk_cont(xa_gtyp_mk_or(al_reverse(ndone)), subst, rem);
      } else {
        return xa_mty_clip_unk_eval(
          al_head(todo),
          subst,
          al_cons(al_list(al_sym("or"), ndone, al_tail(todo)), rem)
        );
      }
    } else {
      const auto f0 = al_nth(int64_t{1}, fr);
      const auto nf = al_list(al_nth(int64_t{0}, f0), al_nth(int64_t{1}, f0), val);
      const auto ndone = al_cons(nf, al_nth(int64_t{2}, fr));
      const auto todo = al_nth(int64_t{3}, fr);
      const auto fv = al_nth(int64_t{4}, fr);
      if (al_is_null(todo)) {
        return xa_mty_clip_unk_cont(
          xa_gtrec_mk(
            al_reverse(ndone),
            al_nth(int64_t{1}, fv),
            al_nth(int64_t{2}, fv),
            al_nth(int64_t{3}, fv)
          ),
          subst,
          rem
        );
      } else {
        return xa_mty_clip_unk_eval(
          al_nth(int64_t{2}, al_head(todo)),
          subst,
          al_cons(al_list(al_sym("rec"), al_head(todo), ndone, al_tail(todo), fv), rem)
        );
      }
    }
  }
}

/// Pattern type `term` bound for a known member `m` it does not contain. An exact pattern (`fn`, `vec`, `list`, `map`,
/// `(record (:f any))`, ...) widens `m`, so a function inside `m` expecting a refined newtype would then take any value
/// (message 18) and a value owing a negative effect obligation would lose it; both are refused.
[[nodiscard]] AlVal xa_mty_chk_widen(auto m, auto term, auto cx) {
  if (al_is_null(m) || al_truthy(xa_gtyp_ea_p(m))) {
    return term;
  } else {
    [[maybe_unused]] const auto _nt = xa_nt_gchk_refined_in(m, term, al_nth(int64_t{1}, cx), al_nth(int64_t{0}, cx));
    if (al_truthy(xa_gtyp_eff_claim_neg_p(m, al_nth(int64_t{0}, cx))) &&
      al_is_null(xa_gtyp_eff_claim_neg_p(term, al_nth(int64_t{0}, cx)))) {
      return xa_mty_err(
        cx,
        al_cat("type pattern ", al_cat(xa_mty_fmt(term, cx), al_cat(" would widen ", al_cat(xa_mty_fmt(m, cx), ", dropping the effect obligation it owes (match it at its own type)"))))
      );
    } else {
      return term;
    }
  }
}

/// True when member `m` applies the parameterized nominal that a bare `"struct:<n>"` pattern type names (the variant
/// arm of a `(D T)` member): the bare name unifies with no instance, so the member keeps its own type arguments.
[[nodiscard]] AlVal xa_mty_same_adt_p(auto m, auto term, auto cx) {
  const auto d = xa_gtyp_deref(m, al_nth(int64_t{0}, cx));
  return (al_is_str(term) &&
    al_is_pair(d) &&
    al_equal(al_head(d), "g") &&
    al_is_pair(al_tail(d)) &&
    al_is_str(al_nth(int64_t{1}, d)) &&
    al_equal(term, al_cat("struct:", al_nth(int64_t{1}, d))));
}

/// Residual atoms of type `st` after the prior unguarded arm summaries `pri`, with its members: `(atoms . ms)`.
[[nodiscard]] AlVal xa_mty_residual(auto st, auto pri, auto cx) {
  const auto ms = xa_mty_members(st, al_nth(int64_t{0}, cx));
  const auto atoms = xa_mty_atoms(ms, int64_t{0}, al_nth(int64_t{1}, cx), nullptr);
  return al_cons(al_if(al_is_null(pri), [&]() { return atoms; }, [&]() { return xa_mty_uncovered(atoms, pri, ms, cx, nullptr); }), ms);
}

/// Admissibility (rule 2) of a type-pattern marker over the static type `st` of the value it reads (the residual
/// after `priors` at the top of an arm, the projection's type when nested); variant narrowing markers carry a fourth
/// element and are exempt, since their arm's header test decides them.
[[nodiscard]] AlVal xa_mty_chk_adm_at(auto st, auto spec, auto cx) {
  const auto rs = xa_mty_residual(st, al_nth(int64_t{2}, spec), cx);
  return xa_mty_chk_admissible(
    al_list("ty", al_nth(int64_t{1}, spec), true),
    al_head(rs),
    al_tail(rs),
    st,
    cx
  );
}

/// Admissibility of a variant or struct pattern inside another pattern, read through the marker `(__xa_mty D nil variant
/// V priors)` (`(__xa_mty S nil struct S priors)` for a struct) over the static type `st` of the value it matches: a
/// typed match's variant or struct arm rule (`xa-mty-chk-nom-adm`) against the residual after `priors`, which only a
/// top-level position carries.
[[nodiscard]] AlVal xa_mty_chk_var_at(auto st, auto spec, auto cx) {
  const auto rs = xa_mty_residual(st, xa_nth_safe(int64_t{5}, spec), cx);
  const auto s = al_if(al_equal(al_str(al_nth(int64_t{3}, spec)), "struct"), [&]() { return al_list("struct", al_str(al_nth(int64_t{1}, spec)), true); }, [&]() { return al_list("var", al_str(al_nth(int64_t{1}, spec)), al_str(al_nth(int64_t{4}, spec)), true); });
  return xa_mty_chk_nom_adm(s, al_nth(int64_t{4}, spec), al_head(rs), al_tail(rs), st, cx);
}

/// Rule 4 binder type under `(: x T)`: the join of the residual members whose atoms may pass `T`, each clipped to
/// `T`; returns `(type . dyn)`.
[[nodiscard]] AlVal xa_mty_binder_type(auto st, auto rawt, auto pri, auto cx) {
  const auto tr = xa_mty_ty_term(rawt, cx);
  const auto term = xa_mty_open_adt(al_head(tr), cx);
  const auto rs = xa_mty_residual(st, pri, cx);
  const auto tms = xa_mty_members(term, al_nth(int64_t{0}, cx));
  const auto idxs = xa_mty_res_idx(al_head(rs), al_tail(rs), tms, cx, nullptr);
  return xa_mty_join_all(
    xa_mty_clip(idxs, al_tail(rs), term, cx, nullptr),
    term,
    al_nth(int64_t{3}, cx)
  );
}

/// A bare `"struct:<n>"` naming a parameterized ADT with no effect parameter becomes `(n ? ...)`, so an `any` member
/// clipped to a variant arm's type still reaches that ADT's accessors; any other type is returned unchanged.
[[nodiscard]] AlVal xa_mty_open_adt(auto term, auto cx) {
  const auto n = [&]() -> AlVal {
    if (al_is_str(term) &&
      (al_len(term) > int64_t{7}) &&
      al_equal(al_sub(term, int64_t{0}, int64_t{7}), "struct:")) {
      return al_sub(term, int64_t{7}, al_len(term));
    } else {
      return "";
    }
  }();
  const auto tm = al_if(al_equal(n, ""), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(al_cat(" ?typmeta:", n), al_nth(int64_t{1}, cx)); });
  if (al_is_pair(tm) &&
    (al_nth(int64_t{0}, tm) > int64_t{0}) &&
    al_truthy(xa_mty_no_eff_params_p(al_nth(int64_t{1}, tm)))) {
    return al_list("g", n, xa_mty_nils(al_nth(int64_t{0}, tm), nullptr));
  } else {
    return term;
  }
}

/// True when no declared parameter name carries the effect `!` prefix.
[[nodiscard]] AlVal xa_mty_no_eff_params_p(auto ps) {
  if (al_is_null(ps)) {
    return true;
  } else if (al_is_str(al_head(ps)) &&
    (al_len(al_head(ps)) > int64_t{0}) &&
    al_equal(al_at_c<0>(al_head(ps)), int64_t{33})) {
    return nullptr;
  } else {
    return xa_mty_no_eff_params_p(al_tail(ps));
  }
}

/// A list of `n` gradual (`nil`) type arguments.
[[nodiscard]] AlVal xa_mty_nils(auto n, auto acc) {
  if (n > int64_t{0}) {
    return xa_mty_nils((n - int64_t{1}), al_cons(nullptr, acc));
  } else {
    return acc;
  }
}

/// Field type of key `k` (mode `req`, `opt`, `dflt`) contributed by one member, or `'none` when no value of it reaches
/// the read (a closed record lacking the key under `req`/`dflt`, a member never a map); under `opt` such a record adds
/// `nil`, and an open record lacking the key is refused (`xa-mty-open-field`). A typed or inferred map gives its value
/// type; a member a map may hide in without one is `any` or refused.
[[nodiscard]] AlVal xa_mty_member_field(auto m, auto k, auto mode, auto cx) {
  if (al_is_null(m)) {
    return nullptr;
  } else if (al_equal(m, "__unk__")) {
    if (al_equal(mode, "opt")) {
      return xa_gtyp_mk_opt("__unk__");
    } else {
      return "__unk__";
    }
  } else if (al_is_pair(m) &&
    al_equal(al_head(m), "g") &&
    al_truthy(xa_gtrec_name_p(al_nth(int64_t{1}, m)))) {
    const auto fv = xa_gtrec_flat(m, al_nth(int64_t{0}, cx));
    const auto rf = xa_air_opt_bw_head_group(xa_gtrec_f_fields(fv), k);
    if (al_is_null(rf)) {
      if (al_truthy(xa_gtrec_f_open(fv))) {
        return xa_mty_open_field(m, k, cx);
      } else if (al_equal(mode, "opt")) {
        return "nil";
      } else {
        return al_sym("none");
      }
    } else if (al_equal(mode, "opt") && al_is_null(al_nth(int64_t{1}, rf))) {
      return xa_gtyp_mk_opt(al_nth(int64_t{2}, rf));
    } else {
      return al_nth(int64_t{2}, rf);
    }
  } else if (al_is_pair(m) &&
    al_truthy(xa_str_in(al_head(m), "g", "m")) &&
    al_equal(al_nth(int64_t{1}, m), "map") &&
    al_is_pair(al_tail(al_nth(int64_t{2}, m)))) {
    const auto v = al_nth(int64_t{1}, al_nth(int64_t{2}, m));
    if (al_equal(xa_gtyp_deref(v, al_nth(int64_t{0}, cx)), "__het__")) {
      return xa_mty_unk_field(m, cx);
    } else if (al_equal(mode, "opt")) {
      return xa_gtyp_mk_opt(v);
    } else {
      return v;
    }
  } else if (al_equal(m, "map")) {
    return nullptr;
  } else if (al_truthy(xa_mty_nt_member_p(m, al_nth(int64_t{1}, cx)))) {
    return xa_mty_nt_field(m, cx);
  } else if (al_is_pair(m) && al_equal(al_head(m), "tp")) {
    return xa_mty_tp_field(m, mode, cx);
  } else if (al_truthy(xa_mty_may_map_p(m, cx))) {
    return xa_mty_unk_field(m, cx);
  } else {
    return al_sym("none");
  }
}

/// An open record (an anonymous tail or a row variable) gives no type to a key it does not declare, while its values may
/// hold that key with any value, so a record pattern reading it is refused, in every mode, as `get` refuses it.
[[nodiscard]] AlVal xa_mty_open_field(auto m, auto k, auto cx) {
  return xa_mty_err(
    cx,
    al_cat("record pattern key ", al_cat(k, al_cat(" is not a key of ", al_cat(xa_mty_fmt(m, cx), " (an open record leaves its other keys untyped; declare the key, with :opt when it may be absent)"))))
  );
}

/// True when a value of member `m` may pass a record pattern's `mapp` test: a runtime class of it is a map, a record
/// or unknown (a length-indexed vector, which `xa-mty-classes` leaves unknown, is always a vector).
[[nodiscard]] AlVal xa_mty_may_map_p(auto m, auto cx) {
  return al_and(
    al_is_null((al_is_pair(m) && al_equal(al_head(m), "vn"))),
    [&]() -> AlVal {
      return xa_mty_cls_map_p(xa_mty_classes(m, al_nth(int64_t{1}, cx)));
    }
  );
}

/// True when class list `cs` holds a map, record or unknown class.
[[nodiscard]] AlVal xa_mty_cls_map_p(auto cs) {
  if (al_is_null(cs)) {
    return nullptr;
  } else if (al_truthy(xa_str_in(al_head(cs), "MAP", "R", "ANY"))) {
    return true;
  } else {
    return xa_mty_cls_map_p(al_tail(cs));
  }
}

/// Field type `any` of member `m`, a map whose value type is unknown (a `"__het__"` slot, a type parameter, an unknown
/// member); refused when `m` owes a negative effect obligation, as `xa-gtyp-vecref-neg-chk` refuses an `any` element.
[[nodiscard]] AlVal xa_mty_unk_field(auto m, auto cx) {
  if (al_truthy(xa_gtyp_eff_claim_neg_p(m, al_nth(int64_t{0}, cx)))) {
    return xa_mty_err(
      cx,
      al_cat("record pattern cannot type a field of ", al_cat(xa_mty_fmt(m, cx), ", which holds a value owing an effect obligation (give it a precise record or map type)"))
    );
  } else {
    return nullptr;
  }
}

/// Field type a type parameter contributes: none once a predicate refined it to a kind never a map; under
/// `--strict-types` the opaque element `get` reads (`<a#v>`, nullable under `opt`); else `any` (`xa-mty-unk-field`).
[[nodiscard]] AlVal xa_mty_tp_field(auto m, auto mode, auto cx) {
  const auto rk = xa_gtyp_tp_ref_kind(m);
  if (al_is_str(rk) && (!(al_equal(rk, "map")))) {
    return al_sym("none");
  } else if (al_truthy(xa_gtyp_subst_strict_p(al_nth(int64_t{0}, cx)))) {
    const auto e = xa_gtyp_tp_elem(m, "#v");
    if (al_equal(mode, "opt")) {
      return xa_gtyp_mk_opt(e);
    } else {
      return e;
    }
  } else {
    return xa_mty_unk_field(m, cx);
  }
}

/// A newtype member a record pattern may match (its erased base is a map, a record or unknown) is refused: the pattern
/// would read its representation without its accessor, stripping its identity; one never a map contributes nothing.
[[nodiscard]] AlVal xa_mty_nt_field(auto m, auto cx) {
  if (al_truthy(xa_mty_may_map_p(m, cx))) {
    return xa_mty_err(
      cx,
      al_cat("record pattern cannot read a field of ", al_cat(xa_mty_fmt(m, cx), " (a newtype is erased to its base representation; unwrap it with its accessor first)"))
    );
  } else {
    return al_sym("none");
  }
}

/// Field types of the residual members (distinct indices) of a record position.
[[nodiscard]] AlVal xa_mty_field_cands(auto atoms, auto ms, auto k, auto mode, auto cx, auto seen, auto acc) {
  if (al_is_null(atoms)) {
    return al_reverse(acc);
  } else {
    const auto i = al_head(al_head(atoms));
    if (al_truthy(xa_air_dual_str_mem_p(i, seen))) {
      return xa_mty_field_cands(al_tail(atoms), ms, k, mode, cx, seen, acc);
    } else {
      const auto ft = xa_mty_member_field(al_nth(i, ms), k, mode, cx);
      return xa_mty_field_cands(
        al_tail(atoms),
        ms,
        k,
        mode,
        cx,
        al_cons(i, seen),
        al_if(al_eq(ft, al_sym("none")), [&]() { return acc; }, [&]() { return al_cons(ft, acc); })
      );
    }
  }
}

/// Residual atoms of `atoms` that may match the enclosing record pattern summary `rsum`.
[[nodiscard]] AlVal xa_mty_filter_rec(auto atoms, auto ms, auto rsum, auto cx, auto acc) {
  if (al_is_null(atoms)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(atoms);
    return xa_mty_filter_rec(
      al_tail(atoms),
      ms,
      rsum,
      cx,
      al_if(al_truthy(xa_mty_sum_may_p(rsum, al_nth(al_head(a), ms), al_tail(a), cx)), [&]() { return al_cons(a, acc); }, [&]() { return acc; })
    );
  }
}

/// Rule 4 field type over every matching record, map and `any` member the position may hold; returns `(type . dyn)`.
[[nodiscard]] AlVal xa_mty_field_type(auto st, auto k, auto mode, auto pri, auto rsum, auto cx) {
  const auto rs = xa_mty_residual(st, pri, cx);
  const auto atoms = al_if(al_is_null(rsum), [&]() { return al_head(rs); }, [&]() { return xa_mty_filter_rec(al_head(rs), al_tail(rs), rsum, cx, nullptr); });
  return xa_mty_join_all(
    xa_mty_field_cands(
      atoms,
      al_tail(rs),
      al_str(k),
      al_string_downcase(al_str(mode)),
      cx,
      nullptr,
      nullptr
    ),
    nullptr,
    al_nth(int64_t{3}, cx)
  );
}

/// Non-`nil` part of a type (for `__xa_nn`).
[[nodiscard]] AlVal xa_mty_nonnil(auto t0, auto subst) {
  const auto d = xa_gtyp_deref(t0, subst);
  if (al_is_pair(d) && al_equal(al_head(d), "?")) {
    return al_nth(int64_t{1}, d);
  } else {
    return d;
  }
}

/// Synchronously types expression `e` in `env`; returns `(type . dyn)`.
[[nodiscard]] AlVal xa_mty_sync(auto e, auto env, auto state, auto dyn) {
  return xa_gtyp_eval(e, env, nullptr, state, dyn);
}

/// Joins the types of several static descriptors (one per `or` alternative); returns `(type . dyn)`.
[[nodiscard]] AlVal xa_mty_msrc(auto sdxs, auto env, auto state, auto dyn, auto acc) {
  if (al_is_null(sdxs)) {
    return xa_mty_join_all(al_reverse(acc), nullptr, dyn);
  } else {
    const auto r = xa_mty_sync(al_head(sdxs), env, state, dyn);
    return xa_mty_msrc(al_tail(sdxs), env, state, al_tail(r), al_cons(al_head(r), acc));
  }
}

/// Types a defaulted field's default against the field type (rule 5 default diagnostic, unguarded record-cast ban,
/// and message 18: an `any` default never binds as a refined newtype); returns `(type . dyn)`.
[[nodiscard]] AlVal xa_mty_eval_dflt(auto spec, auto e, auto env, auto state, auto dyn) {
  const auto mr = xa_mty_sync(al_nth(int64_t{1}, spec), env, state, dyn);
  const auto fr = xa_mty_field_type(
    al_head(mr),
    al_nth(int64_t{2}, spec),
    al_sym("dflt"),
    al_nth(int64_t{3}, spec),
    xa_nth_safe(int64_t{4}, spec),
    xa_mty_cx(state, al_tail(mr))
  );
  const auto exp_ = al_head(fr);
  const auto dr = xa_mty_sync(e, env, state, al_tail(fr));
  [[maybe_unused]] const auto _bc = [&]() -> AlVal {
    if (al_is_null(exp_) || al_equal(al_head(dr), "__err__")) {
      return true;
    } else {
      return xa_gtrec_chk_binder_cast(
        al_head(dr),
        exp_,
        al_head(al_tail(dr)),
        "record pattern default"
      );
    }
  }();
  [[maybe_unused]] const auto _nt = al_if(al_is_null(exp_), [&]() { return true; }, [&]() { return xa_nt_gchk_refined(al_head(dr), exp_, state, al_tail(dr)); });
  if (al_is_null(exp_)) {
    return dr;
  } else if (al_truthy(al_head(xa_gtyp_unify_one(al_head(dr), exp_, al_tail(dr))))) {
    return al_cons(exp_, al_tail(dr));
  } else {
    return xa_mty_err(
      xa_mty_cx(state, al_tail(dr)),
      al_cat("record pattern default for ", al_cat(al_str(al_nth(int64_t{2}, spec)), al_cat(" expected ", al_cat(xa_mty_fmt(exp_, xa_mty_cx(state, al_tail(dr))), al_cat(", got ", xa_mty_fmt(al_head(dr), xa_mty_cx(state, al_tail(dr))))))))
    );
  }
}

/// Extracts the `nv` binder slot types from one `or`-pattern disjunct result (`'mv` or `'vec`), or `'skip` on bottom.
[[nodiscard]] AlVal xa_mty_mor_slots(auto atyp, auto mode, auto nv, auto subst) {
  const auto d = xa_gtyp_deref_raw(atyp, subst);
  if (al_equal(d, "__err__")) {
    return al_sym("skip");
  } else if (al_eq(mode, al_sym("mv"))) {
    if (al_is_pair(d) &&
      al_equal(al_head(d), "values") &&
      al_is_pair(al_nth(int64_t{1}, d)) &&
      al_equal(xa_list_len(al_tail(al_nth(int64_t{1}, d))), nv)) {
      return al_tail(al_nth(int64_t{1}, d));
    } else {
      return xa_mty_nils(nv, nullptr);
    }
  } else if (al_is_pair(d) &&
    al_equal(al_head(d), "h") &&
    al_equal(al_nth(int64_t{1}, d), "vec") &&
    al_is_pair(al_nth(int64_t{2}, d)) &&
    al_equal(xa_list_len(al_tail(al_nth(int64_t{2}, d))), nv)) {
    return al_tail(al_nth(int64_t{2}, d));
  } else if (al_is_pair(d) &&
    al_equal(al_head(d), "g") &&
    al_equal(al_nth(int64_t{1}, d), "vec") &&
    al_is_pair(al_tail(al_tail(al_tail(d)))) &&
    al_is_pair(al_nth(int64_t{3}, d)) &&
    al_equal(xa_list_len(al_tail(al_nth(int64_t{3}, d))), nv)) {
    return al_tail(al_nth(int64_t{3}, d));
  } else {
    return xa_mty_nils(nv, nullptr);
  }
}

/// Prepends each reachable (non-`"__err__"`) binder slot type onto its per-binder candidate list.
[[nodiscard]] AlVal xa_mty_mor_add_cols(auto slots, auto cols, auto acc) {
  if (al_eq(slots, al_sym("skip"))) {
    return cols;
  } else if (al_is_null(cols)) {
    return al_reverse(acc);
  } else {
    const auto s = al_head(slots);
    const auto c = al_head(cols);
    return xa_mty_mor_add_cols(
      al_tail(slots),
      al_tail(cols),
      al_cons(al_if(al_equal(s, "__err__"), [&]() { return c; }, [&]() { return al_cons(s, c); }), acc)
    );
  }
}

/// True when `cur` is the unmatched failure fallback emitted by `xa-mac-or-bind-once`.
[[nodiscard]] AlVal xa_mty_mor_fail_p(auto cur, auto mode) {
  if (al_eq(mode, al_sym("vec"))) {
    return al_is_null(cur);
  } else {
    return (al_is_pair(cur) &&
      al_is_sym(al_head(cur)) &&
      al_equal(al_str(al_head(cur)), "values") &&
      al_is_pair(al_tail(cur)) &&
      al_is_null(al_nth(int64_t{1}, cur)));
  }
}

/// Walks the `if`-cascade of an `or`-pattern binder producer, collecting per-binder types from each reachable disjunct.
[[nodiscard]] AlVal xa_mty_mor_loop(auto cur, auto mode, auto nv, auto env, auto state, auto dyn, auto cols) {
  if (al_is_pair(cur) &&
    al_is_sym(al_head(cur)) &&
    al_equal(al_str(al_head(cur)), "if") &&
    al_is_pair(al_tail(cur)) &&
    al_is_pair(al_tail(al_tail(cur))) &&
    al_is_pair(al_tail(al_tail(al_tail(cur))))) {
    const auto tst = al_nth(int64_t{1}, cur);
    const auto arm = al_nth(int64_t{2}, cur);
    const auto rest = al_nth(int64_t{3}, cur);
    const auto dyn1 = al_tail(xa_mty_sync(tst, env, state, dyn));
    const auto yes = xa_gtyp_f64_test_env(tst, true, env, state, al_head(dyn1));
    const auto no = xa_gtyp_f64_test_env(tst, nullptr, env, state, al_head(dyn1));
    const auto tenv = al_if(al_truthy(yes), [&]() { return xa_gtyp_if_then_env(tst, al_tail(yes), state, dyn1); }, [&]() { return nullptr; });
    const auto eenv = al_if(al_truthy(no), [&]() { return xa_gtyp_if_else_env(tst, al_tail(no), state, dyn1); }, [&]() { return nullptr; });
    const auto ar = al_if(al_truthy(yes), [&]() { return xa_mty_sync(arm, tenv, state, dyn1); }, [&]() { return nullptr; });
    const auto dyn2 = al_if(al_truthy(yes), [&]() { return al_tail(ar); }, [&]() { return dyn1; });
    const auto cols1 = [&]() -> AlVal {
      if (al_truthy(yes)) {
        return xa_mty_mor_add_cols(
          xa_mty_mor_slots(al_head(ar), mode, nv, al_head(dyn2)),
          cols,
          nullptr
        );
      } else {
        return cols;
      }
    }();
    if (al_truthy(no)) {
      return xa_mty_mor_loop(rest, mode, nv, eenv, state, dyn2, cols1);
    } else {
      return al_cons(cols1, dyn2);
    }
  } else if (al_truthy(xa_mty_mor_fail_p(cur, mode))) {
    return al_cons(cols, dyn);
  } else {
    const auto ar = xa_mty_sync(cur, env, state, dyn);
    const auto cols1 = xa_mty_mor_add_cols(
      xa_mty_mor_slots(al_head(ar), mode, nv, al_head(al_tail(ar))),
      cols,
      nullptr
    );
    return al_cons(cols1, al_tail(ar));
  }
}

/// Joins per-binder candidate lists with exact closed-union fallback (`xa-mty-join-all`) so incompatible alternatives never wash to `any`.
[[nodiscard]] AlVal xa_mty_mor_join_cols(auto cols, auto dyn, auto acc) {
  if (al_is_null(cols)) {
    return al_cons(al_reverse(acc), dyn);
  } else {
    const auto col = al_head(cols);
    if (al_is_null(col)) {
      return xa_mty_mor_join_cols(al_tail(cols), dyn, al_cons("__err__", acc));
    } else {
      const auto jr = xa_mty_join_all(al_reverse(col), nullptr, dyn);
      return xa_mty_mor_join_cols(al_tail(cols), al_tail(jr), al_cons(al_head(jr), acc));
    }
  }
}

/// Types an `(__xa_mor mode nv)` `or`-pattern binder cascade without `nil`-fallback poisoning or `any` erasure.
[[nodiscard]] AlVal xa_mty_eval_mor(auto spec, auto e, auto env, auto state, auto dyn) {
  const auto mode = al_nth(int64_t{1}, spec);
  const auto nv = al_nth(int64_t{2}, spec);
  const auto cr = xa_mty_mor_loop(e, mode, nv, env, state, dyn, xa_mty_nils(nv, nullptr));
  const auto jr = xa_mty_mor_join_cols(al_head(cr), al_tail(cr), nullptr);
  const auto res = al_if(al_eq(mode, al_sym("mv")), [&]() { return al_list("values", al_cons("bool", al_head(jr))); }, [&]() { return al_list("?", al_list("g", "tuple", al_cons("bool", al_head(jr)))); });
  return al_cons(res, al_tail(jr));
}

/// Evaluates a Wave-T18 marker for the generic checker (dispatched from `xa-gtyp-eval-uniq` before any ADT field
/// marker): binder types come from the spec, never from the wrapped probe read.
[[nodiscard]] AlVal xa_mty_eval(auto spec, auto args, auto env, auto kstk, auto state, auto dyn) {
  const auto hd = al_str(al_head(spec));
  const auto e = al_nth(int64_t{1}, args);
  if (al_equal(hd, "__xa_many")) {
    return xa_gtyp_cont(nullptr, env, kstk, state, dyn);
  } else if (al_equal(hd, "__xa_nn")) {
    const auto r = xa_mty_sync(e, env, state, dyn);
    return xa_gtyp_cont(
      xa_mty_nonnil(al_head(r), al_head(al_tail(r))),
      env,
      kstk,
      state,
      al_tail(r)
    );
  } else if (al_equal(hd, "__xa_mty")) {
    const auto r = xa_mty_sync(e, env, state, dyn);
    const auto cx = xa_mty_cx(state, al_tail(r));
    [[maybe_unused]] const auto _adm = [&]() -> AlVal {
      if (al_is_null(al_is_pair(al_tail(al_tail(al_tail(spec)))))) {
        return xa_mty_chk_adm_at(al_head(r), spec, cx);
      } else if (al_is_pair(al_tail(al_tail(al_tail(al_tail(spec)))))) {
        return xa_mty_chk_var_at(al_head(r), spec, cx);
      } else {
        return true;
      }
    }();
    const auto bt = xa_mty_binder_type(al_head(r), al_nth(int64_t{1}, spec), al_nth(int64_t{2}, spec), cx);
    return xa_gtyp_cont(al_head(bt), env, kstk, state, al_tail(bt));
  } else if (al_equal(hd, "__xa_msrc")) {
    const auto r = xa_mty_msrc(al_tail(spec), env, state, dyn, nullptr);
    return xa_gtyp_cont(al_head(r), env, kstk, state, al_tail(r));
  } else if (al_equal(hd, "__xa_mor")) {
    const auto r = xa_mty_eval_mor(spec, e, env, state, dyn);
    return xa_gtyp_cont(al_head(r), env, kstk, state, al_tail(r));
  } else if (al_equal(hd, "__xa_mfld")) {
    const auto r = xa_mty_sync(al_nth(int64_t{1}, spec), env, state, dyn);
    const auto ft = xa_mty_field_type(
      al_head(r),
      al_nth(int64_t{2}, spec),
      al_nth(int64_t{3}, spec),
      al_nth(int64_t{4}, spec),
      xa_nth_safe(int64_t{5}, spec),
      xa_mty_cx(state, al_tail(r))
    );
    return xa_gtyp_cont(al_head(ft), env, kstk, state, al_tail(ft));
  } else if (al_equal(hd, "__xa_mdflt")) {
    const auto r = xa_mty_eval_dflt(spec, e, env, state, dyn);
    return xa_gtyp_cont(al_head(r), env, kstk, state, al_tail(r));
  } else if (al_equal(hd, "__xa_mchk")) {
    const auto r = xa_mty_sync(al_nth(int64_t{1}, spec), env, state, dyn);
    return xa_gtyp_cont("bool", env, kstk, state, al_tail(r));
  } else {
    const auto r = xa_mty_sync(al_nth(int64_t{1}, spec), env, state, dyn);
    [[maybe_unused]] const auto _a = xa_mty_analyze(
      al_head(r),
      al_nth(int64_t{2}, spec),
      al_nth(int64_t{3}, spec),
      xa_mty_cx(state, al_tail(r))
    );
    return xa_gtyp_eval(e, env, kstk, state, al_tail(r));
  }
}

