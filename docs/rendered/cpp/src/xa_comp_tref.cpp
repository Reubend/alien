// [Alien pure view (cpp) | 149 fns, 0 structs | 0 effectful]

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
inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {
  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;
  const auto pos = s.find(pat, static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}

[[nodiscard]] AlVal xa_tref_efflist_p1(auto xs);
[[nodiscard]] AlVal xa_tref_split_args_loop(auto rxs, auto effs);
[[nodiscard]] AlVal xa_tref_str_lt_loop(auto a, auto b, auto i, auto na, auto nb);
[[nodiscard]] AlVal xa_tref_norm_loop(auto stk, auto sigma, auto acc);
[[nodiscard]] AlVal xa_tref_union(auto as, auto bs);
[[nodiscard]] AlVal xa_tref_strs_p(auto xs);
[[nodiscard]] AlVal xa_tref_cov_head_p(auto h);
[[nodiscard]] AlVal xa_tref_occ_fn(auto ty, auto pol, auto rem);
[[nodiscard]] AlVal xa_tref_chk_recs(auto recs, auto eps, auto tdisp);
[[nodiscard]] AlVal xa_tref_subst_elems(auto xs, auto sigma, auto acc);
[[nodiscard]] AlVal xa_tref_drop_pure_clause(auto xs, auto acc);
[[nodiscard]] AlVal xa_tref_subst1(auto x, auto sigma);
[[nodiscard]] AlVal xa_tref_mentions_p(auto x, auto sigma);
[[nodiscard]] AlVal xa_tref_mentions_p1(auto x, auto sigma);
[[nodiscard]] AlVal xa_tref_chk_set_vars(auto xs, auto set, auto ieps, auto tdisp, auto tydisp, auto pimpl);
[[nodiscard]] AlVal xa_tref_wc_sets(auto as, auto ieps, auto c, auto ctxname, auto acc);
[[nodiscard]] AlVal xa_tref_first_undeclared(auto set, auto ieps);
[[nodiscard]] AlVal xa_tref_in_sets_p(auto e, auto sets);
[[nodiscard]] AlVal xa_tref_chk_short_1(auto v, auto ts, auto ctxname, auto ctx);
[[nodiscard]] AlVal xa_tref_unary_traits(auto v, auto wcons, auto acc);
[[nodiscard]] AlVal xa_tref_pimpl_effs(auto tlow, auto tys, auto n, auto ctx, auto d);
[[nodiscard]] AlVal xa_tref_norm_sets(auto sets, auto sigma, auto acc);
[[nodiscard]] AlVal xa_tref_det_sigma(auto eps, auto wcons, auto env, auto ctx, auto d, auto acc);
[[nodiscard]] AlVal xa_tref_det_union(auto e, auto wcons, auto env, auto ctx, auto d, auto acc);
[[nodiscard]] AlVal xa_tref_inst_effs1(auto tlow, auto tys, auto ctx, auto d);
[[nodiscard]] AlVal xa_tref_union_at(auto e, auto sets, auto inst, auto acc);
[[nodiscard]] AlVal xa_tref_subst_tys(auto tys, auto env, auto acc);
[[nodiscard]] AlVal xa_tref_det_only(auto eps, auto econs, auto acc);
[[nodiscard]] AlVal xa_tref_chk_econs(auto econs, auto tyenv, auto det, auto fname, auto ctx);
[[nodiscard]] AlVal xa_tref_chk_positions(auto teps, auto vars, auto inst, auto sets, auto det, auto tdisp, auto tys, auto fname);
[[nodiscard]] AlVal xa_tref_subst_body(auto x, auto sigma);
[[nodiscard]] AlVal xa_tref_subst_params(auto ps, auto sigma, auto acc);
[[nodiscard]] AlVal xa_tref_subst_body_elems(auto xs, auto sigma, auto acc);
[[nodiscard]] AlVal xa_tref_subst_body1(auto x, auto sigma);
[[nodiscard]] AlVal xa_tref_subst_bnds(auto bs, auto sigma, auto acc);
[[nodiscard]] AlVal xa_tref_find_econ(auto tlow, auto keys, auto econs);
[[nodiscard]] AlVal xa_tref_wrap_charge(auto effs, auto form);
[[nodiscard]] AlVal xa_tref_gen_sigma(auto econs, auto benv, auto tps, auto ctx, auto acc);
[[nodiscard]] AlVal xa_tref_pos_map(auto csets, auto sets, auto acc);
[[nodiscard]] AlVal xa_tref_keep_mapped(auto set, auto ceps, auto sigma, auto acc);
[[nodiscard]] AlVal xa_tref_stub_fn(auto tlow, auto m, auto ptys, auto rty, auto effs, auto tps, auto st);
[[nodiscard]] AlVal xa_tref_open_syms(auto stk, auto tps, auto acc);
[[nodiscard]] AlVal xa_tref_sym_names(auto xs, auto acc);
[[nodiscard]] AlVal xa_tref_evar_syms(auto stk, auto acc);
[[nodiscard]] AlVal xa_tref_meta_tyargs(auto tys, auto acc);
[[nodiscard]] AlVal xa_tref_meta_sets(auto as, auto acc);
[[nodiscard]] AlVal xa_tref_pimpl_split_raw(auto xs, auto tps, auto eps);
[[nodiscard]] AlVal xa_tref_meta_eff_p(auto m);
[[nodiscard]] AlVal xa_tref_valid_meth_effs_p(auto ms, auto eps);
[[nodiscard]] AlVal xa_tref_set_ok_p(auto xs, auto eps);
[[nodiscard]] AlVal xa_tref_meta_tyarg_p(auto x, auto ivs);
[[nodiscard]] AlVal xa_tref_meta_wcon_args_p(auto xs, auto eps, auto ivs, auto in_effs);
[[nodiscard]] AlVal xa_tref_meta_named_p(auto e, auto cs);
[[nodiscard]] AlVal xa_tref_meta_arg_names_p(auto e, auto xs);
[[nodiscard]] AlVal xa_tref_meta_wcons_p(auto cs, auto eps, auto ivs);
[[nodiscard]] AlVal xa_tref_any_in_p(auto xs, auto ys);
[[nodiscard]] AlVal xa_tref_unpub_wcon_loop(auto xs, auto tlow, auto tys, auto sets);
[[nodiscard]] AlVal xa_tref_read_type(auto s);
[[nodiscard]] AlVal xa_tref_chk_super_args(auto effs, auto eps, auto disp);
[[nodiscard]] AlVal xa_tref_eff_ok_all_p(auto xs, auto eps);
[[nodiscard]] AlVal xa_tref_inv_mapped(auto eps, auto vars, auto seffs, auto acc);
[[nodiscard]] AlVal xa_tref_seffs_mention_p(auto seffs, auto nm);
[[nodiscard]] AlVal xa_tref_mentions_name_p(auto x, auto nm);
[[nodiscard]] AlVal xa_tref_super_scope(auto tlow, auto keys, auto econs, auto all, auto ctx);
[[nodiscard]] AlVal xa_tref_effarg_sets_s(auto es, auto sigma, auto acc);

/// Tests whether a lowercase effect token is the explicit empty effect set, which the effect normal form drops.
[[nodiscard]] AlVal xa_tref_pure_tok_p(auto e) {
  return al_equal(e, "!pure");
}

/// Lowercase name (without `!`) of a symbol that is a valid effect variable, the def-header classifier's rule:
/// not `!pure`, `!unique`, a capability or an FBIP base; nil for anything else.
[[nodiscard]] AlVal xa_tref_evar_name(auto x) {
  if (al_is_sym(x) && (!al_is_null(x))) {
    const auto raw = al_str(x);
    if ((al_len(raw) < int64_t{2}) ||
      al_is_null(al_equal(al_at_c<0>(raw), int64_t{33})) ||
      (al_string_find(raw, "/", int64_t{0}) >= int64_t{0})) {
      return nullptr;
    } else {
      const auto low = al_string_downcase(al_sub(raw, int64_t{1}, al_len(raw)));
      if (al_equal(low, "pure") ||
        al_equal(low, "unique") ||
        al_truthy(xa_cap_name_valid_p(low)) ||
        al_truthy(xa_type_fbip_base_p(low))) {
        return nullptr;
      } else {
        return low;
      }
    }
  } else {
    return nullptr;
  }
}

/// Tests whether a datum is an effect token symbol: a capability, `!pure` or an effect variable (never an FBIP base).
[[nodiscard]] AlVal xa_tref_efftok_p(auto x) {
  return (al_is_sym(x) &&
    (!al_is_null(x)) &&
    (!al_is_null(xa_eff_token_name(x))) &&
    al_is_null(al_equal(al_string_downcase(al_str(x)), "!unique")));
}

/// Tests whether every element of a proper list is an effect token or a nested effect list.
[[nodiscard]] AlVal xa_tref_efflist_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_null(al_is_pair(xs))) {
    return nullptr;
  } else if (al_truthy(xa_tref_efftok_p(al_head(xs)))) {
    return xa_tref_efflist_p(al_tail(xs));
  } else if (al_is_pair(al_head(xs)) && al_truthy(xa_tref_efflist_p1(al_head(xs)))) {
    return xa_tref_efflist_p(al_tail(xs));
  } else {
    return nullptr;
  }
}

/// Indirection keeping `xa-tref-efflist-p` free of non-tail direct self-recursion.
[[nodiscard]] AlVal xa_tref_efflist_p1(auto xs) {
  return xa_tref_efflist_p(xs);
}

/// Tests whether a datum is an effect argument of an impl head or a constraint: an effect token, or a non-empty
/// list of them (`(!io !fs)`). A type target never qualifies (uniqueness-annotated types are not effect tokens).
[[nodiscard]] AlVal xa_tref_effarg_p(auto x) {
  if (al_is_sym(x)) {
    return xa_tref_efftok_p(x);
  } else if (al_is_pair(x)) {
    return al_and(xa_asm_proper_list_p(x), [&]() -> AlVal { return xa_tref_efflist_p(x); });
  } else {
    return nullptr;
  }
}

/// Splits trailing effect arguments off an application's argument list, returning `(types . effect-args)`.
[[nodiscard]] AlVal xa_tref_split_args(auto xs) {
  return xa_tref_split_args_loop(al_reverse(xs), nullptr);
}

/// Walk of `xa-tref-split-args` over the reversed list, collecting effect arguments from the end.
[[nodiscard]] AlVal xa_tref_split_args_loop(auto rxs, auto effs) {
  if (al_is_pair(rxs) && al_truthy(xa_tref_effarg_p(al_head(rxs)))) {
    return xa_tref_split_args_loop(al_tail(rxs), al_cons(al_head(rxs), effs));
  } else {
    return al_cons(al_reverse(rxs), effs);
  }
}

/// Tests whether string `a` sorts strictly before string `b` by byte value.
[[nodiscard]] AlVal xa_tref_str_lt(auto a, auto b) {
  return xa_tref_str_lt_loop(a, b, int64_t{0}, al_len(a), al_len(b));
}

/// Byte walk of `xa-tref-str-lt`.
[[nodiscard]] AlVal xa_tref_str_lt_loop(auto a, auto b, auto i, auto na, auto nb) {
  if (i >= nb) {
    return nullptr;
  } else if (i >= na) {
    return true;
  } else if (al_at(a, i) < al_at(b, i)) {
    return true;
  } else if (al_at(a, i) > al_at(b, i)) {
    return nullptr;
  } else {
    return xa_tref_str_lt_loop(a, b, (i + int64_t{1}), na, nb);
  }
}

/// Inserts one string into a sorted, duplicate-free list.
[[nodiscard]] AlVal xa_tref_ins(auto s, auto xs, auto acc) {
  if (al_is_null(xs)) {
    return xa_obj_wasm_bs(acc, al_list(s));
  } else if (al_equal(s, al_head(xs))) {
    return xa_obj_wasm_bs(acc, xs);
  } else if (al_truthy(xa_tref_str_lt(s, al_head(xs)))) {
    return xa_obj_wasm_bs(acc, al_cons(s, xs));
  } else {
    return xa_tref_ins(s, al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Normal form of a raw effect clause under the substitution `sigma` (an AVL from `"!e"` to a normal-form set):
/// symbols, strings and nested lists are flattened, each variable in `sigma` replaced by its (already normal) set,
/// which is never substituted again, `!pure` dropped, duplicates removed and the result sorted. A variable `sigma`
/// does not bind stays as its own `"!e"` atom.
[[nodiscard]] AlVal xa_tref_norm(auto raw, auto sigma) {
  return xa_tref_norm_loop(al_list(raw), sigma, nullptr);
}

/// Explicit-stack walk of `xa-tref-norm`.
[[nodiscard]] AlVal xa_tref_norm_loop(auto stk, auto sigma, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_null(x)) {
      return xa_tref_norm_loop(rem, sigma, acc);
    } else if (al_is_pair(x)) {
      return xa_tref_norm_loop(al_cons(al_head(x), al_cons(al_tail(x), rem)), sigma, acc);
    } else if (al_is_sym(x) || al_is_str(x)) {
      const auto s = al_string_downcase(al_str(x));
      const auto h = al_if(al_is_null(sigma), [&]() { return nullptr; }, [&]() { return xa_avl_get(s, sigma); });
      if (al_truthy(xa_tref_pure_tok_p(s))) {
        return xa_tref_norm_loop(rem, sigma, acc);
      } else if (!al_is_null(h)) {
        return xa_tref_norm_loop(rem, sigma, xa_tref_union(al_tail(h), acc));
      } else {
        return xa_tref_norm_loop(rem, sigma, xa_tref_ins(s, acc, nullptr));
      }
    } else {
      return xa_tref_norm_loop(rem, sigma, acc);
    }
  }
}

/// Union of two normal-form sets.
[[nodiscard]] AlVal xa_tref_union(auto as, auto bs) {
  if (al_is_null(as)) {
    return bs;
  } else {
    return xa_tref_union(al_tail(as), xa_tref_ins(al_head(as), bs, nullptr));
  }
}

/// Tests whether two normal-form sets are equal.
[[nodiscard]] AlVal xa_tref_set_eq_p(auto as, auto bs) {
  return al_equal(al_format_sexp(as), al_format_sexp(bs));
}

/// Display text of a normal-form set for diagnostics: `!pure`, `!fs` or `(!fs !io)`.
[[nodiscard]] AlVal xa_tref_show(auto set) {
  if (al_is_null(set)) {
    return "!pure";
  } else if (al_is_null(al_tail(set))) {
    return al_head(set);
  } else {
    return al_cat("(", al_cat(xa_trmp_join(set, " ", ""), ")"));
  }
}

/// Tests whether a normal-form set satisfies a required set under a variance: subset (covariant), superset
/// (contravariant) or equality (invariant).
[[nodiscard]] AlVal xa_tref_var_ok_p(auto var, auto eff, auto req) {
  if (al_equal(var, "co")) {
    return xa_tr_eff_subset_p(eff, req);
  } else if (al_equal(var, "contra")) {
    return xa_tr_eff_subset_p(req, eff);
  } else {
    return xa_tref_set_eq_p(eff, req);
  }
}

/// Diagnostic word of a variance string.
[[nodiscard]] AlVal xa_tref_var_word(auto var) {
  if (al_equal(var, "co")) {
    return "covariant";
  } else if (al_equal(var, "contra")) {
    return "contravariant";
  } else {
    return "invariant";
  }
}

/// Effect parameters of a trait header `(T a ... !e ...)` as lowercase `"!e"` strings, validated: an effect
/// parameter carries no constraints, is a valid effect variable name and is declared once.
[[nodiscard]] AlVal xa_tref_hdr_eps(auto xs, auto disp, auto seen, auto acc) {
  if (al_is_null(al_is_pair(xs))) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(xs)) && al_truthy(xa_sym_bang_p(al_head(al_head(xs))))) {
    throw std::runtime_error(al_str(al_cat("Trait error: effect parameter ", al_cat(al_str(al_head(al_head(xs))), al_cat(" of trait ", al_cat(disp, " cannot carry trait constraints"))))));
  } else if (al_is_null(xa_sym_bang_p(al_head(xs)))) {
    return xa_tref_hdr_eps(al_tail(xs), disp, seen, acc);
  } else {
    const auto nm = xa_tref_evar_name(al_head(xs));
    const auto s = al_string_downcase(al_str(al_head(xs)));
    if (al_is_null(nm)) {
      throw std::runtime_error(al_str(al_cat("Trait error: invalid effect parameter ", al_cat(al_str(al_head(xs)), al_cat(" in the header of trait ", disp)))));
    } else if (al_truthy(xa_sb_has_p(s, seen))) {
      throw std::runtime_error(al_str(al_cat("Trait error: trait ", al_cat(disp, al_cat(" declares effect parameter ", al_cat(al_str(al_head(xs)), " twice"))))));
    } else {
      return xa_tref_hdr_eps(al_tail(xs), disp, xa_avl_put(s, true, seen), al_cons(s, acc));
    }
  }
}

/// The header of a trait with its effect parameters removed (the type parameter part `xa-trmp-chk-tparams` reads).
[[nodiscard]] AlVal xa_tref_hdr_types(auto xs, auto acc) {
  if (al_is_null(al_is_pair(xs))) {
    return al_reverse(acc);
  } else if (al_truthy(xa_sym_bang_p(al_head(xs)))) {
    return xa_tref_hdr_types(al_tail(xs), acc);
  } else if (al_is_pair(al_head(xs)) && al_truthy(xa_sym_bang_p(al_head(al_head(xs))))) {
    return xa_tref_hdr_types(al_tail(xs), acc);
  } else {
    return xa_tref_hdr_types(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Effect parameters `("!e" ...)` of a trait header read from the form alone (declaration-only: Pass A validates
/// them with `xa-tref-hdr-eps`), so a unit's interface instantiates them without the trait record.
[[nodiscard]] AlVal xa_tref_hdr_evars(auto xs, auto acc) {
  if (al_is_null(al_is_pair(xs))) {
    return al_reverse(acc);
  } else if (al_truthy(xa_tref_evar_name(al_head(xs)))) {
    return xa_tref_hdr_evars(al_tail(xs), al_cons(al_string_downcase(al_str(al_head(xs))), acc));
  } else {
    return xa_tref_hdr_evars(al_tail(xs), acc);
  }
}

/// Tests whether a normalized effect name is acceptable in a method clause: a capability, `!pure` or a declared
/// effect parameter of the trait.
[[nodiscard]] AlVal xa_tref_eff_ok_p(auto e, auto eps) {
  return al_or(
    xa_tref_pure_tok_p(e),
    [&]() -> AlVal {
      return al_or(
        xa_str_in_list_p(e, eps),
        [&]() -> AlVal {
          return al_and(
            (al_len(e) > int64_t{1}),
            [&]() -> AlVal {
              return al_and(
                al_equal(al_at_c<0>(e), int64_t{33}),
                [&]() -> AlVal {
                  return xa_cap_name_valid_p(al_sub(e, int64_t{1}, al_len(e)));
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Rule 2: every entry of a method effect clause is a capability, `!pure` or a declared effect parameter.
[[nodiscard]] AlVal xa_tref_chk_clause(auto effs, auto eps, auto mdisp, auto tdisp) {
  if (al_is_null(al_is_pair(effs))) {
    return true;
  } else if (al_truthy(xa_tref_eff_ok_p(al_head(effs), eps))) {
    return xa_tref_chk_clause(al_tail(effs), eps, mdisp, tdisp);
  } else {
    throw std::runtime_error(al_str(al_cat("Trait error: undeclared effect variable ", al_cat(al_head(effs), al_cat(" in method ", al_cat(mdisp, al_cat(" of trait ", tdisp)))))));
  }
}

/// Rule 3 companion: every effect variable written inside a method signature type (a `fn` effect slot) is a
/// declared effect parameter of the trait.
[[nodiscard]] AlVal xa_tref_chk_sig_vars(auto stk, auto eps, auto mdisp, auto tdisp) {
  if (al_is_null(stk)) {
    return true;
  } else if (al_is_pair(al_head(stk))) {
    return xa_tref_chk_sig_vars(
      al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))),
      eps,
      mdisp,
      tdisp
    );
  } else if (al_truthy(xa_tref_evar_name(al_head(stk))) &&
    al_is_null(xa_str_in_list_p(al_string_downcase(al_str(al_head(stk))), eps))) {
    throw std::runtime_error(al_str(al_cat("Trait error: undeclared effect variable ", al_cat(al_string_downcase(al_str(al_head(stk))), al_cat(" in method ", al_cat(mdisp, al_cat(" of trait ", tdisp)))))));
  } else {
    return xa_tref_chk_sig_vars(al_tail(stk), eps, mdisp, tdisp);
  }
}

/// Polarity walk of rule 5 over `((type . polarity) ...)`: an effect parameter in a `fn` effect slot or a method
/// clause is recorded at the current polarity, a `fn` parameter flips it. Returns the AVL `"!e|+"` / `"!e|-"`.
[[nodiscard]] AlVal xa_tref_occ_loop(auto stk, auto eps, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto ty = al_head(al_head(stk));
    const auto pol = al_tail(al_head(stk));
    const auto rem = al_tail(stk);
    if (al_is_null(ty)) {
      return xa_tref_occ_loop(rem, eps, acc);
    } else if (al_is_sym(ty) || al_is_str(ty)) {
      const auto s = al_string_downcase(al_str(ty));
      return xa_tref_occ_loop(
        rem,
        eps,
        al_if(al_truthy(xa_str_in_list_p(s, eps)), [&]() { return xa_avl_put(al_cat(s, (al_truthy(pol) ? "|+" : "|-")), true, acc); }, [&]() { return acc; })
      );
    } else if (al_is_pair(ty) &&
      al_is_sym(al_head(ty)) &&
      al_equal(al_string_downcase(al_str(al_head(ty))), "fn") &&
      al_is_pair(al_tail(ty))) {
      return xa_tref_occ_loop(xa_tref_occ_fn(ty, pol, rem), eps, acc);
    } else if (al_is_pair(ty) &&
      (al_truthy(xa_tref_cov_head_p(al_head(ty))) ||
        al_truthy(xa_tref_strs_p(ty)) ||
        al_truthy(xa_tref_efflist_p(ty)))) {
      return xa_tref_occ_loop(xa_ffi_push_env_exprs(ty, pol, rem), eps, acc);
    } else if (al_is_pair(ty)) {
      return xa_tref_occ_loop(
        xa_ffi_push_env_exprs(
          al_tail(ty),
          pol,
          xa_ffi_push_env_exprs(al_tail(ty), (!al_truthy(pol)), rem)
        ),
        eps,
        acc
      );
    } else {
      return xa_tref_occ_loop(rem, eps, acc);
    }
  }
}

/// Tests whether a list holds only strings (a parsed method effect clause).
[[nodiscard]] AlVal xa_tref_strs_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs) && al_is_str(al_head(xs))) {
    return xa_tref_strs_p(al_tail(xs));
  } else {
    return nullptr;
  }
}

/// Tests whether a type constructor head is a builtin container whose element types are read only (covariant
/// positions). Every other applied type, a user struct or data type or a dyn nominal whose own effect parameters
/// may be contravariant, counts its arguments at both polarities, so an effect parameter there is invariant.
[[nodiscard]] AlVal xa_tref_cov_head_p(auto h) {
  return al_and(
    al_is_sym(h),
    [&]() -> AlVal {
      return al_and(
        (!al_is_null(h)),
        [&]() -> AlVal {
          return xa_str_in(
            al_string_downcase(al_str(h)),
            "list",
            "vec",
            "pvec",
            "?",
            "or",
            "tuple",
            "values",
            "map",
            "record",
            "future"
          );
        }
      );
    }
  );
}

/// Pushes the parts of a `(fn (A ...) R [E])` type: arguments at the flipped polarity, result and effect slot at
/// the current one.
[[nodiscard]] AlVal xa_tref_occ_fn(auto ty, auto pol, auto rem) {
  const auto args = al_nth(int64_t{1}, ty);
  const auto tail = al_tail(al_tail(ty));
  return xa_ffi_push_env_exprs(
    al_if(al_truthy(xa_asm_proper_list_p(args)), [&]() { return args; }, [&]() { return al_list(args); }),
    (!al_truthy(pol)),
    xa_ffi_push_env_exprs(tail, pol, rem)
  );
}

/// Seeds the polarity walk with each method: its clause and result positive, its parameters negative.
[[nodiscard]] AlVal xa_tref_occ_seed(auto recs, auto acc) {
  if (al_is_null(recs)) {
    return acc;
  } else {
    const auto r = al_head(recs);
    return xa_tref_occ_seed(
      al_tail(recs),
      al_cons(al_cons(al_nth(int64_t{4}, r), true), al_cons(al_cons(al_nth(int64_t{3}, r), true), xa_ffi_push_env_exprs(xa_trmp_pair_tys(al_nth(int64_t{2}, r), nullptr), nullptr, acc)))
    );
  }
}

/// Variance strings of each effect parameter from the polarity table, failing on a parameter no method uses.
[[nodiscard]] AlVal xa_tref_variances(auto eps, auto occ, auto tdisp, auto acc) {
  if (al_is_null(eps)) {
    return al_reverse(acc);
  } else {
    const auto e = al_head(eps);
    const auto p = xa_sb_has_p(al_cat(e, "|+"), occ);
    const auto n = xa_sb_has_p(al_cat(e, "|-"), occ);
    if (al_is_null(p) && al_is_null(n)) {
      throw std::runtime_error(al_str(al_cat("Trait error: effect parameter ", al_cat(e, al_cat(" of trait ", al_cat(tdisp, " is not used by any method"))))));
    } else {
      return xa_tref_variances(
        al_tail(eps),
        occ,
        tdisp,
        al_cons([&]() -> AlVal {
          if (al_truthy(p) && al_truthy(n)) {
            return "inv";
          } else if (al_truthy(p)) {
            return "co";
          } else {
            return "contra";
          }
        }(), acc)
      );
    }
  }
}

/// Rules 2 to 5 over the parsed method records of one trait: validates every clause and signature effect variable
/// and returns the record slot `(eps variances)`, or nil for a trait without effect parameters.
[[nodiscard]] AlVal xa_tref_chk_trait(auto recs, auto eps, auto tdisp) {
  [[maybe_unused]] const auto _c = xa_tref_chk_recs(recs, eps, tdisp);
  if (al_is_null(eps)) {
    return nullptr;
  } else {
    return al_list(
      eps,
      xa_tref_variances(
        eps,
        xa_tref_occ_loop(xa_tref_occ_seed(recs, nullptr), eps, nullptr),
        tdisp,
        nullptr
      )
    );
  }
}

/// Clause and signature checks of every method record.
[[nodiscard]] AlVal xa_tref_chk_recs(auto recs, auto eps, auto tdisp) {
  if (al_is_null(recs)) {
    return true;
  } else {
    const auto r = al_head(recs);
    [[maybe_unused]] const auto _c = xa_tref_chk_clause(al_nth(int64_t{4}, r), eps, al_nth(int64_t{1}, r), tdisp);
    [[maybe_unused]] const auto _s = xa_tref_chk_sig_vars(
      al_list(xa_trmp_pair_tys(al_nth(int64_t{2}, r), nullptr), al_nth(int64_t{3}, r)),
      eps,
      al_nth(int64_t{1}, r),
      tdisp
    );
    return xa_tref_chk_recs(al_tail(recs), eps, tdisp);
  }
}

/// Effect slot `(eps variances)` of a trait record, or nil.
[[nodiscard]] AlVal xa_tref_trec_eff(auto trec) {
  return xa_nth_safe(int64_t{8}, trec);
}

/// Effect parameters `("!e" ...)` of a trait record.
[[nodiscard]] AlVal xa_tref_trec_eps(auto trec) {
  const auto s = xa_tref_trec_eff(trec);
  if (al_is_pair(s)) {
    return al_head(s);
  } else {
    return nullptr;
  }
}

/// Variances of a trait record's effect parameters, in header order.
[[nodiscard]] AlVal xa_tref_trec_vars(auto trec) {
  const auto s = xa_tref_trec_eff(trec);
  if (al_is_pair(s)) {
    return al_nth(int64_t{1}, s);
  } else {
    return nullptr;
  }
}

/// A Wave-T15 trait record extended with its effect slot (slot 7 keeps the seeded defaulted list or nil).
[[nodiscard]] AlVal xa_tref_trec_with_eff(auto rec, auto eff) {
  if (al_is_null(eff)) {
    return rec;
  } else {
    return xa_append_fast(
      rec,
      al_if(al_equal(xa_list_len(rec), int64_t{7}), [&]() { return al_list(nullptr, eff); }, [&]() { return al_list(eff); })
    );
  }
}

/// Substitutes the effect variables of `sigma` (an AVL `"!e"` -> normal-form set) inside a type or body: a bare
/// variable becomes its rendered set, an effect list mentioning one is re-normalized; quoted data is left alone.
[[nodiscard]] AlVal xa_tref_subst(auto x, auto sigma) {
  if (al_is_null(sigma)) {
    return x;
  } else if (al_is_null(x)) {
    return x;
  } else if (al_is_sym(x)) {
    const auto h = xa_avl_get(al_string_downcase(al_str(x)), sigma);
    if (al_truthy(h) && al_truthy(xa_sym_bang_p(x))) {
      return xa_tr_stub_caps(al_tail(h));
    } else {
      return x;
    }
  } else if (al_is_pair(x)) {
    if (al_is_sym(al_head(x)) &&
      (!al_is_null(al_head(x))) &&
      al_equal(al_string_downcase(al_str(al_head(x))), "quote")) {
      return x;
    } else if (al_truthy(xa_asm_proper_list_p(x)) &&
      al_truthy(xa_tref_efflist_p(x)) &&
      al_truthy(xa_tref_mentions_p(x, sigma))) {
      return xa_tr_stub_caps(xa_tref_norm(x, sigma));
    } else if (al_is_sym(al_head(x)) &&
      (!al_is_null(al_head(x))) &&
      al_equal(al_string_downcase(al_str(al_head(x))), "lambda")) {
      return xa_tref_drop_pure_clause(xa_tref_subst_elems(x, sigma, nullptr), nullptr);
    } else {
      return xa_tref_subst_elems(x, sigma, nullptr);
    }
  } else {
    return x;
  }
}

/// Substitutes inside each element of a list (an improper tail is kept as written), so only a whole list in an
/// element position is ever read as an effect list, never the tail of an enclosing one.
[[nodiscard]] AlVal xa_tref_subst_elems(auto xs, auto sigma, auto acc) {
  if (al_is_pair(xs)) {
    return xa_tref_subst_elems(
      al_tail(xs),
      sigma,
      al_cons(xa_tref_subst1(al_head(xs), sigma), acc)
    );
  } else {
    return xa_obj_wasm_bs(acc, xs);
  }
}

/// Tests whether a datum is the `!pure` symbol, which a definition or lambda clause may not spell out.
[[nodiscard]] AlVal xa_tref_pure_sym_p(auto x) {
  return (al_is_sym(x) && (!al_is_null(x)) && al_equal(al_string_downcase(al_str(x)), "!pure"));
}

/// Removes a `!pure` clause written right after `-> R` in a lambda form (left there by substituting a pure set).
[[nodiscard]] AlVal xa_tref_drop_pure_clause(auto xs, auto acc) {
  if (al_is_null(al_is_pair(xs))) {
    return xa_obj_wasm_bs(acc, xs);
  } else if (al_is_sym(al_head(xs)) &&
    al_equal(al_str(al_head(xs)), "->") &&
    al_is_pair(al_tail(xs)) &&
    al_is_pair(al_tail(al_tail(xs))) &&
    al_truthy(xa_tref_pure_sym_p(al_nth(int64_t{2}, xs)))) {
    return xa_obj_wasm_bs(
      acc,
      al_cons(al_head(xs), al_cons(al_nth(int64_t{1}, xs), al_tail(al_tail(al_tail(xs)))))
    );
  } else {
    return xa_tref_drop_pure_clause(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Indirection keeping `xa-tref-subst` free of non-tail direct self-recursion.
[[nodiscard]] AlVal xa_tref_subst1(auto x, auto sigma) {
  return xa_tref_subst(x, sigma);
}

/// Tests whether a flat or nested effect list names a variable bound by `sigma`.
[[nodiscard]] AlVal xa_tref_mentions_p(auto x, auto sigma) {
  if (al_is_null(x)) {
    return nullptr;
  } else if (al_is_pair(x)) {
    return al_or(
      xa_tref_mentions_p1(al_head(x), sigma),
      [&]() -> AlVal {
        return xa_tref_mentions_p1(al_tail(x), sigma);
      }
    );
  } else if (al_is_sym(x)) {
    return (!(al_is_null(xa_avl_get(al_string_downcase(al_str(x)), sigma))));
  } else {
    return nullptr;
  }
}

/// Indirection keeping `xa-tref-mentions-p` free of non-tail direct self-recursion.
[[nodiscard]] AlVal xa_tref_mentions_p1(auto x, auto sigma) {
  return xa_tref_mentions_p(x, sigma);
}

/// Substitutes `sigma` in the declared types of a parsed parameter list `((name . type) ...)`.
[[nodiscard]] AlVal xa_tref_subst_ps(auto ps, auto sigma, auto acc) {
  if (al_is_null(al_is_pair(ps))) {
    return al_reverse(acc);
  } else {
    return xa_tref_subst_ps(
      al_tail(ps),
      sigma,
      al_cons(al_cons(al_head(al_head(ps)), xa_tref_subst(al_tail(al_head(ps)), sigma)), acc)
    );
  }
}

/// Replaces element `i` of a list.
[[nodiscard]] AlVal xa_tref_put_nth(auto xs, auto i, auto v, auto acc) {
  if (al_is_null(al_is_pair(xs))) {
    return al_reverse(acc);
  } else if (al_equal(i, int64_t{0})) {
    return xa_obj_wasm_bs(acc, al_cons(v, al_tail(xs)));
  } else {
    return xa_tref_put_nth(al_tail(xs), (i - int64_t{1}), v, al_cons(al_head(xs), acc));
  }
}

/// Trait method records instantiated at one impl's effect substitution (rules 8 and 15): parameter and result
/// types, the effect clause (in normal form) and a default body all see `sigma`.
[[nodiscard]] AlVal xa_tref_sigma_recs(auto recs, auto sigma, auto acc) {
  if (al_is_null(recs)) {
    return al_reverse(acc);
  } else {
    const auto r = al_head(recs);
    const auto r2 = xa_tref_put_nth(
      r,
      int64_t{2},
      xa_tref_subst_ps(al_nth(int64_t{2}, r), sigma, nullptr),
      nullptr
    );
    const auto r3 = xa_tref_put_nth(r2, int64_t{3}, xa_tref_subst(al_nth(int64_t{3}, r), sigma), nullptr);
    const auto r4 = xa_tref_put_nth(r3, int64_t{4}, xa_tref_norm(al_nth(int64_t{4}, r), sigma), nullptr);
    const auto r7 = al_if(al_is_null(xa_nth_safe(int64_t{7}, r)), [&]() { return r4; }, [&]() { return xa_tref_put_nth(r4, int64_t{7}, xa_tref_subst(al_nth(int64_t{7}, r), sigma), nullptr); });
    return xa_tref_sigma_recs(al_tail(recs), sigma, al_cons(r7, acc));
  }
}

/// A `def` tail `(params [-> R] [clause] body ...)` instantiated at `sigma` as `xa-tref-sigma-recs` instantiates a
/// method record: parameter and result types substituted, the clause in normal form (a pure one dropped, as a `def`
/// may not spell `!pure`) and the body kept as written. A nil `sigma` keeps the tail unchanged.
[[nodiscard]] AlVal xa_tref_sig_tail(auto tl, auto sigma) {
  if (al_is_null(sigma) || al_is_null(al_is_pair(tl))) {
    return tl;
  } else {
    const auto sig = xa_split_defun_sig(al_tail(tl));
    const auto set = al_if(al_truthy(al_nth(int64_t{2}, sig)), [&]() { return xa_tref_norm(al_nth(int64_t{3}, sig), sigma); }, [&]() { return nullptr; });
    const auto rest = al_if(al_is_null(set), [&]() { return al_nth(int64_t{4}, sig); }, [&]() { return al_cons(xa_tr_stub_caps(set), al_nth(int64_t{4}, sig)); });
    return al_cons(xa_tref_subst(al_head(tl), sigma), al_if(al_truthy(al_head(sig)), [&]() { return al_cons(al_sym("->"), al_cons(xa_tref_subst(al_nth(int64_t{1}, sig), sigma), rest)); }, [&]() { return rest; }));
  }
}

/// Builds the substitution AVL from parallel lists of effect parameter names and normal-form sets.
[[nodiscard]] AlVal xa_tref_mk_sigma(auto eps, auto sets, auto acc) {
  if (al_is_null(eps)) {
    return acc;
  } else {
    return xa_tref_mk_sigma(
      al_tail(eps),
      al_if(al_is_pair(sets), [&]() { return al_tail(sets); }, [&]() { return nullptr; }),
      xa_avl_put(
        al_head(eps),
        al_if(al_is_pair(sets), [&]() { return al_head(sets); }, [&]() { return nullptr; }),
        acc
      )
    );
  }
}

/// The trait application of an impl form exactly as written (effect arguments included).
[[nodiscard]] AlVal xa_tref_impl_raw_hdr(auto f) {
  if (al_truthy(xa_trmp_pimpl_form_p(f))) {
    return al_nth(int64_t{2}, f);
  } else if (al_is_pair(al_tail(f))) {
    return al_nth(int64_t{1}, f);
  } else {
    return nullptr;
  }
}

/// Strips trailing effect arguments from a trait application `(Trait T ... E ...)`.
[[nodiscard]] AlVal xa_tref_strip_app(auto h) {
  if (al_is_pair(h) && al_is_pair(al_tail(h))) {
    return al_cons(al_head(h), al_head(xa_tref_split_args(al_tail(h))));
  } else {
    return h;
  }
}

/// Trailing effect arguments of an impl form's trait application.
[[nodiscard]] AlVal xa_tref_impl_effargs(auto f) {
  const auto h = xa_tref_impl_raw_hdr(f);
  if (al_is_pair(h) && al_is_pair(al_tail(h))) {
    return al_tail(xa_tref_split_args(al_tail(h)));
  } else {
    return nullptr;
  }
}

/// Tests whether a datum is the `:where` keyword.
[[nodiscard]] AlVal xa_tref_where_kw_p(auto x) {
  return (al_is_sym(x) && (!al_is_null(x)) && al_equal(al_string_downcase(al_str(x)), ":where"));
}

/// Splits a parameterized impl's parameter list into `(type-params effect-params where-constraints)`, the effect
/// parameters as validated lowercase `"!e"` strings.
[[nodiscard]] AlVal xa_tref_pimpl_split(auto xs, auto tdisp, auto tps, auto eps, auto seen) {
  if (al_is_null(al_is_pair(xs))) {
    return al_list(al_reverse(tps), al_reverse(eps), nullptr);
  } else if (al_truthy(xa_tref_where_kw_p(al_head(xs)))) {
    return al_list(al_reverse(tps), al_reverse(eps), al_tail(xs));
  } else if (al_truthy(xa_sym_bang_p(al_head(xs)))) {
    const auto nm = xa_tref_evar_name(al_head(xs));
    const auto s = al_string_downcase(al_str(al_head(xs)));
    if (al_is_null(nm) || al_truthy(xa_sb_has_p(s, seen))) {
      throw std::runtime_error(al_str(al_cat("Impl error: invalid effect parameter ", al_cat(al_str(al_head(xs)), al_cat(" of impl of trait ", tdisp)))));
    } else {
      return xa_tref_pimpl_split(al_tail(xs), tdisp, tps, al_cons(s, eps), xa_avl_put(s, true, seen));
    }
  } else {
    return xa_tref_pimpl_split(al_tail(xs), tdisp, al_cons(al_head(xs), tps), eps, seen);
  }
}

/// Normal form of one effect argument, every variable it names checked against the declared effect parameters
/// `ieps` (a concrete impl declares none, so any variable fails with the rule 7 message).
[[nodiscard]] AlVal xa_tref_effarg_set(auto a, auto ieps, auto tdisp, auto tydisp, auto pimpl) {
  const auto set = xa_tref_norm(a, nullptr);
  return xa_tref_chk_set_vars(set, set, ieps, tdisp, tydisp, pimpl);
}

/// Variable check of `xa-tref-effarg-set`, returning the set.
[[nodiscard]] AlVal xa_tref_chk_set_vars(auto xs, auto set, auto ieps, auto tdisp, auto tydisp, auto pimpl) {
  if (al_is_null(xs)) {
    return set;
  } else if (al_truthy(xa_tref_eff_ok_p(al_head(xs), nullptr)) ||
    al_truthy(xa_str_in_list_p(al_head(xs), ieps))) {
    return xa_tref_chk_set_vars(al_tail(xs), set, ieps, tdisp, tydisp, pimpl);
  } else if (al_is_null(pimpl)) {
    throw std::runtime_error(al_str(al_cat("Impl error: concrete impl of trait ", al_cat(tdisp, al_cat(" for ", al_cat(tydisp, al_cat(" cannot use effect variable ", al_head(xs))))))));
  } else {
    throw std::runtime_error(al_str(al_cat("Impl error: impl of trait ", al_cat(tdisp, al_cat(" for ", al_cat(tydisp, al_cat(" uses undeclared effect variable ", al_head(xs))))))));
  }
}

/// Normal-form sets of a list of effect arguments.
[[nodiscard]] AlVal xa_tref_effarg_sets(auto as, auto ieps, auto tdisp, auto tydisp, auto pimpl, auto acc) {
  if (al_is_null(al_is_pair(as))) {
    return al_reverse(acc);
  } else {
    return xa_tref_effarg_sets(
      al_tail(as),
      ieps,
      tdisp,
      tydisp,
      pimpl,
      al_cons(xa_tref_effarg_set(al_head(as), ieps, tdisp, tydisp, pimpl), acc)
    );
  }
}

/// Pads a list of sets with pure sets up to length n.
[[nodiscard]] AlVal xa_tref_pad(auto sets, auto n, auto acc) {
  if (n <= int64_t{0}) {
    return al_reverse(acc);
  } else if (al_is_pair(sets)) {
    return xa_tref_pad(al_tail(sets), (n - int64_t{1}), al_cons(al_head(sets), acc));
  } else {
    return xa_tref_pad(nullptr, (n - int64_t{1}), al_cons(nullptr, acc));
  }
}

/// Parses the `:where` effect constraints of a parameterized impl or a generic header into
/// `((trait-low (type ...) (set ...)) ...)`; equality constraints are skipped and every variable a set names
/// must be one of `ieps`.
[[nodiscard]] AlVal xa_tref_wcons(auto cs, auto ieps, auto ctxname, auto ctx, auto acc) {
  if (al_is_null(al_is_pair(cs))) {
    return al_reverse(acc);
  } else if (al_is_null(al_is_pair(al_head(cs))) ||
    al_truthy(xa_trmp_eq_con_p(al_head(cs))) ||
    al_is_null(al_is_sym(al_head(al_head(cs))))) {
    return xa_tref_wcons(al_tail(cs), ieps, ctxname, ctx, acc);
  } else {
    const auto c = al_head(cs);
    const auto tlow = al_string_downcase(al_str(al_head(c)));
    const auto sp = xa_tref_split_args(al_tail(c));
    const auto trec = xa_trmp_trec(tlow, ctx);
    const auto n = xa_list_len(xa_tref_trec_eps(trec));
    [[maybe_unused]] const auto _n = [&]() -> AlVal {
      if (xa_list_len(al_tail(sp)) > n) {
        throw std::runtime_error(al_str(al_cat("Type error: constraint ", al_cat(al_format_sexp(c), al_cat(" in ", al_cat(ctxname, al_cat(" gives more effect arguments than trait ", al_cat(al_str(al_head(c)), " declares"))))))));
      } else {
        return true;
      }
    }();
    const auto sets = xa_tref_pad(xa_tref_wc_sets(al_tail(sp), ieps, c, ctxname, nullptr), n, nullptr);
    return xa_tref_wcons(
      al_tail(cs),
      ieps,
      ctxname,
      ctx,
      al_cons(al_list(tlow, al_head(sp), sets), acc)
    );
  }
}

/// Normal-form effect arguments of one constraint, variables checked against `ieps`.
[[nodiscard]] AlVal xa_tref_wc_sets(auto as, auto ieps, auto c, auto ctxname, auto acc) {
  if (al_is_null(al_is_pair(as))) {
    return al_reverse(acc);
  } else {
    const auto set = xa_tref_norm(al_head(as), nullptr);
    const auto bad = xa_tref_first_undeclared(set, ieps);
    if (al_truthy(bad)) {
      throw std::runtime_error(al_str(al_cat("Type error: undeclared effect variable ", al_cat(bad, al_cat(" in constraint ", al_cat(al_format_sexp(c), al_cat(" of ", ctxname)))))));
    } else {
      return xa_tref_wc_sets(al_tail(as), ieps, c, ctxname, al_cons(set, acc));
    }
  }
}

/// First entry of a set that is neither a capability nor one of `ieps`, or nil.
[[nodiscard]] AlVal xa_tref_first_undeclared(auto set, auto ieps) {
  if (al_is_null(set)) {
    return nullptr;
  } else if (al_truthy(xa_tref_eff_ok_p(al_head(set), nullptr)) ||
    al_truthy(xa_str_in_list_p(al_head(set), ieps))) {
    return xa_tref_first_undeclared(al_tail(set), ieps);
  } else {
    return al_head(set);
  }
}

/// Tests whether an effect parameter occurs in the effect position of a parsed constraint list.
[[nodiscard]] AlVal xa_tref_determined_p(auto e, auto wcons) {
  if (al_is_null(wcons)) {
    return nullptr;
  } else if (al_truthy(xa_tref_in_sets_p(e, al_nth(int64_t{2}, al_head(wcons))))) {
    return true;
  } else {
    return xa_tref_determined_p(e, al_tail(wcons));
  }
}

/// Tests whether a name occurs in any set of a list.
[[nodiscard]] AlVal xa_tref_in_sets_p(auto e, auto sets) {
  if (al_is_null(sets)) {
    return nullptr;
  } else if (al_truthy(xa_str_in_list_p(e, al_head(sets)))) {
    return true;
  } else {
    return xa_tref_in_sets_p(e, al_tail(sets));
  }
}

/// Rule 9: every effect parameter of a parameterized impl is determined by one of its `:where` constraints.
[[nodiscard]] AlVal xa_tref_chk_determined(auto ieps, auto wcons, auto tdisp) {
  if (al_is_null(ieps)) {
    return true;
  } else if (al_truthy(xa_tref_determined_p(al_head(ieps), wcons))) {
    return xa_tref_chk_determined(al_tail(ieps), wcons, tdisp);
  } else {
    throw std::runtime_error(al_str(al_cat("Impl error: effect parameter ", al_cat(al_head(ieps), al_cat(" of impl of trait ", al_cat(tdisp, " is not determined by a :where constraint"))))));
  }
}

/// Rule 10: a constraint shorthand `(a Trait)` naming an effect-parameterized trait is rejected.
[[nodiscard]] AlVal xa_tref_chk_shorthand(auto cps, auto ctxname, auto ctx) {
  if (al_is_null(cps)) {
    return true;
  } else {
    [[maybe_unused]] const auto _c = xa_tref_chk_short_1(al_head(al_head(cps)), al_tail(al_head(cps)), ctxname, ctx);
    return xa_tref_chk_shorthand(al_tail(cps), ctxname, ctx);
  }
}

/// Checks the traits of one shorthand-constrained parameter.
[[nodiscard]] AlVal xa_tref_chk_short_1(auto v, auto ts, auto ctxname, auto ctx) {
  if (al_is_null(ts)) {
    return true;
  } else if (al_is_pair(xa_tref_trec_eps(xa_trmp_trec(al_string_downcase(al_str(al_head(ts))), ctx)))) {
    const auto tn = al_str(al_head(ts));
    throw std::runtime_error(al_str(al_cat("Type error: constraint (", al_cat(v, al_cat(" ", al_cat(tn, al_cat(") in ", al_cat(ctxname, al_cat(" must give the effect arguments of trait ", al_cat(tn, al_cat("; write :where (", al_cat(tn, al_cat(" ", al_cat(v, " !e)"))))))))))))));
  } else {
    return xa_tref_chk_short_1(v, al_tail(ts), ctxname, ctx);
  }
}

/// Adds the traits of every unary `:where` constraint `(Trait v)` to the matching impl variable's bound list, so
/// instance selection checks them like shorthand bounds.
[[nodiscard]] AlVal xa_tref_merge_ivars(auto ivars, auto wcons, auto acc) {
  if (al_is_null(ivars)) {
    return al_reverse(acc);
  } else {
    const auto v = al_head(ivars);
    return xa_tref_merge_ivars(
      al_tail(ivars),
      wcons,
      al_cons(al_cons(al_head(v), xa_append_fast(al_tail(v), xa_tref_unary_traits(al_head(v), wcons, nullptr))), acc)
    );
  }
}

/// Trait names of the unary constraints naming one variable.
[[nodiscard]] AlVal xa_tref_unary_traits(auto v, auto wcons, auto acc) {
  if (al_is_null(wcons)) {
    return al_reverse(acc);
  } else if (al_is_null(al_tail(al_nth(int64_t{1}, al_head(wcons)))) &&
    al_is_sym(al_head(al_nth(int64_t{1}, al_head(wcons)))) &&
    al_equal(al_string_downcase(al_str(al_head(al_nth(int64_t{1}, al_head(wcons))))), v)) {
    return xa_tref_unary_traits(v, al_tail(wcons), al_cons(al_head(al_head(wcons)), acc));
  } else {
    return xa_tref_unary_traits(v, al_tail(wcons), acc);
  }
}

/// Effect analysis of one impl: validates its effect arguments, effect parameters and `:where` constraints and
/// returns `(sigma sets ieps wcons)`, `sigma` binding the trait's effect parameters to the impl's arguments.
[[nodiscard]] AlVal xa_tref_impl_eff(auto f, auto trec, auto tdisp, auto tydisp, auto pimpl, auto ieps, auto wcs, auto ctx) {
  const auto teps = xa_tref_trec_eps(trec);
  const auto eargs = xa_tref_impl_effargs(f);
  [[maybe_unused]] const auto _k = [&]() -> AlVal {
    if (xa_list_len(eargs) > xa_list_len(teps)) {
      throw std::runtime_error(al_str(al_cat("Impl error: impl of trait ", al_cat(tdisp, al_cat(" for ", al_cat(tydisp, al_cat(" gives ", al_cat(al_str(xa_list_len(eargs)), al_cat(" effect arguments, but the trait declares ", al_cat(al_str(xa_list_len(teps)), " effect parameters"))))))))));
    } else {
      return true;
    }
  }();
  const auto sets = xa_tref_pad(
    xa_tref_effarg_sets(eargs, ieps, tdisp, tydisp, pimpl, nullptr),
    xa_list_len(teps),
    nullptr
  );
  const auto wcons = xa_tref_wcons(wcs, ieps, al_cat("impl of trait ", tdisp), ctx, nullptr);
  [[maybe_unused]] const auto _d = xa_tref_chk_determined(ieps, wcons, tdisp);
  return al_list(xa_tref_mk_sigma(teps, sets, nullptr), sets, ieps, wcons);
}

/// Header symbols a parameterized impl's templates take: its type parameters (shorthand bounds kept), its effect
/// parameters and its `:where` tail, so Pass B checks the constraints like any constrained generic.
[[nodiscard]] AlVal xa_tref_pimpl_hps(auto hps, auto ieps, auto wcs) {
  return xa_append_fast(
    hps,
    xa_append_fast(
      xa_mac_strs_to_syms(ieps, nullptr),
      al_if(al_is_pair(wcs), [&]() { return al_cons(al_sym(":where"), wcs); }, [&]() { return nullptr; })
    )
  );
}

/// Registers one impl's effect record: `ie:<trait>|<ident>` -> sets for a concrete impl, `pe:<trait>|<comp>` ->
/// `(ieps sets wcons)` for a parameterized one; an impl of a trait without effect parameters records nothing.
[[nodiscard]] AlVal xa_tref_reg(auto tlow, auto trec, auto pimpl, auto ident, auto comp, auto ie, auto ctx) {
  if (al_is_null(xa_tref_trec_eps(trec))) {
    return ctx;
  } else if (al_truthy(pimpl)) {
    return xa_avl_put(
      al_cat("pe:", xa_tr_k2(tlow, comp)),
      al_list(al_nth(int64_t{2}, ie), al_nth(int64_t{1}, ie), al_nth(int64_t{3}, ie)),
      ctx
    );
  } else {
    return xa_avl_put(al_cat("ie:", xa_tr_k2(tlow, ident)), al_nth(int64_t{1}, ie), ctx);
  }
}

/// Normal-form effect sets of the instance of a trait at a concrete tuple, one per effect parameter: a concrete
/// impl's recorded arguments, a parameterized impl's arguments with its determined parameters bound to the union
/// of their constraints' instance effects, and pure sets for an impl with no record (Wave-T11 seeding).
[[nodiscard]] AlVal xa_tref_inst_effs(auto tlow, auto tys, auto ctx, auto d) {
  const auto trec = xa_trmp_trec(tlow, ctx);
  const auto n = xa_list_len(xa_tref_trec_eps(trec));
  const auto ident = xa_trmp_tuple_ident(tys);
  const auto ie = al_if((al_truthy(ident) && (n > int64_t{0})), [&]() { return xa_avl_get(al_cat("ie:", xa_tr_k2(tlow, ident)), ctx); }, [&]() { return nullptr; });
  if (al_equal(n, int64_t{0})) {
    return nullptr;
  } else if (!al_is_null(ie)) {
    return al_tail(ie);
  } else if ((d > xa_tr_depth_cap()) ||
    (al_truthy(ident) && al_truthy(xa_sb_has_p(al_cat("i:", xa_tr_k2(tlow, ident)), ctx)))) {
    return xa_tref_pad(nullptr, n, nullptr);
  } else {
    return xa_tref_pimpl_effs(tlow, tys, n, ctx, d);
  }
}

/// The parameterized-impl case of `xa-tref-inst-effs`.
[[nodiscard]] AlVal xa_tref_pimpl_effs(auto tlow, auto tys, auto n, auto ctx, auto d) {
  const auto pm = xa_trmp_match_pimpl(tys, xa_trmp_pp_of(tlow, ctx));
  const auto pe = [&]() -> AlVal {
    if (al_is_null(pm)) {
      return nullptr;
    } else {
      return xa_avl_get(
        al_cat("pe:", xa_tr_k2(tlow, xa_trmp_patterns_comp(al_head(al_head(pm)), nullptr))),
        ctx
      );
    }
  }();
  if (al_is_null(pe)) {
    return xa_tref_pad(nullptr, n, nullptr);
  } else {
    const auto info = al_tail(pe);
    const auto sigma = xa_tref_det_sigma(
      al_nth(int64_t{0}, info),
      al_nth(int64_t{2}, info),
      al_tail(pm),
      ctx,
      d,
      nullptr
    );
    return xa_tref_pad(xa_tref_norm_sets(al_nth(int64_t{1}, info), sigma, nullptr), n, nullptr);
  }
}

/// Normal forms of a list of sets under a substitution.
[[nodiscard]] AlVal xa_tref_norm_sets(auto sets, auto sigma, auto acc) {
  if (al_is_null(sets)) {
    return al_reverse(acc);
  } else {
    return xa_tref_norm_sets(
      al_tail(sets),
      sigma,
      al_cons(xa_tref_norm(al_head(sets), sigma), acc)
    );
  }
}

/// Binds each determined effect parameter to the union, over the constraints naming it, of the constraint
/// instance's effects at that position; `env` instantiates the constraints' type arguments.
[[nodiscard]] AlVal xa_tref_det_sigma(auto eps, auto wcons, auto env, auto ctx, auto d, auto acc) {
  if (al_is_null(eps)) {
    return acc;
  } else {
    return xa_tref_det_sigma(
      al_tail(eps),
      wcons,
      env,
      ctx,
      d,
      xa_avl_put(
        al_head(eps),
        xa_tref_det_union(al_head(eps), wcons, env, ctx, d, nullptr),
        acc
      )
    );
  }
}

/// Union of the instance effects at every constraint position naming one parameter.
[[nodiscard]] AlVal xa_tref_det_union(auto e, auto wcons, auto env, auto ctx, auto d, auto acc) {
  if (al_is_null(wcons)) {
    return acc;
  } else {
    const auto w = al_head(wcons);
    const auto sets = al_nth(int64_t{2}, w);
    const auto hit = xa_tref_in_sets_p(e, sets);
    const auto inst = [&]() -> AlVal {
      if (al_truthy(hit)) {
        return xa_tref_inst_effs1(
          al_head(w),
          xa_tref_subst_tys(al_nth(int64_t{1}, w), env, nullptr),
          ctx,
          (d + int64_t{1})
        );
      } else {
        return nullptr;
      }
    }();
    return xa_tref_det_union(
      e,
      al_tail(wcons),
      env,
      ctx,
      d,
      al_if(al_truthy(hit), [&]() { return xa_tref_union_at(e, sets, inst, acc); }, [&]() { return acc; })
    );
  }
}

/// Indirection keeping `xa-tref-inst-effs` free of direct self-recursion through the determination walk.
[[nodiscard]] AlVal xa_tref_inst_effs1(auto tlow, auto tys, auto ctx, auto d) {
  return xa_tref_inst_effs(tlow, tys, ctx, d);
}

/// Adds to `acc` the instance set of each position whose constraint set names `e`.
[[nodiscard]] AlVal xa_tref_union_at(auto e, auto sets, auto inst, auto acc) {
  if (al_is_null(sets)) {
    return acc;
  } else if (al_truthy(xa_str_in_list_p(e, al_head(sets)))) {
    return xa_tref_union_at(
      e,
      al_tail(sets),
      al_if(al_is_pair(inst), [&]() { return al_tail(inst); }, [&]() { return nullptr; }),
      xa_tref_union(
        al_if(al_is_pair(inst), [&]() { return al_head(inst); }, [&]() { return nullptr; }),
        acc
      )
    );
  } else {
    return xa_tref_union_at(
      e,
      al_tail(sets),
      al_if(al_is_pair(inst), [&]() { return al_tail(inst); }, [&]() { return nullptr; }),
      acc
    );
  }
}

/// Instantiates a list of types at a substitution.
[[nodiscard]] AlVal xa_tref_subst_tys(auto tys, auto env, auto acc) {
  if (al_is_null(al_is_pair(tys))) {
    return al_reverse(acc);
  } else {
    return xa_tref_subst_tys(al_tail(tys), env, al_cons(xa_tr_subst_env(al_head(tys), env), acc));
  }
}

/// `"!e"` strings of a list of bare effect parameter names (`xa-parse-fn-hdr` reports them without the `!`).
[[nodiscard]] AlVal xa_tref_bang_names(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xa_tref_bang_names(al_tail(xs), al_cons(al_cat("!", al_head(xs)), acc));
  }
}

/// Bare names of the header effect parameters `effenv` does not determine (they stay in a specialized header).
[[nodiscard]] AlVal xa_tref_undet(auto names, auto effenv, auto acc) {
  if (al_is_null(names)) {
    return al_reverse(acc);
  } else if (al_truthy(xa_sb_has_p(al_cat("!", al_head(names)), effenv))) {
    return xa_tref_undet(al_tail(names), effenv, acc);
  } else {
    return xa_tref_undet(al_tail(names), effenv, al_cons(al_head(names), acc));
  }
}

/// The determined effect parameters of one specialization (rule 13) as an AVL `"!e"` -> set, after checking every
/// effect constraint by variance (rule 12) at the specialization's types.
[[nodiscard]] AlVal xa_tref_spec_effenv(auto econs, auto eps, auto tyenv, auto fname, auto ctx) {
  if (al_is_null(econs)) {
    return nullptr;
  } else {
    const auto det = xa_tref_det_sigma(
      xa_tref_det_only(eps, econs, nullptr),
      econs,
      tyenv,
      ctx,
      int64_t{0},
      nullptr
    );
    [[maybe_unused]] const auto _c = xa_tref_chk_econs(econs, tyenv, det, fname, ctx);
    return det;
  }
}

/// The effect parameters of a list that some constraint determines.
[[nodiscard]] AlVal xa_tref_det_only(auto eps, auto econs, auto acc) {
  if (al_is_null(eps)) {
    return al_reverse(acc);
  } else if (al_truthy(xa_tref_determined_p(al_head(eps), econs))) {
    return xa_tref_det_only(al_tail(eps), econs, al_cons(al_head(eps), acc));
  } else {
    return xa_tref_det_only(al_tail(eps), econs, acc);
  }
}

/// Rule 12 over every effect constraint of a specialization.
[[nodiscard]] AlVal xa_tref_chk_econs(auto econs, auto tyenv, auto det, auto fname, auto ctx) {
  if (al_is_null(econs)) {
    return true;
  } else {
    const auto w = al_head(econs);
    const auto tys = xa_tref_subst_tys(al_nth(int64_t{1}, w), tyenv, nullptr);
    const auto trec = xa_trmp_trec(al_head(w), ctx);
    const auto inst = xa_tref_inst_effs(al_head(w), tys, ctx, int64_t{0});
    [[maybe_unused]] const auto _c = xa_tref_chk_positions(
      xa_tref_trec_eps(trec),
      xa_tref_trec_vars(trec),
      inst,
      al_nth(int64_t{2}, w),
      det,
      xa_tr_trait_disp(al_head(w), ctx),
      tys,
      fname
    );
    return xa_tref_chk_econs(al_tail(econs), tyenv, det, fname, ctx);
  }
}

/// Variance check of each effect position of one constraint at its instance effects.
[[nodiscard]] AlVal xa_tref_chk_positions(auto teps, auto vars, auto inst, auto sets, auto det, auto tdisp, auto tys, auto fname) {
  if (al_is_null(teps) || al_is_null(al_is_pair(sets))) {
    return true;
  } else {
    const auto eff = al_if(al_is_pair(inst), [&]() { return al_head(inst); }, [&]() { return nullptr; });
    const auto req = xa_tref_norm(al_head(sets), det);
    const auto var = al_if(al_is_pair(vars), [&]() { return al_head(vars); }, [&]() { return "inv"; });
    if (al_truthy(xa_tref_var_ok_p(var, eff, req))) {
      return xa_tref_chk_positions(
        al_tail(teps),
        al_if(al_is_pair(vars), [&]() { return al_tail(vars); }, [&]() { return nullptr; }),
        al_if(al_is_pair(inst), [&]() { return al_tail(inst); }, [&]() { return nullptr; }),
        al_tail(sets),
        det,
        tdisp,
        tys,
        fname
      );
    } else {
      throw std::runtime_error(al_str(xa_ffi_join_strs(
  al_list(
    "Type error: impl ",
    tdisp,
    " for ",
    al_if(al_is_null(al_tail(tys)), [&]() { return xa_tr_ty_show(al_head(tys)); }, [&]() { return xa_trmp_tuple_show(tys); }),
    " has effects ",
    xa_tref_show(eff),
    " incompatible with ",
    xa_tref_show(req),
    " required by ",
    fname,
    " (",
    xa_tref_var_word(var),
    " effect parameter ",
    al_head(teps),
    ")"
  ),
  ""
)));
    }
  }
}

/// Effect constraints `((trait (type ...) (set ...)) ...)` of a definition header's `:where` tail, the variables
/// checked against the header's own effect parameters.
[[nodiscard]] AlVal xa_tref_hdr_econs(auto hdr, auto eps, auto fname, auto ctx) {
  const auto where = al_if(al_is_pair(hdr), [&]() { return xa_trmp_split_where(al_tail(hdr)); }, [&]() { return nullptr; });
  if (al_is_null(where)) {
    return nullptr;
  } else {
    return xa_tref_wcons(where, xa_tref_bang_names(eps, nullptr), fname, ctx, nullptr);
  }
}

/// One specialization's pieces with the determined effects substituted: `(params ret-spec clause body)`.
[[nodiscard]] AlVal xa_tref_spec_parts(auto g, auto effenv) {
  return al_list(
    xa_tref_subst(al_nth(int64_t{2}, g), effenv),
    xa_tref_subst(al_nth(int64_t{4}, g), effenv),
    xa_tref_subst(al_nth(int64_t{6}, g), effenv),
    xa_tref_subst_body(al_nth(int64_t{7}, g), effenv)
  );
}

/// Substitutes determined effects inside a body's type positions only: lambda headers (parameter types, result
/// type and effect clause), `pack-dyn` specs, and typed `let`/`let*`/`par-let`/`bind`/`mv-let` binders.
/// Expressions are walked but never rewritten, so a variable that happens to be spelled `!e` keeps its name.
[[nodiscard]] AlVal xa_tref_subst_body(auto x, auto sigma) {
  if (al_is_null(sigma) || al_is_null(al_is_pair(x))) {
    return x;
  } else if (al_truthy(xa_trdyn_head_p(x, "quote"))) {
    return x;
  } else if (al_truthy(xa_trdyn_head_p(x, "pack-dyn")) &&
    al_is_pair(al_tail(x)) &&
    al_truthy(xa_asm_proper_list_p(x))) {
    return al_cons(al_head(x), al_cons(xa_tref_subst(al_nth(int64_t{1}, x), sigma), xa_tref_subst_body_elems(al_tail(al_tail(x)), sigma, nullptr)));
  } else if (al_truthy(xa_trdyn_head_p(x, "lambda")) &&
    al_is_pair(al_tail(x)) &&
    al_truthy(xa_asm_proper_list_p(x))) {
    const auto body = al_nth(int64_t{4}, xa_parse_lambda_hdr(al_tail(x)));
    const auto nh = (xa_list_len(x) - xa_list_len(body));
    return xa_tref_drop_pure_clause(
      xa_append_fast(
        xa_tref_subst(xa_list_head_n_acc(x, nh, nullptr), sigma),
        xa_tref_subst_body_elems(body, sigma, nullptr)
      ),
      nullptr
    );
  } else if ((al_truthy(xa_trdyn_head_p(x, "let")) ||
      al_truthy(xa_trdyn_head_p(x, "let*")) ||
      al_truthy(xa_trdyn_head_p(x, "par-let"))) &&
    al_is_pair(al_tail(x)) &&
    al_truthy(xa_asm_proper_list_p(al_nth(int64_t{1}, x)))) {
    return al_cons(al_head(x), al_cons(xa_tref_subst_bnds(al_nth(int64_t{1}, x), sigma, nullptr), xa_tref_subst_body_elems(al_tail(al_tail(x)), sigma, nullptr)));
  } else if ((al_truthy(xa_trdyn_head_p(x, "bind")) || al_truthy(xa_trdyn_head_p(x, "mv-let"))) &&
    al_is_pair(al_tail(x)) &&
    al_truthy(xa_asm_proper_list_p(al_nth(int64_t{1}, x)))) {
    return al_cons(al_head(x), al_cons(xa_tref_subst_params(al_nth(int64_t{1}, x), sigma, nullptr), xa_tref_subst_body_elems(al_tail(al_tail(x)), sigma, nullptr)));
  } else {
    return xa_tref_subst_body_elems(x, sigma, nullptr);
  }
}

/// Typed `bind` / `mv-let` parameter entries `(name T ...)` with `T` substituted and refinement predicates walked.
[[nodiscard]] AlVal xa_tref_subst_params(auto ps, auto sigma, auto acc) {
  if (al_is_null(al_is_pair(ps))) {
    return xa_rev_prepend(acc, ps);
  } else {
    const auto p = al_head(ps);
    return xa_tref_subst_params(
      al_tail(ps),
      sigma,
      al_cons(al_if((al_is_pair(p) && al_is_pair(al_tail(p))), [&]() { return al_cons(al_head(p), al_cons(xa_tref_subst(al_nth(int64_t{1}, p), sigma), xa_tref_subst_body_elems(al_tail(al_tail(p)), sigma, nullptr))); }, [&]() { return p; }), acc)
    );
  }
}

/// `xa-tref-subst-body` over each element of a list (a dotted tail kept as written).
[[nodiscard]] AlVal xa_tref_subst_body_elems(auto xs, auto sigma, auto acc) {
  if (al_is_pair(xs)) {
    return xa_tref_subst_body_elems(
      al_tail(xs),
      sigma,
      al_cons(xa_tref_subst_body1(al_head(xs), sigma), acc)
    );
  } else {
    return xa_rev_prepend(acc, xs);
  }
}

/// Indirection keeping `xa-tref-subst-body` free of non-tail direct self-recursion.
[[nodiscard]] AlVal xa_tref_subst_body1(auto x, auto sigma) {
  return xa_tref_subst_body(x, sigma);
}

/// Typed `let` binders `((name T) init)` with `T` substituted; every init walked as a body.
[[nodiscard]] AlVal xa_tref_subst_bnds(auto bs, auto sigma, auto acc) {
  if (al_is_null(al_is_pair(bs))) {
    return xa_rev_prepend(acc, bs);
  } else {
    const auto b = al_head(bs);
    return xa_tref_subst_bnds(
      al_tail(bs),
      sigma,
      al_cons([&]() -> AlVal {
        if (al_is_pair(b) && al_is_pair(al_tail(b))) {
          return al_list(
            al_if((al_is_pair(al_head(b)) && al_is_pair(al_tail(al_head(b)))), [&]() { return al_list(al_head(al_head(b)), xa_tref_subst(al_nth(int64_t{1}, al_head(b)), sigma)); }, [&]() { return al_head(b); }),
            xa_tref_subst_body1(al_nth(int64_t{1}, b), sigma)
          );
        } else {
          return b;
        }
      }(), acc)
    );
  }
}

/// Effect sets the in-scope constraint of the current template gives an effect-parameterized trait at a tuple
/// (rule 14), or `'none` when no constraint of the template matches it.
[[nodiscard]] AlVal xa_tref_scope_sets(auto tlow, auto tuple, auto tps, auto ctx) {
  const auto g = xa_avl_get(al_cat("g:", xa_trmp_cur_fn(tps)), ctx);
  if (al_is_null(g)) {
    return al_sym("none");
  } else {
    const auto keys = xa_trmp_keys(tuple, nullptr);
    const auto econs = xa_nth_safe(int64_t{14}, al_tail(g));
    const auto r = xa_tref_find_econ(tlow, keys, econs);
    if (al_eq(r, al_sym("none"))) {
      return xa_tref_super_scope(tlow, keys, econs, econs, ctx);
    } else {
      return r;
    }
  }
}

/// Sets of the first constraint of a list naming `tlow` at the type keys `keys`, or `'none`.
[[nodiscard]] AlVal xa_tref_find_econ(auto tlow, auto keys, auto econs) {
  if (al_is_null(econs)) {
    return al_sym("none");
  } else if (al_equal(al_head(al_head(econs)), tlow) &&
    al_equal(keys, xa_trmp_keys(al_nth(int64_t{1}, al_head(econs)), nullptr))) {
    return al_nth(int64_t{2}, al_head(econs));
  } else {
    return xa_tref_find_econ(tlow, keys, al_tail(econs));
  }
}

/// Stub of a trait call on an open tuple inside a check copy (rule 14), with the method's effects and signature
/// instantiated at the in-scope constraint's effect arguments, as `(form type state)`. The call goes to a generated
/// private polymorphic stub function (`xa-tref-stub-fn`), so a callback carrying the template's effect variable is
/// an effect-checked argument of a direct call. When no constraint matches, the trait's own variables stay and the
/// capability checker rejects them (fail closed).
[[nodiscard]] AlVal xa_tref_stub(auto tlow, auto trec, auto mrec, auto ptys, auto rty, auto args, auto tuple, auto tps, auto ctx, auto st) {
  const auto teps = xa_tref_trec_eps(trec);
  const auto sets = al_if(al_is_null(teps), [&]() { return al_sym("none"); }, [&]() { return xa_tref_scope_sets(tlow, tuple, tps, ctx); });
  if (al_eq(sets, al_sym("none"))) {
    return al_list(xa_trmp_stub_call(mrec, ptys, rty, args), rty, st);
  } else {
    const auto sigma = xa_tref_mk_sigma(teps, sets, nullptr);
    const auto effs = xa_tref_norm(al_nth(int64_t{4}, mrec), sigma);
    const auto r = xa_tref_stub_fn(
      tlow,
      al_nth(int64_t{1}, mrec),
      xa_tref_subst(ptys, sigma),
      xa_tref_subst(rty, sigma),
      effs,
      tps,
      st
    );
    return al_list(
      xa_tref_wrap_charge(effs, al_cons(al_sym(al_head(r)), args)),
      xa_tref_subst(rty, sigma),
      al_tail(r)
    );
  }
}

/// Wraps a check-copy call so the copy is charged `effs` (rule 14): a zero-argument typed stub of type
/// `(fn () i64 effs)` is called first, so a template that does not declare the instantiated effect variables
/// fails the capability check however the wrapped call binds its own effect parameters.
[[nodiscard]] AlVal xa_tref_wrap_charge(auto effs, auto form) {
  if (al_is_null(effs)) {
    return form;
  } else {
    const auto fty = al_list(al_sym("fn"), nullptr, al_sym("i64"), xa_tr_stub_caps(effs));
    const auto lam = al_list(
      al_sym("lambda"),
      nullptr,
      al_sym("->"),
      al_sym("i64"),
      al_list(al_sym("error"), "unreachable effect charge")
    );
    return al_list(
      al_sym("progn"),
      al_list(
        al_sym("let"),
        al_list(
          al_list(
            al_sym("__xat_stub"),
            al_list(al_sym("__xa_uniq"), nullptr, lam, al_list(al_sym("quote"), fty))
          )
        ),
        al_list(al_sym("funcall"), al_sym("__xat_stub"))
      ),
      form
    );
  }
}

/// Effects a constrained generic call inside a check copy is charged (rule 14): the callee's declared clause with
/// each of its determined effect parameters mapped to the caller's in-scope constraint sets at the call's types;
/// parameters no in-scope constraint determines are left to the callee's own call-site binding.
[[nodiscard]] AlVal xa_tref_gen_charge(auto g, auto benv, auto tps, auto ctx) {
  const auto econs = xa_nth_safe(int64_t{14}, g);
  const auto sigma = al_if(al_is_null(econs), [&]() { return nullptr; }, [&]() { return xa_tref_gen_sigma(econs, benv, tps, ctx, nullptr); });
  if (al_is_null(sigma)) {
    return nullptr;
  } else {
    return xa_tref_norm(
      xa_tref_keep_mapped(
        xa_tref_norm(al_nth(int64_t{6}, g), nullptr),
        xa_tref_bang_names(al_nth(int64_t{11}, g), nullptr),
        sigma,
        nullptr
      ),
      sigma
    );
  }
}

/// Maps each callee effect parameter a constraint position names alone to the caller's set at that position.
[[nodiscard]] AlVal xa_tref_gen_sigma(auto econs, auto benv, auto tps, auto ctx, auto acc) {
  if (al_is_null(econs)) {
    return acc;
  } else {
    const auto w = al_head(econs);
    const auto tys = xa_tref_subst_tys(al_nth(int64_t{1}, w), benv, nullptr);
    const auto sets = xa_tref_scope_sets(al_head(w), tys, tps, ctx);
    return xa_tref_gen_sigma(
      al_tail(econs),
      benv,
      tps,
      ctx,
      al_if(al_eq(sets, al_sym("none")), [&]() { return acc; }, [&]() { return xa_tref_pos_map(al_nth(int64_t{2}, w), sets, acc); })
    );
  }
}

/// Binds `"!e"` -> caller set for each position whose callee set is exactly one variable.
[[nodiscard]] AlVal xa_tref_pos_map(auto csets, auto sets, auto acc) {
  if (al_is_null(csets) || al_is_null(al_is_pair(sets))) {
    return acc;
  } else if (al_is_pair(al_head(csets)) &&
    al_is_null(al_tail(al_head(csets))) &&
    al_truthy(xa_tref_evar_name(al_sym(al_head(al_head(csets)))))) {
    return xa_tref_pos_map(
      al_tail(csets),
      al_tail(sets),
      xa_avl_put(
        al_head(al_head(csets)),
        xa_tref_union(
          al_head(sets),
          [&]() -> AlVal {
            const auto h = xa_avl_get(al_head(al_head(csets)), acc);
            if (al_truthy(h)) {
              return al_tail(h);
            } else {
              return nullptr;
            }
          }()
        ),
        acc
      )
    );
  } else {
    return xa_tref_pos_map(al_tail(csets), al_tail(sets), acc);
  }
}

/// Drops the callee's own effect parameters that `sigma` does not map from a set (before substitution, so a
/// caller variable spelled like a callee one is never dropped).
[[nodiscard]] AlVal xa_tref_keep_mapped(auto set, auto ceps, auto sigma, auto acc) {
  if (al_is_null(set)) {
    return al_reverse(acc);
  } else if (al_truthy(xa_str_in_list_p(al_head(set), ceps)) &&
    al_is_null(xa_sb_has_p(al_head(set), sigma))) {
    return xa_tref_keep_mapped(al_tail(set), ceps, sigma, acc);
  } else {
    return xa_tref_keep_mapped(al_tail(set), ceps, sigma, al_cons(al_head(set), acc));
  }
}

/// The private stub function for one instantiated method signature, built once per signature: header type
/// parameters are the template variables the signature mentions, header effect parameters its effect variables,
/// and its body never runs (check copies are dead code). Returns `(name . state)`.
[[nodiscard]] AlVal xa_tref_stub_fn(auto tlow, auto m, auto ptys, auto rty, auto effs, auto tps, auto st) {
  const auto key = al_cat("stb:", al_format_sexp(al_list(tlow, m, ptys, rty, effs)));
  const auto hit = xa_avl_get(key, al_nth(int64_t{0}, st));
  if (al_truthy(hit)) {
    return al_cons(al_tail(hit), st);
  } else {
    const auto old = xa_avl_get(" ?dynths", al_nth(int64_t{0}, st));
    const auto name = al_cat("__xat_stub_", al_cat(xa_tr_zenc(tlow), al_cat("_", al_cat(xa_tr_zenc(xa_tr_base_name(m)), al_cat("_", al_str(xa_list_len(al_if(al_is_null(old), [&]() { return nullptr; }, [&]() { return al_tail(old); }))))))));
    const auto tvs = xa_tref_open_syms(al_list(ptys, rty), tps, nullptr);
    const auto evs = xa_tref_evar_syms(al_list(ptys, rty, effs), nullptr);
    const auto hdr = al_if((al_is_null(tvs) && al_is_null(evs)), [&]() { return al_sym(name); }, [&]() { return al_cons(al_sym(name), xa_append_fast(tvs, evs)); });
    const auto body = al_list(al_list(al_sym("error"), al_cat("unreachable trait method stub ", m)));
    const auto tail = al_if(al_is_null(effs), [&]() { return body; }, [&]() { return al_cons(xa_tr_stub_caps(effs), body); });
    const auto f = al_cons(al_sym("defun-local"), al_cons(hdr, al_cons(xa_tr_stub_params(ptys, int64_t{0}, nullptr), al_cons(al_sym("->"), al_cons(rty, tail)))));
    const auto s0 = xa_avl_put(key, name, al_nth(int64_t{0}, st));
    return al_cons(name, al_list(
      xa_avl_put(
        " ?dynths",
        al_cons(f, al_if(al_is_null(old), [&]() { return nullptr; }, [&]() { return al_tail(old); })),
        s0
      ),
      al_nth(int64_t{1}, st),
      al_nth(int64_t{2}, st)
    ));
  }
}

/// Template type-variable symbols (keys of the abstract mode map) a type list mentions, in first-seen order.
[[nodiscard]] AlVal xa_tref_open_syms(auto stk, auto tps, auto acc) {
  if (al_is_null(stk)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(stk))) {
    return xa_tref_open_syms(
      al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))),
      tps,
      acc
    );
  } else if (al_is_sym(al_head(stk)) &&
    (!al_is_null(al_head(stk))) &&
    al_is_null(xa_sym_bang_p(al_head(stk))) &&
    al_truthy(xa_sb_has_p(al_string_downcase(al_str(al_head(stk))), tps)) &&
    al_is_null(xa_str_in_list_p(
      al_string_downcase(al_str(al_head(stk))),
      xa_tref_sym_names(acc, nullptr)
    ))) {
    return xa_tref_open_syms(
      al_tail(stk),
      tps,
      al_cons(al_sym(al_string_downcase(al_str(al_head(stk)))), acc)
    );
  } else {
    return xa_tref_open_syms(al_tail(stk), tps, acc);
  }
}

/// Lowercase names of a symbol list.
[[nodiscard]] AlVal xa_tref_sym_names(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_tref_sym_names(al_tail(xs), al_cons(al_string_downcase(al_str(al_head(xs))), acc));
  }
}

/// Effect-variable symbols (`!e`, as symbols or strings) a list of types and sets mentions, without repeats.
[[nodiscard]] AlVal xa_tref_evar_syms(auto stk, auto acc) {
  if (al_is_null(stk)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(stk))) {
    return xa_tref_evar_syms(
      al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))),
      acc
    );
  } else if ((al_is_sym(al_head(stk)) || al_is_str(al_head(stk))) &&
    (!al_is_null(al_head(stk))) &&
    al_truthy(xa_tref_evar_name(al_sym(al_str(al_head(stk))))) &&
    al_is_null(xa_str_in_list_p(
      al_string_downcase(al_str(al_head(stk))),
      xa_tref_sym_names(acc, nullptr)
    ))) {
    return xa_tref_evar_syms(
      al_tail(stk),
      al_cons(al_sym(al_string_downcase(al_str(al_head(stk)))), acc)
    );
  } else {
    return xa_tref_evar_syms(al_tail(stk), acc);
  }
}

/// Optional 9th element of a trait's `__xa_trait_meta2` record: `(:eff ("!e" ...) ("co" ...))`, nil without effects.
[[nodiscard]] AlVal xa_tref_meta2_trait_slot(auto trec) {
  const auto s = xa_tref_trec_eff(trec);
  if (al_is_pair(s)) {
    return al_list(al_list(al_sym(":eff"), al_head(s), al_nth(int64_t{1}, s)));
  } else {
    return nullptr;
  }
}

/// Constraint entries `("<trait>" "<tyarg>" ... (set ...) ...)` of a `:where` tail for an impl's meta2 record.
[[nodiscard]] AlVal xa_tref_meta_wcons(auto cs, auto acc) {
  if (al_is_null(al_is_pair(cs))) {
    return al_reverse(acc);
  } else if (al_is_null(al_is_pair(al_head(cs))) ||
    al_truthy(xa_trmp_eq_con_p(al_head(cs))) ||
    al_is_null(al_is_sym(al_head(al_head(cs))))) {
    return xa_tref_meta_wcons(al_tail(cs), acc);
  } else {
    const auto sp = xa_tref_split_args(al_tail(al_head(cs)));
    return xa_tref_meta_wcons(
      al_tail(cs),
      al_cons(al_cons(al_string_downcase(al_str(al_head(al_head(cs)))), xa_append_fast(
        xa_tref_meta_tyargs(al_head(sp), nullptr),
        xa_tref_meta_sets(al_tail(sp), nullptr)
      )), acc)
    );
  }
}

/// Lowercase strings of constraint type arguments.
[[nodiscard]] AlVal xa_tref_meta_tyargs(auto tys, auto acc) {
  if (al_is_null(al_is_pair(tys))) {
    return al_reverse(acc);
  } else {
    return xa_tref_meta_tyargs(
      al_tail(tys),
      al_cons(al_if(al_is_sym(al_head(tys)), [&]() { return al_string_downcase(al_str(al_head(tys))); }, [&]() { return al_string_downcase(al_format_sexp(al_head(tys))); }), acc)
    );
  }
}

/// Normal-form sets of raw effect arguments (declaration-only: no validation, that is Pass A's job).
[[nodiscard]] AlVal xa_tref_meta_sets(auto as, auto acc) {
  if (al_is_null(al_is_pair(as))) {
    return al_reverse(acc);
  } else {
    return xa_tref_meta_sets(al_tail(as), al_cons(xa_tref_norm(al_head(as), nullptr), acc));
  }
}

/// Optional 7th element of an impl's `__xa_impl_meta2` record, read from the impl form alone:
/// `(:eff ("!e" ...) (set ...) (constraint ...))` when the impl declares an effect parameter or writes an effect
/// argument, else nil.
[[nodiscard]] AlVal xa_tref_meta2_impl_slot(auto f) {
  const auto pimpl = xa_trmp_pimpl_form_p(f);
  const auto ps = al_if(al_truthy(pimpl), [&]() { return xa_tref_pimpl_split_raw(al_nth(int64_t{1}, f), nullptr, nullptr); }, [&]() { return al_list(nullptr, nullptr, nullptr); });
  const auto eargs = xa_tref_impl_effargs(f);
  if (al_is_null(al_nth(int64_t{1}, ps)) && al_is_null(eargs)) {
    return nullptr;
  } else {
    return al_list(
      al_list(
        al_sym(":eff"),
        al_nth(int64_t{1}, ps),
        xa_tref_meta_sets(eargs, nullptr),
        xa_tref_meta_wcons(al_nth(int64_t{2}, ps), nullptr)
      )
    );
  }
}

/// Declaration-only split of a parameterized impl's parameter list into `(type-params effect-params where-tail)`.
[[nodiscard]] AlVal xa_tref_pimpl_split_raw(auto xs, auto tps, auto eps) {
  if (al_is_null(al_is_pair(xs))) {
    return al_list(al_reverse(tps), al_reverse(eps), nullptr);
  } else if (al_truthy(xa_tref_where_kw_p(al_head(xs)))) {
    return al_list(al_reverse(tps), al_reverse(eps), al_tail(xs));
  } else if (al_truthy(xa_sym_bang_p(al_head(xs)))) {
    return xa_tref_pimpl_split_raw(
      al_tail(xs),
      tps,
      al_cons(al_string_downcase(al_str(al_head(xs))), eps)
    );
  } else {
    return xa_tref_pimpl_split_raw(al_tail(xs), al_cons(al_head(xs), tps), eps);
  }
}

/// Type-parameter part of a parameterized impl's parameter list (for slot 4 of its meta2 record).
[[nodiscard]] AlVal xa_tref_pimpl_tparams(auto xs) {
  return al_head(xa_tref_pimpl_split_raw(xs, nullptr, nullptr));
}

/// Tests whether interface records need the `(__xa_xif_feat "t18")` marker: a meta2 record carrying an effect slot.
[[nodiscard]] AlVal xa_tref_xif_t18_p(auto ms) {
  if (al_is_null(al_is_pair(ms))) {
    return nullptr;
  } else if (al_truthy(xa_tref_meta_eff_p(al_head(ms)))) {
    return true;
  } else {
    return xa_tref_xif_t18_p(al_tail(ms));
  }
}

/// Tests whether one interface record is a meta2 record with its Wave-T18 effect slot.
[[nodiscard]] AlVal xa_tref_meta_eff_p(auto m) {
  return (al_is_pair(m) &&
    al_is_sym(al_head(m)) &&
    (!al_is_null(al_head(m))) &&
    ((al_equal(al_string_downcase(al_str(al_head(m))), "__xa_trait_meta2") &&
        al_equal(xa_list_len(m), int64_t{9})) ||
      (al_equal(al_string_downcase(al_str(al_head(m))), "__xa_impl_meta2") &&
        al_equal(xa_list_len(m), int64_t{7}))));
}

/// Tests whether a datum is the `:eff` keyword heading an effect slot.
[[nodiscard]] AlVal xa_tref_eff_kw_p(auto x) {
  return (al_is_sym(x) && (!al_is_null(x)) && al_equal(al_string_downcase(al_str(x)), ":eff"));
}

/// Tests whether a string is a published effect parameter `"!name"` with a valid effect variable name.
[[nodiscard]] AlVal xa_tref_meta_ep_p(auto s) {
  return (al_is_str(s) && (!al_is_null(xa_tref_evar_name(al_sym(s)))));
}

/// Tests whether every element of a list satisfies `xa-tref-meta-ep-p`, without repeats.
[[nodiscard]] AlVal xa_tref_meta_eps_p(auto xs, auto seen) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_null(al_is_pair(xs))) {
    return nullptr;
  } else if (al_truthy(xa_tref_meta_ep_p(al_head(xs))) && al_is_null(xa_sb_has_p(al_head(xs), seen))) {
    return xa_tref_meta_eps_p(al_tail(xs), xa_avl_put(al_head(xs), true, seen));
  } else {
    return nullptr;
  }
}

/// Tests whether a list of variance strings is well formed and as long as the parameter list.
[[nodiscard]] AlVal xa_tref_meta_vars_p(auto vs, auto eps) {
  if (al_is_null(vs) && al_is_null(eps)) {
    return true;
  } else if (al_is_null(al_is_pair(vs)) || al_is_null(al_is_pair(eps))) {
    return nullptr;
  } else if (al_truthy(xa_str_in(al_head(vs), "co", "contra", "inv"))) {
    return xa_tref_meta_vars_p(al_tail(vs), al_tail(eps));
  } else {
    return nullptr;
  }
}

/// Validates the 9th element of a `__xa_trait_meta2` record and every method effect entry against it.
[[nodiscard]] AlVal xa_tref_valid_trait_slot_p(auto m) {
  if (al_equal(xa_list_len(m), int64_t{8})) {
    return xa_tref_valid_meth_effs_p(al_nth(int64_t{4}, m), nullptr);
  } else {
    const auto s = al_nth(int64_t{8}, m);
    return al_and(
      al_is_pair(s),
      [&]() -> AlVal {
        return al_and(
          xa_asm_proper_list_p(s),
          [&]() -> AlVal {
            return al_and(
              al_equal(xa_list_len(s), int64_t{3}),
              [&]() -> AlVal {
                return al_and(
                  xa_tref_eff_kw_p(al_head(s)),
                  [&]() -> AlVal {
                    return al_and(
                      al_is_pair(al_nth(int64_t{1}, s)),
                      [&]() -> AlVal {
                        return al_and(
                          xa_tref_meta_eps_p(al_nth(int64_t{1}, s), nullptr),
                          [&]() -> AlVal {
                            return al_and(
                              xa_tref_meta_vars_p(al_nth(int64_t{2}, s), al_nth(int64_t{1}, s)),
                              [&]() -> AlVal {
                                return xa_tref_valid_meth_effs_p(al_nth(int64_t{4}, m), al_nth(int64_t{1}, s));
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

/// Tests whether every method tuple's effect list holds only capabilities, `"!pure"` and declared parameters.
[[nodiscard]] AlVal xa_tref_valid_meth_effs_p(auto ms, auto eps) {
  if (al_is_null(al_is_pair(ms))) {
    return true;
  } else if (al_is_pair(al_head(ms)) &&
    al_truthy(xa_tref_set_ok_p(xa_nth_safe(int64_t{3}, al_head(ms)), eps))) {
    return xa_tref_valid_meth_effs_p(al_tail(ms), eps);
  } else {
    return nullptr;
  }
}

/// Tests whether a list of strings holds only capabilities, `"!pure"` and listed parameters.
[[nodiscard]] AlVal xa_tref_set_ok_p(auto xs, auto eps) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_null(al_is_pair(xs))) {
    return nullptr;
  } else if (al_is_str(al_head(xs)) &&
    al_equal(al_head(xs), al_string_downcase(al_head(xs))) &&
    al_truthy(xa_tref_eff_ok_p(al_head(xs), eps))) {
    return xa_tref_set_ok_p(al_tail(xs), eps);
  } else {
    return nullptr;
  }
}

/// Tests whether one published effect argument is a capability list (listed parameters allowed) or a listed
/// parameter string.
[[nodiscard]] AlVal xa_tref_meta_earg_p(auto e, auto eps) {
  if (al_is_str(e)) {
    return xa_str_in_list_p(e, eps);
  } else {
    return al_and(
      xa_asm_proper_list_p(e),
      [&]() -> AlVal {
        return al_and(
          xa_tref_set_ok_p(e, eps),
          [&]() -> AlVal {
            return al_and(
              al_is_null(xa_str_in_list_p("!pure", e)),
              [&]() -> AlVal {
                return xa_tref_set_eq_p(e, xa_tref_norm(e, nullptr));
              }
            );
          }
        );
      }
    );
  }
}

/// Tests whether every published effect argument of a list is well formed.
[[nodiscard]] AlVal xa_tref_meta_eargs_p(auto es, auto eps) {
  if (al_is_null(es)) {
    return true;
  } else if (al_is_null(al_is_pair(es))) {
    return nullptr;
  } else if (al_truthy(xa_tref_meta_earg_p(al_head(es), eps))) {
    return xa_tref_meta_eargs_p(al_tail(es), eps);
  } else {
    return nullptr;
  }
}

/// Tests whether one published constraint names a trait, then type-variable strings of slot 4, then effect args.
[[nodiscard]] AlVal xa_tref_meta_wcon_p(auto c, auto eps, auto ivs) {
  return al_and(
    al_is_pair(c),
    [&]() -> AlVal {
      return al_and(
        xa_asm_proper_list_p(c),
        [&]() -> AlVal {
          return al_and(
            xa_trmp_meta_name_p(al_head(c)),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(al_tail(c)),
                [&]() -> AlVal {
                  return al_and(
                    xa_tref_meta_tyarg_p(al_nth(int64_t{1}, c), ivs),
                    [&]() -> AlVal {
                      return xa_tref_meta_wcon_args_p(al_tail(c), eps, ivs, nullptr);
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

/// Tests whether a published constraint type argument is a slot-4 type variable name or a printed compound type
/// over them (a `"(ctor ...)"` string).
[[nodiscard]] AlVal xa_tref_meta_tyarg_p(auto x, auto ivs) {
  return al_and(
    al_is_str(x),
    [&]() -> AlVal {
      return al_and(
        (al_len(x) > int64_t{0}),
        [&]() -> AlVal {
          return al_and(
            al_equal(x, al_string_downcase(x)),
            [&]() -> AlVal {
              return al_or(
                xa_str_in_list_p(x, ivs),
                [&]() -> AlVal {
                  return al_equal(al_at_c<0>(x), int64_t{40});
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Argument walk of `xa-tref-meta-wcon-p`: type arguments (slot-4 variables) then, once one effect argument is
/// seen, only effect arguments.
[[nodiscard]] AlVal xa_tref_meta_wcon_args_p(auto xs, auto eps, auto ivs, auto in_effs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_null(in_effs) && al_truthy(xa_tref_meta_tyarg_p(al_head(xs), ivs))) {
    return xa_tref_meta_wcon_args_p(al_tail(xs), eps, ivs, nullptr);
  } else if (al_truthy(xa_tref_meta_earg_p(al_head(xs), eps))) {
    return xa_tref_meta_wcon_args_p(al_tail(xs), eps, ivs, true);
  } else {
    return nullptr;
  }
}

/// Tests whether every listed effect parameter occurs in the effect position of at least one constraint.
[[nodiscard]] AlVal xa_tref_meta_det_p(auto eps, auto cs) {
  if (al_is_null(eps)) {
    return true;
  } else if (al_truthy(xa_tref_meta_named_p(al_head(eps), cs))) {
    return xa_tref_meta_det_p(al_tail(eps), cs);
  } else {
    return nullptr;
  }
}

/// Tests whether some constraint's effect argument names a parameter.
[[nodiscard]] AlVal xa_tref_meta_named_p(auto e, auto cs) {
  if (al_is_null(cs)) {
    return nullptr;
  } else if (al_truthy(xa_tref_meta_arg_names_p(e, al_tail(al_head(cs))))) {
    return true;
  } else {
    return xa_tref_meta_named_p(e, al_tail(cs));
  }
}

/// Tests whether one constraint's argument list names a parameter in an effect argument.
[[nodiscard]] AlVal xa_tref_meta_arg_names_p(auto e, auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_is_str(al_head(xs)) && al_equal(al_head(xs), e)) {
    return true;
  } else if (al_is_pair(al_head(xs)) && al_truthy(xa_str_in_list_p(e, al_head(xs)))) {
    return true;
  } else {
    return xa_tref_meta_arg_names_p(e, al_tail(xs));
  }
}

/// Validates the optional 7th element of a `__xa_impl_meta2` record (slot 4 type variables `ivs`).
[[nodiscard]] AlVal xa_tref_valid_impl_slot_p(auto m, auto ivs) {
  if (al_equal(xa_list_len(m), int64_t{6})) {
    return true;
  } else {
    const auto s = al_nth(int64_t{6}, m);
    return al_and(
      al_is_pair(s),
      [&]() -> AlVal {
        return al_and(
          xa_asm_proper_list_p(s),
          [&]() -> AlVal {
            return al_and(
              al_equal(xa_list_len(s), int64_t{4}),
              [&]() -> AlVal {
                return al_and(
                  xa_tref_eff_kw_p(al_head(s)),
                  [&]() -> AlVal {
                    return al_and(
                      xa_asm_proper_list_p(al_nth(int64_t{1}, s)),
                      [&]() -> AlVal {
                        return al_and(
                          xa_tref_meta_eps_p(al_nth(int64_t{1}, s), nullptr),
                          [&]() -> AlVal {
                            return al_and(
                              al_is_null(xa_tref_any_in_p(al_nth(int64_t{1}, s), ivs)),
                              [&]() -> AlVal {
                                return al_and(
                                  (al_is_pair(al_nth(int64_t{1}, s)) || al_is_pair(al_nth(int64_t{2}, s))),
                                  [&]() -> AlVal {
                                    return al_and(
                                      xa_asm_proper_list_p(al_nth(int64_t{2}, s)),
                                      [&]() -> AlVal {
                                        return al_and(
                                          xa_tref_meta_eargs_p(al_nth(int64_t{2}, s), al_nth(int64_t{1}, s)),
                                          [&]() -> AlVal {
                                            return al_and(
                                              xa_asm_proper_list_p(al_nth(int64_t{3}, s)),
                                              [&]() -> AlVal {
                                                return al_and(
                                                  xa_tref_meta_wcons_p(al_nth(int64_t{3}, s), al_nth(int64_t{1}, s), ivs),
                                                  [&]() -> AlVal {
                                                    return xa_tref_meta_det_p(al_nth(int64_t{1}, s), al_nth(int64_t{3}, s));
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

/// Tests whether every published constraint of a list is well formed.
[[nodiscard]] AlVal xa_tref_meta_wcons_p(auto cs, auto eps, auto ivs) {
  if (al_is_null(cs)) {
    return true;
  } else if (al_is_null(al_is_pair(cs))) {
    return nullptr;
  } else if (al_truthy(xa_tref_meta_wcon_p(al_head(cs), eps, ivs))) {
    return xa_tref_meta_wcons_p(al_tail(cs), eps, ivs);
  } else {
    return nullptr;
  }
}

/// Tests whether any string of a list is in another.
[[nodiscard]] AlVal xa_tref_any_in_p(auto xs, auto ys) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_truthy(xa_str_in_list_p(al_head(xs), ys))) {
    return true;
  } else {
    return xa_tref_any_in_p(al_tail(xs), ys);
  }
}

/// Tests whether slot 4 of an impl record names no effect parameter and no keyword.
[[nodiscard]] AlVal xa_tref_ivars_clean_p(auto es) {
  if (al_is_null(al_is_pair(es))) {
    return true;
  } else if (al_is_pair(al_head(es)) &&
    al_is_str(al_head(al_head(es))) &&
    (al_len(al_head(al_head(es))) > int64_t{0}) &&
    al_is_null(al_equal(al_at_c<0>(al_head(al_head(es))), int64_t{33})) &&
    al_is_null(al_equal(al_at_c<0>(al_head(al_head(es))), int64_t{58}))) {
    return xa_tref_ivars_clean_p(al_tail(es));
  } else {
    return nullptr;
  }
}

/// Normal-form set of one published effect argument.
[[nodiscard]] AlVal xa_tref_unpub_set(auto e) {
  if (al_is_str(e)) {
    return al_list(e);
  } else {
    return xa_tref_norm(e, nullptr);
  }
}

/// Normal-form sets of published effect arguments.
[[nodiscard]] AlVal xa_tref_unpub_sets(auto es, auto acc) {
  if (al_is_null(al_is_pair(es))) {
    return al_reverse(acc);
  } else {
    return xa_tref_unpub_sets(al_tail(es), al_cons(xa_tref_unpub_set(al_head(es)), acc));
  }
}

/// Internal constraint `(trait (type-sym ...) (set ...))` of a published one.
[[nodiscard]] AlVal xa_tref_unpub_wcon(auto c) {
  return xa_tref_unpub_wcon_loop(al_tail(c), al_head(c), nullptr, nullptr);
}

/// Argument walk of `xa-tref-unpub-wcon`.
[[nodiscard]] AlVal xa_tref_unpub_wcon_loop(auto xs, auto tlow, auto tys, auto sets) {
  if (al_is_null(xs)) {
    return al_list(tlow, al_reverse(tys), al_reverse(sets));
  } else if (al_is_str(al_head(xs)) && al_equal(al_at_c<0>(al_head(xs)), int64_t{40})) {
    return xa_tref_unpub_wcon_loop(
      al_tail(xs),
      tlow,
      al_cons(xa_tref_read_type(al_head(xs)), tys),
      sets
    );
  } else if (al_is_str(al_head(xs)) && al_is_null(al_equal(al_at_c<0>(al_head(xs)), int64_t{33}))) {
    return xa_tref_unpub_wcon_loop(al_tail(xs), tlow, al_cons(al_sym(al_head(xs)), tys), sets);
  } else {
    return xa_tref_unpub_wcon_loop(
      al_tail(xs),
      tlow,
      tys,
      al_cons(xa_tref_unpub_set(al_head(xs)), sets)
    );
  }
}

/// Internal constraints of a published constraint list.
[[nodiscard]] AlVal xa_tref_unpub_wcons(auto cs, auto acc) {
  if (al_is_null(al_is_pair(cs))) {
    return al_reverse(acc);
  } else {
    return xa_tref_unpub_wcons(al_tail(cs), al_cons(xa_tref_unpub_wcon(al_head(cs)), acc));
  }
}

/// Seeds a sibling impl's effect record from its meta2 slot 6 (absent: every effect parameter pure).
[[nodiscard]] AlVal xa_tref_seed_impl(auto f, auto tlow, auto trec, auto pats, auto tys, auto ctx) {
  const auto s = xa_nth_safe(int64_t{6}, f);
  const auto n = xa_list_len(xa_tref_trec_eps(trec));
  if (al_is_null(al_is_pair(s)) || al_equal(n, int64_t{0})) {
    return ctx;
  } else if (al_is_pair(al_nth(int64_t{4}, f))) {
    return xa_avl_put(
      al_cat("pe:", xa_tr_k2(tlow, xa_trmp_patterns_comp(pats, nullptr))),
      al_list(
        al_nth(int64_t{1}, s),
        xa_tref_pad(xa_tref_unpub_sets(al_nth(int64_t{2}, s), nullptr), n, nullptr),
        xa_tref_unpub_wcons(al_nth(int64_t{3}, s), nullptr)
      ),
      ctx
    );
  } else {
    return xa_avl_put(
      al_cat("ie:", xa_tr_k2(tlow, xa_trmp_tuple_ident(tys))),
      xa_tref_pad(xa_tref_unpub_sets(al_nth(int64_t{2}, s), nullptr), n, nullptr),
      ctx
    );
  }
}

/// Reads a published compound constraint type argument back into a type datum (nil when it does not parse).
[[nodiscard]] AlVal xa_tref_read_type(auto s) {
  const auto fs = xa_std_parse_lisp(s);
  if (al_is_pair(fs)) {
    return al_head(fs);
  } else {
    return nullptr;
  }
}

/// Interface-wide Wave-T18 marker rule: interface items carrying a 9-element `__xa_trait_meta2` or 7-element
/// `__xa_impl_meta2` record must also carry `(__xa_xif_feat "t18")` (a pre-Wave-T18 producer never writes one).
[[nodiscard]] AlVal xa_tref_chk_items_t18(auto items, auto need, auto have) {
  if (al_is_null(al_is_pair(items))) {
    if (al_truthy(need) && al_is_null(have)) {
      throw std::runtime_error(al_str("Malformed XAO interface meta item"));
    } else {
      return true;
    }
  } else {
    const auto it = al_head(items);
    const auto m = al_if((al_truthy(xa_xif_item_kind_p(it, "xif-meta")) && al_is_pair(al_tail(it))), [&]() { return al_nth(int64_t{1}, it); }, [&]() { return nullptr; });
    return xa_tref_chk_items_t18(
      al_tail(items),
      al_or(need, [&]() -> AlVal { return xa_tref_meta_eff_p(m); }),
      al_or(
        have,
        [&]() -> AlVal {
          return al_and(
            xa_trdyn_head_p(m, "__xa_xif_feat"),
            [&]() -> AlVal {
              return al_equal(al_tail(m), al_list("t18"));
            }
          );
        }
      )
    );
  }
}

/// Effect arguments a trait's `:super` entries pass, `((super-low E ...) ...)` (entries without any omitted): each
/// argument is a capability set or one of the declaring trait's effect parameters, at most the supertrait's own
/// effect parameter count. A missing trailing argument is `!pure`.
[[nodiscard]] AlVal xa_tref_super_effs(auto es, auto eps, auto disp, auto ctx, auto acc) {
  if (al_is_null(al_is_pair(es))) {
    return al_reverse(acc);
  } else {
    const auto e = al_head(es);
    const auto effs = al_if((al_is_pair(e) && al_is_pair(al_tail(e))), [&]() { return al_tail(xa_tref_split_args(al_tail(e))); }, [&]() { return nullptr; });
    if (al_is_null(effs)) {
      return xa_tref_super_effs(al_tail(es), eps, disp, ctx, acc);
    } else {
      const auto slow = al_string_downcase(al_str(al_head(e)));
      const auto srec = xa_trmp_trec(slow, ctx);
      [[maybe_unused]] const auto _n = [&]() -> AlVal {
        if (xa_list_len(effs) > xa_list_len(xa_tref_trec_eps(srec))) {
          throw std::runtime_error(al_str(xa_ffi_join_strs(
        al_list(
          "Trait error: supertrait ",
          slow,
          " of trait ",
          al_string_downcase(disp),
          " gives more effect arguments than trait ",
          slow,
          " declares"
        ),
        ""
      )));
        } else {
          return true;
        }
      }();
      [[maybe_unused]] const auto _v = xa_tref_chk_super_args(effs, eps, disp);
      return xa_tref_super_effs(al_tail(es), eps, disp, ctx, al_cons(al_cons(slow, effs), acc));
    }
  }
}

/// Fails unless every supertrait effect argument names only capabilities and the declaring trait's parameters.
[[nodiscard]] AlVal xa_tref_chk_super_args(auto effs, auto eps, auto disp) {
  if (al_is_null(effs)) {
    return true;
  } else if (al_is_null(xa_tref_effarg_p(al_head(effs)))) {
    throw std::runtime_error(al_str(al_cat("Trait error: malformed supertrait effect argument in trait ", al_string_downcase(disp))));
  } else if (al_is_null(xa_tref_eff_ok_all_p(
    al_if(al_is_pair(al_head(effs)), [&]() { return al_head(effs); }, [&]() { return al_list(al_head(effs)); }),
    eps
  ))) {
    throw std::runtime_error(al_str(al_cat("Trait error: supertrait effect argument names an undeclared effect variable in trait ", al_string_downcase(disp))));
  } else {
    return xa_tref_chk_super_args(al_tail(effs), eps, disp);
  }
}

/// Tests whether every token of an effect list is a capability, `!pure` or one of `eps`.
[[nodiscard]] AlVal xa_tref_eff_ok_all_p(auto xs, auto eps) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_truthy(xa_tref_eff_ok_p(al_string_downcase(al_str(al_head(xs))), eps))) {
    return xa_tref_eff_ok_all_p(al_tail(xs), eps);
  } else {
    return nullptr;
  }
}

/// The trait effect slot `(eps variances)` extended with its supertrait effect arguments: a parameter passed to
/// a supertrait becomes invariant (its variance there is the supertrait's, composed conservatively).
[[nodiscard]] AlVal xa_tref_with_super_effs(auto eff, auto seffs) {
  if (al_is_null(eff) || al_is_null(seffs)) {
    return eff;
  } else {
    return al_list(
      al_head(eff),
      xa_tref_inv_mapped(al_head(eff), al_nth(int64_t{1}, eff), seffs, nullptr),
      seffs
    );
  }
}

/// Variances with every parameter a supertrait entry mentions set to `inv`.
[[nodiscard]] AlVal xa_tref_inv_mapped(auto eps, auto vars, auto seffs, auto acc) {
  if (al_is_null(eps) || al_is_null(vars)) {
    return al_reverse(acc);
  } else {
    return xa_tref_inv_mapped(
      al_tail(eps),
      al_tail(vars),
      seffs,
      al_cons(al_if(al_truthy(xa_tref_seffs_mention_p(seffs, al_string_downcase(al_str(al_head(eps))))), [&]() { return "inv"; }, [&]() { return al_head(vars); }), acc)
    );
  }
}

/// Tests whether any supertrait effect argument mentions one parameter name.
[[nodiscard]] AlVal xa_tref_seffs_mention_p(auto seffs, auto nm) {
  if (al_is_null(seffs)) {
    return nullptr;
  } else if (al_truthy(xa_tref_mentions_name_p(al_tail(al_head(seffs)), nm))) {
    return true;
  } else {
    return xa_tref_seffs_mention_p(al_tail(seffs), nm);
  }
}

/// Tests whether a datum mentions a bang symbol or string spelled `nm`.
[[nodiscard]] AlVal xa_tref_mentions_name_p(auto x, auto nm) {
  return xa_str_in_list_p(nm, xa_tref_evar_syms(al_list(x), nullptr));
}

/// Supertrait effect arguments a trait record carries, `((super-low E ...) ...)`.
[[nodiscard]] AlVal xa_tref_trec_seffs(auto trec) {
  const auto s = xa_tref_trec_eff(trec);
  if (al_is_pair(s) && al_is_pair(al_tail(s))) {
    return xa_nth_safe(int64_t{2}, s);
  } else {
    return nullptr;
  }
}

/// Sets of a supertrait `tlow` at `keys` derived from an in-scope constraint on one of its subtraits (rule 15): the
/// subtrait's constraint sets substituted into the effect arguments its `:super` entry passes; `'none` when no
/// in-scope constraint reaches it.
[[nodiscard]] AlVal xa_tref_super_scope(auto tlow, auto keys, auto econs, auto all, auto ctx) {
  if (al_is_null(econs)) {
    return al_sym("none");
  } else {
    const auto w = al_head(econs);
    const auto trec = xa_trmp_trec(al_head(w), ctx);
    const auto hit = al_if(al_is_null(trec), [&]() { return nullptr; }, [&]() { return xa_air_h2l_trap_find(tlow, xa_tref_trec_seffs(trec)); });
    const auto srec = al_if(al_truthy(hit), [&]() { return xa_trmp_trec(tlow, ctx); }, [&]() { return nullptr; });
    const auto ok = al_and(
      hit,
      [&]() -> AlVal {
        return al_and(
          srec,
          [&]() -> AlVal {
            return al_equal(keys, xa_trmp_keys(al_nth(int64_t{1}, w), nullptr));
          }
        );
      }
    );
    if (al_truthy(ok)) {
      const auto sigma = xa_tref_mk_sigma(xa_tref_trec_eps(trec), al_nth(int64_t{2}, w), nullptr);
      return xa_tref_pad(
        xa_tref_effarg_sets_s(al_tail(hit), sigma, nullptr),
        xa_list_len(xa_tref_trec_eps(srec)),
        nullptr
      );
    } else {
      return xa_tref_super_scope(tlow, keys, al_tail(econs), all, ctx);
    }
  }
}

/// Normal-form sets of raw effect arguments under `sigma`.
[[nodiscard]] AlVal xa_tref_effarg_sets_s(auto es, auto sigma, auto acc) {
  if (al_is_null(es)) {
    return al_reverse(acc);
  } else {
    return xa_tref_effarg_sets_s(
      al_tail(es),
      sigma,
      al_cons(xa_tref_norm(
        al_if(al_is_pair(al_head(es)), [&]() { return al_head(es); }, [&]() { return al_list(al_head(es)); }),
        sigma
      ), acc)
    );
  }
}

