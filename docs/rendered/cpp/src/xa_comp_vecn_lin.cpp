// [Alien pure view (cpp) | 120 fns, 0 structs | 0 effectful]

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
template <typename A, typename B> inline auto al_fx_sub(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) - static_cast<uint64_t>(static_cast<int64_t>(b)));
  } else { return AlVal(a) - AlVal(b); }
}
template <typename A, typename B> inline auto al_fx_mul(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) * static_cast<uint64_t>(static_cast<int64_t>(b)));
  } else { return AlVal(a) * AlVal(b); }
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
template <typename T> inline bool al_is_f64(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (std::is_floating_point_v<D>) { (void)x; return true; }
  else if constexpr (requires { x.is_f64(); }) return x.is_f64();
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_f64(*x);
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
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}

[[nodiscard]] AlVal xa_vlin_push_nodes(auto xs, auto depth, auto acc);
[[nodiscard]] AlVal xa_vlin_parse_op(auto x, auto expr, auto signed_);
[[nodiscard]] AlVal xa_vlin_sum_tree(auto xs);
[[nodiscard]] AlVal xa_vlin_terms_nonneg_p(auto ts);
[[nodiscard]] AlVal xa_vlin_chk_anchor_names(auto terms, auto tbl, auto raw);
[[nodiscard]] AlVal xa_vlin_anchor_map(auto params, auto pts, auto os);
[[nodiscard]] AlVal xa_vlin_params_p(auto pts);
[[nodiscard]] AlVal xa_vlin_return_pres(auto xs, auto tbl, auto acc);

/// Identifies the compound slot; atomic counts and type parameter terms are unchanged.
[[nodiscard]] AlVal xa_vlin_p(auto x) {
  return (al_is_pair(x) && al_equal(al_head(x), "lin"));
}

/// Gives every variable an identity independent of its diagnostic spelling.
[[nodiscard]] AlVal xa_vlin_key(auto v) {
  if (al_truthy(xa_vecn_len_var_p(v))) {
    const auto k = xa_gtyp_uv_key(al_nth(int64_t{1}, v));
    return al_cat((al_is_int(k) ? "un:" : "us:"), al_str(k));
  } else if (al_truthy(xa_vecn_len_rigid_p(v))) {
    return al_cat("r:", xa_std_format_sexp(al_nth(int64_t{1}, v)));
  } else {
    return al_cat("s:", v);
  }
}

/// Expands a valid slot into its constant and coefficient list for bounded arithmetic.
[[nodiscard]] AlVal xa_vlin_parts(auto x) {
  if (al_truthy(xa_vlin_p(x))) {
    return al_tail(x);
  } else if (al_truthy(xa_vecn_int_lit_p(x))) {
    return al_list(x, nullptr);
  } else if (al_is_str(x) || al_truthy(xa_vecn_len_var_p(x)) || al_truthy(xa_vecn_len_rigid_p(x))) {
    return al_list(int64_t{0}, al_list(al_cons(x, int64_t{1})));
  } else {
    return nullptr;
  }
}

/// Checks signed bounds without negating an arbitrary input first.
[[nodiscard]] AlVal xa_vlin_in_bound_p(auto x, auto lim) {
  return al_and(
    xa_vecn_int_lit_p(x),
    [&]() -> AlVal {
      return ((x >= (int64_t{0} - lim)) && (x <= lim));
    }
  );
}

/// Adds signed coefficients by identity and drops zero terms immediately; `vk` is `v`'s identity key, computed once
/// per insertion by the caller rather than on every step of the sorted walk.
[[nodiscard]] AlVal xa_vlin_insert(auto v, auto vk, auto c, auto ts, auto acc) {
  if (al_equal(c, int64_t{0})) {
    return al_cons(true, xa_append_fast(al_reverse(acc), ts));
  } else if (al_is_null(ts)) {
    return al_cons(true, al_reverse(al_cons(al_cons(v, c), acc)));
  } else {
    const auto e = al_head(ts);
    const auto ek = xa_vlin_key(al_head(e));
    if (al_truthy(xa_rec_str_lt(vk, ek))) {
      return al_cons(true, xa_append_fast(al_reverse(al_cons(al_cons(v, c), acc)), ts));
    } else if (al_truthy(xa_rec_str_lt(ek, vk))) {
      return xa_vlin_insert(v, vk, c, al_tail(ts), al_cons(e, acc));
    } else {
      const auto n = (c + al_tail(e));
      if (al_is_null(xa_vlin_in_bound_p(n, int64_t{1073741824}))) {
        return nullptr;
      } else if (al_equal(n, int64_t{0})) {
        return al_cons(true, xa_append_fast(al_reverse(acc), al_tail(ts)));
      } else {
        return al_cons(true, xa_append_fast(al_reverse(al_cons(al_cons(v, n), acc)), al_tail(ts)));
      }
    }
  }
}

/// Merges a bounded list of terms; a tagged result distinguishes cancellation from overflow.
[[nodiscard]] AlVal xa_vlin_insert_all(auto xs, auto ts) {
  if (al_is_null(xs)) {
    return al_cons(true, ts);
  } else {
    const auto v = al_head(al_head(xs));
    const auto c = al_tail(al_head(xs));
    const auto r = al_if(al_truthy(xa_vlin_in_bound_p(c, int64_t{1073741824})), [&]() { return xa_vlin_insert(v, xa_vlin_key(v), c, ts, nullptr); }, [&]() { return nullptr; });
    if (al_is_null(r)) {
      return nullptr;
    } else {
      return xa_vlin_insert_all(al_tail(xs), al_tail(r));
    }
  }
}

/// Checks the canonical coefficient budget after cancellations have been folded.
[[nodiscard]] AlVal xa_vlin_coeffs_in_bound_p(auto ts, auto lim) {
  if (al_is_null(ts)) {
    return true;
  } else if (al_truthy(xa_vlin_in_bound_p(al_tail(al_head(ts)), lim))) {
    return xa_vlin_coeffs_in_bound_p(al_tail(ts), lim);
  } else {
    return nullptr;
  }
}

/// Collapses a canonical coefficient list to an atomic slot whenever possible.
[[nodiscard]] AlVal xa_vlin_collapse(auto c, auto ts) {
  if (al_is_null(ts)) {
    return c;
  } else if (al_equal(c, int64_t{0}) &&
    al_is_null(al_tail(ts)) &&
    al_equal(al_tail(al_head(ts)), int64_t{1})) {
    return al_head(al_head(ts));
  } else {
    return al_list("lin", c, ts);
  }
}

/// Canonicalizes a sum, widening rather than returning an over-budget inferred slot.
[[nodiscard]] AlVal xa_vlin_pack(auto c, auto terms) {
  if (al_truthy(xa_vlin_in_bound_p(c, int64_t{1048576})) && (xa_list_len(terms) <= int64_t{16})) {
    const auto r = xa_vlin_insert_all(terms, nullptr);
    if (al_truthy(r) && al_truthy(xa_vlin_coeffs_in_bound_p(al_tail(r), int64_t{1048576}))) {
      return xa_vlin_collapse(c, al_tail(r));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Scales already bounded work terms; no unchecked wide multiplication can reach the compiler.
[[nodiscard]] AlVal xa_vlin_scale_terms(auto ts, auto k, auto acc) {
  if (al_is_null(ts)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto n = (k * al_tail(al_head(ts)));
    if (al_truthy(xa_vlin_in_bound_p(n, int64_t{1073741824}))) {
      return xa_vlin_scale_terms(
        al_tail(ts),
        k,
        al_if(al_equal(n, int64_t{0}), [&]() { return acc; }, [&]() { return al_cons(al_cons(al_head(al_head(ts)), n), acc); })
      );
    } else {
      return nullptr;
    }
  }
}

/// Combines work forms before imposing the final canonical scale limit.
[[nodiscard]] AlVal xa_vlin_work_add(auto a, auto b) {
  if (al_truthy(a) && al_truthy(b)) {
    const auto c = (al_head(a) + al_head(b));
    const auto r = xa_vlin_insert_all(al_nth(int64_t{1}, b), al_nth(int64_t{1}, a));
    if (al_truthy(r) &&
      al_truthy(xa_vlin_in_bound_p(c, int64_t{1073741824})) &&
      (xa_list_len(al_tail(r)) <= int64_t{16})) {
      return al_list(c, al_tail(r));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Scales a work form within the intermediate limit, not the final declaration limit.
[[nodiscard]] AlVal xa_vlin_work_scale(auto a, auto k) {
  if (al_truthy(a) && al_truthy(xa_vlin_in_bound_p(k, int64_t{1073741824}))) {
    const auto c = (al_head(a) * k);
    const auto r = xa_vlin_scale_terms(al_nth(int64_t{1}, a), k, nullptr);
    if (al_truthy(r) && al_truthy(xa_vlin_in_bound_p(c, int64_t{1073741824}))) {
      return al_list(c, al_tail(r));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Reifies a work result only when it is small enough to remain a static slot.
[[nodiscard]] AlVal xa_vlin_work_slot(auto w) {
  if (al_truthy(w) &&
    al_truthy(xa_vlin_in_bound_p(al_head(w), int64_t{1048576})) &&
    al_truthy(xa_vlin_coeffs_in_bound_p(al_nth(int64_t{1}, w), int64_t{1048576}))) {
    return xa_vlin_collapse(al_head(w), al_nth(int64_t{1}, w));
  } else {
    return nullptr;
  }
}

/// Computes a bounded affine sum for length inference.
[[nodiscard]] AlVal xa_vlin_add(auto a, auto b) {
  return xa_vlin_work_slot(xa_vlin_work_add(xa_vlin_parts(a), xa_vlin_parts(b)));
}

/// Computes a bounded affine difference for inference and entailment.
[[nodiscard]] AlVal xa_vlin_sub(auto a, auto b) {
  return xa_vlin_work_slot(xa_vlin_work_add(xa_vlin_parts(a), xa_vlin_work_scale(xa_vlin_parts(b), int64_t{-1})));
}

/// Computes a bounded affine multiple for length inference.
[[nodiscard]] AlVal xa_vlin_scale(auto a, auto k) {
  return xa_vlin_work_slot(xa_vlin_work_scale(xa_vlin_parts(a), k));
}

/// C7 keeps budget failures identical across the parser and canonicalizer.
[[nodiscard]] AlVal xa_vlin_budget_error(auto expr) {
  throw std::runtime_error(al_str(al_cat("Type error: length ", al_cat(xa_std_format_sexp(expr), " exceeds the length budget"))));
}

/// Names a negative literal or folded constant in a C1 diagnostic.
[[nodiscard]] AlVal xa_vlin_negative_error(auto n) {
  throw std::runtime_error(al_str(al_cat("Type error: length ", al_cat(al_str(n), " is negative"))));
}

/// Scans operand nodes and source variable names, even variables that later cancel.
[[nodiscard]] AlVal xa_vlin_scan(auto pending, auto count, auto names, auto expr, auto signed_) {
  if (al_is_null(pending)) {
    const auto ks = xa_avl_keys_stk(al_list(names), nullptr);
    if (xa_list_len(ks) > int64_t{8}) {
      return xa_vlin_budget_error(expr);
    } else {
      return ks;
    }
  } else if ((count >= int64_t{32}) || (al_tail(al_head(pending)) > int64_t{8})) {
    return xa_vlin_budget_error(expr);
  } else {
    const auto node = al_head(al_head(pending));
    const auto depth = al_tail(al_head(pending));
    const auto r = al_tail(pending);
    const auto nm = xa_vecn_len_sym_name(node);
    if (al_is_pair(node) && al_truthy(xa_proper_list_p(node))) {
      return xa_vlin_scan(
        xa_vlin_push_nodes(al_tail(node), (depth + int64_t{1}), r),
        (count + int64_t{1}),
        names,
        expr,
        signed_
      );
    } else if (al_truthy(xa_vecn_int_lit_p(node)) && (!al_truthy(signed_)) && (node < int64_t{0})) {
      return xa_vlin_negative_error(node);
    } else {
      return xa_vlin_scan(
        r,
        (count + int64_t{1}),
        al_if(al_truthy(nm), [&]() { return xa_avl_put(nm, true, names); }, [&]() { return names; }),
        expr,
        signed_
      );
    }
  }
}

/// Adds the operands of one application to the bounded parser worklist.
[[nodiscard]] AlVal xa_vlin_push_nodes(auto xs, auto depth, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_vlin_push_nodes(al_tail(xs), depth, al_cons(al_cons(al_head(xs), depth), acc));
  }
}

/// Normalizes a subexpression while preserving the larger intermediate limit.
[[nodiscard]] AlVal xa_vlin_parse_work(auto x, auto expr, auto signed_) {
  const auto nm = xa_vecn_len_sym_name(x);
  if (al_truthy(xa_vlin_in_bound_p(x, int64_t{1048576}))) {
    return al_list(x, nullptr);
  } else if (al_truthy(xa_vecn_int_lit_p(x))) {
    return xa_vlin_budget_error(expr);
  } else if (al_truthy(nm)) {
    return al_list(int64_t{0}, al_list(al_cons(nm, int64_t{1})));
  } else if (al_is_pair(x) && al_truthy(xa_proper_list_p(x))) {
    return xa_vlin_parse_op(x, expr, signed_);
  } else {
    throw std::runtime_error(al_str(al_cat("Type error: ", al_cat(xa_std_format_sexp(x), " is not a length operator; lengths use +, - and * by an integer literal"))));
  }
}

/// Reduces a variadic sum after syntactic arity has been checked.
[[nodiscard]] AlVal xa_vlin_parse_sum(auto xs, auto w, auto expr, auto signed_) {
  if (al_is_null(xs) || al_is_null(w)) {
    return w;
  } else {
    return xa_vlin_parse_sum(
      al_tail(xs),
      xa_vlin_work_add(w, xa_vlin_parse_work(al_head(xs), expr, signed_)),
      expr,
      signed_
    );
  }
}

/// Enforces the only three operations permitted in a vector length expression.
[[nodiscard]] AlVal xa_vlin_parse_op(auto x, auto expr, auto signed_) {
  const auto op = al_str(al_head(x));
  const auto xs = al_tail(x);
  const auto n = xa_list_len(xs);
  if (al_equal(op, "+")) {
    if ((n >= int64_t{2}) && (n <= int64_t{8})) {
      return xa_vlin_parse_sum(xs, al_list(int64_t{0}, nullptr), expr, signed_);
    } else {
      return xa_vlin_budget_error(expr);
    }
  } else if (al_equal(op, "-")) {
    if (al_equal(n, int64_t{2})) {
      return xa_vlin_work_add(
        xa_vlin_parse_work(al_head(xs), expr, signed_),
        xa_vlin_work_scale(
          xa_vlin_parse_work(al_nth(int64_t{1}, xs), expr, signed_),
          int64_t{-1}
        )
      );
    } else {
      return xa_vlin_budget_error(expr);
    }
  } else if (al_equal(op, "*")) {
    if (!(al_equal(n, int64_t{2}))) {
      return xa_vlin_budget_error(expr);
    } else if (al_truthy(xa_vlin_in_bound_p(al_head(xs), int64_t{1048576}))) {
      return xa_vlin_work_scale(
        xa_vlin_parse_work(al_nth(int64_t{1}, xs), expr, signed_),
        al_head(xs)
      );
    } else if (al_truthy(xa_vlin_in_bound_p(al_nth(int64_t{1}, xs), int64_t{1048576}))) {
      return xa_vlin_work_scale(
        xa_vlin_parse_work(al_head(xs), expr, signed_),
        al_nth(int64_t{1}, xs)
      );
    } else if (al_truthy(xa_vecn_int_lit_p(al_head(xs))) ||
      al_truthy(xa_vecn_int_lit_p(al_nth(int64_t{1}, xs)))) {
      return xa_vlin_budget_error(expr);
    } else {
      throw std::runtime_error(al_str(al_cat("Type error: nonlinear length ", al_cat(xa_std_format_sexp(x), ": a length may multiply a variable only by a non-negative integer literal"))));
    }
  } else {
    throw std::runtime_error(al_str(al_cat("Type error: ", al_cat(op, " is not a length operator; lengths use +, - and * by an integer literal"))));
  }
}

/// Parses a declaration and retains its original variables for declaration and role checks.
[[nodiscard]] AlVal xa_vlin_parse_data(auto expr, auto signed_) {
  const auto names = xa_vlin_scan(al_list(al_cons(expr, int64_t{1})), int64_t{0}, nullptr, expr, signed_);
  const auto slot = xa_vlin_work_slot(xa_vlin_parse_work(expr, expr, signed_));
  if (al_is_null(slot)) {
    return xa_vlin_budget_error(expr);
  } else if ((!al_truthy(signed_)) && al_is_int(slot) && (slot < int64_t{0})) {
    return xa_vlin_negative_error(slot);
  } else {
    return al_list(slot, names);
  }
}

/// Normalizes a surface length with the declaration grammar and work budget.
[[nodiscard]] AlVal xa_vlin_parse(auto expr) {
  return al_head(xa_vlin_parse_data(expr, nullptr));
}

/// Prints the stable name of a term; flexible ids without a source name stay anonymous.
[[nodiscard]] AlVal xa_vlin_name(auto v) {
  if (al_is_str(v)) {
    return v;
  } else if (al_truthy(xa_vecn_len_rigid_p(v)) && al_is_str(al_nth(int64_t{1}, v))) {
    return al_nth(int64_t{1}, v);
  } else {
    return "_";
  }
}

/// Builds a sum of at most eight operands per node via right-associated chunks of seven.
[[nodiscard]] AlVal xa_vlin_sum_tail(auto xs, auto n, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_equal(n, int64_t{0})) {
    return al_reverse(al_cons(xa_vlin_sum_tree(xs), acc));
  } else {
    return xa_vlin_sum_tail(al_tail(xs), (n - int64_t{1}), al_cons(al_head(xs), acc));
  }
}

/// Gives zero and singleton sums their atomic spelling.
[[nodiscard]] AlVal xa_vlin_sum_tree(auto xs) {
  if (al_is_null(xs)) {
    return int64_t{0};
  } else if (al_is_null(al_tail(xs))) {
    return al_head(xs);
  } else if (xa_list_len(xs) <= int64_t{8}) {
    return al_cons(al_sym("+"), xs);
  } else {
    return al_cons(al_sym("+"), xa_vlin_sum_tail(xs, int64_t{7}, nullptr));
  }
}

/// Generates one of the signed, positive or negated-negative term lists.
[[nodiscard]] AlVal xa_vlin_print_terms(auto ts, auto sign, auto acc) {
  if (al_is_null(ts)) {
    return al_reverse(acc);
  } else {
    const auto it = al_head(ts);
    const auto c = al_tail(it);
    const auto v = al_sym(xa_vlin_name(al_head(it)));
    const auto k = al_if(al_equal(sign, int64_t{-1}), [&]() { return (int64_t{0} - c); }, [&]() { return c; });
    return xa_vlin_print_terms(
      al_tail(ts),
      sign,
      al_if((al_equal(sign, int64_t{0}) || (k > int64_t{0})), [&]() { return al_cons(al_if(al_equal(k, int64_t{1}), [&]() { return v; }, [&]() { return al_list(al_sym("*"), k, v); }), acc); }, [&]() { return acc; })
    );
  }
}

/// Separates negative terms so all surface literals and multipliers stay non-negative.
[[nodiscard]] AlVal xa_vlin_user_tree(auto x) {
  const auto w = xa_vlin_parts(x);
  const auto c = al_head(w);
  const auto ts = al_nth(int64_t{1}, w);
  const auto ps = xa_vlin_print_terms(
    ts,
    int64_t{1},
    al_if((c > int64_t{0}), [&]() { return al_list(c); }, [&]() { return nullptr; })
  );
  const auto ns = xa_vlin_print_terms(
    ts,
    int64_t{-1},
    al_if((c < int64_t{0}), [&]() { return al_list((int64_t{0} - c)); }, [&]() { return nullptr; })
  );
  if (al_is_null(ns)) {
    return xa_vlin_sum_tree(ps);
  } else {
    return al_list(al_sym("-"), xa_vlin_sum_tree(ps), xa_vlin_sum_tree(ns));
  }
}

/// Produces parser-valid diagnostic and XIF text without exposing the descriptor format.
[[nodiscard]] AlVal xa_vlin_fmt_user(auto x) {
  return xa_std_format_sexp(xa_vlin_user_tree(x));
}

/// Encodes a canonical slot using the uppercase prefix unreachable by lowercase names.
[[nodiscard]] AlVal xa_vlin_desc_suffix(auto x) {
  const auto c = al_nth(int64_t{1}, x);
  const auto ts = al_nth(int64_t{2}, x);
  const auto xs = xa_vlin_print_terms(
    ts,
    int64_t{0},
    al_if(al_equal(c, int64_t{0}), [&]() { return nullptr; }, [&]() { return al_list(c); })
  );
  return al_cat("#L:", xa_std_format_sexp(xa_vlin_sum_tree(xs)));
}

/// Detects the compound encoding without confusing it with a bar-quoted length name.
[[nodiscard]] AlVal xa_vlin_desc_suffix_p(auto s) {
  return (al_is_str(s) && (al_len(s) >= int64_t{3}) && al_string_eq_at(s, int64_t{0}, "#L:"));
}

/// Reads only a compound descriptor's suffix, never source text supplied by a user.
[[nodiscard]] AlVal xa_vlin_desc_parse(auto s) {
  if (al_truthy(xa_vlin_desc_suffix_p(s))) {
    return al_head(xa_vlin_parse_data(al_head(xa_std_parse_lisp(al_sub(s, int64_t{3}, al_len(s)))), true));
  } else {
    return nullptr;
  }
}

/// Recognizes a sum whose constant and every coefficient are non-negative.
[[nodiscard]] AlVal xa_vlin_work_nonneg_p(auto w) {
  return al_and(
    w,
    [&]() -> AlVal {
      return al_and(
        (al_head(w) >= int64_t{0}),
        [&]() -> AlVal {
          return xa_vlin_terms_nonneg_p(al_nth(int64_t{1}, w));
        }
      );
    }
  );
}

/// Tests positivity over length variables, all of which denote non-negative integers.
[[nodiscard]] AlVal xa_vlin_terms_nonneg_p(auto ts) {
  if (al_is_null(ts)) {
    return true;
  } else if (al_tail(al_head(ts)) > int64_t{0}) {
    return xa_vlin_terms_nonneg_p(al_tail(ts));
  } else {
    return nullptr;
  }
}

/// Tests a length for non-negativity without any other signature hypothesis.
[[nodiscard]] AlVal xa_vlin_nonneg_syn_p(auto x) {
  return xa_vlin_work_nonneg_p(xa_vlin_parts(x));
}

/// Uses one signature fact at a time, avoiding optimistic combinations of inequalities.
[[nodiscard]] AlVal xa_vlin_nonneg_facts(auto w, auto fs) {
  if (al_is_null(fs)) {
    return nullptr;
  } else if (al_truthy(xa_vlin_work_nonneg_p(xa_vlin_work_add(w, xa_vlin_work_scale(xa_vlin_parts(al_head(fs)), int64_t{-1}))))) {
    return true;
  } else {
    return xa_vlin_nonneg_facts(w, al_tail(fs));
  }
}

/// Entails non-negativity from the orthant or one already established signature fact.
[[nodiscard]] AlVal xa_vlin_nonneg_p(auto x, auto facts) {
  const auto w = xa_vlin_parts(x);
  return al_or(xa_vlin_work_nonneg_p(w), [&]() -> AlVal { return xa_vlin_nonneg_facts(w, facts); });
}

/// Rejects a compound length anywhere inside a record field before record metadata is normalized.
[[nodiscard]] AlVal xa_vlin_check_record_fields(auto pending) {
  if (al_is_null(pending)) {
    return true;
  } else {
    const auto x = al_head(pending);
    const auto r = al_tail(pending);
    const auto p = xa_vecn_parse(x);
    if (al_truthy(p) && al_is_pair(al_nth(int64_t{2}, p))) {
      throw std::runtime_error(al_str(al_cat("Type error: record field length ", al_cat(xa_std_format_sexp(al_nth(int64_t{2}, p)), " must be a length variable or a literal"))));
    } else if (al_is_pair(x)) {
      return xa_vlin_check_record_fields(al_cons(al_head(x), al_cons(al_tail(x), r)));
    } else {
      return xa_vlin_check_record_fields(r);
    }
  }
}

/// Validates every source variable, including one cancelled by canonicalization.
[[nodiscard]] AlVal xa_vlin_check_names(auto ns, auto typ, auto stbl, auto isstypes, auto tpset, auto allow_alltp) {
  if (al_is_null(ns)) {
    return true;
  } else if (al_truthy(xa_vecn_len_declared_p(al_head(ns), stbl, isstypes, tpset, allow_alltp))) {
    return xa_vlin_check_names(al_tail(ns), typ, stbl, isstypes, tpset, allow_alltp);
  } else {
    throw std::runtime_error(al_str(al_cat("Type error: undeclared length parameter ", al_cat(al_head(ns), al_cat(" in ", xa_std_format_sexp(typ))))));
  }
}

/// Encodes the normalized surface length with the old encodings for atomic results.
[[nodiscard]] AlVal xa_vlin_norm_len(auto expr, auto typ, auto stbl, auto isstypes, auto tpset, auto allow_alltp) {
  const auto parsed = xa_vlin_parse_data(expr, nullptr);
  const auto x = al_head(parsed);
  (void)(xa_vlin_check_names(al_nth(int64_t{1}, parsed), typ, stbl, isstypes, tpset, allow_alltp));
  if (al_truthy(xa_vlin_p(x))) {
    return xa_vlin_desc_suffix(x);
  } else if (al_is_str(x)) {
    return xa_vecn_sym_suffix(x);
  } else {
    return x;
  }
}

/// Pushes all names of a compound length into the existing type-parameter role scan.
[[nodiscard]] AlVal xa_vlin_role_items(auto names, auto rem) {
  if (al_is_null(names)) {
    return rem;
  } else {
    return xa_vlin_role_items(al_tail(names), al_cons(al_cons(al_sym(al_head(names)), true), rem));
  }
}

/// Converts a canonical surface name to the enclosing unifier's rigid or flexible identity.
[[nodiscard]] AlVal xa_vlin_raw_name(auto nm, auto rawt, auto tmap, auto st0) {
  const auto hit = xa_gtyp_lr_get(nm, tmap);
  if (al_truthy(hit)) {
    return al_tail(hit);
  } else if (al_truthy(xa_sb_has_p(nm, xa_sb_get_val(" ?all_tparams", st0)))) {
    return al_list("tp", nm);
  } else {
    throw std::runtime_error(al_str(al_cat("Type error: undeclared length parameter ", al_cat(nm, al_cat(" in ", xa_std_format_sexp(rawt))))));
  }
}

/// Maps each declared coefficient onto a unifier term before sorting by identity again.
[[nodiscard]] AlVal xa_vlin_raw_terms(auto ts, auto rawt, auto tmap, auto st0, auto acc) {
  if (al_is_null(ts)) {
    return acc;
  } else {
    const auto it = al_head(ts);
    return xa_vlin_raw_terms(
      al_tail(ts),
      rawt,
      tmap,
      st0,
      al_cons(al_cons(xa_vlin_raw_name(al_head(it), rawt, tmap, st0), al_tail(it)), acc)
    );
  }
}

/// Normalizes a raw length in the generic checker and looks up all its source names.
[[nodiscard]] AlVal xa_vlin_raw_len(auto expr, auto rawt, auto tmap, auto st0) {
  const auto parsed = xa_vlin_parse_data(expr, nullptr);
  const auto x = al_head(parsed);
  if (al_truthy(xa_vlin_p(x))) {
    return xa_vlin_pack(
      al_nth(int64_t{1}, x),
      xa_vlin_raw_terms(al_nth(int64_t{2}, x), rawt, tmap, st0, nullptr)
    );
  } else if (al_is_str(x)) {
    return xa_vlin_raw_name(x, rawt, tmap, st0);
  } else {
    return x;
  }
}

/// Recovers a compound slot from a normalized vector kind, looking through nullability.
[[nodiscard]] AlVal xa_vlin_ptype_lin(auto pt) {
  return xa_vlin_desc_parse(xa_vecn_desc_suffix(al_if(al_truthy(xa_vecn_ptype_opt_p(pt)), [&]() { return al_sub(pt, int64_t{4}, al_len(pt)); }, [&]() { return pt; })));
}

/// Recognizes normalized unions, including nullable unions represented as a pair.
[[nodiscard]] AlVal xa_vlin_ptype_union_p(auto pt) {
  return al_or(xa_air_l_ty_or_p(pt), [&]() -> AlVal { return xa_air_l_ty_opt_p(pt); });
}

/// Collects normalized compound members from a type with runtime union dispatch.
[[nodiscard]] AlVal xa_vlin_union_slots(auto members, auto acc) {
  if (al_is_null(members)) {
    return al_reverse(acc);
  } else {
    const auto x = xa_vlin_ptype_lin(al_head(members));
    return xa_vlin_union_slots(
      al_tail(members),
      al_if(al_truthy(x), [&]() { return al_cons(x, acc); }, [&]() { return acc; })
    );
  }
}

/// Lists all vector lengths directly guarded by a normalized parameter or return type.
[[nodiscard]] AlVal xa_vlin_ptype_slots(auto pt) {
  const auto x = xa_vlin_ptype_lin(pt);
  if (al_truthy(x)) {
    return al_list(x);
  } else if (al_truthy(xa_vlin_ptype_union_p(pt))) {
    return xa_vlin_union_slots(al_tail(xa_air_l_ty_flatten(pt)), nullptr);
  } else {
    return nullptr;
  }
}

/// Marks union occurrences as conditional so they cannot anchor an unrelated comparison.
[[nodiscard]] AlVal xa_vlin_union_occs(auto slots, auto p, auto acc) {
  if (al_is_null(slots)) {
    return acc;
  } else {
    return xa_vlin_union_occs(
      al_tail(slots),
      p,
      al_cons(al_list(p, al_head(slots), true, al_sym("union")), acc)
    );
  }
}

/// Validates all variables before dead function elimination, with the declared type in diagnostics.
[[nodiscard]] AlVal xa_vlin_chk_anchored(auto slots, auto tbl, auto raw) {
  if (al_is_null(slots)) {
    return true;
  } else {
    (void)(xa_vlin_chk_anchor_names(al_nth(int64_t{2}, al_head(slots)), tbl, raw));
    return xa_vlin_chk_anchored(al_tail(slots), tbl, raw);
  }
}

/// Verifies each variable in one signature length has a guaranteed-present anchor.
[[nodiscard]] AlVal xa_vlin_chk_anchor_names(auto terms, auto tbl, auto raw) {
  if (al_is_null(terms)) {
    return true;
  } else {
    const auto v = al_head(al_head(terms));
    if (al_truthy(xa_avl_get(v, tbl))) {
      return xa_vlin_chk_anchor_names(al_tail(terms), tbl, raw);
    } else {
      throw std::runtime_error(al_str(al_cat("Type error: length parameter ", al_cat(v, al_cat(" in ", al_cat(xa_std_format_sexp(raw), al_cat(" has no guaranteed-present anchor; give some non-nullable parameter the length ", v)))))));
    }
  }
}

/// Walks the parameter list with raw syntax for any missing-anchor diagnostic.
[[nodiscard]] AlVal xa_vlin_chk_param_anchors(auto pts, auto rawpts, auto tbl) {
  if (al_is_null(pts)) {
    return true;
  } else {
    (void)(xa_vlin_chk_anchored(
      xa_vlin_ptype_slots(al_head(pts)),
      tbl,
      al_if(al_truthy(rawpts), [&]() { return al_head(rawpts); }, [&]() { return al_head(pts); })
    ));
    return xa_vlin_chk_param_anchors(
      al_tail(pts),
      al_if(al_truthy(rawpts), [&]() { return al_tail(rawpts); }, [&]() { return nullptr; }),
      tbl
    );
  }
}

/// Checks the complete declared signature even if a private function is never called.
[[nodiscard]] AlVal xa_vlin_check_signature(auto params, auto pts, auto rtype, auto rawpts, auto rawret) {
  const auto rl = xa_vlin_ptype_slots(rtype);
  if (al_truthy(rl) || al_truthy(xa_vlin_params_p(pts))) {
    const auto rp = xa_air_l_cmod_rev_param_types(params, pts, nullptr, nullptr);
    const auto tbl = xa_vlin_anchor_map(params, pts, xa_vecn_prefix_occs(al_head(rp), al_tail(rp), nullptr));
    (void)(xa_vlin_chk_param_anchors(pts, rawpts, tbl));
    const auto rn = xa_vecn_ptype_sym(rtype);
    if (al_truthy(rn)) {
      return xa_vlin_chk_anchor_names(al_list(al_cons(rn, int64_t{1})), tbl, rawret);
    } else {
      return xa_vlin_chk_anchored(rl, tbl, rawret);
    }
  } else {
    return true;
  }
}

/// Distinguishes direct record fields from nested reads that cannot introduce an anchor.
[[nodiscard]] AlVal xa_vlin_direct_p(auto exp_, auto param) {
  return (al_equal(exp_, param) ||
    (al_is_pair(exp_) &&
      al_eq(al_head(exp_), al_sym("__xa_b_map-get")) &&
      al_equal(al_nth(int64_t{1}, exp_), param)));
}

/// Collects the leftmost guaranteed atomic anchor for each name.
[[nodiscard]] AlVal xa_vlin_atomic_anchors(auto occs, auto p, auto tbl) {
  if (al_is_null(occs)) {
    return tbl;
  } else {
    const auto o = al_head(occs);
    const auto v = al_nth(int64_t{1}, o);
    const auto e = al_nth(int64_t{0}, o);
    return xa_vlin_atomic_anchors(
      al_tail(occs),
      p,
      [&]() -> AlVal {
        if (al_is_str(v) &&
          al_is_null(al_nth(int64_t{2}, o)) &&
          al_truthy(xa_vlin_direct_p(e, p)) &&
          al_is_null(xa_avl_get(v, tbl))) {
          return xa_avl_put(v, al_list(al_list(al_sym("__xa_b_len"), e), nullptr, nullptr), tbl);
        } else {
          return tbl;
        }
      }()
    );
  }
}

/// Counts occurrences in the other parameters, excluding the potential self-anchor.
[[nodiscard]] AlVal xa_vlin_mentioned_p(auto v, auto occs) {
  if (al_is_null(occs)) {
    return nullptr;
  } else {
    const auto x = al_nth(int64_t{1}, al_head(occs));
    return al_or(
      al_equal(v, x),
      [&]() -> AlVal {
        return al_or(
          al_and(xa_vlin_p(x), [&]() -> AlVal { return al_assoc(v, al_nth(int64_t{2}, x)); }),
          [&]() -> AlVal {
            return xa_vlin_mentioned_p(v, al_tail(occs));
          }
        );
      }
    );
  }
}

/// Installs a self-anchor only for a sole positive multiple of a single name.
[[nodiscard]] AlVal xa_vlin_self_anchor(auto o, auto os, auto tbl) {
  const auto x = al_nth(int64_t{1}, o);
  const auto ts = al_if(al_truthy(xa_vlin_p(x)), [&]() { return al_nth(int64_t{2}, x); }, [&]() { return nullptr; });
  if (al_is_pair(ts) &&
    al_is_null(al_tail(ts)) &&
    al_is_null(al_nth(int64_t{2}, o)) &&
    (al_tail(al_head(ts)) > int64_t{0}) &&
    al_is_null(xa_avl_get(al_head(al_head(ts)), tbl)) &&
    al_is_null(xa_vlin_mentioned_p(al_head(al_head(ts)), os))) {
    const auto v = al_head(al_head(ts));
    const auto k = al_tail(al_head(ts));
    const auto c = al_nth(int64_t{1}, x);
    const auto p = al_nth(int64_t{0}, o);
    const auto n = al_list(al_sym("__xa_b_len"), p);
    const auto d = al_list(al_sym("__xa_b_fx-"), n, c);
    const auto g = al_list(al_sym("__xa_b_fx>="), n, c);
    const auto test = [&]() -> AlVal {
      if (al_equal(k, int64_t{1})) {
        return g;
      } else {
        return al_list(
          al_sym("and"),
          g,
          al_list(al_sym("__xa_b_fx="), al_list(al_sym("__xa_b_fxmod"), d, k), int64_t{0})
        );
      }
    }();
    const auto value = al_if(al_equal(k, int64_t{1}), [&]() { return d; }, [&]() { return al_list(al_sym("__xa_b_fx/"), d, k); });
    return xa_avl_put(v, al_list(value, p, test), tbl);
  } else {
    return tbl;
  }
}

/// Scans the full signature for required atomic anchors before considering self-anchors.
[[nodiscard]] AlVal xa_vlin_anchor_atoms(auto params, auto pts, auto tbl) {
  if (al_is_null(params) || al_is_null(pts)) {
    return tbl;
  } else {
    return xa_vlin_anchor_atoms(
      al_tail(params),
      al_tail(pts),
      xa_vlin_atomic_anchors(
        xa_vecn_occs_of(al_head(params), al_head(pts)),
        al_head(params),
        tbl
      )
    );
  }
}

/// Looks for self-anchors in source order and excludes every other signature occurrence.
[[nodiscard]] AlVal xa_vlin_anchor_selves(auto os, auto before, auto tbl) {
  if (al_is_null(os)) {
    return tbl;
  } else {
    const auto o = al_head(os);
    const auto tbl1 = al_if(al_truthy(xa_vlin_p(al_nth(int64_t{1}, o))), [&]() { return xa_vlin_self_anchor(o, xa_append_fast(before, al_tail(os)), tbl); }, [&]() { return tbl; });
    return xa_vlin_anchor_selves(al_tail(os), al_cons(o, before), tbl1);
  }
}

/// Maps each established length name to (value, self-anchor parameter, prerequisite guard).
[[nodiscard]] AlVal xa_vlin_anchor_map(auto params, auto pts, auto os) {
  return xa_vlin_anchor_selves(os, nullptr, xa_vlin_anchor_atoms(params, pts, nullptr));
}

/// Reports C3 rather than letting any nullable or missing parameter fabricate a length.
[[nodiscard]] AlVal xa_vlin_anchor_value(auto v, auto tbl, auto x) {
  const auto entry = xa_avl_get(v, tbl);
  if (al_truthy(entry)) {
    return al_nth(int64_t{1}, entry);
  } else {
    throw std::runtime_error(al_str(al_cat("Type error: length parameter ", al_cat(v, al_cat(" in ", al_cat(xa_vlin_fmt_user(x), al_cat(" has no guaranteed-present anchor; give some non-nullable parameter the length ", v)))))));
  }
}

/// Expands each product with exact integer arithmetic, never wrapping fixnum multiplication.
[[nodiscard]] AlVal xa_vlin_guard_terms(auto ts, auto tbl, auto x, auto acc) {
  if (al_is_null(ts)) {
    return al_reverse(acc);
  } else {
    const auto it = al_head(ts);
    const auto v = xa_vlin_anchor_value(al_head(it), tbl, x);
    const auto k = al_tail(it);
    return xa_vlin_guard_terms(
      al_tail(ts),
      tbl,
      x,
      al_cons(al_if(al_equal(k, int64_t{1}), [&]() { return v; }, [&]() { return al_list(al_sym("__xa_b_*"), k, v); }), acc)
    );
  }
}

/// Builds binary exact addition so the lowering can recognize every runtime relation.
[[nodiscard]] AlVal xa_vlin_guard_sum(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_vlin_guard_sum(
      al_tail(xs),
      al_if(al_equal(acc, int64_t{0}), [&]() { return al_head(xs); }, [&]() { return al_list(al_sym("__xa_b_+"), acc, al_head(xs)); })
    );
  }
}

/// Substitutes the established anchors into a canonical runtime length relation.
[[nodiscard]] AlVal xa_vlin_guard_expr(auto x, auto tbl) {
  const auto w = xa_vlin_parts(x);
  return xa_vlin_guard_sum(
    xa_vlin_guard_terms(al_nth(int64_t{1}, w), tbl, x, nullptr),
    al_head(w)
  );
}

/// Finds the prerequisite of a self-anchor, if this occurrence introduced one.
[[nodiscard]] AlVal xa_vlin_self_guard(auto o, auto tbl) {
  const auto x = al_nth(int64_t{1}, o);
  const auto ts = al_if(al_truthy(xa_vlin_p(x)), [&]() { return al_nth(int64_t{2}, x); }, [&]() { return nullptr; });
  const auto ent = al_if((al_truthy(ts) && al_is_null(al_tail(ts))), [&]() { return xa_avl_get(al_head(al_head(ts)), tbl); }, [&]() { return nullptr; });
  if (al_truthy(ent) && al_equal(al_nth(int64_t{2}, ent), al_nth(int64_t{0}, o))) {
    return al_nth(int64_t{3}, ent);
  } else {
    return nullptr;
  }
}

/// Keeps bounds comparisons behind their vector kind and any nullable presence check.
[[nodiscard]] AlVal xa_vlin_param_relation(auto o, auto tbl) {
  const auto p = al_nth(int64_t{0}, o);
  const auto x = al_nth(int64_t{1}, o);
  const auto e = xa_vlin_guard_expr(x, tbl);
  const auto eqg = al_list(al_sym("__xa_b_="), al_list(al_sym("__xa_b_len"), p), e);
  const auto g = al_if(al_truthy(al_nth(int64_t{2}, o)), [&]() { return al_list(al_sym("or"), al_list(al_sym("__xa_b_null"), p), eqg); }, [&]() { return eqg; });
  if (al_truthy(xa_vlin_nonneg_syn_p(x))) {
    return g;
  } else {
    return al_list(al_sym("and"), al_list(al_sym("__xa_b_>="), e, int64_t{0}), g);
  }
}

/// Adds return-only non-negativity after validating that all its variables are anchored.
[[nodiscard]] AlVal xa_vlin_return_pre(auto x, auto tbl) {
  if (al_is_null(x)) {
    return nullptr;
  } else {
    const auto e = xa_vlin_guard_expr(x, tbl);
    if (al_truthy(xa_vlin_nonneg_syn_p(x))) {
      return nullptr;
    } else {
      return al_list(al_sym("__xa_b_>="), e, int64_t{0});
    }
  }
}

/// Accumulates the two phases separately so source parameter order cannot affect anchors.
[[nodiscard]] AlVal xa_vlin_param_guards(auto os, auto tbl, auto as, auto rs) {
  if (al_is_null(os)) {
    return al_cons(al_reverse(as), al_reverse(rs));
  } else {
    const auto o = al_head(os);
    const auto x = al_nth(int64_t{1}, o);
    const auto s = xa_vlin_self_guard(o, tbl);
    if (al_truthy(s)) {
      return xa_vlin_param_guards(al_tail(os), tbl, al_cons(s, as), rs);
    } else if (al_eq(xa_nth_safe(int64_t{3}, o), al_sym("union"))) {
      return xa_vlin_param_guards(al_tail(os), tbl, as, rs);
    } else if (al_truthy(xa_vlin_p(x))) {
      return xa_vlin_param_guards(al_tail(os), tbl, as, al_cons(xa_vlin_param_relation(o, tbl), rs));
    } else {
      return xa_vlin_param_guards(al_tail(os), tbl, as, rs);
    }
  }
}

/// Wraps a phase's checks around the body without evaluating it on failure.
[[nodiscard]] AlVal xa_vlin_wrap_check(auto gs, auto body) {
  const auto g = xa_vecn_conj_list(gs);
  if (al_is_null(g)) {
    return body;
  } else {
    return al_list(
      al_list(
        al_sym("if"),
        g,
        xa_air_l_cmod_body_expr(body),
        sexp(al_sym("__xa_b_error"), "Runtime type error\n")
      )
    );
  }
}

/// Tests whether any normalized parameter type carries a compound length.
[[nodiscard]] AlVal xa_vlin_params_p(auto pts) {
  return al_and(
    pts,
    [&]() -> AlVal {
      return al_or(
        xa_vlin_ptype_slots(al_head(pts)),
        [&]() -> AlVal {
          return xa_vlin_params_p(al_tail(pts));
        }
      );
    }
  );
}

/// Guards a union alternative's kind before reading a vector length for that alternative.
[[nodiscard]] AlVal xa_vlin_union_guards(auto p, auto ms, auto tbl, auto captures, auto cmod, auto acc) {
  if (al_is_null(ms)) {
    return al_reverse(acc);
  } else {
    const auto m = al_head(ms);
    const auto x = xa_vlin_ptype_lin(m);
    const auto g = xa_air_l_cmod_member_guard_expr(p, m, cmod);
    if (al_is_null(g)) {
      return al_list(true);
    } else {
      const auto e = [&]() -> AlVal {
        if (al_is_null(x)) {
          return nullptr;
        } else if (al_truthy(captures)) {
          return al_tail(xa_avl_get(xa_vlin_desc_suffix(x), captures));
        } else {
          return xa_vlin_guard_expr(x, tbl);
        }
      }();
      const auto h = [&]() -> AlVal {
        if (al_is_null(e)) {
          return g;
        } else {
          return al_list(
            al_sym("and"),
            g,
            al_list(al_sym("__xa_b_="), al_list(al_sym("__xa_b_len"), p), e)
          );
        }
      }();
      return xa_vlin_union_guards(p, al_tail(ms), tbl, captures, cmod, al_cons(h, acc));
    }
  }
}

/// Retains nullable short-circuiting and the normal union member order.
[[nodiscard]] AlVal xa_vlin_union_guard(auto p, auto pt, auto tbl, auto captures, auto cmod) {
  const auto fl = xa_air_l_ty_flatten(pt);
  const auto gs = xa_vlin_union_guards(p, al_tail(fl), tbl, captures, cmod, nullptr);
  return al_cons(al_sym("or"), al_if(al_truthy(al_head(fl)), [&]() { return al_cons(al_list(al_sym("__xa_b_null"), p), gs); }, [&]() { return gs; }));
}

/// Builds the entry checks for compound lengths nested in guarded union alternatives.
[[nodiscard]] AlVal xa_vlin_union_param_guards(auto ps, auto pts, auto tbl, auto cmod, auto acc) {
  if (al_is_null(ps) || al_is_null(pts)) {
    return al_reverse(acc);
  } else {
    const auto pt = al_head(pts);
    const auto xs = al_if(al_truthy(xa_vlin_ptype_union_p(pt)), [&]() { return xa_vlin_ptype_slots(pt); }, [&]() { return nullptr; });
    return xa_vlin_union_param_guards(
      al_tail(ps),
      al_tail(pts),
      tbl,
      cmod,
      al_if(al_truthy(xs), [&]() { return al_cons(xa_vlin_union_guard(al_head(ps), pt, tbl, nullptr, cmod), xa_append_fast(al_reverse(xa_vlin_return_pres(xs, tbl, nullptr)), acc)); }, [&]() { return acc; })
    );
  }
}

/// Builds a non-negative precondition for each required return length.
[[nodiscard]] AlVal xa_vlin_return_pres(auto xs, auto tbl, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto g = xa_vlin_return_pre(al_head(xs), tbl);
    return xa_vlin_return_pres(
      al_tail(xs),
      tbl,
      al_if(al_truthy(g), [&]() { return al_cons(g, acc); }, [&]() { return acc; })
    );
  }
}

/// Wraps a whole mixed signature in kind, anchor and relational checks, in that order.
[[nodiscard]] AlVal xa_vlin_wrap_param_guards(auto rparams, auto rptypes, auto body, auto cmod, auto rtype) {
  const auto rl = xa_vlin_ptype_slots(rtype);
  if (!(al_truthy(rl) || al_truthy(xa_vlin_params_p(rptypes)))) {
    return xa_air_l_cmod_wrap_param_guards_rev(rparams, rptypes, body, cmod);
  } else {
    const auto ps = al_reverse(rparams);
    const auto pts = al_reverse(rptypes);
    const auto os = xa_vecn_prefix_occs(rparams, rptypes, nullptr);
    const auto tbl = xa_vlin_anchor_map(ps, pts, os);
    const auto phases = xa_vlin_param_guards(os, tbl, nullptr, nullptr);
    const auto unions = xa_vlin_union_param_guards(ps, pts, tbl, cmod, nullptr);
    const auto relations = xa_append_fast(
      al_tail(phases),
      xa_append_fast(unions, xa_vlin_return_pres(rl, tbl, nullptr))
    );
    return xa_air_l_cmod_wrap_param_guards_rev(
      rparams,
      rptypes,
      xa_vlin_wrap_check(al_head(phases), xa_vlin_wrap_check(relations, body)),
      cmod
    );
  }
}

/// Snapshots the expected lengths once before any union-returning body can rebind its arguments.
[[nodiscard]] AlVal xa_vlin_union_captures(auto xs, auto tbl, auto gid, auto bindings, auto captures) {
  if (al_is_null(xs)) {
    return al_cons(al_reverse(bindings), captures);
  } else {
    const auto x = al_head(xs);
    const auto key = xa_vlin_desc_suffix(x);
    const auto sym = al_sym(al_cat("__xa_vlin_expected_", al_str(gid)));
    return xa_vlin_union_captures(
      al_tail(xs),
      tbl,
      (gid + int64_t{1}),
      al_cons(al_list(sym, xa_vlin_guard_expr(x, tbl)), bindings),
      xa_avl_put(key, sym, captures)
    );
  }
}

/// Enforces a compound length on the chosen return alternative, keeping the value single-evaluated.
[[nodiscard]] AlVal xa_vlin_wrap_ret_union(auto body, auto rtype, auto params, auto pts, auto cmod) {
  const auto xs = al_if(al_truthy(xa_vlin_ptype_union_p(rtype)), [&]() { return xa_vlin_ptype_slots(rtype); }, [&]() { return nullptr; });
  if (al_is_null(xs)) {
    return body;
  } else {
    const auto rp = xa_air_l_cmod_rev_param_types(params, pts, nullptr, nullptr);
    const auto tbl = xa_vlin_anchor_map(params, pts, xa_vecn_prefix_occs(al_head(rp), al_tail(rp), nullptr));
    const auto lns = xa_vlin_union_captures(xs, tbl, int64_t{0}, nullptr, nullptr);
    const auto guard = xa_vlin_union_guard(al_sym("__air_ret"), rtype, tbl, al_tail(lns), cmod);
    return al_list(
      al_list(
        al_sym("let"),
        al_head(lns),
        al_list(
          al_sym("let"),
          al_list(al_list(al_sym("__air_ret"), xa_air_l_cmod_body_expr(body))),
          al_list(
            al_sym("if"),
            guard,
            al_sym("__air_ret"),
            sexp(al_sym("__xa_b_error"), "Runtime type error\n")
          )
        )
      )
    );
  }
}

/// Finds the expected return length even when its atomic name was introduced by a self-anchor.
[[nodiscard]] AlVal xa_vlin_ret_expected(auto rtype, auto params, auto pts) {
  const auto rl = xa_vlin_ptype_lin(rtype);
  const auto rn = xa_vecn_ptype_sym(rtype);
  if (al_truthy(rl) || (al_truthy(rn) && al_truthy(xa_vlin_params_p(pts)))) {
    const auto rp = xa_air_l_cmod_rev_param_types(params, pts, nullptr, nullptr);
    const auto tbl = xa_vlin_anchor_map(params, pts, xa_vecn_prefix_occs(al_head(rp), al_tail(rp), nullptr));
    const auto ent = al_if(al_truthy(rn), [&]() { return xa_avl_get(rn, tbl); }, [&]() { return nullptr; });
    if (al_truthy(rl)) {
      return xa_vlin_guard_expr(rl, tbl);
    } else if (al_truthy(ent)) {
      return al_nth(int64_t{1}, ent);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Captures the expected return length before the body could rebind an input parameter.
[[nodiscard]] AlVal xa_vlin_wrap_ret_expected(auto body, auto rtype, auto expected) {
  const auto pt = al_if(al_truthy(xa_vecn_ptype_opt_p(rtype)), [&]() { return al_sub(rtype, int64_t{4}, al_len(rtype)); }, [&]() { return rtype; });
  const auto kind = xa_typ_vecn_kind(pt);
  const auto kguard = al_if(al_equal(kind, "vec"), [&]() { return sexp(al_sym("__xa_plain_vec_p"), al_sym("__air_ret")); }, [&]() { return al_list(al_sym(al_cat("__xa_b_", al_cat(kind, "p"))), al_sym("__air_ret")); });
  const auto g0 = al_list(
    al_sym("and"),
    kguard,
    sexp(
      al_sym("__xa_b_="),
      sexp(al_sym("__xa_b_len"), al_sym("__air_ret")),
      al_sym("__xa_vlin_expected")
    )
  );
  const auto g = al_if(al_truthy(xa_vecn_ptype_opt_p(rtype)), [&]() { return al_list(al_sym("or"), sexp(al_sym("__xa_b_null"), al_sym("__air_ret")), g0); }, [&]() { return g0; });
  return al_list(
    al_list(
      al_sym("let"),
      al_list(al_list(al_sym("__xa_vlin_expected"), expected)),
      al_list(
        al_sym("let"),
        al_list(al_list(al_sym("__air_ret"), xa_air_l_cmod_body_expr(body))),
        al_list(
          al_sym("if"),
          g,
          al_sym("__air_ret"),
          sexp(al_sym("__xa_b_error"), "Runtime type error\n")
        )
      )
    )
  );
}

/// Maps a vector family name to its heap header subtag, or nil for non-vector kinds.
[[nodiscard]] AlVal xa_vlin_sv_kind_subtag(auto k) {
  if (al_equal(k, "f64-vec")) {
    return int64_t{56};
  } else if (al_equal(k, "i64-vec")) {
    return int64_t{136};
  } else if (al_equal(k, "f32-vec")) {
    return int64_t{88};
  } else if (al_equal(k, "i32-vec")) {
    return int64_t{184};
  } else if (al_equal(k, "u8-vec")) {
    return int64_t{248};
  } else if (al_equal(k, "vec")) {
    return int64_t{104};
  } else {
    return nullptr;
  }
}

/// Maps a vector family header subtag back to its AIR kind name, or nil.
[[nodiscard]] AlVal xa_vlin_sv_subtag_kind(auto sub) {
  if (sub == int64_t{56}) {
    return "f64-vec";
  } else if (sub == int64_t{136}) {
    return "i64-vec";
  } else if (sub == int64_t{88}) {
    return "f32-vec";
  } else if (sub == int64_t{184}) {
    return "i32-vec";
  } else if (sub == int64_t{248}) {
    return "u8-vec";
  } else if (sub == int64_t{104}) {
    return "vec";
  } else {
    return nullptr;
  }
}

/// Returns the byte stride per lane for a vector family header subtag.
[[nodiscard]] AlVal xa_vlin_sv_subtag_stride(auto sub) {
  if ((sub == int64_t{56}) || (sub == int64_t{136}) || (sub == int64_t{104})) {
    return int64_t{8};
  } else if ((sub == int64_t{88}) || (sub == int64_t{184})) {
    return int64_t{4};
  } else {
    return int64_t{1};
  }
}

/// Returns the runtime maximum element count enforced by vec-append/vec-sub for subtag `sub`.
[[nodiscard]] AlVal xa_vlin_sv_max_len(auto sub) {
  if ((sub == int64_t{56}) || (sub == int64_t{136}) || (sub == int64_t{104})) {
    return int64_t{33554432};
  } else if ((sub == int64_t{88}) || (sub == int64_t{184})) {
    return int64_t{134217724};
  } else {
    return int64_t{268435456};
  }
}

/// Maps a `rt_b_*_vec_make` constructor routine to its vector family subtag, or nil.
[[nodiscard]] AlVal xa_vlin_sv_make_subtag(auto rtn) {
  if (al_equal(rtn, "rt_b_f64_vec_make")) {
    return int64_t{56};
  } else if (al_equal(rtn, "rt_b_i64_vec_make")) {
    return int64_t{136};
  } else if (al_equal(rtn, "rt_b_f32_vec_make")) {
    return int64_t{88};
  } else if (al_equal(rtn, "rt_b_i32_vec_make")) {
    return int64_t{184};
  } else if (al_equal(rtn, "rt_b_u8_vec_make")) {
    return int64_t{248};
  } else if (al_equal(rtn, "rt_b_vec_make")) {
    return int64_t{104};
  } else {
    return nullptr;
  }
}

/// Maps a `rt_{b,fbip}_*_vec_set` updater routine to its vector family subtag, or nil.
[[nodiscard]] AlVal xa_vlin_sv_set_subtag(auto rtn) {
  if (al_equal(rtn, "rt_b_f64_vec_set") || al_equal(rtn, "rt_fbip_f64_vec_set")) {
    return int64_t{56};
  } else if (al_equal(rtn, "rt_b_i64_vec_set") ||
    al_equal(rtn, "rt_fbip_i64_vec_set") ||
    al_equal(rtn, "rt_b_i64_vec_jpeg_fdct8x8") ||
    al_equal(rtn, "rt_fbip_i64_vec_jpeg_fdct8x8")) {
    return int64_t{136};
  } else if (al_equal(rtn, "rt_b_f32_vec_set") || al_equal(rtn, "rt_fbip_f32_vec_set")) {
    return int64_t{88};
  } else if (al_equal(rtn, "rt_b_i32_vec_set") ||
    al_equal(rtn, "rt_fbip_i32_vec_set") ||
    al_equal(rtn, "rt_b_u8_vec_resample_h") ||
    al_equal(rtn, "rt_fbip_u8_vec_resample_h") ||
    al_equal(rtn, "rt_b_i32_vec_argon2_fill_block") ||
    al_equal(rtn, "rt_fbip_i32_vec_argon2_fill_block") ||
    al_equal(rtn, "rt_b_i32_vec_vp8l_xform") ||
    al_equal(rtn, "rt_fbip_i32_vec_vp8l_xform") ||
    al_equal(rtn, "rt_b_i32_vec_jpeg_idct8x8") ||
    al_equal(rtn, "rt_fbip_i32_vec_jpeg_idct8x8")) {
    return int64_t{184};
  } else if (al_equal(rtn, "rt_b_u8_vec_set") ||
    al_equal(rtn, "rt_fbip_u8_vec_set") ||
    al_equal(rtn, "rt_b_u8_vec_set_u16") ||
    al_equal(rtn, "rt_fbip_u8_vec_set_u16") ||
    al_equal(rtn, "rt_b_u8_vec_set_u32") ||
    al_equal(rtn, "rt_fbip_u8_vec_set_u32") ||
    al_equal(rtn, "rt_b_u8_vec_set_u56") ||
    al_equal(rtn, "rt_fbip_u8_vec_set_u56") ||
    al_equal(rtn, "rt_b_u8_vec_copy") ||
    al_equal(rtn, "rt_fbip_u8_vec_copy") ||
    al_equal(rtn, "rt_b_u8_vec_fill") ||
    al_equal(rtn, "rt_fbip_u8_vec_fill") ||
    al_equal(rtn, "rt_b_secret_slot_aead_seal_into") ||
    al_equal(rtn, "rt_fbip_secret_slot_aead_seal_into") ||
    al_equal(rtn, "rt_b_u8_vec_lut256") ||
    al_equal(rtn, "rt_fbip_u8_vec_lut256") ||
    al_equal(rtn, "rt_b_u8_vec_swizzle4") ||
    al_equal(rtn, "rt_fbip_u8_vec_swizzle4") ||
    al_equal(rtn, "rt_b_u8_vec_deinterleave") ||
    al_equal(rtn, "rt_fbip_u8_vec_deinterleave") ||
    al_equal(rtn, "rt_b_u8_vec_interleave") ||
    al_equal(rtn, "rt_fbip_u8_vec_interleave") ||
    al_equal(rtn, "rt_b_u8_vec_macc_u8") ||
    al_equal(rtn, "rt_fbip_u8_vec_macc_u8") ||
    al_equal(rtn, "rt_b_u8_vec_resample_v16") ||
    al_equal(rtn, "rt_fbip_u8_vec_resample_v16") ||
    al_equal(rtn, "rt_b_u8_vec_png_unfilter_row") ||
    al_equal(rtn, "rt_fbip_u8_vec_png_unfilter_row") ||
    (al_is_str(rtn) &&
      (al_string_eq_at(rtn, int64_t{0}, "rt_b_r5_") ||
        al_string_eq_at(rtn, int64_t{0}, "rt_fbip_r5_"))) ||
    al_equal(rtn, "rt_b_u8_vec_vp8_lpf") ||
    al_equal(rtn, "rt_fbip_u8_vec_vp8_lpf")) {
    return int64_t{248};
  } else if (al_equal(rtn, "rt_b_vec_set") || al_equal(rtn, "rt_fbip_vec_set")) {
    return int64_t{104};
  } else {
    return nullptr;
  }
}

/// Returns the lowering state's known-shape map (FBIP slot 2), or nil when absent.
[[nodiscard]] AlVal xa_vlin_sv_km(auto st) {
  return xa_air_l_nth_or_nil(xa_air_l_st_fbip(st), int64_t{2});
}

/// True when lowering runs under `--no-typecheck`, disabling the small-vector fast path completely.
[[nodiscard]] AlVal xa_vlin_sv_notc_p(auto st) {
  const auto km = xa_vlin_sv_km(st);
  return al_and((!al_is_null(km)), [&]() -> AlVal { return xa_sb_has_p(" ?notc", km); });
}

/// Builds the known-shape map key storing an SSA value's proven `(subtag . len)` pair.
[[nodiscard]] AlVal xa_vlin_sv_vs_key(auto v) {
  return al_cat(v, " vs");
}

/// Builds the known-shape map key storing an SSA value's proven constant fixnum value.
[[nodiscard]] AlVal xa_vlin_sv_ci_key(auto v) {
  return al_cat(v, " ci");
}

/// Stores a key-value entry into the lowering state's known-shape map (FBIP slot 2).
[[nodiscard]] AlVal xa_vlin_sv_put_km(auto k, auto val, auto st) {
  const auto km = xa_vlin_sv_km(st);
  return xa_air_l_st_set_fbip_at(
    st,
    int64_t{2},
    xa_sb_put(
      k,
      val,
      al_if(al_is_null(km), [&]() { return AlMap{}; }, [&]() { return km; })
    )
  );
}

/// Looks up the first dominating `(subtag . len)` proof of SSA value `v` in `ps`, returning `(pair-or-nil . st)`.
[[nodiscard]] AlVal xa_vlin_sv_find_vs_loop(auto ps, auto st) {
  if (!al_is_pair(ps)) {
    return al_cons(nullptr, st);
  } else {
    const auto p = al_head(ps);
    const auto dom = al_nth(int64_t{2}, p);
    if (al_is_null(dom)) {
      return al_cons(al_cons(al_nth(int64_t{0}, p), al_nth(int64_t{1}, p)), st);
    } else {
      const auto dr = xa_air_opt_kb_sp_dom_p(nullptr, dom, st);
      if (al_truthy(al_head(dr))) {
        return al_cons(al_cons(al_nth(int64_t{0}, p), al_nth(int64_t{1}, p)), al_tail(dr));
      } else {
        return xa_vlin_sv_find_vs_loop(al_tail(ps), al_tail(dr));
      }
    }
  }
}

/// Looks up the proven `(subtag . len)` pair of SSA value `v`, or nil under `--no-typecheck` or when unproven.
[[nodiscard]] AlVal xa_vlin_sv_get_vs(auto v, auto st) {
  if ((!al_is_str(v)) || al_truthy(xa_vlin_sv_notc_p(st))) {
    return nullptr;
  } else {
    const auto km = xa_vlin_sv_km(st);
    const auto hit = al_if(al_is_null(km), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(xa_vlin_sv_vs_key(v), km); });
    if (!al_is_pair(hit)) {
      return nullptr;
    } else if (al_is_int(al_head(hit))) {
      if (al_is_int(al_tail(hit))) {
        return hit;
      } else {
        return nullptr;
      }
    } else {
      return al_head(xa_vlin_sv_find_vs_loop(hit, st));
    }
  }
}

/// Records a proven `(subtag . len)` pair for SSA value `v` (globally when `dom` is nil, else dominated by block `dom`).
[[nodiscard]] AlVal xa_vlin_sv_put_vs_dom(auto v, auto sub, auto n, auto dom, auto st) {
  if ((!al_is_str(v)) ||
    (!al_is_int(sub)) ||
    (!al_is_int(n)) ||
    al_is_f64(n) ||
    (n < int64_t{0}) ||
    (n > xa_vlin_sv_max_len(sub)) ||
    al_truthy(xa_vlin_sv_notc_p(st))) {
    return st;
  } else if (al_is_null(dom)) {
    return xa_vlin_sv_put_km(xa_vlin_sv_vs_key(v), al_cons(sub, n), st);
  } else {
    const auto km = xa_vlin_sv_km(st);
    const auto k = xa_vlin_sv_vs_key(v);
    const auto old = al_if(al_is_null(km), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(k, km); });
    const auto ent = al_list(sub, n, dom);
    if (al_is_pair(old) && al_is_int(al_head(old))) {
      return st;
    } else {
      return xa_vlin_sv_put_km(k, al_cons(ent, xa_air_opt_kb_sp_take(old, int64_t{7}, nullptr)), st);
    }
  }
}

/// Records a globally proven `(subtag . len)` pair for SSA value `v` when typechecking is active.
[[nodiscard]] AlVal xa_vlin_sv_put_vs(auto v, auto sub, auto n, auto st) {
  return xa_vlin_sv_put_vs_dom(v, sub, n, nullptr, st);
}

/// Records a constant fixnum value for SSA value `v` when typechecking is active.
[[nodiscard]] AlVal xa_vlin_sv_put_ci(auto v, auto n, auto st) {
  if ((!al_is_str(v)) || (!al_is_int(n)) || al_is_f64(n) || al_truthy(xa_vlin_sv_notc_p(st))) {
    return st;
  } else {
    return xa_vlin_sv_put_km(xa_vlin_sv_ci_key(v), n, st);
  }
}

/// Looks up the constant fixnum value recorded for SSA value `v`, or nil when unknown or under `--no-typecheck`.
[[nodiscard]] AlVal xa_vlin_sv_get_ci(auto v, auto st) {
  if ((!al_is_str(v)) || al_truthy(xa_vlin_sv_notc_p(st))) {
    return nullptr;
  } else {
    const auto km = xa_vlin_sv_km(st);
    const auto hit = al_if(al_is_null(km), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(xa_vlin_sv_ci_key(v), km); });
    if (al_is_int(hit) && (!al_is_f64(hit))) {
      return hit;
    } else {
      return nullptr;
    }
  }
}

/// Copies any globally proven `(sub . N)` vector-shape fact from SSA value `v` to its refinement `nv`.
[[nodiscard]] AlVal xa_vlin_sv_copy_vs(auto v, auto nv, auto st) {
  const auto km = xa_vlin_sv_km(st);
  if (al_is_null(km) || (!al_is_str(v)) || (!al_is_str(nv))) {
    return st;
  } else {
    const auto vs = xa_sb_get_val(xa_vlin_sv_vs_key(v), km);
    if (al_is_pair(vs) && al_is_int(al_head(vs))) {
      return xa_air_l_st_set_fbip_at(st, int64_t{2}, xa_sb_put(xa_vlin_sv_vs_key(nv), vs, km));
    } else {
      return st;
    }
  }
}

/// Marks every definition in `defs` with a `'notc` kst sentinel so `--no-typecheck` propagates into every worker.
[[nodiscard]] AlVal xa_vlin_sv_mark_notc_defs(auto defs, auto acc) {
  if (al_is_null(defs)) {
    return al_reverse(acc);
  } else {
    const auto d = al_head(defs);
    const auto d12 = xa_air_l_cw_first_n(d, int64_t{12}, nullptr);
    const auto nd = xa_append_fast(
      xa_air_l_cw_first_n(d12, int64_t{10}, nullptr),
      xa_air_l_cw_append_kst(
        xa_air_l_def_tail(d12, int64_t{10}),
        al_list(al_list(" ?notc", al_sym("notc"), true))
      )
    );
    return xa_vlin_sv_mark_notc_defs(al_tail(defs), al_cons(xa_dws_def_keep(d, nd), acc));
  }
}

/// Strips closed-world metadata from `defs` and attaches the `'notc` sentinel when `--no-typecheck` is set.
[[nodiscard]] AlVal xa_vlin_sv_strip_defs(auto defs, auto cmod) {
  const auto ds = xa_air_l_cw_strip_defs(defs, nullptr);
  if (al_truthy(xa_cmod_no_typecheck_p(cmod))) {
    return xa_vlin_sv_mark_notc_defs(ds, nullptr);
  } else {
    return ds;
  }
}

/// Adds a `'vs` kst entry for a CW-dropped length-indexed typed vector parameter `(S tvec kind N)`.
[[nodiscard]] AlVal xa_vlin_sv_cw_dropped_vs(auto pn, auto g, auto ok, auto acc) {
  if (al_truthy(ok) &&
    al_is_str(pn) &&
    al_truthy(xa_air_l_cw_st_p(g)) &&
    al_eq(al_head(g), al_sym("s")) &&
    al_eq(al_nth(int64_t{1}, g), al_sym("tvec")) &&
    al_is_int(al_nth(int64_t{3}, g))) {
    const auto sub = xa_vlin_sv_kind_subtag(al_nth(int64_t{2}, g));
    if (al_is_int(sub)) {
      return al_cons(al_list(pn, al_sym("vs"), al_cons(sub, al_nth(int64_t{3}, g))), acc);
    } else {
      return acc;
    }
  } else {
    return acc;
  }
}

/// Resolves a predicate head symbol to the exact vector subtag it enforces (never `vecp`, which accepts raw structs).
[[nodiscard]] AlVal xa_vlin_sv_pred_head_subtag(auto hd, auto env, auto fn_sigs) {
  if (!al_is_sym(hd)) {
    return nullptr;
  } else {
    const auto raw = al_str(hd);
    const auto is_alias = xa_bi_alias_p(raw);
    const auto bn = al_if(al_truthy(is_alias), [&]() { return xa_bi_name(raw); }, [&]() { return raw; });
    if (al_equal(raw, "__xa_plain_vec_p")) {
      return int64_t{104};
    } else if ((!al_truthy(is_alias)) && (!(al_truthy(xa_air_l_kw_free_p(raw, env, fn_sigs))))) {
      return nullptr;
    } else if (al_equal(bn, "f64-vecp")) {
      return int64_t{56};
    } else if (al_equal(bn, "i64-vecp")) {
      return int64_t{136};
    } else if (al_equal(bn, "f32-vecp")) {
      return int64_t{88};
    } else if (al_equal(bn, "i32-vecp")) {
      return int64_t{184};
    } else if (al_equal(bn, "u8-vecp")) {
      return int64_t{248};
    } else {
      return nullptr;
    }
  }
}

/// True when `e` is a call reading the exact element count of symbol `p` for vector family `sub`.
[[nodiscard]] AlVal xa_vlin_sv_len_call_p(auto e, auto p, auto sub, auto env, auto fn_sigs) {
  return al_and(
    al_is_pair(e),
    [&]() -> AlVal {
      return al_and(
        xa_air_proper_list_p(e),
        [&]() -> AlVal {
          return al_and(
            (xa_list_len(e) == int64_t{2}),
            [&]() -> AlVal {
              return al_and(
                al_is_sym(al_head(e)),
                [&]() -> AlVal {
                  return al_and(
                    al_eq(al_nth(int64_t{1}, e), p),
                    [&]() -> AlVal {
                      return [&]() -> AlVal {
                        const auto raw = al_str(al_head(e));
                        const auto is_alias = xa_bi_alias_p(raw);
                        const auto bn = al_if(al_truthy(is_alias), [&]() { return xa_bi_name(raw); }, [&]() { return raw; });
                        const auto ks = xa_vlin_sv_subtag_kind(sub);
                        return al_and(
                          al_or(is_alias, [&]() -> AlVal { return xa_air_l_kw_free_p(raw, env, fn_sigs); }),
                          [&]() -> AlVal {
                            return (al_equal(bn, "len") || (al_is_str(ks) && al_equal(bn, al_cat(ks, "-len"))));
                          }
                        );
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
}

/// Extracts constant non-negative length `N` from `(fx= (len p) N)` or `(= (len p) N)` (either operand order).
[[nodiscard]] AlVal xa_vlin_sv_len_eq_n(auto e, auto p, auto sub, auto env, auto fn_sigs) {
  if (!(al_is_pair(e) &&
    al_truthy(xa_air_proper_list_p(e)) &&
    (xa_list_len(e) == int64_t{3}) &&
    al_is_sym(al_head(e)))) {
    return nullptr;
  } else {
    const auto raw = al_str(al_head(e));
    const auto is_alias = xa_bi_alias_p(raw);
    const auto bn = al_if(al_truthy(is_alias), [&]() { return xa_bi_name(raw); }, [&]() { return raw; });
    const auto a1 = al_nth(int64_t{1}, e);
    const auto a2 = al_nth(int64_t{2}, e);
    if ((al_truthy(is_alias) || al_truthy(xa_air_l_kw_free_p(raw, env, fn_sigs))) &&
      (al_equal(bn, "fx=") || al_equal(bn, "="))) {
      if (al_truthy(xa_vlin_sv_len_call_p(a1, p, sub, env, fn_sigs)) &&
        al_is_int(a2) &&
        (!al_is_f64(a2)) &&
        (a2 >= int64_t{0}) &&
        (a2 <= xa_vlin_sv_max_len(sub))) {
        return a2;
      } else if (al_truthy(xa_vlin_sv_len_call_p(a2, p, sub, env, fn_sigs)) &&
        al_is_int(a1) &&
        (!al_is_f64(a1)) &&
        (a1 >= int64_t{0}) &&
        (a1 <= xa_vlin_sv_max_len(sub))) {
        return a1;
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Recognizes an `if` test `(and (PRED p) (fx= (len p) N))` on an immutable local `p`, returning `(pname sub N)` or nil.
[[nodiscard]] AlVal xa_vlin_sv_if_guard(auto tst, auto env, auto fn_sigs, auto st) {
  if (al_truthy(xa_vlin_sv_notc_p(st)) ||
    (!(al_is_pair(tst) &&
      al_truthy(xa_air_proper_list_p(tst)) &&
      (xa_list_len(tst) == int64_t{3}) &&
      al_is_sym(al_head(tst)) &&
      al_equal(al_str(al_head(tst)), "and") &&
      al_truthy(xa_air_l_kw_free_p("and", env, fn_sigs))))) {
    return nullptr;
  } else {
    const auto g1 = al_nth(int64_t{1}, tst);
    const auto g2 = al_nth(int64_t{2}, tst);
    if (!(al_is_pair(g1) &&
      al_truthy(xa_air_proper_list_p(g1)) &&
      (xa_list_len(g1) == int64_t{2}) &&
      al_is_sym(al_nth(int64_t{1}, g1)) &&
      (!(al_is_null(al_nth(int64_t{1}, g1)))) &&
      (!(al_eq(al_nth(int64_t{1}, g1), true))))) {
      return nullptr;
    } else {
      const auto p = al_nth(int64_t{1}, g1);
      const auto pn = al_str(p);
      const auto vh = xa_sb_get_val(pn, env);
      const auto sub = al_if(al_is_str(vh), [&]() { return xa_vlin_sv_pred_head_subtag(al_head(g1), env, fn_sigs); }, [&]() { return nullptr; });
      const auto n = al_if(al_is_int(sub), [&]() { return xa_vlin_sv_len_eq_n(g2, p, sub, env, fn_sigs); }, [&]() { return nullptr; });
      if (al_is_int(n)) {
        return al_list(pn, sub, n);
      } else {
        return nullptr;
      }
    }
  }
}

/// Installs a block-dominated `(sub . N)` proof at the entry of an `if` true branch without emitting extra IR.
[[nodiscard]] AlVal xa_vlin_sv_apply_if_guard(auto vg, auto env, auto st) {
  const auto b = xa_air_l_st_bname(st);
  if (al_is_null(vg) || (!al_is_str(b)) || al_truthy(xa_vlin_sv_notc_p(st))) {
    return al_cons(env, st);
  } else {
    const auto cur_v = xa_sb_get_val(al_nth(int64_t{0}, vg), env);
    if (!al_is_str(cur_v)) {
      return al_cons(env, st);
    } else {
      return al_cons(env, xa_vlin_sv_put_vs_dom(cur_v, al_nth(int64_t{1}, vg), al_nth(int64_t{2}, vg), b, st));
    }
  }
}

/// Notes a proven vector shape from a direct callee's single return-guard descriptor `(tvec kind N)` or `(tup N)`.
[[nodiscard]] AlVal xa_vlin_sv_note_retguard(auto v, auto rg0, auto st) {
  if ((!al_is_str(v)) || (!al_is_pair(rg0)) || al_truthy(xa_vlin_sv_notc_p(st))) {
    return st;
  } else if (al_eq(al_head(rg0), al_sym("tvec")) && al_is_int(al_nth(int64_t{2}, rg0))) {
    return xa_vlin_sv_put_vs(
      v,
      xa_vlin_sv_kind_subtag(al_nth(int64_t{1}, rg0)),
      al_nth(int64_t{2}, rg0),
      st
    );
  } else if (al_eq(al_head(rg0), al_sym("tup")) && al_is_int(al_nth(int64_t{1}, rg0))) {
    return xa_vlin_sv_put_vs(v, int64_t{104}, al_nth(int64_t{1}, rg0), st);
  } else {
    return st;
  }
}

/// Notes proven vector shapes produced by `rt_b_*_vec_make` (constant length) and `rt_{b,fbip}_*_vec_set` (preserved).
[[nodiscard]] AlVal xa_vlin_sv_note_rt_res(auto rt_name, auto vnames, auto res_v, auto st) {
  const auto rlen = (al_is_str(rt_name) ? al_len(rt_name) : int64_t{0});
  if ((rlen < int64_t{12}) ||
    (!al_is_str(res_v)) ||
    al_truthy(xa_vlin_sv_notc_p(st)) ||
    al_is_null(vnames) ||
    (!(al_string_eq_at(rt_name, al_fx_sub(rlen, int64_t{9}), "_vec_make") ||
      al_string_eq_at(rt_name, al_fx_sub(rlen, int64_t{8}), "_vec_set")))) {
    return st;
  } else {
    const auto msub = xa_vlin_sv_make_subtag(rt_name);
    if (al_is_int(msub)) {
      const auto n = xa_vlin_sv_get_ci(al_head(vnames), st);
      if (al_is_int(n) && (n >= int64_t{0}) && (n <= xa_vlin_sv_max_len(msub))) {
        return xa_vlin_sv_put_vs(res_v, msub, n, st);
      } else {
        return st;
      }
    } else {
      const auto ssub = xa_vlin_sv_set_subtag(rt_name);
      if (al_is_int(ssub)) {
        const auto sv = xa_vlin_sv_get_vs(al_head(vnames), st);
        if (al_is_pair(sv) && (al_head(sv) == ssub)) {
          return xa_vlin_sv_put_vs(res_v, ssub, al_tail(sv), st);
        } else {
          return st;
        }
      } else {
        return st;
      }
    }
  }
}

/// Loads boxed `val` elements `[idx, end)` from plain vector SSA `src`, prepending them in reverse onto `acc`.
[[nodiscard]] AlVal xa_vlin_sv_load_val_elems(auto src, auto idx, auto end, auto acc, auto st) {
  if (idx >= end) {
    return al_cons(acc, st);
  } else {
    const auto r = xa_air_l_emit1(
      "ve",
      "val",
      "l.load",
      al_list(
        al_list(al_sym("imm-type"), "val"),
        al_list(al_sym("var"), src),
        al_list(al_sym("imm-i"), al_fx_add(int64_t{11}, al_fx_mul(int64_t{8}, idx)))
      ),
      st
    );
    return xa_vlin_sv_load_val_elems(
      src,
      al_fx_add(idx, int64_t{1}),
      end,
      al_cons(al_list(al_sym("var"), al_head(r)), acc),
      al_tail(r)
    );
  }
}

/// Loads boxed `val` elements across `(src lo hi)` segments and constructs a fresh plain vector via `h.vec.new`.
[[nodiscard]] AlVal xa_vlin_sv_emit_boxed_segs(auto out, auto segs, auto acc, auto st) {
  if (al_is_null(segs)) {
    const auto r = xa_air_l_emit1("vn", "val", "h.vec.new", al_reverse(acc), st);
    return al_cons(al_head(r), xa_vlin_sv_put_vs(al_head(r), int64_t{104}, out, al_tail(r)));
  } else {
    const auto seg = al_head(segs);
    const auto lr = xa_vlin_sv_load_val_elems(
      al_nth(int64_t{0}, seg),
      al_nth(int64_t{1}, seg),
      al_nth(int64_t{2}, seg),
      acc,
      st
    );
    return xa_vlin_sv_emit_boxed_segs(out, al_tail(segs), al_head(lr), al_tail(lr));
  }
}

/// Copies `nbytes` from tagged vector `src` at `src-off` to untagged alloc `p` at `dst-off` using 8/4/1-byte moves.
[[nodiscard]] AlVal xa_vlin_sv_copy_bytes(auto p, auto dst_off, auto src, auto src_off, auto nbytes, auto st) {
  if (nbytes <= int64_t{0}) {
    return st;
  } else if (nbytes >= int64_t{8}) {
    const auto lr = xa_air_l_emit1(
      "vw",
      "i64",
      "l.load",
      al_list(
        al_list(al_sym("imm-type"), "i64"),
        al_list(al_sym("var"), src),
        al_list(al_sym("imm-i"), src_off)
      ),
      st
    );
    const auto st1 = xa_air_l_emit_0(
      "l.store",
      al_list(
        al_list(al_sym("imm-type"), "i64"),
        al_list(al_sym("var"), p),
        al_list(al_sym("imm-i"), dst_off),
        al_list(al_sym("var"), al_head(lr))
      ),
      al_tail(lr)
    );
    return xa_vlin_sv_copy_bytes(
      p,
      al_fx_add(dst_off, int64_t{8}),
      src,
      al_fx_add(src_off, int64_t{8}),
      al_fx_sub(nbytes, int64_t{8}),
      st1
    );
  } else if (nbytes >= int64_t{4}) {
    const auto lr = xa_air_l_emit1(
      "vd",
      "i32",
      "l.load",
      al_list(
        al_list(al_sym("imm-type"), "i32"),
        al_list(al_sym("var"), src),
        al_list(al_sym("imm-i"), src_off)
      ),
      st
    );
    const auto st1 = xa_air_l_emit_0(
      "l.store",
      al_list(
        al_list(al_sym("imm-type"), "i32"),
        al_list(al_sym("var"), p),
        al_list(al_sym("imm-i"), dst_off),
        al_list(al_sym("var"), al_head(lr))
      ),
      al_tail(lr)
    );
    return xa_vlin_sv_copy_bytes(
      p,
      al_fx_add(dst_off, int64_t{4}),
      src,
      al_fx_add(src_off, int64_t{4}),
      al_fx_sub(nbytes, int64_t{4}),
      st1
    );
  } else {
    const auto lr = xa_air_l_emit1(
      "vb",
      "i8",
      "l.load",
      al_list(
        al_list(al_sym("imm-type"), "i8"),
        al_list(al_sym("var"), src),
        al_list(al_sym("imm-i"), src_off)
      ),
      st
    );
    const auto st1 = xa_air_l_emit_0(
      "l.store",
      al_list(
        al_list(al_sym("imm-type"), "i8"),
        al_list(al_sym("var"), p),
        al_list(al_sym("imm-i"), dst_off),
        al_list(al_sym("var"), al_head(lr))
      ),
      al_tail(lr)
    );
    return xa_vlin_sv_copy_bytes(
      p,
      al_fx_add(dst_off, int64_t{1}),
      src,
      al_fx_add(src_off, int64_t{1}),
      al_fx_sub(nbytes, int64_t{1}),
      st1
    );
  }
}

/// Copies packed `(src byte-off nbytes)` segments sequentially into untagged alloc `p` starting at `dst-off`.
[[nodiscard]] AlVal xa_vlin_sv_copy_segs(auto p, auto dst_off, auto segs, auto st) {
  if (al_is_null(segs)) {
    return st;
  } else {
    const auto seg = al_head(segs);
    const auto nb = al_nth(int64_t{2}, seg);
    const auto st1 = xa_vlin_sv_copy_bytes(
      p,
      dst_off,
      al_nth(int64_t{0}, seg),
      al_nth(int64_t{1}, seg),
      nb,
      st
    );
    return xa_vlin_sv_copy_segs(p, al_fx_add(dst_off, nb), al_tail(segs), st1);
  }
}

/// Allocates a packed vector of `(sub . out)`, zeros any trailing padding word, copies `segs`, and tags with `(kind K)`.
[[nodiscard]] AlVal xa_vlin_sv_emit_packed_segs(auto sub, auto out, auto segs, auto st) {
  const auto stride = xa_vlin_sv_subtag_stride(sub);
  const auto kind_str = xa_vlin_sv_subtag_kind(sub);
  const auto rawb = al_fx_add(int64_t{16}, al_fx_mul(out, stride));
  const auto totb = (al_fx_add(rawb, int64_t{7}) & int64_t{-8});
  const auto hdr = al_fx_add(al_fx_mul(totb, int64_t{256}), sub);
  const auto pr = xa_air_l_emit1(
    "vp",
    "ptr",
    "l.alloc",
    al_list(al_list(al_sym("imm-i"), totb), al_list(al_sym("imm-i"), hdr)),
    st
  );
  const auto p = al_head(pr);
  const auto st1 = xa_air_l_emit_0(
    "l.store",
    al_list(
      al_list(al_sym("imm-type"), "i64"),
      al_list(al_sym("var"), p),
      al_list(al_sym("imm-i"), int64_t{8}),
      al_list(al_sym("imm-i"), out)
    ),
    al_tail(pr)
  );
  const auto st2 = [&]() -> AlVal {
    if (rawb < totb) {
      return xa_air_l_emit_0(
        "l.store",
        al_list(
          al_list(al_sym("imm-type"), "i64"),
          al_list(al_sym("var"), p),
          al_list(al_sym("imm-i"), al_fx_sub(totb, int64_t{8})),
          al_list(al_sym("imm-i"), int64_t{0})
        ),
        st1
      );
    } else {
      return st1;
    }
  }();
  const auto st3 = xa_vlin_sv_copy_segs(p, int64_t{16}, segs, st2);
  const auto tr = xa_air_l_emit1_facts(
    "vr",
    "val",
    "l.tag",
    al_list(al_list(al_sym("var"), p), al_list(al_sym("imm-i"), int64_t{5})),
    al_list(al_list("kind", kind_str)),
    st3
  );
  return al_cons(al_head(tr), xa_vlin_sv_put_vs(al_head(tr), sub, out, al_tail(tr)));
}

/// Emits a small constant-length slice `[lo, hi)` of proven vector `(v, sub, n)` when within the inline cap, else nil.
[[nodiscard]] AlVal xa_vlin_sv_try_slice(auto v, auto sub, auto n, auto lo, auto hi, auto st) {
  const auto out = al_if((al_is_int(lo) && al_is_int(hi)), [&]() { return (hi - lo); }, [&]() { return int64_t{-1}; });
  const auto cap = ((sub == int64_t{104}) ? int64_t{12} : int64_t{16});
  if (al_is_int(lo) &&
    al_is_int(hi) &&
    (lo >= int64_t{0}) &&
    (lo <= hi) &&
    (hi <= n) &&
    (out >= int64_t{0}) &&
    (out <= cap)) {
    if (sub == int64_t{104}) {
      return xa_vlin_sv_emit_boxed_segs(out, al_list(al_list(v, lo, hi)), nullptr, st);
    } else {
      const auto stride = xa_vlin_sv_subtag_stride(sub);
      return xa_vlin_sv_emit_packed_segs(
        sub,
        out,
        al_list(al_list(v, al_fx_add(int64_t{11}, al_fx_mul(lo, stride)), al_fx_mul(out, stride))),
        st
      );
    }
  } else {
    return nullptr;
  }
}

/// Attempts inline AIR-H lowering for small constant-length `vec-append`, `vec-sub`, `vec-take`, `vec-drop`, `vec-tail`.
[[nodiscard]] AlVal xa_vlin_sv_try_call_rt(auto rt_name, auto vnames, auto st) {
  if (al_truthy(xa_vlin_sv_notc_p(st)) || al_is_null(vnames)) {
    return nullptr;
  } else if (al_equal(rt_name, "rt_b_vecx_append") && (xa_list_len(vnames) == int64_t{2})) {
    const auto va = al_nth(int64_t{0}, vnames);
    const auto vb = al_nth(int64_t{1}, vnames);
    const auto sa = xa_vlin_sv_get_vs(va, st);
    const auto sb = xa_vlin_sv_get_vs(vb, st);
    if (al_is_pair(sa) &&
      al_is_pair(sb) &&
      (al_head(sa) == al_head(sb)) &&
      (al_fx_add(al_tail(sa), al_tail(sb)) <= int64_t{12})) {
      const auto sub = al_head(sa);
      const auto m = al_tail(sa);
      const auto n = al_tail(sb);
      const auto out = al_fx_add(m, n);
      if (sub == int64_t{104}) {
        return xa_vlin_sv_emit_boxed_segs(
          out,
          al_list(al_list(va, int64_t{0}, m), al_list(vb, int64_t{0}, n)),
          nullptr,
          st
        );
      } else {
        const auto stride = xa_vlin_sv_subtag_stride(sub);
        return xa_vlin_sv_emit_packed_segs(
          sub,
          out,
          al_list(
            al_list(va, int64_t{11}, al_fx_mul(m, stride)),
            al_list(vb, int64_t{11}, al_fx_mul(n, stride))
          ),
          st
        );
      }
    } else {
      return nullptr;
    }
  } else if (al_equal(rt_name, "rt_b_vecx_sub") && (xa_list_len(vnames) == int64_t{3})) {
    const auto sv = xa_vlin_sv_get_vs(al_nth(int64_t{0}, vnames), st);
    if (al_is_pair(sv)) {
      return xa_vlin_sv_try_slice(
        al_nth(int64_t{0}, vnames),
        al_head(sv),
        al_tail(sv),
        xa_vlin_sv_get_ci(al_nth(int64_t{1}, vnames), st),
        xa_vlin_sv_get_ci(al_nth(int64_t{2}, vnames), st),
        st
      );
    } else {
      return nullptr;
    }
  } else if (al_equal(rt_name, "rt_b_vecx_take") && (xa_list_len(vnames) == int64_t{2})) {
    const auto sv = xa_vlin_sv_get_vs(al_nth(int64_t{0}, vnames), st);
    if (al_is_pair(sv)) {
      return xa_vlin_sv_try_slice(
        al_nth(int64_t{0}, vnames),
        al_head(sv),
        al_tail(sv),
        int64_t{0},
        xa_vlin_sv_get_ci(al_nth(int64_t{1}, vnames), st),
        st
      );
    } else {
      return nullptr;
    }
  } else if (al_equal(rt_name, "rt_b_vecx_drop") && (xa_list_len(vnames) == int64_t{2})) {
    const auto sv = xa_vlin_sv_get_vs(al_nth(int64_t{0}, vnames), st);
    if (al_is_pair(sv)) {
      return xa_vlin_sv_try_slice(
        al_nth(int64_t{0}, vnames),
        al_head(sv),
        al_tail(sv),
        xa_vlin_sv_get_ci(al_nth(int64_t{1}, vnames), st),
        al_tail(sv),
        st
      );
    } else {
      return nullptr;
    }
  } else if (al_equal(rt_name, "rt_b_vecx_tail") && (xa_list_len(vnames) == int64_t{1})) {
    const auto sv = xa_vlin_sv_get_vs(al_nth(int64_t{0}, vnames), st);
    if (al_is_pair(sv)) {
      return xa_vlin_sv_try_slice(
        al_nth(int64_t{0}, vnames),
        al_head(sv),
        al_tail(sv),
        int64_t{1},
        al_tail(sv),
        st
      );
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Builds a closed-world frame `'vop` for constant-length vector append/slice builtins, or nil for other builtins.
[[nodiscard]] AlVal xa_vlin_sv_cw_frame(auto bn, auto args, auto argc) {
  if (al_equal(bn, "vec-append") && (argc == int64_t{2})) {
    return al_list(al_sym("vop"), al_sym("append"), int64_t{0}, int64_t{0}, int64_t{2});
  } else if (al_equal(bn, "vec-tail") && (argc == int64_t{1})) {
    return al_list(al_sym("vop"), al_sym("tail"), int64_t{1}, int64_t{0}, int64_t{1});
  } else if (al_equal(bn, "vec-sub") &&
    (argc == int64_t{3}) &&
    al_is_int(al_nth(int64_t{1}, args)) &&
    (!(al_is_f64(al_nth(int64_t{1}, args)))) &&
    al_is_int(al_nth(int64_t{2}, args)) &&
    (!(al_is_f64(al_nth(int64_t{2}, args))))) {
    return al_list(
      al_sym("vop"),
      al_sym("sub"),
      al_nth(int64_t{1}, args),
      al_nth(int64_t{2}, args),
      int64_t{3}
    );
  } else if (al_equal(bn, "vec-take") &&
    (argc == int64_t{2}) &&
    al_is_int(al_nth(int64_t{1}, args)) &&
    (!(al_is_f64(al_nth(int64_t{1}, args))))) {
    return al_list(al_sym("vop"), al_sym("take"), int64_t{0}, al_nth(int64_t{1}, args), int64_t{2});
  } else if (al_equal(bn, "vec-drop") &&
    (argc == int64_t{2}) &&
    al_is_int(al_nth(int64_t{1}, args)) &&
    (!(al_is_f64(al_nth(int64_t{1}, args))))) {
    return al_list(al_sym("vop"), al_sym("drop"), al_nth(int64_t{1}, args), int64_t{0}, int64_t{2});
  } else {
    return nullptr;
  }
}

/// Extracts `(air-kind . N)` from a closed-world fixed-length vector kind `(S tvec k N)` or plain-vec kind, else nil.
[[nodiscard]] AlVal xa_vlin_sv_cw_vec_shape(auto k) {
  if (al_truthy(xa_air_l_cw_st_p(k)) &&
    al_eq(al_head(k), al_sym("s")) &&
    al_eq(al_nth(int64_t{1}, k), al_sym("tvec")) &&
    al_is_int(al_nth(int64_t{3}, k))) {
    return al_cons(al_nth(int64_t{2}, k), al_nth(int64_t{3}, k));
  } else {
    const auto pl = xa_air_l_cw_st_plain_len(k);
    if (al_is_int(pl)) {
      return al_cons("vec", pl);
    } else {
      return nullptr;
    }
  }
}

/// Builds a closed-world fixed-length vector kind `(S tvec k N)` or `(S tup N)` for valid length `n`, else `'none`.
[[nodiscard]] AlVal xa_vlin_sv_cw_mk_kind(auto k, auto n) {
  const auto sub = xa_vlin_sv_kind_subtag(k);
  if (al_is_null(sub) || (n < int64_t{0}) || (n > xa_vlin_sv_max_len(sub))) {
    return al_sym("none");
  } else if (al_equal(k, "vec")) {
    return al_list(al_sym("s"), al_sym("tup"), n);
  } else {
    return al_list(al_sym("s"), al_sym("tvec"), k, n);
  }
}

/// Evaluates a `'vop` closed-world frame over kind stack `vs`, preserving exact `(S tvec k N)`/`(S tup N)` shapes.
[[nodiscard]] AlVal xa_vlin_sv_cw_step(auto fr, auto vs, auto ctx) {
  const auto op = al_nth(int64_t{1}, fr);
  const auto a = al_nth(int64_t{2}, fr);
  const auto b = al_nth(int64_t{3}, fr);
  const auto pr = xa_air_l_cw_take(vs, al_nth(int64_t{4}, fr), nullptr);
  const auto ks = xa_air_l_cw_k1_all(al_head(pr), nullptr);
  const auto k0 = al_head(ks);
  const auto s0 = xa_vlin_sv_cw_vec_shape(k0);
  const auto res = [&]() -> AlVal {
    if (al_eq(k0, al_sym("bot"))) {
      return al_sym("bot");
    } else if (al_is_null(s0)) {
      return al_sym("none");
    } else if (al_eq(op, al_sym("append"))) {
      const auto s1 = xa_vlin_sv_cw_vec_shape(al_nth(int64_t{1}, ks));
      if (al_is_pair(s1) && al_equal(al_head(s0), al_head(s1))) {
        return xa_vlin_sv_cw_mk_kind(al_head(s0), (al_tail(s0) + al_tail(s1)));
      } else {
        return al_sym("none");
      }
    } else if (al_eq(op, al_sym("sub"))) {
      if ((a >= int64_t{0}) && (a <= b) && (b <= al_tail(s0))) {
        return xa_vlin_sv_cw_mk_kind(al_head(s0), (b - a));
      } else {
        return al_sym("none");
      }
    } else if (al_eq(op, al_sym("take"))) {
      if ((b >= int64_t{0}) && (b <= al_tail(s0))) {
        return xa_vlin_sv_cw_mk_kind(al_head(s0), b);
      } else {
        return al_sym("none");
      }
    } else if (al_eq(op, al_sym("drop")) || al_eq(op, al_sym("tail"))) {
      if ((a >= int64_t{0}) && (a <= al_tail(s0))) {
        return xa_vlin_sv_cw_mk_kind(al_head(s0), (al_tail(s0) - a));
      } else {
        return al_sym("none");
      }
    } else {
      return al_sym("none");
    }
  }();
  return al_cons(al_cons(res, al_tail(pr)), ctx);
}

