// [Alien pure view (cpp) | 74 fns, 0 structs | 0 effectful]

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

[[nodiscard]] AlVal xa_sym_wd_cont(auto val, auto kstk, auto n);
[[nodiscard]] AlVal xa_sym_str_member_p(auto s, auto xs);
[[nodiscard]] AlVal xa_sym_members_gen(auto tp);
[[nodiscard]] AlVal xa_sym_disp_join(auto ms, auto acc);

/// Tests whether a normalized type code is the canonical singleton symbol descriptor `"sym:<name>"`, the one
/// representation both the mono pass and the generic unifier carry for a quoted symbol literal type.
[[nodiscard]] AlVal xa_sym_lit_p(auto tp) {
  return (al_is_str(tp) &&
    (al_len(tp) > int64_t{4}) &&
    al_equal(al_sub(tp, int64_t{0}, int64_t{4}), "sym:"));
}

/// Exact symbol name a singleton descriptor carries (the `(symbol->string s)` bytes of the literal).
[[nodiscard]] AlVal xa_sym_lit_name(auto tp) {
  return al_sub(tp, int64_t{4}, al_len(tp));
}

/// Builds the canonical singleton descriptor for the symbol named `nm`.
[[nodiscard]] AlVal xa_sym_mk(auto nm) {
  return al_cat("sym:", nm);
}

/// Surface spelling of a singleton symbol type for diagnostics (`"sym:get"` reads back as `'get`).
[[nodiscard]] AlVal xa_sym_disp(auto tp) {
  return al_cat("'", xa_sym_lit_name(tp));
}

/// One-way widening of the feature: every singleton symbol type flows into plain `sym` (so no existing `sym`
/// code breaks), and `sym` never flows back into a singleton without a flow-sensitive narrowing.
[[nodiscard]] AlVal xa_sym_widen_ok_p(auto t1, auto t2) {
  return al_and(xa_sym_lit_p(t1), [&]() -> AlVal { return al_equal(t2, "sym"); });
}

/// Tests whether a generic-pass target type accepts every plain `sym`: `sym` itself, a nullable `(? T)` whose
/// inner type does, or a closed union listing `sym` (`(or sym str)`), so a singleton union widens into each.
[[nodiscard]] AlVal xa_sym_target_accepts_sym_p(auto db) {
  if (al_equal(db, "sym")) {
    return true;
  } else if (al_is_pair(db) && al_equal(al_head(db), "?") && al_is_pair(al_tail(db))) {
    return xa_sym_target_accepts_sym_p(al_nth(int64_t{1}, db));
  } else if (al_is_pair(db) &&
    al_equal(al_head(db), "or") &&
    al_is_pair(al_tail(db)) &&
    al_is_pair(al_nth(int64_t{1}, db))) {
    return xa_sym_str_member_p("sym", al_nth(int64_t{1}, db));
  } else {
    return nullptr;
  }
}

/// One-way widening of a closed singleton symbol union (`(or 'ok 'err)`) to a `sym`-accepting target (`sym`,
/// `(? sym)`, `(or sym str)`) inside immutable and covariant containers (`pair`, `tuple`, `list`, `vec`, `pvec`,
/// `future`, `map`); a nullable `(? (or 'ok 'err))` widens only into a nullable target, so it never reaches a
/// non-nullable `sym`. Strict invariant positions (`pid`, user invariant/contravariant generics) use
/// `xa-gtyp-inv-eq-loop` and never widen through this helper.
[[nodiscard]] AlVal xa_sym_union_widen_ok_p(auto da, auto db) {
  if (al_is_pair(da) && al_equal(al_head(da), "?") && al_is_pair(al_tail(da))) {
    if (al_is_pair(db) && al_equal(al_head(db), "?") && al_is_pair(al_tail(db))) {
      return xa_sym_union_widen_ok_p(al_nth(int64_t{1}, da), al_nth(int64_t{1}, db));
    } else {
      return nullptr;
    }
  } else if (al_is_null(xa_sym_members_gen(da))) {
    return nullptr;
  } else {
    return xa_sym_target_accepts_sym_p(db);
  }
}

/// Container element, key and value types, and every type a fresh unification variable absorbs, infer the
/// widened `sym`: a literal's exact symbol type survives only where an annotation asks for it, so
/// `(list 'a 'b)` stays a `(list sym)` and `(map 'a 1 'b 2)` a `(map sym i64)` exactly as before Wave-T12.
[[nodiscard]] AlVal xa_sym_widen_elem(auto tp) {
  if (al_truthy(xa_sym_lit_p(tp))) {
    return "sym";
  } else {
    return tp;
  }
}

/// Node budget of the deep widening walk, bounding the work one container element type can cost; a term past
/// the budget is handed back unchanged from that node down, which only ever keeps the shallow widening.
[[nodiscard]] AlVal xa_sym_wd_lim() {
  return int64_t{512};
}

/// Container constructors whose ARGUMENT positions a literal's inferred element type may widen through: the
/// builtin covariant product and collection shapes only. `fn`, `pid`, `or`, a rigid `("tp" ...)` parameter, a
/// `("uv" ...)` variable, a length-indexed `("vn" ...)` term and every user nominal stay opaque, because
/// widening a contravariant or invariant position would let a value reach a callee that never agreed to take
/// it (a `(fn ('get) i64)` element of a list must not become a `(fn (sym) i64)`).
[[nodiscard]] AlVal xa_sym_wd_ctor_p(auto c) {
  return xa_str_in(c, "pair", "tuple", "list", "vec", "pvec", "map", "future");
}

/// Tests whether a type term is a parameterized builtin container node (`("g"|"m" ctor (args ...) ...)`) the
/// widening may descend into. Only the argument list is rewritten; the tag, the constructor name and any
/// trailing per-slot literal metadata are copied verbatim, so no name slot can be mistaken for a type.
[[nodiscard]] AlVal xa_sym_wd_cont_node_p(auto tp) {
  return al_and(
    al_is_pair(tp),
    [&]() -> AlVal {
      return al_and(
        (al_equal(al_head(tp), "g") || al_equal(al_head(tp), "m")),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(al_tail(tp)),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(al_tail(al_tail(tp))),
                [&]() -> AlVal {
                  return al_and(
                    xa_proper_list_p(tp),
                    [&]() -> AlVal {
                      return al_and(
                        al_is_str(al_nth(int64_t{1}, tp)),
                        [&]() -> AlVal {
                          return al_and(
                            xa_sym_wd_ctor_p(al_nth(int64_t{1}, tp)),
                            [&]() -> AlVal {
                              return al_is_pair(al_nth(int64_t{2}, tp));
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

/// Tests whether a type term is a nullable `("?" T ...)` node, whose inner type is a covariant position.
[[nodiscard]] AlVal xa_sym_wd_opt_node_p(auto tp) {
  return al_and(
    al_is_pair(tp),
    [&]() -> AlVal {
      return al_and(
        al_equal(al_head(tp), "?"),
        [&]() -> AlVal {
          return al_and(al_is_pair(al_tail(tp)), [&]() -> AlVal { return xa_proper_list_p(tp); });
        }
      );
    }
  );
}

/// Tests whether a type term is a multi-value `("values" (T ...) ...)` node, whose slots are covariant.
[[nodiscard]] AlVal xa_sym_wd_values_node_p(auto tp) {
  return al_and(
    al_is_pair(tp),
    [&]() -> AlVal {
      return al_and(
        al_equal(al_head(tp), "values"),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(al_tail(tp)),
            [&]() -> AlVal {
              return al_and(xa_proper_list_p(tp), [&]() -> AlVal { return al_is_pair(al_nth(int64_t{1}, tp)); });
            }
          );
        }
      );
    }
  );
}

/// Explicit-stack pre-scan over exactly the nodes the rewriter descends into, so a term that would not change
/// is returned as is instead of being rebuilt.
[[nodiscard]] AlVal xa_sym_wd_has_p(auto stk, auto n) {
  if (al_is_null(stk)) {
    return nullptr;
  } else if (n > xa_sym_wd_lim()) {
    return nullptr;
  } else {
    const auto t0 = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_truthy(xa_sym_lit_p(t0))) {
      return true;
    } else if (al_truthy(xa_sym_wd_cont_node_p(t0))) {
      return xa_sym_wd_has_p(xa_rev_prepend(al_nth(int64_t{2}, t0), rem), (n + int64_t{1}));
    } else if (al_truthy(xa_sym_wd_opt_node_p(t0))) {
      return xa_sym_wd_has_p(al_cons(al_nth(int64_t{1}, t0), rem), (n + int64_t{1}));
    } else if (al_truthy(xa_sym_wd_values_node_p(t0))) {
      return xa_sym_wd_has_p(xa_rev_prepend(al_nth(int64_t{1}, t0), rem), (n + int64_t{1}));
    } else {
      return xa_sym_wd_has_p(rem, (n + int64_t{1}));
    }
  }
}

/// Grammar-aware explicit-stack rewriter replacing every singleton symbol descriptor in a covariant container
/// argument with plain `sym`. Frame kind 0 rebuilds a container's argument list, 1 a `("?" ...)` node and 2 a
/// `("values" ...)` node; every other term, including a closed symbol union, is handed back untouched.
[[nodiscard]] AlVal xa_sym_wd_ev(auto tp, auto kstk, auto n) {
  if (n > xa_sym_wd_lim()) {
    return xa_sym_wd_cont(tp, kstk, n);
  } else if (al_truthy(xa_sym_lit_p(tp))) {
    return xa_sym_wd_cont("sym", kstk, (n + int64_t{1}));
  } else if (al_truthy(xa_sym_wd_cont_node_p(tp))) {
    const auto as = al_nth(int64_t{2}, tp);
    return xa_sym_wd_ev(
      al_head(as),
      al_cons(al_list(
        int64_t{0},
        al_head(tp),
        al_nth(int64_t{1}, tp),
        nullptr,
        al_tail(as),
        al_tail(al_tail(al_tail(tp)))
      ), kstk),
      (n + int64_t{1})
    );
  } else if (al_truthy(xa_sym_wd_opt_node_p(tp))) {
    return xa_sym_wd_ev(
      al_nth(int64_t{1}, tp),
      al_cons(al_list(int64_t{1}, al_tail(al_tail(tp))), kstk),
      (n + int64_t{1})
    );
  } else if (al_truthy(xa_sym_wd_values_node_p(tp))) {
    const auto ts = al_nth(int64_t{1}, tp);
    return xa_sym_wd_ev(
      al_head(ts),
      al_cons(al_list(int64_t{2}, nullptr, al_tail(ts), al_tail(al_tail(tp))), kstk),
      (n + int64_t{1})
    );
  } else {
    return xa_sym_wd_cont(tp, kstk, (n + int64_t{1}));
  }
}

/// Continuation step of the deep widening rewriter, filling one slot of the node on top of the frame stack and
/// rebuilding that node once its last slot is done.
[[nodiscard]] AlVal xa_sym_wd_cont(auto val, auto kstk, auto n) {
  if (al_is_null(kstk)) {
    return val;
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    const auto kind = al_head(fr);
    if (al_equal(kind, int64_t{0})) {
      const auto ndone = al_cons(val, al_nth(int64_t{3}, fr));
      const auto todo = al_nth(int64_t{4}, fr);
      if (al_is_pair(todo)) {
        return xa_sym_wd_ev(
          al_head(todo),
          al_cons(al_list(
            int64_t{0},
            al_nth(int64_t{1}, fr),
            al_nth(int64_t{2}, fr),
            ndone,
            al_tail(todo),
            al_nth(int64_t{5}, fr)
          ), rem),
          n
        );
      } else {
        return xa_sym_wd_cont(
          al_cons(al_nth(int64_t{1}, fr), al_cons(al_nth(int64_t{2}, fr), al_cons(al_reverse(ndone), al_nth(int64_t{5}, fr)))),
          rem,
          n
        );
      }
    } else if (al_equal(kind, int64_t{1})) {
      return xa_sym_wd_cont(al_cons("?", al_cons(val, al_nth(int64_t{1}, fr))), rem, n);
    } else {
      const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
      const auto todo = al_nth(int64_t{2}, fr);
      if (al_is_pair(todo)) {
        return xa_sym_wd_ev(
          al_head(todo),
          al_cons(al_list(int64_t{2}, ndone, al_tail(todo), al_nth(int64_t{3}, fr)), rem),
          n
        );
      } else {
        return xa_sym_wd_cont(
          al_cons("values", al_cons(al_reverse(ndone), al_nth(int64_t{3}, fr))),
          rem,
          n
        );
      }
    }
  }
}

/// Deep form of `xa-sym-widen-elem` for container element, key and value types: a literal pair, tuple or
/// nested covariant container of quoted symbols infers the same widened `sym` slots it did before Wave-T12, so
/// `(list (cons 'x 'fix) (cons 'y 'total))` stays one `(list (pair sym sym))` instead of splitting into a
/// heterogeneous list. A closed symbol union is an annotation's type, never a literal's, so it is left exact,
/// and so is every contravariant, invariant or opaque position (`xa-sym-wd-ctor-p`).
[[nodiscard]] AlVal xa_sym_widen_deep(auto tp) {
  if (al_truthy(xa_sym_lit_p(tp))) {
    return "sym";
  } else if (al_is_null(al_is_pair(tp))) {
    return tp;
  } else if (al_is_null(xa_sym_wd_has_p(al_list(tp), int64_t{0}))) {
    return tp;
  } else {
    return xa_sym_wd_ev(tp, nullptr, int64_t{0});
  }
}

/// Coarse mono-pass symbol compatibility: plain `sym` and a singleton interoperate in BOTH directions, because
/// the legacy pass has no flow-sensitive narrowing; `xa-gtyp-check-mod-lim` applies the one-way rule precisely.
[[nodiscard]] AlVal xa_sym_mono_compat_p(auto t1, auto t2) {
  return al_or(
    al_and(xa_sym_lit_p(t1), [&]() -> AlVal { return al_equal(t2, "sym"); }),
    [&]() -> AlVal {
      return al_and(al_equal(t1, "sym"), [&]() -> AlVal { return xa_sym_lit_p(t2); });
    }
  );
}

/// Runtime kind a singleton descriptor behaves as, so predicate narrowing and union partitioning keep
/// treating `'get` as a `sym` (`nil` for every other type code).
[[nodiscard]] AlVal xa_sym_kind(auto m) {
  if (al_truthy(xa_sym_lit_p(m))) {
    return "sym";
  } else {
    return nullptr;
  }
}

/// Tests whether a string already occurs in a plain list of strings.
[[nodiscard]] AlVal xa_sym_str_member_p(auto s, auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_equal(al_head(xs), s)) {
    return true;
  } else {
    return xa_sym_str_member_p(s, al_tail(xs));
  }
}

/// Tests whether every member of a union member list is a singleton symbol type, which is what makes the
/// union closed enough for exhaustive `case` checking.
[[nodiscard]] AlVal xa_sym_all_lit_p(auto ms) {
  if (al_is_null(ms)) {
    return nullptr;
  } else if (al_is_null(xa_sym_lit_p(al_head(ms)))) {
    return nullptr;
  } else if (al_is_null(al_tail(ms))) {
    return true;
  } else {
    return xa_sym_all_lit_p(al_tail(ms));
  }
}

/// Tests whether a union member list holds the singleton named `nm`.
[[nodiscard]] AlVal xa_sym_name_member_p(auto nm, auto ms) {
  if (al_is_null(ms)) {
    return nullptr;
  } else if (al_truthy(xa_sym_lit_p(al_head(ms))) && al_equal(xa_sym_lit_name(al_head(ms)), nm)) {
    return true;
  } else {
    return xa_sym_name_member_p(nm, al_tail(ms));
  }
}

/// Member list with the singleton named `nm` removed, used by false-branch `(eq x 'nm)` narrowing.
[[nodiscard]] AlVal xa_sym_drop_name(auto ms, auto nm, auto acc) {
  if (al_is_null(ms)) {
    return al_reverse(acc);
  } else if (al_truthy(xa_sym_lit_p(al_head(ms))) && al_equal(xa_sym_lit_name(al_head(ms)), nm)) {
    return xa_sym_drop_name(al_tail(ms), nm, acc);
  } else {
    return xa_sym_drop_name(al_tail(ms), nm, al_cons(al_head(ms), acc));
  }
}

/// Closed singleton symbol members of a GENERIC-pass type (`"sym:x"` or `("or" (...))`), else `nil`.
[[nodiscard]] AlVal xa_sym_members_gen(auto tp) {
  if (al_truthy(xa_sym_lit_p(tp))) {
    return al_list(tp);
  } else if (al_is_pair(tp) &&
    al_equal(al_head(tp), "or") &&
    al_truthy(xa_sym_all_lit_p(al_nth(int64_t{1}, tp)))) {
    return al_nth(int64_t{1}, tp);
  } else {
    return nullptr;
  }
}

/// Closed singleton symbol members of a MONO-pass type (`"sym:x"`, `(or m ...)`, or narrowed `(or-inf m ...)`), else `nil`.
[[nodiscard]] AlVal xa_sym_members_mono(auto tp) {
  if (al_truthy(xa_sym_lit_p(tp))) {
    return al_list(tp);
  } else if (al_is_pair(tp) &&
    (al_eq(al_head(tp), al_sym("or")) || al_eq(al_head(tp), al_sym("or-inf"))) &&
    al_truthy(xa_sym_all_lit_p(al_tail(tp)))) {
    return al_tail(tp);
  } else {
    return nullptr;
  }
}

/// Tests whether a generic closed-union descriptor carries the `'inf` provenance marker added by branch joins
/// and flow-sensitive narrowing, distinguishing inferred unions from declared annotations.
[[nodiscard]] AlVal xa_sym_or_inf_p(auto tp) {
  return (al_is_pair(tp) &&
    al_equal(al_head(tp), "or") &&
    (!(al_is_null(xa_nth_safe(int64_t{2}, tp)))));
}

/// Maximum number of members a joined closed symbol union keeps before widening to plain `sym`, bounding the
/// descriptors a long chain of symbol-returning branches can build.
[[nodiscard]] AlVal xa_sym_join_lim() {
  return int64_t{24};
}

/// Folds one member list into a reversed deduplicated accumulator.
[[nodiscard]] AlVal xa_sym_union_add(auto ms, auto acc) {
  if (al_is_null(ms)) {
    return acc;
  } else if (al_truthy(xa_sym_str_member_p(al_head(ms), acc))) {
    return xa_sym_union_add(al_tail(ms), acc);
  } else {
    return xa_sym_union_add(al_tail(ms), al_cons(al_head(ms), acc));
  }
}

/// Deduplicated union of two singleton member lists in first-seen order.
[[nodiscard]] AlVal xa_sym_union2(auto a, auto b) {
  return al_reverse(xa_sym_union_add(b, xa_sym_union_add(a, nullptr)));
}

/// Tests whether a generic-pass type is plain `sym` or a closed singleton symbol type or union, the family a
/// symbol branch join stays inside.
[[nodiscard]] AlVal xa_sym_symish_p(auto tp) {
  return (al_equal(tp, "sym") || (!al_is_null(xa_sym_members_gen(tp))));
}

/// Branch join of two generic-pass singleton symbol types or closed symbol unions: `(if c 'get 'post)` joins
/// to `("or" ("sym:get" "sym:post") 'inf)`, mixing with non-singleton `sym` (or overflowing the union budget)
/// widens cleanly to `sym`, and joining two identical DECLARED closed unions preserves declared provenance.
[[nodiscard]] AlVal xa_sym_join_gen(auto d1, auto d2) {
  if (al_equal(d1, "sym") && al_truthy(xa_sym_symish_p(d2))) {
    return "sym";
  } else if (al_equal(d2, "sym") && al_truthy(xa_sym_symish_p(d1))) {
    return "sym";
  } else if (al_truthy(xa_gtyp_or_p(d1)) &&
    al_truthy(xa_gtyp_or_p(d2)) &&
    al_is_null(xa_sym_or_inf_p(d1)) &&
    al_is_null(xa_sym_or_inf_p(d2)) &&
    al_truthy(xa_sym_all_lit_p(al_nth(int64_t{1}, d1))) &&
    al_truthy(xa_sym_all_lit_p(al_nth(int64_t{1}, d2))) &&
    al_truthy(xa_gtyp_or_set_eq_p(al_nth(int64_t{1}, d1), al_nth(int64_t{1}, d2)))) {
    return d1;
  } else {
    const auto a = xa_sym_members_gen(d1);
    const auto b = xa_sym_members_gen(d2);
    if (al_is_null(a) || al_is_null(b)) {
      return nullptr;
    } else {
      const auto ms = xa_sym_union2(a, b);
      if (xa_list_len(ms) > xa_sym_join_lim()) {
        return "sym";
      } else if (al_is_null(al_tail(ms))) {
        return al_head(ms);
      } else {
        return al_list("or", ms, al_sym("inf"));
      }
    }
  }
}

/// Branch-join result for the generic join's union arm: the exact closed symbol union when both sides are
/// symbol types, else the ordinary `(or d1 d2)` descriptor (preserving `subst` for budget diagnostics).
[[nodiscard]] AlVal xa_sym_join_or(auto d1, auto d2, auto subst) {
  const auto sj = xa_sym_join_gen(d1, d2);
  if (al_is_null(sj)) {
    return xa_gtyp_mk_or_in(al_list(d1, d2), subst);
  } else {
    return sj;
  }
}

/// Recognizes `(quote <x>)` written in a type position; the reader parses `'ok` into exactly this shape.
[[nodiscard]] AlVal xa_sym_type_quote_p(auto typ) {
  return (al_is_pair(typ) &&
    al_is_sym(al_head(typ)) &&
    al_equal(al_string_downcase(al_str(al_head(typ))), "quote") &&
    al_is_pair(al_tail(typ)) &&
    al_is_null(al_tail(al_tail(typ))));
}

/// Exact symbol name of a quoted type literal, rejecting every non-symbol quote (`'123`, `'"s"`, `'(a b)`,
/// `'nil`, `'t`) and the EMPTY pipe-quoted symbol `'||` with a `Type error`, because only a non-empty symbol
/// names a singleton symbol type (`alien-verify` and `alien-lean` reject `'||` the same way).
[[nodiscard]] AlVal xa_sym_type_quote_name(auto typ) {
  const auto qv = al_nth(int64_t{1}, typ);
  if (al_is_null(qv)) {
    throw std::runtime_error(al_str("Type error: invalid quoted type 'nil, expected a symbol literal"));
  } else if (al_eq(qv, true)) {
    throw std::runtime_error(al_str("Type error: invalid quoted type 't, expected a symbol literal"));
  } else if (al_is_sym(qv) && (al_len(al_str(qv)) > int64_t{0})) {
    return al_str(qv);
  } else {
    throw std::runtime_error(al_str(al_cat("Type error: invalid quoted type '", al_cat(al_format_sexp(qv), ", expected a symbol literal"))));
  }
}

/// Normalizes a quoted symbol type annotation to its canonical `"sym:<name>"` runtime descriptor.
[[nodiscard]] AlVal xa_sym_type_quote_norm(auto typ) {
  return xa_sym_mk(xa_sym_type_quote_name(typ));
}

/// Singleton symbol names of a union's member list, in source order; every other member is skipped, so a
/// repeat is caught whether or not the union is closed, exactly as `alien-lean` catches it.
[[nodiscard]] AlVal xa_sym_union_lit_names(auto ms, auto acc) {
  if (al_is_null(al_is_pair(ms))) {
    return al_reverse(acc);
  } else {
    return xa_sym_union_lit_names(
      al_tail(ms),
      al_if(al_truthy(xa_sym_type_quote_p(al_head(ms))), [&]() { return al_cons(xa_sym_type_quote_name(al_head(ms)), acc); }, [&]() { return acc; })
    );
  }
}

/// First name of `names` that already appeared, or nil when they are pairwise distinct.
[[nodiscard]] AlVal xa_sym_first_dup(auto names, auto seen) {
  if (al_is_null(names)) {
    return nullptr;
  } else if (!(al_is_null(xa_sb_has_p(al_head(names), seen)))) {
    return al_head(names);
  } else {
    return xa_sym_first_dup(al_tail(names), xa_avl_put(al_head(names), true, seen));
  }
}

/// Rejects a union that repeats a singleton symbol member. The reader folds symbol case, so `'ok` and `'OK`
/// are one and the same member and `(or 'ok 'OK)` is the same mistake as `(or 'ok 'ok)`: the second arm is
/// unreachable, and `case` exhaustiveness over the union would otherwise count one member twice. The
/// wording matches `alien-verify` and `alien-lean`, so all three tools reject the same source.
[[nodiscard]] AlVal xa_sym_chk_union_dups(auto ms) {
  const auto dup = xa_sym_first_dup(xa_sym_union_lit_names(ms, nullptr), nullptr);
  if (al_is_null(dup)) {
    return true;
  } else {
    throw std::runtime_error(al_str(al_cat("Type error: duplicate member '", al_cat(dup, al_cat(" in singleton symbol union ", al_format_sexp(al_cons(al_sym("or"), ms)))))));
  }
}

/// Runtime guard predicate of a singleton descriptor: the value must be a symbol AND `eq` to that exact
/// symbol, so a wrong symbol and every non-symbol both trap with `Runtime type error`.
[[nodiscard]] AlVal xa_sym_guard_ast(auto vsym, auto nm) {
  return al_list(
    al_sym("and"),
    al_list(al_sym("__xa_b_symbolp"), vsym),
    al_list(al_sym("__xa_b_eq"), vsym, al_list(al_sym("quote"), al_sym(nm)))
  );
}

/// Guard predicate for a normalized type code when (and only when) it is a singleton symbol descriptor.
[[nodiscard]] AlVal xa_sym_guard_for(auto vsym, auto pt) {
  if (al_truthy(xa_sym_lit_p(pt))) {
    return xa_sym_guard_ast(vsym, xa_sym_lit_name(pt));
  } else {
    return nullptr;
  }
}

/// Symbol name of a `(quote <sym>)` VALUE expression, or `nil` for every other expression, so an equality
/// test against a quoted symbol literal can narrow the other operand.
[[nodiscard]] AlVal xa_sym_quote_expr_name(auto e) {
  if (al_is_null(xa_sym_type_quote_p(e))) {
    return nullptr;
  } else {
    const auto qv = al_nth(int64_t{1}, e);
    if (al_is_sym(qv) && (!al_is_null(qv)) && (!(al_eq(qv, true)))) {
      return al_str(qv);
    } else {
      return nullptr;
    }
  }
}

/// Positive `(eq x 'name)` narrowing of a plain `sym` (or still-unknown) local to the singleton it must hold,
/// matching the mono pass (`xa-typ-pred-refine-one`), which narrows an `any` local the same way.
[[nodiscard]] AlVal xa_sym_narrow_wide(auto cur, auto nm, auto truth) {
  if (al_truthy(truth) && (al_is_null(cur) || al_equal(cur, "sym") || al_equal(cur, "__err__"))) {
    return al_cons(true, xa_sym_mk(nm));
  } else {
    return nullptr;
  }
}

/// Narrowing of a non-nullable type through `(eq x 'nm)`: the true branch keeps the single member and the
/// false branch drops it (`"__err__"` when nothing survives, which marks the branch unreachable). A multi-member
/// narrowed remainder carries the `'inf` provenance marker so a catch-all `case` in that branch stays open.
[[nodiscard]] AlVal xa_sym_narrow_in(auto cur, auto nm, auto truth) {
  const auto ms = xa_sym_members_gen(cur);
  if (al_is_null(ms)) {
    return xa_sym_narrow_wide(cur, nm, truth);
  } else if (al_truthy(truth)) {
    if (al_truthy(xa_sym_name_member_p(nm, ms))) {
      return al_cons(true, xa_sym_mk(nm));
    } else {
      return al_cons(true, "__err__");
    }
  } else {
    const auto rest = xa_sym_drop_name(ms, nm, nullptr);
    if (al_equal(xa_list_len(rest), xa_list_len(ms))) {
      return nullptr;
    } else if (al_is_null(rest)) {
      return al_cons(true, "__err__");
    } else if (al_is_null(al_tail(rest))) {
      return al_cons(true, al_head(rest));
    } else {
      return al_cons(true, al_list("or", rest, al_sym("inf")));
    }
  }
}

/// Flow-sensitive narrowing of a local's generic type through a symbol equality test, carrying a nullable
/// `(? T)` wrapper into the false branch (the test says nothing about `nil` there).
[[nodiscard]] AlVal xa_sym_narrow_eq(auto cur, auto nm, auto truth) {
  const auto isopt = (al_is_pair(cur) && al_equal(al_head(cur), "?"));
  const auto inner = al_if(al_truthy(isopt), [&]() { return al_nth(int64_t{1}, cur); }, [&]() { return cur; });
  const auto r = xa_sym_narrow_in(inner, nm, truth);
  if (al_is_null(r)) {
    return nullptr;
  } else if (al_truthy(isopt) && al_is_null(truth)) {
    return al_cons(true, xa_gtyp_mk_opt(al_tail(r)));
  } else {
    return r;
  }
}

/// Splits an unshadowed 2-argument `eq`/`equal` test into `(local-name . symbol-name)` when exactly one side
/// is a quoted symbol literal and the other an unmutated local variable, else `nil`.
[[nodiscard]] AlVal xa_sym_eq_test_pair(auto args, auto mset) {
  const auto a = al_head(args);
  const auto b = al_nth(int64_t{1}, args);
  const auto an = xa_sym_quote_expr_name(a);
  const auto bn = xa_sym_quote_expr_name(b);
  const auto v = [&]() -> AlVal {
    if (al_is_null(an) && (!al_is_null(bn))) {
      return a;
    } else if (al_is_null(bn) && (!al_is_null(an))) {
      return b;
    } else {
      return nullptr;
    }
  }();
  const auto nm = al_if(al_is_null(an), [&]() { return bn; }, [&]() { return an; });
  if (al_is_null(nm) ||
    al_is_null(v) ||
    al_is_null(al_is_sym(v)) ||
    (!(al_is_null(xa_sb_has_p(al_str(v), mset))))) {
    return nullptr;
  } else {
    return al_cons(al_str(v), nm);
  }
}

/// Mono-pass fact an unshadowed 2-argument `eq`/`equal` test against a quoted symbol literal proves about an
/// unmutated local: `(local . "sym:<name>")` on its TRUE branch and `(local . (sym-not . <name>))` on its FALSE
/// branch, or `nil` when the test proves nothing.
[[nodiscard]] AlVal xa_sym_mono_eq_fact(auto hn, auto args, auto env, auto funs, auto mset, auto truth) {
  if (al_is_null(xa_str_in(xa_bi_name(hn), "eq", "equal"))) {
    return nullptr;
  } else if (al_is_null(xa_bi_alias_p(hn)) &&
    (al_truthy(xa_sb_has_p(hn, env)) || al_truthy(xa_sb_has_p(hn, funs)))) {
    return nullptr;
  } else if (al_is_null((al_is_pair(args) && al_is_pair(al_tail(args)) && al_is_null(al_tail(al_tail(args)))))) {
    return nullptr;
  } else {
    const auto pr = xa_sym_eq_test_pair(args, mset);
    if (al_is_null(pr) || al_is_null(xa_sb_has_p(al_head(pr), env))) {
      return nullptr;
    } else {
      return al_cons(al_head(pr), al_if(al_truthy(truth), [&]() { return xa_sym_mk(al_tail(pr)); }, [&]() { return al_cons(al_sym("sym-not"), al_tail(pr)); }));
    }
  }
}

/// Narrowing of a mono-pass local descriptor through a positive singleton equality (`"sym:<name>"`) or negative
/// subtraction (`(sym-not . <name>)`), preserving an outer `(opt ...)` wrapper on the false branch.
[[nodiscard]] AlVal xa_sym_mono_refine(auto tp, auto tgt) {
  const auto isopt = (al_is_pair(tp) && al_eq(al_head(tp), al_sym("opt")));
  const auto isopt_s = al_and(al_is_str(tp), [&]() -> AlVal { return xa_typ_is_opt_p(tp); });
  const auto inner = [&]() -> AlVal {
    if (al_truthy(isopt)) {
      return al_tail(tp);
    } else if (al_truthy(isopt_s)) {
      return xa_typ_opt_inner(tp);
    } else {
      return tp;
    }
  }();
  const auto ms = xa_sym_members_mono(inner);
  if (al_is_pair(tgt) && al_eq(al_head(tgt), al_sym("sym-not"))) {
    if (al_is_null(ms)) {
      return tp;
    } else {
      const auto rest = xa_sym_drop_name(ms, al_tail(tgt), nullptr);
      if (al_equal(xa_list_len(rest), xa_list_len(ms))) {
        return tp;
      } else if (al_is_null(rest)) {
        if (al_truthy(isopt) || al_truthy(isopt_s)) {
          return "nil";
        } else {
          return al_sym("dead");
        }
      } else if (al_is_null(al_tail(rest))) {
        if (al_truthy(isopt) || al_truthy(isopt_s)) {
          return al_cat("opt:", al_head(rest));
        } else {
          return al_head(rest);
        }
      } else {
        const auto u = al_cons(al_sym("or-inf"), rest);
        if (al_truthy(isopt) || al_truthy(isopt_s)) {
          return al_cons(al_sym("opt"), u);
        } else {
          return u;
        }
      }
    }
  } else {
    const auto nm = xa_sym_lit_name(tgt);
    if (!al_is_null(ms)) {
      if (al_truthy(xa_sym_name_member_p(nm, ms))) {
        return tgt;
      } else {
        return al_sym("dead");
      }
    } else if (al_is_null(inner) ||
      al_equal(inner, int64_t{0}) ||
      al_equal(inner, "sym") ||
      al_equal(inner, "__err__")) {
      return tgt;
    } else {
      return tp;
    }
  }
}

/// Refines the flow environment of one branch of an `(eq x 'name)` / `(equal x 'name)` test, leaving it
/// untouched when the test names no unmutated local or the local's type learns nothing.
[[nodiscard]] AlVal xa_sym_narrow_eq_env(auto args, auto env, auto state, auto dyn, auto truth) {
  const auto pr = xa_sym_eq_test_pair(args, al_at_c<4>(state));
  if (al_is_null(pr)) {
    return env;
  } else {
    const auto hit = xa_avl_get(al_head(pr), al_head(env));
    if (al_is_null(hit)) {
      return env;
    } else {
      const auto r = xa_sym_narrow_eq(xa_gtyp_deref(al_tail(hit), al_head(dyn)), al_tail(pr), truth);
      if (al_is_null(r)) {
        return env;
      } else {
        return xa_gtyp_env_put(al_head(pr), al_tail(r), env);
      }
    }
  }
}

/// Surface spelling of a closed singleton symbol scrutinee type for the Wave-T12 `case` diagnostics.
[[nodiscard]] AlVal xa_sym_desc_disp(auto ms) {
  if (al_is_pair(ms) && al_is_null(al_tail(ms))) {
    return xa_sym_disp(al_head(ms));
  } else {
    return al_cat("(or", al_cat(xa_sym_disp_join(ms, ""), ")"));
  }
}

/// Appends space-separated surface spellings of every singleton member onto `acc`.
[[nodiscard]] AlVal xa_sym_disp_join(auto ms, auto acc) {
  if (al_is_null(ms)) {
    return acc;
  } else {
    return xa_sym_disp_join(al_tail(ms), al_cat(acc, al_cat(" ", xa_sym_disp(al_head(ms)))));
  }
}

/// Keys a `case` clause head names: a bare atom head is one key, a list head is its key list.
[[nodiscard]] AlVal xa_sym_case_keys(auto hd) {
  if (al_is_pair(hd)) {
    return hd;
  } else {
    return al_list(hd);
  }
}

/// Displays one `case` key for the unreachable-arm diagnostic (`'geet` for a symbol, the raw datum else).
[[nodiscard]] AlVal xa_sym_key_disp(auto k) {
  if (al_is_sym(k)) {
    return al_cat("'", al_str(k));
  } else {
    return al_format_sexp(k);
  }
}

/// Tests whether a `case` clause is the `else`/`t` catch-all arm.
[[nodiscard]] AlVal xa_sym_case_def_p(auto cl) {
  return al_and(
    al_is_pair(cl),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(al_tail(cl)),
        [&]() -> AlVal {
          return xa_case_is_def_head_p(al_head(cl));
        }
      );
    }
  );
}

/// A `case` key is an UNEVALUATED datum, so a quoted symbol key `'get` compares against the two-element list
/// `(quote get)` and can never match a symbol scrutinee; it is rejected with the spelling the author meant.
[[nodiscard]] AlVal xa_sym_quoted_key_err(auto k) {
  const auto qn = xa_sym_quote_expr_name(k);
  throw std::runtime_error(al_str(al_cat("Type error: quoted case key '", al_cat(qn, al_cat(" cannot match symbol scrutinee; write bare key (", al_cat(qn, ")"))))));
}

/// Validates one clause's keys against the scrutinee's closed members, raising `quoted case key`,
/// `duplicate case arm` and `unreachable case arm` with the exact Wave-T12 wording, and returns the
/// extended covered-name list.
[[nodiscard]] AlVal xa_sym_case_keys_scan(auto ks, auto ms, auto covered) {
  if (al_is_null(al_is_pair(ks))) {
    return covered;
  } else {
    const auto k = al_head(ks);
    const auto nm = al_if((al_is_sym(k) && (!al_is_null(k)) && (!(al_eq(k, true)))), [&]() { return al_str(k); }, [&]() { return nullptr; });
    if (al_is_null(nm) && (!al_is_null(xa_sym_quote_expr_name(k)))) {
      return xa_sym_quoted_key_err(k);
    } else if (al_is_null(nm) || al_is_null(xa_sym_name_member_p(nm, ms))) {
      throw std::runtime_error(al_str(al_cat("Type error: unreachable case arm ", al_cat(xa_sym_key_disp(k), al_cat(" not in ", xa_sym_desc_disp(ms))))));
    } else if (al_truthy(xa_sym_str_member_p(nm, covered))) {
      throw std::runtime_error(al_str(al_cat("Type error: duplicate case arm '", nm)));
    } else {
      return xa_sym_case_keys_scan(al_tail(ks), ms, al_cons(nm, covered));
    }
  }
}

/// Collects one clause's keys WITHOUT raising, used by the inference probe that only needs coverage.
[[nodiscard]] AlVal xa_sym_case_keys_safe(auto ks, auto ms, auto covered) {
  if (al_is_null(al_is_pair(ks))) {
    return covered;
  } else {
    const auto k = al_head(ks);
    const auto nm = al_if((al_is_sym(k) && (!al_is_null(k)) && (!(al_eq(k, true)))), [&]() { return al_str(k); }, [&]() { return nullptr; });
    return xa_sym_case_keys_safe(
      al_tail(ks),
      ms,
      al_if(((!al_is_null(nm)) && al_truthy(xa_sym_name_member_p(nm, ms))), [&]() { return al_cons(nm, covered); }, [&]() { return covered; })
    );
  }
}

/// Open-dispatch key scan of a `case` that HAS a catch-all over an inferred closed type: a key outside the
/// type is dead but legal (a macro-generated dispatch table, or a scrutinee narrowed by `(eq x 'get)`), so only
/// an always-wrong quoted key (`'get`, and the never-symbol `'nil`, `'t`, `'3`) and a repeated symbol key are
/// rejected. Returns the extended seen-name list.
[[nodiscard]] AlVal xa_sym_case_keys_open(auto ks, auto ms, auto covered) {
  if (al_is_null(al_is_pair(ks))) {
    return covered;
  } else {
    const auto k = al_head(ks);
    const auto nm = al_if((al_is_sym(k) && (!al_is_null(k)) && (!(al_eq(k, true)))), [&]() { return al_str(k); }, [&]() { return nullptr; });
    if (al_is_null(nm) && (!al_is_null(xa_sym_quote_expr_name(k)))) {
      return xa_sym_quoted_key_err(k);
    } else if (al_is_null(nm) && al_truthy(xa_sym_type_quote_p(k))) {
      throw std::runtime_error(al_str(al_cat("Type error: unreachable case arm ", al_cat(xa_sym_key_disp(k), al_cat(" not in ", xa_sym_desc_disp(ms))))));
    } else if (al_is_null(nm)) {
      return xa_sym_case_keys_open(al_tail(ks), ms, covered);
    } else if (al_truthy(xa_sym_str_member_p(nm, covered))) {
      throw std::runtime_error(al_str(al_cat("Type error: duplicate case arm '", nm)));
    } else {
      return xa_sym_case_keys_open(al_tail(ks), ms, al_cons(nm, covered));
    }
  }
}

/// Scans every clause of a `case` over a closed singleton symbol scrutinee, returning
/// `(covered-names . has-catch-all)`. `mode` 0 raises every diagnostic, 1 is the non-raising inference probe
/// and 2 the open-dispatch scan (`xa-sym-case-keys-open`, whose seen names are not a coverage set).
[[nodiscard]] AlVal xa_sym_case_scan(auto cls, auto ms, auto covered, auto hasdef, auto mode) {
  if (al_is_null(cls)) {
    return al_cons(covered, hasdef);
  } else if (al_is_null(al_is_pair(al_head(cls)))) {
    return al_cons(covered, hasdef);
  } else if (al_truthy(xa_sym_case_def_p(al_head(cls)))) {
    return xa_sym_case_scan(al_tail(cls), ms, covered, true, mode);
  } else if (al_is_null(al_is_pair(al_tail(al_head(cls))))) {
    return al_cons(covered, hasdef);
  } else {
    const auto ks = xa_sym_case_keys(al_head(al_head(cls)));
    return xa_sym_case_scan(
      al_tail(cls),
      ms,
      [&]() -> AlVal {
        if (al_equal(mode, int64_t{1})) {
          return xa_sym_case_keys_safe(ks, ms, covered);
        } else if (al_equal(mode, int64_t{2})) {
          return xa_sym_case_keys_open(ks, ms, covered);
        } else {
          return xa_sym_case_keys_scan(ks, ms, covered);
        }
      }(),
      hasdef,
      mode
    );
  }
}

/// Tests whether a `case` reaches a `t`/`else` catch-all arm, stopping at the first malformed clause exactly as
/// `xa-sym-case-scan` (and `xa-gtyp-case-has-def-p`) do.
[[nodiscard]] AlVal xa_sym_case_any_def_p(auto cls) {
  if (al_is_null(al_is_pair(cls))) {
    return nullptr;
  } else if (al_is_null(al_is_pair(al_head(cls)))) {
    return nullptr;
  } else if (al_truthy(xa_sym_case_def_p(al_head(cls)))) {
    return true;
  } else if (al_is_null(al_is_pair(al_tail(al_head(cls))))) {
    return nullptr;
  } else {
    return xa_sym_case_any_def_p(al_tail(cls));
  }
}

/// First member of the scrutinee's closed union no arm covers, or `nil` when every member is matched.
[[nodiscard]] AlVal xa_sym_case_missing(auto ms, auto covered) {
  if (al_is_null(ms)) {
    return nullptr;
  } else if (al_truthy(xa_sym_str_member_p(xa_sym_lit_name(al_head(ms)), covered))) {
    return xa_sym_case_missing(al_tail(ms), covered);
  } else {
    return al_head(ms);
  }
}

/// A literal `(quote ...)` scrutinee keeps the legacy `case` behaviour: its singleton type IS the literal, so
/// every other arm would read as unreachable, which is noise rather than a bug in the program.
[[nodiscard]] AlVal xa_sym_case_scrut_ok_p(auto scrut) {
  return al_is_null(xa_sym_type_quote_p(scrut));
}

/// Full Wave-T12 `case` check: raises `duplicate case arm`, `unreachable case arm` and `non-exhaustive case`,
/// and returns `t` when the form leaves no implicit `nil` fallthrough (statically total, or a catch-all). A
/// `case` with a catch-all is an open dispatch: unless `strictdef` says the closed type was declared, its keys
/// get only the open scan, so an inferred type never turns a legal legacy arm into a compile error.
[[nodiscard]] AlVal xa_sym_case_verify(auto ms, auto cls, auto strictdef) {
  const auto isopen = al_and(al_is_null(strictdef), [&]() -> AlVal { return xa_sym_case_any_def_p(cls); });
  const auto sc = xa_sym_case_scan(
    cls,
    ms,
    nullptr,
    nullptr,
    (al_truthy(isopen) ? int64_t{2} : int64_t{0})
  );
  const auto miss = al_if(al_truthy(isopen), [&]() { return nullptr; }, [&]() { return xa_sym_case_missing(ms, al_head(sc)); });
  if (al_is_null(miss)) {
    return true;
  } else if (!al_is_null(al_tail(sc))) {
    return true;
  } else {
    throw std::runtime_error(al_str(al_cat("Type error: non-exhaustive case on ", al_cat(xa_sym_desc_disp(ms), al_cat(": missing ", xa_sym_disp(miss))))));
  }
}

/// Non-raising exhaustiveness probe so type INFERENCE keeps the exact join of a statically total `case`
/// (returning `t`) without turning a speculative inference round into a compile error.
[[nodiscard]] AlVal xa_sym_case_exh_p(auto ms, auto cls) {
  const auto sc = xa_sym_case_scan(cls, ms, nullptr, nullptr, int64_t{1});
  return ((!al_is_null(al_tail(sc))) || al_is_null(xa_sym_case_missing(ms, al_head(sc))));
}

/// Generic-pass entry: verifies a `case` whose scrutinee has a closed singleton symbol type and reports
/// whether the form is total; every other scrutinee keeps the caller's `hasdef`. Declared closed unions of
/// two or more members (`("or" ms)` without `'inf`) keep the unreachable-arm typo check even under a catch-all,
/// while inferred branch joins and narrowed unions (`("or" ms 'inf)`) and lone singletons keep the open scan.
[[nodiscard]] AlVal xa_sym_case_chk_gen(auto scrut, auto vt, auto cls, auto hasdef) {
  if (al_is_null(xa_sym_case_scrut_ok_p(scrut))) {
    return hasdef;
  } else {
    const auto ms = xa_sym_members_gen(vt);
    if (al_is_null(ms)) {
      return hasdef;
    } else {
      return al_or(
        xa_sym_case_verify(
          ms,
          cls,
          (al_is_pair(al_tail(ms)) && al_is_null(xa_sym_or_inf_p(vt)))
        ),
        [&]() -> AlVal {
          return hasdef;
        }
      );
    }
  }
}

/// Generic-pass inference entry: the non-raising exhaustiveness probe behind the exact `case` join.
[[nodiscard]] AlVal xa_sym_case_exh_gen(auto scrut, auto vt, auto cls, auto hasdef) {
  if ((!al_is_null(hasdef)) || al_is_null(xa_sym_case_scrut_ok_p(scrut))) {
    return hasdef;
  } else {
    const auto ms = xa_sym_members_gen(vt);
    if (al_is_null(ms)) {
      return hasdef;
    } else {
      return xa_sym_case_exh_p(ms, cls);
    }
  }
}

/// Expression-position entry of the generic pass. A `case` in value position is reached through
/// `xa-gtyp-eval`, which must raise the same missing / unreachable / quoted-key diagnostics the statement
/// position raises; only a SPECULATIVE inference round (`isinf`, the return-type fixpoint and the bottom
/// probe, which re-run a body and throw the result away) keeps the non-raising probe, so a round that is
/// discarded can never fail a build.
[[nodiscard]] AlVal xa_sym_case_chk_eval(auto scrut, auto vt, auto cls, auto hasdef, auto isinf) {
  if (al_is_null(isinf)) {
    return xa_sym_case_chk_gen(scrut, vt, cls, hasdef);
  } else {
    return xa_sym_case_exh_gen(scrut, vt, cls, hasdef);
  }
}

/// Mono-pass entry: raises the Wave-T12 `case` diagnostics (the legacy pass runs first, so it owns the
/// message) and reports that a statically total `case` leaves no implicit `nil` fallthrough to check. Declared
/// multi-member unions `(or ...)` keep the unreachable-arm check under a catch-all, while false-branch narrowed
/// `(or-inf ...)` unions and lone singletons get the open scan.
[[nodiscard]] AlVal xa_sym_case_exh_mono(auto scrut, auto cls, auto env, auto state) {
  if (al_is_null(xa_sym_case_scrut_ok_p(scrut))) {
    return nullptr;
  } else {
    const auto vt = xa_typ_infer_val(scrut, env, state);
    const auto ms = xa_sym_members_mono(vt);
    const auto isinf = (al_is_pair(vt) && al_eq(al_head(vt), al_sym("or-inf")));
    if (al_is_null(ms)) {
      return nullptr;
    } else {
      return xa_sym_case_verify(ms, cls, (al_is_pair(al_tail(ms)) && al_is_null(isinf)));
    }
  }
}

/// Coarse mono-pass compatibility between a length-indexed vector descriptor and another type code: a
/// length-indexed vector interoperates with its own unindexed kind (and `vec` with tuples/structs), while
/// precise length agreement is enforced by the generic checker.
[[nodiscard]] AlVal xa_typ_vecn_compat_p(auto t1, auto t2) {
  const auto k1 = xa_typ_vecn_kind(t1);
  const auto k2 = xa_typ_vecn_kind(t2);
  if ((!al_is_null(k1)) && (!al_is_null(k2))) {
    return al_equal(k1, k2);
  } else if (!al_is_null(k1)) {
    return al_or(
      al_equal(t2, k1),
      [&]() -> AlVal {
        return al_and(
          al_equal(k1, "vec"),
          [&]() -> AlVal {
            return al_or(xa_typ_is_tup_p(t2), [&]() -> AlVal { return xa_typ_is_struct_p(t2); });
          }
        );
      }
    );
  } else {
    return al_or(
      al_equal(t1, k2),
      [&]() -> AlVal {
        return al_and(
          al_equal(k2, "vec"),
          [&]() -> AlVal {
            return al_or(xa_typ_is_tup_p(t1), [&]() -> AlVal { return xa_typ_is_struct_p(t1); });
          }
        );
      }
    );
  }
}

/// Tests whether `nil` inhabits some member of a mono union descriptor (`nil`, `bool`, `list`, or a
/// nullable `opt:` member), so `nil` may flow into `(or (list i64) str)` and `(or bool i64)`.
[[nodiscard]] AlVal xa_typ_nil_ok_some_p(auto ms) {
  if (al_is_null(ms)) {
    return nullptr;
  } else if (al_equal(al_head(ms), "nil") ||
    al_equal(al_head(ms), "bool") ||
    al_equal(al_head(ms), "list") ||
    al_truthy(xa_typ_is_opt_p(al_head(ms))) ||
    (al_is_pair(al_head(ms)) && al_eq(al_head(al_head(ms)), al_sym("opt")))) {
    return true;
  } else {
    return xa_typ_nil_ok_some_p(al_tail(ms));
  }
}

/// Tests whether actual type `ta` is mono-compatible with some member of an expected union descriptor,
/// keeping the widening direction (`i64` flows into `(or int str)`, `int` does not flow into `(or i64 str)`).
[[nodiscard]] AlVal xa_typ_compat_into_some_p(auto ms, auto ta) {
  if (al_is_null(ms)) {
    return nullptr;
  } else if (al_truthy(xa_typ_compat_p(ta, al_head(ms)))) {
    return true;
  } else {
    return xa_typ_compat_into_some_p(al_tail(ms), ta);
  }
}

/// Tests whether any member of a union descriptor is mono-compatible with `tk`.
[[nodiscard]] AlVal xa_typ_compat_some_p(auto ms, auto tk) {
  if (al_is_null(ms)) {
    return nullptr;
  } else if (al_truthy(xa_typ_compat_p(al_head(ms), tk))) {
    return true;
  } else {
    return xa_typ_compat_some_p(al_tail(ms), tk);
  }
}

/// Exact-integer and numeric widening lattice shared by unification, container element positions and branch
/// joins: `i64 <: int <: num` and `f64 <: num` hold one way only, while signed 62..64-bit integer literals
/// (`"i64b"`) widen to `i64`, `int`, and `num` without matching non-numeric types or nominal newtypes.
[[nodiscard]] AlVal xa_gtyp_num_widen_ok_p(auto t1, auto t2) {
  if (al_equal(t2, "num")) {
    return xa_str_in(t1, "i64", "i64b", "int", "f64", "num");
  } else if (al_equal(t2, "int")) {
    return xa_str_in(t1, "i64", "i64b", "int");
  } else if (al_equal(t2, "i64")) {
    return al_equal(t1, "i64b");
  } else {
    return nullptr;
  }
}

/// Tests whether a normalized base name is one of the numeric scalars (including signed 64-bit literals `"i64b"`).
[[nodiscard]] AlVal xa_gtyp_num_base_p(auto s) {
  return xa_str_in(s, "i64", "i64b", "int", "f64", "num");
}

/// Least upper bound of two numeric scalar bases, or `nil` when the pair has no exact-integer/num join (keeping
/// the legacy `i64` vs `f64` join, while joining `"i64"` and `"i64b"` to `"i64"`).
[[nodiscard]] AlVal xa_gtyp_num_join_base(auto s1, auto s2) {
  if (al_is_null(al_and(xa_gtyp_num_base_p(s1), [&]() -> AlVal { return xa_gtyp_num_base_p(s2); }))) {
    return nullptr;
  } else if (al_truthy(xa_str_in(s1, "i64", "i64b")) && al_truthy(xa_str_in(s2, "i64", "i64b"))) {
    return "i64";
  } else if (al_is_null(xa_str_in(s1, "int", "num")) && al_is_null(xa_str_in(s2, "int", "num"))) {
    return nullptr;
  } else if (al_truthy(xa_str_in(s1, "i64", "i64b", "int")) &&
    al_truthy(xa_str_in(s2, "i64", "i64b", "int"))) {
    return "int";
  } else {
    return "num";
  }
}

