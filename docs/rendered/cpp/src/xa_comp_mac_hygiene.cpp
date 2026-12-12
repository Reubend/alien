// [Alien pure view (cpp) | 175 fns, 0 structs | 0 effectful]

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
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}
inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {
  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;
  const auto pos = s.find(pat, static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}

[[nodiscard]] AlVal xa_mod_rw_type_eval(auto texpr, auto tpset, auto env, auto kstk);
[[nodiscard]] AlVal xa_mod_rw_dyn_spec(auto spec, auto tpset, auto env);
[[nodiscard]] AlVal xa_mod_rw_type_cont(auto val, auto tpset, auto env, auto kstk);
[[nodiscard]] AlVal xa_mod_rw_type_lex(auto texpr, auto tpset, auto env, auto lex);
[[nodiscard]] AlVal xa_mod_ctr_type_p(auto texpr, auto env);
[[nodiscard]] AlVal xa_mod_spec_leaf_p(auto stk, auto tpset, auto env, auto n);
[[nodiscard]] AlVal xa_mod_rw_rec_items(auto items, auto tpset, auto env, auto lex, auto acc);
[[nodiscard]] AlVal xa_mod_rspec_shape_p(auto texpr);
[[nodiscard]] AlVal xa_mod_rw_rtype(auto texpr, auto tpset, auto env, auto lex);
[[nodiscard]] AlVal xa_mod_rspec_kind(auto texpr, auto tpset, auto env);
[[nodiscard]] AlVal xa_mod_merge_arities(auto ks, auto src, auto acc);
[[nodiscard]] AlVal xa_mtp_hole_items(auto items, auto tpset, auto mlex, auto env, auto sc, auto acc);
[[nodiscard]] AlVal xa_mtp_rec_items(auto items, auto tpset, auto mlex, auto env, auto sc, auto acc);
[[nodiscard]] AlVal xa_mod_wrap_type_p(auto texpr);
[[nodiscard]] AlVal xa_mod_rw_wrap_types(auto ts, auto tpset, auto env, auto lex, auto acc);
[[nodiscard]] AlVal xa_mtp_wrap_types(auto ts, auto tpset, auto mlex, auto env, auto sc, auto acc);
[[nodiscard]] AlVal xa_mtp_no_hole_tail_p(auto xs);
[[nodiscard]] AlVal xa_mod_pat_rich(auto pat, auto env, auto pvars, auto kstk);
[[nodiscard]] AlVal xa_mod_pat_rich_slots(auto slots, auto env, auto lex, auto pvars, auto acc);
[[nodiscard]] AlVal xa_list_head_n(auto xs, auto n);
[[nodiscard]] AlVal xa_list_head_n_acc(auto xs, auto n, auto acc);
[[nodiscard]] AlVal xa_mod_rw_some_spec(auto spec, auto lex, auto env);
[[nodiscard]] AlVal xa_mod_rw_some_ents(auto bs, auto lex, auto env, auto acc);
[[nodiscard]] AlVal xa_mod_pat_list(auto xs, auto env, auto pvars, auto kstk);
[[nodiscard]] AlVal xa_mod_pat_cont(auto val, auto pvars, auto env, auto kstk);
[[nodiscard]] AlVal xa_mod_rw_bnd_pair(auto b, auto lex, auto tpset, auto env);
[[nodiscard]] AlVal xa_mfl_expr(auto e, auto fl, auto fv, auto acc);
[[nodiscard]] AlVal xa_mtp_hole_p(auto x);
[[nodiscard]] AlVal xa_mtp_hole(auto x, auto mlex, auto env);
[[nodiscard]] AlVal xa_mtp_bind(auto x, auto sc);
[[nodiscard]] AlVal xa_mtp_list(auto xs, auto sc, auto mlex, auto env, auto tpset);
[[nodiscard]] AlVal xa_mtp_type_cont(auto val, auto tpset, auto mlex, auto env, auto kstk);
[[nodiscard]] AlVal xa_mtp_type(auto texpr, auto tpset, auto mlex, auto env);
[[nodiscard]] AlVal xa_mtp_syms_p(auto xs);
[[nodiscard]] AlVal xa_mtp_type_call_p(auto p0, auto env, auto tpset);
[[nodiscard]] AlVal xa_mtp_ret(auto rawret, auto sc, auto mlex, auto env, auto tpset);
[[nodiscard]] AlVal xa_mtp_tparam_names(auto tps, auto acc);
[[nodiscard]] AlVal xa_mtp_expr_tp(auto f, auto sc, auto mlex, auto env, auto tpset);
[[nodiscard]] AlVal xa_mod_rw_qq_eval(auto form, auto depth, auto lex, auto env, auto kstk);
[[nodiscard]] AlVal xa_mod_rw_qq_cont(auto val, auto lex, auto env, auto kstk);
[[nodiscard]] AlVal xa_mod_rw_expr_eval(auto expr, auto lex, auto env, auto kstk);
[[nodiscard]] AlVal xa_mod_rw_expr_cond(auto cls, auto lex, auto env, auto kstk);
[[nodiscard]] AlVal xa_mod_rw_expr_matchcls(auto cls, auto isrecv, auto lex, auto env, auto kstk);
[[nodiscard]] AlVal xa_mod_rw_expr_cont(auto val, auto lex, auto env, auto kstk);
[[nodiscard]] AlVal xa_mod_rw_expr(auto expr, auto lex, auto env);
[[nodiscard]] AlVal xa_mod_rw_exprs(auto xs, auto lex, auto env);
[[nodiscard]] AlVal xa_mod_rw_exprs_loop(auto xs, auto lex, auto env, auto acc);
[[nodiscard]] AlVal xa_mod_rw_param_spec(auto p, auto lex, auto env);
[[nodiscard]] AlVal xa_mod_rw_params(auto ps, auto lex, auto env);
[[nodiscard]] AlVal xa_mod_rw_exprs_rev(auto xs, auto lex, auto env, auto acc);

/// Tests whether an ASCII byte is a valid leading character for a module name segment (`A-Z`, `a-z`, `_`).
[[nodiscard]] AlVal xa_mod_alpha_p(auto c) {
  return (((c >= int64_t{65}) && (c <= int64_t{90})) ||
    ((c >= int64_t{97}) && (c <= int64_t{122})) ||
    al_equal(c, int64_t{95}));
}

/// Tests whether an ASCII byte is valid after the first character of a module name segment (alphanumeric, `_`, `-`).
[[nodiscard]] AlVal xa_mod_rest_p(auto c) {
  return al_or(
    xa_mod_alpha_p(c),
    [&]() -> AlVal {
      return (((c >= int64_t{48}) && (c <= int64_t{57})) || al_equal(c, int64_t{45}));
    }
  );
}

/// Tail-recursive character check over positions `1..n-1` of a single module name or alias segment.
[[nodiscard]] AlVal xa_mod_valid_seg_loop(auto s, auto i, auto n) {
  if (i >= n) {
    return true;
  } else if (al_truthy(xa_mod_rest_p(al_at(s, i)))) {
    return xa_mod_valid_seg_loop(s, (i + int64_t{1}), n);
  } else {
    return nullptr;
  }
}

/// Validates a single module alias segment (1–64 chars, leading alpha/underscore, rest alphanumeric/`_`/`-`).
[[nodiscard]] AlVal xa_mod_valid_seg_p(auto s) {
  return al_and(
    al_is_str(s),
    [&]() -> AlVal {
      return al_and(
        (al_len(s) >= int64_t{1}),
        [&]() -> AlVal {
          return al_and(
            (al_len(s) <= int64_t{64}),
            [&]() -> AlVal {
              return al_and(
                xa_mod_alpha_p(al_at_c<0>(s)),
                [&]() -> AlVal {
                  return xa_mod_valid_seg_loop(s, int64_t{1}, al_len(s));
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Tail-recursive validator for dotted module names ensuring 1–8 non-empty valid segments separated by `.`.
[[nodiscard]] AlVal xa_mod_valid_name_loop(auto s, auto i, auto n, auto dotstart, auto seg_cnt) {
  if (i >= n) {
    return ((i > dotstart) && (seg_cnt <= int64_t{8}));
  } else {
    const auto c = al_at(s, i);
    if (al_equal(c, int64_t{46})) {
      if (al_equal(i, dotstart) || (seg_cnt >= int64_t{8})) {
        return nullptr;
      } else {
        return xa_mod_valid_name_loop(s, (i + int64_t{1}), n, (i + int64_t{1}), (seg_cnt + int64_t{1}));
      }
    } else if (al_equal(i, dotstart)) {
      if (al_truthy(xa_mod_alpha_p(c))) {
        return xa_mod_valid_name_loop(s, (i + int64_t{1}), n, dotstart, seg_cnt);
      } else {
        return nullptr;
      }
    } else if (al_truthy(xa_mod_rest_p(c))) {
      return xa_mod_valid_name_loop(s, (i + int64_t{1}), n, dotstart, seg_cnt);
    } else {
      return nullptr;
    }
  }
}

/// Validates a module name string (1–64 chars, 1–8 dot-separated identifier segments).
[[nodiscard]] AlVal xa_mod_valid_name_p(auto s) {
  return al_and(
    al_is_str(s),
    [&]() -> AlVal {
      return al_and(
        (al_len(s) >= int64_t{1}),
        [&]() -> AlVal {
          return al_and(
            (al_len(s) <= int64_t{64}),
            [&]() -> AlVal {
              return xa_mod_valid_name_loop(s, int64_t{0}, al_len(s), int64_t{0}, int64_t{1});
            }
          );
        }
      );
    }
  );
}

/// Tail-recursively locates the last `/` byte index in a symbol name (or `-1` if unqualified).
[[nodiscard]] AlVal xa_mod_last_slash(auto s, auto i, auto last) {
  if (i >= al_len(s)) {
    return last;
  } else {
    return xa_mod_last_slash(
      s,
      (i + int64_t{1}),
      al_if(al_equal(al_at(s, i), int64_t{47}), [&]() { return i; }, [&]() { return last; })
    );
  }
}

/// Fast-path scan checking whether top-level forms contain any `module` or `import` declarations.
[[nodiscard]] AlVal xa_mod_has_forms_p(auto forms) {
  if (al_is_null(forms)) {
    return nullptr;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_is_sym(al_head(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "module") || al_equal(hn, "import")) {
        return true;
      } else {
        return xa_mod_has_forms_p(al_tail(forms));
      }
    } else {
      return xa_mod_has_forms_p(al_tail(forms));
    }
  }
}

/// Validates that a declared or exported identifier is a symbol without `/` and returns its lowercased name.
[[nodiscard]] AlVal xa_mod_check_no_slash_sym(auto sym, auto what) {
  if (al_is_null(al_is_sym(sym))) {
    throw std::runtime_error(al_str(al_cat("Module error: expected identifier for ", what)));
  } else {
    const auto s = al_str(sym);
    if (al_string_find(s, "/", int64_t{0}) >= int64_t{0}) {
      throw std::runtime_error(al_str(al_cat("Module error: identifier cannot contain '/': ", s)));
    } else {
      return al_string_downcase(s);
    }
  }
}

/// Lowercase name of a `(trait (Name a) ...)` declaration inside a module, rejecting a hand-written `/`.
[[nodiscard]] AlVal xa_mod_trait_decl_name(auto f, auto mname) {
  const auto hdr = al_if(al_is_pair(al_tail(f)), [&]() { return al_nth(int64_t{1}, f); }, [&]() { return nullptr; });
  if (al_is_pair(hdr) && al_is_sym(al_head(hdr))) {
    return xa_mod_check_no_slash_sym(al_head(hdr), al_cat("trait in module ", mname));
  } else {
    throw std::runtime_error(al_str(al_cat("Trait error: expected (trait (Name a) (method ((x a) ...) -> R) ...) in module ", mname)));
  }
}

/// Recognizes a Wave-T11 default method entry of a trait body, `(def le ((x a) (y a)) -> bool ...)` (also
/// spelled `defun`), whose member name is its second element and not its head. A trait method is always a
/// member of the trait, so the private `def-` and `defun-local` heads are not default method entries and
/// `xa-tr-chk-trait-entry` rejects a trait that uses one.
[[nodiscard]] AlVal xa_mod_trait_def_entry_p(auto m) {
  return al_and(
    al_is_pair(m),
    [&]() -> AlVal {
      return al_and(
        al_is_sym(al_head(m)),
        [&]() -> AlVal {
          return al_and(
            (!al_is_null(al_head(m))),
            [&]() -> AlVal {
              return al_and(
                xa_tr_trait_def_head_p(al_string_downcase(al_str(al_head(m)))),
                [&]() -> AlVal {
                  return (al_is_pair(al_tail(m)) &&
                    al_is_sym(al_nth(int64_t{1}, m)) &&
                    (!(al_is_null(al_nth(int64_t{1}, m)))));
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Lowercase method names a module trait declares, each a member of the module callable as `m/<method>`; a
/// default method contributes its own name (`le`), never the `def` head that introduces it, so a defaulted
/// method is exported, kept private and imported exactly as a declared one is. The `:super` clause and its
/// operand name no method and are skipped; a malformed method is left for the trait validator to report.
[[nodiscard]] AlVal xa_mod_trait_method_names(auto ms, auto mname, auto acc) {
  if (al_is_null(al_is_pair(ms))) {
    return al_reverse(acc);
  } else if (al_truthy(xa_tr_super_kw_p(al_head(ms)))) {
    return xa_mod_trait_method_names(
      al_if(al_is_pair(al_tail(ms)), [&]() { return al_tail(al_tail(ms)); }, [&]() { return nullptr; }),
      mname,
      acc
    );
  } else {
    const auto m = al_head(ms);
    [[maybe_unused]] const auto _pv = xa_tr_chk_trait_entry(m, al_cat("in module ", mname));
    const auto mh = [&]() -> AlVal {
      if (al_truthy(xa_mod_trait_def_entry_p(m))) {
        return al_nth(int64_t{1}, m);
      } else if (al_truthy(xa_trmp_assoc_entry_p(m))) {
        return xa_nth_safe(int64_t{1}, m);
      } else if (al_is_pair(m)) {
        return al_head(m);
      } else {
        return nullptr;
      }
    }();
    return xa_mod_trait_method_names(
      al_tail(ms),
      mname,
      al_if((al_is_sym(mh) && (!al_is_null(mh))), [&]() { return al_cons(xa_mod_check_no_slash_sym(mh, al_cat("trait method in module ", mname)), acc); }, [&]() { return acc; })
    );
  }
}

/// Registers a module trait and its methods in the module definition table, so they are qualified, exported,
/// kept private and imported exactly as the module's functions and types are.
[[nodiscard]] AlVal xa_mod_add_trait_defs(auto names, auto defmap) {
  if (al_is_null(names)) {
    return defmap;
  } else {
    return xa_mod_add_trait_defs(al_tail(names), xa_avl_put(al_head(names), true, defmap));
  }
}

/// Maps each trait a module declares to its method names, so `(export Ord)` exports the trait's methods with it.
[[nodiscard]] AlVal xa_mod_trait_exp_map(auto body, auto mname, auto acc) {
  if (al_is_null(body)) {
    return acc;
  } else {
    const auto f = al_head(body);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_equal(al_string_downcase(al_str(al_head(f))), "trait") &&
      al_is_pair(al_tail(f))) {
      return xa_mod_trait_exp_map(
        al_tail(body),
        mname,
        xa_avl_put(
          xa_mod_trait_decl_name(f, mname),
          xa_mod_trait_method_names(al_tail(al_tail(f)), mname, nullptr),
          acc
        )
      );
    } else {
      return xa_mod_trait_exp_map(al_tail(body), mname, acc);
    }
  }
}

/// Extends an export list with the methods of every exported trait: exporting a trait exports the interface it
/// declares, while an unexported trait and its methods stay private to the module.
[[nodiscard]] AlVal xa_mod_add_trait_exports(auto exps, auto tmap, auto acc) {
  if (al_is_null(exps)) {
    return al_reverse(acc);
  } else {
    const auto e = al_head(exps);
    const auto hit = xa_avl_get(e, tmap);
    const auto nacc = al_if(al_is_null(hit), [&]() { return al_cons(e, acc); }, [&]() { return xa_rev_prepend(al_tail(hit), al_cons(e, acc)); });
    return xa_mod_add_trait_exports(al_tail(exps), tmap, nacc);
  }
}

/// Registers generated `<struct>-<field>` and `<struct>-with-<field>` names in a module's definition table, stopping
/// at an improper tail so the field validator (not a car of a non-pair) reports a malformed field list.
[[nodiscard]] AlVal xa_mod_add_struct_defs(auto nstr, auto fields, auto defmap) {
  if (!al_is_pair(fields)) {
    return defmap;
  } else {
    const auto fnm = al_string_downcase(al_str(xa_mac_field_name(al_head(fields))));
    [[maybe_unused]] const auto _x_th_1 = defmap;
    [[maybe_unused]] const auto _x_th_2 = xa_avl_put(al_cat(nstr, al_cat("-", fnm)), true, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_avl_put(al_cat(nstr, al_cat("-with-", fnm)), true, _x_th_2);
    return xa_mod_add_struct_defs(nstr, al_tail(fields), _x_th_3);
  }
}

/// Registers generated `<variant>-<field>` accessor names in a module's definition table, stopping at an improper
/// tail so the post-expansion variant validator reports the malformed spec.
[[nodiscard]] AlVal xa_mod_add_data_var_defs(auto vname, auto fspecs, auto defmap) {
  if (!al_is_pair(fspecs)) {
    return defmap;
  } else {
    const auto fnm = al_string_downcase(al_str(xa_mac_field_name(al_head(fspecs))));
    return xa_mod_add_data_var_defs(
      vname,
      al_tail(fspecs),
      xa_avl_put(al_cat(vname, al_cat("-", fnm)), true, defmap)
    );
  }
}

/// Registers ADT variant constructors, `<variant>-p` predicates, field accessors, and nullary/ctor tags for a module,
/// rejecting a `/` in a variant or field name (an improper variant list is left to the post-expansion `data` validator).
[[nodiscard]] AlVal xa_mod_add_data_vars(auto tname, auto vars, auto defmap, auto adtset, auto mname) {
  if (!al_is_pair(vars)) {
    return al_cons(defmap, adtset);
  } else {
    const auto v = al_head(vars);
    const auto vsym = [&]() -> AlVal {
      if (al_is_sym(v)) {
        return v;
      } else if (al_is_pair(v)) {
        return al_head(v);
      } else {
        return nullptr;
      }
    }();
    const auto vn = xa_mod_check_no_slash_sym(vsym, al_cat("variant of ", tname));
    const auto fspecs = al_if(al_is_sym(v), [&]() { return nullptr; }, [&]() { return al_tail(v); });
    [[maybe_unused]] const auto _fchk = xa_mod_chk_no_slash_names(fspecs);
    const auto d1 = xa_avl_put(vn, true, xa_avl_put(al_cat(vn, "-p"), true, defmap));
    const auto d2 = xa_mod_add_data_var_defs(vn, fspecs, d1);
    const auto a1 = xa_avl_put(vn, (al_is_null(fspecs) ? al_sym("nullary") : al_sym("ctor")), adtset);
    return xa_mod_add_data_vars(tname, al_tail(vars), d2, a1, mname);
  }
}

/// Collects and validates bare symbol names from an `(export ...)` declaration inside a module.
[[nodiscard]] AlVal xa_mod_add_exports_loop(auto syms, auto mname, auto exps) {
  if (al_is_null(syms)) {
    return exps;
  } else {
    const auto nm = xa_mod_check_no_slash_sym(al_head(syms), al_cat("export in module ", mname));
    return xa_mod_add_exports_loop(al_tail(syms), mname, al_cons(nm, exps));
  }
}

/// Prescans a module body to seed `typmap` with all declared struct, data, and type alias arities so single-field structs resolve forward type references.
[[nodiscard]] AlVal xa_mod_prescan_types(auto body, auto acc) {
  if (al_is_null(body)) {
    return acc;
  } else {
    const auto f = al_head(body);
    if (al_is_pair(f) && al_is_sym(al_head(f)) && al_is_pair(al_tail(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "struct") ||
        al_equal(hn, "defstruct") ||
        al_equal(hn, "data") ||
        al_equal(hn, "type")) {
        const auto hinfo = xa_parse_type_hdr(al_nth(int64_t{1}, f), "Type error");
        const auto tn = al_nth(int64_t{0}, hinfo);
        return xa_mod_prescan_types(al_tail(body), xa_avl_put(tn, al_nth(int64_t{1}, hinfo), acc));
      } else {
        return xa_mod_prescan_types(al_tail(body), acc);
      }
    } else {
      return xa_mod_prescan_types(al_tail(body), acc);
    }
  }
}

/// Rejects a module-level `type`/`struct`/`data` name that is empty, starts with `!`, or is a builtin type name
/// (`i64`, `str`, `t`, `any`, ...): flattening would rebind it to `<mod>/<name>` in every importer's annotations.
[[nodiscard]] AlVal xa_mod_chk_type_name(auto tname, auto mname) {
  if (al_equal(al_len(tname), int64_t{0}) ||
    al_equal(al_at_c<0>(tname), int64_t{33}) ||
    al_truthy(xa_builtin_type_name_p(tname))) {
    throw std::runtime_error(al_str(al_cat("Module error: cannot define builtin type name ", al_cat(tname, al_cat(" in module ", mname)))));
  } else {
    return true;
  }
}

/// Counts elements of a type-parameter list when every element is a symbol, returning -1 otherwise.
[[nodiscard]] AlVal xa_mod_sym_list_len(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else if (al_is_pair(xs) &&
    al_is_sym(al_head(xs)) &&
    (!al_is_null(al_head(xs))) &&
    (!(al_eq(al_head(xs), true)))) {
    return xa_mod_sym_list_len(al_tail(xs), (acc + int64_t{1}));
  } else {
    return int64_t{-1};
  }
}

/// Non-throwing parser for a type header (`Name` or `(Name T ...)`) returning `(name . arity)` or nil.
[[nodiscard]] AlVal xa_mod_try_type_hdr(auto hdr) {
  if (al_is_sym(hdr) && (!al_is_null(hdr)) && (!(al_eq(hdr, true)))) {
    return al_cons(al_string_downcase(al_str(hdr)), int64_t{0});
  } else if (al_is_pair(hdr) &&
    al_is_sym(al_head(hdr)) &&
    (!al_is_null(al_head(hdr))) &&
    (!(al_eq(al_head(hdr), true)))) {
    const auto n = xa_mod_sym_list_len(al_tail(hdr), int64_t{0});
    if (n >= int64_t{0}) {
      return al_cons(al_string_downcase(al_str(al_head(hdr))), n);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Non-throwing prescan of declared struct/data/type arities in a module body for cross-module import hints.
[[nodiscard]] AlVal xa_mod_prescan_types_safe(auto body, auto acc) {
  if (al_is_null(body)) {
    return acc;
  } else {
    const auto f = al_head(body);
    if (al_is_pair(f) && al_is_sym(al_head(f)) && al_is_pair(al_tail(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "struct") ||
        al_equal(hn, "defstruct") ||
        al_equal(hn, "data") ||
        al_equal(hn, "type")) {
        const auto hi = xa_mod_try_type_hdr(al_nth(int64_t{1}, f));
        if (al_is_null(hi)) {
          return xa_mod_prescan_types_safe(al_tail(body), acc);
        } else {
          return xa_mod_prescan_types_safe(al_tail(body), xa_avl_put(al_head(hi), al_tail(hi), acc));
        }
      } else {
        return xa_mod_prescan_types_safe(al_tail(body), acc);
      }
    } else {
      return xa_mod_prescan_types_safe(al_tail(body), acc);
    }
  }
}

/// Collects raw exported symbol names from one `(export ...)` clause without throwing on malformed items.
[[nodiscard]] AlVal xa_mod_prescan_exp_syms(auto syms, auto acc) {
  if (al_is_null(syms)) {
    return acc;
  } else if (al_is_pair(syms) && al_is_sym(al_head(syms))) {
    return xa_mod_prescan_exp_syms(
      al_tail(syms),
      xa_avl_put(al_string_downcase(al_str(al_head(syms))), true, acc)
    );
  } else if (al_is_pair(syms)) {
    return xa_mod_prescan_exp_syms(al_tail(syms), acc);
  } else {
    return acc;
  }
}

/// Walks a module body collecting all declared export names into an AVL set.
[[nodiscard]] AlVal xa_mod_prescan_mod_exports(auto body, auto acc) {
  if (al_is_null(body)) {
    return acc;
  } else {
    const auto f = al_head(body);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_equal(al_string_downcase(al_str(al_head(f))), "export")) {
      return xa_mod_prescan_mod_exports(al_tail(body), xa_mod_prescan_exp_syms(al_tail(f), acc));
    } else {
      return xa_mod_prescan_mod_exports(al_tail(body), acc);
    }
  }
}

/// Restricts a module's prescanned type arity map to the type names listed in its `(export ...)` clauses.
[[nodiscard]] AlVal xa_mod_filter_exp_types(auto ks, auto typmap, auto expset, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    if (!(al_is_null(xa_sb_has_p(k, expset)))) {
      return xa_mod_filter_exp_types(
        al_tail(ks),
        typmap,
        expset,
        xa_avl_put(k, al_tail(xa_avl_get(k, typmap)), acc)
      );
    } else {
      return xa_mod_filter_exp_types(al_tail(ks), typmap, expset, acc);
    }
  }
}

/// Pre-indexes every module's exported type names/arities so sibling `(import ...)` forms disambiguate 1-field structs.
[[nodiscard]] AlVal xa_mod_prescan_mod_exptyps(auto forms, auto acc) {
  if (al_is_null(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_equal(al_string_downcase(al_str(al_head(f))), "module") &&
      al_is_pair(al_tail(f)) &&
      al_is_sym(al_nth(int64_t{1}, f)) &&
      al_truthy(xa_proper_list_p(f))) {
      const auto mname = al_string_downcase(al_str(al_nth(int64_t{1}, f)));
      if (al_truthy(xa_mod_valid_name_p(mname)) && al_is_null(xa_avl_get(mname, acc))) {
        const auto body = al_tail(al_tail(f));
        const auto typs = xa_mod_prescan_types_safe(body, nullptr);
        const auto exps = xa_mod_prescan_mod_exports(body, nullptr);
        const auto exptyps = xa_mod_filter_exp_types(xa_avl_keys_stk(al_list(typs), nullptr), typs, exps, nullptr);
        return xa_mod_prescan_mod_exptyps(al_tail(forms), xa_avl_put(mname, exptyps, acc));
      } else {
        return xa_mod_prescan_mod_exptyps(al_tail(forms), acc);
      }
    } else {
      return xa_mod_prescan_mod_exptyps(al_tail(forms), acc);
    }
  }
}

/// Non-throwing option scan for `(import mod ...)` returning `(has-as has-only onlyset)` for field-type hints.
[[nodiscard]] AlVal xa_mod_scan_imp_opts(auto opts, auto hasas, auto hasonly, auto onlyset) {
  if (al_is_null(al_is_pair(opts))) {
    return al_list(hasas, hasonly, onlyset);
  } else {
    const auto kw = al_head(opts);
    if (!al_is_sym(kw)) {
      return al_list(true, nullptr, nullptr);
    } else {
      const auto ks = al_string_downcase(al_str(kw));
      if (al_equal(ks, ":as")) {
        if (al_is_pair(al_tail(opts))) {
          return xa_mod_scan_imp_opts(al_tail(al_tail(opts)), true, hasonly, onlyset);
        } else {
          return al_list(true, nullptr, nullptr);
        }
      } else if (al_equal(ks, ":only")) {
        if (al_is_pair(al_tail(opts)) && al_truthy(xa_proper_list_p(al_nth(int64_t{1}, opts)))) {
          return xa_mod_scan_imp_opts(
            al_tail(al_tail(opts)),
            hasas,
            true,
            xa_mod_prescan_exp_syms(al_nth(int64_t{1}, opts), onlyset)
          );
        } else {
          return al_list(true, nullptr, nullptr);
        }
      } else {
        return al_list(true, nullptr, nullptr);
      }
    }
  }
}

/// Copies exported type declarations from an unqualified imported module (optionally filtered by `:only`) into `stbl`.
[[nodiscard]] AlVal xa_mod_put_imp_tdecls(auto ks, auto typmap, auto hasonly, auto onlyset, auto stbl) {
  if (al_is_null(ks)) {
    return stbl;
  } else {
    const auto k = al_head(ks);
    if (al_truthy(hasonly) && al_is_null(xa_sb_has_p(k, onlyset))) {
      return xa_mod_put_imp_tdecls(al_tail(ks), typmap, hasonly, onlyset, stbl);
    } else {
      const auto ar = al_tail(xa_avl_get(k, typmap));
      return xa_mod_put_imp_tdecls(
        al_tail(ks),
        typmap,
        hasonly,
        onlyset,
        xa_avl_put(al_cat("__typ_decl:", k), al_list(true, ar, nullptr), stbl)
      );
    }
  }
}

/// Updates a module body's field-type declaration table when an unqualified `(import mod ...)` brings types in scope.
[[nodiscard]] AlVal xa_mod_scan_imp_decls(auto impform, auto mod_exptyps, auto decls) {
  if (al_truthy(xa_proper_list_p(impform)) &&
    al_is_pair(al_tail(impform)) &&
    al_is_sym(al_nth(int64_t{1}, impform))) {
    const auto tname = al_string_downcase(al_str(al_nth(int64_t{1}, impform)));
    const auto mhit = xa_avl_get(tname, mod_exptyps);
    if (al_is_null(mhit)) {
      return decls;
    } else {
      const auto opts = xa_mod_scan_imp_opts(al_tail(al_tail(impform)), nullptr, nullptr, nullptr);
      const auto hasas = al_nth(int64_t{0}, opts);
      const auto hasonly = al_nth(int64_t{1}, opts);
      const auto onlyset = al_nth(int64_t{2}, opts);
      const auto exptyps = al_tail(mhit);
      if (al_truthy(hasas)) {
        return decls;
      } else {
        return xa_mod_put_imp_tdecls(
          xa_avl_keys_stk(al_list(exptyps), nullptr),
          exptyps,
          hasonly,
          onlyset,
          decls
        );
      }
    }
  } else {
    return decls;
  }
}

/// Scans a `module` body to collect exports, local defs, type arities, and ADT constructors while forbidding
/// nested modules and a `/` in a definition, type, trait, variant or field name.
[[nodiscard]] AlVal xa_mod_scan_body(auto body, auto mname, auto exps, auto defmap, auto typmap, auto adtset, auto field_decls, auto mod_exptyps) {
  if (al_is_null(body)) {
    return al_list(al_reverse(exps), defmap, typmap, adtset);
  } else {
    const auto f = al_head(body);
    if (al_is_pair(f) && al_is_sym(al_head(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "module")) {
        throw std::runtime_error(al_str("Module error: nested modules are not allowed"));
      } else if (al_equal(hn, "import")) {
        return xa_mod_scan_body(
          al_tail(body),
          mname,
          exps,
          defmap,
          typmap,
          adtset,
          xa_mod_scan_imp_decls(f, mod_exptyps, field_decls),
          mod_exptyps
        );
      } else if (al_equal(hn, "export")) {
        if (al_is_null(xa_proper_list_p(f))) {
          throw std::runtime_error(al_str(al_cat("Module error: invalid export form in module ", mname)));
        } else {
          return xa_mod_scan_body(
            al_tail(body),
            mname,
            xa_mod_add_exports_loop(al_tail(f), mname, exps),
            defmap,
            typmap,
            adtset,
            field_decls,
            mod_exptyps
          );
        }
      } else if (al_equal(hn, "def") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "defun") ||
        al_equal(hn, "defun-local")) {
        const auto hdr = al_nth(int64_t{1}, f);
        const auto nm = [&]() -> AlVal {
          if (al_is_pair(hdr)) {
            const auto hi = xa_parse_fn_hdr(hdr, "Function error");
            return xa_mod_check_no_slash_sym(al_head(hdr), al_cat(hn, " in module ", mname));
          } else {
            return xa_mod_check_no_slash_sym(hdr, al_cat(hn, " in module ", mname));
          }
        }();
        return xa_mod_scan_body(
          al_tail(body),
          mname,
          exps,
          xa_avl_put(nm, true, defmap),
          typmap,
          adtset,
          field_decls,
          mod_exptyps
        );
      } else if (al_equal(hn, "defmacro")) {
        const auto nm = xa_mod_check_no_slash_sym(al_nth(int64_t{1}, f), al_cat(hn, " in module ", mname));
        return xa_mod_scan_body(
          al_tail(body),
          mname,
          exps,
          xa_avl_put(nm, true, defmap),
          typmap,
          adtset,
          field_decls,
          mod_exptyps
        );
      } else if (al_equal(hn, "struct") || al_equal(hn, "defstruct")) {
        if (al_is_null(al_is_pair(al_tail(f)))) {
          throw std::runtime_error(al_str(al_cat("Module error: invalid struct in module ", mname)));
        } else {
          const auto hinfo = xa_parse_type_hdr(al_nth(int64_t{1}, f), "Struct error");
          const auto sname = al_nth(int64_t{0}, hinfo);
          [[maybe_unused]] const auto _chk = [&]() -> AlVal {
            if (al_string_find(sname, "/", int64_t{0}) >= int64_t{0}) {
              throw std::runtime_error(al_str(al_cat("Module error: struct name cannot contain '/': ", sname)));
            } else {
              return true;
            }
          }();
          [[maybe_unused]] const auto _bchk = xa_mod_chk_type_name(sname, mname);
          [[maybe_unused]] const auto _pchk = [&]() -> AlVal {
            if (al_truthy(xa_proper_list_p(f))) {
              return true;
            } else {
              throw std::runtime_error(al_str("Struct error: malformed struct form"));
            }
          }();
          const auto mp = xa_split_mod_prefix(sname);
          const auto tpset = xa_str_list_to_avl(al_nth(int64_t{2}, hinfo), nullptr);
          const auto stbl = xa_mod_put_tdecls(xa_avl_keys_stk(al_list(typmap), nullptr), typmap, field_decls);
          const auto fields = xa_mac_struct_fields_in_with(f, stbl, tpset);
          [[maybe_unused]] const auto _fchk = xa_mod_chk_no_slash_names(fields);
          const auto d0 = xa_avl_put(
            sname,
            true,
            xa_avl_put(al_cat("make-", sname), true, xa_avl_put(al_cat(sname, "-p"), true, defmap))
          );
          const auto d1 = xa_mod_add_struct_defs(sname, fields, d0);
          return xa_mod_scan_body(
            al_tail(body),
            mname,
            exps,
            d1,
            xa_avl_put(sname, al_nth(int64_t{1}, hinfo), typmap),
            adtset,
            field_decls,
            mod_exptyps
          );
        }
      } else if (al_equal(hn, "data")) {
        if (al_is_null(al_is_pair(al_tail(f)))) {
          throw std::runtime_error(al_str(al_cat("Module error: invalid data type in module ", mname)));
        } else {
          const auto hinfo = xa_parse_type_hdr(al_nth(int64_t{1}, f), "Data error");
          const auto tname = al_nth(int64_t{0}, hinfo);
          [[maybe_unused]] const auto _chk = [&]() -> AlVal {
            if (al_string_find(tname, "/", int64_t{0}) >= int64_t{0}) {
              throw std::runtime_error(al_str(al_cat("Module error: data name cannot contain '/': ", tname)));
            } else {
              return true;
            }
          }();
          [[maybe_unused]] const auto _bchk = xa_mod_chk_type_name(tname, mname);
          const auto d0 = xa_avl_put(tname, true, xa_avl_put(al_cat(tname, "-p"), true, defmap));
          const auto res = xa_mod_add_data_vars(tname, al_tail(al_tail(f)), d0, adtset, mname);
          return xa_mod_scan_body(
            al_tail(body),
            mname,
            exps,
            al_head(res),
            xa_avl_put(tname, al_nth(int64_t{1}, hinfo), typmap),
            al_tail(res),
            field_decls,
            mod_exptyps
          );
        }
      } else if (al_equal(hn, "type")) {
        if (al_is_null(xa_proper_list_p(f)) || (!(al_equal(xa_list_len(f), int64_t{3})))) {
          throw std::runtime_error(al_str("Type error: expected (type Name Target)"));
        } else {
          const auto hinfo = xa_parse_type_hdr(al_nth(int64_t{1}, f), "Type error");
          const auto tname = al_nth(int64_t{0}, hinfo);
          [[maybe_unused]] const auto _chk = [&]() -> AlVal {
            if (al_string_find(tname, "/", int64_t{0}) >= int64_t{0}) {
              throw std::runtime_error(al_str(al_cat("Module error: type alias name cannot contain '/': ", tname)));
            } else {
              return true;
            }
          }();
          [[maybe_unused]] const auto _bchk = xa_mod_chk_type_name(tname, mname);
          return xa_mod_scan_body(
            al_tail(body),
            mname,
            exps,
            xa_avl_put(tname, true, defmap),
            xa_avl_put(tname, al_nth(int64_t{1}, hinfo), typmap),
            adtset,
            field_decls,
            mod_exptyps
          );
        }
      } else if (al_equal(hn, "trait")) {
        return xa_mod_scan_body(
          al_tail(body),
          mname,
          exps,
          xa_mod_add_trait_defs(
            al_cons(xa_mod_trait_decl_name(f, mname), xa_mod_trait_method_names(al_tail(al_tail(f)), mname, nullptr)),
            defmap
          ),
          xa_trat_mod_assoc_types(f, typmap),
          adtset,
          field_decls,
          mod_exptyps
        );
      } else {
        return xa_mod_scan_body(
          al_tail(body),
          mname,
          exps,
          defmap,
          typmap,
          adtset,
          field_decls,
          mod_exptyps
        );
      }
    } else {
      return xa_mod_scan_body(
        al_tail(body),
        mname,
        exps,
        defmap,
        typmap,
        adtset,
        field_decls,
        mod_exptyps
      );
    }
  }
}

/// Verifies every symbol listed in `(export ...)` is actually defined in the module and builds its export AVL set.
[[nodiscard]] AlVal xa_mod_verify_exports(auto exps, auto defmap, auto mname, auto acc) {
  if (al_is_null(exps)) {
    return acc;
  } else {
    const auto e = al_head(exps);
    if (al_is_null(xa_sb_has_p(e, defmap))) {
      throw std::runtime_error(al_str(al_cat("Module error: exported symbol ", al_cat(e, al_cat(" is not defined in module ", mname)))));
    } else {
      return xa_mod_verify_exports(al_tail(exps), defmap, mname, xa_avl_put(e, true, acc));
    }
  }
}

/// Collects the set of `defmacro` names defined inside a module body for import-clash and hygiene checks.
[[nodiscard]] AlVal xa_mod_macro_names(auto body, auto acc) {
  if (al_is_null(body)) {
    return acc;
  } else {
    const auto f = al_head(body);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_equal(al_string_downcase(al_str(al_head(f))), "defmacro") &&
      al_is_pair(al_tail(f)) &&
      al_is_sym(al_nth(int64_t{1}, f))) {
      return xa_mod_macro_names(
        al_tail(body),
        xa_avl_put(al_string_downcase(al_str(al_nth(int64_t{1}, f))), true, acc)
      );
    } else {
      return xa_mod_macro_names(al_tail(body), acc);
    }
  }
}

/// Pass 1 of module expansion: registers all module interfaces (exports/defs/types/ADTs/macros) and top-level symbols.
[[nodiscard]] AlVal xa_mod_collect_loop(auto forms, auto modmap, auto topdefs, auto toptypes, auto topadt, auto global_decls, auto mod_exptyps) {
  if (al_is_null(forms)) {
    return al_list(modmap, topdefs, toptypes, topadt);
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_is_sym(al_head(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "module")) {
        if (al_is_null(xa_proper_list_p(f)) ||
          al_is_null(al_is_pair(al_tail(f))) ||
          al_is_null(al_is_sym(al_nth(int64_t{1}, f)))) {
          throw std::runtime_error(al_str("Module error: expected (module name ...)"));
        } else {
          const auto mname = al_string_downcase(al_str(al_nth(int64_t{1}, f)));
          if (al_is_null(xa_mod_valid_name_p(mname))) {
            throw std::runtime_error(al_str(al_cat("Module error: invalid module name ", al_str(al_nth(int64_t{1}, f)))));
          } else if (!(al_is_null(xa_sb_has_p(mname, modmap)))) {
            throw std::runtime_error(al_str(al_cat("Module error: duplicate module ", mname)));
          } else {
            const auto pretyps = xa_mod_prescan_types(al_tail(al_tail(f)), nullptr);
            const auto sc = xa_mod_scan_body(
              al_tail(al_tail(f)),
              mname,
              nullptr,
              nullptr,
              pretyps,
              nullptr,
              global_decls,
              mod_exptyps
            );
            const auto exps = xa_mod_add_trait_exports(
              al_nth(int64_t{0}, sc),
              xa_mod_trait_exp_map(al_tail(al_tail(f)), mname, nullptr),
              nullptr
            );
            const auto defmap = al_nth(int64_t{1}, sc);
            const auto typmap = al_nth(int64_t{2}, sc);
            const auto adtset = al_nth(int64_t{3}, sc);
            const auto expmap = xa_mod_verify_exports(exps, defmap, mname, nullptr);
            const auto mrec = al_list(
              expmap,
              defmap,
              typmap,
              adtset,
              xa_mod_macro_names(al_tail(al_tail(f)), nullptr)
            );
            return xa_mod_collect_loop(
              al_tail(forms),
              xa_avl_put(mname, mrec, modmap),
              topdefs,
              toptypes,
              topadt,
              global_decls,
              mod_exptyps
            );
          }
        }
      } else if (al_equal(hn, "def") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "defun") ||
        al_equal(hn, "defun-local")) {
        const auto hdr = al_nth(int64_t{1}, f);
        const auto nm = [&]() -> AlVal {
          if (al_is_pair(hdr)) {
            const auto hi = xa_parse_fn_hdr(hdr, "Function error");
            return xa_mod_check_no_slash_sym(al_head(hdr), hn);
          } else {
            return xa_mod_check_no_slash_sym(hdr, hn);
          }
        }();
        return xa_mod_collect_loop(
          al_tail(forms),
          modmap,
          xa_avl_put(nm, true, topdefs),
          toptypes,
          topadt,
          global_decls,
          mod_exptyps
        );
      } else if (al_equal(hn, "defmacro")) {
        const auto nm = xa_mod_check_no_slash_sym(al_nth(int64_t{1}, f), hn);
        return xa_mod_collect_loop(
          al_tail(forms),
          modmap,
          xa_avl_put(nm, true, topdefs),
          toptypes,
          topadt,
          global_decls,
          mod_exptyps
        );
      } else if (al_equal(hn, "struct") || al_equal(hn, "defstruct")) {
        const auto hinfo = xa_parse_type_hdr(al_nth(int64_t{1}, f), "Struct error");
        const auto sname = al_nth(int64_t{0}, hinfo);
        [[maybe_unused]] const auto _chk = [&]() -> AlVal {
          if (al_string_find(sname, "/", int64_t{0}) >= int64_t{0}) {
            throw std::runtime_error(al_str(al_cat("Module error: identifier cannot contain '/': ", sname)));
          } else {
            return true;
          }
        }();
        return xa_mod_collect_loop(
          al_tail(forms),
          modmap,
          topdefs,
          xa_avl_put(sname, al_nth(int64_t{1}, hinfo), toptypes),
          topadt,
          global_decls,
          mod_exptyps
        );
      } else if (al_equal(hn, "data")) {
        const auto hinfo = xa_parse_type_hdr(al_nth(int64_t{1}, f), "Data error");
        const auto tname = al_nth(int64_t{0}, hinfo);
        [[maybe_unused]] const auto _chk = [&]() -> AlVal {
          if (al_string_find(tname, "/", int64_t{0}) >= int64_t{0}) {
            throw std::runtime_error(al_str(al_cat("Module error: identifier cannot contain '/': ", tname)));
          } else {
            return true;
          }
        }();
        const auto res = xa_mod_add_data_vars(tname, al_tail(al_tail(f)), topdefs, topadt, "");
        return xa_mod_collect_loop(
          al_tail(forms),
          modmap,
          al_head(res),
          xa_avl_put(tname, al_nth(int64_t{1}, hinfo), toptypes),
          al_tail(res),
          global_decls,
          mod_exptyps
        );
      } else if (al_equal(hn, "type")) {
        if (al_is_null(xa_proper_list_p(f)) || (!(al_equal(xa_list_len(f), int64_t{3})))) {
          throw std::runtime_error(al_str("Type error: expected (type Name Target)"));
        } else {
          const auto hinfo = xa_parse_type_hdr(al_nth(int64_t{1}, f), "Type error");
          const auto tname = al_nth(int64_t{0}, hinfo);
          [[maybe_unused]] const auto _chk = [&]() -> AlVal {
            if (al_string_find(tname, "/", int64_t{0}) >= int64_t{0}) {
              throw std::runtime_error(al_str(al_cat("Module error: identifier cannot contain '/': ", tname)));
            } else {
              return true;
            }
          }();
          return xa_mod_collect_loop(
            al_tail(forms),
            modmap,
            topdefs,
            xa_avl_put(tname, al_nth(int64_t{1}, hinfo), toptypes),
            topadt,
            global_decls,
            mod_exptyps
          );
        }
      } else {
        return xa_mod_collect_loop(
          al_tail(forms),
          modmap,
          topdefs,
          toptypes,
          topadt,
          global_decls,
          mod_exptyps
        );
      }
    } else {
      return xa_mod_collect_loop(
        al_tail(forms),
        modmap,
        topdefs,
        toptypes,
        topadt,
        global_decls,
        mod_exptyps
      );
    }
  }
}

/// Validates an `:only (...)` import list against the target module's export table.
[[nodiscard]] AlVal xa_mod_parse_only_list(auto syms, auto tname, auto expmap, auto onlyset) {
  if (al_is_null(syms)) {
    return onlyset;
  } else {
    const auto s = xa_mod_check_no_slash_sym(al_head(syms), al_cat(":only import of ", tname));
    if (al_is_null(xa_sb_has_p(s, expmap))) {
      throw std::runtime_error(al_str(al_cat("Module error: symbol ", al_cat(s, al_cat(" is not exported by module ", tname)))));
    } else {
      return xa_mod_parse_only_list(al_tail(syms), tname, expmap, xa_avl_put(s, true, onlyset));
    }
  }
}

/// Parses `:as <alias>` and `:only (...)` clauses on an `(import ...)` declaration, rejecting duplicates or
/// unknown options.
[[nodiscard]] AlVal xa_mod_parse_imp_opts(auto opts, auto tname, auto expmap, auto alias, auto onlyset, auto hasonly) {
  if (al_is_null(opts)) {
    return al_list(alias, onlyset, hasonly);
  } else {
    const auto kw = al_head(opts);
    if (al_is_null(al_is_sym(kw))) {
      throw std::runtime_error(al_str(al_cat("Module error: invalid import option in import of ", tname)));
    } else {
      const auto ks = al_string_downcase(al_str(kw));
      if (al_equal(ks, ":as")) {
        if (!al_is_null(alias)) {
          throw std::runtime_error(al_str(al_cat("Module error: duplicate :as option in import of ", tname)));
        } else if (al_is_null(al_is_pair(al_tail(opts))) || al_is_null(al_is_sym(al_nth(int64_t{1}, opts)))) {
          throw std::runtime_error(al_str(al_cat("Module error: invalid :as option in import of ", tname)));
        } else {
          const auto al = al_string_downcase(al_str(al_nth(int64_t{1}, opts)));
          if (al_is_null(xa_mod_valid_seg_p(al))) {
            throw std::runtime_error(al_str(al_cat("Module error: invalid import alias ", al_str(al_nth(int64_t{1}, opts)))));
          } else {
            return xa_mod_parse_imp_opts(al_tail(al_tail(opts)), tname, expmap, al, onlyset, hasonly);
          }
        }
      } else if (al_equal(ks, ":only")) {
        if (al_truthy(hasonly) ||
          al_is_null(al_is_pair(al_tail(opts))) ||
          al_is_null(xa_proper_list_p(al_nth(int64_t{1}, opts)))) {
          throw std::runtime_error(al_str(al_cat("Module error: invalid :only option in import of ", tname)));
        } else {
          const auto os = xa_mod_parse_only_list(al_nth(int64_t{1}, opts), tname, expmap, nullptr);
          return xa_mod_parse_imp_opts(al_tail(al_tail(opts)), tname, expmap, alias, os, true);
        }
      } else {
        throw std::runtime_error(al_str(al_cat("Module error: unknown import option ", ks)));
      }
    }
  }
}

/// Binds unqualified imported names, rejecting conflicts with module-local or top-level definitions (deferred in
/// isolated Phase-1 XIF discovery where an unknown sibling type may still be provisional), imported macros, or
/// other imports.
[[nodiscard]] AlVal xa_mod_bind_unqual_keys(auto keys, auto tname, auto curmod, auto localdefs, auto unqual, auto macset, auto partial) {
  if (al_is_null(keys)) {
    return unqual;
  } else {
    const auto k = al_head(keys);
    if (al_is_null(partial) && (!al_is_null(curmod)) && (!(al_is_null(xa_sb_has_p(k, localdefs))))) {
      throw std::runtime_error(al_str(al_cat("Module error: ambiguous import of ", al_cat(k, al_cat(" conflicts with local definition in ", curmod)))));
    } else {
      [[maybe_unused]] const auto _mclash = [&]() -> AlVal {
        if ((!al_is_null(partial)) || (!al_is_null(curmod)) || al_is_null(xa_sb_has_p(k, localdefs))) {
          return true;
        } else if (!(al_is_null(xa_sb_has_p(k, macset)))) {
          throw std::runtime_error(al_str(al_cat("Module error: local definition of ", al_cat(k, al_cat(" conflicts with imported macro ", al_cat(tname, al_cat("/", k)))))));
        } else {
          throw std::runtime_error(al_str(al_cat("Module error: top-level definition of ", al_cat(k, al_cat(" conflicts with imported ", al_cat(tname, al_cat("/", k)))))));
        }
      }();
      const auto prev = xa_avl_get(k, unqual);
      const auto nq = al_cat(tname, al_cat("/", k));
      if ((!al_is_null(prev)) && (!(al_equal(al_tail(al_tail(prev)), nq)))) {
        throw std::runtime_error(al_str(al_cat("Module error: ambiguous unqualified import of ", al_cat(k, al_cat(" from ", al_cat(al_head(al_tail(prev)), al_cat(" and ", tname)))))));
      } else {
        return xa_mod_bind_unqual_keys(
          al_tail(keys),
          tname,
          curmod,
          localdefs,
          xa_avl_put(k, al_cons(tname, nq), unqual),
          macset,
          partial
        );
      }
    }
  }
}

/// Copies all keys from an AVL set `ks` into `dst` (used to union repeated `:as` `:only` import sets).
[[nodiscard]] AlVal xa_mod_avl_union(auto ks, auto dst) {
  if (al_is_null(ks)) {
    return dst;
  } else {
    return xa_mod_avl_union(al_tail(ks), xa_avl_put(al_head(ks), true, dst));
  }
}

/// Parses `:as <alias>` and `:only (...)` options on a deferred Phase-1 sibling `(import ...)` without validating export membership yet.
[[nodiscard]] AlVal xa_mod_parse_deferred_imp_opts(auto opts, auto tname, auto alias, auto hasonly) {
  if (al_is_null(opts)) {
    return alias;
  } else {
    const auto kw = al_head(opts);
    if (al_is_null(al_is_sym(kw))) {
      throw std::runtime_error(al_str(al_cat("Module error: invalid import option in import of ", tname)));
    } else {
      const auto ks = al_string_downcase(al_str(kw));
      if (al_equal(ks, ":as")) {
        if (!al_is_null(alias)) {
          throw std::runtime_error(al_str(al_cat("Module error: duplicate :as option in import of ", tname)));
        } else if (al_is_null(al_is_pair(al_tail(opts))) || al_is_null(al_is_sym(al_nth(int64_t{1}, opts)))) {
          throw std::runtime_error(al_str(al_cat("Module error: invalid :as option in import of ", tname)));
        } else {
          const auto al = al_string_downcase(al_str(al_nth(int64_t{1}, opts)));
          if (al_is_null(xa_mod_valid_seg_p(al))) {
            throw std::runtime_error(al_str(al_cat("Module error: invalid import alias ", al_str(al_nth(int64_t{1}, opts)))));
          } else {
            return xa_mod_parse_deferred_imp_opts(al_tail(al_tail(opts)), tname, al, hasonly);
          }
        }
      } else if (al_equal(ks, ":only")) {
        if (al_truthy(hasonly) ||
          al_is_null(al_is_pair(al_tail(opts))) ||
          al_is_null(xa_proper_list_p(al_nth(int64_t{1}, opts)))) {
          throw std::runtime_error(al_str(al_cat("Module error: invalid :only option in import of ", tname)));
        } else {
          return xa_mod_parse_deferred_imp_opts(al_tail(al_tail(opts)), tname, alias, true);
        }
      } else {
        throw std::runtime_error(al_str(al_cat("Module error: unknown import option ", ks)));
      }
    }
  }
}

/// Processes one `(import mod [:as alias] [:only ...])` form, validating module existence and updating
/// alias/unqualified maps.
[[nodiscard]] AlVal xa_mod_process_import(auto impform, auto curmod, auto localdefs, auto unqual, auto aliases, auto modmap, auto partial) {
  if (al_is_null(xa_proper_list_p(impform)) ||
    al_is_null(al_is_pair(al_tail(impform))) ||
    al_is_null(al_is_sym(al_nth(int64_t{1}, impform)))) {
    throw std::runtime_error(al_str("Module error: invalid import declaration"));
  } else {
    const auto tname = al_string_downcase(al_str(al_nth(int64_t{1}, impform)));
    if (al_is_null(xa_mod_valid_name_p(tname))) {
      throw std::runtime_error(al_str(al_cat("Module error: invalid module name ", al_str(al_nth(int64_t{1}, impform)))));
    } else if ((!al_is_null(curmod)) && al_equal(tname, curmod)) {
      throw std::runtime_error(al_str(al_cat("Module error: module cannot import itself: ", curmod)));
    } else {
      const auto mhit = xa_avl_get(tname, modmap);
      if (al_is_null(mhit)) {
        if (al_is_null(partial)) {
          throw std::runtime_error(al_str(al_cat("Module error: unknown module ", tname)));
        } else {
          const auto alias = xa_mod_parse_deferred_imp_opts(al_tail(al_tail(impform)), tname, nullptr, nullptr);
          const auto apfx = al_if(al_is_null(alias), [&]() { return tname; }, [&]() { return alias; });
          const auto aprev = xa_avl_get(apfx, aliases);
          if ((!al_is_null(aprev)) && (!(al_equal(al_head(al_tail(aprev)), tname)))) {
            throw std::runtime_error(al_str(al_cat("Module error: duplicate import alias ", apfx)));
          } else {
            return al_cons(unqual, xa_avl_put(apfx, al_list(tname, nullptr, nullptr, true), aliases));
          }
        }
      } else {
        const auto mrec = al_tail(mhit);
        const auto expmap = al_nth(int64_t{0}, mrec);
        const auto opts = xa_mod_parse_imp_opts(
          al_tail(al_tail(impform)),
          tname,
          expmap,
          nullptr,
          nullptr,
          nullptr
        );
        const auto alias = al_nth(int64_t{0}, opts);
        const auto onlyset = al_nth(int64_t{1}, opts);
        const auto hasonly = al_nth(int64_t{2}, opts);
        const auto allowed = al_if(al_truthy(hasonly), [&]() { return onlyset; }, [&]() { return expmap; });
        const auto qallowed = al_if(al_is_null(alias), [&]() { return expmap; }, [&]() { return allowed; });
        const auto apfx = al_if(al_is_null(alias), [&]() { return tname; }, [&]() { return alias; });
        const auto aprev = xa_avl_get(apfx, aliases);
        if ((!al_is_null(aprev)) && (!(al_equal(al_head(al_tail(aprev)), tname)))) {
          throw std::runtime_error(al_str(al_cat("Module error: duplicate import alias ", apfx)));
        } else {
          const auto mqallowed = [&]() -> AlVal {
            if (al_is_null(aprev)) {
              return qallowed;
            } else {
              return xa_mod_avl_union(
                xa_avl_keys_stk(al_list(al_nth(int64_t{1}, al_tail(aprev))), nullptr),
                qallowed
              );
            }
          }();
          const auto naliases = xa_avl_put(apfx, al_list(tname, mqallowed, expmap), aliases);
          if (al_is_null(alias)) {
            const auto keys = xa_avl_keys_stk(al_list(allowed), nullptr);
            const auto nunqual = xa_mod_bind_unqual_keys(
              keys,
              tname,
              curmod,
              localdefs,
              unqual,
              al_nth(int64_t{4}, mrec),
              partial
            );
            return al_cons(nunqual, naliases);
          } else {
            return al_cons(unqual, naliases);
          }
        }
      }
    }
  }
}

/// Tests whether a module exports a declared `struct` or `data` type of the given name.
[[nodiscard]] AlVal xa_mod_is_exported_type_p(auto tmod, auto nm, auto modmap) {
  const auto mhit = xa_avl_get(tmod, modmap);
  if (al_is_null(mhit)) {
    return nullptr;
  } else {
    const auto mrec = al_tail(mhit);
    return ((!(al_is_null(xa_sb_has_p(nm, al_nth(int64_t{0}, mrec))))) &&
      (!(al_is_null(xa_sb_has_p(nm, al_nth(int64_t{2}, mrec))))));
  }
}

/// Looks up the generic type-parameter arity of an exported type in another module, or nil if not exported.
[[nodiscard]] AlVal xa_mod_exported_type_arity(auto tmod, auto nm, auto modmap) {
  const auto mhit = xa_avl_get(tmod, modmap);
  if (al_is_null(mhit)) {
    return nullptr;
  } else {
    const auto mrec = al_tail(mhit);
    if (al_is_null(xa_sb_has_p(nm, al_nth(int64_t{0}, mrec)))) {
      return nullptr;
    } else {
      const auto thit = xa_avl_get(nm, al_nth(int64_t{2}, mrec));
      if (al_is_null(thit)) {
        return nullptr;
      } else {
        return al_tail(thit);
      }
    }
  }
}

/// Tests whether a name is recorded as a nullary ADT variant constructor in an `adtset` table.
[[nodiscard]] AlVal xa_mod_is_nullary_adt_p(auto nm, auto adtset) {
  const auto hit = xa_avl_get(nm, adtset);
  return ((!al_is_null(hit)) && al_eq(al_tail(hit), al_sym("nullary")));
}

/// Checks whether an unqualified name resolves to a local or imported nullary ADT variant (rather than a
/// pattern variable).
[[nodiscard]] AlVal xa_mod_is_adt_ctor_p(auto nm, auto unqual, auto env) {
  const auto curmod = al_nth(int64_t{0}, env);
  const auto adtset = al_nth(int64_t{3}, env);
  const auto modmap = al_nth(int64_t{6}, env);
  if ((!al_is_null(curmod)) && al_truthy(xa_mod_is_nullary_adt_p(nm, adtset))) {
    return true;
  } else {
    const auto uhit = xa_avl_get(nm, unqual);
    if (al_is_null(uhit)) {
      return nullptr;
    } else {
      const auto tmod = al_head(al_tail(uhit));
      const auto mhit = xa_avl_get(tmod, modmap);
      if (al_is_null(mhit)) {
        return nullptr;
      } else {
        const auto mrec = al_tail(mhit);
        return al_and(
          (!(al_is_null(xa_sb_has_p(nm, al_nth(int64_t{0}, mrec))))),
          [&]() -> AlVal {
            return xa_mod_is_nullary_adt_p(nm, al_nth(int64_t{3}, mrec));
          }
        );
      }
    }
  }
}

/// Resolves and qualifies a symbol reference (value or type) against lexical scope, aliases, local defs, and imports.
[[nodiscard]] AlVal xa_mod_rw_sym(auto s, auto lex, auto istype, auto env) {
  if (al_is_null(al_is_sym(s))) {
    return s;
  } else {
    const auto nm = al_string_downcase(al_str(s));
    if (al_equal(nm, "/") || al_equal(nm, "fx/") || al_equal(nm, "f64/")) {
      return s;
    } else if (al_is_null(istype) && (!(al_is_null(xa_sb_has_p(nm, lex))))) {
      return s;
    } else if (al_truthy(istype) && (!(al_is_null(xa_sb_has_p(nm, lex))))) {
      return s;
    } else {
      const auto curmod = al_nth(int64_t{0}, env);
      const auto defmap = al_nth(int64_t{1}, env);
      const auto typmap = al_nth(int64_t{2}, env);
      const auto unqual = al_nth(int64_t{4}, env);
      const auto aliases = al_nth(int64_t{5}, env);
      const auto modmap = al_nth(int64_t{6}, env);
      const auto sl = xa_mod_last_slash(nm, int64_t{0}, int64_t{-1});
      if (sl >= int64_t{0}) {
        const auto pfx = al_sub(nm, int64_t{0}, sl);
        const auto mem = al_sub(nm, (sl + int64_t{1}), al_len(nm));
        if (al_equal(al_len(pfx), int64_t{0}) || al_equal(al_len(mem), int64_t{0})) {
          throw std::runtime_error(al_str(al_cat("Module error: invalid qualified symbol ", nm)));
        } else {
          const auto ahit = xa_avl_get(pfx, aliases);
          if (al_is_null(ahit)) {
            const auto mhit = xa_avl_get(pfx, modmap);
            if (al_is_null(mhit)) {
              throw std::runtime_error(al_str(al_cat("Module error: undefined alias ", al_cat(pfx, al_cat(" in ", nm)))));
            } else if (al_is_null(xa_sb_has_p(mem, al_nth(int64_t{0}, al_tail(mhit))))) {
              throw std::runtime_error(al_str(al_cat("Module error: symbol ", al_cat(mem, al_cat(" is not exported by module ", pfx)))));
            } else {
              throw std::runtime_error(al_str(al_cat("Module error: module ", al_cat(pfx, al_cat(" is not imported for ", nm)))));
            }
          } else {
            const auto rec = al_tail(ahit);
            const auto tm = al_nth(int64_t{0}, rec);
            if (al_is_pair(al_tail(al_tail(al_tail(rec)))) && al_truthy(al_nth(int64_t{3}, rec))) {
              return al_sym(al_cat(tm, al_cat("/", mem)));
            } else if (al_is_null(xa_sb_has_p(mem, al_nth(int64_t{2}, rec)))) {
              throw std::runtime_error(al_str(al_cat("Module error: symbol ", al_cat(mem, al_cat(" is not exported by module ", tm)))));
            } else if (al_is_null(xa_sb_has_p(mem, al_nth(int64_t{1}, rec)))) {
              throw std::runtime_error(al_str(al_cat("Module error: symbol ", al_cat(mem, al_cat(" is not imported from module ", tm)))));
            } else {
              return al_sym(al_cat(tm, al_cat("/", mem)));
            }
          }
        }
      } else if (al_truthy(istype)) {
        if ((!al_is_null(curmod)) && (!(al_is_null(xa_sb_has_p(nm, typmap))))) {
          return al_sym(al_cat(curmod, al_cat("/", nm)));
        } else {
          const auto uhit = xa_avl_get(nm, unqual);
          if ((!al_is_null(uhit)) &&
            al_truthy(xa_mod_is_exported_type_p(al_head(al_tail(uhit)), nm, modmap))) {
            return al_sym(al_tail(al_tail(uhit)));
          } else {
            return s;
          }
        }
      } else if ((!al_is_null(curmod)) && (!(al_is_null(xa_sb_has_p(nm, defmap))))) {
        return al_sym(al_cat(curmod, al_cat("/", nm)));
      } else {
        const auto uhit = xa_avl_get(nm, unqual);
        if (!al_is_null(uhit)) {
          return al_sym(al_tail(al_tail(uhit)));
        } else {
          return s;
        }
      }
    }
  }
}

/// Explicit-stack helper qualifying all sub-expressions inside a compound type annotation during module rewriting.
[[nodiscard]] AlVal xa_mod_rw_type_list(auto xs, auto tpset, auto env, auto kstk) {
  if (al_is_null(xs)) {
    return xa_mod_rw_type_cont(nullptr, tpset, env, kstk);
  } else {
    return xa_mod_rw_type_eval(
      al_head(xs),
      tpset,
      env,
      al_cons(al_list(int64_t{0}, nullptr, al_tail(xs)), kstk)
    );
  }
}

/// Qualifies user-defined type names inside a type expression while preserving `!T` unique annotations and
/// type parameters.
[[nodiscard]] AlVal xa_mod_rw_type_eval(auto texpr, auto tpset, auto env, auto kstk) {
  if (al_is_sym(texpr)) {
    const auto s = al_str(texpr);
    if ((al_len(s) > int64_t{1}) &&
      (al_equal(al_at_c<0>(s), int64_t{33}) || al_equal(al_at_c<0>(s), int64_t{38}))) {
      return xa_mod_rw_type_cont(xa_nt_mod_rw_prefixed(texpr, tpset, env), tpset, env, kstk);
    } else {
      return xa_mod_rw_type_cont(xa_mod_rw_sym(texpr, tpset, true, env), tpset, env, kstk);
    }
  } else if (al_is_pair(texpr) &&
    al_is_sym(al_head(texpr)) &&
    al_equal(al_string_downcase(al_str(al_head(texpr))), "dyn") &&
    al_is_pair(al_tail(texpr)) &&
    al_is_null(al_tail(al_tail(texpr)))) {
    return xa_mod_rw_type_cont(
      al_list(al_head(texpr), xa_mod_rw_dyn_spec(al_nth(int64_t{1}, texpr), tpset, env)),
      tpset,
      env,
      kstk
    );
  } else if (al_is_pair(texpr) && al_truthy(xa_proper_list_p(texpr))) {
    return xa_mod_rw_type_list(texpr, tpset, env, kstk);
  } else {
    return xa_mod_rw_type_cont(texpr, tpset, env, kstk);
  }
}

/// Qualifies a `dyn` spec (Wave-T18): the trait name resolves like an impl header's trait, and the argument
/// types (effect arguments stay as written) through the type scope.
[[nodiscard]] AlVal xa_mod_rw_dyn_spec(auto spec, auto tpset, auto env) {
  if (al_is_sym(spec)) {
    return xa_mod_rw_sym(spec, nullptr, nullptr, env);
  } else if (al_is_pair(spec) && al_truthy(xa_proper_list_p(spec)) && al_is_sym(al_head(spec))) {
    return al_cons(xa_mod_rw_sym(al_head(spec), nullptr, nullptr, env), xa_mod_rw_type_all(al_tail(spec), tpset, env, nullptr));
  } else {
    return spec;
  }
}

/// Continuation step of `xa-mod-rw-type-eval` rebuilding rewritten compound type lists.
[[nodiscard]] AlVal xa_mod_rw_type_cont(auto val, auto tpset, auto env, auto kstk) {
  if (al_is_null(kstk)) {
    return val;
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
    const auto todo = al_nth(int64_t{2}, fr);
    if (al_is_null(todo)) {
      return xa_mod_rw_type_cont(al_reverse(ndone), tpset, env, rem);
    } else {
      return xa_mod_rw_type_eval(
        al_head(todo),
        tpset,
        env,
        al_cons(al_list(int64_t{0}, ndone, al_tail(todo)), rem)
      );
    }
  }
}

/// Entry point qualifying module-scoped type references in a surface type annotation written outside any lexical
/// scope (a top-level `type`, an `impl` header); a refinement spec's predicates see only its binder.
[[nodiscard]] AlVal xa_mod_rw_type(auto texpr, auto tpset, auto env) {
  return xa_mod_rw_type_lex(texpr, tpset, env, nullptr);
}

/// `xa-mod-rw-type` for an annotation written inside lexical scope `lex`: a refinement spec's predicates are qualified
/// as expressions with `lex` and the spec binder in scope, so a predicate naming a parameter or enclosing local that
/// shares a module helper's name keeps reading that local instead of becoming the helper. A spec is read through the
/// nullable `(? T)` and multi-value `(values T ...)` wrappers, the field types of a `(record ...)` and the key and element
/// types of a container the desugaring reads it through (`xa-mod-rw-wrap-types`, `xa-mod-rw-rec-items`,
/// `xa-mod-ctr-type-p`): qualified there as a plain type, `(? (i64 p (pos-p p)))`, `(record (:port (i64 p (pos-p p))))`
/// or `(vec (i64 p (pos-p p)))` left the module helper `pos-p` bare, unbound, or silently the top-level `pos-p` of the
/// same name.
[[nodiscard]] AlVal xa_mod_rw_type_lex(auto texpr, auto tpset, auto env, auto lex) {
  if (al_truthy(xa_mod_wrap_type_p(texpr))) {
    return al_cons(al_head(texpr), xa_mod_rw_wrap_types(al_tail(texpr), tpset, env, lex, nullptr));
  } else if (al_truthy(xa_rec_type_p(texpr))) {
    return al_cons(al_head(texpr), xa_mod_rw_rec_items(al_tail(texpr), tpset, env, lex, nullptr));
  } else if (al_truthy(xa_mod_ctr_type_p(texpr, env))) {
    return al_cons(xa_mod_rw_type_eval(al_head(texpr), tpset, env, nullptr), xa_mod_rw_wrap_types(al_tail(texpr), tpset, env, lex, nullptr));
  } else if (al_truthy(xa_mod_rspec_shape_p(texpr))) {
    return xa_mod_rw_rtype(texpr, tpset, env, lex);
  } else {
    return xa_mod_rw_type_eval(texpr, tpset, env, nullptr);
  }
}

/// True for a container annotation whose key and element types may carry refinement specs (`xa-ref-ctr-parts`): a
/// `list`, `vec`, `pvec` or `map` form, unique or length-indexed, whose head names no type the module sees.
[[nodiscard]] AlVal xa_mod_ctr_type_p(auto texpr, auto env) {
  return ((!(al_is_null(xa_ref_ctr_parts(texpr, nullptr)))) &&
    al_is_null(xa_mod_type_arity(al_head(texpr), env)));
}

/// True for a container annotation (`xa-mod-ctr-type-p`) whose key or element types reach an inline refinement spec
/// (`xa-mod-rspec-kind` 2) through `(? T)` wrappers, inline record fields and nested containers, the leaves the element
/// checks read (`xa-ref-spec-leaves`): `-> (vec (i64 p (> p (len result))))` is that container type, its spec reading
/// `result`, while `-> (vec (non-empty result))` stays a `(T pred)` return.
[[nodiscard]] AlVal xa_mod_ctr_spec_p(auto texpr, auto tpset, auto env) {
  return al_and(
    xa_mod_ctr_type_p(texpr, env),
    [&]() -> AlVal {
      return xa_mod_spec_leaf_p(al_tail(texpr), tpset, env, int64_t{0});
    }
  );
}

/// Worklist worker of `xa-mod-ctr-spec-p` over the types on `stk`, bounded by a node budget (nil past it).
[[nodiscard]] AlVal xa_mod_spec_leaf_p(auto stk, auto tpset, auto env, auto n) {
  if (al_is_null(al_is_pair(stk)) || (n > int64_t{4096})) {
    return nullptr;
  } else {
    const auto u = al_head(xa_ref_unwrap_opt(al_head(stk), int64_t{0}));
    if (al_truthy(xa_mod_rspec_shape_p(u)) &&
      al_equal(xa_mod_rspec_kind(u, tpset, env), int64_t{2})) {
      return true;
    } else if (al_truthy(xa_rec_type_p(u))) {
      return xa_mod_spec_leaf_p(
        xa_ref_rec_leaves(al_list(u), al_tail(stk)),
        tpset,
        env,
        (n + int64_t{1})
      );
    } else if (al_truthy(xa_mod_ctr_type_p(u, env))) {
      return xa_mod_spec_leaf_p(
        xa_append_fast(al_tail(u), al_tail(stk)),
        tpset,
        env,
        (n + int64_t{1})
      );
    } else {
      return xa_mod_spec_leaf_p(al_tail(stk), tpset, env, (n + int64_t{1}));
    }
  }
}

/// Qualifies the items of a record type under lexical scope `lex`: the type of a `(:k T)` / `(:k :opt T)` field through
/// `xa-mod-rw-type-lex`, and every other part (a key, the `:opt` marker, `&open` and its row, a malformed item) as a
/// plain type, as before; an improper tail stays verbatim for the record validator.
[[nodiscard]] AlVal xa_mod_rw_rec_items(auto items, auto tpset, auto env, auto lex, auto acc) {
  if (al_is_null(al_is_pair(items))) {
    return xa_rev_prepend(acc, items);
  } else {
    const auto a = al_head(items);
    const auto n = al_if((al_is_pair(a) && al_truthy(xa_proper_list_p(a))), [&]() { return xa_list_len(a); }, [&]() { return int64_t{0}; });
    return xa_mod_rw_rec_items(
      al_tail(items),
      tpset,
      env,
      lex,
      al_cons([&]() -> AlVal {
        if (al_equal(n, int64_t{2})) {
          return al_list(
            xa_mod_rw_type_eval(al_head(a), tpset, env, nullptr),
            xa_mod_rw_type_lex(al_nth(int64_t{1}, a), tpset, env, lex)
          );
        } else if (al_equal(n, int64_t{3})) {
          return al_list(
            xa_mod_rw_type_eval(al_head(a), tpset, env, nullptr),
            xa_mod_rw_type_eval(al_nth(int64_t{1}, a), tpset, env, nullptr),
            xa_mod_rw_type_lex(al_nth(int64_t{2}, a), tpset, env, lex)
          );
        } else {
          return xa_mod_rw_type_eval(a, tpset, env, nullptr);
        }
      }(), acc)
    );
  }
}

/// Cheap shape gate for a Wave-T12 refinement spec `(Base binder pred ...)` (a symbol base, a symbol binder and only
/// call-shaped predicates), so ordinary type annotations never pay for the module type-arity map.
[[nodiscard]] AlVal xa_mod_rspec_shape_p(auto texpr) {
  return al_and(
    al_is_pair(texpr),
    [&]() -> AlVal {
      return al_and(
        al_is_sym(al_head(texpr)),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(al_tail(texpr)),
            [&]() -> AlVal {
              return al_and(
                al_is_sym(al_nth(int64_t{1}, texpr)),
                [&]() -> AlVal {
                  return al_and(
                    al_is_pair(al_tail(al_tail(texpr))),
                    [&]() -> AlVal {
                      return al_and(
                        xa_proper_list_p(texpr),
                        [&]() -> AlVal {
                          return xa_ref_preds_shape_p(al_tail(al_tail(texpr)));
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

/// Qualifies a refinement spec annotation written inside lexical scope `lex`: the base as a type, and every predicate
/// as an EXPRESSION with `lex` and the binder in scope, so a predicate that calls a module function names that
/// function's qualified symbol while a parameter or local of the same name stays the local (an empty scope rewrote
/// `(def f ((lim i64) (y (i64 p (< p lim))))) ...)` to read the helper `m/lim`). A spec-shaped annotation that is not
/// a refinement (a type application) is qualified as a plain type, exactly as before.
[[nodiscard]] AlVal xa_mod_rw_rtype(auto texpr, auto tpset, auto env, auto lex) {
  if (al_equal(xa_mod_rspec_kind(texpr, tpset, env), int64_t{2})) {
    return al_cons(xa_mod_rw_type_eval(al_head(texpr), tpset, env, nullptr), al_cons(al_nth(int64_t{1}, texpr), xa_mod_rw_exprs(
      al_tail(al_tail(texpr)),
      xa_avl_put(xa_ref_low(al_nth(int64_t{1}, texpr)), true, lex),
      env
    )));
  } else {
    return xa_mod_rw_type_eval(texpr, tpset, env, nullptr);
  }
}

/// `xa-ref-spec-kind` of a spec-shaped module annotation, classified against every type the module sees: its own
/// and unqualified imported types, the top-level types and an alias-qualified head, so `(Box2 Elem (vec Elem))` over
/// a top-level or `:as`-imported two-parameter `Box2` stays a type application rather than a refinement of `Box2`.
/// A qualified or `:as`-imported head of resolved arity 0 (`a/Even`, `ga/Even`) is put in the map as such: absent, it
/// read as a non-atomic base, so a binder sharing any type's name (`p` beside `(struct P ...)`, `str`) turned the spec
/// into a type application that qualified the binder or left the module helper unbound.
[[nodiscard]] AlVal xa_mod_rspec_kind(auto texpr, auto tpset, auto env) {
  const auto ar = xa_mod_type_arity(al_head(texpr), env);
  const auto top = xa_nth_safe(int64_t{12}, env);
  if (al_is_int(ar) && (ar > int64_t{0})) {
    return int64_t{0};
  } else {
    const auto m = xa_mod_merge_arities(
      xa_avl_keys_stk(al_list(top), nullptr),
      top,
      xa_mod_all_types_env(env)
    );
    return xa_ref_spec_kind(
      texpr,
      al_if(al_equal(ar, int64_t{0}), [&]() { return xa_avl_put(xa_ref_low(al_head(texpr)), int64_t{0}, m); }, [&]() { return m; }),
      tpset
    );
  }
}

/// Adds each type arity of `src` that the module map `acc` does not already carry.
[[nodiscard]] AlVal xa_mod_merge_arities(auto ks, auto src, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else if (!(al_is_null(xa_avl_get(al_head(ks), acc)))) {
    return xa_mod_merge_arities(al_tail(ks), src, acc);
  } else {
    return xa_mod_merge_arities(
      al_tail(ks),
      src,
      xa_avl_put(al_head(ks), al_tail(xa_avl_get(al_head(ks), src)), acc)
    );
  }
}

/// Lexical scope a field type's refinement predicates see: the field's own name, which the generated constructor,
/// accessor and updater contracts all bind.
[[nodiscard]] AlVal xa_mod_field_lex(auto sp) {
  if (al_is_sym(al_head(sp)) && (!al_is_null(al_head(sp)))) {
    return xa_avl_put(xa_ref_low(al_head(sp)), true, nullptr);
  } else {
    return nullptr;
  }
}

/// Qualifies the inline invariant of a `(field T pred)` spec as an expression with the field name in scope, the
/// binder the generated constructor, updater and accessor contracts read; every other spec tail stays verbatim.
[[nodiscard]] AlVal xa_mod_rw_field_tail(auto sp, auto env) {
  const auto tl = al_tail(al_tail(sp));
  if (al_is_pair(tl) &&
    al_is_null(al_tail(tl)) &&
    al_is_pair(al_head(tl)) &&
    al_is_sym(al_head(sp)) &&
    (!al_is_null(al_head(sp)))) {
    return al_list(xa_mod_rw_expr(al_head(tl), xa_mod_field_lex(sp), env));
  } else {
    return tl;
  }
}

/// `xa-mtp-type` for a macro-template annotation inside template scope `sc`: a refinement spec keeps its binder and
/// has every predicate rewritten as template code with `sc` and the binder in scope, so a predicate calling a module
/// helper is qualified like any other template call instead of staying a bare, unbound name. A spec is read through the
/// `(? T)` and `(values T ...)` wrappers, the field types of a `(record ...)` (`xa-mtp-rec-items`) and a container's
/// key and element types (`xa-mod-ctr-type-p`) too, unless a hole stands for part of the element list, and through each
/// item after a hole head `(,ty T ...)`, which the hole may make any of those wrappers (`xa-mtp-hole-items`): read as
/// plain types, `(,ty (i64 p (pos-p p)) i64)` with `,ty` = `values`, a parameter, typed `let` or record field
/// `(,ty (i64 p (pos-p p)))` called a top-level `pos-p` at the use site.
[[nodiscard]] AlVal xa_mtp_rtype(auto texpr, auto tpset, auto mlex, auto env, auto sc) {
  if (al_is_pair(texpr) &&
    al_truthy(xa_proper_list_p(texpr)) &&
    al_truthy(xa_mtp_hole_p(al_head(texpr))) &&
    al_truthy(xa_mtp_no_hole_tail_p(al_tail(texpr)))) {
    return al_cons(xa_mtp_hole(al_head(texpr), mlex, env), xa_mtp_hole_items(al_tail(texpr), tpset, mlex, env, sc, nullptr));
  } else if (al_truthy(xa_mod_wrap_type_p(texpr)) && al_truthy(xa_mtp_no_hole_tail_p(al_tail(texpr)))) {
    return al_cons(al_head(texpr), xa_mtp_wrap_types(al_tail(texpr), tpset, mlex, env, sc, nullptr));
  } else if (al_truthy(xa_rec_type_p(texpr)) &&
    al_truthy(xa_proper_list_p(texpr)) &&
    al_truthy(xa_mtp_no_hole_tail_p(al_tail(texpr)))) {
    return al_cons(al_head(texpr), xa_mtp_rec_items(al_tail(texpr), tpset, mlex, env, sc, nullptr));
  } else if (al_truthy(xa_mod_ctr_type_p(texpr, env)) &&
    al_truthy(xa_mtp_no_hole_tail_p(al_tail(texpr)))) {
    return al_cons(xa_mtp_type(al_head(texpr), tpset, mlex, env), xa_mtp_wrap_types(al_tail(texpr), tpset, mlex, env, sc, nullptr));
  } else if (al_truthy(xa_mod_rspec_shape_p(texpr)) &&
    al_equal(xa_mod_rspec_kind(texpr, tpset, env), int64_t{2})) {
    return al_cons(xa_mtp_type(al_head(texpr), tpset, mlex, env), al_cons(al_nth(int64_t{1}, texpr), xa_mtp_list(
      al_tail(al_tail(texpr)),
      xa_mtp_bind(al_nth(int64_t{1}, texpr), sc),
      mlex,
      env,
      tpset
    )));
  } else {
    return xa_mtp_type(texpr, tpset, mlex, env);
  }
}

/// Rewrites the items after a hole head `(,ty X ...)`: a keyword-headed `(:k T)` / `(:k :opt T)` record field item as
/// `xa-mtp-rec-items` rewrites one (`,ty` may be `record`), any other item through `xa-mtp-rtype` under template scope
/// `sc`.
[[nodiscard]] AlVal xa_mtp_hole_items(auto items, auto tpset, auto mlex, auto env, auto sc, auto acc) {
  if (al_is_null(al_is_pair(items))) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(items);
    return xa_mtp_hole_items(
      al_tail(items),
      tpset,
      mlex,
      env,
      sc,
      al_cons([&]() -> AlVal {
        if (al_is_pair(a) &&
          al_truthy(xa_proper_list_p(a)) &&
          (!al_is_null(xa_rec_kw_name(al_head(a))))) {
          return al_head(xa_mtp_rec_items(al_list(a), tpset, mlex, env, sc, nullptr));
        } else {
          return xa_mtp_rtype(a, tpset, mlex, env, sc);
        }
      }(), acc)
    );
  }
}

/// Rewrites the items of a template record type: a `(:k T)` / `(:k :opt T)` field's type through `xa-mtp-rtype` under
/// template scope `sc`, every other part (a key, the `:opt` marker, a hole item, `&open` and its row) as a plain
/// template type, as before.
[[nodiscard]] AlVal xa_mtp_rec_items(auto items, auto tpset, auto mlex, auto env, auto sc, auto acc) {
  if (al_is_null(al_is_pair(items))) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(items);
    const auto n = al_if((al_is_pair(a) && al_is_null(xa_mtp_hole_p(a)) && al_truthy(xa_proper_list_p(a))), [&]() { return xa_list_len(a); }, [&]() { return int64_t{0}; });
    return xa_mtp_rec_items(
      al_tail(items),
      tpset,
      mlex,
      env,
      sc,
      al_cons([&]() -> AlVal {
        if (al_equal(n, int64_t{2})) {
          return al_list(
            xa_mtp_type(al_head(a), tpset, mlex, env),
            xa_mtp_rtype(al_nth(int64_t{1}, a), tpset, mlex, env, sc)
          );
        } else if (al_equal(n, int64_t{3})) {
          return al_list(
            xa_mtp_type(al_head(a), tpset, mlex, env),
            xa_mtp_type(al_nth(int64_t{1}, a), tpset, mlex, env),
            xa_mtp_rtype(al_nth(int64_t{2}, a), tpset, mlex, env, sc)
          );
        } else {
          return xa_mtp_type(a, tpset, mlex, env);
        }
      }(), acc)
    );
  }
}

/// True for the nullable `(? T)` and multi-value `(values T ...)` type wrappers, through which the desugaring reads a
/// refinement spec (`xa-ref-unwrap-opt`, `xa-ref-rw-values-slots`), as proper lists.
[[nodiscard]] AlVal xa_mod_wrap_type_p(auto texpr) {
  return al_and(
    al_is_pair(texpr),
    [&]() -> AlVal {
      return al_and(
        xa_proper_list_p(texpr),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(al_tail(texpr)),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                const auto hs = xa_ref_low2(al_head(texpr));
                return ((al_equal(hs, "?") && al_is_null(al_tail(al_tail(texpr)))) || al_equal(hs, "values"));
              }();
            }
          );
        }
      );
    }
  );
}

/// `xa-mod-rw-type-lex` over the elements of a type wrapper (`xa-mod-wrap-type-p`) under the same lexical scope.
[[nodiscard]] AlVal xa_mod_rw_wrap_types(auto ts, auto tpset, auto env, auto lex, auto acc) {
  if (al_is_null(al_is_pair(ts))) {
    return al_reverse(acc);
  } else {
    return xa_mod_rw_wrap_types(
      al_tail(ts),
      tpset,
      env,
      lex,
      al_cons(xa_mod_rw_type_lex(al_head(ts), tpset, env, lex), acc)
    );
  }
}

/// `xa-mtp-rtype` over the elements of a template type wrapper under the same template scope.
[[nodiscard]] AlVal xa_mtp_wrap_types(auto ts, auto tpset, auto mlex, auto env, auto sc, auto acc) {
  if (al_is_null(al_is_pair(ts))) {
    return al_reverse(acc);
  } else {
    return xa_mtp_wrap_types(
      al_tail(ts),
      tpset,
      mlex,
      env,
      sc,
      al_cons(xa_mtp_rtype(al_head(ts), tpset, mlex, env, sc), acc)
    );
  }
}

/// True when no tail of a template element list is an unquote hole, the dotted `(values . ,rest)` shape that
/// `xa-mtp-type` rewrites as one hole.
[[nodiscard]] AlVal xa_mtp_no_hole_tail_p(auto xs) {
  if (al_is_null(al_is_pair(xs))) {
    return true;
  } else if (al_truthy(xa_mtp_hole_p(xs))) {
    return nullptr;
  } else {
    return xa_mtp_no_hole_tail_p(al_tail(xs));
  }
}

/// Explicit-stack pattern rewriter qualifying struct/ADT heads and nullary variants while collecting bound
/// pattern variables (a bare top-level `else` head binds nothing; a nested `else` is a variable).
[[nodiscard]] AlVal xa_mod_pat_eval(auto pat, auto headp, auto env, auto pvars, auto kstk) {
  if (al_is_null(headp) && al_is_pair(pat) && al_truthy(xa_mpat_rich_p(pat))) {
    return xa_mod_pat_rich(pat, env, pvars, kstk);
  } else if (al_is_null(pat) || al_eq(pat, true) || al_is_int(pat) || al_is_str(pat)) {
    return xa_mod_pat_cont(pat, pvars, env, kstk);
  } else if (al_is_sym(pat)) {
    const auto sn = al_string_downcase(al_str(pat));
    if (al_equal(sn, "_") ||
      al_equal(sn, "nil") ||
      al_equal(sn, "t") ||
      (al_equal(sn, "else") && al_is_null(kstk))) {
      return xa_mod_pat_cont(pat, pvars, env, kstk);
    } else if (al_truthy(headp)) {
      return xa_mod_pat_cont(xa_mod_rw_sym(pat, nullptr, nullptr, env), pvars, env, kstk);
    } else if ((xa_mod_last_slash(sn, int64_t{0}, int64_t{-1}) >= int64_t{0}) ||
      al_truthy(xa_mod_is_adt_ctor_p(sn, al_nth(int64_t{4}, env), env))) {
      return xa_mod_pat_cont(xa_mod_rw_sym(pat, nullptr, nullptr, env), pvars, env, kstk);
    } else if (al_is_null(xa_mod_is_nullary_adt_p(sn, al_nth(int64_t{3}, env))) &&
      al_is_null(xa_avl_get(sn, al_nth(int64_t{4}, env))) &&
      al_truthy(xa_mod_is_nullary_adt_p(sn, xa_nth_safe(int64_t{13}, env)))) {
      return xa_mod_pat_cont(pat, pvars, env, kstk);
    } else {
      return xa_mod_pat_cont(pat, xa_avl_put(sn, true, pvars), env, kstk);
    }
  } else if (al_is_null(al_is_pair(pat))) {
    return xa_mod_pat_cont(pat, pvars, env, kstk);
  } else {
    const auto hd = al_head(pat);
    if (al_is_null(al_is_sym(hd))) {
      return xa_mod_pat_cont(pat, pvars, env, kstk);
    } else {
      const auto hn = al_string_downcase(al_str(hd));
      if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
        return xa_mod_pat_cont(pat, pvars, env, kstk);
      } else if (al_is_null(xa_proper_list_p(al_tail(pat)))) {
        throw std::runtime_error(al_str((al_equal(hn, "or") ? "match: invalid or pattern" : "match: invalid pattern list")));
      } else {
        const auto nhd = al_if((al_equal(hn, "cons") || al_equal(hn, "vec") || al_equal(hn, "list") || al_equal(hn, "or")), [&]() { return hd; }, [&]() { return xa_mod_rw_sym(hd, nullptr, nullptr, env); });
        return xa_mod_pat_list(
          al_tail(pat),
          env,
          pvars,
          al_cons(al_list(int64_t{0}, al_list(nhd)), kstk)
        );
      }
    }
  }
}

/// Rewrites a pattern holding record or type patterns: plain sub-patterns through `xa-mod-pat-eval`, types qualified
/// as types, defaults as expressions in the enclosing scope `pvars`; keys stay literal and puns bind their key name.
[[nodiscard]] AlVal xa_mod_pat_rich(auto pat, auto env, auto pvars, auto kstk) {
  const auto r = xa_mod_pat_rich_slots(xa_mpat_pslots_full(pat), env, pvars, pvars, nullptr);
  return xa_mod_pat_cont(xa_mpat_pfill_full(pat, al_head(r)), al_tail(r), env, kstk);
}

/// Rewrites the full slots of a rich pattern; returns `(values . pvars)`.
[[nodiscard]] AlVal xa_mod_pat_rich_slots(auto slots, auto env, auto lex, auto pvars, auto acc) {
  if (al_is_null(slots)) {
    return al_cons(al_reverse(acc), pvars);
  } else {
    const auto s = al_head(slots);
    const auto k = al_head(s);
    const auto v = al_nth(int64_t{1}, s);
    if (al_equal(k, "P")) {
      const auto r = xa_mod_pat_eval(v, nullptr, env, pvars, nullptr);
      return xa_mod_pat_rich_slots(al_tail(slots), env, lex, al_tail(r), al_cons(al_head(r), acc));
    } else if (al_equal(k, "B")) {
      return xa_mod_pat_rich_slots(
        al_tail(slots),
        env,
        lex,
        xa_avl_put(al_string_downcase(al_str(v)), true, pvars),
        al_cons(v, acc)
      );
    } else if (al_equal(k, "T")) {
      return xa_mod_pat_rich_slots(
        al_tail(slots),
        env,
        lex,
        pvars,
        al_cons(xa_mod_rw_type(v, xa_nth_safe(int64_t{11}, env), env), acc)
      );
    } else {
      return xa_mod_pat_rich_slots(
        al_tail(slots),
        env,
        lex,
        pvars,
        al_cons(xa_mod_rw_expr(v, lex, env), acc)
      );
    }
  }
}

/// Module rewrite of `if-some` / `when-some` / `if-match` / `when-match` with their scoping: each binding-list
/// initializer sees the earlier binders, the then-branch (body) sees every binder, the else-branch none.
[[nodiscard]] AlVal xa_mod_rw_bform(auto hd, auto hn, auto args, auto lex, auto env) {
  if (al_truthy(xa_str_in(hn, "if-match", "when-match"))) {
    if (al_is_pair(args) && al_is_pair(al_tail(args))) {
      const auto pr = xa_mod_pat_eval(al_head(args), nullptr, env, lex, nullptr);
      const auto ne = xa_mod_rw_expr(al_nth(int64_t{1}, args), lex, env);
      const auto nthen = xa_mod_rw_exprs(
        al_if(al_equal(hn, "if-match"), [&]() { return xa_list_head_n(al_tail(al_tail(args)), int64_t{1}); }, [&]() { return al_tail(al_tail(args)); }),
        al_tail(pr),
        env
      );
      const auto nelse = al_if(al_equal(hn, "if-match"), [&]() { return xa_mod_rw_exprs(xa_list_tail_safe(args, int64_t{3}), lex, env); }, [&]() { return nullptr; });
      return al_cons(hd, al_cons(al_head(pr), al_cons(ne, xa_append_fast(nthen, nelse))));
    } else {
      return al_cons(hd, args);
    }
  } else if (al_is_pair(args)) {
    const auto sr = xa_mod_rw_some_spec(al_head(args), lex, env);
    const auto nthen = xa_mod_rw_exprs(
      al_if(al_equal(hn, "if-some"), [&]() { return xa_list_head_n(al_tail(args), int64_t{1}); }, [&]() { return al_tail(args); }),
      al_tail(sr),
      env
    );
    const auto nelse = al_if(al_equal(hn, "if-some"), [&]() { return xa_mod_rw_exprs(xa_list_tail_safe(args, int64_t{2}), lex, env); }, [&]() { return nullptr; });
    return al_cons(hd, al_cons(al_head(sr), xa_append_fast(nthen, nelse)));
  } else {
    return al_cons(hd, args);
  }
}

/// First `n` elements of a list.
[[nodiscard]] AlVal xa_list_head_n(auto xs, auto n) {
  return xa_list_head_n_acc(xs, n, nullptr);
}

/// Worker of `xa-list-head-n`.
[[nodiscard]] AlVal xa_list_head_n_acc(auto xs, auto n, auto acc) {
  if ((n <= int64_t{0}) || al_is_null(al_is_pair(xs))) {
    return al_reverse(acc);
  } else {
    return xa_list_head_n_acc(al_tail(xs), (n - int64_t{1}), al_cons(al_head(xs), acc));
  }
}

/// Rewrites an `if-some` binding spec (single pair or binding list); returns `(spec . lex-with-binders)`.
[[nodiscard]] AlVal xa_mod_rw_some_spec(auto spec, auto lex, auto env) {
  if (al_is_pair(spec) && al_is_sym(al_head(spec)) && (!al_is_null(al_head(spec)))) {
    return al_cons(al_cons(al_head(spec), xa_mod_rw_exprs(al_tail(spec), lex, env)), xa_avl_put(al_string_downcase(al_str(al_head(spec))), true, lex));
  } else {
    return xa_mod_rw_some_ents(spec, lex, env, nullptr);
  }
}

/// Rewrites binding-list entries `(x e)` / `((x T) e)` in order, each initializer under the earlier binders.
[[nodiscard]] AlVal xa_mod_rw_some_ents(auto bs, auto lex, auto env, auto acc) {
  if (al_is_null(al_is_pair(bs))) {
    return al_cons(al_reverse(acc), lex);
  } else {
    const auto b = al_head(bs);
    const auto lhs = al_if(al_is_pair(b), [&]() { return al_head(b); }, [&]() { return nullptr; });
    const auto x = al_if(al_is_pair(lhs), [&]() { return al_head(lhs); }, [&]() { return lhs; });
    const auto nlhs = xa_mod_rw_bnd_pair(b, lex, nullptr, env);
    const auto nb = al_if(al_is_pair(b), [&]() { return al_cons(nlhs, xa_mod_rw_exprs(al_tail(b), lex, env)); }, [&]() { return b; });
    return xa_mod_rw_some_ents(
      al_tail(bs),
      al_if((al_is_sym(x) && (!al_is_null(x))), [&]() { return xa_avl_put(al_string_downcase(al_str(x)), true, lex); }, [&]() { return lex; }),
      env,
      al_cons(nb, acc)
    );
  }
}

/// Explicit-stack helper rewriting subpattern lists inside compound `match` patterns during module expansion.
[[nodiscard]] AlVal xa_mod_pat_list(auto xs, auto env, auto pvars, auto kstk) {
  if (al_is_null(xs)) {
    return xa_mod_pat_cont(nullptr, pvars, env, kstk);
  } else {
    return xa_mod_pat_eval(
      al_head(xs),
      nullptr,
      env,
      pvars,
      al_cons(al_list(int64_t{1}, nullptr, al_tail(xs)), kstk)
    );
  }
}

/// Continuation step of `xa-mod-pat-eval` reconstructing rewritten patterns and threading collected pattern variables.
[[nodiscard]] AlVal xa_mod_pat_cont(auto val, auto pvars, auto env, auto kstk) {
  if (al_is_null(kstk)) {
    return al_cons(val, pvars);
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    if (al_equal(al_head(fr), int64_t{0})) {
      return xa_mod_pat_cont(xa_append_fast(al_nth(int64_t{1}, fr), val), pvars, env, rem);
    } else {
      const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
      const auto todo = al_nth(int64_t{2}, fr);
      if (al_is_null(todo)) {
        return xa_mod_pat_cont(al_reverse(ndone), pvars, env, rem);
      } else {
        return xa_mod_pat_eval(
          al_head(todo),
          nullptr,
          env,
          pvars,
          al_cons(al_list(int64_t{1}, ndone, al_tail(todo)), rem)
        );
      }
    }
  }
}

/// Qualifies the type annotation on a typed `let` binder `((x T) init)` while leaving the bound variable name bare; a
/// malformed binder (no type, extra elements, or a dotted tail) keeps its shape so `xa-mac-rw-bnd-type-in` rejects it.
/// The binder's own name is in scope for its spec, as in the check `xa-ref-rw-let-bnds` / `xa-ref-fold-letstar` emit:
/// left out, `(let (((lim (i64 p (= p lim))) x)) ...)` beside a module helper `lim` read the helper `m/lim`.
[[nodiscard]] AlVal xa_mod_rw_bnd_pair(auto b, auto lex, auto tpset, auto env) {
  if (al_is_pair(b)) {
    const auto lhs = al_head(b);
    if (al_is_pair(lhs) && al_is_pair(al_tail(lhs))) {
      const auto tps = al_if(al_is_null(tpset), [&]() { return xa_nth_safe(int64_t{11}, env); }, [&]() { return tpset; });
      const auto slex = al_if((al_is_sym(al_head(lhs)) && (!al_is_null(al_head(lhs)))), [&]() { return xa_avl_put(al_string_downcase(al_str(al_head(lhs))), true, lex); }, [&]() { return lex; });
      return al_cons(al_head(lhs), al_cons(xa_mod_rw_type_lex(al_nth(int64_t{1}, lhs), tps, env, slex), al_tail(al_tail(lhs))));
    } else {
      return lhs;
    }
  } else {
    return b;
  }
}

/// Explicit-stack helper rewriting a list of module expressions under the same lexical scope.
[[nodiscard]] AlVal xa_mod_rw_expr_list(auto xs, auto lex, auto env, auto kstk) {
  if (al_is_null(xs)) {
    return xa_mod_rw_expr_cont(nullptr, lex, env, kstk);
  } else {
    return xa_mod_rw_expr_eval(
      al_head(xs),
      lex,
      env,
      al_cons(al_list(int64_t{0}, nullptr, al_tail(xs), lex), kstk)
    );
  }
}

/// Extends a module-rewriting lexical scope AVL set with all variables bound by a `let`/`let*` binding list.
[[nodiscard]] AlVal xa_mod_lex_add_bnds(auto bnds, auto set) {
  if (al_is_null(bnds)) {
    return set;
  } else {
    const auto b = al_head(bnds);
    const auto nm = al_if(al_is_pair(b), [&]() { return al_string_downcase(al_str(xa_mac_bnd_var(b))); }, [&]() { return al_string_downcase(al_str(b)); });
    return xa_mod_lex_add_bnds(al_tail(bnds), xa_avl_put(nm, true, set));
  }
}

/// Tests whether a `let` binding list consists strictly of 2-element `(lhs rhs)` pairs before module rewriting.
[[nodiscard]] AlVal xa_mod_bnds_pair_list_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_null(al_is_pair(xs))) {
    return nullptr;
  } else {
    const auto b = al_head(xs);
    if (al_is_pair(b) && al_is_pair(al_tail(b)) && al_is_null(al_tail(al_tail(b)))) {
      return xa_mod_bnds_pair_list_p(al_tail(xs));
    } else {
      return nullptr;
    }
  }
}

/// Tests whether `xs` is a proper (nil-terminated) list before module rewriting.
[[nodiscard]] AlVal xa_mod_proper_list_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_null(al_is_pair(xs))) {
    return nullptr;
  } else {
    return xa_mod_proper_list_p(al_tail(xs));
  }
}

/// Tests whether `xs` is a proper list whose every element is a non-empty proper list (for cond/case/match clauses).
[[nodiscard]] AlVal xa_mod_all_proper_pairs_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_null(al_is_pair(xs))) {
    return nullptr;
  } else if (al_is_pair(al_head(xs)) && al_truthy(xa_mod_proper_list_p(al_tail(al_head(xs))))) {
    return xa_mod_all_proper_pairs_p(al_tail(xs));
  } else {
    return nullptr;
  }
}

/// ---- flow analysis: which quasiquote nodes / quoted symbols of a module's macros (and of the helper functions
/// whose result reaches a macro result) can become part of an expansion ----
/// fl is t when the value of the expression may reach the macro result (the default for anything the analysis does
/// not positively know to be consumed as data). The only constructs that stop the flow are listed in
/// xa-mfl-consume-p (comparisons, predicates, arithmetic, string builders), conditions of if/cond, case keys and
/// the key/probe arguments of lookups (assoc/member/map-get/get). acc collects the nodes (pairs) that are
/// templates and, as strings, the names of variables and functions that were seen in a flowing position (fv, the
/// set of those names from the previous pass, makes let-bound variables and helper results flow: fixpoint).
/// Builtins that consume arguments as data (predicates, comparisons, arithmetic, string builders), stopping
/// macro-template flow.
[[nodiscard]] AlVal xa_mfl_consume_p(auto hn) {
  return (al_equal(hn, "equal") ||
    al_equal(hn, "eq") ||
    al_equal(hn, "null") ||
    al_equal(hn, "not") ||
    al_equal(hn, "pairp") ||
    al_equal(hn, "symbolp") ||
    al_equal(hn, "numberp") ||
    al_equal(hn, "stringp") ||
    al_equal(hn, "atom") ||
    al_equal(hn, "length") ||
    al_equal(hn, "len") ||
    al_equal(hn, "has") ||
    al_equal(hn, "map-has") ||
    al_equal(hn, "str") ||
    al_equal(hn, "cat") ||
    al_equal(hn, "format-sexp") ||
    al_equal(hn, "error") ||
    al_equal(hn, "=") ||
    al_equal(hn, "<") ||
    al_equal(hn, ">") ||
    al_equal(hn, "<=") ||
    al_equal(hn, ">=") ||
    al_equal(hn, "+") ||
    al_equal(hn, "-") ||
    al_equal(hn, "*") ||
    al_equal(hn, "/") ||
    al_equal(hn, "mod") ||
    al_equal(hn, "fx=") ||
    al_equal(hn, "fx<") ||
    al_equal(hn, "fx>") ||
    al_equal(hn, "fx<=") ||
    al_equal(hn, "fx>=") ||
    al_equal(hn, "fx+") ||
    al_equal(hn, "fx-"));
}

/// results are (parts of) their arguments: the arguments flow when the call's value does
[[nodiscard]] AlVal xa_mfl_derive_p(auto hn) {
  return (al_equal(hn, "car") ||
    al_equal(hn, "cdr") ||
    al_equal(hn, "cadr") ||
    al_equal(hn, "cddr") ||
    al_equal(hn, "caar") ||
    al_equal(hn, "nth") ||
    al_equal(hn, "first") ||
    al_equal(hn, "second") ||
    al_equal(hn, "third") ||
    al_equal(hn, "rest") ||
    al_equal(hn, "last"));
}

/// Table-lookup primitives (`assoc`, `member`, `map-get`, `get`) whose quoted key probes do not flow into macro output.
[[nodiscard]] AlVal xa_mfl_lookup_p(auto hn) {
  return (al_equal(hn, "assoc") ||
    al_equal(hn, "member") ||
    al_equal(hn, "map-get") ||
    al_equal(hn, "get"));
}

/// Pointer-identity (`eq`) list membership check matching AST cons nodes collected by macro-hygiene flow analysis.
[[nodiscard]] AlVal xa_mfl_memq(auto x, auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_eq(x, al_head(xs))) {
    return true;
  } else {
    return xa_mfl_memq(x, al_tail(xs));
  }
}

/// Checks whether a symbol appears in the current flowing-names AVL set `fv` during macro-hygiene fixpoint iteration.
[[nodiscard]] AlVal xa_mfl_name_in_p(auto v, auto fv) {
  return (al_is_sym(v) &&
    (!al_is_null(v)) &&
    (!(al_is_null(xa_sb_has_p(al_string_downcase(al_str(v)), fv)))));
}

/// Tests whether any variable in a `bind`/`mv-let` binder list is in the flowing-names set `fv`.
[[nodiscard]] AlVal xa_mfl_names_in_p(auto vs, auto fv) {
  if (al_is_null(al_is_pair(vs))) {
    return nullptr;
  } else if (al_truthy(xa_mfl_name_in_p(al_head(vs), fv))) {
    return true;
  } else {
    return xa_mfl_names_in_p(al_tail(vs), fv);
  }
}

/// Recognizes `(quote ...)` forms during macro-hygiene flow analysis.
[[nodiscard]] AlVal xa_mfl_quote_form_p(auto x) {
  return (al_is_pair(x) &&
    al_is_sym(al_head(x)) &&
    al_equal(al_string_downcase(al_str(al_head(x))), "quote") &&
    al_is_pair(al_tail(x)));
}

/// Recognizes quoted definition heads (`'def`, `'defun`, `'def-`, `'defun-local`, `'defmacro`) in `(list ...)` builders.
[[nodiscard]] AlVal xa_mfl_definer_quote_p(auto x) {
  return al_and(
    xa_mfl_quote_form_p(x),
    [&]() -> AlVal {
      return al_and(
        al_is_sym(al_nth(int64_t{1}, x)),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto s = al_string_downcase(al_str(al_nth(int64_t{1}, x)));
            return (al_equal(s, "def") ||
              al_equal(s, "defun") ||
              al_equal(s, "def-") ||
              al_equal(s, "defun-local") ||
              al_equal(s, "defmacro"));
          }();
        }
      );
    }
  );
}

/// Thin recursive dispatch helper invoking `xa-mfl-expr` on a subexpression during macro-hygiene flow analysis.
[[nodiscard]] AlVal xa_mfl_sub(auto e, auto fl, auto fv, auto acc) {
  return xa_mfl_expr(e, fl, fv, acc);
}

/// Folds `xa-mfl-sub` across an expression list under a uniform flow flag `fl`.
[[nodiscard]] AlVal xa_mfl_list(auto xs, auto fl, auto fv, auto acc) {
  if (al_is_pair(xs)) {
    return xa_mfl_list(al_tail(xs), fl, fv, xa_mfl_sub(al_head(xs), fl, fv, acc));
  } else {
    return acc;
  }
}

/// lookup arguments: quoted probes are only compared, the other arguments (the table) flow with the call
/// a table that is itself computed (a call) and probed with a quoted key is data: its quoted keys must keep matching the
/// plain probe, so it is not a template and the helpers building it keep their run-time values
/// Recognizes non-quote call expressions so computed lookup tables probed by quoted keys stay unrewritten data.
[[nodiscard]] AlVal xa_mfl_call_form_p(auto x) {
  return (al_is_pair(x) && al_is_sym(al_head(x)) && (!al_truthy(xa_mfl_quote_form_p(x))));
}

/// Checks whether any argument to a lookup call is a quoted probe literal.
[[nodiscard]] AlVal xa_mfl_any_quote_p(auto xs) {
  if (!al_is_pair(xs)) {
    return nullptr;
  } else if (al_truthy(xa_mfl_quote_form_p(al_head(xs)))) {
    return true;
  } else {
    return xa_mfl_any_quote_p(al_tail(xs));
  }
}

/// Propagates macro-hygiene flow to lookup table arguments while excluding quoted probes and computed tables
/// probed by quotes.
[[nodiscard]] AlVal xa_mfl_lookup_args_in(auto xs, auto fl, auto qp, auto fv, auto acc) {
  if (al_is_pair(xs)) {
    return xa_mfl_lookup_args_in(
      al_tail(xs),
      fl,
      qp,
      fv,
      xa_mfl_sub(
        al_head(xs),
        al_and(
          fl,
          [&]() -> AlVal {
            return ((!al_truthy(xa_mfl_quote_form_p(al_head(xs)))) &&
              (!(al_truthy(qp) && al_truthy(xa_mfl_call_form_p(al_head(xs))))));
          }
        ),
        fv,
        acc
      )
    );
  } else {
    return acc;
  }
}

/// Entry point propagating macro-hygiene flow across `assoc`/`member`/`map-get`/`get` call arguments.
[[nodiscard]] AlVal xa_mfl_lookup_args(auto xs, auto fl, auto fv, auto acc) {
  return xa_mfl_lookup_args_in(xs, fl, xa_mfl_any_quote_p(xs), fv, acc);
}

/// (list 'def 'name ...) builds a definition: the quoted name belongs to the use site
[[nodiscard]] AlVal xa_mfl_list_args(auto xs, auto fv, auto acc) {
  if (al_is_pair(xs) &&
    al_truthy(xa_mfl_definer_quote_p(al_head(xs))) &&
    al_is_pair(al_tail(xs))) {
    return xa_mfl_list(
      al_tail(al_tail(xs)),
      true,
      fv,
      xa_mfl_sub(
        al_nth(int64_t{1}, xs),
        (!(al_truthy(xa_mfl_quote_form_p(al_nth(int64_t{1}, xs))))),
        fv,
        acc
      )
    );
  } else {
    return xa_mfl_list(xs, true, fv, acc);
  }
}

/// Explicit-stack walk over a `quasiquote` body propagating macro-hygiene flow to depth-0 unquotes (except
/// quoted `',x` data).
[[nodiscard]] AlVal xa_mfl_qq_loop(auto stk, auto fl, auto fv, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto top = al_head(stk);
    const auto q = al_head(top);
    const auto depth = al_tail(top);
    const auto rem = al_tail(stk);
    if (al_is_null(al_is_pair(q))) {
      return xa_mfl_qq_loop(rem, fl, fv, acc);
    } else {
      const auto hd = al_head(q);
      const auto tl = al_tail(q);
      if (al_is_sym(hd) && al_equal(al_string_downcase(al_str(hd)), "__xa_vec_lit")) {
        return xa_mfl_qq_loop(xa_chk_push_qq_list(tl, depth, rem), fl, fv, acc);
      } else if (al_is_sym(hd) &&
        (al_equal(al_string_downcase(al_str(hd)), "unquote") ||
          al_equal(al_string_downcase(al_str(hd)), "unquote-splicing")) &&
        al_is_pair(tl) &&
        al_is_null(al_tail(tl))) {
        if (al_equal(depth, int64_t{0})) {
          return xa_mfl_qq_loop(rem, fl, fv, xa_mfl_sub(al_head(tl), fl, fv, acc));
        } else {
          return xa_mfl_qq_loop(al_cons(al_cons(al_head(tl), (depth - int64_t{1})), rem), fl, fv, acc);
        }
      } else if (al_is_sym(hd) &&
        al_equal(al_string_downcase(al_str(hd)), "quasiquote") &&
        al_is_pair(tl) &&
        al_is_null(al_tail(tl))) {
        return xa_mfl_qq_loop(al_cons(al_cons(al_head(tl), (depth + int64_t{1})), rem), fl, fv, acc);
      } else if (al_is_sym(hd) &&
        al_equal(al_string_downcase(al_str(hd)), "quote") &&
        al_equal(depth, int64_t{0}) &&
        al_is_pair(tl) &&
        al_is_null(al_tail(tl)) &&
        al_truthy(xa_mtp_hole_p(al_head(tl)))) {
        return xa_mfl_qq_loop(
          rem,
          fl,
          fv,
          xa_mfl_sub(al_nth(int64_t{1}, al_head(tl)), nullptr, fv, acc)
        );
      } else {
        return xa_mfl_qq_loop(
          al_cons(al_cons(hd, depth), al_cons(al_cons(tl, depth), rem)),
          fl,
          fv,
          acc
        );
      }
    }
  }
}

/// Propagates macro-hygiene flow across `cond` clauses, treating tests as non-flowing data and bodies as flowing.
[[nodiscard]] AlVal xa_mfl_clauses(auto cls, auto fl, auto fv, auto acc) {
  if (al_is_null(al_is_pair(cls))) {
    return acc;
  } else {
    const auto cl = al_head(cls);
    return xa_mfl_clauses(
      al_tail(cls),
      fl,
      fv,
      [&]() -> AlVal {
        if (al_is_null(al_is_pair(cl))) {
          return acc;
        } else if (al_is_null(al_is_pair(al_tail(cl)))) {
          return xa_mfl_sub(al_head(cl), fl, fv, acc);
        } else {
          return xa_mfl_list(al_tail(cl), fl, fv, xa_mfl_sub(al_head(cl), nullptr, fv, acc));
        }
      }()
    );
  }
}

/// Propagates macro-hygiene flow across `case`/`match`/`recv-match` clause bodies while skipping keys/patterns.
[[nodiscard]] AlVal xa_mfl_body_clauses(auto cls, auto fl, auto fv, auto acc) {
  if (al_is_null(al_is_pair(cls))) {
    return acc;
  } else {
    const auto cl = al_head(cls);
    return xa_mfl_body_clauses(
      al_tail(cls),
      fl,
      fv,
      al_if(al_is_pair(cl), [&]() { return xa_mfl_list(al_tail(cl), fl, fv, acc); }, [&]() { return acc; })
    );
  }
}

/// Propagates macro-hygiene flow into `let`/`let*` initializers only when their bound variable name is in `fv`.
[[nodiscard]] AlVal xa_mfl_let_bnds(auto bnds, auto fv, auto acc) {
  if (al_is_null(al_is_pair(bnds))) {
    return acc;
  } else {
    const auto b = al_head(bnds);
    return xa_mfl_let_bnds(
      al_tail(bnds),
      fv,
      [&]() -> AlVal {
        if (al_is_pair(b) && al_is_pair(al_tail(b))) {
          return xa_mfl_sub(
            al_nth(int64_t{1}, b),
            xa_mfl_name_in_p(
              al_if(al_is_pair(al_head(b)), [&]() { return al_head(al_head(b)); }, [&]() { return al_head(b); }),
              fv
            ),
            fv,
            acc
          );
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Records flowing call nodes/callees and dispatches argument flow rules for consumer, derive, lookup,
/// `list`, and general calls.
[[nodiscard]] AlVal xa_mfl_call(auto e, auto hd, auto hn, auto tl, auto fl, auto fv, auto acc) {
  const auto acc1 = al_if((al_truthy(fl) && (!al_is_null(hd))), [&]() { return al_cons(e, al_cons(hn, acc)); }, [&]() { return acc; });
  if (al_truthy(xa_mfl_consume_p(hn))) {
    return xa_mfl_list(tl, nullptr, fv, acc1);
  } else if (al_truthy(xa_mfl_derive_p(hn))) {
    return xa_mfl_list(tl, fl, fv, acc1);
  } else if (al_truthy(xa_mfl_lookup_p(hn))) {
    return xa_mfl_lookup_args(tl, fl, fv, acc1);
  } else if (al_equal(hn, "map-get-or") || al_equal(hn, "get-or")) {
    if (al_is_pair(tl) && al_is_pair(al_tail(tl))) {
      const auto acc2 = xa_mfl_lookup_args(al_list(al_head(tl), al_nth(int64_t{1}, tl)), fl, fv, acc1);
      return xa_mfl_list(al_tail(al_tail(tl)), fl, fv, acc2);
    } else {
      return xa_mfl_list(tl, fl, fv, acc1);
    }
  } else if (al_equal(hn, "list")) {
    return xa_mfl_list_args(tl, fv, acc1);
  } else {
    return xa_mfl_list(tl, true, fv, acc1);
  }
}

/// Core macro-hygiene flow walker collecting template quasiquotes, flowing quoted symbols, and flowing
/// variable/helper names.
[[nodiscard]] AlVal xa_mfl_expr(auto e, auto fl, auto fv, auto acc) {
  if (al_is_sym(e)) {
    if (al_truthy(fl) && (!al_is_null(e))) {
      return al_cons(al_string_downcase(al_str(e)), acc);
    } else {
      return acc;
    }
  } else if (al_is_null(al_is_pair(e))) {
    return acc;
  } else {
    const auto hd = al_head(e);
    const auto tl = al_tail(e);
    if (al_is_null(al_is_sym(hd))) {
      return xa_mfl_list(e, true, fv, acc);
    } else {
      const auto hn = al_string_downcase(al_str(hd));
      if (al_equal(hn, "__xa_vec_lit")) {
        return acc;
      } else if (al_equal(hn, "quote")) {
        if (al_truthy(fl) && al_is_pair(tl) && al_is_sym(al_head(tl)) && (!al_is_null(al_head(tl)))) {
          return al_cons(e, acc);
        } else {
          return acc;
        }
      } else if (al_equal(hn, "quasiquote")) {
        if (al_is_pair(tl) && al_is_null(al_tail(tl))) {
          return xa_mfl_qq_loop(
            al_list(al_cons(al_head(tl), int64_t{0})),
            fl,
            fv,
            al_if(al_truthy(fl), [&]() { return al_cons(e, acc); }, [&]() { return acc; })
          );
        } else {
          return acc;
        }
      } else if (al_equal(hn, "if")) {
        if (al_is_pair(tl)) {
          return xa_mfl_list(al_tail(tl), fl, fv, xa_mfl_sub(al_head(tl), nullptr, fv, acc));
        } else {
          return acc;
        }
      } else if (al_equal(hn, "cond")) {
        return xa_mfl_clauses(tl, fl, fv, acc);
      } else if (al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) {
        if (al_is_pair(tl)) {
          return xa_mfl_list(al_tail(tl), fl, fv, xa_mfl_let_bnds(al_head(tl), fv, acc));
        } else {
          return acc;
        }
      } else if (al_equal(hn, "bind") || al_equal(hn, "mv-let")) {
        if (al_is_pair(tl) && al_is_pair(al_tail(tl))) {
          return xa_mfl_list(
            al_tail(al_tail(tl)),
            fl,
            fv,
            xa_mfl_sub(al_nth(int64_t{1}, tl), xa_mfl_names_in_p(al_head(tl), fv), fv, acc)
          );
        } else {
          return acc;
        }
      } else if (al_equal(hn, "lambda")) {
        if (al_is_pair(tl)) {
          return xa_mfl_list(al_tail(tl), fl, fv, acc);
        } else {
          return acc;
        }
      } else if (al_equal(hn, "case")) {
        if (al_is_pair(tl)) {
          return xa_mfl_body_clauses(al_tail(tl), fl, fv, xa_mfl_sub(al_head(tl), nullptr, fv, acc));
        } else {
          return acc;
        }
      } else if (al_equal(hn, "match")) {
        if (al_is_pair(tl)) {
          return xa_mfl_body_clauses(al_tail(tl), fl, fv, xa_mfl_sub(al_head(tl), true, fv, acc));
        } else {
          return acc;
        }
      } else if (al_equal(hn, "recv-match")) {
        return xa_mfl_body_clauses(tl, fl, fv, acc);
      } else if (al_equal(hn, "and") ||
        al_equal(hn, "or") ||
        al_equal(hn, "progn") ||
        al_equal(hn, "values") ||
        al_equal(hn, "catch-return") ||
        al_equal(hn, "return-val") ||
        al_equal(hn, "with-arena") ||
        al_equal(hn, "future") ||
        al_equal(hn, "->>")) {
        return xa_mfl_list(tl, fl, fv, acc);
      } else {
        return xa_mfl_call(e, hd, hn, tl, fl, fv, acc);
      }
    }
  }
}

/// Walks a function/macro body sequence so only the final tail expression inherits return flow `t`.
[[nodiscard]] AlVal xa_mfl_body_loop(auto xs, auto fv, auto acc) {
  if (al_is_null(al_is_pair(xs))) {
    return acc;
  } else if (al_is_null(al_is_pair(al_tail(xs)))) {
    return xa_mfl_sub(al_head(xs), true, fv, acc);
  } else {
    return xa_mfl_body_loop(al_tail(xs), fv, xa_mfl_sub(al_head(xs), nullptr, fv, acc));
  }
}

/// the analysable functions of a module: (macro-p name body-forms); macros always return their body's value,
/// helper functions only when some flowing position names them (name in fv)
[[nodiscard]] AlVal xa_mfl_specs(auto forms, auto acc) {
  if (al_is_null(al_is_pair(forms))) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(forms);
    return xa_mfl_specs(
      al_tail(forms),
      [&]() -> AlVal {
        if (al_is_pair(f) &&
          al_is_sym(al_head(f)) &&
          al_is_pair(al_tail(f)) &&
          al_is_pair(al_tail(al_tail(f)))) {
          const auto hn = al_string_downcase(al_str(al_head(f)));
          if (al_equal(hn, "defmacro") && al_is_sym(al_nth(int64_t{1}, f))) {
            return al_cons(al_list(true, "", al_tail(al_tail(al_tail(f)))), acc);
          } else if ((al_equal(hn, "def") ||
              al_equal(hn, "defun") ||
              al_equal(hn, "def-") ||
              al_equal(hn, "defun-local")) &&
            (!(al_is_null(xa_def_hdr_name(al_nth(int64_t{1}, f)))))) {
            return al_cons(al_list(
              nullptr,
              al_string_downcase(al_str(xa_def_hdr_name(al_nth(int64_t{1}, f)))),
              al_nth(int64_t{4}, xa_split_defun_sig(al_tail(al_tail(al_tail(f)))))
            ), acc);
          } else {
            return acc;
          }
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Fast-path check reporting whether a module defines at least one `defmacro` needing hygiene flow analysis.
[[nodiscard]] AlVal xa_mfl_has_macro_p(auto specs) {
  if (al_is_null(specs)) {
    return nullptr;
  } else if (al_truthy(al_head(al_head(specs)))) {
    return true;
  } else {
    return xa_mfl_has_macro_p(al_tail(specs));
  }
}

/// Runs one flow-analysis sweep over all module macros plus any helper functions currently in `fv`.
[[nodiscard]] AlVal xa_mfl_pass(auto specs, auto fv, auto acc) {
  if (al_is_null(specs)) {
    return acc;
  } else {
    const auto sp = al_head(specs);
    return xa_mfl_pass(
      al_tail(specs),
      fv,
      [&]() -> AlVal {
        if (al_truthy(al_nth(int64_t{0}, sp)) ||
          (!(al_is_null(xa_sb_has_p(al_nth(int64_t{1}, sp), fv))))) {
          return xa_mfl_body_loop(al_nth(int64_t{2}, sp), fv, acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Adds newly discovered flowing variable and helper names from a pass accumulator into the `fv` AVL set.
[[nodiscard]] AlVal xa_mfl_grow(auto acc, auto fv) {
  if (al_is_null(acc)) {
    return fv;
  } else if (al_is_str(al_head(acc)) && al_is_null(xa_sb_has_p(al_head(acc), fv))) {
    return xa_mfl_grow(al_tail(acc), xa_avl_put(al_head(acc), true, fv));
  } else {
    return xa_mfl_grow(al_tail(acc), fv);
  }
}

/// Filters the pass accumulator down to AST pair nodes proven to flow into macro expansions.
[[nodiscard]] AlVal xa_mfl_nodes(auto acc, auto out) {
  if (al_is_null(acc)) {
    return out;
  } else if (al_is_pair(al_head(acc))) {
    return xa_mfl_nodes(al_tail(acc), al_cons(al_head(acc), out));
  } else {
    return xa_mfl_nodes(al_tail(acc), out);
  }
}

/// Iterates `xa-mfl-pass` to a fixpoint over `fv`, returning `(flowing-names . template-nodes)` for the module.
[[nodiscard]] AlVal xa_mfl_fix(auto specs, auto fv) {
  const auto acc = xa_mfl_pass(specs, fv, nullptr);
  const auto nf = xa_mfl_grow(acc, fv);
  if (al_eq(nf, fv)) {
    return al_cons(fv, xa_mfl_nodes(acc, nullptr));
  } else {
    return xa_mfl_fix(specs, nf);
  }
}

/// (flowing-names . template-nodes) of a module body (list of forms)
[[nodiscard]] AlVal xa_mfl_module(auto forms) {
  const auto specs = xa_mfl_specs(forms, nullptr);
  if (al_truthy(xa_mfl_has_macro_p(specs))) {
    return xa_mfl_fix(specs, nullptr);
  } else {
    return al_cons(nullptr, nullptr);
  }
}

/// ---- scope-aware template walker ----
/// Recognizes 1-argument `unquote` or `unquote-splicing` template holes inside a quasiquote.
[[nodiscard]] AlVal xa_mtp_hole_p(auto x) {
  return al_and(
    al_is_pair(x),
    [&]() -> AlVal {
      return al_and(
        al_is_sym(al_head(x)),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(al_tail(x)),
            [&]() -> AlVal {
              return al_and(
                al_is_null(al_tail(al_tail(x))),
                [&]() -> AlVal {
                  return [&]() -> AlVal {
                    const auto hn = al_string_downcase(al_str(al_head(x)));
                    return (al_equal(hn, "unquote") || al_equal(hn, "unquote-splicing"));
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

/// Rewrites the expression inside a macro-template `,x` or `,@x` hole in the defining macro's lexical environment.
[[nodiscard]] AlVal xa_mtp_hole(auto x, auto mlex, auto env) {
  return al_list(al_head(x), xa_mod_rw_expr(al_nth(int64_t{1}, x), mlex, env));
}

/// template data / unsupported shapes: nothing is renamed, only unquote holes are processed
[[nodiscard]] AlVal xa_mtp_opaque(auto f, auto mlex, auto env) {
  return xa_mod_rw_qq_eval(f, int64_t{0}, mlex, env, nullptr);
}

/// Qualifies a free symbol inside a macro template while leaving unrecognized pre-qualified `other/name`
/// symbols untouched.
[[nodiscard]] AlVal xa_mtp_sym(auto s, auto sc, auto env) {
  const auto nm = al_string_downcase(al_str(s));
  const auto sl = xa_mod_last_slash(nm, int64_t{0}, int64_t{-1});
  if ((sl >= int64_t{0}) &&
    ((sl <= int64_t{0}) ||
      al_is_null(xa_sb_has_p(al_sub(nm, int64_t{0}, sl), al_nth(int64_t{5}, env))))) {
    return s;
  } else {
    return xa_mod_rw_sym(s, sc, nullptr, env);
  }
}

/// Adds a parameter or binder symbol (ignoring `&rest` and holes) to the template walker's local scope set.
[[nodiscard]] AlVal xa_mtp_bind(auto x, auto sc) {
  const auto s = al_if((al_is_pair(x) && al_is_null(xa_mtp_hole_p(x))), [&]() { return al_head(x); }, [&]() { return x; });
  if (al_is_sym(s) && (!al_is_null(s)) && (!(al_equal(al_string_downcase(al_str(s)), "&rest")))) {
    return xa_avl_put(al_string_downcase(al_str(s)), true, sc);
  } else {
    return sc;
  }
}

/// Reverses accumulated prefix elements onto a dotted or unquoted tail during template list rewriting.
[[nodiscard]] AlVal xa_mtp_rev_onto(auto acc, auto tail) {
  if (al_is_null(acc)) {
    return tail;
  } else {
    return xa_mtp_rev_onto(al_tail(acc), al_cons(al_head(acc), tail));
  }
}

/// Thin dispatch helper invoking `xa-mtp-expr-tp` on a template subform with the active type-parameter set.
[[nodiscard]] AlVal xa_mtp_sub(auto f, auto sc, auto mlex, auto env, auto tpset) {
  return xa_mtp_expr_tp(f, sc, mlex, env, tpset);
}

/// Rewrites a template list element-by-element while preserving improper tails and unquote-tail holes.
[[nodiscard]] AlVal xa_mtp_list_loop(auto xs, auto sc, auto mlex, auto env, auto tpset, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_null(al_is_pair(xs))) {
    return xa_mtp_rev_onto(acc, xs);
  } else if (al_truthy(xa_mtp_hole_p(xs))) {
    return xa_mtp_rev_onto(acc, xa_mtp_hole(xs, mlex, env));
  } else {
    return xa_mtp_list_loop(
      al_tail(xs),
      sc,
      mlex,
      env,
      tpset,
      al_cons(xa_mtp_sub(al_head(xs), sc, mlex, env, tpset), acc)
    );
  }
}

/// Entry point rewriting all elements of a code list inside a macro quasiquote template.
[[nodiscard]] AlVal xa_mtp_list(auto xs, auto sc, auto mlex, auto env, auto tpset) {
  return xa_mtp_list_loop(xs, sc, mlex, env, tpset, nullptr);
}

/// names a (proper) parameter / variable list binds; nil when the shape is not a plain list of symbols,
/// typed pairs (name type [default]) and unquote holes
[[nodiscard]] AlVal xa_mtp_params_ok(auto ps) {
  if (al_is_null(ps)) {
    return true;
  } else if (al_is_null(al_is_pair(ps))) {
    return nullptr;
  } else if (al_truthy(xa_mtp_hole_p(ps))) {
    return true;
  } else {
    const auto p = al_head(ps);
    if (al_is_sym(p) ||
      al_truthy(xa_mtp_hole_p(p)) ||
      (al_is_pair(p) &&
        (al_is_sym(al_head(p)) || al_truthy(xa_mtp_hole_p(al_head(p)))) &&
        al_is_pair(al_tail(p)) &&
        al_truthy(xa_proper_list_p(p)) &&
        (xa_list_len(p) <= int64_t{3}))) {
      return xa_mtp_params_ok(al_tail(ps));
    } else {
      return nullptr;
    }
  }
}

/// Qualifies a non-hole type symbol inside a macro template while keeping `!T` unique annotations, `tpset` type
/// parameters, and unrecognized pre-qualified `other/T` symbols unprefixed.
[[nodiscard]] AlVal xa_mtp_type_sym(auto s, auto tpset, auto env) {
  const auto raw = al_str(s);
  if ((al_len(raw) > int64_t{0}) && al_equal(al_at_c<0>(raw), int64_t{33})) {
    return s;
  } else {
    const auto nm = al_string_downcase(raw);
    const auto sl = xa_mod_last_slash(nm, int64_t{0}, int64_t{-1});
    if ((sl >= int64_t{0}) &&
      ((sl <= int64_t{0}) ||
        al_is_null(xa_sb_has_p(al_sub(nm, int64_t{0}, sl), al_nth(int64_t{5}, env))))) {
      return s;
    } else {
      return xa_mod_rw_sym(s, tpset, true, env);
    }
  }
}

/// Explicit-stack evaluator qualifying compound template type annotations while routing unquote holes at any depth
/// through `xa-mtp-hole` in the macro's lexical environment.
[[nodiscard]] AlVal xa_mtp_type_eval(auto texpr, auto tpset, auto mlex, auto env, auto kstk) {
  if (al_truthy(xa_mtp_hole_p(texpr))) {
    return xa_mtp_type_cont(xa_mtp_hole(texpr, mlex, env), tpset, mlex, env, kstk);
  } else if (al_is_sym(texpr) && (!al_is_null(texpr))) {
    return xa_mtp_type_cont(xa_mtp_type_sym(texpr, tpset, env), tpset, mlex, env, kstk);
  } else if (al_is_pair(texpr)) {
    return xa_mtp_type_eval(
      al_head(texpr),
      tpset,
      mlex,
      env,
      al_cons(al_list(int64_t{0}, nullptr, al_tail(texpr)), kstk)
    );
  } else {
    return xa_mtp_type_cont(texpr, tpset, mlex, env, kstk);
  }
}

/// Continuation step of `xa-mtp-type-eval` rebuilding rewritten compound template type lists and unquote tails.
[[nodiscard]] AlVal xa_mtp_type_cont(auto val, auto tpset, auto mlex, auto env, auto kstk) {
  if (al_is_null(kstk)) {
    return val;
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
    const auto todo = al_nth(int64_t{2}, fr);
    if (al_is_null(todo)) {
      return xa_mtp_type_cont(al_reverse(ndone), tpset, mlex, env, rem);
    } else if (al_truthy(xa_mtp_hole_p(todo))) {
      return xa_mtp_type_cont(
        xa_mtp_rev_onto(ndone, xa_mtp_hole(todo, mlex, env)),
        tpset,
        mlex,
        env,
        rem
      );
    } else if (al_is_null(al_is_pair(todo))) {
      return xa_mtp_type_cont(xa_mtp_rev_onto(ndone, todo), tpset, mlex, env, rem);
    } else {
      return xa_mtp_type_eval(
        al_head(todo),
        tpset,
        mlex,
        env,
        al_cons(al_list(int64_t{0}, ndone, al_tail(todo)), rem)
      );
    }
  }
}

/// Rewrites a template type annotation recursively so unquote holes at any depth run in the macro's lexical
/// environment while non-hole type names are module-qualified with `tpset` left unprefixed.
[[nodiscard]] AlVal xa_mtp_type(auto texpr, auto tpset, auto mlex, auto env) {
  return xa_mtp_type_eval(texpr, tpset, mlex, env, nullptr);
}

/// Collects literal parameter binders before any refinement is rewritten, leaving unquote holes opaque.
[[nodiscard]] AlVal xa_mtp_params_scope(auto ps, auto sc) {
  if (al_is_null(al_is_pair(ps)) || al_truthy(xa_mtp_hole_p(ps))) {
    return sc;
  } else {
    return xa_mtp_params_scope(al_tail(ps), xa_mtp_bind(al_head(ps), sc));
  }
}

/// Rewrites parameter type annotations and refinements using the full parameter scope for predicates.
[[nodiscard]] AlVal xa_mtp_params_loop(auto ps, auto sc, auto mlex, auto env, auto tpset, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else if (al_is_null(al_is_pair(ps))) {
    return xa_mtp_rev_onto(acc, ps);
  } else if (al_truthy(xa_mtp_hole_p(ps))) {
    return xa_mtp_rev_onto(acc, xa_mtp_hole(ps, mlex, env));
  } else {
    const auto p = al_head(ps);
    return xa_mtp_params_loop(
      al_tail(ps),
      sc,
      mlex,
      env,
      tpset,
      al_cons([&]() -> AlVal {
        if (al_truthy(xa_mtp_hole_p(p))) {
          return xa_mtp_hole(p, mlex, env);
        } else if (al_is_pair(p)) {
          const auto pn = al_if(al_truthy(xa_mtp_hole_p(al_head(p))), [&]() { return xa_mtp_hole(al_head(p), mlex, env); }, [&]() { return al_head(p); });
          if (al_is_pair(al_tail(al_tail(p)))) {
            return al_list(
              pn,
              xa_mtp_rtype(al_nth(int64_t{1}, p), tpset, mlex, env, sc),
              xa_mtp_sub(al_nth(int64_t{2}, p), sc, mlex, env, tpset)
            );
          } else {
            return al_list(pn, xa_mtp_rtype(al_nth(int64_t{1}, p), tpset, mlex, env, sc));
          }
        } else {
          return p;
        }
      }(), acc)
    );
  }
}

/// Returns the rewritten binder list and its full lexical scope for the template's body and contracts.
[[nodiscard]] AlVal xa_mtp_params(auto ps, auto sc, auto mlex, auto env, auto tpset) {
  const auto psc = xa_mtp_params_scope(ps, sc);
  return al_cons(xa_mtp_params_loop(ps, psc, mlex, env, tpset, nullptr), psc);
}

/// Rewrites a `(lambda params [-> ret] body...)` form inside a macro template with parameter scoping, falling back to
/// opaque on exotic shapes.
[[nodiscard]] AlVal xa_mtp_lambda(auto f, auto sc, auto mlex, auto env, auto tpset) {
  if (al_is_pair(al_tail(f)) && al_truthy(xa_mtp_params_ok(al_nth(int64_t{1}, f)))) {
    const auto pr = xa_mtp_params(al_nth(int64_t{1}, f), sc, mlex, env, tpset);
    const auto rest = al_tail(al_tail(f));
    if (al_truthy(xa_defun_has_ret_p(rest))) {
      return al_cons(al_head(f), al_cons(al_head(pr), al_cons(al_sym("->"), al_cons(xa_mtp_ret(al_nth(int64_t{1}, rest), al_tail(pr), mlex, env, tpset), xa_mtp_list(al_tail(al_tail(rest)), al_tail(pr), mlex, env, tpset)))));
    } else {
      return al_cons(al_head(f), al_cons(al_head(pr), xa_mtp_list(rest, al_tail(pr), mlex, env, tpset)));
    }
  } else {
    return xa_mtp_opaque(f, mlex, env);
  }
}

/// Validates a template def header: a symbol, a hole, or a generic `(name tp...)` whose head is a symbol or hole
/// and whose type parameters are plain symbols.
[[nodiscard]] AlVal xa_mtp_def_hdr_ok(auto hdr) {
  if (al_is_sym(hdr)) {
    return (!al_is_null(hdr));
  } else if (al_truthy(xa_mtp_hole_p(hdr))) {
    return true;
  } else if (al_is_pair(hdr) &&
    al_truthy(xa_proper_list_p(hdr)) &&
    al_is_pair(al_tail(hdr)) &&
    ((al_is_sym(al_head(hdr)) && (!al_is_null(al_head(hdr)))) ||
      al_truthy(xa_mtp_hole_p(al_head(hdr))))) {
    return xa_mtp_syms_p(al_tail(hdr));
  } else {
    return nullptr;
  }
}

/// Tests that every element of a proper list is a non-nil symbol (template generic type parameters).
[[nodiscard]] AlVal xa_mtp_syms_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_sym(al_head(xs)) && (!al_is_null(al_head(xs)))) {
    return xa_mtp_syms_p(al_tail(xs));
  } else {
    return nullptr;
  }
}

/// Explicit-stack predicate detecting whether a template return-annotation subform mentions `result` outside
/// quoted data and unquote holes.
[[nodiscard]] AlVal xa_mtp_mentions_result_p(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto expr = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_truthy(xa_mtp_hole_p(expr))) {
      return xa_mtp_mentions_result_p(rem);
    } else if (al_is_sym(expr)) {
      if (al_equal(al_string_downcase(al_str(expr)), "result")) {
        return true;
      } else {
        return xa_mtp_mentions_result_p(rem);
      }
    } else if (al_is_pair(expr)) {
      const auto hd = al_head(expr);
      if (al_is_sym(hd) &&
        (al_equal(al_string_downcase(al_str(hd)), "quote") || al_equal(al_str(hd), "__xa_vec_lit"))) {
        return xa_mtp_mentions_result_p(rem);
      } else {
        return xa_mtp_mentions_result_p(al_cons(al_head(expr), al_cons(al_tail(expr), rem)));
      }
    } else {
      return xa_mtp_mentions_result_p(rem);
    }
  }
}

/// Mirrors `xa-mod-rw-ret-sig`: decides whether a 2-element `(T P)` template return spec is a refinement
/// `(Type (pred result ...))` rather than a generic type application, handling unquote holes cleanly. A compound
/// non-hole `T` (an inline spec, `(? spec)`) heads no type application, so a predicate-shaped `P` (a call form, a hole
/// or `result` unless a 0-arity type of that name hides it, `xa-ref-ret-pred-form-p`) makes it a refinement; tested
/// after the hole arm, an unquoted `P` left the module helper in `-> ((i64 p (pos-p p)) ,pred)` bare. Behind a hole `T`,
/// a call-form `P` is a refinement unless it reads as a type argument (`xa-mtp-type-call-p`), as alien-eval reads it:
/// `-> (,ty (pos-p x))` qualifies `m/pos-p`, while `(Box Result)`, `(i64 result ...)` or a record field item stay types
/// even though they mention `result`. A one-field `(record (:k T))` is no `(T pred)`: its field rewritten as a predicate,
/// `(:a Foo)` lost the module type. A bare `result` there is the predicate unless a type of that name can stand for it
/// (`xa-mod-ret-result-p`). Nor is a container whose element types reach a spec (`xa-mod-ctr-spec-p`), even when the spec
/// reads `result`: as a predicate, `-> (vec (i64 p (> p (len result))))` had its binder `p` qualified like a helper.
[[nodiscard]] AlVal xa_mtp_ret_refined_p(auto rawret, auto env, auto tpset) {
  const auto t0 = al_head(rawret);
  const auto p0 = al_nth(int64_t{1}, rawret);
  const auto res_is_tp = ((!al_is_null(tpset)) && (!(al_is_null(xa_sb_has_p("result", tpset)))));
  const auto ment_res = al_and(
    al_is_null(res_is_tp),
    [&]() -> AlVal {
      return xa_mtp_mentions_result_p(al_list(p0));
    }
  );
  if (al_is_pair(t0) && al_is_null(xa_mtp_hole_p(t0))) {
    return xa_ref_ret_pred_form_p(p0, xa_mod_result_tn(env), tpset);
  } else if (al_truthy(xa_mod_ret_result_p(t0, p0, env, tpset))) {
    return true;
  } else if (al_truthy(xa_mtp_hole_p(p0))) {
    return nullptr;
  } else if (al_is_null(al_is_pair(p0))) {
    return nullptr;
  } else if (al_truthy(xa_mtp_hole_p(t0))) {
    return al_or(
      xa_ret_pred_head_ctx_p(p0, al_list(al_sym("env"), env)),
      [&]() -> AlVal {
        return al_is_null(xa_mtp_type_call_p(p0, env, tpset));
      }
    );
  } else if (al_is_sym(t0)) {
    const auto ts = al_string_downcase(al_str(t0));
    if (al_truthy(xa_str_in(ts, "values", "fn", "struct", "?", "tuple", "record", "!record"))) {
      return nullptr;
    } else if (al_equal(xa_mod_type_arity(t0, env), int64_t{1}) && al_is_null(ment_res)) {
      return nullptr;
    } else if ((al_equal(ts, "list") ||
        al_equal(ts, "vec") ||
        al_equal(ts, "pvec") ||
        al_equal(ts, "!vec") ||
        al_equal(ts, "future") ||
        al_equal(ts, "pid")) &&
      al_is_null(ment_res) &&
      al_is_null(xa_ret_pred_head_ctx_p(p0, al_list(al_sym("env"), env)))) {
      return nullptr;
    } else if (al_truthy(xa_mod_ctr_spec_p(rawret, tpset, env))) {
      return nullptr;
    } else {
      return true;
    }
  } else {
    return true;
  }
}

/// True when the call form `p0` behind a hole return head `(,ty p0)` reads as a type argument, so `(,ty p0)` is the
/// type application it spells: its head is no symbol (a hole included), an `(or ...)` the predicate test declined (a
/// union of types), a builtin or `!` unique type name, `record`, a keyword (a `(:k T)` field item of `,ty` = `record`),
/// a quoted singleton, a type parameter, or a type the module sees.
[[nodiscard]] AlVal xa_mtp_type_call_p(auto p0, auto env, auto tpset) {
  const auto h = al_head(p0);
  return al_or(
    al_is_null(al_is_sym(h)),
    [&]() -> AlVal {
      return al_or(
        al_is_null(h),
        [&]() -> AlVal {
          return al_or(
            xa_ret_pred_head_sym_p(h),
            [&]() -> AlVal {
              return al_or(
                xa_sym_bang_p(h),
                [&]() -> AlVal {
                  return al_or(
                    xa_prim_type_name_p(al_string_downcase(al_str(h))),
                    [&]() -> AlVal {
                      return al_or(
                        xa_str_in(al_string_downcase(al_str(h)), "quote", "opt", "record"),
                        [&]() -> AlVal {
                          return ((!al_is_null(xa_rec_kw_name(h))) ||
                            (!(al_is_null(xa_sb_has_p(al_string_downcase(al_str(h)), tpset)))) ||
                            (!(al_is_null(xa_mod_type_arity(h, env)))));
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

/// Rewrites a template def's `->` return spec: a hole in the macro's lexical environment, a refinement as a
/// rewritten type plus a predicate scoped over params and `result`, otherwise a rewritten compound type. The type
/// heading a refinement goes through `xa-mtp-rtype` with that scope as well: rewritten as a plain type, the module
/// helper in `-> ((i64 p (pos-p p)) (< result 10))` stayed bare and called a top-level `pos-p` at the use site. So
/// does every type after a hole head, `(,ty T ...)` (`xa-mtp-rtype`), which `,ty` may make the `(? T)`, `(values T ...)`
/// or `(record ...)` wrapper a spec is read through: `-> (,ty (i64 p (pos-p p)))` left `pos-p` bare for `,ty` = `?`.
[[nodiscard]] AlVal xa_mtp_ret(auto rawret, auto sc, auto mlex, auto env, auto tpset) {
  const auto two = al_and(
    al_is_pair(rawret),
    [&]() -> AlVal {
      return al_and(
        xa_proper_list_p(rawret),
        [&]() -> AlVal {
          return (al_is_pair(al_tail(rawret)) && al_is_null(al_tail(al_tail(rawret))));
        }
      );
    }
  );
  const auto rsc = xa_avl_put("result", true, sc);
  if (al_truthy(xa_mtp_hole_p(rawret))) {
    return xa_mtp_hole(rawret, mlex, env);
  } else if (al_truthy(two) && al_truthy(xa_mtp_ret_refined_p(rawret, env, tpset))) {
    return al_list(
      xa_mtp_rtype(al_head(rawret), tpset, mlex, env, rsc),
      xa_mtp_expr_tp(al_nth(int64_t{1}, rawret), rsc, mlex, env, tpset)
    );
  } else {
    return xa_mtp_rtype(rawret, tpset, mlex, env, rsc);
  }
}

/// Rewrites leading `requires`/`ensures`/`decreases` clauses of a template `def` body (putting `result` in scope
/// only inside `ensures`), then rewrites the remaining body forms without `result` in scope.
[[nodiscard]] AlVal xa_mtp_contracts_body(auto xs, auto sc, auto mlex, auto env, auto tpset, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_null(al_is_pair(xs))) {
    return xa_mtp_rev_onto(acc, xs);
  } else if (al_truthy(xa_mtp_hole_p(xs))) {
    return xa_mtp_rev_onto(acc, xa_mtp_hole(xs, mlex, env));
  } else {
    const auto f = al_head(xs);
    if (al_truthy(xa_mtp_hole_p(f))) {
      return xa_mtp_contracts_body(
        al_tail(xs),
        sc,
        mlex,
        env,
        tpset,
        al_cons(xa_mtp_hole(f, mlex, env), acc)
      );
    } else if ((!al_is_null(al_tail(xs))) && al_is_pair(f) && al_is_sym(al_head(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "ensures")) {
        return xa_mtp_contracts_body(
          al_tail(xs),
          sc,
          mlex,
          env,
          tpset,
          al_cons(al_cons(al_head(f), xa_mtp_list(al_tail(f), xa_avl_put("result", true, sc), mlex, env, tpset)), acc)
        );
      } else if (al_equal(hn, "requires") || al_equal(hn, "decreases")) {
        return xa_mtp_contracts_body(
          al_tail(xs),
          sc,
          mlex,
          env,
          tpset,
          al_cons(al_cons(al_head(f), xa_mtp_list(al_tail(f), sc, mlex, env, tpset)), acc)
        );
      } else {
        return xa_mtp_list_loop(xs, sc, mlex, env, tpset, acc);
      }
    } else {
      return xa_mtp_list_loop(xs, sc, mlex, env, tpset, acc);
    }
  }
}

/// (def name params [-> ret] [caps] body...) emitted by a template, with a plain, hole, or generic `(name tp...)`
/// header (a nested `defmacro` keeps its plain body): the name belongs to the use site, params scope contracts and
/// body (`result` only in return refinements and `ensures`), and parameter/return/body types thread `tpset`.
[[nodiscard]] AlVal xa_mtp_def(auto f, auto sc, auto mlex, auto env, auto tpset) {
  const auto hdr = al_if(al_is_pair(al_tail(f)), [&]() { return al_nth(int64_t{1}, f); }, [&]() { return nullptr; });
  const auto shape_ok = al_and(
    al_is_pair(al_tail(f)),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(al_tail(al_tail(f))),
        [&]() -> AlVal {
          return al_and(
            xa_mtp_def_hdr_ok(hdr),
            [&]() -> AlVal {
              return al_and(
                al_or(
                  al_is_sym(hdr),
                  [&]() -> AlVal {
                    return al_or(
                      xa_mtp_hole_p(hdr),
                      [&]() -> AlVal {
                        return al_is_null(al_equal(al_string_downcase(al_str(al_head(f))), "defmacro"));
                      }
                    );
                  }
                ),
                [&]() -> AlVal {
                  return xa_mtp_params_ok(al_nth(int64_t{2}, f));
                }
              );
            }
          );
        }
      );
    }
  );
  const auto isdm = al_equal(al_string_downcase(al_str(al_head(f))), "defmacro");
  const auto sig = [&]() -> AlVal {
    if (al_is_null(shape_ok)) {
      return nullptr;
    } else if (al_truthy(isdm)) {
      return al_list(nullptr, nullptr, nullptr, nullptr, al_tail(al_tail(al_tail(f))));
    } else {
      return xa_split_defun_sig(al_tail(al_tail(al_tail(f))));
    }
  }();
  if (al_truthy(shape_ok)) {
    const auto genp = (al_is_pair(hdr) && al_is_null(xa_mtp_hole_p(hdr)));
    const auto tpset1 = al_if(al_truthy(genp), [&]() { return xa_str_list_to_avl(xa_mtp_tparam_names(al_tail(hdr), nullptr), tpset); }, [&]() { return tpset; });
    const auto pr = xa_mtp_params(al_nth(int64_t{2}, f), sc, mlex, env, tpset1);
    const auto bsc = al_tail(pr);
    const auto nhdr = [&]() -> AlVal {
      if (al_truthy(xa_mtp_hole_p(hdr))) {
        return xa_mtp_hole(hdr, mlex, env);
      } else if (al_truthy(genp) && al_truthy(xa_mtp_hole_p(al_head(hdr)))) {
        return al_cons(xa_mtp_hole(al_head(hdr), mlex, env), al_tail(hdr));
      } else {
        return hdr;
      }
    }();
    const auto nret = al_if(al_truthy(al_nth(int64_t{0}, sig)), [&]() { return xa_mtp_ret(al_nth(int64_t{1}, sig), bsc, mlex, env, tpset1); }, [&]() { return nullptr; });
    const auto nbody = al_if(al_truthy(isdm), [&]() { return xa_mtp_list(al_nth(int64_t{4}, sig), bsc, mlex, env, tpset1); }, [&]() { return xa_mtp_contracts_body(al_nth(int64_t{4}, sig), bsc, mlex, env, tpset1, nullptr); });
    const auto withcap = al_if(al_truthy(al_nth(int64_t{2}, sig)), [&]() { return al_cons(xa_mtp_opaque(al_nth(int64_t{3}, sig), mlex, env), nbody); }, [&]() { return nbody; });
    return al_cons(al_head(f), al_cons(nhdr, al_cons(al_head(pr), al_if(al_truthy(al_nth(int64_t{0}, sig)), [&]() { return al_cons(al_sym("->"), al_cons(nret, withcap)); }, [&]() { return withcap; }))));
  } else {
    return xa_mtp_opaque(f, mlex, env);
  }
}

/// Lowercase names of a template def's generic type parameter symbols.
[[nodiscard]] AlVal xa_mtp_tparam_names(auto tps, auto acc) {
  if (al_is_null(tps)) {
    return al_reverse(acc);
  } else {
    return xa_mtp_tparam_names(
      al_tail(tps),
      al_cons(al_string_downcase(al_str(al_head(tps))), acc)
    );
  }
}

/// Validates that a template `let`/`let*`/`par-let` binding list has recognizable binder shapes before
/// scope-aware rewriting.
[[nodiscard]] AlVal xa_mtp_bnds_ok(auto bnds) {
  if (al_is_null(bnds)) {
    return true;
  } else if (al_is_null(al_is_pair(bnds))) {
    return nullptr;
  } else {
    const auto b = al_head(bnds);
    if ((al_is_sym(b) && (!al_is_null(b))) ||
      al_truthy(xa_mtp_hole_p(b)) ||
      (al_is_pair(b) &&
        al_truthy(xa_proper_list_p(b)) &&
        al_is_pair(al_tail(b)) &&
        al_is_null(al_tail(al_tail(b))) &&
        (al_is_sym(al_head(b)) ||
          al_truthy(xa_mtp_hole_p(al_head(b))) ||
          (al_is_pair(al_head(b)) &&
            (al_is_sym(al_head(al_head(b))) || al_truthy(xa_mtp_hole_p(al_head(al_head(b))))) &&
            al_is_pair(al_tail(al_head(b))) &&
            al_is_null(al_tail(al_tail(al_head(b)))))))) {
      return xa_mtp_bnds_ok(al_tail(bnds));
    } else {
      return nullptr;
    }
  }
}

/// rewrite the inits of a let-style binding list; returns (rewritten-bindings . scope-for-body). A typed binder's spec
/// sees the binder itself as well (`xa-mod-rw-bnd-pair`).
[[nodiscard]] AlVal xa_mtp_bnds_loop(auto bnds, auto sc, auto isstar, auto nsc, auto mlex, auto env, auto tpset, auto acc) {
  if (al_is_null(al_is_pair(bnds))) {
    return al_cons(al_reverse(acc), nsc);
  } else {
    const auto b = al_head(bnds);
    if (al_truthy(xa_mtp_hole_p(b))) {
      return xa_mtp_bnds_loop(
        al_tail(bnds),
        sc,
        isstar,
        nsc,
        mlex,
        env,
        tpset,
        al_cons(xa_mtp_hole(b, mlex, env), acc)
      );
    } else if (al_is_pair(b)) {
      const auto lhs = al_head(b);
      const auto init = xa_mtp_sub(
        al_nth(int64_t{1}, b),
        al_if(al_truthy(isstar), [&]() { return nsc; }, [&]() { return sc; }),
        mlex,
        env,
        tpset
      );
      const auto nlhs = [&]() -> AlVal {
        if (al_truthy(xa_mtp_hole_p(lhs))) {
          return xa_mtp_hole(lhs, mlex, env);
        } else if (al_is_pair(lhs)) {
          return al_list(
            al_if(al_truthy(xa_mtp_hole_p(al_head(lhs))), [&]() { return xa_mtp_hole(al_head(lhs), mlex, env); }, [&]() { return al_head(lhs); }),
            xa_mtp_rtype(
              al_nth(int64_t{1}, lhs),
              tpset,
              mlex,
              env,
              xa_mtp_bind(lhs, al_if(al_truthy(isstar), [&]() { return nsc; }, [&]() { return sc; }))
            )
          );
        } else {
          return lhs;
        }
      }();
      return xa_mtp_bnds_loop(
        al_tail(bnds),
        sc,
        isstar,
        xa_mtp_bind(lhs, nsc),
        mlex,
        env,
        tpset,
        al_cons(al_list(nlhs, init), acc)
      );
    } else {
      return xa_mtp_bnds_loop(
        al_tail(bnds),
        sc,
        isstar,
        xa_mtp_bind(b, nsc),
        mlex,
        env,
        tpset,
        al_cons(b, acc)
      );
    }
  }
}

/// Rewrites a template `let`/`let*`/`par-let` with proper parallel/sequential scoping, falling back to
/// opaque on exotic shapes.
[[nodiscard]] AlVal xa_mtp_let(auto f, auto sc, auto mlex, auto env, auto tpset) {
  const auto bnds = al_nth(int64_t{1}, f);
  if (al_is_null(al_is_pair(al_tail(f)))) {
    return xa_mtp_opaque(f, mlex, env);
  } else if (al_truthy(xa_mtp_hole_p(bnds))) {
    return al_cons(al_head(f), al_cons(xa_mtp_hole(bnds, mlex, env), xa_mtp_list(al_tail(al_tail(f)), sc, mlex, env, tpset)));
  } else if (al_truthy(xa_mtp_bnds_ok(bnds))) {
    const auto isstar = al_equal(al_string_downcase(al_str(al_head(f))), "let*");
    const auto br = xa_mtp_bnds_loop(bnds, sc, isstar, sc, mlex, env, tpset, nullptr);
    return al_cons(al_head(f), al_cons(al_head(br), xa_mtp_list(al_tail(al_tail(f)), al_tail(br), mlex, env, tpset)));
  } else {
    return xa_mtp_opaque(f, mlex, env);
  }
}

/// Rewrites a template `bind`/`mv-let` form, qualifying the producer in outer scope and body in extended binder scope.
[[nodiscard]] AlVal xa_mtp_bind_form(auto f, auto sc, auto mlex, auto env, auto tpset) {
  if (al_is_pair(al_tail(f)) &&
    al_is_pair(al_tail(al_tail(f))) &&
    al_truthy(xa_mtp_params_ok(al_nth(int64_t{1}, f)))) {
    const auto pr = xa_mtp_params(al_nth(int64_t{1}, f), sc, mlex, env, tpset);
    return al_cons(al_head(f), al_cons(al_head(pr), al_cons(xa_mtp_sub(al_nth(int64_t{2}, f), sc, mlex, env, tpset), xa_mtp_list(al_tail(al_tail(al_tail(f))), al_tail(pr), mlex, env, tpset))));
  } else {
    return xa_mtp_opaque(f, mlex, env);
  }
}

/// Rewrites all `cond` clauses inside a macro template while preserving unquote-hole clauses and dotted tails.
[[nodiscard]] AlVal xa_mtp_cond_cls(auto cls, auto sc, auto mlex, auto env, auto tpset, auto acc) {
  if (al_is_null(cls)) {
    return al_reverse(acc);
  } else if (al_is_null(al_is_pair(cls))) {
    return xa_mtp_rev_onto(acc, cls);
  } else if (al_truthy(xa_mtp_hole_p(cls))) {
    return xa_mtp_rev_onto(acc, xa_mtp_hole(cls, mlex, env));
  } else {
    const auto cl = al_head(cls);
    return xa_mtp_cond_cls(
      al_tail(cls),
      sc,
      mlex,
      env,
      tpset,
      al_cons(al_if(al_truthy(xa_mtp_hole_p(cl)), [&]() { return xa_mtp_hole(cl, mlex, env); }, [&]() { return xa_mtp_list(cl, sc, mlex, env, tpset); }), acc)
    );
  }
}

/// Rewrites `case` clause bodies inside a macro template while keeping key datums opaque (only expanding unquote holes).
[[nodiscard]] AlVal xa_mtp_case_cls(auto cls, auto sc, auto mlex, auto env, auto tpset, auto acc) {
  if (al_is_null(cls)) {
    return al_reverse(acc);
  } else if (al_is_null(al_is_pair(cls))) {
    return xa_mtp_rev_onto(acc, cls);
  } else if (al_truthy(xa_mtp_hole_p(cls))) {
    return xa_mtp_rev_onto(acc, xa_mtp_hole(cls, mlex, env));
  } else {
    const auto cl = al_head(cls);
    return xa_mtp_case_cls(
      al_tail(cls),
      sc,
      mlex,
      env,
      tpset,
      al_cons([&]() -> AlVal {
        if (al_truthy(xa_mtp_hole_p(cl))) {
          return xa_mtp_hole(cl, mlex, env);
        } else if (al_is_pair(cl)) {
          return al_cons(xa_mtp_opaque(al_head(cl), mlex, env), xa_mtp_list(al_tail(cl), sc, mlex, env, tpset));
        } else {
          return cl;
        }
      }(), acc)
    );
  }
}

/// Explicit-stack check detecting whether a template match pattern contains any `,` or `,@` unquote holes.
[[nodiscard]] AlVal xa_mtp_pat_has_hole(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else if (al_truthy(xa_mtp_hole_p(al_head(stk)))) {
    return true;
  } else if (al_is_pair(al_head(stk))) {
    return xa_mtp_pat_has_hole(al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))));
  } else {
    return xa_mtp_pat_has_hole(al_tail(stk));
  }
}

/// Variables an opaque (hole-carrying) pattern may bind: every binder symbol (including record pun `(:k)` and
/// `(: pat T)` / `(:k :opt pat [dflt])`) except list heads, quoted data, `_`, `t`, and `nil`.
[[nodiscard]] AlVal xa_mtp_pat_syms(auto stk, auto sc) {
  if (al_is_null(stk)) {
    return sc;
  } else if (al_is_sym(al_head(stk))) {
    const auto s = al_string_downcase(al_str(al_head(stk)));
    if (al_is_null(al_head(stk)) || al_equal(s, "_") || al_equal(s, "t")) {
      return xa_mtp_pat_syms(al_tail(stk), sc);
    } else {
      return xa_mtp_pat_syms(al_tail(stk), xa_avl_put(s, true, sc));
    }
  } else if (al_is_pair(al_head(stk))) {
    const auto p = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(al_head(p)) && (!al_is_null(al_head(p)))) {
      const auto hs = al_string_downcase(al_str(al_head(p)));
      if (al_equal(hs, "quote") || al_equal(hs, "__xa_vec_lit")) {
        return xa_mtp_pat_syms(rem, sc);
      } else if (al_equal(hs, ":") && al_is_pair(al_tail(p))) {
        return xa_mtp_pat_syms(al_cons(al_head(al_tail(p)), rem), sc);
      } else if ((al_len(hs) > int64_t{1}) && al_equal(al_at_c<0>(hs), int64_t{58})) {
        if (al_is_null(al_tail(p))) {
          const auto pun = al_sub(hs, int64_t{1}, al_len(hs));
          if (al_equal(pun, "_") || al_equal(pun, "t") || al_equal(pun, "nil")) {
            return xa_mtp_pat_syms(rem, sc);
          } else {
            return xa_mtp_pat_syms(rem, xa_avl_put(pun, true, sc));
          }
        } else if (al_is_pair(al_tail(p)) &&
          al_is_sym(al_head(al_tail(p))) &&
          al_equal(al_string_downcase(al_str(al_head(al_tail(p)))), ":opt") &&
          al_is_pair(al_tail(al_tail(p)))) {
          return xa_mtp_pat_syms(al_cons(al_head(al_tail(al_tail(p))), rem), sc);
        } else {
          return xa_mtp_pat_syms(al_cons(al_tail(p), rem), sc);
        }
      } else {
        return xa_mtp_pat_syms(al_cons(al_tail(p), rem), sc);
      }
    } else {
      return xa_mtp_pat_syms(al_cons(al_head(p), al_cons(al_tail(p), rem)), sc);
    }
  } else {
    return xa_mtp_pat_syms(al_tail(stk), sc);
  }
}

/// Rewrites `match`/`recv-match` clauses in a macro template with pattern-bound variables shadowing module bindings.
[[nodiscard]] AlVal xa_mtp_match_cls(auto cls, auto isrecv, auto sc, auto mlex, auto env, auto tpset, auto acc) {
  if (al_is_null(cls)) {
    return al_reverse(acc);
  } else if (al_is_null(al_is_pair(cls))) {
    return xa_mtp_rev_onto(acc, cls);
  } else if (al_truthy(xa_mtp_hole_p(cls))) {
    return xa_mtp_rev_onto(acc, xa_mtp_hole(cls, mlex, env));
  } else {
    const auto cl = al_head(cls);
    return xa_mtp_match_cls(
      al_tail(cls),
      isrecv,
      sc,
      mlex,
      env,
      tpset,
      al_cons([&]() -> AlVal {
        if (al_truthy(xa_mtp_hole_p(cl))) {
          return xa_mtp_hole(cl, mlex, env);
        } else if (al_is_null(al_is_pair(cl))) {
          return cl;
        } else if (al_truthy(isrecv) &&
          al_is_pair(al_head(cl)) &&
          al_is_sym(al_head(al_head(cl))) &&
          al_equal(al_string_downcase(al_str(al_head(al_head(cl)))), ":after") &&
          al_is_pair(al_tail(al_head(cl)))) {
          return al_cons(al_list(
            al_head(al_head(cl)),
            xa_mtp_sub(al_nth(int64_t{1}, al_head(cl)), sc, mlex, env, tpset)
          ), xa_mtp_list(al_tail(cl), sc, mlex, env, tpset));
        } else if (al_truthy(xa_mtp_pat_has_hole(al_list(al_head(cl))))) {
          return al_cons(xa_mtp_opaque(al_head(cl), mlex, env), xa_mtp_list(al_tail(cl), xa_mtp_pat_syms(al_list(al_head(cl)), sc), mlex, env, tpset));
        } else {
          const auto pr = xa_mod_pat_eval(al_head(cl), nullptr, env, sc, nullptr);
          return al_cons(al_head(pr), xa_mtp_list(al_tail(cl), al_tail(pr), mlex, env, tpset));
        }
      }(), acc)
    );
  }
}

/// Qualifies a macro-template call head, rewriting unshadowed control/effectful builtins to unshadowable `__xa_b_*` aliases.
[[nodiscard]] AlVal xa_mtp_call_head(auto s, auto sc, auto env) {
  const auto r = xa_mtp_sym(s, sc, env);
  if (al_is_sym(r) && al_eq(r, s) && (!al_is_null(s))) {
    const auto nm = al_string_downcase(al_str(s));
    if (al_is_null(xa_sb_has_p(nm, sc)) && al_truthy(xa_mtp_shielded_bi_p(nm))) {
      return al_sym(al_cat("__xa_b_", nm));
    } else {
      return r;
    }
  } else {
    return r;
  }
}

/// Rewrites a template `if-some` or `when-some` form with sequential binder scoping over `then`/body only (not `else`).
[[nodiscard]] AlVal xa_mtp_some_form(auto f, auto is_if, auto sc, auto mlex, auto env, auto tpset) {
  if (al_is_null(al_is_pair(al_tail(f)))) {
    return xa_mtp_opaque(f, mlex, env);
  } else {
    const auto spec = al_nth(int64_t{1}, f);
    const auto rest = al_tail(al_tail(f));
    if (al_truthy(xa_mtp_hole_p(spec))) {
      return al_cons(al_head(f), al_cons(xa_mtp_hole(spec, mlex, env), xa_mtp_list(rest, sc, mlex, env, tpset)));
    } else if (al_is_pair(spec) &&
      (al_is_sym(al_head(spec)) || al_truthy(xa_mtp_hole_p(al_head(spec)))) &&
      al_truthy(xa_proper_list_p(spec)) &&
      al_equal(xa_list_len(spec), int64_t{2})) {
      const auto br = xa_mtp_bnds_loop(al_list(spec), sc, true, sc, mlex, env, tpset, nullptr);
      const auto nspec = al_head(al_head(br));
      const auto bsc = al_tail(br);
      if (al_truthy(is_if) && al_is_pair(rest)) {
        return al_cons(al_head(f), al_cons(nspec, al_cons(xa_mtp_sub(al_head(rest), bsc, mlex, env, tpset), xa_mtp_list(al_tail(rest), sc, mlex, env, tpset))));
      } else {
        return al_cons(al_head(f), al_cons(nspec, xa_mtp_list(rest, bsc, mlex, env, tpset)));
      }
    } else if (al_is_pair(spec) && al_truthy(xa_mtp_bnds_ok(spec))) {
      const auto br = xa_mtp_bnds_loop(spec, sc, true, sc, mlex, env, tpset, nullptr);
      const auto bsc = al_tail(br);
      if (al_truthy(is_if) && al_is_pair(rest)) {
        return al_cons(al_head(f), al_cons(al_head(br), al_cons(xa_mtp_sub(al_head(rest), bsc, mlex, env, tpset), xa_mtp_list(al_tail(rest), sc, mlex, env, tpset))));
      } else {
        return al_cons(al_head(f), al_cons(al_head(br), xa_mtp_list(rest, bsc, mlex, env, tpset)));
      }
    } else {
      return xa_mtp_opaque(f, mlex, env);
    }
  }
}

/// Rewrites a template `if-match` or `when-match` form, scoping pattern binders over `then`/body only (not `else`).
[[nodiscard]] AlVal xa_mtp_ifmatch_form(auto f, auto is_if, auto sc, auto mlex, auto env, auto tpset) {
  if (al_is_null(al_is_pair(al_tail(f))) || al_is_null(al_is_pair(al_tail(al_tail(f))))) {
    return xa_mtp_opaque(f, mlex, env);
  } else {
    const auto pat = al_nth(int64_t{1}, f);
    const auto nscrut = xa_mtp_sub(al_nth(int64_t{2}, f), sc, mlex, env, tpset);
    const auto rest = al_tail(al_tail(al_tail(f)));
    const auto pr = al_if(al_truthy(xa_mtp_pat_has_hole(al_list(pat))), [&]() { return al_cons(xa_mtp_opaque(pat, mlex, env), xa_mtp_pat_syms(al_list(pat), sc)); }, [&]() { return xa_mod_pat_eval(pat, nullptr, env, sc, nullptr); });
    const auto npat = al_head(pr);
    const auto psc = al_tail(pr);
    if (al_truthy(is_if) && al_is_pair(rest)) {
      return al_cons(al_head(f), al_cons(npat, al_cons(nscrut, al_cons(xa_mtp_sub(al_head(rest), psc, mlex, env, tpset), xa_mtp_list(al_tail(rest), sc, mlex, env, tpset)))));
    } else {
      return al_cons(al_head(f), al_cons(npat, al_cons(nscrut, xa_mtp_list(rest, psc, mlex, env, tpset))));
    }
  }
}

/// Core scope-aware macro-template walker qualifying free module symbols while threading `tpset` into nested
/// type annotations and leaving binders, quotes, and decls intact.
[[nodiscard]] AlVal xa_mtp_expr_tp(auto f, auto sc, auto mlex, auto env, auto tpset) {
  if (al_is_null(al_is_pair(f))) {
    if (al_is_sym(f) && (!al_is_null(f))) {
      return xa_mtp_sym(f, sc, env);
    } else {
      return f;
    }
  } else if (al_truthy(xa_mtp_hole_p(f))) {
    return xa_mtp_hole(f, mlex, env);
  } else if (al_is_null(xa_proper_list_p(f))) {
    return xa_mtp_opaque(f, mlex, env);
  } else if (al_is_null(al_is_sym(al_head(f)))) {
    return xa_mtp_list(f, sc, mlex, env, tpset);
  } else {
    const auto hn = al_string_downcase(al_str(al_head(f)));
    if (al_equal(hn, "quote") ||
      al_equal(hn, "__xa_vec_lit") ||
      al_equal(hn, "quasiquote") ||
      al_equal(hn, "unquote") ||
      al_equal(hn, "unquote-splicing") ||
      al_equal(hn, "struct") ||
      al_equal(hn, "defstruct") ||
      al_equal(hn, "data") ||
      al_equal(hn, "type") ||
      al_equal(hn, "module") ||
      al_equal(hn, "import") ||
      al_equal(hn, "export")) {
      return xa_mtp_opaque(f, mlex, env);
    } else if (al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) {
      return xa_mtp_let(f, sc, mlex, env, tpset);
    } else if (al_equal(hn, "lambda")) {
      return xa_mtp_lambda(f, sc, mlex, env, tpset);
    } else if (al_equal(hn, "bind") || al_equal(hn, "mv-let")) {
      return xa_mtp_bind_form(f, sc, mlex, env, tpset);
    } else if (al_equal(hn, "if-some") || al_equal(hn, "when-some")) {
      return xa_mtp_some_form(f, al_equal(hn, "if-some"), sc, mlex, env, tpset);
    } else if (al_equal(hn, "if-match") || al_equal(hn, "when-match")) {
      return xa_mtp_ifmatch_form(f, al_equal(hn, "if-match"), sc, mlex, env, tpset);
    } else if (al_equal(hn, "def") ||
      al_equal(hn, "defun") ||
      al_equal(hn, "def-") ||
      al_equal(hn, "defun-local") ||
      al_equal(hn, "defmacro")) {
      return xa_mtp_def(f, sc, mlex, env, tpset);
    } else if (al_equal(hn, "cond")) {
      return al_cons(al_head(f), xa_mtp_cond_cls(al_tail(f), sc, mlex, env, tpset, nullptr));
    } else if (al_equal(hn, "case")) {
      if (al_is_pair(al_tail(f))) {
        return al_cons(al_head(f), al_cons(xa_mtp_sub(al_nth(int64_t{1}, f), sc, mlex, env, tpset), xa_mtp_case_cls(al_tail(al_tail(f)), sc, mlex, env, tpset, nullptr)));
      } else {
        return f;
      }
    } else if (al_equal(hn, "match")) {
      if (al_is_pair(al_tail(f))) {
        return al_cons(al_head(f), al_cons(xa_mtp_sub(al_nth(int64_t{1}, f), sc, mlex, env, tpset), xa_mtp_match_cls(al_tail(al_tail(f)), nullptr, sc, mlex, env, tpset, nullptr)));
      } else {
        return f;
      }
    } else if (al_equal(hn, "recv-match")) {
      return al_cons(al_head(f), xa_mtp_match_cls(al_tail(f), true, sc, mlex, env, tpset, nullptr));
    } else if (al_equal(hn, "if") ||
      al_equal(hn, "and") ||
      al_equal(hn, "or") ||
      al_equal(hn, "progn") ||
      al_equal(hn, "__xa_while") ||
      al_equal(hn, "catch-return") ||
      al_equal(hn, "return-val") ||
      al_equal(hn, "values") ||
      al_equal(hn, "with-arena") ||
      al_equal(hn, "future") ||
      al_equal(hn, "->>")) {
      return al_cons(al_head(f), xa_mtp_list(al_tail(f), sc, mlex, env, tpset));
    } else {
      return al_cons(xa_mtp_call_head(al_head(f), sc, env), xa_mtp_list(al_tail(f), sc, mlex, env, tpset));
    }
  }
}

/// Entry point for scope-aware macro-template expression walking with an initially empty type-parameter set.
[[nodiscard]] AlVal xa_mtp_expr(auto f, auto sc, auto mlex, auto env) {
  return xa_mtp_expr_tp(f, sc, mlex, env, nullptr);
}

/// names a template defines itself (def/defun/defmacro heads at any depth): they belong to the use site
[[nodiscard]] AlVal xa_mtp_def_names(auto stk, auto sc) {
  if (al_is_null(stk)) {
    return sc;
  } else if (al_is_null(al_is_pair(al_head(stk)))) {
    return xa_mtp_def_names(al_tail(stk), sc);
  } else {
    const auto x = al_head(stk);
    const auto hd = al_head(x);
    const auto hn = al_if(al_is_sym(hd), [&]() { return al_string_downcase(al_str(hd)); }, [&]() { return ""; });
    const auto sc2 = [&]() -> AlVal {
      if ((al_equal(hn, "def") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun-local") ||
          al_equal(hn, "defmacro")) &&
        al_is_pair(al_tail(x)) &&
        (!(al_is_null(xa_def_hdr_name(al_nth(int64_t{1}, x)))))) {
        return xa_avl_put(al_string_downcase(al_str(xa_def_hdr_name(al_nth(int64_t{1}, x)))), true, sc);
      } else {
        return sc;
      }
    }();
    return xa_mtp_def_names(al_cons(al_head(x), al_cons(al_tail(x), al_tail(stk))), sc2);
  }
}

/// Entry point for template hygiene rewriting; pre-seeds scope with names defined by the template so they
/// stay use-site local.
[[nodiscard]] AlVal xa_mod_tpl_root(auto form, auto mlex, auto env) {
  return xa_mtp_expr(form, xa_mtp_def_names(al_list(form), nullptr), mlex, env);
}

/// Element-by-element quasiquote rewriter for `__xa_vec_lit` bodies so literal `unquote`/`quasiquote` symbols
/// inside vectors never hijack the tail spine.
[[nodiscard]] AlVal xa_mod_rw_qq_vec(auto xs, auto depth, auto lex, auto env, auto kstk) {
  if (al_is_null(al_is_pair(xs))) {
    return xa_mod_rw_qq_cont(xs, lex, env, kstk);
  } else {
    return xa_mod_rw_qq_eval(
      al_head(xs),
      depth,
      lex,
      env,
      al_cons(al_list(int64_t{3}, al_tail(xs), depth), kstk)
    );
  }
}

/// Explicit-stack quasiquote rewriter for non-template data: leaves template structure untouched and
/// qualifies depth-0 unquotes.
[[nodiscard]] AlVal xa_mod_rw_qq_eval(auto form, auto depth, auto lex, auto env, auto kstk) {
  if (al_is_null(al_is_pair(form))) {
    return xa_mod_rw_qq_cont(form, lex, env, kstk);
  } else {
    const auto hd = al_head(form);
    const auto tl = al_tail(form);
    if (al_is_sym(hd) && al_equal(al_string_downcase(al_str(hd)), "__xa_vec_lit")) {
      return xa_mod_rw_qq_vec(tl, depth, lex, env, al_cons(al_list(int64_t{1}, hd), kstk));
    } else if (al_is_sym(hd) &&
      (al_equal(al_string_downcase(al_str(hd)), "unquote") ||
        al_equal(al_string_downcase(al_str(hd)), "unquote-splicing")) &&
      al_is_pair(tl) &&
      al_is_null(al_tail(tl))) {
      if (al_equal(depth, int64_t{0})) {
        return xa_mod_rw_qq_cont(al_list(hd, xa_mod_rw_expr(al_head(tl), lex, env)), lex, env, kstk);
      } else {
        return xa_mod_rw_qq_eval(
          al_head(tl),
          (depth - int64_t{1}),
          lex,
          env,
          al_cons(al_list(int64_t{2}, hd), kstk)
        );
      }
    } else if (al_is_sym(hd) &&
      al_equal(al_string_downcase(al_str(hd)), "quasiquote") &&
      al_is_pair(tl) &&
      al_is_null(al_tail(tl))) {
      return xa_mod_rw_qq_eval(
        al_head(tl),
        (depth + int64_t{1}),
        lex,
        env,
        al_cons(al_list(int64_t{2}, hd), kstk)
      );
    } else {
      return xa_mod_rw_qq_eval(hd, depth, lex, env, al_cons(al_list(int64_t{0}, tl, depth), kstk));
    }
  }
}

/// Continuation step of `xa-mod-rw-qq-eval` rebuilding rewritten quasiquote cons trees and nested unquote wrappers.
[[nodiscard]] AlVal xa_mod_rw_qq_cont(auto val, auto lex, auto env, auto kstk) {
  if (al_is_null(kstk)) {
    return val;
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    const auto kind = al_head(fr);
    if (al_equal(kind, int64_t{0})) {
      return xa_mod_rw_qq_eval(
        al_nth(int64_t{1}, fr),
        al_nth(int64_t{2}, fr),
        lex,
        env,
        al_cons(al_list(int64_t{1}, val), rem)
      );
    } else if (al_equal(kind, int64_t{1})) {
      return xa_mod_rw_qq_cont(al_cons(al_nth(int64_t{1}, fr), val), lex, env, rem);
    } else if (al_equal(kind, int64_t{3})) {
      return xa_mod_rw_qq_vec(
        al_nth(int64_t{1}, fr),
        al_nth(int64_t{2}, fr),
        lex,
        env,
        al_cons(al_list(int64_t{1}, val), rem)
      );
    } else {
      return xa_mod_rw_qq_cont(al_list(al_nth(int64_t{1}, fr), val), lex, env, rem);
    }
  }
}

/// macro-time code (a defmacro body, a macro-time helper copy) calls a flowing module helper through its
/// macro-time copy `<mod>/__xa_mh_<name>`; the helper's own run-time definition is never altered
[[nodiscard]] AlVal xa_mod_rw_csym(auto s, auto lex, auto env, auto callp) {
  const auto r = xa_mod_rw_sym(s, lex, nullptr, env);
  if (al_truthy(callp) &&
    (!(al_is_null(al_nth(int64_t{7}, env)))) &&
    (!(al_is_null(al_nth(int64_t{0}, env)))) &&
    al_is_sym(s) &&
    (!al_is_null(s)) &&
    (!(al_is_null(al_nth(int64_t{10}, env))))) {
    const auto nm = al_string_downcase(al_str(s));
    if (al_is_null(xa_sb_has_p(nm, lex)) &&
      (!(al_is_null(xa_sb_has_p(nm, al_nth(int64_t{10}, env))))) &&
      al_equal(al_string_downcase(al_str(r)), al_cat(al_nth(int64_t{0}, env), al_cat("/", nm)))) {
      return al_sym(al_cat(al_nth(int64_t{0}, env), al_cat("/__xa_mh_", nm)));
    } else {
      return r;
    }
  } else {
    return r;
  }
}

/// Main explicit-stack module-expression rewriter resolving imports, aliases, local defs, and hygienic
/// macro-time templates.
[[nodiscard]] AlVal xa_mod_rw_expr_eval(auto expr, auto lex, auto env, auto kstk) {
  if (al_is_null(al_is_pair(expr))) {
    if (al_is_sym(expr)) {
      return xa_mod_rw_expr_cont(xa_mod_rw_csym(expr, lex, env, true), lex, env, kstk);
    } else {
      return xa_mod_rw_expr_cont(expr, lex, env, kstk);
    }
  } else if (al_is_null(xa_mod_proper_list_p(al_tail(expr)))) {
    return xa_mod_rw_expr_cont(expr, lex, env, kstk);
  } else {
    const auto hd = al_head(expr);
    const auto args = al_tail(expr);
    if (al_is_null(al_is_sym(hd))) {
      return xa_mod_rw_expr_list(expr, lex, env, kstk);
    } else {
      const auto hn = al_string_downcase(al_str(hd));
      if (al_truthy(xa_str_in(hn, "if-some", "when-some", "if-match", "when-match"))) {
        return xa_mod_rw_expr_cont(xa_mod_rw_bform(hd, hn, args, lex, env), lex, env, kstk);
      } else if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
        return xa_mod_rw_expr_cont(
          [&]() -> AlVal {
            if (al_equal(hn, "quote") &&
              (!(al_is_null(al_nth(int64_t{7}, env)))) &&
              al_is_pair(args) &&
              al_truthy(xa_mfl_memq(expr, al_nth(int64_t{8}, env)))) {
              return al_list(hd, xa_mtp_sym(al_head(args), nullptr, env));
            } else {
              return expr;
            }
          }(),
          lex,
          env,
          kstk
        );
      } else if (al_equal(hn, "quasiquote")) {
        if (al_is_pair(args) && al_is_null(al_tail(args))) {
          return xa_mod_rw_expr_cont(
            al_list(
              hd,
              [&]() -> AlVal {
                if ((!(al_is_null(al_nth(int64_t{7}, env)))) &&
                  al_truthy(xa_mfl_memq(expr, al_nth(int64_t{8}, env)))) {
                  return xa_mod_tpl_root(al_head(args), lex, env);
                } else {
                  return xa_mod_rw_qq_eval(al_head(args), int64_t{0}, lex, env, nullptr);
                }
              }()
            ),
            lex,
            env,
            kstk
          );
        } else {
          throw std::runtime_error(al_str("Malformed quasiquote: expects 1 argument"));
        }
      } else if (al_equal(hn, "module")) {
        throw std::runtime_error(al_str("Module error: module must be at top level"));
      } else if (al_equal(hn, "import")) {
        throw std::runtime_error(al_str("Module error: (import ...) is only allowed at top level or inside (module ...)"));
      } else if ((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) &&
        al_is_pair(args) &&
        al_truthy(xa_mod_bnds_pair_list_p(al_head(args)))) {
        const auto bnds = al_head(args);
        const auto body = al_tail(args);
        if (al_is_null(bnds)) {
          return xa_mod_rw_expr_list(
            body,
            lex,
            env,
            al_cons(al_list(int64_t{1}, al_list(hd, nullptr)), kstk)
          );
        } else {
          const auto b0 = al_head(bnds);
          const auto nlhs = xa_mod_rw_bnd_pair(b0, lex, nullptr, env);
          return xa_mod_rw_expr_eval(
            al_nth(int64_t{1}, b0),
            lex,
            env,
            al_cons(al_list(
              int64_t{2},
              hd,
              nullptr,
              al_tail(bnds),
              body,
              nlhs,
              lex,
              al_equal(hn, "let*"),
              lex
            ), kstk)
          );
        }
      } else if ((al_equal(hn, "mv-let") || al_equal(hn, "bind")) &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args)) &&
        al_truthy(xa_mod_proper_list_p(al_head(args)))) {
        const auto pr = xa_mod_rw_params(al_head(args), lex, env);
        return xa_mod_rw_expr_eval(
          al_nth(int64_t{1}, args),
          lex,
          env,
          al_cons(al_list(
            int64_t{3},
            hd,
            al_nth(int64_t{0}, pr),
            al_tail(al_tail(args)),
            al_nth(int64_t{1}, pr)
          ), kstk)
        );
      } else if (al_equal(hn, "lambda") &&
        al_is_pair(args) &&
        al_truthy(xa_mod_proper_list_p(al_head(args)))) {
        const auto lh = xa_parse_lambda_hdr(args);
        const auto pr = xa_mod_rw_params(al_nth(int64_t{0}, lh), lex, env);
        const auto pfx = [&]() -> AlVal {
          if (al_truthy(al_nth(int64_t{2}, lh))) {
            return al_list(
              hd,
              al_nth(int64_t{0}, pr),
              al_sym("->"),
              xa_mod_rw_ret_sig(al_nth(int64_t{3}, lh), al_nth(int64_t{1}, pr), env)
            );
          } else {
            return al_list(hd, al_nth(int64_t{0}, pr));
          }
        }();
        return xa_mod_rw_expr_list(
          al_nth(int64_t{4}, lh),
          al_nth(int64_t{1}, pr),
          env,
          al_cons(al_list(int64_t{1}, pfx), kstk)
        );
      } else if (al_equal(hn, "case") &&
        al_is_pair(args) &&
        al_truthy(xa_mod_all_proper_pairs_p(al_tail(args)))) {
        return xa_mod_rw_expr_eval(
          al_head(args),
          lex,
          env,
          al_cons(al_list(int64_t{4}, hd, al_tail(args), lex), kstk)
        );
      } else if (al_equal(hn, "cond") && al_truthy(xa_mod_all_proper_pairs_p(args))) {
        return xa_mod_rw_expr_cond(args, lex, env, kstk);
      } else if (al_equal(hn, "match") &&
        al_is_pair(args) &&
        al_truthy(xa_mod_all_proper_pairs_p(al_tail(args)))) {
        return xa_mod_rw_expr_eval(
          al_head(args),
          lex,
          env,
          al_cons(al_list(int64_t{6}, hd, al_tail(args), lex), kstk)
        );
      } else if (al_equal(hn, "recv-match") && al_truthy(xa_mod_all_proper_pairs_p(args))) {
        return xa_mod_rw_expr_matchcls(
          args,
          true,
          lex,
          env,
          al_cons(al_list(int64_t{1}, al_list(hd)), kstk)
        );
      } else if (al_equal(hn, "if") ||
        al_equal(hn, "and") ||
        al_equal(hn, "or") ||
        al_equal(hn, "progn") ||
        al_equal(hn, "__xa_while") ||
        al_equal(hn, "catch-return") ||
        al_equal(hn, "return-val") ||
        al_equal(hn, "values") ||
        al_equal(hn, "with-arena") ||
        al_equal(hn, "let") ||
        al_equal(hn, "let*") ||
        al_equal(hn, "par-let") ||
        al_equal(hn, "mv-let") ||
        al_equal(hn, "bind") ||
        al_equal(hn, "lambda") ||
        al_equal(hn, "case") ||
        al_equal(hn, "cond") ||
        al_equal(hn, "match") ||
        al_equal(hn, "recv-match") ||
        al_equal(hn, "future") ||
        al_equal(hn, "->>")) {
        return xa_mod_rw_expr_list(args, lex, env, al_cons(al_list(int64_t{1}, al_list(hd)), kstk));
      } else if (al_equal(hn, "pack-dyn") && al_is_pair(args)) {
        return xa_mod_rw_expr_list(
          al_tail(args),
          lex,
          env,
          al_cons(al_list(
            int64_t{1},
            al_list(hd, xa_mod_rw_dyn_spec(al_head(args), xa_nth_safe(int64_t{11}, env), env))
          ), kstk)
        );
      } else if (al_equal(hn, "__xa_setq")) {
        const auto v = xa_mod_rw_sym(al_head(args), lex, nullptr, env);
        return xa_mod_rw_expr_list(
          al_tail(args),
          lex,
          env,
          al_cons(al_list(int64_t{1}, al_list(hd, v)), kstk)
        );
      } else {
        const auto nhd = xa_mod_rw_csym(hd, lex, env, xa_mfl_memq(expr, al_nth(int64_t{8}, env)));
        return xa_mod_rw_expr_list(args, lex, env, al_cons(al_list(int64_t{1}, al_list(nhd)), kstk));
      }
    }
  }
}

/// Explicit-stack helper rewriting every test and body expression of a `cond` form during module qualification.
[[nodiscard]] AlVal xa_mod_rw_expr_cond(auto cls, auto lex, auto env, auto kstk) {
  if (al_is_null(cls)) {
    return xa_mod_rw_expr_cont(al_list(al_sym("cond")), lex, env, kstk);
  } else {
    return xa_mod_rw_expr_list(
      al_head(cls),
      lex,
      env,
      al_cons(al_list(int64_t{5}, nullptr, al_tail(cls), lex), al_cons(al_list(int64_t{1}, al_list(al_sym("cond"))), kstk))
    );
  }
}

/// Explicit-stack helper rewriting `case` clause bodies during module qualification while keeping key datums literal.
[[nodiscard]] AlVal xa_mod_rw_expr_casecls(auto cls, auto lex, auto env, auto kstk) {
  if (al_is_null(cls)) {
    return xa_mod_rw_expr_cont(nullptr, lex, env, kstk);
  } else {
    const auto cl0 = al_head(cls);
    return xa_mod_rw_expr_list(
      al_tail(cl0),
      lex,
      env,
      al_cons(al_list(int64_t{7}, nullptr, al_tail(cls), al_head(cl0), lex), kstk)
    );
  }
}

/// Explicit-stack helper qualifying `match`/`recv-match` patterns, `:after` timeouts, and arm bodies with pattern scope.
[[nodiscard]] AlVal xa_mod_rw_expr_matchcls(auto cls, auto isrecv, auto lex, auto env, auto kstk) {
  if (al_is_null(cls)) {
    return xa_mod_rw_expr_cont(nullptr, lex, env, kstk);
  } else {
    const auto cl0 = al_head(cls);
    if (al_truthy(isrecv) &&
      al_is_pair(al_head(cl0)) &&
      al_is_sym(al_head(al_head(cl0))) &&
      al_equal(al_string_downcase(al_str(al_head(al_head(cl0)))), ":after")) {
      const auto a0 = al_head(cl0);
      return xa_mod_rw_expr_eval(
        al_nth(int64_t{1}, a0),
        lex,
        env,
        al_cons(al_list(int64_t{9}, nullptr, al_tail(cls), al_tail(cl0), isrecv, lex), kstk)
      );
    } else {
      const auto pr = xa_mod_pat_eval(al_head(cl0), nullptr, env, lex, nullptr);
      const auto npat = al_head(pr);
      const auto clex = al_tail(pr);
      return xa_mod_rw_expr_list(
        al_tail(cl0),
        clex,
        env,
        al_cons(al_list(int64_t{8}, nullptr, al_tail(cls), npat, isrecv, lex), kstk)
      );
    }
  }
}

/// Continuation machine for `xa-mod-rw-expr-eval` reconstructing qualified `let*`, `mv-let`, `case`, `cond`,
/// and `match` forms.
[[nodiscard]] AlVal xa_mod_rw_expr_cont(auto val, auto lex, auto env, auto kstk) {
  if (al_is_null(kstk)) {
    return val;
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    const auto kind = al_head(fr);
    if (al_equal(kind, int64_t{0})) {
      const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
      const auto todo = al_nth(int64_t{2}, fr);
      if (al_is_null(todo)) {
        return xa_mod_rw_expr_cont(al_reverse(ndone), lex, env, rem);
      } else {
        return xa_mod_rw_expr_eval(
          al_head(todo),
          al_nth(int64_t{3}, fr),
          env,
          al_cons(al_list(int64_t{0}, ndone, al_tail(todo), al_nth(int64_t{3}, fr)), rem)
        );
      }
    } else if (al_equal(kind, int64_t{1})) {
      return xa_mod_rw_expr_cont(xa_append_fast(al_nth(int64_t{1}, fr), val), lex, env, rem);
    } else if (al_equal(kind, int64_t{2})) {
      const auto hd = al_nth(int64_t{1}, fr);
      const auto ndone = al_cons(al_list(al_nth(int64_t{5}, fr), val), al_nth(int64_t{2}, fr));
      const auto btodo = al_nth(int64_t{3}, fr);
      const auto body = al_nth(int64_t{4}, fr);
      const auto curlex = al_nth(int64_t{6}, fr);
      const auto isstar = al_nth(int64_t{7}, fr);
      const auto baselex = al_nth(int64_t{8}, fr);
      const auto vn = al_string_downcase(al_str(xa_mac_bnd_var(al_list(al_nth(int64_t{5}, fr), nullptr))));
      const auto nextlex = al_if(al_truthy(isstar), [&]() { return xa_avl_put(vn, true, curlex); }, [&]() { return curlex; });
      if (al_is_null(btodo)) {
        const auto rbnds = al_reverse(ndone);
        const auto f_lex = al_if(al_truthy(isstar), [&]() { return nextlex; }, [&]() { return xa_mod_lex_add_bnds(rbnds, baselex); });
        return xa_mod_rw_expr_list(
          body,
          f_lex,
          env,
          al_cons(al_list(int64_t{1}, al_list(hd, rbnds)), rem)
        );
      } else {
        const auto bn = al_head(btodo);
        const auto nlhs = xa_mod_rw_bnd_pair(bn, nextlex, nullptr, env);
        return xa_mod_rw_expr_eval(
          al_nth(int64_t{1}, bn),
          nextlex,
          env,
          al_cons(al_list(int64_t{2}, hd, ndone, al_tail(btodo), body, nlhs, nextlex, isstar, baselex), rem)
        );
      }
    } else if (al_equal(kind, int64_t{3})) {
      return xa_mod_rw_expr_list(
        al_nth(int64_t{3}, fr),
        al_nth(int64_t{4}, fr),
        env,
        al_cons(al_list(int64_t{1}, al_list(al_nth(int64_t{1}, fr), al_nth(int64_t{2}, fr), val)), rem)
      );
    } else if (al_equal(kind, int64_t{4})) {
      return xa_mod_rw_expr_casecls(
        al_nth(int64_t{2}, fr),
        al_nth(int64_t{3}, fr),
        env,
        al_cons(al_list(int64_t{1}, al_list(al_nth(int64_t{1}, fr), val)), rem)
      );
    } else if (al_equal(kind, int64_t{5})) {
      const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
      const auto todo = al_nth(int64_t{2}, fr);
      if (al_is_null(todo)) {
        return xa_mod_rw_expr_cont(al_reverse(ndone), lex, env, rem);
      } else {
        return xa_mod_rw_expr_list(
          al_head(todo),
          al_nth(int64_t{3}, fr),
          env,
          al_cons(al_list(int64_t{5}, ndone, al_tail(todo), al_nth(int64_t{3}, fr)), rem)
        );
      }
    } else if (al_equal(kind, int64_t{6})) {
      return xa_mod_rw_expr_matchcls(
        al_nth(int64_t{2}, fr),
        nullptr,
        al_nth(int64_t{3}, fr),
        env,
        al_cons(al_list(int64_t{1}, al_list(al_nth(int64_t{1}, fr), val)), rem)
      );
    } else if (al_equal(kind, int64_t{7})) {
      const auto ncl = al_cons(al_nth(int64_t{3}, fr), val);
      const auto ndone = al_cons(ncl, al_nth(int64_t{1}, fr));
      const auto todo = al_nth(int64_t{2}, fr);
      if (al_is_null(todo)) {
        return xa_mod_rw_expr_cont(al_reverse(ndone), lex, env, rem);
      } else {
        const auto nxt = al_head(todo);
        return xa_mod_rw_expr_list(
          al_tail(nxt),
          al_nth(int64_t{4}, fr),
          env,
          al_cons(al_list(int64_t{7}, ndone, al_tail(todo), al_head(nxt), al_nth(int64_t{4}, fr)), rem)
        );
      }
    } else if (al_equal(kind, int64_t{8})) {
      const auto ncl = al_cons(al_nth(int64_t{3}, fr), val);
      const auto ndone = al_cons(ncl, al_nth(int64_t{1}, fr));
      const auto todo = al_nth(int64_t{2}, fr);
      if (al_is_null(todo)) {
        return xa_mod_rw_expr_cont(al_reverse(ndone), lex, env, rem);
      } else {
        const auto nxt = al_head(todo);
        if (al_truthy(al_nth(int64_t{4}, fr)) &&
          al_is_pair(al_head(nxt)) &&
          al_is_sym(al_head(al_head(nxt))) &&
          al_equal(al_string_downcase(al_str(al_head(al_head(nxt)))), ":after")) {
          return xa_mod_rw_expr_eval(
            al_nth(int64_t{1}, al_head(nxt)),
            al_nth(int64_t{5}, fr),
            env,
            al_cons(al_list(int64_t{9}, ndone, al_tail(todo), al_tail(nxt), true, al_nth(int64_t{5}, fr)), rem)
          );
        } else {
          const auto pr = xa_mod_pat_eval(al_head(nxt), nullptr, env, al_nth(int64_t{5}, fr), nullptr);
          return xa_mod_rw_expr_list(
            al_tail(nxt),
            al_tail(pr),
            env,
            al_cons(al_list(
              int64_t{8},
              ndone,
              al_tail(todo),
              al_head(pr),
              al_nth(int64_t{4}, fr),
              al_nth(int64_t{5}, fr)
            ), rem)
          );
        }
      }
    } else {
      const auto abody = xa_mod_rw_exprs(al_nth(int64_t{3}, fr), al_nth(int64_t{5}, fr), env);
      const auto ncl = al_cons(al_list(al_sym(":after"), val), abody);
      const auto ndone = al_cons(ncl, al_nth(int64_t{1}, fr));
      const auto todo = al_nth(int64_t{2}, fr);
      if (al_is_null(todo)) {
        return xa_mod_rw_expr_cont(al_reverse(ndone), lex, env, rem);
      } else {
        const auto nxt = al_head(todo);
        const auto pr = xa_mod_pat_eval(al_head(nxt), nullptr, env, al_nth(int64_t{5}, fr), nullptr);
        return xa_mod_rw_expr_list(
          al_tail(nxt),
          al_tail(pr),
          env,
          al_cons(al_list(int64_t{8}, ndone, al_tail(todo), al_head(pr), true, al_nth(int64_t{5}, fr)), rem)
        );
      }
    }
  }
}

/// Entry point qualifying all module-scoped references in an expression under a given lexical scope.
[[nodiscard]] AlVal xa_mod_rw_expr(auto expr, auto lex, auto env) {
  return xa_mod_rw_expr_eval(expr, lex, env, nullptr);
}

/// Qualifies a list of expressions under a shared lexical scope during module expansion.
[[nodiscard]] AlVal xa_mod_rw_exprs(auto xs, auto lex, auto env) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    return xa_mod_rw_exprs_loop(xs, lex, env, nullptr);
  }
}

/// Tail-recursive driver applying `xa-mod-rw-expr` across a list of expressions.
[[nodiscard]] AlVal xa_mod_rw_exprs_loop(auto xs, auto lex, auto env, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xa_mod_rw_exprs_loop(
      al_tail(xs),
      lex,
      env,
      al_cons(xa_mod_rw_expr(al_head(xs), lex, env), acc)
    );
  }
}

/// Adds all parameter names of a `defun`/`lambda` to the lexical scope AVL set before rewriting predicates and bodies
/// (stopping at a bare-symbol or dotted parameter tail, which the post-expansion shape check rejects).
[[nodiscard]] AlVal xa_mod_param_lex_loop(auto ps, auto lex) {
  if (!al_is_pair(ps)) {
    return lex;
  } else {
    const auto p = al_head(ps);
    const auto nm = al_string_downcase(al_if(al_is_pair(p), [&]() { return al_str(al_head(p)); }, [&]() { return al_str(p); }));
    return xa_mod_param_lex_loop(al_tail(ps), xa_avl_put(nm, true, lex));
  }
}

/// Qualifies parameter type annotations and optional refinement predicates while building the rewritten parameter list;
/// a bare-symbol or dotted parameter tail is kept verbatim so the post-expansion shape check still reports it.
[[nodiscard]] AlVal xa_mod_rw_params_loop(auto ps, auto lex, auto env, auto acc) {
  if (al_is_null(ps)) {
    return al_list(al_reverse(acc), lex);
  } else if (!al_is_pair(ps)) {
    return al_list(xa_rev_prepend(acc, ps), lex);
  } else {
    return xa_mod_rw_params_loop(
      al_tail(ps),
      lex,
      env,
      al_cons(xa_mod_rw_param_spec(al_head(ps), lex, env), acc)
    );
  }
}

/// Qualifies one `(x T [pred])` parameter's type and refinement predicate, keeping any other shape verbatim (`(x)`,
/// `(x . T)`, extra elements, a dotted tail) so the post-expansion checks reject it exactly as in a module-free program.
[[nodiscard]] AlVal xa_mod_rw_param_spec(auto p, auto lex, auto env) {
  if (al_is_pair(p) && al_is_pair(al_tail(p))) {
    const auto nt = xa_mod_rw_type_lex(al_nth(int64_t{1}, p), xa_nth_safe(int64_t{11}, env), env, lex);
    const auto tl = al_tail(al_tail(p));
    if (al_is_pair(tl)) {
      return al_cons(al_head(p), al_cons(nt, al_cons(xa_mod_rw_expr(al_head(tl), lex, env), al_tail(tl))));
    } else {
      return al_cons(al_head(p), al_cons(nt, tl));
    }
  } else {
    return p;
  }
}

/// Qualifies a parameter list and returns `(rewritten-params extended-lex-scope)` with parameters in scope
/// for predicates.
[[nodiscard]] AlVal xa_mod_rw_params(auto ps, auto lex, auto env) {
  const auto nlex = xa_mod_param_lex_loop(ps, lex);
  return xa_mod_rw_params_loop(ps, nlex, env, nullptr);
}

/// Qualifies leading `requires`/`ensures`/`decreases` clauses (adding `result` to scope for `ensures`) and
/// the function body.
[[nodiscard]] AlVal xa_mod_rw_contracts_body(auto xs, auto lex, auto env, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(xs);
    if ((!al_is_null(al_tail(xs))) && al_is_pair(f) && al_is_sym(al_head(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "ensures")) {
        const auto elex = xa_avl_put("result", true, lex);
        return xa_mod_rw_contracts_body(
          al_tail(xs),
          lex,
          env,
          al_cons(al_cons(al_head(f), xa_mod_rw_exprs(al_tail(f), elex, env)), acc)
        );
      } else if (al_equal(hn, "requires") || al_equal(hn, "decreases")) {
        return xa_mod_rw_contracts_body(
          al_tail(xs),
          lex,
          env,
          al_cons(al_cons(al_head(f), xa_mod_rw_exprs(al_tail(f), lex, env)), acc)
        );
      } else {
        return xa_mod_rw_exprs_rev(xs, lex, env, acc);
      }
    } else {
      return xa_mod_rw_exprs_rev(xs, lex, env, acc);
    }
  }
}

/// Tail-recursively qualifies remaining body forms onto an existing reversed accumulator.
[[nodiscard]] AlVal xa_mod_rw_exprs_rev(auto xs, auto lex, auto env, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xa_mod_rw_exprs_rev(
      al_tail(xs),
      lex,
      env,
      al_cons(xa_mod_rw_expr(al_head(xs), lex, env), acc)
    );
  }
}

