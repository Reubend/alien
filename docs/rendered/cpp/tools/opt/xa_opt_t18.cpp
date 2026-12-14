// [Alien pure view (cpp) | 37 fns, 0 structs | 0 effectful]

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
inline int64_t al_fx_wrap(uint64_t u) { return static_cast<int64_t>(u << 3) >> 3; }
template <typename A, typename B> inline auto al_fx_add(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) + static_cast<uint64_t>(static_cast<int64_t>(b)));
  } else { return AlVal(a) + AlVal(b); }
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
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}

[[nodiscard]] AlVal xao_t18_collect_rec_dflts(auto args, auto acc);
[[nodiscard]] AlVal xao_t18_collect_pats_dflts(auto ps, auto acc);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xao_t18_opt_rec_fields(auto xs, auto laws, int64_t max_iters, int64_t node_cap, auto impure_fns, auto shadow, auto int_vars, bool has_setq, auto epset, int64_t depth, auto acc, auto certs, bool all_ok, bool any_chg);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xao_t18_opt_pat_list(auto xs, auto laws, int64_t max_iters, int64_t node_cap, auto impure_fns, auto shadow, auto int_vars, bool has_setq, auto epset, int64_t depth, auto acc, auto certs, bool all_ok, bool any_chg);
[[nodiscard]] bool xao_t18_vstep_rec_field(auto f1, auto f2, auto rule_name, auto dir, auto law_map, auto impure_fns, auto shadow, auto int_vars, auto tctx);

/// True when `pat` is a `(record ...)` pattern form.
[[nodiscard]] bool xao_t18_rec_pat_p(auto pat) {
  return (al_is_pair(pat) &&
    al_truthy(xao_proper_list_p(pat)) &&
    al_truthy(xao_non_nil_sym_p(al_head(pat))) &&
    al_equal(al_string_downcase(al_str(al_head(pat))), "record"));
}

/// True when `pat` is a `(: ...)` type pattern form.
[[nodiscard]] bool xao_t18_ty_pat_p(auto pat) {
  return (al_is_pair(pat) &&
    al_truthy(xao_proper_list_p(pat)) &&
    al_truthy(xao_non_nil_sym_p(al_head(pat))) &&
    al_equal(al_string_downcase(al_str(al_head(pat))), ":"));
}

/// True when `x` is the keyword symbol `:opt` (case-insensitive).
[[nodiscard]] bool xao_t18_opt_kw_p(auto x) {
  return (al_truthy(xao_non_nil_sym_p(x)) && al_equal(al_string_downcase(al_str(x)), ":opt"));
}

/// True when `x` is a keyword symbol (`:foo`, length >= 2).
[[nodiscard]] bool xao_t18_kw_sym_p(auto x) {
  return (al_truthy(xao_non_nil_sym_p(x)) &&
    al_truthy([&]() -> AlVal {
      const auto s = al_str(x);
      return ((al_len(s) > int64_t{1}) && (al_at_c<0>(s) == int64_t{58}));
    }()));
}

/// Extracts the bound variable symbol from a pun key `:host` -> `host`, or nil for `:_`/`:t`/`:nil`.
[[nodiscard]] AlVal xao_t18_pun_sym(auto k) {
  if (!xao_t18_kw_sym_p(k)) {
    return nullptr;
  } else {
    const auto ks = al_str(k);
    const auto bstr = al_sub(ks, int64_t{1}, al_len(ks));
    const auto blow = al_string_downcase(bstr);
    if (al_equal(blow, "_") || al_equal(blow, "t") || al_equal(blow, "nil")) {
      return nullptr;
    } else {
      return al_sym(bstr);
    }
  }
}

/// True when `x` is a valid non-nil, non-t, non-keyword variable symbol for binding forms.
[[nodiscard]] bool xao_t18_valid_var_sym_p(auto x) {
  if ((!al_truthy(xao_non_nil_sym_p(x))) || al_eq(x, true)) {
    return false;
  } else {
    const auto s = al_string_downcase(al_str(x));
    return ((!(al_equal(s, "nil"))) && (!(al_equal(s, "t"))) && (!xao_t18_kw_sym_p(x)));
  }
}

/// Collects bound variables from `(record fpat ... [&open])` args: puns, sub-pattern binders, and default binders
/// (never keys, `:opt`, `&open`, or default expressions).
[[nodiscard]] AlVal xao_t18_collect_rec_pat_vars(auto args, auto acc) {
  if (!al_is_pair(args)) {
    return acc;
  } else {
    const auto el = al_head(args);
    return xao_t18_collect_rec_pat_vars(
      al_tail(args),
      [&]() -> AlVal {
        if (al_is_pair(el) && al_truthy(xao_proper_list_p(el))) {
          const auto n = xao_proper_list_len(el);
          if (n == int64_t{1}) {
            const auto bs = xao_t18_pun_sym(al_head(el));
            if (al_is_null(bs)) {
              return acc;
            } else {
              return al_cons(bs, acc);
            }
          } else if ((n == int64_t{2}) && (!xao_t18_opt_kw_p(al_head(al_tail(el))))) {
            return xao_collect_match_subpat_vars(al_head(al_tail(el)), acc);
          } else if ((n == int64_t{3}) && xao_t18_opt_kw_p(al_head(al_tail(el)))) {
            return xao_collect_match_subpat_vars(al_nth(int64_t{2}, el), acc);
          } else if ((n == int64_t{4}) &&
            xao_t18_opt_kw_p(al_head(al_tail(el))) &&
            al_truthy(xao_non_nil_sym_p(al_nth(int64_t{2}, el)))) {
            const auto bx = al_nth(int64_t{2}, el);
            const auto blow = al_string_downcase(al_str(bx));
            if (al_equal(blow, "_") || al_equal(blow, "t") || al_equal(blow, "nil")) {
              return acc;
            } else {
              return al_cons(bx, acc);
            }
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

/// Collects every record default expression nested inside `pat`, skipping quoted data, types in `(: p T)`, and keys.
[[nodiscard]] AlVal xao_t18_collect_pat_dflts(auto pat, auto acc) {
  if (!(al_is_pair(pat) &&
    al_truthy(xao_proper_list_p(pat)) &&
    al_truthy(xao_non_nil_sym_p(al_head(pat))))) {
    return acc;
  } else if (al_eq(al_head(pat), al_sym("quote")) || al_eq(al_head(pat), al_sym("__xa_vec_lit"))) {
    return acc;
  } else if (xao_t18_ty_pat_p(pat)) {
    if (al_is_pair(al_tail(pat)) && al_is_pair(al_tail(al_tail(pat)))) {
      return xao_t18_collect_pat_dflts(al_head(al_tail(pat)), acc);
    } else {
      return acc;
    }
  } else if (xao_t18_rec_pat_p(pat)) {
    return xao_t18_collect_rec_dflts(al_tail(pat), acc);
  } else {
    return xao_t18_collect_pats_dflts(al_tail(pat), acc);
  }
}

/// Helper collecting default expressions from record field patterns.
// local
[[nodiscard]] AlVal xao_t18_collect_rec_dflts(auto args, auto acc) {
  if (!al_is_pair(args)) {
    return acc;
  } else {
    const auto el = al_head(args);
    return xao_t18_collect_rec_dflts(
      al_tail(args),
      [&]() -> AlVal {
        if (al_is_pair(el) && al_truthy(xao_proper_list_p(el))) {
          const auto n = xao_proper_list_len(el);
          if ((n == int64_t{2}) && (!xao_t18_opt_kw_p(al_head(al_tail(el))))) {
            return xao_t18_collect_pat_dflts(al_head(al_tail(el)), acc);
          } else if ((n == int64_t{3}) && xao_t18_opt_kw_p(al_head(al_tail(el)))) {
            return xao_t18_collect_pat_dflts(al_nth(int64_t{2}, el), acc);
          } else if ((n == int64_t{4}) && xao_t18_opt_kw_p(al_head(al_tail(el)))) {
            return al_cons(al_nth(int64_t{3}, el), acc);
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

/// Helper collecting default expressions across a list of sub-patterns.
// local
[[nodiscard]] AlVal xao_t18_collect_pats_dflts(auto ps, auto acc) {
  if (!al_is_pair(ps)) {
    return acc;
  } else {
    return xao_t18_collect_pats_dflts(al_tail(ps), xao_t18_collect_pat_dflts(al_head(ps), acc));
  }
}

/// Verifies every binding in a multi-binding `if-some`/`when-some` list has a valid variable symbol.
// local
[[nodiscard]] bool xao_t18_some_bnds_vars_ok_p(auto bnds) {
  if (al_is_null(bnds)) {
    return true;
  } else {
    const auto b = al_head(bnds);
    const auto v = xao_bind_var_sym(b);
    if (xao_t18_valid_var_sym_p(v)) {
      return xao_t18_some_bnds_vars_ok_p(al_tail(bnds));
    } else {
      return false;
    }
  }
}

/// Parses `(if-some bnds then [else])` or `(when-some bnds body ...)` into
/// `#(is-single norm-bnds body-list has-else else-expr)`, or nil if malformed.
[[nodiscard]] AlVal xao_t18_parse_some(auto expr, auto tctx) {
  if (!(al_is_pair(expr) &&
    al_truthy(xao_proper_list_p(expr)) &&
    al_truthy(xao_non_nil_sym_p(al_head(expr))))) {
    return nullptr;
  } else {
    const auto hd = al_head(expr);
    const auto is_if = al_eq(hd, al_sym("if-some"));
    const auto is_wh = al_eq(hd, al_sym("when-some"));
    const auto args = al_tail(expr);
    const auto n = xao_proper_list_len(args);
    if (!(al_truthy(is_if) || al_truthy(is_wh))) {
      return nullptr;
    } else if (al_truthy(is_if) && ((n < int64_t{2}) || (n > int64_t{3}))) {
      return nullptr;
    } else if (al_truthy(is_wh) && (n < int64_t{2})) {
      return nullptr;
    } else {
      const auto bnds = al_head(args);
      if (!(al_is_pair(bnds) && al_truthy(xao_proper_list_p(bnds)))) {
        return nullptr;
      } else {
        const auto nb = [&]() -> AlVal {
          if (al_is_sym(al_head(bnds))) {
            if ((xao_proper_list_len(bnds) == int64_t{2}) && xao_t18_valid_var_sym_p(al_head(bnds))) {
              return al_cons(true, al_list(al_list(al_head(bnds), al_head(al_tail(bnds)))));
            } else {
              return nullptr;
            }
          } else if (al_is_pair(al_head(bnds))) {
            if (al_truthy(xao_valid_let_binds_with_p(bnds, nullptr, tctx)) &&
              xao_t18_some_bnds_vars_ok_p(bnds)) {
              return al_cons(nullptr, bnds);
            } else {
              return nullptr;
            }
          } else {
            return nullptr;
          }
        }();
        if (al_is_null(nb)) {
          return nullptr;
        } else if (al_truthy(is_if)) {
          return std::vector<AlVal>{
            al_head(nb),
            al_tail(nb),
            al_list(al_head(al_tail(args))),
            (n == int64_t{3}),
            al_if((n == int64_t{3}), [&]() { return al_nth(int64_t{2}, args); }, [&]() { return nullptr; }),
          };
        } else {
          return std::vector<AlVal>{al_head(nb), al_tail(nb), al_tail(args), nullptr, nullptr};
        }
      }
    }
  }
}

/// Parses `(if-match pat e then [else])` or `(when-match pat e body ...)` into
/// `#(pat e body-list has-else else-expr)`, or nil if malformed.
[[nodiscard]] AlVal xao_t18_parse_ifmatch(auto expr) {
  if (!(al_is_pair(expr) &&
    al_truthy(xao_proper_list_p(expr)) &&
    al_truthy(xao_non_nil_sym_p(al_head(expr))))) {
    return nullptr;
  } else {
    const auto hd = al_head(expr);
    const auto is_if = al_eq(hd, al_sym("if-match"));
    const auto is_wh = al_eq(hd, al_sym("when-match"));
    const auto args = al_tail(expr);
    const auto n = xao_proper_list_len(args);
    if (!(al_truthy(is_if) || al_truthy(is_wh))) {
      return nullptr;
    } else if (al_truthy(is_if) && ((n < int64_t{3}) || (n > int64_t{4}))) {
      return nullptr;
    } else if (al_truthy(is_wh) && (n < int64_t{3})) {
      return nullptr;
    } else if (al_truthy(is_if)) {
      return std::vector<AlVal>{
        al_head(args),
        al_head(al_tail(args)),
        al_list(al_nth(int64_t{2}, args)),
        (n == int64_t{4}),
        al_if((n == int64_t{4}), [&]() { return al_nth(int64_t{3}, args); }, [&]() { return nullptr; }),
      };
    } else {
      return std::vector<AlVal>{
        al_head(args),
        al_head(al_tail(args)),
        al_tail(al_tail(args)),
        nullptr,
        nullptr,
      };
    }
  }
}

/// Pushes record default expressions from `pat` onto `xao-improper-loop`'s worklist at depth 0.
[[nodiscard]] AlVal xao_t18_improper_push_pat(auto pat, auto stk) {
  return xao_improper_push(xao_t18_collect_pat_dflts(pat, nullptr), int64_t{0}, stk);
}

/// Validates `->>` steps inside record pattern default expressions of `pat`.
[[nodiscard]] AlVal xao_t18_check_thread_pat(auto pat, AlVal macros) {
  return xao_check_thread_list(xao_t18_collect_pat_dflts(pat, nullptr), macros);
}

/// Validates `->>` steps across `if-some`/`when-some` initializers and branch bodies.
[[nodiscard]] AlVal xao_t18_check_thread_some(auto args, AlVal macros) {
  if (!(al_is_pair(args) && al_is_pair(al_tail(args)))) {
    return nullptr;
  } else {
    const auto bnds = al_head(args);
    const auto err = [&]() -> AlVal {
      if (!(al_is_pair(bnds) && al_truthy(xao_proper_list_p(bnds)))) {
        return nullptr;
      } else if (al_is_sym(al_head(bnds))) {
        if (al_is_pair(al_tail(bnds))) {
          return xao_check_thread_expr(al_head(al_tail(bnds)), macros);
        } else {
          return nullptr;
        }
      } else {
        return xao_check_thread_bnds(bnds, macros);
      }
    }();
    if (al_is_null(err)) {
      return xao_check_thread_list(al_tail(args), macros);
    } else {
      return err;
    }
  }
}

/// Validates `->>` steps across `if-match`/`when-match` scrutinee, pattern defaults, and branch bodies.
[[nodiscard]] AlVal xao_t18_check_thread_ifmatch(auto args, AlVal macros) {
  if (!(al_is_pair(args) && al_is_pair(al_tail(args)))) {
    return nullptr;
  } else {
    const auto e0 = xao_t18_check_thread_pat(al_head(args), macros);
    if (!al_is_null(e0)) {
      return e0;
    } else {
      const auto e1 = xao_check_thread_expr(al_head(al_tail(args)), macros);
      if (al_is_null(e1)) {
        return xao_check_thread_list(al_tail(al_tail(args)), macros);
      } else {
        return e1;
      }
    }
  }
}

/// Pushes record defaults inside `pat` paired with enclosing `sh` onto the purity worklist.
[[nodiscard]] AlVal xao_t18_push_pat_dflts_sh(auto pat, auto sh, auto stk) {
  return xao_push_exprs_sh(xao_t18_collect_pat_dflts(pat, nullptr), sh, stk);
}

/// Purity worklist expansion for `if-some`/`when-some` (sequential binders over then/body; enclosing `sh` for else).
[[nodiscard]] AlVal xao_t18_push_some_sh(auto expr, auto sh, auto rem, auto tctx) {
  const auto sp = xao_t18_parse_some(expr, tctx);
  if (al_is_null(sp)) {
    return nullptr;
  } else {
    [[maybe_unused]] const auto _x_th_1 = al_if(al_truthy(al_at_c<3>(sp)), [&]() { return al_cons(al_cons(al_at_c<4>(sp), sh), rem); }, [&]() { return rem; });
    [[maybe_unused]] const auto _x_th_2 = xao_push_letstar_sh(al_at_c<1>(sp), sh, al_at_c<2>(sp), _x_th_1);
    return al_cons(true, _x_th_2);
  }
}

/// Purity worklist expansion for `if-match`/`when-match` (pat binders over then/body; enclosing `sh` for e, defaults, else).
[[nodiscard]] AlVal xao_t18_push_ifmatch_sh(auto expr, auto sh, auto rem) {
  const auto sp = xao_t18_parse_ifmatch(expr);
  if (al_is_null(sp)) {
    return nullptr;
  } else {
    const auto pat = al_at_c<0>(sp);
    const auto pvars = xao_collect_match_pat_vars(pat, nullptr);
    const auto csh = xao_shadow_add_syms(pvars, sh);
    [[maybe_unused]] const auto _x_th_1 = al_if(al_truthy(al_at_c<3>(sp)), [&]() { return al_cons(al_cons(al_at_c<4>(sp), sh), rem); }, [&]() { return rem; });
    [[maybe_unused]] const auto _x_th_2 = xao_push_exprs_sh(al_at_c<2>(sp), csh, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xao_t18_push_pat_dflts_sh(pat, sh, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_cons(al_at_c<1>(sp), sh), _x_th_3);
    return al_cons(true, _x_th_4);
  }
}

/// Walks a `(record ...)` pattern in `xao-pat-walk`: puns and default binders taint as `'num`; sub-patterns walk with
/// unknown field type (fail-closed); keys and default expressions are never binders.
[[nodiscard]] AlVal xao_t18_pat_walk_rec(auto args, auto ctors, auto aliases, auto acc) {
  if (!al_is_pair(args)) {
    return acc;
  } else {
    const auto el = al_head(args);
    return xao_t18_pat_walk_rec(
      al_tail(args),
      ctors,
      aliases,
      [&]() -> AlVal {
        if (al_is_pair(el) && al_truthy(xao_proper_list_p(el))) {
          const auto n = xao_proper_list_len(el);
          if (n == int64_t{1}) {
            const auto bs = xao_t18_pun_sym(al_head(el));
            if (al_is_null(bs)) {
              return acc;
            } else {
              return xao_pat_acc_put(acc, bs, al_sym("num"));
            }
          } else if ((n == int64_t{2}) && (!xao_t18_opt_kw_p(al_head(al_tail(el))))) {
            return xao_pat_walk(
              al_head(al_tail(el)),
              nullptr,
              nullptr,
              nullptr,
              nullptr,
              ctors,
              aliases,
              acc
            );
          } else if ((n == int64_t{3}) && xao_t18_opt_kw_p(al_head(al_tail(el)))) {
            return xao_pat_walk(
              al_nth(int64_t{2}, el),
              nullptr,
              nullptr,
              nullptr,
              nullptr,
              ctors,
              aliases,
              acc
            );
          } else if ((n == int64_t{4}) &&
            xao_t18_opt_kw_p(al_head(al_tail(el))) &&
            al_truthy(xao_non_nil_sym_p(al_nth(int64_t{2}, el)))) {
            const auto bx = al_nth(int64_t{2}, el);
            const auto blow = al_string_downcase(al_str(bx));
            if (al_equal(blow, "_") || al_equal(blow, "t") || al_equal(blow, "nil")) {
              return acc;
            } else {
              return xao_pat_acc_put(acc, bx, al_sym("num"));
            }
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

/// Walks a `(: p T)` pattern in `xao-pat-walk`: only `p` is walked (under type `T`); `T` is never a binder.
[[nodiscard]] AlVal xao_t18_pat_walk_ty(auto args, auto ctors, auto aliases, auto acc) {
  if (al_is_pair(args) && al_is_pair(al_tail(args)) && al_is_null(al_tail(al_tail(args)))) {
    return xao_pat_walk(
      al_head(args),
      al_head(al_tail(args)),
      aliases,
      nullptr,
      nullptr,
      ctors,
      aliases,
      acc
    );
  } else {
    return acc;
  }
}

/// Pushes record defaults inside `pat` paired with enclosing `iv0` onto the taint worklist.
[[nodiscard]] AlVal xao_t18_taint_push_pat_dflts(auto pat, auto iv0, auto stk) {
  return xao_taint_push_list(xao_t18_collect_pat_dflts(pat, nullptr), iv0, stk);
}

/// Pushes `if-some`/`when-some` initializers, then/body, and optional else onto the taint worklist.
[[nodiscard]] AlVal xao_t18_taint_push_some(auto e, auto shadow, auto iv, auto tctx, auto rem) {
  const auto sp = xao_t18_parse_some(e, tctx);
  if (al_is_null(sp)) {
    return al_cons(al_cons(al_head(e), iv), al_cons(al_cons(al_tail(e), iv), rem));
  } else {
    const auto bnds = al_at_c<1>(sp);
    const auto body = al_at_c<2>(sp);
    const auto all_es = al_if(al_truthy(al_at_c<3>(sp)), [&]() { return al_cons(al_at_c<4>(sp), body); }, [&]() { return body; });
    const auto muts = xao_collect_setq_vars_list(all_es, xao_binds_rhs_setq_syms(bnds, nullptr));
    const auto iv0 = xao_intvars_del_mut_syms(muts, iv);
    const auto stk0 = al_if(al_truthy(al_at_c<3>(sp)), [&]() { return al_cons(al_cons(al_at_c<4>(sp), iv0), rem); }, [&]() { return rem; });
    return xao_taint_push_letstar(bnds, body, shadow, iv0, muts, tctx, stk0);
  }
}

/// Pushes `if-match`/`when-match` scrutinee, defaults, then/body, and optional else onto the taint worklist.
[[nodiscard]] AlVal xao_t18_taint_push_ifmatch(auto e, auto shadow, auto iv, auto tctx, auto rem) {
  const auto sp = xao_t18_parse_ifmatch(e);
  if (al_is_null(sp)) {
    return al_cons(al_cons(al_head(e), iv), al_cons(al_cons(al_tail(e), iv), rem));
  } else {
    const auto pat = al_at_c<0>(sp);
    const auto scrut = al_at_c<1>(sp);
    const auto scrut_k = xao_scrutinee_pvar_kind_ctx(
      scrut,
      xao_expr_may_be_non_int_ctx_p(scrut, shadow, iv, tctx),
      shadow,
      iv,
      tctx
    );
    const auto iv0 = xao_intvars_del_mut_syms(xao_collect_setq_vars(scrut, nullptr), iv);
    const auto civ = xao_match_clause_iv(pat, scrut, scrut_k, shadow, iv0, tctx);
    [[maybe_unused]] const auto _x_th_1 = al_if(al_truthy(al_at_c<3>(sp)), [&]() { return al_cons(al_cons(al_at_c<4>(sp), iv0), rem); }, [&]() { return rem; });
    [[maybe_unused]] const auto _x_th_2 = xao_taint_push_list(al_at_c<2>(sp), civ, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xao_t18_taint_push_pat_dflts(pat, iv0, _x_th_2);
    return al_cons(al_cons(scrut, iv), _x_th_3);
  }
}

/// Non-int branch push for `if-some`/`when-some` (`when-some` and 2-arg `if-some` may return nil, hence non-int).
[[nodiscard]] AlVal xao_t18_ni_push_some(auto e, auto sh, auto iv, auto tctx, auto rem) {
  const auto sp = xao_t18_parse_some(e, tctx);
  if (al_is_null(sp) || (!al_truthy(al_at_c<3>(sp)))) {
    return al_cons(nullptr, nullptr);
  } else {
    const auto bnds = al_at_c<1>(sp);
    const auto then_e = al_head(al_at_c<2>(sp));
    const auto else_e = al_at_c<4>(sp);
    const auto muts = xao_collect_setq_vars_list(
      al_list(then_e, else_e),
      xao_binds_rhs_setq_syms(bnds, nullptr)
    );
    const auto iv0 = xao_intvars_del_mut_syms(muts, iv);
    const auto [bsh, biv] = xao_letstar_final_envs_ctx(bnds, sh, iv0, muts, tctx);
    return al_cons(true, al_cons(std::vector<AlVal>{then_e, bsh, biv}, al_cons(std::vector<AlVal>{else_e, sh, iv0}, rem)));
  }
}

/// Non-int branch push for `if-match`/`when-match` (`when-match` and 3-arg `if-match` may return nil, hence non-int).
[[nodiscard]] AlVal xao_t18_ni_push_ifmatch(auto e, auto sh, auto iv, auto tctx, auto rem) {
  const auto sp = xao_t18_parse_ifmatch(e);
  if (al_is_null(sp) || (!al_truthy(al_at_c<3>(sp)))) {
    return al_cons(nullptr, nullptr);
  } else {
    const auto pat = al_at_c<0>(sp);
    const auto scrut = al_at_c<1>(sp);
    const auto then_e = al_head(al_at_c<2>(sp));
    const auto else_e = al_at_c<4>(sp);
    const auto scrut_k = xao_scrutinee_pvar_kind_ctx(
      scrut,
      xao_expr_may_be_non_int_ctx_p(scrut, sh, iv, tctx),
      sh,
      iv,
      tctx
    );
    const auto iv0 = xao_intvars_del_mut_syms(xao_collect_setq_vars(scrut, nullptr), iv);
    const auto pvars = xao_collect_match_pat_vars(pat, nullptr);
    const auto csh = xao_shadow_add_syms(pvars, sh);
    const auto civ = xao_match_clause_iv(pat, scrut, scrut_k, sh, iv0, tctx);
    return al_cons(true, al_cons(std::vector<AlVal>{then_e, csh, civ}, al_cons(std::vector<AlVal>{else_e, sh, iv0}, rem)));
  }
}

/// Depth-bounded pattern default optimizer (capped at depth 256 so hostile deep patterns stay untouched without stack overflow).
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xao_t18_opt_pat_d(auto pat, auto laws, int64_t max_iters, int64_t node_cap, auto impure_fns, auto shadow, auto int_vars, bool has_setq, auto epset, int64_t depth) {
  if (depth >= int64_t{256}) {
    return std::make_tuple(pat, true, nullptr, nullptr);
  } else if (!(al_is_pair(pat) &&
    al_truthy(xao_proper_list_p(pat)) &&
    al_truthy(xao_non_nil_sym_p(al_head(pat))))) {
    return std::make_tuple(pat, true, nullptr, nullptr);
  } else if (al_eq(al_head(pat), al_sym("quote")) || al_eq(al_head(pat), al_sym("__xa_vec_lit"))) {
    return std::make_tuple(pat, true, nullptr, nullptr);
  } else if (xao_t18_ty_pat_p(pat)) {
    if (al_is_pair(al_tail(pat)) && al_is_pair(al_tail(al_tail(pat)))) {
      const auto [op, ok, chg, certs] = xao_t18_opt_pat_d(
        al_head(al_tail(pat)),
        laws,
        max_iters,
        node_cap,
        impure_fns,
        shadow,
        int_vars,
        has_setq,
        epset,
        al_fx_add(depth, int64_t{1})
      );
      return std::make_tuple(al_if(al_truthy(chg), [&]() { return al_cons(al_head(pat), al_cons(op, al_tail(al_tail(pat)))); }, [&]() { return pat; }), ok, chg, certs);
    } else {
      return std::make_tuple(pat, true, nullptr, nullptr);
    }
  } else if (xao_t18_rec_pat_p(pat)) {
    const auto [oflds, ok, chg, certs] = xao_t18_opt_rec_fields(
      al_tail(pat),
      laws,
      max_iters,
      node_cap,
      impure_fns,
      shadow,
      int_vars,
      has_setq,
      epset,
      al_fx_add(depth, int64_t{1}),
      nullptr,
      nullptr,
      true,
      false
    );
    return std::make_tuple(al_if(al_truthy(chg), [&]() { return al_cons(al_head(pat), oflds); }, [&]() { return pat; }), ok, chg, certs);
  } else {
    const auto [osubs, ok, chg, certs] = xao_t18_opt_pat_list(
      al_tail(pat),
      laws,
      max_iters,
      node_cap,
      impure_fns,
      shadow,
      int_vars,
      has_setq,
      epset,
      al_fx_add(depth, int64_t{1}),
      nullptr,
      nullptr,
      true,
      false
    );
    return std::make_tuple(al_if(al_truthy(chg), [&]() { return al_cons(al_head(pat), osubs); }, [&]() { return pat; }), ok, chg, certs);
  }
}

/// Optimizes ONLY default expressions `dflt` inside `(:k :opt x dflt)` anywhere in `pat`, using the enclosing
/// `shadow` and `int-vars`; never rewrites inside `T` of `(: p T)`, record keys, or binders.
[[nodiscard]] AlVal xao_t18_opt_pat(auto pat, auto laws, int64_t max_iters, int64_t node_cap, auto impure_fns, auto shadow, auto int_vars, bool has_setq, auto epset) {
  return xao_t18_opt_pat_d(
    pat,
    laws,
    max_iters,
    node_cap,
    impure_fns,
    shadow,
    int_vars,
    has_setq,
    epset,
    int64_t{0}
  );
}

/// Helper optimizing default expressions and nested sub-patterns across `(record ...)` field patterns.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xao_t18_opt_rec_fields(auto xs, auto laws, int64_t max_iters, int64_t node_cap, auto impure_fns, auto shadow, auto int_vars, bool has_setq, auto epset, int64_t depth, auto acc, auto certs, bool all_ok, bool any_chg) {
  if (al_is_null(xs)) {
    return std::make_tuple(al_reverse(acc), all_ok, any_chg, certs);
  } else {
    const auto el = al_head(xs);
    const auto [nel, ok, chg, lcerts] = [&]() -> std::tuple<AlVal, AlVal, AlVal, AlVal> {
      if (al_is_pair(el) && al_truthy(xao_proper_list_p(el))) {
        const auto n = xao_proper_list_len(el);
        if ((n == int64_t{2}) && (!xao_t18_opt_kw_p(al_head(al_tail(el))))) {
          const auto [op, ok1, chg1, cs1] = xao_t18_opt_pat_d(
            al_head(al_tail(el)),
            laws,
            max_iters,
            node_cap,
            impure_fns,
            shadow,
            int_vars,
            has_setq,
            epset,
            depth
          );
          return std::make_tuple(al_if(al_truthy(chg1), [&]() { return al_list(al_head(el), op); }, [&]() { return el; }), ok1, chg1, cs1);
        } else if ((n == int64_t{3}) && xao_t18_opt_kw_p(al_head(al_tail(el)))) {
          const auto [op, ok1, chg1, cs1] = xao_t18_opt_pat_d(
            al_nth(int64_t{2}, el),
            laws,
            max_iters,
            node_cap,
            impure_fns,
            shadow,
            int_vars,
            has_setq,
            epset,
            depth
          );
          return std::make_tuple(al_if(al_truthy(chg1), [&]() { return al_list(al_head(el), al_head(al_tail(el)), op); }, [&]() { return el; }), ok1, chg1, cs1);
        } else if ((n == int64_t{4}) && xao_t18_opt_kw_p(al_head(al_tail(el)))) {
          const auto [od, _ds, ok1, chg1, pc1] = xao_optimize_expr_rec_d(
            al_nth(int64_t{3}, el),
            laws,
            max_iters,
            node_cap,
            impure_fns,
            shadow,
            int_vars,
            has_setq,
            epset,
            depth
          );
          return std::make_tuple(al_if(al_truthy(chg1), [&]() { return al_list(al_head(el), al_head(al_tail(el)), al_nth(int64_t{2}, el), od); }, [&]() { return el; }), ok1, chg1, al_if(al_truthy(chg1), [&]() { return al_list(pc1); }, [&]() { return nullptr; }));
        } else {
          return std::make_tuple(el, true, nullptr, nullptr);
        }
      } else {
        return std::make_tuple(el, true, nullptr, nullptr);
      }
    }();
    return xao_t18_opt_rec_fields(
      al_tail(xs),
      laws,
      max_iters,
      node_cap,
      impure_fns,
      shadow,
      int_vars,
      has_setq,
      epset,
      depth,
      al_cons(nel, acc),
      xao_append_fast(lcerts, certs),
      (all_ok && al_truthy(ok)),
      (any_chg || al_truthy(chg))
    );
  }
}

/// Helper mapping `xao-t18-opt-pat-d` across sub-patterns of a compound pattern.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xao_t18_opt_pat_list(auto xs, auto laws, int64_t max_iters, int64_t node_cap, auto impure_fns, auto shadow, auto int_vars, bool has_setq, auto epset, int64_t depth, auto acc, auto certs, bool all_ok, bool any_chg) {
  if (al_is_null(xs)) {
    return std::make_tuple(al_reverse(acc), all_ok, any_chg, certs);
  } else {
    const auto [op, ok, chg, lcerts] = xao_t18_opt_pat_d(
      al_head(xs),
      laws,
      max_iters,
      node_cap,
      impure_fns,
      shadow,
      int_vars,
      has_setq,
      epset,
      depth
    );
    return xao_t18_opt_pat_list(
      al_tail(xs),
      laws,
      max_iters,
      node_cap,
      impure_fns,
      shadow,
      int_vars,
      has_setq,
      epset,
      depth,
      al_cons(op, acc),
      xao_append_fast(lcerts, certs),
      (all_ok && al_truthy(ok)),
      (any_chg || al_truthy(chg))
    );
  }
}

/// Optimizes `(if-some bnds then [else])` or `(when-some bnds body ...)` with sequential binder scoping.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> xao_t18_opt_some(auto hd, auto expr, auto laws, int64_t max_iters, int64_t node_cap, auto impure_fns, auto shadow, auto int_vars, bool has_setq, auto epset, int64_t depth) {
  const auto sp = xao_t18_parse_some(expr, epset);
  if (al_is_null(sp)) {
    return std::make_tuple(expr, nullptr, true, nullptr, nullptr);
  } else {
    const auto is_single = al_at_c<0>(sp);
    const auto bnds = al_at_c<1>(sp);
    const auto body = al_at_c<2>(sp);
    const auto has_else = al_at_c<3>(sp);
    const auto else_e = al_at_c<4>(sp);
    const auto all_es = al_if(al_truthy(has_else), [&]() { return al_cons(else_e, body); }, [&]() { return body; });
    const auto muts = al_if(has_setq, [&]() { return xao_collect_setq_vars_list(all_es, xao_binds_rhs_setq_syms(bnds, nullptr)); }, [&]() { return nullptr; });
    const auto iv0 = al_if(al_is_null(muts), [&]() { return int_vars; }, [&]() { return xao_intvars_del_mut_syms(muts, int_vars); });
    const auto [obnds, bsh, biv, binfo] = xao_opt_letstar_bindings(
      bnds,
      laws,
      max_iters,
      node_cap,
      impure_fns,
      shadow,
      iv0,
      has_setq,
      epset,
      muts,
      depth,
      nullptr,
      nullptr,
      true,
      nullptr
    );
    const auto ok1 = al_at_c<0>(binfo);
    const auto chg1 = al_at_c<1>(binfo);
    const auto bcerts = al_at_c<2>(binfo);
    const auto [obody, ok2, chg2, body_certs] = xao_opt_expr_list_d(
      body,
      laws,
      max_iters,
      node_cap,
      impure_fns,
      bsh,
      biv,
      has_setq,
      epset,
      depth,
      nullptr,
      nullptr,
      true,
      nullptr
    );
    const auto [oelse, ok3, chg3, ecert] = [&]() -> std::tuple<AlVal, AlVal, AlVal, AlVal> {
      if (al_truthy(has_else)) {
        const auto [oe, _es, okc, chgc, epc] = xao_optimize_expr_rec_d(
          else_e,
          laws,
          max_iters,
          node_cap,
          impure_fns,
          shadow,
          iv0,
          has_setq,
          epset,
          depth
        );
        return std::make_tuple(oe, okc, chgc, al_list(epc));
      } else {
        return std::make_tuple(nullptr, true, nullptr, nullptr);
      }
    }();
    const auto anyc = al_or(chg1, [&]() -> AlVal { return al_or(chg2, [&]() -> AlVal { return chg3; }); });
    const auto rbnds = al_if(al_truthy(is_single), [&]() { return al_head(obnds); }, [&]() { return obnds; });
    const auto tail = al_if(al_truthy(has_else), [&]() { return al_list(al_head(obody), oelse); }, [&]() { return obody; });
    const auto out = al_if(al_truthy(anyc), [&]() { return al_cons(hd, al_cons(rbnds, tail)); }, [&]() { return expr; });
    const auto certs = xao_append_fast(xao_bcerts_pcerts(bcerts, nullptr), xao_append_fast(body_certs, ecert));
    return std::make_tuple(out, nullptr, al_and(ok1, [&]() -> AlVal { return al_and(ok2, [&]() -> AlVal { return ok3; }); }), anyc, al_if(al_truthy(anyc), [&]() { return std::vector<AlVal>{al_sym("opaque"), certs}; }, [&]() { return nullptr; }));
  }
}

/// Optimizes `(if-match pat e then [else])` or `(when-match pat e body ...)` with pattern scoping over then/body only.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> xao_t18_opt_ifmatch(auto hd, auto expr, auto laws, int64_t max_iters, int64_t node_cap, auto impure_fns, auto shadow, auto int_vars, bool has_setq, auto epset, int64_t depth) {
  const auto sp = xao_t18_parse_ifmatch(expr);
  if (al_is_null(sp)) {
    return std::make_tuple(expr, nullptr, true, nullptr, nullptr);
  } else {
    const auto pat = al_at_c<0>(sp);
    const auto scrut = al_at_c<1>(sp);
    const auto body = al_at_c<2>(sp);
    const auto has_else = al_at_c<3>(sp);
    const auto else_e = al_at_c<4>(sp);
    const auto [oscrut, _ss, ok0, chg0, spc] = xao_optimize_expr_rec_d(
      scrut,
      laws,
      max_iters,
      node_cap,
      impure_fns,
      shadow,
      int_vars,
      has_setq,
      epset,
      depth
    );
    const auto scrut_k = xao_scrutinee_pvar_kind_ctx(
      scrut,
      xao_expr_may_be_non_int_ctx_p(scrut, shadow, int_vars, epset),
      shadow,
      int_vars,
      epset
    );
    const auto iv0 = xao_drop_setq_iv(scrut, has_setq, int_vars);
    const auto [opat, ok1, chg1, pcerts] = xao_t18_opt_pat_d(
      pat,
      laws,
      max_iters,
      node_cap,
      impure_fns,
      shadow,
      iv0,
      has_setq,
      epset,
      depth
    );
    const auto iv1 = xao_drop_setq_iv_list(xao_t18_collect_pat_dflts(pat, nullptr), has_setq, iv0);
    const auto pvars = xao_collect_match_pat_vars(pat, nullptr);
    const auto csh = xao_shadow_add_syms(pvars, shadow);
    const auto civ = xao_match_clause_iv(pat, scrut, scrut_k, shadow, iv1, epset);
    const auto [obody, ok2, chg2, bcerts] = xao_opt_expr_list_d(
      body,
      laws,
      max_iters,
      node_cap,
      impure_fns,
      csh,
      civ,
      has_setq,
      epset,
      depth,
      nullptr,
      nullptr,
      true,
      nullptr
    );
    const auto [oelse, ok3, chg3, ecert] = [&]() -> std::tuple<AlVal, AlVal, AlVal, AlVal> {
      if (al_truthy(has_else)) {
        const auto [oe, _es, okc, chgc, epc] = xao_optimize_expr_rec_d(
          else_e,
          laws,
          max_iters,
          node_cap,
          impure_fns,
          shadow,
          iv0,
          has_setq,
          epset,
          depth
        );
        return std::make_tuple(oe, okc, chgc, al_list(epc));
      } else {
        return std::make_tuple(nullptr, true, nullptr, nullptr);
      }
    }();
    const auto anyc = al_or(
      chg0,
      [&]() -> AlVal {
        return al_or(chg1, [&]() -> AlVal { return al_or(chg2, [&]() -> AlVal { return chg3; }); });
      }
    );
    const auto tail = al_if(al_truthy(has_else), [&]() { return al_list(al_head(obody), oelse); }, [&]() { return obody; });
    const auto out = al_if(al_truthy(anyc), [&]() { return al_cons(hd, al_cons(opat, al_cons(oscrut, tail))); }, [&]() { return expr; });
    const auto certs = al_cons(spc, xao_append_fast(pcerts, xao_append_fast(bcerts, ecert)));
    return std::make_tuple(out, nullptr, al_and(
      ok0,
      [&]() -> AlVal {
        return al_and(ok1, [&]() -> AlVal { return al_and(ok2, [&]() -> AlVal { return ok3; }); });
      }
    ), anyc, al_if(al_truthy(anyc), [&]() { return std::vector<AlVal>{al_sym("opaque"), certs}; }, [&]() { return nullptr; }));
  }
}

/// Verifies that two patterns `p1` and `p2` differ ONLY in one record default expression, justified in enclosing `shadow`/`int-vars`.
[[nodiscard]] bool xao_t18_vstep_pat(auto p1, auto p2, auto rule_name, auto dir, auto law_map, auto impure_fns, auto shadow, auto int_vars, auto tctx) {
  if (al_equal(p1, p2)) {
    return false;
  } else if (!(al_is_pair(p1) &&
    al_is_pair(p2) &&
    al_truthy(xao_proper_list_p(p1)) &&
    al_truthy(xao_proper_list_p(p2)) &&
    al_truthy(xao_non_nil_sym_p(al_head(p1))) &&
    al_eq(al_head(p1), al_head(p2)) &&
    al_truthy(xao_list_len_eq(p1, xao_proper_list_len(p2))))) {
    return false;
  } else if (al_eq(al_head(p1), al_sym("quote")) || al_eq(al_head(p1), al_sym("__xa_vec_lit"))) {
    return false;
  } else if (xao_t18_ty_pat_p(p1)) {
    return (al_truthy(xao_list_len_eq(p1, int64_t{3})) &&
      al_equal(al_nth(int64_t{2}, p1), al_nth(int64_t{2}, p2)) &&
      xao_t18_vstep_pat(
        al_head(al_tail(p1)),
        al_head(al_tail(p2)),
        rule_name,
        dir,
        law_map,
        impure_fns,
        shadow,
        int_vars,
        tctx
      ));
  } else if (xao_t18_rec_pat_p(p1)) {
    const auto d = xao_find_single_diff_loop(al_tail(p1), al_tail(p2), nullptr);
    return ((!al_is_null(d)) &&
      xao_t18_vstep_rec_field(
        al_head(al_tail(d)),
        al_tail(al_tail(d)),
        rule_name,
        dir,
        law_map,
        impure_fns,
        shadow,
        int_vars,
        tctx
      ));
  } else {
    const auto d = xao_find_single_diff_loop(al_tail(p1), al_tail(p2), nullptr);
    return ((!al_is_null(d)) &&
      xao_t18_vstep_pat(
        al_head(al_tail(d)),
        al_tail(al_tail(d)),
        rule_name,
        dir,
        law_map,
        impure_fns,
        shadow,
        int_vars,
        tctx
      ));
  }
}

/// Verifies a single-field difference in a `(record ...)` pattern: only sub-patterns or the default expression may differ
/// (keys, `:opt`, and binders must match verbatim).
// local
[[nodiscard]] bool xao_t18_vstep_rec_field(auto f1, auto f2, auto rule_name, auto dir, auto law_map, auto impure_fns, auto shadow, auto int_vars, auto tctx) {
  if (!(al_is_pair(f1) &&
    al_is_pair(f2) &&
    al_truthy(xao_proper_list_p(f1)) &&
    al_truthy(xao_proper_list_p(f2)) &&
    al_truthy(xao_list_len_eq(f1, xao_proper_list_len(f2))) &&
    al_equal(al_head(f1), al_head(f2)))) {
    return false;
  } else {
    const auto n = xao_proper_list_len(f1);
    if ((n == int64_t{2}) && (!xao_t18_opt_kw_p(al_head(al_tail(f1))))) {
      return xao_t18_vstep_pat(
        al_head(al_tail(f1)),
        al_head(al_tail(f2)),
        rule_name,
        dir,
        law_map,
        impure_fns,
        shadow,
        int_vars,
        tctx
      );
    } else if ((n == int64_t{3}) &&
      xao_t18_opt_kw_p(al_head(al_tail(f1))) &&
      al_equal(al_head(al_tail(f1)), al_head(al_tail(f2)))) {
      return xao_t18_vstep_pat(
        al_nth(int64_t{2}, f1),
        al_nth(int64_t{2}, f2),
        rule_name,
        dir,
        law_map,
        impure_fns,
        shadow,
        int_vars,
        tctx
      );
    } else if ((n == int64_t{4}) &&
      xao_t18_opt_kw_p(al_head(al_tail(f1))) &&
      al_equal(al_head(al_tail(f1)), al_head(al_tail(f2))) &&
      al_equal(al_nth(int64_t{2}, f1), al_nth(int64_t{2}, f2))) {
      return al_truthy(xao_verify_one_step_ctx_eff(
        al_nth(int64_t{3}, f1),
        al_nth(int64_t{3}, f2),
        rule_name,
        dir,
        law_map,
        impure_fns,
        shadow,
        int_vars,
        tctx
      ));
    } else {
      return false;
    }
  }
}

/// Congruence step verifier for `if-some` and `when-some` (bindings sequentially, then/body under final envs, else under enclosing envs).
[[nodiscard]] bool xao_t18_vstep_some([[maybe_unused]] auto hd, auto from, auto to, auto rule_name, auto dir, auto law_map, auto impure_fns, auto shadow, auto int_vars, auto tctx) {
  const auto sp1 = xao_t18_parse_some(from, tctx);
  const auto sp2 = xao_t18_parse_some(to, tctx);
  if (al_is_null(sp1) ||
    al_is_null(sp2) ||
    (!(al_eq(al_at_c<0>(sp1), al_at_c<0>(sp2)))) ||
    (!(al_eq(al_at_c<3>(sp1), al_at_c<3>(sp2))))) {
    return false;
  } else {
    const auto b1 = al_at_c<1>(sp1);
    const auto b2 = al_at_c<1>(sp2);
    const auto bd1 = al_at_c<2>(sp1);
    const auto bd2 = al_at_c<2>(sp2);
    const auto has_else = al_at_c<3>(sp1);
    const auto el1 = al_at_c<4>(sp1);
    const auto el2 = al_at_c<4>(sp2);
    const auto all_es = al_if(al_truthy(has_else), [&]() { return al_cons(el1, bd1); }, [&]() { return bd1; });
    const auto muts = xao_collect_setq_vars_list(all_es, xao_binds_rhs_setq_syms(b1, nullptr));
    const auto iv0 = xao_intvars_del_mut_syms(muts, int_vars);
    if (al_equal(b1, b2) && al_equal(bd1, bd2) && al_truthy(has_else)) {
      return al_truthy(xao_verify_one_step_ctx_eff(
        el1,
        el2,
        rule_name,
        dir,
        law_map,
        impure_fns,
        shadow,
        iv0,
        tctx
      ));
    } else if (al_equal(b1, b2) && al_equal(el1, el2)) {
      const auto [bsh, biv] = xao_letstar_final_envs_ctx(b1, shadow, iv0, muts, tctx);
      const auto d = xao_find_single_diff_prefix(bd1, bd2, biv, nullptr);
      return ((!al_is_null(d)) &&
        al_truthy([&]() -> AlVal {
          const auto rec = al_tail(d);
          return xao_verify_one_step_ctx_eff(
            al_at_c<0>(rec),
            al_at_c<1>(rec),
            rule_name,
            dir,
            law_map,
            impure_fns,
            bsh,
            al_at_c<2>(rec),
            tctx
          );
        }()));
    } else if (al_equal(bd1, bd2) && al_equal(el1, el2)) {
      const auto d = xao_find_letstar_bind_diff_ctx(b1, b2, shadow, iv0, muts, nullptr, tctx);
      return ((!al_is_null(d)) &&
        al_truthy([&]() -> AlVal {
          const auto rec = al_tail(d);
          return xao_verify_one_step_ctx_eff(
            al_at_c<0>(rec),
            al_at_c<1>(rec),
            rule_name,
            dir,
            law_map,
            impure_fns,
            al_at_c<2>(rec),
            al_at_c<3>(rec),
            tctx
          );
        }()));
    } else {
      return false;
    }
  }
}

/// Congruence step verifier for `if-match` and `when-match`.
[[nodiscard]] bool xao_t18_vstep_ifmatch([[maybe_unused]] auto hd, auto from, auto to, auto rule_name, auto dir, auto law_map, auto impure_fns, auto shadow, auto int_vars, auto tctx) {
  const auto sp1 = xao_t18_parse_ifmatch(from);
  const auto sp2 = xao_t18_parse_ifmatch(to);
  if (al_is_null(sp1) || al_is_null(sp2) || (!(al_eq(al_at_c<3>(sp1), al_at_c<3>(sp2))))) {
    return false;
  } else {
    const auto p1 = al_at_c<0>(sp1);
    const auto p2 = al_at_c<0>(sp2);
    const auto s1 = al_at_c<1>(sp1);
    const auto s2 = al_at_c<1>(sp2);
    const auto bd1 = al_at_c<2>(sp1);
    const auto bd2 = al_at_c<2>(sp2);
    const auto has_else = al_at_c<3>(sp1);
    const auto el1 = al_at_c<4>(sp1);
    const auto el2 = al_at_c<4>(sp2);
    const auto iv0 = xao_intvars_del_mut_syms(xao_collect_setq_vars(s1, nullptr), int_vars);
    if (al_equal(p1, p2) && al_equal(bd1, bd2) && al_equal(el1, el2)) {
      return al_truthy(xao_verify_one_step_ctx_eff(
        s1,
        s2,
        rule_name,
        dir,
        law_map,
        impure_fns,
        shadow,
        int_vars,
        tctx
      ));
    } else if (al_equal(s1, s2) && al_equal(bd1, bd2) && al_equal(el1, el2)) {
      return xao_t18_vstep_pat(p1, p2, rule_name, dir, law_map, impure_fns, shadow, iv0, tctx);
    } else if (al_equal(p1, p2) && al_equal(s1, s2) && al_equal(bd1, bd2) && al_truthy(has_else)) {
      return al_truthy(xao_verify_one_step_ctx_eff(
        el1,
        el2,
        rule_name,
        dir,
        law_map,
        impure_fns,
        shadow,
        iv0,
        tctx
      ));
    } else if (al_equal(p1, p2) && al_equal(s1, s2) && al_equal(el1, el2)) {
      const auto pvars = xao_collect_match_pat_vars(p1, nullptr);
      const auto csh = xao_shadow_add_syms(pvars, shadow);
      const auto iv1 = xao_intvars_del_mut_syms(
        xao_collect_setq_vars_list(xao_t18_collect_pat_dflts(p1, nullptr), nullptr),
        iv0
      );
      const auto scrut_k = xao_scrutinee_pvar_kind_ctx(
        s1,
        xao_expr_may_be_non_int_ctx_p(s1, shadow, int_vars, tctx),
        shadow,
        int_vars,
        tctx
      );
      const auto civ = xao_match_clause_iv(p1, s1, scrut_k, shadow, iv1, tctx);
      const auto d = xao_find_single_diff_prefix(bd1, bd2, civ, nullptr);
      return ((!al_is_null(d)) &&
        al_truthy([&]() -> AlVal {
          const auto rec = al_tail(d);
          return xao_verify_one_step_ctx_eff(
            al_at_c<0>(rec),
            al_at_c<1>(rec),
            rule_name,
            dir,
            law_map,
            impure_fns,
            csh,
            al_at_c<2>(rec),
            tctx
          );
        }()));
    } else {
      return false;
    }
  }
}

