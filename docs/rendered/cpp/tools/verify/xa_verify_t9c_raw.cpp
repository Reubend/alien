// [Alien pure view (cpp) | 51 fns, 0 structs | 0 effectful]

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
template <typename M, typename K, typename D> inline auto al_map_get_or(const M& m, const K& k, const D& d) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {
    auto it = m.find(static_cast<typename DM::key_type>(k));
    return it != m.end() ? it->second : static_cast<typename DM::mapped_type>(d);
  } else if constexpr (std::is_same_v<DM, AlVal>) {
    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_map_get_or(*mp, k, d);
    return AlVal(d);
  } else { (void)m; (void)k; return AlVal(d); }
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
template <typename M, typename K> inline auto al_del(const M& m, const K& k) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {
    DM r = m; r.erase(static_cast<typename DM::key_type>(k)); return r;
  } else if constexpr (std::is_same_v<DM, AlVal>) {
    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_del(*mp, k);
    return AlMap{};
  } else { (void)m; (void)k; return AlMap{}; }
}
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}

[[nodiscard]] AlVal xan_t9c_dynamic_ann_p(auto ann);
[[nodiscard]] AlVal xan_t9c_mixed_join_p(auto arg, auto tvenv, auto gt);
[[nodiscard]] AlVal xan_t9c_raw_check_expr(auto e, auto tvenv, auto locs, auto xenv, auto xctx, auto gtvs, auto gt, auto ctx);
[[nodiscard]] AlVal xan_t9c_check_ret_tv(auto e, auto rkind, auto tvenv, auto cenv, auto locs, auto gtvs, auto gt, auto ctx);

/// Declared parameter-type lists of plain defs and struct/data operations, keyed by lowercase name.
[[nodiscard]] AlVal xan_t9c_gt_pmap(auto gt) {
  return al_at_c<10>(gt);
}

/// Insert every symbol in `syms` (lowercased) into map `acc` mapped to `val`.
[[nodiscard]] AlVal xan_t9c_put_sym_keys(auto syms, auto val, auto acc) {
  if (!al_is_pair(syms)) {
    return acc;
  } else {
    return xan_t9c_put_sym_keys(al_tail(syms), val, al_put(acc, xan_t9c_lc(al_head(syms)), val));
  }
}

/// True when any element of `xs` satisfies `xan-t9c-dynamic-ann-p`.
[[nodiscard]] AlVal xan_t9c_any_list_p(auto xs) {
  if (!al_is_pair(xs)) {
    return nullptr;
  } else if (al_truthy(xan_t9c_dynamic_ann_p(al_head(xs)))) {
    return true;
  } else {
    return xan_t9c_any_list_p(al_tail(xs));
  }
}

/// Identifies dynamic slots for the tag-only fallback. xat9-audit checks structural compatibility first.
[[nodiscard]] AlVal xan_t9c_dynamic_ann_p(auto ann) {
  if (al_is_sym(ann) && (!al_is_null(ann)) && al_equal(xan_t9c_lc(ann), "any")) {
    return true;
  } else if (!(al_is_pair(ann) &&
    al_truthy(xan_proper_list_p(ann)) &&
    al_is_sym(al_head(ann)) &&
    (!al_is_null(al_head(ann))))) {
    return nullptr;
  } else {
    const auto h = xan_t9c_lc(al_head(ann));
    const auto n = xan_proper_list_len(ann);
    if ((n == int64_t{2}) &&
      (al_equal(h, "list") || al_equal(h, "vec") || al_equal(h, "pvec") || al_equal(h, "?"))) {
      return xan_t9c_dynamic_ann_p(al_nth(int64_t{1}, ann));
    } else if ((n == int64_t{3}) && al_equal(h, "vec") && al_is_int(al_nth(int64_t{2}, ann))) {
      return xan_t9c_dynamic_ann_p(al_nth(int64_t{1}, ann));
    } else if ((n == int64_t{3}) && (al_equal(h, "pair") || al_equal(h, "map"))) {
      return al_and(
        xan_t9c_dynamic_ann_p(al_nth(int64_t{1}, ann)),
        [&]() -> AlVal {
          return xan_t9c_dynamic_ann_p(al_nth(int64_t{2}, ann));
        }
      );
    } else if ((n >= int64_t{3}) && (al_equal(h, "fn") || al_equal(h, "function"))) {
      return xan_t9c_dynamic_ann_p(al_nth(int64_t{2}, ann));
    } else if (al_equal(h, "or")) {
      return xan_t9c_any_list_p(al_tail(ann));
    } else {
      return nullptr;
    }
  }
}

/// True when every caller type variable in `tvs` appears in `allowed`.
[[nodiscard]] AlVal xan_t9c_tvs_subset_p(auto tvs, auto allowed) {
  if (al_is_null(tvs)) {
    return true;
  } else if (!(al_truthy(xan_type_member_p(al_head(tvs), allowed)))) {
    return nullptr;
  } else {
    return xan_t9c_tvs_subset_p(al_tail(tvs), allowed);
  }
}

/// Lowercase name list of type-variable symbols `gtvs`.
[[nodiscard]] AlVal xan_t9c_tvs_lc(auto gtvs, auto acc) {
  if (!al_is_pair(gtvs)) {
    return acc;
  } else {
    return xan_t9c_tvs_lc(al_tail(gtvs), al_cons(xan_t9c_lc(al_head(gtvs)), acc));
  }
}

/// True when symbol `s` matches one of the type-variable symbols in `gtvs` (case-insensitively).
[[nodiscard]] AlVal xan_t9c_sym_mem_lc_p(auto s, auto gtvs) {
  return xan_type_member_p(xan_t9c_lc(s), xan_t9c_tvs_lc(gtvs, nullptr));
}

/// Checks a list of join-branch expressions `es`, returning `t` if they mix a caller-TV branch with a non-nil concrete branch.
[[nodiscard]] AlVal xan_t9c_mixed_arms_p(auto es, auto tvenv, auto gt, auto has_tv, auto has_conc) {
  if (al_truthy(has_tv) && al_truthy(has_conc)) {
    return true;
  } else if (!al_is_pair(es)) {
    return nullptr;
  } else {
    const auto arm = al_head(es);
    if (al_truthy(xan_t9c_mixed_join_p(arm, tvenv, gt))) {
      return true;
    } else {
      const auto tvs = xan_t9c_tvs_of(arm, tvenv, gt);
      const auto nt = al_or(has_tv, [&]() -> AlVal { return (!al_is_null(tvs)); });
      const auto nc = al_or(has_conc, [&]() -> AlVal { return (al_is_null(tvs) && (!al_is_null(arm))); });
      return xan_t9c_mixed_arms_p(al_tail(es), tvenv, gt, nt, nc);
    }
  }
}

/// Extracts result expressions from `cond` clauses for gradual-join and return checks.
[[nodiscard]] AlVal xan_t9c_cond_results(auto cls, auto acc) {
  if (!al_is_pair(cls)) {
    return al_reverse(acc);
  } else {
    const auto c = al_head(cls);
    const auto r = al_if((al_is_pair(c) && al_truthy(xan_proper_list_p(c))), [&]() { return xan_t9c_last_expr(c); }, [&]() { return nullptr; });
    return xan_t9c_cond_results(
      al_tail(cls),
      al_if(al_is_pair(c), [&]() { return al_cons(r, acc); }, [&]() { return acc; })
    );
  }
}

/// Extracts body result expressions from `case` clauses for gradual-join and return checks.
[[nodiscard]] AlVal xan_t9c_case_results(auto cls, auto acc) {
  if (!al_is_pair(cls)) {
    return al_reverse(acc);
  } else {
    const auto c = al_head(cls);
    const auto r = al_if((al_is_pair(c) && al_truthy(xan_proper_list_p(c)) && al_is_pair(al_tail(c))), [&]() { return xan_t9c_last_expr(al_tail(c)); }, [&]() { return nullptr; });
    return xan_t9c_case_results(
      al_tail(cls),
      al_if((al_is_pair(c) && al_is_pair(al_tail(c))), [&]() { return al_cons(r, acc); }, [&]() { return acc; })
    );
  }
}

/// Detects a gradual match join using each arm's own pattern bindings.
[[nodiscard]] AlVal xan_t9c_mixed_match_p(auto cls, auto stags, auto tvenv, auto gt, auto has_tv, auto has_conc) {
  if (al_truthy(has_tv) && al_truthy(has_conc)) {
    return true;
  } else if (!al_is_pair(cls)) {
    return nullptr;
  } else {
    const auto c = al_head(cls);
    if (!(al_is_pair(c) && al_is_pair(al_tail(c)))) {
      return xan_t9c_mixed_match_p(al_tail(cls), stags, tvenv, gt, has_tv, has_conc);
    } else {
      const auto ntv = xan_t9c_tag_pat(al_head(c), stags, tvenv);
      const auto r = xan_t9c_last_expr(al_tail(c));
      const auto tagged = (!(al_is_null(xan_t9c_tvs_of(r, ntv, gt))));
      return al_or(
        xan_t9c_mixed_join_p(r, ntv, gt),
        [&]() -> AlVal {
          return xan_t9c_mixed_match_p(
            al_tail(cls),
            stags,
            tvenv,
            gt,
            al_or(has_tv, [&]() -> AlVal { return tagged; }),
            al_or(has_conc, [&]() -> AlVal { return (!al_truthy(tagged)); })
          );
        }
      );
    }
  }
}

/// True when a `cond` clause list includes a `t`, `else`, or `otherwise` catch-all arm.
[[nodiscard]] AlVal xan_t9c_cond_has_def_p(auto cls) {
  if (!al_is_pair(cls)) {
    return nullptr;
  } else {
    const auto c = al_head(cls);
    if (al_is_pair(c) &&
      al_is_sym(al_head(c)) &&
      (al_eq(al_head(c), true) ||
        al_eq(al_head(c), al_sym("else")) ||
        al_eq(al_head(c), al_sym("otherwise")))) {
      return true;
    } else {
      return xan_t9c_cond_has_def_p(al_tail(cls));
    }
  }
}

/// True when a `case` clause list includes an `else` or `t` default arm with a body.
[[nodiscard]] AlVal xan_t9c_case_has_def_p(auto cls) {
  if (!al_is_pair(cls)) {
    return nullptr;
  } else {
    const auto c = al_head(cls);
    if (al_is_pair(c) &&
      al_is_pair(al_tail(c)) &&
      al_is_sym(al_head(c)) &&
      (al_eq(al_head(c), al_sym("else")) || al_eq(al_head(c), true))) {
      return true;
    } else {
      return xan_t9c_case_has_def_p(al_tail(cls));
    }
  }
}

/// True when expanded parameter annotation `epty` is a function type or nullable function type.
[[nodiscard]] AlVal xan_t9c_fn_slot_p(auto epty) {
  return al_or(
    xat9_fn_type_p(epty),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(epty),
        [&]() -> AlVal {
          return al_and(
            al_eq(al_head(epty), al_sym("?")),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(al_tail(epty)),
                [&]() -> AlVal {
                  return xat9_fn_type_p(al_head(al_tail(epty)));
                }
              );
            }
          );
        }
      );
    }
  );
}

/// True when `arg` is a gradual join that the compiler accepts at `epty` (never a tail-lambda join at a fn slot).
[[nodiscard]] AlVal xan_t9c_arg_mixed_ok_p(auto epty, auto arg, auto tvenv, auto gt) {
  return al_and(
    xan_t9c_mixed_join_p(arg, tvenv, gt),
    [&]() -> AlVal {
      return (!(al_truthy(xan_t9c_fn_slot_p(epty)) && al_truthy(xat9_tail_lambda_p(arg))));
    }
  );
}

/// True when `xat9-type` infers a definite, caller-TV-free type for `e` under `xenv`.
[[nodiscard]] AlVal xan_t9c_gradual_p(auto e, auto xenv, auto xctx) {
  return xat9_gradual_free_p(e, xenv, al_at_c<1>(xctx), al_at_c<0>(xctx));
}

/// True when `arg` is a gradual-join form (`if`, `cond`, `case`, `or`, nested `if`, or wrapper) mixing a caller-TV
/// branch with a non-nil concrete branch, so the compiler infers `any` at a plain callee parameter.
[[nodiscard]] AlVal xan_t9c_mixed_join_p(auto arg, auto tvenv, auto gt) {
  if (!(al_is_pair(arg) &&
    al_truthy(xan_proper_list_p(arg)) &&
    al_is_sym(al_head(arg)) &&
    (!al_is_null(al_head(arg))))) {
    return nullptr;
  } else {
    const auto hn = xan_t9c_lc(al_head(arg));
    const auto n = xan_proper_list_len(arg);
    if (al_equal(hn, "if") && (n == int64_t{4})) {
      const auto a = al_nth(int64_t{2}, arg);
      const auto b = al_nth(int64_t{3}, arg);
      if (al_is_null(a) || al_is_null(b)) {
        return (!(al_is_null(xan_t9c_tvs_of(al_or(a, [&]() -> AlVal { return b; }), tvenv, gt))));
      } else {
        return xan_t9c_mixed_arms_p(al_list(a, b), tvenv, gt, nullptr, nullptr);
      }
    } else if (al_equal(hn, "cond")) {
      return al_or(
        (!al_truthy(xan_t9c_cond_has_def_p(al_tail(arg)))),
        [&]() -> AlVal {
          return xan_t9c_mixed_arms_p(
            xan_t9c_cond_results(al_tail(arg), nullptr),
            tvenv,
            gt,
            nullptr,
            nullptr
          );
        }
      );
    } else if (al_equal(hn, "case") && (n >= int64_t{2})) {
      return al_or(
        (!al_truthy(xan_t9c_case_has_def_p(al_tail(al_tail(arg))))),
        [&]() -> AlVal {
          return xan_t9c_mixed_arms_p(
            xan_t9c_case_results(al_tail(al_tail(arg)), nullptr),
            tvenv,
            gt,
            nullptr,
            nullptr
          );
        }
      );
    } else if (al_equal(hn, "match") && (n >= int64_t{2})) {
      return xan_t9c_mixed_match_p(
        al_tail(al_tail(arg)),
        xan_t9c_tvs_of(al_head(al_tail(arg)), tvenv, gt),
        tvenv,
        gt,
        nullptr,
        nullptr
      );
    } else if (al_equal(hn, "or")) {
      return xan_t9c_mixed_arms_p(al_tail(arg), tvenv, gt, nullptr, nullptr);
    } else if ((al_equal(hn, "progn") || al_equal(hn, "with-arena")) && al_is_pair(al_tail(arg))) {
      return xan_t9c_mixed_join_p(xan_t9c_last_expr(al_tail(arg)), tvenv, gt);
    } else if ((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) &&
      (n >= int64_t{3}) &&
      al_truthy(xan_proper_list_p(al_head(al_tail(arg))))) {
      return xan_t9c_mixed_join_p(
        xan_t9c_last_expr(al_tail(al_tail(arg))),
        xan_t9c_tvs_binds(al_head(al_tail(arg)), al_equal(hn, "let*"), tvenv, tvenv, gt),
        gt
      );
    } else {
      return nullptr;
    }
  }
}

/// Builtins whose operands require a concrete numeric or string type and reject a caller type variable.
[[nodiscard]] AlVal xan_t9c_operand_op_p(auto hlc) {
  return al_or(
    al_equal(hlc, "fx+"),
    [&]() -> AlVal {
      return al_or(
        al_equal(hlc, "fx-"),
        [&]() -> AlVal {
          return al_or(
            al_equal(hlc, "fx*"),
            [&]() -> AlVal {
              return al_or(
                al_equal(hlc, "fxand"),
                [&]() -> AlVal {
                  return al_or(
                    al_equal(hlc, "fxor"),
                    [&]() -> AlVal {
                      return al_or(
                        al_equal(hlc, "fxxor"),
                        [&]() -> AlVal {
                          return al_or(
                            al_equal(hlc, "fxshl"),
                            [&]() -> AlVal {
                              return al_or(
                                al_equal(hlc, "fxshr"),
                                [&]() -> AlVal {
                                  return al_or(
                                    al_equal(hlc, "fx="),
                                    [&]() -> AlVal {
                                      return al_or(
                                        al_equal(hlc, "fx<"),
                                        [&]() -> AlVal {
                                          return al_or(
                                            al_equal(hlc, "fx>"),
                                            [&]() -> AlVal {
                                              return al_or(
                                                al_equal(hlc, "fx<="),
                                                [&]() -> AlVal {
                                                  return al_or(
                                                    al_equal(hlc, "fx>="),
                                                    [&]() -> AlVal {
                                                      return al_or(
                                                        al_equal(hlc, "+"),
                                                        [&]() -> AlVal {
                                                          return al_or(
                                                            al_equal(hlc, "-"),
                                                            [&]() -> AlVal {
                                                              return al_or(
                                                                al_equal(hlc, "*"),
                                                                [&]() -> AlVal {
                                                                  return al_or(
                                                                    al_equal(hlc, "<"),
                                                                    [&]() -> AlVal {
                                                                      return al_or(
                                                                        al_equal(hlc, ">"),
                                                                        [&]() -> AlVal {
                                                                          return al_or(
                                                                            al_equal(hlc, "<="),
                                                                            [&]() -> AlVal {
                                                                              return al_or(
                                                                                al_equal(hlc, ">="),
                                                                                [&]() -> AlVal {
                                                                                  return al_or(
                                                                                    al_equal(hlc, "cat"),
                                                                                    [&]() -> AlVal {
                                                                                      return al_or(
                                                                                        al_equal(hlc, "string-append"),
                                                                                        [&]() -> AlVal {
                                                                                          return al_or(al_equal(hlc, "string-length"), [&]() -> AlVal { return xat9_numeric_op_p(hlc); });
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

/// Parameter-type list of one plain def or struct/data field list, preserving each declared type (or nil if untyped).
[[nodiscard]] AlVal xan_t9c_pmap_params(auto ps, auto acc) {
  if (!al_is_pair(ps)) {
    return al_reverse(acc);
  } else {
    return xan_t9c_pmap_params(al_tail(ps), al_cons(xan_t9c_param_type(al_head(ps)), acc));
  }
}

/// Record struct constructor/accessor/updater parameter types into `acc`.
[[nodiscard]] AlVal xan_t9c_pmap_sfields(auto nlc, auto self, auto fs, auto acc) {
  if (!al_is_pair(fs)) {
    return acc;
  } else {
    const auto fd = al_head(fs);
    const auto ok = (al_is_pair(fd) &&
      al_is_pair(al_tail(fd)) &&
      al_is_sym(al_head(fd)) &&
      (!al_is_null(al_head(fd))));
    const auto fnm = al_if(al_truthy(ok), [&]() { return xan_t9c_lc(al_head(fd)); }, [&]() { return ""; });
    return xan_t9c_pmap_sfields(
      nlc,
      self,
      al_tail(fs),
      al_if((!al_truthy(ok)), [&]() { return acc; }, [&]() { return al_put(al_put(acc, al_cat(nlc, "-", fnm), al_list(self)), al_cat(nlc, "-with-", fnm), al_list(self, al_nth(int64_t{1}, fd))); })
    );
  }
}

/// Record data variant constructor and field-accessor parameter types into `acc`.
[[nodiscard]] AlVal xan_t9c_pmap_vfields(auto vlc, auto self, auto fs, auto acc) {
  if (!al_is_pair(fs)) {
    return acc;
  } else {
    const auto fd = al_head(fs);
    const auto ok = (al_is_pair(fd) &&
      al_is_pair(al_tail(fd)) &&
      al_is_sym(al_head(fd)) &&
      (!al_is_null(al_head(fd))));
    return xan_t9c_pmap_vfields(
      vlc,
      self,
      al_tail(fs),
      al_if((!al_truthy(ok)), [&]() { return acc; }, [&]() { return al_put(acc, al_cat(vlc, "-", xan_t9c_lc(al_head(fd))), al_list(self)); })
    );
  }
}

/// Walk all variants of a `data` declaration into the plain parameter-type table.
[[nodiscard]] AlVal xan_t9c_pmap_vars(auto self, auto vars, auto acc) {
  if (!al_is_pair(vars)) {
    return acc;
  } else {
    const auto v = al_head(vars);
    return xan_t9c_pmap_vars(
      self,
      al_tail(vars),
      [&]() -> AlVal {
        if (al_is_pair(v) && al_is_sym(al_head(v)) && (!al_is_null(al_head(v)))) {
          const auto vlc = xan_t9c_lc(al_head(v));
          return xan_t9c_pmap_vfields(
            vlc,
            self,
            al_tail(v),
            al_put(acc, vlc, xan_t9c_pmap_params(al_tail(v), nullptr))
          );
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Collect declared parameter-type lists of plain (non-parameterized) defs and struct/data operations (including
/// module-flattened `mod__make-S` constructors) so a generic body cannot pass a caller TV to a concrete parameter.
[[nodiscard]] AlVal xan_t9c_pmap(auto forms, auto acc) {
  if (!al_is_pair(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    const auto ok = al_and(
      al_is_pair(f),
      [&]() -> AlVal {
        return al_and(
          xan_proper_list_p(f),
          [&]() -> AlVal {
            return (al_is_sym(al_head(f)) && al_is_pair(al_tail(f)));
          }
        );
      }
    );
    const auto hd = al_if(al_truthy(ok), [&]() { return al_head(f); }, [&]() { return nullptr; });
    const auto hdr = al_if(al_truthy(ok), [&]() { return al_head(al_tail(f)); }, [&]() { return nullptr; });
    if (!al_truthy(ok)) {
      return xan_t9c_pmap(al_tail(forms), acc);
    } else if (al_truthy(xan_def_head_p(hd)) &&
      al_is_sym(hdr) &&
      (!al_is_null(hdr)) &&
      (!(al_eq(hdr, true))) &&
      (xan_proper_list_len(f) >= int64_t{4}) &&
      al_truthy(xan_proper_list_p(al_nth(int64_t{2}, f)))) {
      return xan_t9c_pmap(
        al_tail(forms),
        al_put(acc, xan_t9c_lc(hdr), xan_t9c_pmap_params(al_nth(int64_t{2}, f), nullptr))
      );
    } else if ((al_eq(hd, al_sym("struct")) || al_eq(hd, al_sym("defstruct"))) &&
      al_is_sym(hdr) &&
      (!al_is_null(hdr)) &&
      (!(al_eq(hdr, true)))) {
      const auto nlc = xan_t9c_lc(hdr);
      const auto fps = xan_t9c_pmap_params(al_tail(al_tail(f)), nullptr);
      return xan_t9c_pmap(
        al_tail(forms),
        xan_t9c_pmap_sfields(
          nlc,
          hdr,
          al_tail(al_tail(f)),
          xan_t9c_put_sym_keys(xan_struct_make_syms(hdr), fps, acc)
        )
      );
    } else if (al_eq(hd, al_sym("data")) && al_is_sym(hdr) && (!al_is_null(hdr)) && (!(al_eq(hdr, true)))) {
      return xan_t9c_pmap(al_tail(forms), xan_t9c_pmap_vars(hdr, al_tail(al_tail(f)), acc));
    } else {
      return xan_t9c_pmap(al_tail(forms), acc);
    }
  }
}

/// Record lowercase local binder names from parameter list `ps` into `locs`.
[[nodiscard]] AlVal xan_t9c_add_locals(auto ps, auto locs) {
  if (!al_is_pair(ps)) {
    return locs;
  } else {
    const auto p = al_head(ps);
    const auto nm = [&]() -> AlVal {
      if (al_is_pair(p) && al_is_sym(al_head(p)) && (!al_is_null(al_head(p)))) {
        return al_head(p);
      } else if (al_is_sym(p) && (!al_is_null(p))) {
        return p;
      } else {
        return nullptr;
      }
    }();
    return xan_t9c_add_locals(
      al_tail(ps),
      al_if(al_is_null(nm), [&]() { return locs; }, [&]() { return al_put(locs, xan_t9c_lc(nm), true); })
    );
  }
}

/// Record lowercase symbol names from pattern tree `pat` into `locs`.
[[nodiscard]] AlVal xan_t9c_add_pat_locals(auto pat, auto locs) {
  if (al_is_sym(pat) && (!al_is_null(pat)) && (!(al_eq(pat, true)))) {
    return al_put(locs, xan_t9c_lc(pat), true);
  } else if (al_is_pair(pat)) {
    return xan_t9c_add_pat_locals(al_tail(pat), xan_t9c_add_pat_locals(al_head(pat), locs));
  } else {
    return locs;
  }
}

/// Remove pattern variable names in `pat` from map `env`.
[[nodiscard]] AlVal xan_t9c_drop_pat_env(auto pat, auto env) {
  if (al_is_sym(pat) && (!al_is_null(pat)) && (!(al_eq(pat, true)))) {
    return al_del(env, xan_t9c_lc(pat));
  } else if (al_is_pair(pat)) {
    return xan_t9c_drop_pat_env(al_tail(pat), xan_t9c_drop_pat_env(al_head(pat), env));
  } else {
    return env;
  }
}

/// Check arguments of a call to a plain def/lambda/struct/data op against concrete params.
[[nodiscard]] AlVal xan_t9c_raw_check_pargs(auto hn, auto ps, auto args, auto tvenv, auto xenv, auto xctx, auto gt, auto ctx) {
  if (al_is_null(ps) || al_is_null(args)) {
    return al_cons(true, nullptr);
  } else {
    const auto epty = xat9_expand_ann(al_head(ps), al_at_c<11>(gt), AlMap{});
    if (al_eq(epty, al_sym("__xat9_budget_err"))) {
      return al_cons(nullptr, "Type alias expansion size limit exceeded");
    } else if ((!al_is_null(al_head(ps))) &&
      (!al_truthy(xan_t9c_dynamic_ann_p(epty))) &&
      (!(al_is_null(xan_t9c_tvs_of(al_head(args), tvenv, gt)))) &&
      (!(al_truthy(xat9_slot_ok_p(epty, al_head(args), xenv, al_at_c<0>(xctx))) &&
        (!(al_truthy(xan_t9c_fn_slot_p(epty)) && al_truthy(xat9_tail_lambda_p(al_head(args))))))) &&
      (!(al_truthy(xan_t9c_arg_mixed_ok_p(epty, al_head(args), tvenv, gt))))) {
      return al_cons(nullptr, al_cat("Unconstrained caller type variable passed to concrete parameter of ", al_cat(hn, al_cat(" in ", ctx))));
    } else {
      return xan_t9c_raw_check_pargs(hn, al_tail(ps), al_tail(args), tvenv, xenv, xctx, gt, ctx);
    }
  }
}

/// Reject any operand carrying a caller type variable at an operand-typed numeric or string builtin.
[[nodiscard]] AlVal xan_t9c_raw_check_op_args(auto hn, auto args, auto tvenv, auto xenv, auto xctx, auto gt, auto ctx) {
  if (al_is_null(args)) {
    return al_cons(true, nullptr);
  } else if ((!(al_is_null(xan_t9c_tvs_of(al_head(args), tvenv, gt)))) &&
    (!(al_truthy(xan_t9c_gradual_p(al_head(args), xenv, xctx))))) {
    return al_cons(nullptr, al_cat("Unconstrained caller type variable passed to ", al_cat(hn, al_cat(" in ", ctx))));
  } else {
    return xan_t9c_raw_check_op_args(hn, al_tail(args), tvenv, xenv, xctx, gt, ctx);
  }
}

/// Check typed binders of `bind` / `mv-let` against their producer values, refusing concrete relabeling.
[[nodiscard]] AlVal xan_t9c_raw_check_bind_ps(auto ps, auto vs, auto prod, auto ptvs, auto gtvs, auto tvenv, auto xenv, auto xctx, auto gt, auto ctx) {
  if (!al_is_pair(ps)) {
    return al_cons(true, nullptr);
  } else {
    const auto p = al_head(ps);
    const auto typed = al_and(
      al_is_pair(p),
      [&]() -> AlVal {
        return al_and(
          xan_proper_list_p(p),
          [&]() -> AlVal {
            return ((xan_proper_list_len(p) == int64_t{2}) && al_is_sym(al_head(p)));
          }
        );
      }
    );
    const auto dty = al_if(al_truthy(typed), [&]() { return xat9_expand_ann(al_nth(int64_t{1}, p), al_at_c<11>(gt), al_at_c<1>(xctx)); }, [&]() { return nullptr; });
    const auto vexpr = al_if(al_is_pair(vs), [&]() { return al_head(vs); }, [&]() { return prod; });
    const auto itvs = [&]() -> AlVal {
      if (al_is_null(vs)) {
        return ptvs;
      } else if (al_is_pair(vs)) {
        return xan_t9c_tvs_of(al_head(vs), tvenv, gt);
      } else {
        return nullptr;
      }
    }();
    if (al_eq(dty, al_sym("__xat9_budget_err"))) {
      return al_cons(nullptr, "Type alias expansion size limit exceeded");
    } else if (al_truthy(typed) &&
      (!al_truthy(xan_t9c_dynamic_ann_p(dty))) &&
      (!(al_truthy(xan_t9c_tvs_subset_p(itvs, xan_t9c_ty_tvs(dty, gtvs, nullptr))))) &&
      (!(al_truthy(xat9_slot_ok_p(dty, vexpr, xenv, al_at_c<0>(xctx))) &&
        (!(al_truthy(xan_t9c_fn_slot_p(dty)) && al_truthy(xat9_tail_lambda_p(vexpr))))))) {
      return al_cons(nullptr, al_cat("Unconstrained typed bind relabels caller type variable in ", ctx));
    } else {
      return xan_t9c_raw_check_bind_ps(
        al_tail(ps),
        al_if(al_is_pair(vs), [&]() { return al_tail(vs); }, [&]() { return nullptr; }),
        prod,
        ptvs,
        gtvs,
        tvenv,
        xenv,
        xctx,
        gt,
        ctx
      );
    }
  }
}

/// Walk raw (pre-substitution) let/let*/par-let bindings inside a constrained generic body, refusing typed binders
/// that relabel a caller type variable to an incompatible type.
[[nodiscard]] AlVal xan_t9c_raw_check_binds(auto bs, auto seq, auto itv, auto ctv, auto iloc, auto cloc, auto ix, auto cx, auto xctx, auto gtvs, auto gt, auto ctx) {
  if (al_is_null(bs)) {
    return al_cons(true, std::vector<AlVal>{ctv, cloc, cx});
  } else {
    const auto b = al_head(bs);
    const auto ut = al_if(al_truthy(seq), [&]() { return ctv; }, [&]() { return itv; });
    const auto ul = al_if(al_truthy(seq), [&]() { return cloc; }, [&]() { return iloc; });
    const auto ux = al_if(al_truthy(seq), [&]() { return cx; }, [&]() { return ix; });
    if (!(al_is_pair(b) && al_truthy(xan_proper_list_p(b)) && (xan_proper_list_len(b) == int64_t{2}))) {
      return xan_t9c_raw_check_binds(
        al_tail(bs),
        seq,
        itv,
        ctv,
        iloc,
        cloc,
        ix,
        cx,
        xctx,
        gtvs,
        gt,
        ctx
      );
    } else {
      const auto ir = xan_t9c_raw_check_expr(al_nth(int64_t{1}, b), ut, ul, ux, xctx, gtvs, gt, ctx);
      if (al_is_null(al_head(ir))) {
        return ir;
      } else {
        const auto bv = al_head(b);
        const auto typed = al_and(
          al_is_pair(bv),
          [&]() -> AlVal {
            return al_and(
              xan_proper_list_p(bv),
              [&]() -> AlVal {
                return ((xan_proper_list_len(bv) == int64_t{2}) && al_is_sym(al_head(bv)));
              }
            );
          }
        );
        const auto nm = al_if(al_truthy(typed), [&]() { return al_head(bv); }, [&]() { return bv; });
        const auto dty = al_if(al_truthy(typed), [&]() { return xat9_expand_ann(al_nth(int64_t{1}, bv), al_at_c<11>(gt), al_at_c<1>(xctx)); }, [&]() { return nullptr; });
        const auto itvs = xan_t9c_tvs_of(al_nth(int64_t{1}, b), ut, gt);
        if (al_eq(dty, al_sym("__xat9_budget_err"))) {
          return al_cons(nullptr, "Type alias expansion size limit exceeded");
        } else if (al_truthy(typed) &&
          (!al_truthy(xan_t9c_dynamic_ann_p(dty))) &&
          (!(al_truthy(xan_t9c_tvs_subset_p(itvs, xan_t9c_ty_tvs(dty, gtvs, nullptr))))) &&
          (!(al_truthy(xat9_slot_ok_p(dty, al_nth(int64_t{1}, b), ux, al_at_c<0>(xctx))) &&
            (!(al_truthy(xan_t9c_fn_slot_p(dty)) && al_truthy(xat9_tail_lambda_p(al_nth(int64_t{1}, b)))))))) {
          return al_cons(nullptr, al_cat("Unconstrained typed let binding relabels caller type variable in ", ctx));
        } else {
          const auto rty = xat9_type(al_nth(int64_t{1}, b), ux, al_at_c<0>(xctx));
          if (al_truthy(xat9_budget_err_msg(rty))) {
            return al_cons(nullptr, xat9_budget_err_msg(rty));
          } else {
            const auto ntv = [&]() -> AlVal {
              if (!al_is_sym(nm)) {
                return ctv;
              } else if (al_is_null(itvs)) {
                return al_del(ctv, xan_t9c_lc(nm));
              } else {
                return al_put(ctv, xan_t9c_lc(nm), itvs);
              }
            }();
            const auto nloc = al_if(al_is_sym(nm), [&]() { return al_put(cloc, xan_t9c_lc(nm), true); }, [&]() { return cloc; });
            const auto nx = xat9_let_bind_one(bv, rty, cx, al_at_c<0>(xctx), al_at_c<1>(xctx));
            return xan_t9c_raw_check_binds(
              al_tail(bs),
              seq,
              itv,
              ntv,
              iloc,
              nloc,
              ix,
              nx,
              xctx,
              gtvs,
              gt,
              ctx
            );
          }
        }
      }
    }
  }
}

/// Walk a list of raw expressions inside a constrained generic body.
[[nodiscard]] AlVal xan_t9c_raw_check_items(auto es, auto tvenv, auto locs, auto xenv, auto xctx, auto gtvs, auto gt, auto ctx) {
  if (al_is_null(es)) {
    return al_cons(true, nullptr);
  } else {
    const auto r = xan_t9c_raw_check_expr(al_head(es), tvenv, locs, xenv, xctx, gtvs, gt, ctx);
    if (al_is_null(al_head(r))) {
      return r;
    } else {
      return xan_t9c_raw_check_items(al_tail(es), tvenv, locs, xenv, xctx, gtvs, gt, ctx);
    }
  }
}

/// Walk raw match clauses inside a constrained generic body, tagging pattern binders with the scrutinee's TVs.
[[nodiscard]] AlVal xan_t9c_raw_check_match(auto cls, auto stags, auto sty, auto tvenv, auto locs, auto xenv, auto xctx, auto gtvs, auto gt, auto ctx) {
  if (al_is_null(cls)) {
    return al_cons(true, nullptr);
  } else {
    const auto c = al_head(cls);
    if (!(al_is_pair(c) && al_truthy(xan_proper_list_p(c)) && al_is_pair(al_tail(c)))) {
      return xan_t9c_raw_check_match(
        al_tail(cls),
        stags,
        sty,
        tvenv,
        locs,
        xenv,
        xctx,
        gtvs,
        gt,
        ctx
      );
    } else {
      const auto r = xan_t9c_raw_check_items(
        al_tail(c),
        xan_t9c_tag_pat(al_head(c), stags, tvenv),
        xan_t9c_add_pat_locals(al_head(c), locs),
        xat9_pattern_types(al_head(c), sty, xenv, al_at_c<0>(xctx)),
        xctx,
        gtvs,
        gt,
        ctx
      );
      if (al_is_null(al_head(r))) {
        return r;
      } else {
        return xan_t9c_raw_check_match(
          al_tail(cls),
          stags,
          sty,
          tvenv,
          locs,
          xenv,
          xctx,
          gtvs,
          gt,
          ctx
        );
      }
    }
  }
}

/// Walk raw case clauses inside a constrained generic body, skipping literal keys.
[[nodiscard]] AlVal xan_t9c_raw_check_case(auto cls, auto tvenv, auto locs, auto xenv, auto xctx, auto gtvs, auto gt, auto ctx) {
  if (al_is_null(cls)) {
    return al_cons(true, nullptr);
  } else {
    const auto c = al_head(cls);
    if (!(al_is_pair(c) && al_truthy(xan_proper_list_p(c)) && al_is_pair(al_tail(c)))) {
      return xan_t9c_raw_check_case(al_tail(cls), tvenv, locs, xenv, xctx, gtvs, gt, ctx);
    } else {
      const auto r = xan_t9c_raw_check_items(al_tail(c), tvenv, locs, xenv, xctx, gtvs, gt, ctx);
      if (al_is_null(al_head(r))) {
        return r;
      } else {
        return xan_t9c_raw_check_case(al_tail(cls), tvenv, locs, xenv, xctx, gtvs, gt, ctx);
      }
    }
  }
}

/// Walk raw cond clauses while threading flow narrowing into `xenv`.
[[nodiscard]] AlVal xan_t9c_raw_check_cond(auto cls, auto tvenv, auto locs, auto xenv, auto xctx, auto gtvs, auto gt, auto ctx) {
  if (al_is_null(cls)) {
    return al_cons(true, nullptr);
  } else {
    const auto c = al_head(cls);
    if (!(al_is_pair(c) && al_truthy(xan_proper_list_p(c)))) {
      return xan_t9c_raw_check_cond(al_tail(cls), tvenv, locs, xenv, xctx, gtvs, gt, ctx);
    } else {
      const auto tr = xan_t9c_raw_check_expr(al_head(c), tvenv, locs, xenv, xctx, gtvs, gt, ctx);
      if (al_is_null(al_head(tr))) {
        return tr;
      } else {
        const auto br = xan_t9c_raw_check_items(
          al_tail(c),
          tvenv,
          locs,
          xat9_narrow(al_head(c), true, xenv, al_at_c<0>(xctx)),
          xctx,
          gtvs,
          gt,
          ctx
        );
        if (al_is_null(al_head(br))) {
          return br;
        } else {
          return xan_t9c_raw_check_cond(
            al_tail(cls),
            tvenv,
            locs,
            xat9_narrow(al_head(c), nullptr, xenv, al_at_c<0>(xctx)),
            xctx,
            gtvs,
            gt,
            ctx
          );
        }
      }
    }
  }
}

/// Check a direct lambda call `((lambda ps ...) args...)` or ordinary non-symbol-headed form.
[[nodiscard]] AlVal xan_t9c_raw_check_non_sym(auto e, auto tvenv, auto locs, auto xenv, auto xctx, auto gtvs, auto gt, auto ctx) {
  const auto hd = al_head(e);
  const auto is_lam = al_and(
    al_is_pair(hd),
    [&]() -> AlVal {
      return al_and(
        xan_proper_list_p(hd),
        [&]() -> AlVal {
          return al_and(
            (xan_proper_list_len(hd) >= int64_t{3}),
            [&]() -> AlVal {
              return al_and(
                al_eq(al_head(hd), al_sym("lambda")),
                [&]() -> AlVal {
                  return xan_proper_list_p(al_head(al_tail(hd)));
                }
              );
            }
          );
        }
      );
    }
  );
  const auto lr = [&]() -> AlVal {
    if (al_truthy(is_lam)) {
      return xan_t9c_raw_check_pargs(
        "lambda",
        xan_t9c_pmap_params(al_head(al_tail(hd)), nullptr),
        al_tail(e),
        tvenv,
        xenv,
        xctx,
        gt,
        ctx
      );
    } else {
      return al_cons(true, nullptr);
    }
  }();
  if (al_is_null(al_head(lr))) {
    return lr;
  } else {
    return xan_t9c_raw_check_items(e, tvenv, locs, xenv, xctx, gtvs, gt, ctx);
  }
}

/// Pre-substitution audit of one raw expression inside a constrained generic body: refuses typed let/bind
/// relabeling, operand-typed builtin misuse, and concrete-parameter calls on caller type variables.
[[nodiscard]] AlVal xan_t9c_raw_check_expr(auto e, auto tvenv, auto locs, auto xenv, auto xctx, auto gtvs, auto gt, auto ctx) {
  if (!al_is_pair(e)) {
    return al_cons(true, nullptr);
  } else if (!al_truthy(xan_proper_list_p(e))) {
    return al_cons(true, nullptr);
  } else if (!al_is_sym(al_head(e))) {
    return xan_t9c_raw_check_non_sym(e, tvenv, locs, xenv, xctx, gtvs, gt, ctx);
  } else if (al_eq(al_head(e), al_sym("quote")) ||
    al_eq(al_head(e), al_sym("__xa_vec_lit")) ||
    al_eq(al_head(e), al_sym("__xan_float"))) {
    return al_cons(true, nullptr);
  } else if (al_eq(al_head(e), al_sym("if")) && (xan_proper_list_len(e) >= int64_t{3})) {
    const auto cr = xan_t9c_raw_check_expr(al_head(al_tail(e)), tvenv, locs, xenv, xctx, gtvs, gt, ctx);
    if (al_is_null(al_head(cr))) {
      return cr;
    } else {
      const auto tr = xan_t9c_raw_check_expr(
        al_nth(int64_t{2}, e),
        tvenv,
        locs,
        xat9_narrow(al_head(al_tail(e)), true, xenv, al_at_c<0>(xctx)),
        xctx,
        gtvs,
        gt,
        ctx
      );
      if (al_is_null(al_head(tr)) || (xan_proper_list_len(e) < int64_t{4})) {
        return tr;
      } else {
        return xan_t9c_raw_check_expr(
          al_nth(int64_t{3}, e),
          tvenv,
          locs,
          xat9_narrow(al_head(al_tail(e)), nullptr, xenv, al_at_c<0>(xctx)),
          xctx,
          gtvs,
          gt,
          ctx
        );
      }
    }
  } else if ((al_eq(al_head(e), al_sym("when")) || al_eq(al_head(e), al_sym("unless"))) &&
    (xan_proper_list_len(e) >= int64_t{2})) {
    const auto cr = xan_t9c_raw_check_expr(al_head(al_tail(e)), tvenv, locs, xenv, xctx, gtvs, gt, ctx);
    if (al_is_null(al_head(cr))) {
      return cr;
    } else {
      return xan_t9c_raw_check_items(
        al_tail(al_tail(e)),
        tvenv,
        locs,
        xat9_narrow(
          al_head(al_tail(e)),
          al_eq(al_head(e), al_sym("when")),
          xenv,
          al_at_c<0>(xctx)
        ),
        xctx,
        gtvs,
        gt,
        ctx
      );
    }
  } else if (al_eq(al_head(e), al_sym("cond"))) {
    return xan_t9c_raw_check_cond(al_tail(e), tvenv, locs, xenv, xctx, gtvs, gt, ctx);
  } else if ((al_eq(al_head(e), al_sym("let")) ||
      al_eq(al_head(e), al_sym("let*")) ||
      al_eq(al_head(e), al_sym("par-let"))) &&
    (xan_proper_list_len(e) >= int64_t{3}) &&
    al_truthy(xan_proper_list_p(al_head(al_tail(e))))) {
    const auto br = xan_t9c_raw_check_binds(
      al_head(al_tail(e)),
      al_eq(al_head(e), al_sym("let*")),
      tvenv,
      tvenv,
      locs,
      locs,
      xenv,
      xenv,
      xctx,
      gtvs,
      gt,
      ctx
    );
    if (al_is_null(al_head(br))) {
      return br;
    } else {
      return xan_t9c_raw_check_items(
        al_tail(al_tail(e)),
        al_at_c<0>(al_tail(br)),
        al_at_c<1>(al_tail(br)),
        al_at_c<2>(al_tail(br)),
        xctx,
        gtvs,
        gt,
        ctx
      );
    }
  } else if ((al_eq(al_head(e), al_sym("bind")) || al_eq(al_head(e), al_sym("mv-let"))) &&
    (xan_proper_list_len(e) >= int64_t{4}) &&
    al_truthy(xan_proper_list_p(al_head(al_tail(e))))) {
    const auto ps = al_head(al_tail(e));
    const auto prod = al_nth(int64_t{2}, e);
    const auto vs = [&]() -> AlVal {
      if (al_is_pair(prod) &&
        al_truthy(xan_proper_list_p(prod)) &&
        al_eq(al_head(prod), al_sym("values"))) {
        return al_tail(prod);
      } else {
        return nullptr;
      }
    }();
    const auto ptvs = xan_t9c_tvs_of(prod, tvenv, gt);
    const auto base = xan_t9c_drop_params(ps, tvenv);
    const auto ntv = al_if(al_is_null(vs), [&]() { return xan_t9c_tvs_bind_all(ps, ptvs, base); }, [&]() { return xan_t9c_tvs_bind_vals(ps, vs, tvenv, base, gt); });
    const auto nloc = xan_t9c_add_locals(ps, locs);
    const auto vts = xat9_values_types(prod, xenv, al_at_c<0>(xctx));
    const auto pr = al_if(al_truthy(xat9_budget_err_msg(vts)), [&]() { return al_cons(nullptr, xat9_budget_err_msg(vts)); }, [&]() { return xan_t9c_raw_check_expr(prod, tvenv, locs, xenv, xctx, gtvs, gt, ctx); });
    if (al_is_null(al_head(pr))) {
      return pr;
    } else {
      const auto cr = xan_t9c_raw_check_bind_ps(ps, vs, prod, ptvs, gtvs, tvenv, xenv, xctx, gt, ctx);
      if (al_is_null(al_head(cr))) {
        return cr;
      } else {
        return xan_t9c_raw_check_items(
          al_tail(al_tail(al_tail(e))),
          ntv,
          nloc,
          xat9_bind_types(ps, vts, xenv, al_at_c<0>(xctx), al_at_c<1>(xctx)),
          xctx,
          gtvs,
          gt,
          ctx
        );
      }
    }
  } else if (al_eq(al_head(e), al_sym("lambda")) &&
    (xan_proper_list_len(e) >= int64_t{3}) &&
    al_truthy(xan_proper_list_p(al_head(al_tail(e))))) {
    return xan_t9c_raw_check_items(
      al_tail(al_tail(e)),
      xan_t9c_drop_params(al_head(al_tail(e)), tvenv),
      xan_t9c_add_locals(al_head(al_tail(e)), locs),
      xat9_bind_types(al_head(al_tail(e)), nullptr, xenv, al_at_c<0>(xctx), al_at_c<1>(xctx)),
      xctx,
      gtvs,
      gt,
      ctx
    );
  } else if ((al_eq(al_head(e), al_sym("match")) || al_eq(al_head(e), al_sym("recv-match"))) &&
    (xan_proper_list_len(e) >= int64_t{2})) {
    const auto sr = xan_t9c_raw_check_expr(al_head(al_tail(e)), tvenv, locs, xenv, xctx, gtvs, gt, ctx);
    if (al_is_null(al_head(sr))) {
      return sr;
    } else {
      const auto sty = al_if(al_eq(al_head(e), al_sym("match")), [&]() { return xat9_type(al_head(al_tail(e)), xenv, al_at_c<0>(xctx)); }, [&]() { return nullptr; });
      if (al_truthy(xat9_budget_err_msg(sty))) {
        return al_cons(nullptr, xat9_budget_err_msg(sty));
      } else {
        return xan_t9c_raw_check_match(
          al_tail(al_tail(e)),
          al_if(al_eq(al_head(e), al_sym("match")), [&]() { return xan_t9c_tvs_of(al_head(al_tail(e)), tvenv, gt); }, [&]() { return nullptr; }),
          sty,
          tvenv,
          locs,
          xenv,
          xctx,
          gtvs,
          gt,
          ctx
        );
      }
    }
  } else if (al_eq(al_head(e), al_sym("case")) && (xan_proper_list_len(e) >= int64_t{2})) {
    const auto sr = xan_t9c_raw_check_expr(al_head(al_tail(e)), tvenv, locs, xenv, xctx, gtvs, gt, ctx);
    if (al_is_null(al_head(sr))) {
      return sr;
    } else {
      return xan_t9c_raw_check_case(al_tail(al_tail(e)), tvenv, locs, xenv, xctx, gtvs, gt, ctx);
    }
  } else {
    const auto hlc = xan_t9c_lc(al_head(e));
    const auto pr = [&]() -> AlVal {
      if (al_has(locs, hlc)) {
        return al_cons(true, nullptr);
      } else if (al_has(xan_t9c_gt_pmap(gt), hlc)) {
        return xan_t9c_raw_check_pargs(
          hlc,
          al_get(xan_t9c_gt_pmap(gt), hlc),
          al_tail(e),
          tvenv,
          xenv,
          xctx,
          gt,
          ctx
        );
      } else if (al_truthy(xan_t9c_operand_op_p(hlc))) {
        return xan_t9c_raw_check_op_args(hlc, al_tail(e), tvenv, xenv, xctx, gt, ctx);
      } else {
        return al_cons(true, nullptr);
      }
    }();
    if (al_is_null(al_head(pr))) {
      return pr;
    } else {
      return xan_t9c_raw_check_items(al_tail(e), tvenv, locs, xenv, xctx, gtvs, gt, ctx);
    }
  }
}

/// Skip leading capability and contract clauses in a def tail to locate the body expression forms.
[[nodiscard]] AlVal xan_t9c_body_exprs(auto es) {
  if (al_is_null(es)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto e = al_head(es);
    return al_or(
      al_and(al_is_sym(e), [&]() -> AlVal { return xan_sym_bang_p(e); }),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(e),
          [&]() -> AlVal {
            return al_and(
              xan_proper_list_p(e),
              [&]() -> AlVal {
                return al_and(
                  al_is_sym(al_head(e)),
                  [&]() -> AlVal {
                    return al_or(
                      xan_sym_bang_p(al_head(e)),
                      [&]() -> AlVal {
                        return [&]() -> AlVal {
                          const auto h = xan_t9c_lc(al_head(e));
                          return (al_equal(h, "requires") || al_equal(h, "ensures") || al_equal(h, "decreases"));
                        }();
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
  }())) {
    return xan_t9c_body_exprs(al_tail(es));
  } else {
    return es;
  }
}

/// Seed known-concrete (non-TV, non-`any`) parameter names from generic parameter list `ps`.
[[nodiscard]] AlVal xan_t9c_param_cenv(auto ps, auto gtvs, auto acc) {
  if (!al_is_pair(ps)) {
    return acc;
  } else {
    const auto p = al_head(ps);
    const auto nm = [&]() -> AlVal {
      if (al_is_pair(p) && al_is_sym(al_head(p)) && (!al_is_null(al_head(p)))) {
        return al_head(p);
      } else if (al_is_sym(p) && (!al_is_null(p))) {
        return p;
      } else {
        return nullptr;
      }
    }();
    const auto pty = xan_t9c_param_type(p);
    const auto conc = ((!al_is_null(nm)) &&
      (!al_is_null(pty)) &&
      (!al_truthy(xan_t9c_dynamic_ann_p(pty))) &&
      al_is_null(xan_t9c_ty_tvs(pty, gtvs, nullptr)));
    return xan_t9c_param_cenv(
      al_tail(ps),
      gtvs,
      al_if(al_truthy(conc), [&]() { return al_put(acc, xan_t9c_lc(nm), true); }, [&]() { return acc; })
    );
  }
}

/// Classify a TV-mentioning return type as `'bare`, `'opt`, `'list`, `'vec`, or nil if concrete arms are permitted.
[[nodiscard]] AlVal xan_t9c_ret_tv_kind(auto raw_ret, auto gtvs) {
  if (al_is_sym(raw_ret) &&
    (!al_is_null(raw_ret)) &&
    al_truthy(xan_t9c_sym_mem_lc_p(raw_ret, gtvs))) {
    return al_sym("bare");
  } else if (!(al_is_pair(raw_ret) &&
    al_truthy(xan_proper_list_p(raw_ret)) &&
    al_is_sym(al_head(raw_ret)) &&
    (!al_is_null(al_head(raw_ret))))) {
    return nullptr;
  } else {
    const auto h = xan_t9c_lc(al_head(raw_ret));
    const auto n = xan_proper_list_len(raw_ret);
    if ((n == int64_t{2}) && al_equal(h, "?")) {
      if (!(al_is_null(xan_t9c_ret_tv_kind(al_nth(int64_t{1}, raw_ret), gtvs)))) {
        return al_sym("opt");
      } else {
        return nullptr;
      }
    } else if ((n == int64_t{2}) && al_equal(h, "list")) {
      if (!(al_is_null(xan_t9c_ret_tv_kind(al_nth(int64_t{1}, raw_ret), gtvs)))) {
        return al_sym("list");
      } else {
        return nullptr;
      }
    } else if (((n == int64_t{2}) || (n == int64_t{3})) && (al_equal(h, "vec") || al_equal(h, "pvec"))) {
      if (!(al_is_null(xan_t9c_ret_tv_kind(al_nth(int64_t{1}, raw_ret), gtvs)))) {
        return al_sym("vec");
      } else {
        return nullptr;
      }
    } else if ((n == int64_t{3}) && al_equal(h, "pair")) {
      if ((!(al_is_null(xan_t9c_ret_tv_kind(al_nth(int64_t{1}, raw_ret), gtvs)))) ||
        (!(al_is_null(xan_t9c_ret_tv_kind(al_nth(int64_t{2}, raw_ret), gtvs))))) {
        return al_sym("bare");
      } else {
        return nullptr;
      }
    } else if ((n == int64_t{2}) && al_is_pair(al_nth(int64_t{1}, raw_ret))) {
      return xan_t9c_ret_tv_kind(al_head(raw_ret), gtvs);
    } else {
      return nullptr;
    }
  }
}

/// True for builtins that always return a concrete scalar type (i64/bool/str), never `any` or a caller TV.
[[nodiscard]] AlVal xan_t9c_conc_builtin_p(auto hlc) {
  return al_or(
    xan_t9c_poly_scalar_builtin_p(hlc),
    [&]() -> AlVal {
      return al_or(
        xan_t9c_operand_op_p(hlc),
        [&]() -> AlVal {
          return (al_equal(hlc, "/") ||
            al_equal(hlc, "mod") ||
            al_equal(hlc, "=") ||
            al_equal(hlc, "char-code"));
        }
      );
    }
  );
}

/// True when expression `e` (with no caller TVs) definitely has a concrete non-`any` static type.
[[nodiscard]] AlVal xan_t9c_expr_concrete_p(auto e, auto tvenv, auto cenv, auto locs, auto gt) {
  if (al_is_null(e)) {
    return nullptr;
  } else if (al_is_int(e) || al_is_str(e) || al_eq(e, true)) {
    return true;
  } else if (al_is_sym(e)) {
    return al_map_get_or(cenv, xan_t9c_lc(e), nullptr);
  } else if (!(al_is_pair(e) &&
    al_truthy(xan_proper_list_p(e)) &&
    al_is_sym(al_head(e)) &&
    (!al_is_null(al_head(e))))) {
    return nullptr;
  } else {
    const auto hlc = xan_t9c_lc(al_head(e));
    if (al_equal(hlc, "quote") || al_equal(hlc, "__xa_vec_lit") || al_equal(hlc, "__xan_float")) {
      return true;
    } else if (al_equal(hlc, "list") || al_equal(hlc, "vec")) {
      return al_is_pair(al_tail(e));
    } else if (al_equal(hlc, "cons") ||
      al_equal(hlc, "tuple") ||
      al_equal(hlc, "map") ||
      al_equal(hlc, "make-map")) {
      return true;
    } else if ((al_equal(hlc, "car") ||
        al_equal(hlc, "cdr") ||
        al_equal(hlc, "at") ||
        al_equal(hlc, "vec-ref")) &&
      al_is_pair(al_tail(e))) {
      return xan_t9c_expr_concrete_p(al_head(al_tail(e)), tvenv, cenv, locs, gt);
    } else if (al_equal(hlc, "nth") && al_is_pair(al_tail(e)) && al_is_pair(al_tail(al_tail(e)))) {
      return xan_t9c_expr_concrete_p(al_nth(int64_t{2}, e), tvenv, cenv, locs, gt);
    } else if ((al_equal(hlc, "progn") || al_equal(hlc, "with-arena")) && al_is_pair(al_tail(e))) {
      return xan_t9c_expr_concrete_p(xan_t9c_last_expr(al_tail(e)), tvenv, cenv, locs, gt);
    } else if (al_has(locs, hlc)) {
      return nullptr;
    } else if (al_truthy(xan_t9c_conc_builtin_p(hlc))) {
      return true;
    } else if (al_has(xan_t9c_gt_mmap(gt), hlc)) {
      const auto trec = al_get(xan_t9c_gt_traits(gt), al_get(xan_t9c_gt_mmap(gt), hlc));
      const auto mrec = xan_t9c_find_method(al_at_c<2>(trec), hlc);
      return ((!al_is_null(mrec)) &&
        (!al_truthy(xan_t9c_dynamic_ann_p(al_at_c<2>(mrec)))) &&
        al_is_null(xan_t9c_ty_tvs(al_at_c<2>(mrec), al_list(al_at_c<1>(trec)), nullptr)));
    } else if (al_has(xan_t9c_gt_gmap(gt), hlc)) {
      const auto g = al_get(xan_t9c_gt_gmap(gt), hlc);
      const auto gr = xan_t9c_gret(g, xan_t9c_gt_mts(gt));
      return ((!al_is_null(gr)) &&
        (!al_truthy(xan_t9c_dynamic_ann_p(gr))) &&
        al_is_null(xan_t9c_ty_tvs(gr, al_at_c<2>(g), nullptr)));
    } else if (al_has(xan_t9c_gt_rmap(gt), hlc)) {
      const auto rt = al_get(xan_t9c_gt_rmap(gt), hlc);
      return ((!al_is_null(rt)) && (!al_truthy(xan_t9c_dynamic_ann_p(rt))));
    } else {
      return nullptr;
    }
  }
}

/// Thread `tvenv`, `cenv`, and `locs` through `let`/`let*`/`par-let` bindings for return-position checks.
[[nodiscard]] AlVal xan_t9c_ret_binds(auto bs, auto seq, auto itv, auto ctv, auto ic, auto cc, auto iloc, auto cloc, auto gtvs, auto gt) {
  if (!al_is_pair(bs)) {
    return std::vector<AlVal>{ctv, cc, cloc};
  } else {
    const auto b = al_head(bs);
    const auto ut = al_if(al_truthy(seq), [&]() { return ctv; }, [&]() { return itv; });
    const auto uc = al_if(al_truthy(seq), [&]() { return cc; }, [&]() { return ic; });
    const auto ul = al_if(al_truthy(seq), [&]() { return cloc; }, [&]() { return iloc; });
    if (!(al_is_pair(b) && al_truthy(xan_proper_list_p(b)) && (xan_proper_list_len(b) == int64_t{2}))) {
      return xan_t9c_ret_binds(al_tail(bs), seq, itv, ctv, ic, cc, iloc, cloc, gtvs, gt);
    } else {
      const auto bv = al_head(b);
      const auto typed = al_and(
        al_is_pair(bv),
        [&]() -> AlVal {
          return al_and(
            xan_proper_list_p(bv),
            [&]() -> AlVal {
              return ((xan_proper_list_len(bv) == int64_t{2}) && al_is_sym(al_head(bv)));
            }
          );
        }
      );
      const auto nm = al_if(al_truthy(typed), [&]() { return al_head(bv); }, [&]() { return bv; });
      const auto dty = al_if(al_truthy(typed), [&]() { return xat9_expand_ann(al_nth(int64_t{1}, bv), al_at_c<11>(gt), xat9_vars(gtvs, AlMap{})); }, [&]() { return nullptr; });
      const auto itvs = xan_t9c_tvs_of(al_nth(int64_t{1}, b), ut, gt);
      const auto iconc = [&]() -> AlVal {
        if (al_truthy(typed) && (!al_is_null(dty)) && (!(al_eq(dty, al_sym("any"))))) {
          return ((!al_truthy(xan_t9c_dynamic_ann_p(dty))) && al_is_null(xan_t9c_ty_tvs(dty, gtvs, nullptr)));
        } else {
          return al_and(
            al_is_null(itvs),
            [&]() -> AlVal {
              return xan_t9c_expr_concrete_p(al_nth(int64_t{1}, b), ut, uc, ul, gt);
            }
          );
        }
      }();
      const auto ntv = [&]() -> AlVal {
        if (!al_is_sym(nm)) {
          return ctv;
        } else if (al_is_null(itvs)) {
          return al_del(ctv, xan_t9c_lc(nm));
        } else {
          return al_put(ctv, xan_t9c_lc(nm), itvs);
        }
      }();
      const auto nc = [&]() -> AlVal {
        if (!al_is_sym(nm)) {
          return cc;
        } else if (al_truthy(iconc)) {
          return al_put(cc, xan_t9c_lc(nm), true);
        } else {
          return al_del(cc, xan_t9c_lc(nm));
        }
      }();
      const auto nloc = al_if(al_is_sym(nm), [&]() { return al_put(cloc, xan_t9c_lc(nm), true); }, [&]() { return cloc; });
      return xan_t9c_ret_binds(al_tail(bs), seq, itv, ntv, ic, nc, iloc, nloc, gtvs, gt);
    }
  }
}

/// Check every expression in `es` at a TV-typed return position.
[[nodiscard]] AlVal xan_t9c_check_ret_list(auto es, auto rkind, auto tvenv, auto cenv, auto locs, auto gtvs, auto gt, auto ctx) {
  if (!al_is_pair(es)) {
    return al_cons(true, nullptr);
  } else {
    const auto r = xan_t9c_check_ret_tv(al_head(es), rkind, tvenv, cenv, locs, gtvs, gt, ctx);
    if (al_is_null(al_head(r))) {
      return r;
    } else {
      return xan_t9c_check_ret_list(al_tail(es), rkind, tvenv, cenv, locs, gtvs, gt, ctx);
    }
  }
}

/// Check every `match` clause body result at a TV-typed return position.
[[nodiscard]] AlVal xan_t9c_check_ret_match(auto cls, auto stags, auto rkind, auto tvenv, auto cenv, auto locs, auto gtvs, auto gt, auto ctx) {
  if (!al_is_pair(cls)) {
    return al_cons(true, nullptr);
  } else {
    const auto c = al_head(cls);
    if ((!(al_is_pair(c) && al_truthy(xan_proper_list_p(c)) && al_is_pair(al_tail(c)))) ||
      al_eq(al_head(c), al_sym("__xt18a_end"))) {
      return xan_t9c_check_ret_match(al_tail(cls), stags, rkind, tvenv, cenv, locs, gtvs, gt, ctx);
    } else {
      const auto r = xan_t9c_check_ret_tv(
        xan_t9c_last_expr(al_tail(c)),
        rkind,
        xan_t9c_tag_pat(al_head(c), stags, tvenv),
        xan_t9c_drop_pat_env(al_head(c), cenv),
        xan_t9c_add_pat_locals(al_head(c), locs),
        gtvs,
        gt,
        ctx
      );
      if (al_is_null(al_head(r))) {
        return r;
      } else {
        return xan_t9c_check_ret_match(al_tail(cls), stags, rkind, tvenv, cenv, locs, gtvs, gt, ctx);
      }
    }
  }
}

/// Walk every result position of `e` when a constrained generic declares a TV-typed return (`rkind`),
/// rejecting concrete values (and `nil` at non-nullable returns) that cannot inhabit the caller type variable.
[[nodiscard]] AlVal xan_t9c_check_ret_tv(auto e, auto rkind, auto tvenv, auto cenv, auto locs, auto gtvs, auto gt, auto ctx) {
  const auto err = al_cons(nullptr, al_cat("Unconstrained concrete return value at caller type variable in ", ctx));
  if (al_is_null(e)) {
    if (al_eq(rkind, al_sym("opt")) || al_eq(rkind, al_sym("list"))) {
      return al_cons(true, nullptr);
    } else {
      return err;
    }
  } else if (!(al_is_pair(e) &&
    al_truthy(xan_proper_list_p(e)) &&
    al_is_sym(al_head(e)) &&
    (!al_is_null(al_head(e))))) {
    const auto etvs = xan_t9c_tvs_of(e, tvenv, gt);
    if (al_is_null(etvs) && al_truthy(xan_t9c_expr_concrete_p(e, tvenv, cenv, locs, gt))) {
      return err;
    } else {
      return al_cons(true, nullptr);
    }
  } else {
    const auto hlc = xan_t9c_lc(al_head(e));
    const auto n = xan_proper_list_len(e);
    if (al_equal(hlc, "list") && (n == int64_t{1})) {
      if (al_eq(rkind, al_sym("list"))) {
        return al_cons(true, nullptr);
      } else {
        return err;
      }
    } else if (al_equal(hlc, "vec") && (n == int64_t{1})) {
      if (al_eq(rkind, al_sym("vec"))) {
        return al_cons(true, nullptr);
      } else {
        return err;
      }
    } else if ((al_equal(hlc, "progn") || al_equal(hlc, "with-arena")) && al_is_pair(al_tail(e))) {
      return xan_t9c_check_ret_tv(
        xan_t9c_last_expr(al_tail(e)),
        rkind,
        tvenv,
        cenv,
        locs,
        gtvs,
        gt,
        ctx
      );
    } else if (al_equal(hlc, "if") && (n == int64_t{4})) {
      return xan_t9c_check_ret_list(
        al_list(al_nth(int64_t{2}, e), al_nth(int64_t{3}, e)),
        rkind,
        tvenv,
        cenv,
        locs,
        gtvs,
        gt,
        ctx
      );
    } else if (al_equal(hlc, "if") && (n == int64_t{3})) {
      return xan_t9c_check_ret_list(
        al_list(al_nth(int64_t{2}, e), nullptr),
        rkind,
        tvenv,
        cenv,
        locs,
        gtvs,
        gt,
        ctx
      );
    } else if ((al_equal(hlc, "when") || al_equal(hlc, "unless")) && al_is_pair(al_tail(e))) {
      return xan_t9c_check_ret_list(
        al_list(xan_t9c_last_expr(al_tail(e)), nullptr),
        rkind,
        tvenv,
        cenv,
        locs,
        gtvs,
        gt,
        ctx
      );
    } else if (al_equal(hlc, "cond")) {
      return xan_t9c_check_ret_list(
        xan_t9c_cond_results(al_tail(e), nullptr),
        rkind,
        tvenv,
        cenv,
        locs,
        gtvs,
        gt,
        ctx
      );
    } else if (al_equal(hlc, "case") && (n >= int64_t{2})) {
      return xan_t9c_check_ret_list(
        xan_t9c_case_results(al_tail(al_tail(e)), nullptr),
        rkind,
        tvenv,
        cenv,
        locs,
        gtvs,
        gt,
        ctx
      );
    } else if ((al_equal(hlc, "match") || al_equal(hlc, "recv-match")) && (n >= int64_t{2})) {
      return xan_t9c_check_ret_match(
        al_tail(al_tail(e)),
        al_if(al_equal(hlc, "match"), [&]() { return xan_t9c_tvs_of(al_head(al_tail(e)), tvenv, gt); }, [&]() { return nullptr; }),
        rkind,
        tvenv,
        cenv,
        locs,
        gtvs,
        gt,
        ctx
      );
    } else if (al_equal(hlc, "or")) {
      if (al_is_null(al_tail(e))) {
        return xan_t9c_check_ret_tv(nullptr, rkind, tvenv, cenv, locs, gtvs, gt, ctx);
      } else if (al_is_null(al_tail(al_tail(e)))) {
        return xan_t9c_check_ret_tv(al_head(al_tail(e)), rkind, tvenv, cenv, locs, gtvs, gt, ctx);
      } else {
        const auto etvs = xan_t9c_tvs_of(e, tvenv, gt);
        if (al_is_null(etvs) &&
          al_truthy(xan_t9c_expr_concrete_p(xan_t9c_last_expr(al_tail(e)), tvenv, cenv, locs, gt))) {
          return err;
        } else {
          return al_cons(true, nullptr);
        }
      }
    } else if (al_equal(hlc, "and") && al_is_pair(al_tail(e))) {
      return xan_t9c_check_ret_list(
        al_if((n > int64_t{2}), [&]() { return al_list(xan_t9c_last_expr(al_tail(e)), nullptr); }, [&]() { return al_tail(e); }),
        rkind,
        tvenv,
        cenv,
        locs,
        gtvs,
        gt,
        ctx
      );
    } else if ((al_equal(hlc, "let") || al_equal(hlc, "let*") || al_equal(hlc, "par-let")) &&
      (n >= int64_t{3}) &&
      al_truthy(xan_proper_list_p(al_head(al_tail(e))))) {
      const auto br = xan_t9c_ret_binds(
        al_head(al_tail(e)),
        al_equal(hlc, "let*"),
        tvenv,
        tvenv,
        cenv,
        cenv,
        locs,
        locs,
        gtvs,
        gt
      );
      return xan_t9c_check_ret_tv(
        xan_t9c_last_expr(al_tail(al_tail(e))),
        rkind,
        al_at_c<0>(br),
        al_at_c<1>(br),
        al_at_c<2>(br),
        gtvs,
        gt,
        ctx
      );
    } else if ((al_equal(hlc, "bind") || al_equal(hlc, "mv-let")) &&
      (n >= int64_t{4}) &&
      al_truthy(xan_proper_list_p(al_head(al_tail(e))))) {
      const auto ps = al_head(al_tail(e));
      const auto prod = al_nth(int64_t{2}, e);
      const auto vs = [&]() -> AlVal {
        if (al_is_pair(prod) &&
          al_truthy(xan_proper_list_p(prod)) &&
          al_eq(al_head(prod), al_sym("values"))) {
          return al_tail(prod);
        } else {
          return nullptr;
        }
      }();
      const auto base = xan_t9c_drop_params(ps, tvenv);
      const auto ntv = al_if(al_is_null(vs), [&]() { return xan_t9c_tvs_bind_all(ps, xan_t9c_tvs_of(prod, tvenv, gt), base); }, [&]() { return xan_t9c_tvs_bind_vals(ps, vs, tvenv, base, gt); });
      return xan_t9c_check_ret_tv(
        xan_t9c_last_expr(al_tail(al_tail(al_tail(e)))),
        rkind,
        ntv,
        xan_t9c_drop_params(ps, cenv),
        xan_t9c_add_locals(ps, locs),
        gtvs,
        gt,
        ctx
      );
    } else {
      const auto etvs = xan_t9c_tvs_of(e, tvenv, gt);
      if (al_is_null(etvs) && al_truthy(xan_t9c_expr_concrete_p(e, tvenv, cenv, locs, gt))) {
        return err;
      } else {
        return al_cons(true, nullptr);
      }
    }
  }
}

/// Caller TVs of a generic's return expression `e`: a call to a plain def whose declared return type in `rmap`
/// is concrete (not `any`) produces that concrete type (its arguments were already audited by `xan-t9c-raw-check-expr`).
[[nodiscard]] AlVal xan_t9c_ret_tvs_of(auto e, auto tvenv, auto locs, auto gt) {
  if (al_is_pair(e) &&
    al_truthy(xan_proper_list_p(e)) &&
    al_is_sym(al_head(e)) &&
    (!al_is_null(al_head(e)))) {
    const auto hlc = xan_t9c_lc(al_head(e));
    const auto rty = al_map_get_or(xan_t9c_gt_rmap(gt), hlc, nullptr);
    if ((!(al_has(locs, hlc))) &&
      al_has(xan_t9c_gt_pmap(gt), hlc) &&
      (!al_is_null(rty)) &&
      (!al_truthy(xan_t9c_dynamic_ann_p(rty)))) {
      return nullptr;
    } else {
      return xan_t9c_tvs_of(e, tvenv, gt);
    }
  } else {
    return xan_t9c_tvs_of(e, tvenv, gt);
  }
}

/// Pre-substitution type-variable check of one constrained generic before monomorphization: refuses typed let/bind
/// relabeling, concrete-parameter plain calls, and return values incompatible with declared return types.
[[nodiscard]] AlVal xan_t9c_check_generic_raw(auto g, auto gt) {
  const auto gtvs = al_at_c<2>(g);
  const auto tvenv = xan_t9c_param_tvenv(al_at_c<5>(g), gtvs, AlMap{});
  const auto cenv = xan_t9c_param_cenv(al_at_c<5>(g), gtvs, AlMap{});
  const auto locs = xan_t9c_add_locals(al_at_c<5>(g), AlMap{});
  const auto tail = al_at_c<6>(g);
  const auto has_ret = al_and(
    al_is_pair(tail),
    [&]() -> AlVal {
      return al_and(xan_arrow_sym_p(al_head(tail)), [&]() -> AlVal { return al_is_pair(al_tail(tail)); });
    }
  );
  const auto raw_ret = al_if(al_truthy(has_ret), [&]() { return al_head(al_tail(tail)); }, [&]() { return nullptr; });
  const auto rest = al_if(al_truthy(has_ret), [&]() { return al_tail(al_tail(tail)); }, [&]() { return tail; });
  const auto bexprs = xan_t9c_body_exprs(rest);
  const auto blast = xan_t9c_last_expr(bexprs);
  const auto gret = xan_t9c_gret(g, xan_t9c_gt_mts(gt));
  const auto ret_tvs = xan_t9c_ty_tvs(
    al_if(al_is_null(gret), [&]() { return raw_ret; }, [&]() { return gret; }),
    gtvs,
    nullptr
  );
  const auto ctx = al_cat("constrained generic ", al_str(al_at_c<1>(g)));
  const auto vars = xat9_vars(gtvs, AlMap{});
  const auto esigs = al_put(al_at_c<11>(gt), al_sym("__xat9_vars"), vars);
  const auto xctx = std::vector<AlVal>{esigs, vars};
  const auto xenv = xat9_bind_types(al_at_c<5>(g), nullptr, AlMap{}, esigs, vars);
  const auto shape_error = xat9_audit(al_str(al_at_c<1>(g)), vars, al_at_c<5>(g), bexprs, raw_ret, al_at_c<11>(gt));
  const auto br = al_if(al_truthy(shape_error), [&]() { return al_cons(nullptr, al_cat("Unconstrained caller type variable: ", shape_error)); }, [&]() { return xan_t9c_raw_check_items(bexprs, tvenv, locs, xenv, xctx, gtvs, gt, ctx); });
  if (al_is_null(al_head(br))) {
    return br;
  } else {
    const auto exp_ret = al_if(al_truthy(has_ret), [&]() { return xat9_expand_ann(raw_ret, al_at_c<11>(gt), vars); }, [&]() { return nullptr; });
    const auto btvs = al_if(al_is_null(blast), [&]() { return nullptr; }, [&]() { return xan_t9c_ret_tvs_of(blast, tvenv, locs, gt); });
    const auto rkind = [&]() -> AlVal {
      if (al_truthy(has_ret) &&
        (!al_is_null(ret_tvs)) &&
        (!al_truthy(xan_t9c_dynamic_ann_p(exp_ret)))) {
        return xan_t9c_ret_tv_kind(exp_ret, gtvs);
      } else {
        return nullptr;
      }
    }();
    if (al_eq(exp_ret, al_sym("__xat9_budget_err"))) {
      return al_cons(nullptr, "Type alias expansion size limit exceeded");
    } else if (al_truthy(has_ret) &&
      (!al_truthy(xan_t9c_dynamic_ann_p(exp_ret))) &&
      (!al_is_null(blast)) &&
      (!(al_truthy(xan_t9c_tvs_subset_p(btvs, ret_tvs)))) &&
      (!(al_truthy(xat9_slot_ok_p(exp_ret, blast, xenv, al_at_c<0>(xctx))) &&
        (!(al_truthy(xan_t9c_fn_slot_p(exp_ret)) && al_truthy(xat9_tail_lambda_p(blast))))))) {
      return al_cons(nullptr, al_cat("Unconstrained return value of caller type variable in ", ctx));
    } else if ((!al_is_null(rkind)) && al_is_pair(bexprs)) {
      return xan_t9c_check_ret_tv(blast, rkind, tvenv, cenv, locs, gtvs, gt, ctx);
    } else {
      return al_cons(true, nullptr);
    }
  }
}

/// Round 53/55/57 T9C soundness negative cases for alien-verify self-test (kept in shard under file/fn ratchet caps).
[[nodiscard]] AlVal xan_st_t9c_r55_launder_srcs(auto sink) {
  return al_list(
    al_cat(sink, " (trait (Ord2 a) (cmp2 ((x a) (k i64)) -> i64))", " (impl (Ord2 i64) (def cmp2 ((x i64) (k i64)) -> i64 k))", " (def (bad (b Sh)) ((x b)) -> i64 (cmp2 1 x)) (def top () -> i64 (bad 5))"),
    al_cat(sink, " (def (gk (a Ord)) ((x a) (k i64)) -> i64 (cmp x x))", " (def (bad (b Sh)) ((x b)) -> i64 (gk 1 x)) (def top () -> i64 (bad 5))"),
    al_cat(sink, " (def h ((v i64)) -> i64 v) (def (bad (b Sh)) ((x b)) -> i64 (h x))", " (def top () -> i64 (bad 5))"),
    al_cat(sink, " (def (bad (b Sh)) ((x b)) -> i64 (let (((u i64) x)) u))", " (def top () -> i64 (bad 5))"),
    al_cat(sink, " (def (bad (b Sh)) ((x b)) -> i64 x) (def top () -> i64 (bad 5))"),
    al_cat(sink, " (def (bad (b Sh)) ((x b) (c bool)) -> i64 (if c x 0)) (def top () -> i64 (bad 5 t))"),
    al_cat(sink, " (def (bad (b Sh)) ((x b)) -> b 0) (def top () -> i64 (bad 5))"),
    al_cat(sink, " (def (bad (b Sh)) ((x b)) -> i64 (if (fx< x 1) 1 0)) (def top () -> i64 (bad 5))"),
    al_cat(sink, " (def (bad (b Sh)) ((x b)) -> b (progn 0)) (def top () -> i64 (bad 5))"),
    al_cat(sink, " (def (bad (b Sh)) ((x b)) -> b (fx+ 0 0)) (def top () -> i64 (bad 5))"),
    al_cat(sink, " (def (bad (b Sh)) ((x b)) -> (list b) (list 0)) (def top () -> i64 (len (bad 5)))"),
    al_cat(sink, " (def (bad (b Sh)) ((x b) (c bool)) -> b (if c x 0)) (def top () -> i64 (bad 5 t))"),
    al_cat(sink, " (module mm (export h) (def h ((v i64)) -> i64 v)) (import mm)", " (def (bad (b Sh)) ((x b)) -> i64 (progn (mm/h x) 0)) (def top () -> i64 (bad 5))"),
    al_cat(sink, " (module mm (export Pt make-Pt Pt-x) (struct Pt (x i64))) (import mm)", " (def (bad (b Sh)) ((x b)) -> i64 (progn (mm/make-Pt x) 0)) (def top () -> i64 (bad 5))"),
    al_cat(sink, " (def hf ((f (fn () i64))) -> i64 0)", " (def (bad (b Sh)) ((x b) (c bool)) -> i64 (hf (if c (lambda () x) (lambda () 0)))) (def top () -> i64 (bad 5 t))"),
    al_cat(sink, " (def hf ((f (fn (i64) i64))) -> i64 0)", " (def (bad (b Sh)) ((x b) (c bool)) -> i64 (hf (if c (lambda ((y b)) 0) (lambda ((y i64)) 0)))) (def top () -> i64 (bad 5 t))"),
    al_cat(sink, " (def (bad (b Sh)) ((x b) (c bool)) -> (fn () b) (lambda () (if c x 0)))", " (def top () -> i64 (progn (bad 5 t) 0))"),
    al_cat(sink, " (def (bad (b Sh)) ((x b) (k i64)) -> b (case k (1 x))) (def top () -> i64 (bad 5 1))"),
    al_cat(sink, " (def (bad (b Sh)) ((x b)) -> i64 (progn (list-head-or x 0) 0)) (def top () -> i64 (bad 5))"),
    al_cat(sink, " (def h ((v i64)) -> i64 v) (def (bad (b Sh)) ((x b)) -> i64 (let (((u any) x)) (h u))) (def top () -> i64 (bad 5))"),
    al_cat(sink, " (def h ((v i64)) -> i64 v) (def (bad (b Sh)) ((x b)) -> i64 (let (((u (? any)) x)) (h u))) (def top () -> i64 (bad 5))"),
    al_cat(sink, " (type AnyT any) (def h ((v i64)) -> i64 v) (def (bad (b Sh)) ((x b)) -> i64 (let (((u AnyT) x)) (h u))) (def top () -> i64 (bad 5))"),
    al_cat(sink, " (def (bad (b Sh)) ((x b)) -> b (let (((u any) 0)) u)) (def top () -> i64 (bad 5))"),
    al_cat(sink, " (def hlf ((fs (list (fn () i64)))) -> i64 0) (def (bad (b Sh)) ((x b)) -> i64 (hlf (list (lambda () x) (lambda () 0)))) (def top () -> i64 (bad 5))"),
    al_cat(sink, " (def hvf ((fs (vec (fn () i64)))) -> i64 0) (def (bad (b Sh)) ((x b)) -> i64 (hvf (vec (lambda () x) (lambda () 0)))) (def top () -> i64 (bad 5))"),
    al_cat(sink, " (def htf ((p (tuple (fn () i64) (fn () i64)))) -> i64 0) (def (bad (b Sh)) ((x b)) -> i64 (htf (vec (lambda () x) (lambda () 0)))) (def top () -> i64 (bad 5))"),
    al_cat(sink, " (def hli ((xs (list i64))) -> i64 0) (def (bad (b Sh)) ((x b) (m (map str any))) -> i64 (hli (append (list x) (get m \"k\")))) (def top ((m (map str any))) -> i64 (bad 5 m))"),
    al_cat(sink, " (def hli ((xs (list i64))) -> i64 0) (def (bad (b Sh)) ((x b) (m (map str any))) -> i64 (hli (append (list 0) (get m \"k\") (list x)))) (def top ((m (map str any))) -> i64 (bad 5 m))"),
    al_cat(sink, " (def hli ((xs (list i64))) -> i64 0) (def (bad (b Sh)) ((x b) (tp (tuple i64 str))) -> i64 (hli (list x (vec-ref tp 0)))) (def top ((tp (tuple i64 str))) -> i64 (bad 5 tp))"),
    al_cat(sink, " (def (bad (b Sh)) ((x b) (tp (tuple i64 str))) -> (list i64) (list x (vec-ref tp 0))) (def top ((tp (tuple i64 str))) -> i64 (len (bad 5 tp)))"),
    al_cat(sink, " (def hlf ((fs (list (fn () i64)))) -> i64 0) (def (bad (b Sh)) ((x b) (tp (tuple (fn () i64) str))) -> i64 (hlf (list (lambda () x) (vec-ref tp 0)))) (def top ((tp (tuple (fn () i64) str))) -> i64 (bad 5 tp))"),
    al_cat(sink, " (def hvi ((xs (vec i64))) -> i64 0) (def (bad (b Sh)) ((x b) (tp (tuple i64 str))) -> i64 (hvi (vec x (vec-ref tp 0)))) (def top ((tp (tuple i64 str))) -> i64 (bad 5 tp))"),
    al_cat(sink, " (def hli ((xs (list i64))) -> i64 0) (def (bad (b Sh)) ((x b)) -> i64 (hli (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (list x) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)))) (def top () -> i64 (bad 5))"),
    al_cat(sink, " (def h ((v i64)) -> i64 v) (def (bad (b Sh)) ((x b)) -> i64 (let (((tp (tuple b i64)) (vec x 0))) (h (vec-get-or tp 0 0)))) (def top () -> i64 (bad 5))"),
    al_cat(sink, " (def hli ((xs (list i64))) -> i64 0) (def (bad (b Sh)) ((x b)) -> i64 (hli (cons ((lambda (z) z) x) (list 0)))) (def top () -> i64 (bad 5))"),
    al_cat(sink, " (def hm ((m (map str i64))) -> i64 0) (def (bad (b Sh)) ((x b)) -> i64 (let* ((m (map)) (m2 (put m \"k\" x))) (hm m))) (def top () -> i64 (bad 5))")
  );
}

/// Round 63 (Opus R62 LOW-1) alias-bomb DoS test source for alien-verify self-test.
[[nodiscard]] AlVal xan_st_t9c_r63_bomb_srcs(auto sink) {
  return al_list(al_cat(sink, " (type (D0 a) (pair a a)) (type (D1 a) (D0 (D0 a))) (type (D2 a) (D1 (D1 a)))", " (type (D3 a) (D2 (D2 a))) (type (D4 a) (D3 (D3 a))) (type (D5 a) (D4 (D4 a)))", " (def (bad (b Sh)) ((x b) (y (D5 i64))) -> i64 0) (def top () -> i64 0)"));
}

/// Round 65 (Opus R64 LOW-1) nested generic call-substitution and let*-cons bomb DoS sources for alien-verify self-test.
[[nodiscard]] AlVal xan_st_t9c_r65_callsub_bomb_srcs(auto sink) {
  return al_list(
    al_cat(sink, " (def (dup a) ((v a)) -> (pair a a) (cons v v)) (def h ((v i64)) -> i64 v)", " (def (bad (b Sh)) ((x b)) -> i64 (h (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup 1)))))))))))))))) (def top () -> i64 0)"),
    al_cat(sink, " (def (dup a) ((v a)) -> (pair a a) (cons v v)) (def h ((v i64)) -> i64 v)", " (def (bad (b Sh)) ((x b)) -> i64 (h (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup x)))))))))))))))) (def top () -> i64 0)"),
    al_cat(sink, " (def h ((v i64)) -> i64 v) (def (bad (b Sh)) ((x b)) -> i64", " (let* ((x0 x) (x1 (cons x0 x0)) (x2 (cons x1 x1)) (x3 (cons x2 x2)) (x4 (cons x3 x3))", " (x5 (cons x4 x4)) (x6 (cons x5 x5)) (x7 (cons x6 x6)) (x8 (cons x7 x7)) (x9 (cons x8 x8))", " (x10 (cons x9 x9)) (x11 (cons x10 x10)) (x12 (cons x11 x11))) (h x12))) (def top () -> i64 0)")
  );
}

/// Round 55/57/63/65 T9C positive controls for alien-verify self-test (gradual joins, narrowing, T12 refinement alias).
[[nodiscard]] AlVal xan_st_t9c_r55_ok_srcs(auto sink) {
  return al_list(
    al_cat(sink, " (def h ((v i64)) -> i64 v)", " (def (good (b Sh)) ((x b) (c bool)) -> i64 (h (if c x 0))) (def top () -> i64 (good 5 t))"),
    al_cat(sink, " (def h ((v i64)) -> i64 v)", " (def (good (b Sh)) ((x b) (c bool)) -> i64 (h (cond (c x) (t 0)))) (def top () -> i64 (good 5 t))"),
    al_cat(sink, " (def h ((v i64)) -> i64 v)", " (def (good (b Sh)) ((x b) (k i64)) -> i64 (h (case k (1 x) (else 0)))) (def top () -> i64 (good 5 1))"),
    al_cat(sink, " (def h ((v i64)) -> i64 v)", " (def (good (b Sh)) ((x b) (c bool) (d bool)) -> i64 (h (if c x (if d x 0)))) (def top () -> i64 (good 5 t t))"),
    al_cat(sink, " (def hf ((f (fn () i64))) -> i64 0)", " (def (good (b Sh)) ((x b) (c bool)) -> i64 (let ((f (if c (lambda () x) (lambda () 0)))) (hf f))) (def top () -> i64 (good 5 t))"),
    al_cat(sink, " (def (good (b Sh)) ((x b) (c bool)) -> b (let (((u (or b str)) (if c x \"s\"))) (if (stringp u) x u)))", " (def top () -> i64 (good 5 t))"),
    al_cat(sink, " (type Pz (i64 b (> b 0))) (def h ((v Pz)) -> i64 v)", " (def (good (b Sh)) ((x b)) -> i64 (h 1)) (def top () -> i64 (good 5))"),
    al_cat(sink, " (def h ((v i64)) -> i64 v) (def (good (b Sh)) ((x b) (c bool)) -> i64 (let (((u any) (if c x 0))) (h u))) (def top () -> i64 (good 5 t))"),
    al_cat(sink, " (def (good (b Sh)) ((x b)) -> (list (list i64)) (list (list x) (list 0))) (def top () -> i64 (len (good 5)))"),
    al_cat(sink, " (def (good (b Sh)) ((x b) (c bool)) -> i64 (let (((f (fn () i64)) (with-arena (if c (lambda () x) (lambda () 0))))) 0)) (def top () -> i64 (good 5 t))"),
    al_cat(sink, " (def hli ((xs (list i64))) -> i64 0) (def (good (b Sh)) ((x b)) -> i64 (hli (list x (mod 5 2)))) (def top () -> i64 (good 5))")
  );
}

