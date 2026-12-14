// [Alien pure view (cpp) | 215 fns, 0 structs | 0 effectful]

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
template <typename X, typename C> inline bool al_member(const X& x, const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    for (const auto& e : xs) { if (al_equal(x, e)) return true; }
    return false;
  } else { (void)x; (void)xs; return false; }
}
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
template <typename C> inline std::string al_string_join(const C& xs, const std::string& sep) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; bool first = true;
    for (const auto& s : xs) { if (!first) out += sep; first = false; out += al_str(s); }
    return out;
  } else { (void)xs; (void)sep; return {}; }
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

[[nodiscard]] bool xal_t18b_eff_arg_list_p(auto xs);
[[nodiscard]] AlVal xal_t18b_eff_flat_list(auto xs, auto em, auto eps, auto acc);
[[nodiscard]] std::string xal_t18b_join_sp(auto xs, std::string acc);
[[nodiscard]] AlVal xal_t18b_syms(auto xs);
[[nodiscard]] AlVal xal_t18b_first_evar_unquoted(auto stk);
[[nodiscard]] bool xal_t18b_method_cap_p(auto x);
[[nodiscard]] AlVal xal_t18b_undecl_in_list(auto xs, auto eps);
[[nodiscard]] AlVal xal_t18b_first_undecl_eff(auto e, auto eps);
[[nodiscard]] AlVal xal_t18b_param_tys(auto ps, auto acc);
[[nodiscard]] AlVal xal_t18b_pol_list(auto xs, bool pos, auto eps, auto pmap);
[[nodiscard]] AlVal xal_t18b_strs(auto xs);
[[nodiscard]] bool xal_t18b_mentions_list_p(auto xs, std::string v, auto assocs);
[[nodiscard]] AlVal xal_t18b_first_unmentioned(auto tps, auto m, auto assocs);
[[nodiscard]] AlVal xal_t18b_first_etrait(auto ts, auto etraits);
[[nodiscard]] AlVal xal_t18b_pad_effs(auto es, int64_t m);
[[nodiscard]] AlVal xal_t18b_first_impure_ep(auto eps, auto effs);
[[nodiscard]] AlVal xal_t18b_first_impure_method(auto ms, auto em);
[[nodiscard]] AlVal xal_t18b_subst_eff_ty_list(auto xs, auto em);
[[nodiscard]] AlVal xal_t18b_missing_method(auto ms, auto defs);
[[nodiscard]] AlVal xal_t18b_mset(auto ms, auto acc);
[[nodiscard]] AlVal xal_t18b_unknown_key(auto ks, auto m);
[[nodiscard]] bool xal_t18b_iep_in_where_p(std::string ep, auto wcs, auto etraits);
[[nodiscard]] bool xal_t18b_eff_mentions_p(auto e, std::string ep);
[[nodiscard]] bool xal_t18b_unify_list(auto ps, auto qs, auto vp, auto vq);
[[nodiscard]] AlVal xal_t18b_inst_pats(auto is, auto acc);
[[nodiscard]] AlVal xal_t18b_pimpl_pats(auto pis, auto acc);
[[nodiscard]] AlVal xal_t18b_first_overlap(auto pats);
[[nodiscard]] AlVal xal_t18b_overlap_with(auto p, auto qs);
[[nodiscard]] AlVal xal_t18b_find_inst_loop(auto is, std::string k);
[[nodiscard]] bool xal_t18b_has_all_other(auto trs, auto ty, auto st);
[[nodiscard]] AlVal xal_t18b_subst_defs(auto ks, auto defs, auto bm, auto em, auto acc);
[[nodiscard]] AlVal xal_t18b_subst_binds(auto ks, auto binds, auto bm, auto acc);
[[nodiscard]] AlVal xal_t18b_demand_insts(auto tns, auto st, auto acc);
[[nodiscard]] AlVal xal_t18b_demand_inst_list(auto is, auto acc);
[[nodiscard]] AlVal xal_t18b_subterms(auto stk, auto acc);
[[nodiscard]] AlVal xal_t18b_add_ty(auto ty, auto acc);
[[nodiscard]] bool xal_t18b_ty_mem(std::string k, auto tys);
[[nodiscard]] int64_t xal_t18b_inst_count(auto tns, auto st, int64_t n);
[[nodiscard]] AlVal xal_t18b_inst_round(auto tns, auto dem, auto st);
[[nodiscard]] AlVal xal_t18b_inst_pimpls(auto pis, auto dem, auto st);
[[nodiscard]] AlVal xal_t18b_pimpl_cands(auto pats, auto vars, auto dem);
[[nodiscard]] AlVal xal_t18b_pos_cands(auto p, auto vars, auto dem, auto acc);
[[nodiscard]] AlVal xal_t18b_cross(auto xs, auto rest, auto acc);
[[nodiscard]] AlVal xal_t18b_cons_each(auto x, auto ts, auto acc);
[[nodiscard]] AlVal xal_t18b_inst_tuples(auto pi, auto tuples, auto st);
[[nodiscard]] AlVal xal_t18b_serve_loop(auto pis, auto tup, auto st);
[[nodiscard]] AlVal xal_t18b_split_where(auto xs, auto acc);
[[nodiscard]] AlVal xal_t18b_split_gen_pre(auto ps, std::string g, auto tvs, auto eps, auto cs);
[[nodiscard]] AlVal xal_t18b_shorthand_cs(auto trs, auto v, auto cs);
[[nodiscard]] AlVal xal_t18b_solve_one(auto c, auto tvars, auto geps, auto sols, auto st, auto acc);
[[nodiscard]] AlVal xal_t18b_ext_sol(auto c, auto tvars, auto geps, auto sol, auto st);
[[nodiscard]] AlVal xal_t18b_ext_etrait(auto tr, auto targs, auto eargs, auto tvars, auto geps, auto tm, auto em, auto imp, auto is, auto acc);
[[nodiscard]] AlVal xal_t18b_norm_proj(auto ty, auto st);
[[nodiscard]] AlVal xal_t18b_vars_in(auto stk, auto tvars, auto acc);
[[nodiscard]] AlVal xal_t18b_sol_tuple(auto tm, auto cvars);
[[nodiscard]] AlVal xal_t18b_struct_tvs(auto ps, auto acc);
[[nodiscard]] AlVal xal_t18b_struct_acc_sigs(std::string sstr, auto tvs, auto self_ty, auto fs, auto sigs);
[[nodiscard]] bool xal_t18b_has_contract_p(auto xs);
[[nodiscard]] AlVal xal_t18b_add_root_forms(auto ms, auto defs, auto acc);
[[nodiscard]] AlVal xal_t18b_add_root_keys(auto ms, auto reach);
[[nodiscard]] AlVal xal_t18b_mark_seed_defs(auto seeds, auto reach);
[[nodiscard]] std::string xal_t18b_comps(auto tup);
[[nodiscard]] AlVal xal_t18b_first_eff_miss(auto cs, auto geps, auto bm, auto st, std::string g);
[[nodiscard]] AlVal xal_t18b_tw_args(auto xs, auto env, auto st, auto acc, auto tacc);
[[nodiscard]] AlVal xal_t18b_tw_plain(auto e, auto env, auto st);
[[nodiscard]] AlVal xal_t18b_plain_ret(auto hd, auto atys, auto st);
[[nodiscard]] AlVal xal_t18b_tw_call(auto e, auto env, auto want, auto st);
[[nodiscard]] AlVal xal_t18b_find_mrec(auto ms, std::string h);
[[nodiscard]] AlVal xal_t18b_tw_let(auto e, auto env, auto want, auto st);
[[nodiscard]] AlVal xal_t18b_tw_binds(auto bs, auto env, bool seq, auto outer, auto st, auto acc);
[[nodiscard]] AlVal xal_t18b_tw_tails(auto xs, auto env, auto want, auto st, auto acc, auto ty);
[[nodiscard]] AlVal xal_t18b_tw_scoped(auto e, auto env, auto st);
[[nodiscard]] AlVal xal_t18b_tw_arms(auto cls, auto env, bool pat, auto st, auto acc);
[[nodiscard]] AlVal xal_t18b_tw_lambda(auto e, auto env, auto st);
[[nodiscard]] AlVal xal_t18b_tw_ctl(auto e, auto env, auto want, auto st);
[[nodiscard]] AlVal xal_t18b_tw_branches(auto xs, auto env, auto want, auto st, auto acc, auto tys, bool all);
[[nodiscard]] AlVal xal_t18b_tw_cond(auto e, auto env, auto want, auto st);
[[nodiscard]] AlVal xal_t18b_tw_cls(auto cls, auto env, auto want, auto st, auto acc);
[[nodiscard]] AlVal xal_t18b_param_env(auto ps, auto env);
[[nodiscard]] bool xal_t18b_scalar_ty_p(std::string s);
[[nodiscard]] AlVal xal_t18b_scrub_ty_list(auto xs, auto dts);
[[nodiscard]] AlVal xal_t18b_scrub_expr_list(auto xs, auto st, auto dts);
[[nodiscard]] AlVal xal_t18b_emit_inst_list(auto is, auto st, auto acc);
[[nodiscard]] AlVal xal_t18b_emit_inst_methods(auto ms, auto tr, auto inst, auto st, auto acc);
[[nodiscard]] AlVal xal_t18b_bind_assocs(auto as, auto inst, auto bm);
[[nodiscard]] AlVal xal_t18b_emit_gen_sols(auto gr, auto sols, auto st, auto acc);
[[nodiscard]] AlVal xal_t18b_first_impure_sol(auto sols);
[[nodiscard]] int64_t xal_t18b_count_pure_sols(auto sols, int64_t n);
[[nodiscard]] AlVal xal_t18b_unused_pimpl(auto pis, auto is);
[[nodiscard]] bool xal_t18b_pimpl_has_inst_p(auto pi, auto is);
[[nodiscard]] AlVal xal_t18b_pure_insts(auto is, auto acc);
[[nodiscard]] AlVal xal_t18b_unused_default(auto ms, auto is);
[[nodiscard]] bool xal_t18b_inherits_p(std::string m, auto is);
[[nodiscard]] AlVal xal_t18b_chk_inst_list_supers(auto is, auto st);
[[nodiscard]] AlVal xal_t18b_chk_inst_supers(auto ss, auto tr, auto inst, auto st);
[[nodiscard]] bool xal_t18b_super_effs_ok(auto actuals, auto reqs, auto eps, auto varmap);

/// True when symbol `x` is a concrete builtin capability token (`!io`, `!fs`, ..., `!ffi`).
// local
[[nodiscard]] bool xal_t18b_cap_tok_p(auto x) {
  return (al_is_sym(x) &&
    (!al_is_null(x)) &&
    al_truthy([&]() -> AlVal {
      const auto s = al_str(x);
      return al_and(
        (al_len(s) > int64_t{1}),
        [&]() -> AlVal {
          return al_and(
            (al_at_c<0>(s) == int64_t{33}),
            [&]() -> AlVal {
              return xal_cap_name_valid_p(al_string_downcase(al_sub(s, int64_t{1}, al_len(s))));
            }
          );
        }
      );
    }()));
}

/// True when symbol `x` is the explicit empty effect token `!pure`.
// local
[[nodiscard]] bool xal_t18b_pure_tok_p(auto x) {
  return (al_is_sym(x) && (!al_is_null(x)) && al_equal(al_string_downcase(al_str(x)), "!pure"));
}

/// True when `x` is a syntactically valid effect argument: `()`, `!pure`, `!cap`, `!e`, or a list of effect args.
[[nodiscard]] bool xal_t18b_eff_arg_p(auto x) {
  if (al_is_null(x)) {
    return true;
  } else if (al_is_sym(x)) {
    return (xal_t18b_pure_tok_p(x) || xal_t18b_cap_tok_p(x) || al_truthy(xal_eff_var_sym_p(x)));
  } else if (al_is_pair(x) && al_truthy(xal_proper_list_p(x))) {
    return xal_t18b_eff_arg_list_p(x);
  } else {
    return false;
  }
}

/// True when every element of list `xs` is an effect argument.
// local
[[nodiscard]] bool xal_t18b_eff_arg_list_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (xal_t18b_eff_arg_p(al_head(xs))) {
    return xal_t18b_eff_arg_list_p(al_tail(xs));
  } else {
    return false;
  }
}

/// Take the first `n` elements of list `xs`.
// local
[[nodiscard]] AlVal xal_t18b_taken(auto xs, int64_t n) {
  if ((n <= int64_t{0}) || (!al_is_pair(xs))) {
    return nullptr;
  } else {
    return al_cons(al_head(xs), xal_t18b_taken(al_tail(xs), al_fx_sub(n, int64_t{1})));
  }
}

/// Insert string `s` into sorted deduplicated list `xs` in ascending lexicographic order.
// local
[[nodiscard]] AlVal xal_t18b_ins_str(std::string s, auto xs) {
  if (al_is_null(xs)) {
    return al_list(s);
  } else if (al_equal(s, al_head(xs))) {
    return xs;
  } else if (al_truthy(xal_t15_str_lt(s, al_head(xs), int64_t{0}))) {
    return al_cons(s, xs);
  } else {
    return al_cons(al_head(xs), xal_t18b_ins_str(s, al_tail(xs)));
  }
}

/// Sort and deduplicate a list of lowercase effect strings.
// local
[[nodiscard]] AlVal xal_t18b_sort_strs(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xal_t18b_sort_strs(al_tail(xs), xal_t18b_ins_str(al_head(xs), acc));
  }
}

/// Flatten an effect spec under substitution map `em` (`"!e" -> list-of-strs`), allowing symbolic vars in `eps`.
// local
[[nodiscard]] AlVal xal_t18b_eff_flat(auto e, auto em, auto eps, auto acc) {
  if (al_is_null(e)) {
    return al_cons(true, acc);
  } else if (al_is_sym(e)) {
    const auto low = al_string_downcase(al_str(e));
    if (al_equal(low, "!pure")) {
      return al_cons(true, acc);
    } else if (xal_t18b_cap_tok_p(e)) {
      return al_cons(true, al_cons(low, acc));
    } else if (al_truthy(xal_eff_var_sym_p(e)) && al_has(em, low)) {
      return al_cons(true, xal_append_fast(al_get(em, low), acc));
    } else if (al_truthy(xal_eff_var_sym_p(e)) && (!(al_is_null(al_member(low, eps))))) {
      return al_cons(true, al_cons(low, acc));
    } else if (al_truthy(xal_eff_var_sym_p(e))) {
      return al_cons(nullptr, low);
    } else {
      return al_cons(nullptr, low);
    }
  } else if (al_is_pair(e) && al_truthy(xal_proper_list_p(e))) {
    return xal_t18b_eff_flat_list(e, em, eps, acc);
  } else {
    return al_cons(nullptr, al_format_sexp(e));
  }
}

/// Flatten every element of a list effect spec.
// local
[[nodiscard]] AlVal xal_t18b_eff_flat_list(auto xs, auto em, auto eps, auto acc) {
  if (al_is_null(xs)) {
    return al_cons(true, acc);
  } else {
    const auto r = xal_t18b_eff_flat(al_head(xs), em, eps, acc);
    if (al_is_null(al_head(r))) {
      return r;
    } else {
      return xal_t18b_eff_flat_list(al_tail(xs), em, eps, al_tail(r));
    }
  }
}

/// Normalize an effect spec to a sorted deduplicated list of lowercase effect strings (`nil` means `!pure`).
[[nodiscard]] AlVal xal_t18b_eff_norm(auto e, auto em, auto eps) {
  const auto r = xal_t18b_eff_flat(e, em, eps, nullptr);
  if (al_is_null(al_head(r))) {
    return r;
  } else {
    return al_cons(true, xal_t18b_sort_strs(al_tail(r), nullptr));
  }
}

/// Format a normalized effect list (`nil` -> `"!pure"`, single -> `"!fs"`, multiple -> `"(!fs !io)"`).
[[nodiscard]] std::string xal_t18b_eff_fmt(auto eff) {
  if (al_is_null(eff)) {
    return "!pure";
  } else if (al_is_null(al_tail(eff))) {
    return al_head(eff);
  } else {
    return al_cat("(", xal_t18b_join_sp(eff, ""), ")");
  }
}

/// Join a list of strings with single spaces in O(N) time.
// local
[[nodiscard]] std::string xal_t18b_join_sp(auto xs, std::string acc) {
  const auto joined = al_string_join(xs, " ");
  if (al_len(acc) == int64_t{0}) {
    return joined;
  } else if (al_len(joined) == int64_t{0}) {
    return acc;
  } else {
    return al_cat(acc, " ", joined);
  }
}

/// Convert a normalized effect list back into an AST capability clause (nil for pure, symbol, or list).
// local
[[nodiscard]] AlVal xal_t18b_eff_to_ast(auto eff) {
  if (al_is_null(eff)) {
    return nullptr;
  } else if (al_is_null(al_tail(eff))) {
    return al_sym(al_head(eff));
  } else {
    return xal_t18b_syms(eff);
  }
}

/// Convert a list of strings into symbols.
// local
[[nodiscard]] AlVal xal_t18b_syms(auto xs) {
  if (!al_is_pair(xs)) {
    return nullptr;
  } else {
    return al_cons(al_sym(al_head(xs)), xal_t18b_syms(al_tail(xs)));
  }
}

/// True when single capability string `c` is covered by normalized effect list `b` (`!fs` subsumes `!fs-ro`/`!fs-rw`).
// local
[[nodiscard]] bool xal_t18b_cap_in_p(std::string c, auto b) {
  return ((!(al_is_null(al_member(c, b)))) ||
    ((al_equal(c, "!fs-ro") || al_equal(c, "!fs-rw")) && (!(al_is_null(al_member("!fs", b))))));
}

/// True when normalized effect list `a` is a subset of normalized effect list `b`.
[[nodiscard]] bool xal_t18b_eff_subset_p(auto a, auto b) {
  if (al_is_null(a)) {
    return true;
  } else if (xal_t18b_cap_in_p(al_head(a), b)) {
    return xal_t18b_eff_subset_p(al_tail(a), b);
  } else {
    return false;
  }
}

/// Union two normalized effect lists into a sorted deduplicated list.
[[nodiscard]] AlVal xal_t18b_eff_union(auto a, auto b) {
  return xal_t18b_sort_strs(xal_append_fast(a, b), nullptr);
}

/// Check variance-directed effect satisfaction: covariant (`actual <= req`), contravariant (`req <= actual`), invariant (`=`).
[[nodiscard]] bool xal_t18b_eff_compat_p(auto var, auto actual, auto req) {
  if (al_eq(var, al_sym("co"))) {
    return xal_t18b_eff_subset_p(actual, req);
  } else if (al_eq(var, al_sym("contra"))) {
    return xal_t18b_eff_subset_p(req, actual);
  } else {
    return al_equal(actual, req);
  }
}

/// Human-readable variance name for Section 3.2 rule 12 diagnostics.
// local
[[nodiscard]] std::string xal_t18b_var_name(auto v) {
  if (al_eq(v, al_sym("co"))) {
    return "covariant";
  } else if (al_eq(v, al_sym("contra"))) {
    return "contravariant";
  } else {
    return "invariant";
  }
}

/// First effect variable occurring anywhere inside an effect arg `e`, or nil if concrete.
// local
[[nodiscard]] AlVal xal_t18b_first_evar(auto e) {
  if (al_is_null(e)) {
    return nullptr;
  } else if (al_truthy(xal_eff_var_sym_p(e))) {
    return al_string_downcase(al_str(e));
  } else if (al_is_pair(e)) {
    const auto h = xal_t18b_first_evar(al_head(e));
    if (al_is_null(h)) {
      return xal_t18b_first_evar(al_tail(e));
    } else {
      return h;
    }
  } else {
    return nullptr;
  }
}

/// True when symbol `x` spells `name` case-insensitively.
// local
[[nodiscard]] bool xal_t18b_is(auto x, std::string name) {
  return (al_is_sym(x) && (!al_is_null(x)) && al_equal(al_string_downcase(al_str(x)), name));
}

/// True when any symbol in `xs` starts with `!` or is a `(!e ...)` list.
// local
[[nodiscard]] bool xal_t18b_hdr_has_bang_p(auto xs) {
  if (!al_is_pair(xs)) {
    return false;
  } else if (al_truthy(xal_sym_bang_p(al_head(xs)))) {
    return true;
  } else if (al_is_pair(al_head(xs)) && al_truthy(xal_sym_bang_p(al_head(al_head(xs))))) {
    return true;
  } else {
    return xal_t18b_hdr_has_bang_p(al_tail(xs));
  }
}

/// True when any list headed by `dyn` or `pack-dyn` occurs outside quoted data.
// local
[[nodiscard]] bool xal_t18b_has_dyn_p(auto stk) {
  if (al_is_null(stk)) {
    return false;
  } else if (!al_is_pair(al_head(stk))) {
    return xal_t18b_has_dyn_p(al_tail(stk));
  } else if (al_eq(al_head(al_head(stk)), al_sym("quote"))) {
    return xal_t18b_has_dyn_p(al_tail(stk));
  } else if (xal_t18b_is(al_head(al_head(stk)), "dyn") ||
    xal_t18b_is(al_head(al_head(stk)), "pack-dyn")) {
    return true;
  } else {
    return xal_t18b_has_dyn_p(al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))));
  }
}

/// True when any trait method carries an effect variable `!e` in its signature.
// local
[[nodiscard]] bool xal_t18b_trait_has_evar_p(auto ms) {
  if (!al_is_pair(ms)) {
    return false;
  } else if (!al_is_pair(al_head(ms))) {
    return xal_t18b_trait_has_evar_p(al_tail(ms));
  } else if (!al_is_null(xal_t18b_first_evar_unquoted(al_list(al_head(ms))))) {
    return true;
  } else {
    return xal_t18b_trait_has_evar_p(al_tail(ms));
  }
}

/// First effect variable occurring anywhere in a form worklist outside `quote`.
// local
[[nodiscard]] AlVal xal_t18b_first_evar_unquoted(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else if (al_truthy(xal_eff_var_sym_p(al_head(stk)))) {
    return al_string_downcase(al_str(al_head(stk)));
  } else if (!al_is_pair(al_head(stk))) {
    return xal_t18b_first_evar_unquoted(al_tail(stk));
  } else if (al_eq(al_head(al_head(stk)), al_sym("quote"))) {
    return xal_t18b_first_evar_unquoted(al_tail(stk));
  } else {
    return xal_t18b_first_evar_unquoted(al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))));
  }
}

/// Fast presence check: true when a program uses Wave-T18B effect traits, `dyn`/`pack-dyn`, or pimpl `:where`.
[[nodiscard]] bool xal_t18b_present_p(auto forms) {
  if (al_is_null(forms)) {
    return false;
  } else if (xal_t18b_has_dyn_p(al_list(al_head(forms)))) {
    return true;
  } else if (al_is_pair(al_head(forms)) &&
    al_eq(al_head(al_head(forms)), al_sym("trait")) &&
    al_is_pair(al_tail(al_head(forms))) &&
    al_is_pair(al_head(al_tail(al_head(forms)))) &&
    (xal_t18b_hdr_has_bang_p(al_tail(al_head(al_tail(al_head(forms))))) ||
      xal_t18b_trait_has_evar_p(al_tail(al_tail(al_head(forms)))))) {
    return true;
  } else if (al_truthy(xal_t15_pimpl_p(al_head(forms))) &&
    al_is_pair(al_head(al_tail(al_head(forms)))) &&
    (!(al_is_null(al_member(al_sym(":where"), al_head(al_tail(al_head(forms)))))))) {
    return true;
  } else {
    return xal_t18b_present_p(al_tail(forms));
  }
}

/// First symbol in `stk` containing substring `needle`, or nil.
// local
[[nodiscard]] AlVal xal_t18b_find_sym(auto stk, std::string needle) {
  if (al_is_null(stk)) {
    return nullptr;
  } else if (al_is_sym(al_head(stk)) &&
    (!al_is_null(al_head(stk))) &&
    (al_string_find(al_string_downcase(al_str(al_head(stk))), needle, int64_t{0}) >= int64_t{0})) {
    return al_head(stk);
  } else if (al_is_pair(al_head(stk))) {
    return xal_t18b_find_sym(
      al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))),
      needle
    );
  } else {
    return xal_t18b_find_sym(al_tail(stk), needle);
  }
}

/// Extract the lowercased trait name from a `(dyn spec)` or `(pack-dyn spec expr)` specification.
[[nodiscard]] std::string xal_t18b_dyn_trait_of(auto spec) {
  if (al_is_sym(spec) && (!al_is_null(spec))) {
    return al_string_downcase(al_str(spec));
  } else if (al_is_pair(spec) && al_is_sym(al_head(spec)) && (!al_is_null(al_head(spec)))) {
    return al_string_downcase(al_str(al_head(spec)));
  } else {
    return "unknown";
  }
}

/// Scan a type expression for `(dyn spec)` or a type name recorded in `dyn-types`, returning the trait name or nil.
// local
[[nodiscard]] AlVal xal_t18b_dyn_in_type(auto ty, auto dyn_types) {
  if (al_is_null(ty)) {
    return nullptr;
  } else if (al_is_sym(ty)) {
    return al_map_get_or(dyn_types, al_string_downcase(al_str(ty)), nullptr);
  } else if (!al_is_pair(ty)) {
    return nullptr;
  } else if (al_eq(al_head(ty), al_sym("quote"))) {
    return nullptr;
  } else if (xal_t18b_is(al_head(ty), "dyn") && al_is_pair(al_tail(ty))) {
    return xal_t18b_dyn_trait_of(al_head(al_tail(ty)));
  } else if (al_is_sym(al_head(ty)) && al_has(dyn_types, al_string_downcase(al_str(al_head(ty))))) {
    return al_get(dyn_types, al_string_downcase(al_str(al_head(ty))));
  } else {
    const auto a = xal_t18b_dyn_in_type(al_head(ty), dyn_types);
    if (al_is_null(a)) {
      return xal_t18b_dyn_in_type(al_tail(ty), dyn_types);
    } else {
      return a;
    }
  }
}

/// One pass collecting type aliases, structs, and data types that mention `(dyn ...)` or an already-marked dyn type.
// local
[[nodiscard]] AlVal xal_t18b_dyn_types_pass(auto forms, auto dts) {
  if (al_is_null(forms)) {
    return dts;
  } else {
    const auto f = al_head(forms);
    return xal_t18b_dyn_types_pass(
      al_tail(forms),
      [&]() -> AlVal {
        if (!(al_is_pair(f) && al_truthy(xal_proper_list_p(f)) && al_is_pair(al_tail(f)))) {
          return dts;
        } else if (al_eq(al_head(f), al_sym("type")) && (xal_proper_list_len(f) == int64_t{3})) {
          const auto nm = al_string_downcase(al_str(al_if(al_is_pair(al_head(al_tail(f))), [&]() { return al_head(al_head(al_tail(f))); }, [&]() { return al_head(al_tail(f)); })));
          const auto hit = xal_t18b_dyn_in_type(al_nth(int64_t{2}, f), dts);
          if ((!al_is_null(hit)) && (!(al_has(dts, nm)))) {
            return al_put(dts, nm, hit);
          } else {
            return dts;
          }
        } else if (al_eq(al_head(f), al_sym("struct")) ||
          al_eq(al_head(f), al_sym("defstruct")) ||
          al_eq(al_head(f), al_sym("data"))) {
          const auto nm = al_string_downcase(al_str(al_if(al_is_pair(al_head(al_tail(f))), [&]() { return al_head(al_head(al_tail(f))); }, [&]() { return al_head(al_tail(f)); })));
          const auto hit = xal_t18b_dyn_in_type(al_tail(al_tail(f)), dts);
          if ((!al_is_null(hit)) && (!(al_has(dts, nm)))) {
            return al_put(al_put(dts, nm, hit), al_cat("make-", nm), hit);
          } else {
            return dts;
          }
        } else {
          return dts;
        }
      }()
    );
  }
}

/// Fixpoint map of every type alias, struct, or data name that carries a `(dyn ...)` value (bounded).
// local
[[nodiscard]] AlVal xal_t18b_collect_dyn_types(auto forms, auto dts, int64_t fuel) {
  if (fuel <= int64_t{0}) {
    return dts;
  } else {
    const auto dts2 = xal_t18b_dyn_types_pass(forms, dts);
    if (al_len(dts2) == al_len(dts)) {
      return dts2;
    } else {
      return xal_t18b_collect_dyn_types(forms, dts2, al_fx_sub(fuel, int64_t{1}));
    }
  }
}

/// First `(dyn <t>)` or `(pack-dyn <t> ...)` or dyn-carrying type reference in a worklist (skipping `quote`).
// local
[[nodiscard]] AlVal xal_t18b_find_dyn_work(auto stk, auto dts) {
  if (al_is_null(stk)) {
    return nullptr;
  } else if (al_is_sym(al_head(stk)) &&
    (!al_is_null(al_head(stk))) &&
    al_has(dts, al_string_downcase(al_str(al_head(stk))))) {
    return al_get(dts, al_string_downcase(al_str(al_head(stk))));
  } else if (!al_is_pair(al_head(stk))) {
    return xal_t18b_find_dyn_work(al_tail(stk), dts);
  } else if (al_eq(al_head(al_head(stk)), al_sym("quote"))) {
    return xal_t18b_find_dyn_work(al_tail(stk), dts);
  } else if ((xal_t18b_is(al_head(al_head(stk)), "dyn") ||
      xal_t18b_is(al_head(al_head(stk)), "pack-dyn")) &&
    al_is_pair(al_tail(al_head(stk)))) {
    return xal_t18b_dyn_trait_of(al_head(al_tail(al_head(stk))));
  } else {
    return xal_t18b_find_dyn_work(
      al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))),
      dts
    );
  }
}

/// Partition a trait header parameter list into `(cons type-param-syms eff-param-strs)` per Section 3.2 rule 1.
// local
[[nodiscard]] AlVal xal_t18b_split_trait_hdr(auto ps, std::string tn, auto tps, auto eps, std::unordered_map<std::string, bool> seen) {
  if (al_is_null(ps)) {
    return al_cons(true, al_cons(al_reverse(tps), al_reverse(eps)));
  } else if (al_is_pair(al_head(ps)) && al_truthy(xal_sym_bang_p(al_head(al_head(ps))))) {
    return al_cons(nullptr, al_cat("Trait error: effect parameter ", al_string_downcase(al_str(al_head(al_head(ps)))), " of trait ", tn, " cannot carry trait constraints"));
  } else if (al_truthy(xal_sym_bang_p(al_head(ps)))) {
    const auto low = al_string_downcase(al_str(al_head(ps)));
    if (!al_truthy(xal_eff_var_sym_p(al_head(ps)))) {
      return al_cons(nullptr, al_cat("Trait error: invalid effect parameter ", low, " in the header of trait ", tn));
    } else if (al_has(seen, low)) {
      return al_cons(nullptr, al_cat("Trait error: trait ", tn, " declares effect parameter ", low, " twice"));
    } else {
      return xal_t18b_split_trait_hdr(
        al_tail(ps),
        tn,
        tps,
        al_cons(low, eps),
        al_put(seen, low, true)
      );
    }
  } else {
    return xal_t18b_split_trait_hdr(al_tail(ps), tn, al_cons(al_head(ps), tps), eps, seen);
  }
}

/// Extract the optional effect clause directly after `-> R` in a method tail, returning `(cons eff-raw rest)`.
// local
[[nodiscard]] AlVal xal_t18b_method_eff_tail(auto rest) {
  const auto after = al_if((al_is_pair(rest) && al_truthy(xal_arrow_sym_p(al_head(rest))) && al_is_pair(al_tail(rest))), [&]() { return al_tail(al_tail(rest)); }, [&]() { return rest; });
  if (al_is_pair(after) && xal_t18b_method_cap_p(al_head(after))) {
    return al_cons(al_head(after), al_tail(after));
  } else {
    return al_cons(nullptr, after);
  }
}

/// True when `x` is a method effect clause (`!pure`, `!cap`, `!e`, or non-empty list of effect tokens, never a contract).
// local
[[nodiscard]] bool xal_t18b_method_cap_p(auto x) {
  if (al_is_sym(x)) {
    return ((!al_is_null(x)) &&
      (xal_t18b_pure_tok_p(x) || xal_t18b_cap_tok_p(x) || al_truthy(xal_eff_var_sym_p(x))));
  } else if (al_is_pair(x) && al_truthy(xal_proper_list_p(x)) && al_truthy(xal_sym_bang_p(al_head(x)))) {
    return xal_t18b_eff_arg_list_p(x);
  } else {
    return false;
  }
}

/// First undeclared effect variable inside a `(fn (...) R eff)` type or nested type expression, or nil.
// local
[[nodiscard]] AlVal xal_t18b_undecl_in_type(auto ty, auto eps) {
  if (!al_is_pair(ty)) {
    return nullptr;
  } else if (al_eq(al_head(ty), al_sym("quote"))) {
    return nullptr;
  } else if ((xal_t18b_is(al_head(ty), "fn") || xal_t18b_is(al_head(ty), "function")) &&
    al_truthy(xal_proper_list_p(ty)) &&
    (xal_proper_list_len(ty) == int64_t{4})) {
    const auto ev = xal_t18b_first_undecl_eff(al_nth(int64_t{3}, ty), eps);
    if (!al_is_null(ev)) {
      return ev;
    } else {
      const auto p = xal_t18b_undecl_in_list(al_head(al_tail(ty)), eps);
      if (!al_is_null(p)) {
        return p;
      } else {
        return xal_t18b_undecl_in_type(al_nth(int64_t{2}, ty), eps);
      }
    }
  } else {
    return xal_t18b_undecl_in_list(al_tail(ty), eps);
  }
}

/// Scan a list of types for an undeclared effect variable.
// local
[[nodiscard]] AlVal xal_t18b_undecl_in_list(auto xs, auto eps) {
  if (!al_is_pair(xs)) {
    return nullptr;
  } else {
    const auto r = xal_t18b_undecl_in_type(al_head(xs), eps);
    if (!al_is_null(r)) {
      return r;
    } else {
      return xal_t18b_undecl_in_list(al_tail(xs), eps);
    }
  }
}

/// First effect variable in effect spec `e` that is not in `eps`, or nil.
// local
[[nodiscard]] AlVal xal_t18b_first_undecl_eff(auto e, auto eps) {
  if (al_is_null(e)) {
    return nullptr;
  } else if (al_truthy(xal_eff_var_sym_p(e))) {
    const auto low = al_string_downcase(al_str(e));
    if (al_is_null(al_member(low, eps))) {
      return low;
    } else {
      return nullptr;
    }
  } else if (al_is_pair(e)) {
    const auto a = xal_t18b_first_undecl_eff(al_head(e), eps);
    if (!al_is_null(a)) {
      return a;
    } else {
      return xal_t18b_first_undecl_eff(al_tail(e), eps);
    }
  } else {
    return nullptr;
  }
}

/// Parse a trait method spec or default def into `#(name params ret eff-raw rest default-form)`.
// local
[[nodiscard]] AlVal xal_t18b_parse_method(auto m) {
  const auto is_def = xal_t15c_def_head_p(al_head(m));
  const auto nm = al_if(al_truthy(is_def), [&]() { return al_head(al_tail(m)); }, [&]() { return al_head(m); });
  const auto ps = al_if(al_truthy(is_def), [&]() { return al_nth(int64_t{2}, m); }, [&]() { return al_head(al_tail(m)); });
  const auto rest = al_if(al_truthy(is_def), [&]() { return al_tail(al_tail(al_tail(m))); }, [&]() { return al_tail(al_tail(m)); });
  const auto rt = al_if((al_is_pair(rest) && al_truthy(xal_arrow_sym_p(al_head(rest))) && al_is_pair(al_tail(rest))), [&]() { return al_head(al_tail(rest)); }, [&]() { return nullptr; });
  const auto et = xal_t18b_method_eff_tail(rest);
  return std::vector<AlVal>{
    al_string_downcase(al_str(nm)),
    ps,
    rt,
    al_head(et),
    al_tail(et),
    al_if(al_truthy(is_def), [&]() { return m; }, [&]() { return nullptr; }),
  };
}

/// Check every method of a trait for undeclared effect variables (Section 3.2 rule 2, all traits).
// local
[[nodiscard]] AlVal xal_t18b_chk_method_effs(auto ms, auto eps, std::string tn) {
  if (al_is_null(ms)) {
    return al_cons(true, nullptr);
  } else {
    const auto m = al_head(ms);
    const auto mn = al_at_c<0>(m);
    const auto ptys = xal_t18b_param_tys(al_at_c<1>(m), nullptr);
    const auto bad = al_or(
      xal_t18b_first_undecl_eff(al_at_c<3>(m), eps),
      [&]() -> AlVal {
        return al_or(
          xal_t18b_undecl_in_list(ptys, eps),
          [&]() -> AlVal {
            return xal_t18b_undecl_in_type(al_at_c<2>(m), eps);
          }
        );
      }
    );
    if (!al_is_null(bad)) {
      return al_cons(nullptr, al_cat("Trait error: undeclared effect variable ", bad, " in method ", mn, " of trait ", tn));
    } else {
      return xal_t18b_chk_method_effs(al_tail(ms), eps, tn);
    }
  }
}

/// Extract declared parameter types from a parameter list (nil for untyped parameters).
// local
[[nodiscard]] AlVal xal_t18b_param_tys(auto ps, auto acc) {
  if (!al_is_pair(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    return xal_t18b_param_tys(
      al_tail(ps),
      al_cons(al_if((al_is_pair(p) && al_is_pair(al_tail(p))), [&]() { return al_head(al_tail(p)); }, [&]() { return nullptr; }), acc)
    );
  }
}

/// Record polarity occurrences (`pos` = t for positive, nil for negative) of effect vars in an effect spec.
// local
[[nodiscard]] AlVal xal_t18b_pol_eff(auto e, bool pos, auto eps, auto pmap) {
  if (al_is_null(e)) {
    return pmap;
  } else if (al_truthy(xal_eff_var_sym_p(e))) {
    const auto low = al_string_downcase(al_str(e));
    if (al_is_null(al_member(low, eps))) {
      return pmap;
    } else {
      const auto cur = al_map_get_or(pmap, low, int64_t{0});
      const auto bit = (pos ? int64_t{1} : int64_t{2});
      return al_put(pmap, low, [&]() -> AlVal {
        if (cur == int64_t{0}) {
          return bit;
        } else if (cur == bit) {
          return cur;
        } else {
          return int64_t{3};
        }
      }());
    }
  } else if (al_is_pair(e)) {
    return xal_t18b_pol_eff(al_tail(e), pos, eps, xal_t18b_pol_eff(al_head(e), pos, eps, pmap));
  } else {
    return pmap;
  }
}

/// Record polarity occurrences of effect vars inside a type expression (`fn` flips polarity for params).
// local
[[nodiscard]] AlVal xal_t18b_pol_type(auto ty, bool pos, auto eps, auto pmap) {
  if (!al_is_pair(ty)) {
    return pmap;
  } else if (al_eq(al_head(ty), al_sym("quote"))) {
    return pmap;
  } else if ((xal_t18b_is(al_head(ty), "fn") || xal_t18b_is(al_head(ty), "function")) &&
    al_truthy(xal_proper_list_p(ty)) &&
    (xal_proper_list_len(ty) >= int64_t{3})) {
    const auto m1 = xal_t18b_pol_list(al_head(al_tail(ty)), (!pos), eps, pmap);
    const auto m2 = xal_t18b_pol_type(al_nth(int64_t{2}, ty), pos, eps, m1);
    if (xal_proper_list_len(ty) >= int64_t{4}) {
      return xal_t18b_pol_eff(al_nth(int64_t{3}, ty), pos, eps, m2);
    } else {
      return m2;
    }
  } else {
    return xal_t18b_pol_list(al_tail(ty), pos, eps, pmap);
  }
}

/// Apply `xal-t18b-pol-type` across a list of types.
// local
[[nodiscard]] AlVal xal_t18b_pol_list(auto xs, bool pos, auto eps, auto pmap) {
  if (!al_is_pair(xs)) {
    return pmap;
  } else {
    return xal_t18b_pol_list(al_tail(xs), pos, eps, xal_t18b_pol_type(al_head(xs), pos, eps, pmap));
  }
}

/// Accumulate polarity occurrences across all trait methods (params negative, return and method effect positive).
// local
[[nodiscard]] AlVal xal_t18b_pol_methods(auto ms, auto eps, auto pmap) {
  if (al_is_null(ms)) {
    return pmap;
  } else {
    const auto m = al_head(ms);
    const auto ptys = xal_t18b_param_tys(al_at_c<1>(m), nullptr);
    [[maybe_unused]] const auto _x_th_1 = pmap;
    [[maybe_unused]] const auto _x_th_2 = xal_t18b_pol_list(ptys, false, eps, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xal_t18b_pol_type(al_at_c<2>(m), true, eps, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xal_t18b_pol_eff(al_at_c<3>(m), true, eps, _x_th_3);
    return xal_t18b_pol_methods(al_tail(ms), eps, _x_th_4);
  }
}

/// Validate that every effect parameter is used (Rule 4) and convert polarity masks into `'co`/`'contra`/`'inv` (Rule 5).
// local
[[nodiscard]] AlVal xal_t18b_build_varmap(auto eps, auto pmap, std::string tn, auto acc) {
  if (al_is_null(eps)) {
    return al_cons(true, acc);
  } else {
    const auto ep = al_head(eps);
    const auto bits = al_map_get_or(pmap, ep, int64_t{0});
    if (bits == int64_t{0}) {
      return al_cons(nullptr, al_cat("Trait error: effect parameter ", ep, " of trait ", tn, " is not used by any method"));
    } else if (bits == int64_t{1}) {
      return xal_t18b_build_varmap(al_tail(eps), pmap, tn, al_put(acc, ep, al_sym("co")));
    } else if (bits == int64_t{2}) {
      return xal_t18b_build_varmap(al_tail(eps), pmap, tn, al_put(acc, ep, al_sym("contra")));
    } else {
      return xal_t18b_build_varmap(al_tail(eps), pmap, tn, al_put(acc, ep, al_sym("inv")));
    }
  }
}

/// Parse a trait body into `#(assocs methods supers)`.
// local
[[nodiscard]] AlVal xal_t18b_trait_body(auto ms, auto assocs, auto methods, auto supers) {
  if (!al_is_pair(ms)) {
    return al_cons(true, std::vector<AlVal>{assocs, al_reverse(methods), supers});
  } else if (xal_t18b_is(al_head(ms), ":super")) {
    if (!al_is_pair(al_tail(ms))) {
      return al_cons(nullptr, "Trait error: :super needs a supertrait");
    } else {
      const auto sv = al_head(al_tail(ms));
      return xal_t18b_trait_body(
        al_tail(al_tail(ms)),
        assocs,
        methods,
        [&]() -> AlVal {
          if (al_is_pair(sv) && al_is_pair(al_head(sv))) {
            return sv;
          } else if (al_is_pair(sv)) {
            return al_list(sv);
          } else {
            return al_list(al_list(sv));
          }
        }()
      );
    }
  } else if (al_is_pair(al_head(ms)) && xal_t18b_is(al_head(al_head(ms)), ":type")) {
    const auto d = al_head(ms);
    if (!(al_is_pair(al_tail(d)) &&
      al_is_sym(al_head(al_tail(d))) &&
      (!al_is_null(al_head(al_tail(d)))))) {
      return al_cons(nullptr, "Trait error: malformed associated type");
    } else if (al_truthy(xal_t15_space_sym_p(al_head(al_tail(d))))) {
      return al_cons(nullptr, al_cat("Type error: type name |", al_str(al_head(al_tail(d))), "| is reserved: names may not start with a space"));
    } else if (al_has(assocs, al_str(al_head(al_tail(d))))) {
      return al_cons(nullptr, al_cat("Trait error: associated type ", al_str(al_head(al_tail(d))), " declared twice"));
    } else {
      return xal_t18b_trait_body(
        al_tail(ms),
        al_put(assocs, al_str(al_head(al_tail(d))), xal_t18b_strs(al_tail(al_tail(d)))),
        methods,
        supers
      );
    }
  } else if (al_is_pair(al_head(ms)) &&
    al_is_sym(al_head(al_head(ms))) &&
    al_truthy(xal_proper_list_p(al_head(ms)))) {
    return xal_t18b_trait_body(
      al_tail(ms),
      assocs,
      al_cons(xal_t18b_parse_method(al_head(ms)), methods),
      supers
    );
  } else {
    return al_cons(nullptr, "Trait error: malformed trait entry");
  }
}

/// Convert a list of symbols into strings.
// local
[[nodiscard]] AlVal xal_t18b_strs(auto xs) {
  if (!al_is_pair(xs)) {
    return nullptr;
  } else {
    return al_cons(al_str(al_head(xs)), xal_t18b_strs(al_tail(xs)));
  }
}

/// True when symbol string `v` occurs in type `ty` outside associated-type projections.
// local
[[nodiscard]] bool xal_t18b_mentions_p(auto ty, std::string v, auto assocs) {
  if (al_is_sym(ty) && (!al_is_null(ty))) {
    return al_equal(al_str(ty), v);
  } else if (!al_is_pair(ty)) {
    return false;
  } else if (al_is_sym(al_head(ty)) && al_has(assocs, al_str(al_head(ty)))) {
    return false;
  } else {
    return xal_t18b_mentions_list_p(al_tail(ty), v, assocs);
  }
}

/// Apply `xal-t18b-mentions-p` across a list of types.
// local
[[nodiscard]] bool xal_t18b_mentions_list_p(auto xs, std::string v, auto assocs) {
  if (!al_is_pair(xs)) {
    return false;
  } else if (xal_t18b_mentions_p(al_head(xs), v, assocs)) {
    return true;
  } else {
    return xal_t18b_mentions_list_p(al_tail(xs), v, assocs);
  }
}

/// Validate that every method has a non-reserved name and mentions every trait type parameter.
// local
[[nodiscard]] AlVal xal_t18b_chk_methods(auto ms, auto tps, auto assocs, std::string tn) {
  if (al_is_null(ms)) {
    return al_cons(true, nullptr);
  } else if (al_truthy(xal_pure_builtin_p(al_sym(al_at_c<0>(al_head(ms))))) ||
    al_truthy(xal_pure_special_p(al_sym(al_at_c<0>(al_head(ms)))))) {
    return al_cons(nullptr, al_cat("Trait error: method name ", al_at_c<0>(al_head(ms)), " is reserved"));
  } else {
    const auto miss = xal_t18b_first_unmentioned(tps, al_head(ms), assocs);
    if (al_is_null(miss)) {
      return xal_t18b_chk_methods(al_tail(ms), tps, assocs, tn);
    } else {
      return al_cons(nullptr, al_cat("Trait error: method ", al_at_c<0>(al_head(ms)), " of trait ", tn, " does not mention type parameter ", miss));
    }
  }
}

/// First trait type parameter never mentioned by method `m`.
// local
[[nodiscard]] AlVal xal_t18b_first_unmentioned(auto tps, auto m, auto assocs) {
  if (al_is_null(tps)) {
    return nullptr;
  } else if (xal_t18b_mentions_list_p(
      xal_t18b_param_tys(al_at_c<1>(m), nullptr),
      al_head(tps),
      assocs
    ) ||
    xal_t18b_mentions_p(al_at_c<2>(m), al_head(tps), assocs)) {
    return xal_t18b_first_unmentioned(al_tail(tps), m, assocs);
  } else {
    return al_head(tps);
  }
}

/// Register all method names of trait `tn` into `mmap`, rejecting cross-trait clashes.
// local
[[nodiscard]] AlVal xal_t18b_reg_methods(auto ms, std::string tn, auto mmap) {
  if (al_is_null(ms)) {
    return al_cons(true, mmap);
  } else {
    const auto mn = al_at_c<0>(al_head(ms));
    if (al_has(mmap, mn)) {
      return al_cons(nullptr, al_cat("Trait error: method ", mn, " is declared by traits ", al_get(mmap, mn), " and ", tn));
    } else {
      return xal_t18b_reg_methods(al_tail(ms), tn, al_put(mmap, mn, tn));
    }
  }
}

/// Register all associated type names of trait `tn` into `amap`, rejecting cross-trait clashes.
// local
[[nodiscard]] AlVal xal_t18b_reg_assocs(auto ks, std::string tn, auto amap) {
  if (al_is_null(ks)) {
    return al_cons(true, amap);
  } else {
    const auto an = al_head(ks);
    if (al_has(amap, an)) {
      return al_cons(nullptr, al_cat("Trait error: associated type ", an, " is declared by traits ", al_get(amap, an), " and ", tn));
    } else {
      return xal_t18b_reg_assocs(al_tail(ks), tn, al_put(amap, an, tn));
    }
  }
}

/// Validate one `(trait ...)` form: checks Rule 2 on every trait and registers effect-parameterized traits in `st`.
/// Context `st` = `#(etraits mmap insts pimpls gens other-impls assocs sigs)`.
// local
[[nodiscard]] AlVal xal_t18b_add_trait(auto f, auto st) {
  const auto hdr = al_head(al_tail(f));
  const auto tn = al_string_downcase(al_str(al_head(hdr)));
  return xal_let_ok(
    (sp(xal_t18b_split_trait_hdr(al_tail(hdr), tn, nullptr, nullptr, {})))(body(xal_t18b_trait_body(al_tail(al_tail(f)), AlMap{}, nullptr, nullptr))),
    [&]() -> AlVal {
      const auto tps = al_head(sp);
      const auto eps = al_tail(sp);
      const auto assocs = al_at_c<0>(body);
      const auto methods = al_at_c<1>(body);
      const auto supers = al_at_c<2>(body);
      return xal_let_ok(
        (_me(xal_t18b_chk_method_effs(methods, eps, tn)))(),
        [&]() -> AlVal {
          if (al_is_null(eps)) {
            return al_cons(true, st);
          } else if (al_is_null(tps)) {
            return al_cons(nullptr, al_cat("Trait error: trait ", tn, " needs at least one type parameter"));
          } else {
            const auto tp_strs = xal_t18b_strs(tps);
            return xal_let_ok(
              (_dup(al_if(al_has(al_at_c<0>(st), tn), [&]() { return al_cons(nullptr, al_cat("Trait error: duplicate trait ", tn)); }, [&]() { return al_cons(true, nullptr); })))(_ms(xal_t18b_chk_methods(methods, tp_strs, assocs, tn)), vm(xal_t18b_build_varmap(eps, xal_t18b_pol_methods(methods, eps, AlMap{}), tn, AlMap{})), mm2(xal_t18b_reg_methods(methods, tn, al_at_c<1>(st))), am2(xal_t18b_reg_assocs(al_map_keys(assocs), tn, al_at_c<6>(st)))),
              [&]() -> AlVal {
                const auto trec = std::vector<AlVal>{tn, tp_strs, eps, vm, assocs, methods, supers};
                return al_cons(true, std::vector<AlVal>{
                  al_put(al_at_c<0>(st), tn, trec),
                  mm2,
                  al_at_c<2>(st),
                  al_at_c<3>(st),
                  al_at_c<4>(st),
                  al_at_c<5>(st),
                  am2,
                  al_at_c<7>(st),
                });
              }()
            );
          }
        }()
      );
    }()
  );
}

/// Collect all traits in `forms`, validating Rule 2 on every trait and indexing effect-parameterized traits.
// local
[[nodiscard]] AlVal xal_t18b_collect_traits(auto forms, auto st) {
  if (al_is_null(forms)) {
    return al_cons(true, st);
  } else if (al_is_pair(al_head(forms)) &&
    al_eq(al_head(al_head(forms)), al_sym("trait")) &&
    al_truthy(xal_proper_list_p(al_head(forms))) &&
    al_is_pair(al_tail(al_head(forms))) &&
    al_is_pair(al_head(al_tail(al_head(forms)))) &&
    al_is_sym(al_head(al_head(al_tail(al_head(forms)))))) {
    return xal_let_ok(
      (st2(xal_t18b_add_trait(al_head(forms), st)))(),
      xal_t18b_collect_traits(al_tail(forms), st2)
    );
  } else {
    return xal_t18b_collect_traits(al_tail(forms), st);
  }
}

/// Reject shorthand `(a Trait)` constraints when `Trait` is an effect-parameterized trait (Section 3.2 rule 10).
// local
[[nodiscard]] AlVal xal_t18b_chk_shorthand_list(auto ps, auto etraits, std::string ctx) {
  if (!al_is_pair(ps)) {
    return al_cons(true, nullptr);
  } else if (al_eq(al_head(ps), al_sym(":where"))) {
    return al_cons(true, nullptr);
  } else if (al_is_pair(al_head(ps)) &&
    al_truthy(xal_proper_list_p(al_head(ps))) &&
    (xal_proper_list_len(al_head(ps)) >= int64_t{2}) &&
    al_is_sym(al_head(al_head(ps)))) {
    const auto bad = xal_t18b_first_etrait(al_tail(al_head(ps)), etraits);
    if (!al_is_null(bad)) {
      return al_cons(nullptr, al_cat("Type error: constraint (", al_str(al_head(al_head(ps))), " ", bad, ") in ", ctx, " must give the effect arguments of trait ", bad, "; write :where (", bad, " ", al_str(al_head(al_head(ps))), " !e)"));
    } else {
      return xal_t18b_chk_shorthand_list(al_tail(ps), etraits, ctx);
    }
  } else {
    return xal_t18b_chk_shorthand_list(al_tail(ps), etraits, ctx);
  }
}

/// First symbol in `ts` naming an effect-parameterized trait in `etraits`, or nil.
// local
[[nodiscard]] AlVal xal_t18b_first_etrait(auto ts, auto etraits) {
  if (!al_is_pair(ts)) {
    return nullptr;
  } else if (al_is_sym(al_head(ts)) && al_has(etraits, al_string_downcase(al_str(al_head(ts))))) {
    return al_string_downcase(al_str(al_head(ts)));
  } else {
    return xal_t18b_first_etrait(al_tail(ts), etraits);
  }
}

/// Check every constrained generic and parameterized impl header in `forms` against Rule 10 shorthand.
// local
[[nodiscard]] AlVal xal_t18b_chk_all_shorthand(auto forms, auto etraits) {
  if (al_is_null(forms)) {
    return al_cons(true, nullptr);
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_truthy(xal_t15c_def_head_p(al_head(f))) &&
      al_is_pair(al_tail(f)) &&
      al_is_pair(al_head(al_tail(f))) &&
      al_truthy(xal_proper_list_p(al_head(al_tail(f))))) {
      return xal_let_ok(
        (_r(
          xal_t18b_chk_shorthand_list(
            al_tail(al_head(al_tail(f))),
            etraits,
            al_string_downcase(al_str(al_head(al_head(al_tail(f)))))
          )
        ))(),
        xal_t18b_chk_all_shorthand(al_tail(forms), etraits)
      );
    } else if (al_truthy(xal_t15_pimpl_p(f)) && al_is_pair(al_head(al_tail(f)))) {
      return xal_let_ok(
        (_r(
          xal_t18b_chk_shorthand_list(
            al_head(al_tail(f)),
            etraits,
            al_cat("impl of ", al_string_downcase(al_str(al_head(al_nth(int64_t{2}, f)))))
          )
        ))(),
        xal_t18b_chk_all_shorthand(al_tail(forms), etraits)
      );
    } else {
      return xal_t18b_chk_all_shorthand(al_tail(forms), etraits);
    }
  }
}

/// Split impl head args `(T1 ... Tn [E1 ... Ek])` into `(cons types effs)` given `n` type params and `m` effect params.
// local
[[nodiscard]] AlVal xal_t18b_split_impl_args(auto raw, int64_t n, int64_t m, std::string tn) {
  const auto len_r = xal_proper_list_len(raw);
  if (len_r < n) {
    return al_cons(nullptr, al_cat("Type error: trait ", tn, " expects ", al_str(n), " type arguments, got ", al_str(len_r)));
  } else if (len_r > al_fx_add(n, m)) {
    return al_cons(nullptr, al_cat("Impl error: too many effect arguments for trait ", tn, " (expected at most ", al_str(m), ")"));
  } else {
    const auto tys = xal_t18b_taken(raw, n);
    const auto effs = xal_t15_dropn(raw, n);
    if (!xal_t18b_eff_arg_list_p(effs)) {
      return al_cons(nullptr, al_cat("Impl error: invalid effect argument in impl of trait ", tn));
    } else {
      return al_cons(true, al_cons(tys, xal_t18b_pad_effs(effs, m)));
    }
  }
}

/// Pad an effect argument list to length `m` with `nil` (`!pure`).
// local
[[nodiscard]] AlVal xal_t18b_pad_effs(auto es, int64_t m) {
  if (m <= int64_t{0}) {
    return nullptr;
  } else if (al_is_pair(es)) {
    return al_cons(al_head(es), xal_t18b_pad_effs(al_tail(es), al_fx_sub(m, int64_t{1})));
  } else {
    return al_cons(nullptr, xal_t18b_pad_effs(nullptr, al_fx_sub(m, int64_t{1})));
  }
}

/// Normalize a list of effect args under `em` and allowed `eps`, failing if any effect var is disallowed.
// local
[[nodiscard]] AlVal xal_t18b_norm_eff_list(auto es, auto em, auto eps, auto acc) {
  if (al_is_null(es)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto r = xal_t18b_eff_norm(al_head(es), em, eps);
    if (al_is_null(al_head(r))) {
      return r;
    } else {
      return xal_t18b_norm_eff_list(al_tail(es), em, eps, al_cons(al_tail(r), acc));
    }
  }
}

/// Extract the declared effect clause from an impl member `def` form, returning `(cons ok norm-eff)`.
// local
[[nodiscard]] AlVal xal_t18b_def_eff(auto d, auto em, auto eps) {
  const auto rest0 = al_tail(al_tail(al_tail(d)));
  const auto rest1 = [&]() -> AlVal {
    if (al_is_pair(rest0) &&
      al_truthy(xal_arrow_sym_p(al_head(rest0))) &&
      al_is_pair(al_tail(rest0))) {
      return al_tail(al_tail(rest0));
    } else {
      return rest0;
    }
  }();
  const auto raw_eff = al_if((al_is_pair(rest1) && xal_t18b_method_cap_p(al_head(rest1)) && al_is_pair(al_tail(rest1))), [&]() { return al_head(rest1); }, [&]() { return nullptr; });
  return xal_t18b_eff_norm(raw_eff, em, eps);
}

/// Check that every impl method's declared effect clause matches `norm(sigma(trait_method_eff))` (Rule 8).
// local
[[nodiscard]] AlVal xal_t18b_chk_impl_effs(auto ms, auto defs, auto em, auto eps, std::string tn, std::string ty) {
  if (al_is_null(ms)) {
    return al_cons(true, nullptr);
  } else {
    const auto m = al_head(ms);
    const auto mn = al_at_c<0>(m);
    const auto d = al_map_get_or(defs, mn, nullptr);
    if (al_is_null(d)) {
      return xal_t18b_chk_impl_effs(al_tail(ms), defs, em, eps, tn, ty);
    } else {
      const auto exp_ = xal_t18b_eff_norm(al_at_c<3>(m), em, eps);
      const auto got = xal_t18b_def_eff(d, em, eps);
      if (al_is_null(al_head(exp_)) ||
        al_is_null(al_head(got)) ||
        (!(al_equal(al_tail(exp_), al_tail(got))))) {
        return al_cons(nullptr, al_cat("Impl error: method ", mn, " of trait ", tn, " for ", ty, " declares effects that differ from the trait"));
      } else {
        return xal_t18b_chk_impl_effs(al_tail(ms), defs, em, eps, tn, ty);
      }
    }
  }
}

/// Find the first impure `(ep . eff)` binding of a concrete instance (or method with concrete cap), or nil if all pure.
// local
[[nodiscard]] AlVal xal_t18b_impure_info(auto tr, std::string ty, auto norm_effs) {
  const auto hit = xal_t18b_first_impure_ep(al_at_c<2>(tr), norm_effs);
  if (!al_is_null(hit)) {
    return std::vector<AlVal>{al_at_c<0>(tr), ty, al_head(hit), xal_t18b_eff_fmt(al_tail(hit))};
  } else {
    const auto mhit = xal_t18b_first_impure_method(
      al_at_c<5>(tr),
      xal_t15_zip_map(al_at_c<2>(tr), norm_effs, AlMap{})
    );
    if (al_is_null(mhit)) {
      return nullptr;
    } else {
      return std::vector<AlVal>{al_at_c<0>(tr), ty, al_head(al_at_c<2>(tr)), xal_t18b_eff_fmt(mhit)};
    }
  }
}

/// First `(ep . eff)` pair where `eff` is non-empty, or nil.
// local
[[nodiscard]] AlVal xal_t18b_first_impure_ep(auto eps, auto effs) {
  if (al_is_null(eps) || al_is_null(effs)) {
    return nullptr;
  } else if (!al_is_null(al_head(effs))) {
    return al_cons(al_head(eps), al_head(effs));
  } else {
    return xal_t18b_first_impure_ep(al_tail(eps), al_tail(effs));
  }
}

/// First method whose normalized substituted effect is non-empty, or nil.
// local
[[nodiscard]] AlVal xal_t18b_first_impure_method(auto ms, auto em) {
  if (al_is_null(ms)) {
    return nullptr;
  } else {
    const auto r = xal_t18b_eff_norm(al_at_c<3>(al_head(ms)), em, nullptr);
    if (al_truthy(al_head(r)) && (!al_is_null(al_tail(r)))) {
      return al_tail(r);
    } else {
      return xal_t18b_first_impure_method(al_tail(ms), em);
    }
  }
}

/// Format a concrete type tuple as space-separated canonical keys.
// local
[[nodiscard]] std::string xal_t18b_tuple_text(auto tup) {
  if (al_is_null(tup)) {
    return "";
  } else if (al_is_null(al_tail(tup))) {
    return al_format_sexp(al_head(tup));
  } else {
    return al_cat(al_format_sexp(al_head(tup)), " ", xal_t18b_tuple_text(al_tail(tup)));
  }
}

/// Substitute effect map `em` (`"!e" -> norm-cap-list`) inside `(fn (...) R eff)` annotations of type `ty`.
// local
[[nodiscard]] AlVal xal_t18b_subst_eff_ty(auto ty, auto em) {
  if (!al_is_pair(ty)) {
    return ty;
  } else if (al_eq(al_head(ty), al_sym("quote"))) {
    return ty;
  } else if ((xal_t18b_is(al_head(ty), "fn") || xal_t18b_is(al_head(ty), "function")) &&
    al_truthy(xal_proper_list_p(ty)) &&
    (xal_proper_list_len(ty) == int64_t{4})) {
    const auto ps = xal_t18b_subst_eff_ty_list(al_head(al_tail(ty)), em);
    const auto rt = xal_t18b_subst_eff_ty(al_nth(int64_t{2}, ty), em);
    const auto nr = xal_t18b_eff_norm(al_nth(int64_t{3}, ty), em, nullptr);
    const auto ne = [&]() -> AlVal {
      if (al_truthy(al_head(nr))) {
        if (al_is_null(al_tail(nr))) {
          return al_sym("!pure");
        } else {
          return xal_t18b_eff_to_ast(al_tail(nr));
        }
      } else {
        return al_nth(int64_t{3}, ty);
      }
    }();
    return al_list(al_head(ty), ps, rt, ne);
  } else {
    return al_cons(xal_t18b_subst_eff_ty(al_head(ty), em), xal_t18b_subst_eff_ty_list(al_tail(ty), em));
  }
}

/// Apply `xal-t18b-subst-eff-ty` across a list of types.
// local
[[nodiscard]] AlVal xal_t18b_subst_eff_ty_list(auto xs, auto em) {
  if (!al_is_pair(xs)) {
    return xs;
  } else {
    return al_cons(xal_t18b_subst_eff_ty(al_head(xs), em), xal_t18b_subst_eff_ty_list(al_tail(xs), em));
  }
}

/// Substitute type bindings `bm` and effect bindings `em` in def `d`, updating its capability clause cleanly.
// local
[[nodiscard]] AlVal xal_t18b_subst_def(auto d, auto bm, auto em) {
  const auto d1 = xal_t15_map_annots(
    d,
    [=](auto ty) -> AlVal {
      return xal_t18b_subst_eff_ty(xal_t15_tsubst(ty, bm), em);
    }
  );
  const auto rest0 = al_tail(al_tail(al_tail(d1)));
  const auto has_ret = al_and(
    al_is_pair(rest0),
    [&]() -> AlVal {
      return al_and(
        xal_arrow_sym_p(al_head(rest0)),
        [&]() -> AlVal {
          return al_is_pair(al_tail(rest0));
        }
      );
    }
  );
  const auto rest1 = al_if(al_truthy(has_ret), [&]() { return al_tail(al_tail(rest0)); }, [&]() { return rest0; });
  const auto has_cap = (al_is_pair(rest1) && xal_t18b_method_cap_p(al_head(rest1)) && al_is_pair(al_tail(rest1)));
  const auto body = al_if(al_truthy(has_cap), [&]() { return al_tail(rest1); }, [&]() { return rest1; });
  const auto nr = al_if(al_truthy(has_cap), [&]() { return xal_t18b_eff_norm(al_head(rest1), em, nullptr); }, [&]() { return al_cons(true, nullptr); });
  const auto ncap = al_if((al_truthy(has_cap) && al_truthy(al_head(nr)) && (!al_is_null(al_tail(nr)))), [&]() { return xal_t18b_eff_to_ast(al_tail(nr)); }, [&]() { return nullptr; });
  const auto tail1 = al_if(al_is_null(ncap), [&]() { return body; }, [&]() { return al_cons(ncap, body); });
  const auto tail2 = al_if(al_truthy(has_ret), [&]() { return al_cons(al_head(rest0), al_cons(al_head(al_tail(rest0)), tail1)); }, [&]() { return tail1; });
  return al_cons(al_head(d1), al_cons(al_head(al_tail(d1)), al_cons(al_nth(int64_t{2}, d1), tail2)));
}

/// Split impl member forms into `#(defs binds)`.
// local
[[nodiscard]] AlVal xal_t18b_impl_members(auto ms, auto defs, auto binds, std::string tn) {
  if (!al_is_pair(ms)) {
    return al_cons(true, std::vector<AlVal>{defs, binds});
  } else if (al_is_pair(al_head(ms)) &&
    al_truthy(xal_t15c_def_head_p(al_head(al_head(ms)))) &&
    al_is_pair(al_tail(al_head(ms))) &&
    al_is_sym(al_head(al_tail(al_head(ms))))) {
    const auto mn = al_string_downcase(al_str(al_head(al_tail(al_head(ms)))));
    if (al_has(defs, mn)) {
      return al_cons(nullptr, al_cat("Impl error: method ", mn, " defined twice in an impl of ", tn));
    } else {
      return xal_t18b_impl_members(al_tail(ms), al_put(defs, mn, al_head(ms)), binds, tn);
    }
  } else if (al_is_pair(al_head(ms)) &&
    xal_t18b_is(al_head(al_head(ms)), ":type") &&
    (xal_proper_list_len(al_head(ms)) == int64_t{3}) &&
    al_is_sym(al_head(al_tail(al_head(ms))))) {
    const auto an = al_str(al_head(al_tail(al_head(ms))));
    if (al_has(binds, an)) {
      return al_cons(nullptr, al_cat("Impl error: associated type ", an, " bound twice in an impl of ", tn));
    } else {
      return xal_t18b_impl_members(
        al_tail(ms),
        defs,
        al_put(binds, an, al_nth(int64_t{2}, al_head(ms))),
        tn
      );
    }
  } else {
    return al_cons(nullptr, al_cat("Impl error: malformed impl member in an impl of ", tn));
  }
}

/// Check impl completeness: all methods defined or defaulted, no unknown methods, all associated types bound.
// local
[[nodiscard]] AlVal xal_t18b_chk_impl_complete(auto tr, auto defs, auto binds, std::string what) {
  const auto miss = xal_t18b_missing_method(al_at_c<5>(tr), defs);
  const auto unk = xal_t18b_unknown_key(al_map_keys(defs), xal_t18b_mset(al_at_c<5>(tr), AlMap{}));
  const auto unb = xal_t18b_unknown_key(al_map_keys(al_at_c<4>(tr)), binds);
  const auto stray = xal_t18b_unknown_key(al_map_keys(binds), al_at_c<4>(tr));
  if (!al_is_null(miss)) {
    return al_cons(nullptr, al_cat("Impl error: impl of trait ", al_at_c<0>(tr), " for ", what, " does not define method ", miss));
  } else if (!al_is_null(unk)) {
    return al_cons(nullptr, al_cat("Impl error: ", unk, " is not a method of trait ", al_at_c<0>(tr)));
  } else if (!al_is_null(unb)) {
    return al_cons(nullptr, al_cat("Impl error: impl of trait ", al_at_c<0>(tr), " for ", what, " does not bind associated type ", unb));
  } else if (!al_is_null(stray)) {
    return al_cons(nullptr, al_cat("Impl error: ", stray, " is not an associated type of trait ", al_at_c<0>(tr)));
  } else {
    return al_cons(true, nullptr);
  }
}

/// First method with neither an impl def nor a default body.
// local
[[nodiscard]] AlVal xal_t18b_missing_method(auto ms, auto defs) {
  if (al_is_null(ms)) {
    return nullptr;
  } else if (al_has(defs, al_at_c<0>(al_head(ms))) || (!al_is_null(al_at_c<5>(al_head(ms))))) {
    return xal_t18b_missing_method(al_tail(ms), defs);
  } else {
    return al_at_c<0>(al_head(ms));
  }
}

/// Method names as a lookup map.
// local
[[nodiscard]] AlVal xal_t18b_mset(auto ms, auto acc) {
  if (al_is_null(ms)) {
    return acc;
  } else {
    return xal_t18b_mset(al_tail(ms), al_put(acc, al_at_c<0>(al_head(ms)), true));
  }
}

/// First key in `ks` absent from map `m`.
// local
[[nodiscard]] AlVal xal_t18b_unknown_key(auto ks, auto m) {
  if (al_is_null(ks)) {
    return nullptr;
  } else if (al_has(m, al_head(ks))) {
    return xal_t18b_unknown_key(al_tail(ks), m);
  } else {
    return al_head(ks);
  }
}

/// Parse and register one concrete impl of an effect-parameterized trait.
// local
[[nodiscard]] AlVal xal_t18b_add_cimpl(auto f, auto st) {
  const auto head = al_head(al_tail(f));
  const auto tn = al_string_downcase(al_str(al_head(head)));
  const auto tr = al_get(al_at_c<0>(st), tn);
  return xal_let_ok(
    (sp(
      xal_t18b_split_impl_args(
        al_tail(head),
        xal_proper_list_len(al_at_c<1>(tr)),
        xal_proper_list_len(al_at_c<2>(tr)),
        tn
      )
    ))(),
    [&]() -> AlVal {
      const auto tup = al_head(sp);
      const auto eff_raw = al_tail(sp);
      const auto ty = xal_t18b_tuple_text(tup);
      const auto ev = xal_t18b_first_evar(eff_raw);
      if (!al_is_null(ev)) {
        return al_cons(nullptr, al_cat("Impl error: concrete impl of trait ", tn, " for ", ty, " cannot use effect variable ", ev));
      } else {
        return xal_let_ok(
          (ne(xal_t18b_norm_eff_list(eff_raw, AlMap{}, nullptr, nullptr)))(mb(xal_t18b_impl_members(al_tail(al_tail(f)), AlMap{}, AlMap{}, tn)), _c(xal_t18b_chk_impl_complete(tr, al_at_c<0>(mb), al_at_c<1>(mb), ty)), _e(
            xal_t18b_chk_impl_effs(
              al_at_c<5>(tr),
              al_at_c<0>(mb),
              xal_t15_zip_map(al_at_c<2>(tr), ne, AlMap{}),
              nullptr,
              tn,
              ty
            )
          )),
          [&]() -> AlVal {
            const auto imp = xal_t18b_impure_info(tr, ty, ne);
            const auto inst = std::vector<AlVal>{
              tn,
              tup,
              ne,
              al_at_c<0>(mb),
              al_at_c<1>(mb),
              al_sym("concrete"),
              al_is_null(imp),
              imp,
            };
            return al_cons(true, std::vector<AlVal>{
              al_at_c<0>(st),
              al_at_c<1>(st),
              al_put(al_at_c<2>(st), tn, xal_append_fast(al_map_get_or(al_at_c<2>(st), tn, nullptr), al_list(inst))),
              al_at_c<3>(st),
              al_at_c<4>(st),
              al_at_c<5>(st),
              al_at_c<6>(st),
              al_at_c<7>(st),
            });
          }()
        );
      }
    }()
  );
}

/// Split a parameterized impl parameter list `(iparam ... [:where c ...])` into `#(tdecls ieps wcs)`.
// local
[[nodiscard]] AlVal xal_t18b_parse_pimpl_hdr(auto ps, auto tdecls, auto ieps) {
  if (!al_is_pair(ps)) {
    return al_cons(true, std::vector<AlVal>{al_reverse(tdecls), al_reverse(ieps), nullptr});
  } else if (al_eq(al_head(ps), al_sym(":where"))) {
    if (al_is_null(al_tail(ps))) {
      return al_cons(nullptr, "Type error: :where needs at least one constraint");
    } else {
      return al_cons(true, std::vector<AlVal>{al_reverse(tdecls), al_reverse(ieps), al_tail(ps)});
    }
  } else if (al_truthy(xal_sym_bang_p(al_head(ps)))) {
    if (al_truthy(xal_eff_var_sym_p(al_head(ps)))) {
      return xal_t18b_parse_pimpl_hdr(
        al_tail(ps),
        tdecls,
        al_cons(al_string_downcase(al_str(al_head(ps))), ieps)
      );
    } else {
      return al_cons(nullptr, al_cat("Impl error: invalid effect parameter ", al_string_downcase(al_str(al_head(ps)))));
    }
  } else if (al_is_pair(al_head(ps))) {
    return xal_t18b_parse_pimpl_hdr(al_tail(ps), al_cons(xal_t18b_strs(al_head(ps)), tdecls), ieps);
  } else {
    return xal_t18b_parse_pimpl_hdr(
      al_tail(ps),
      al_cons(al_list(al_str(al_head(ps))), tdecls),
      ieps
    );
  }
}

/// First impl effect parameter in `ieps` not occurring in effect position of any `:where` constraint in `wcs`.
// local
[[nodiscard]] AlVal xal_t18b_undetermined_iep(auto ieps, auto wcs, auto etraits) {
  if (al_is_null(ieps)) {
    return nullptr;
  } else if (xal_t18b_iep_in_where_p(al_head(ieps), wcs, etraits)) {
    return xal_t18b_undetermined_iep(al_tail(ieps), wcs, etraits);
  } else {
    return al_head(ieps);
  }
}

/// True when effect var `ep` appears in the effect argument position of at least one trait constraint in `wcs`.
// local
[[nodiscard]] bool xal_t18b_iep_in_where_p(std::string ep, auto wcs, auto etraits) {
  if (!al_is_pair(wcs)) {
    return false;
  } else {
    const auto c = al_head(wcs);
    if (al_is_pair(c) &&
      al_is_sym(al_head(c)) &&
      al_has(etraits, al_string_downcase(al_str(al_head(c))))) {
      const auto tr = al_get(etraits, al_string_downcase(al_str(al_head(c))));
      const auto ea = xal_t15_dropn(al_tail(c), xal_proper_list_len(al_at_c<1>(tr)));
      if (xal_t18b_eff_mentions_p(ea, ep)) {
        return true;
      } else {
        return xal_t18b_iep_in_where_p(ep, al_tail(wcs), etraits);
      }
    } else {
      return xal_t18b_iep_in_where_p(ep, al_tail(wcs), etraits);
    }
  }
}

/// True when effect var string `ep` occurs inside effect list/atom `e`.
// local
[[nodiscard]] bool xal_t18b_eff_mentions_p(auto e, std::string ep) {
  if (al_is_null(e)) {
    return false;
  } else if (al_is_sym(e)) {
    return al_equal(al_string_downcase(al_str(e)), ep);
  } else if (al_is_pair(e)) {
    return (xal_t18b_eff_mentions_p(al_head(e), ep) || xal_t18b_eff_mentions_p(al_tail(e), ep));
  } else {
    return false;
  }
}

/// Parse and register one parameterized impl of an effect-parameterized trait.
// local
[[nodiscard]] AlVal xal_t18b_add_pimpl(auto f, auto st) {
  const auto head = al_nth(int64_t{2}, f);
  const auto tn = al_string_downcase(al_str(al_head(head)));
  const auto tr = al_get(al_at_c<0>(st), tn);
  return xal_let_ok(
    (ph(xal_t18b_parse_pimpl_hdr(al_head(al_tail(f)), nullptr, nullptr)))(sp(
      xal_t18b_split_impl_args(
        al_tail(head),
        xal_proper_list_len(al_at_c<1>(tr)),
        xal_proper_list_len(al_at_c<2>(tr)),
        tn
      )
    ), mb(xal_t18b_impl_members(xal_t15_dropn(f, int64_t{3}), AlMap{}, AlMap{}, tn))),
    [&]() -> AlVal {
      const auto tdecls = al_at_c<0>(ph);
      const auto ieps = al_at_c<1>(ph);
      const auto wcs = al_at_c<2>(ph);
      const auto pats = al_head(sp);
      const auto peffs = al_tail(sp);
      const auto undet = xal_t18b_undetermined_iep(ieps, wcs, al_at_c<0>(st));
      if (!al_is_null(undet)) {
        return al_cons(nullptr, al_cat("Impl error: effect parameter ", undet, " of impl of trait ", tn, " is not determined by a :where constraint"));
      } else {
        return xal_let_ok(
          (ne(xal_t18b_norm_eff_list(peffs, AlMap{}, ieps, nullptr)))(_c(
            xal_t18b_chk_impl_complete(
              tr,
              al_at_c<0>(mb),
              al_at_c<1>(mb),
              xal_t18b_tuple_text(pats)
            )
          ), _e(
            xal_t18b_chk_impl_effs(
              al_at_c<5>(tr),
              al_at_c<0>(mb),
              xal_t15_zip_map(al_at_c<2>(tr), ne, AlMap{}),
              ieps,
              tn,
              xal_t18b_tuple_text(pats)
            )
          )),
          [&]() -> AlVal {
            const auto pi = std::vector<AlVal>{tn, tdecls, ieps, wcs, pats, peffs, al_at_c<0>(mb), al_at_c<1>(mb)};
            return al_cons(true, std::vector<AlVal>{
              al_at_c<0>(st),
              al_at_c<1>(st),
              al_at_c<2>(st),
              al_put(al_at_c<3>(st), tn, al_cons(pi, al_map_get_or(al_at_c<3>(st), tn, nullptr))),
              al_at_c<4>(st),
              al_at_c<5>(st),
              al_at_c<6>(st),
              al_at_c<7>(st),
            });
          }()
        );
      }
    }()
  );
}

/// True when `f` is an `(impl ...)` targeting a trait in `etraits`.
// local
[[nodiscard]] bool xal_t18b_impl_of_etrait_p(auto f, auto etraits) {
  return (al_is_pair(f) &&
    al_eq(al_head(f), al_sym("impl")) &&
    al_truthy(xal_proper_list_p(f)) &&
    (xal_proper_list_len(f) >= int64_t{2}) &&
    al_truthy([&]() -> AlVal {
      const auto h = al_if(al_truthy(xal_t15_pimpl_p(f)), [&]() { return al_nth(int64_t{2}, f); }, [&]() { return al_head(al_tail(f)); });
      return (al_is_pair(h) &&
        al_is_sym(al_head(h)) &&
        al_has(etraits, al_string_downcase(al_str(al_head(h)))));
    }()));
}

/// Collect all impls of effect-parameterized traits and index non-effect concrete impls for mixed constraints.
// local
[[nodiscard]] AlVal xal_t18b_collect_impls(auto forms, auto st) {
  if (al_is_null(forms)) {
    return al_cons(true, st);
  } else if (xal_t18b_impl_of_etrait_p(al_head(forms), al_at_c<0>(st))) {
    return xal_let_ok(
      (st2(al_if(al_truthy(xal_t15_pimpl_p(al_head(forms))), [&]() { return xal_t18b_add_pimpl(al_head(forms), st); }, [&]() { return xal_t18b_add_cimpl(al_head(forms), st); })))(),
      xal_t18b_collect_impls(al_tail(forms), st2)
    );
  } else if (al_is_pair(al_head(forms)) &&
    al_eq(al_head(al_head(forms)), al_sym("impl")) &&
    al_truthy(xal_proper_list_p(al_head(forms))) &&
    (!al_truthy(xal_t15_pimpl_p(al_head(forms)))) &&
    al_is_pair(al_head(al_tail(al_head(forms)))) &&
    al_is_sym(al_head(al_head(al_tail(al_head(forms))))) &&
    al_is_pair(al_tail(al_head(al_tail(al_head(forms)))))) {
    const auto h = al_head(al_tail(al_head(forms)));
    const auto tn = al_string_downcase(al_str(al_head(h)));
    const auto k = al_format_sexp(al_tail(h));
    return xal_t18b_collect_impls(
      al_tail(forms),
      std::vector<AlVal>{
        al_at_c<0>(st),
        al_at_c<1>(st),
        al_at_c<2>(st),
        al_at_c<3>(st),
        al_at_c<4>(st),
        al_put(al_at_c<5>(st), tn, al_cons(k, al_map_get_or(al_at_c<5>(st), tn, nullptr))),
        al_at_c<6>(st),
        al_at_c<7>(st),
      }
    );
  } else {
    return xal_t18b_collect_impls(al_tail(forms), st);
  }
}

/// First elements of a list of lists.
// local
[[nodiscard]] AlVal xal_t18b_map_car(auto xs) {
  if (!al_is_pair(xs)) {
    return nullptr;
  } else {
    return al_cons(al_head(al_head(xs)), xal_t18b_map_car(al_tail(xs)));
  }
}

/// Two impl target patterns unify (ignoring effect arguments, per Rule 11).
// local
[[nodiscard]] bool xal_t18b_unify_pos(auto p, auto q, auto vp, auto vq) {
  if (al_is_sym(p) && (!al_is_null(p)) && (!(al_is_null(al_member(al_str(p), vp))))) {
    return true;
  } else if (al_is_sym(q) && (!al_is_null(q)) && (!(al_is_null(al_member(al_str(q), vq))))) {
    return true;
  } else if (al_is_pair(p) &&
    al_is_pair(q) &&
    al_eq(al_head(p), al_head(q)) &&
    (xal_proper_list_len(p) == xal_proper_list_len(q))) {
    return xal_t18b_unify_list(al_tail(p), al_tail(q), vp, vq);
  } else {
    return al_equal(al_format_sexp(p), al_format_sexp(q));
  }
}

/// Apply `xal-t18b-unify-pos` across equal-length pattern lists.
// local
[[nodiscard]] bool xal_t18b_unify_list(auto ps, auto qs, auto vp, auto vq) {
  if (!al_is_pair(ps)) {
    return true;
  } else if (xal_t18b_unify_pos(al_head(ps), al_head(qs), vp, vq)) {
    return xal_t18b_unify_list(al_tail(ps), al_tail(qs), vp, vq);
  } else {
    return false;
  }
}

/// Coherence check (Rule 11): no two impls of one effect trait may have unifying target tuples (effects excluded).
// local
[[nodiscard]] AlVal xal_t18b_chk_overlap(auto tns, auto st) {
  if (al_is_null(tns)) {
    return al_cons(true, nullptr);
  } else {
    const auto tn = al_head(tns);
    const auto c_pats = xal_t18b_inst_pats(al_map_get_or(al_at_c<2>(st), tn, nullptr), nullptr);
    const auto p_pats = xal_t18b_pimpl_pats(al_map_get_or(al_at_c<3>(st), tn, nullptr), nullptr);
    const auto bad = xal_t18b_first_overlap(xal_append_fast(c_pats, p_pats));
    if (al_is_null(bad)) {
      return xal_t18b_chk_overlap(al_tail(tns), st);
    } else {
      return al_cons(nullptr, al_cat("Impl error: overlapping impls of trait ", tn, " for ", bad));
    }
  }
}

/// Extract `(tuple . nil)` pairs for concrete instances.
// local
[[nodiscard]] AlVal xal_t18b_inst_pats(auto is, auto acc) {
  if (al_is_null(is)) {
    return acc;
  } else if (al_eq(al_at_c<5>(al_head(is)), al_sym("concrete"))) {
    return xal_t18b_inst_pats(al_tail(is), al_cons(al_cons(al_at_c<1>(al_head(is)), nullptr), acc));
  } else {
    return xal_t18b_inst_pats(al_tail(is), acc);
  }
}

/// Extract `(pats . vars)` pairs for parameterized impls.
// local
[[nodiscard]] AlVal xal_t18b_pimpl_pats(auto pis, auto acc) {
  if (al_is_null(pis)) {
    return acc;
  } else {
    return xal_t18b_pimpl_pats(
      al_tail(pis),
      al_cons(al_cons(al_at_c<4>(al_head(pis)), xal_t18b_map_car(al_at_c<1>(al_head(pis)))), acc)
    );
  }
}

/// First overlapping pair of `(pats . vars)` entries, formatted as `(<t1>) and (<t2>)`.
// local
[[nodiscard]] AlVal xal_t18b_first_overlap(auto pats) {
  if (al_is_null(pats)) {
    return nullptr;
  } else {
    const auto hit = xal_t18b_overlap_with(al_head(pats), al_tail(pats));
    if (al_is_null(hit)) {
      return xal_t18b_first_overlap(al_tail(pats));
    } else {
      return hit;
    }
  }
}

/// Check one pattern against all later patterns.
// local
[[nodiscard]] AlVal xal_t18b_overlap_with(auto p, auto qs) {
  if (al_is_null(qs)) {
    return nullptr;
  } else if (xal_t18b_unify_list(al_head(p), al_head(al_head(qs)), al_tail(p), al_tail(al_head(qs)))) {
    return al_cat("(", xal_t18b_tuple_text(al_head(p)), ") and (", xal_t18b_tuple_text(al_head(al_head(qs))), ")");
  } else {
    return xal_t18b_overlap_with(p, al_tail(qs));
  }
}

/// Look up an instance of effect trait `tn` at exact concrete type tuple `tup`, or nil.
[[nodiscard]] AlVal xal_t18b_find_inst(std::string tn, auto tup, auto st) {
  return xal_t18b_find_inst_loop(al_map_get_or(al_at_c<2>(st), tn, nullptr), al_format_sexp(tup));
}

/// Loop helper of `xal-t18b-find-inst`.
// local
[[nodiscard]] AlVal xal_t18b_find_inst_loop(auto is, std::string k) {
  if (al_is_null(is)) {
    return nullptr;
  } else if (al_equal(al_format_sexp(al_at_c<1>(al_head(is))), k)) {
    return al_head(is);
  } else {
    return xal_t18b_find_inst_loop(al_tail(is), k);
  }
}

/// Check whether a concrete tuple `tup` satisfies plain trait `tn` in `other-impls`.
// local
[[nodiscard]] bool xal_t18b_other_impl_p(std::string tn, auto tup, auto st) {
  return (!(al_is_null(al_member(al_format_sexp(tup), al_map_get_or(al_at_c<5>(st), tn, nullptr)))));
}

/// Match a list of pattern types against concrete types over `vars`.
// local
[[nodiscard]] AlVal xal_t18b_match_list(auto ps, auto as, auto vars, auto bm, auto assocs) {
  if (!al_is_pair(ps)) {
    return al_cons(true, bm);
  } else {
    const auto r = xal_t15_match(al_head(ps), al_head(as), vars, bm, assocs);
    if (al_is_null(al_head(r))) {
      return r;
    } else {
      return xal_t18b_match_list(al_tail(ps), al_tail(as), vars, al_tail(r), assocs);
    }
  }
}

/// True when every variable in `vars` is bound in `bm`.
// local
[[nodiscard]] bool xal_t18b_all_bound(auto vars, auto bm) {
  if (al_is_null(vars)) {
    return true;
  } else if (al_has(bm, al_head(vars))) {
    return xal_t18b_all_bound(al_tail(vars), bm);
  } else {
    return false;
  }
}

/// Substitute `bm` across a list of types.
// local
[[nodiscard]] AlVal xal_t18b_tsubst_list(auto xs, auto bm) {
  if (!al_is_pair(xs)) {
    return xs;
  } else {
    return al_cons(xal_t15_tsubst(al_head(xs), bm), xal_t18b_tsubst_list(al_tail(xs), bm));
  }
}

/// Bind or variance-check effect arguments `eas` against concrete instance effects `ieffs` of trait `tr`.
// local
[[nodiscard]] AlVal xal_t18b_match_eff_args(auto eas, auto ieffs, auto eps, auto varmap, auto em, auto iep_set, std::string tn, std::string ty) {
  if (al_is_null(eas) || al_is_null(ieffs) || al_is_null(eps)) {
    return al_cons(true, em);
  } else {
    const auto ea = al_head(eas);
    const auto actual = al_head(ieffs);
    const auto ep = al_head(eps);
    if (al_truthy(xal_eff_var_sym_p(ea)) &&
      (!(al_is_null(al_member(al_string_downcase(al_str(ea)), iep_set))))) {
      const auto ev = al_string_downcase(al_str(ea));
      const auto u = xal_t18b_eff_union(al_map_get_or(em, ev, nullptr), actual);
      return xal_t18b_match_eff_args(
        al_tail(eas),
        al_tail(ieffs),
        al_tail(eps),
        varmap,
        al_put(em, ev, u),
        iep_set,
        tn,
        ty
      );
    } else {
      const auto nr = xal_t18b_eff_norm(ea, AlMap{}, nullptr);
      if (al_truthy(al_head(nr)) && xal_t18b_eff_compat_p(al_get(varmap, ep), actual, al_tail(nr))) {
        return xal_t18b_match_eff_args(
          al_tail(eas),
          al_tail(ieffs),
          al_tail(eps),
          varmap,
          em,
          iep_set,
          tn,
          ty
        );
      } else {
        return al_cons(nullptr, std::vector<AlVal>{
          tn,
          ty,
          ep,
          xal_t18b_eff_fmt(actual),
          xal_t18b_eff_fmt(al_if(al_truthy(al_head(nr)), [&]() { return al_tail(nr); }, [&]() { return nullptr; })),
          xal_t18b_var_name(al_get(varmap, ep)),
        });
      }
    }
  }
}

/// Check `:where` constraints `wcs` of a parameterized impl under `bm`, returning `(cons ok em)`.
// local
[[nodiscard]] AlVal xal_t18b_pimpl_check_cs(auto wcs, auto bm, auto em, auto ieps, auto st) {
  if (al_is_null(wcs)) {
    return al_cons(true, em);
  } else {
    const auto c = al_head(wcs);
    if (!(al_is_pair(c) && al_is_sym(al_head(c)))) {
      return al_cons(nullptr, nullptr);
    } else if (al_has(al_at_c<0>(st), al_string_downcase(al_str(al_head(c))))) {
      const auto tn2 = al_string_downcase(al_str(al_head(c)));
      const auto tr2 = al_get(al_at_c<0>(st), tn2);
      const auto n2 = xal_proper_list_len(al_at_c<1>(tr2));
      const auto m2 = xal_proper_list_len(al_at_c<2>(tr2));
      const auto tup2 = xal_t18b_tsubst_list(xal_t18b_taken(al_tail(c), n2), bm);
      const auto ea2 = xal_t18b_pad_effs(xal_t15_dropn(al_tail(c), n2), m2);
      const auto inst2 = xal_t18b_find_inst(tn2, tup2, st);
      if (al_is_null(inst2)) {
        return al_cons(nullptr, nullptr);
      } else {
        const auto mr = xal_t18b_match_eff_args(
          ea2,
          al_at_c<2>(inst2),
          al_at_c<2>(tr2),
          al_at_c<3>(tr2),
          em,
          ieps,
          tn2,
          xal_t18b_tuple_text(tup2)
        );
        if (al_is_null(al_head(mr))) {
          return al_cons(nullptr, nullptr);
        } else {
          return xal_t18b_pimpl_check_cs(al_tail(wcs), bm, al_tail(mr), ieps, st);
        }
      }
    } else {
      const auto tn2 = al_string_downcase(al_str(al_head(c)));
      const auto tup2 = xal_t18b_tsubst_list(al_tail(c), bm);
      if (xal_t18b_other_impl_p(tn2, tup2, st)) {
        return xal_t18b_pimpl_check_cs(al_tail(wcs), bm, em, ieps, st);
      } else {
        return al_cons(nullptr, nullptr);
      }
    }
  }
}

/// Check legacy single-parameter shorthand bounds in `tdecls`.
// local
[[nodiscard]] bool xal_t18b_pimpl_shorthand_ok(auto tdecls, auto bm, auto st) {
  if (al_is_null(tdecls)) {
    return true;
  } else if (xal_t18b_has_all_other(
    al_tail(al_head(tdecls)),
    al_get(bm, al_head(al_head(tdecls))),
    st
  )) {
    return xal_t18b_pimpl_shorthand_ok(al_tail(tdecls), bm, st);
  } else {
    return false;
  }
}

/// True when type `ty` implements every plain trait in `trs`.
// local
[[nodiscard]] bool xal_t18b_has_all_other(auto trs, auto ty, auto st) {
  if (al_is_null(trs)) {
    return true;
  } else if (xal_t18b_other_impl_p(al_string_downcase(al_head(trs)), al_list(ty), st)) {
    return xal_t18b_has_all_other(al_tail(trs), ty, st);
  } else {
    return false;
  }
}

/// Try instantiating parameterized impl `pi` at concrete tuple `tup`; returns concrete instance vec or nil.
// local
[[nodiscard]] AlVal xal_t18b_pimpl_try(auto pi, auto tup, auto st) {
  const auto vars = xal_t18b_map_car(al_at_c<1>(pi));
  const auto m = xal_t18b_match_list(al_at_c<4>(pi), tup, vars, AlMap{}, AlMap{});
  if (al_is_null(al_head(m)) ||
    (!(xal_t18b_all_bound(vars, al_tail(m)))) ||
    (!(xal_t18b_pimpl_shorthand_ok(al_at_c<1>(pi), al_tail(m), st)))) {
    return nullptr;
  } else {
    const auto cr = xal_t18b_pimpl_check_cs(al_at_c<3>(pi), al_tail(m), AlMap{}, al_at_c<2>(pi), st);
    if (al_is_null(al_head(cr))) {
      return nullptr;
    } else {
      const auto em = al_tail(cr);
      const auto nr = xal_t18b_norm_eff_list(al_at_c<5>(pi), em, nullptr, nullptr);
      if (al_is_null(al_head(nr))) {
        return nullptr;
      } else {
        const auto tr = al_get(al_at_c<0>(st), al_at_c<0>(pi));
        const auto ty = xal_t18b_tuple_text(tup);
        const auto sdefs = xal_t18b_subst_defs(
          al_map_keys(al_at_c<6>(pi)),
          al_at_c<6>(pi),
          al_tail(m),
          em,
          AlMap{}
        );
        const auto sbinds = xal_t18b_subst_binds(al_map_keys(al_at_c<7>(pi)), al_at_c<7>(pi), al_tail(m), AlMap{});
        const auto imp = xal_t18b_impure_info(tr, ty, al_tail(nr));
        return std::vector<AlVal>{
          al_at_c<0>(pi),
          tup,
          al_tail(nr),
          sdefs,
          sbinds,
          al_sym("param"),
          al_is_null(imp),
          imp,
        };
      }
    }
  }
}

/// Substitute type bindings `bm` and effect bindings `em` into every member def map entry.
// local
[[nodiscard]] AlVal xal_t18b_subst_defs(auto ks, auto defs, auto bm, auto em, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    return xal_t18b_subst_defs(
      al_tail(ks),
      defs,
      bm,
      em,
      al_put(acc, al_head(ks), xal_t18b_subst_def(al_get(defs, al_head(ks)), bm, em))
    );
  }
}

/// Substitute type bindings `bm` into associated-type binding map entries.
// local
[[nodiscard]] AlVal xal_t18b_subst_binds(auto ks, auto binds, auto bm, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    return xal_t18b_subst_binds(
      al_tail(ks),
      binds,
      bm,
      al_put(acc, al_head(ks), xal_t15_tsubst(al_get(binds, al_head(ks)), bm))
    );
  }
}

/// Add instance `inst` to `st` if not already present.
// local
[[nodiscard]] AlVal xal_t18b_add_inst(auto inst, auto st) {
  if (al_is_null(inst) ||
    (!(al_is_null(xal_t18b_find_inst(al_at_c<0>(inst), al_at_c<1>(inst), st))))) {
    return st;
  } else {
    return std::vector<AlVal>{
      al_at_c<0>(st),
      al_at_c<1>(st),
      al_put(al_at_c<2>(st), al_at_c<0>(inst), xal_append_fast(al_map_get_or(al_at_c<2>(st), al_at_c<0>(inst), nullptr), al_list(inst))),
      al_at_c<3>(st),
      al_at_c<4>(st),
      al_at_c<5>(st),
      al_at_c<6>(st),
      al_at_c<7>(st),
    };
  }
}

/// Collect closed type annotations from defs and impl targets as demand for parameterized impls.
// local
[[nodiscard]] AlVal xal_t18b_demand(auto forms, auto st, auto acc) {
  if (al_is_null(forms)) {
    return xal_t18b_demand_insts(al_map_keys(al_at_c<2>(st)), st, acc);
  } else if (al_is_pair(al_head(forms)) &&
    al_truthy(xal_t15c_def_head_p(al_head(al_head(forms)))) &&
    al_truthy(xal_proper_list_p(al_head(forms))) &&
    (xal_proper_list_len(al_head(forms)) >= int64_t{4}) &&
    al_is_sym(al_head(al_tail(al_head(forms))))) {
    const auto d = al_head(forms);
    const auto rest0 = al_tail(al_tail(al_tail(d)));
    const auto rt = [&]() -> AlVal {
      if (al_is_pair(rest0) &&
        al_truthy(xal_arrow_sym_p(al_head(rest0))) &&
        al_is_pair(al_tail(rest0))) {
        return al_list(al_head(al_tail(rest0)));
      } else {
        return nullptr;
      }
    }();
    return xal_t18b_demand(
      al_tail(forms),
      st,
      xal_t18b_subterms(
        xal_append_fast(xal_t18b_param_tys(al_nth(int64_t{2}, d), nullptr), rt),
        acc
      )
    );
  } else {
    return xal_t18b_demand(al_tail(forms), st, acc);
  }
}

/// Add concrete instance tuple types to the demand list.
// local
[[nodiscard]] AlVal xal_t18b_demand_insts(auto tns, auto st, auto acc) {
  if (al_is_null(tns)) {
    return acc;
  } else {
    return xal_t18b_demand_insts(
      al_tail(tns),
      st,
      xal_t18b_demand_inst_list(al_get(al_at_c<2>(st), al_head(tns)), acc)
    );
  }
}

/// Add each instance's tuple types to demand.
// local
[[nodiscard]] AlVal xal_t18b_demand_inst_list(auto is, auto acc) {
  if (al_is_null(is)) {
    return acc;
  } else {
    return xal_t18b_demand_inst_list(al_tail(is), xal_t18b_subterms(al_at_c<1>(al_head(is)), acc));
  }
}

/// Extract key-deduplicated type subterms from a type stack.
// local
[[nodiscard]] AlVal xal_t18b_subterms(auto stk, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else if (al_is_pair(al_head(stk)) &&
    al_truthy(xal_proper_list_p(al_head(stk))) &&
    al_is_sym(al_head(al_head(stk)))) {
    return xal_t18b_subterms(
      xal_append_fast(al_tail(al_head(stk)), al_tail(stk)),
      xal_t18b_add_ty(al_head(stk), acc)
    );
  } else if (al_is_sym(al_head(stk)) &&
    (!al_is_null(al_head(stk))) &&
    (!al_truthy(xal_t15_kw_p(al_head(stk)))) &&
    (!al_truthy(xal_sym_bang_p(al_head(stk))))) {
    return xal_t18b_subterms(al_tail(stk), xal_t18b_add_ty(al_head(stk), acc));
  } else {
    return xal_t18b_subterms(al_tail(stk), acc);
  }
}

/// Add `ty` to `acc` if its key is absent.
// local
[[nodiscard]] AlVal xal_t18b_add_ty(auto ty, auto acc) {
  if (xal_t18b_ty_mem(al_format_sexp(ty), acc)) {
    return acc;
  } else {
    return al_cons(ty, acc);
  }
}

/// True when key `k` matches some type in `tys`.
// local
[[nodiscard]] bool xal_t18b_ty_mem(std::string k, auto tys) {
  if (al_is_null(tys)) {
    return false;
  } else if (al_equal(al_format_sexp(al_head(tys)), k)) {
    return true;
  } else {
    return xal_t18b_ty_mem(k, al_tail(tys));
  }
}

/// Run bounded fixpoint instantiation of parameterized impls against demanded types.
// local
[[nodiscard]] AlVal xal_t18b_inst_fix(auto dem, auto st, int64_t fuel) {
  if (fuel <= int64_t{0}) {
    return st;
  } else {
    const auto st2 = xal_t18b_inst_round(al_map_keys(al_at_c<3>(st)), dem, st);
    if (xal_t18b_inst_count(al_map_keys(al_at_c<2>(st2)), st2, int64_t{0}) == xal_t18b_inst_count(al_map_keys(al_at_c<2>(st)), st, int64_t{0})) {
      return st2;
    } else {
      return xal_t18b_inst_fix(dem, st2, al_fx_sub(fuel, int64_t{1}));
    }
  }
}

/// Count total concrete instances in `st`.
// local
[[nodiscard]] int64_t xal_t18b_inst_count(auto tns, auto st, int64_t n) {
  if (al_is_null(tns)) {
    return n;
  } else {
    return xal_t18b_inst_count(
      al_tail(tns),
      st,
      al_fx_add(n, xal_proper_list_len(al_get(al_at_c<2>(st), al_head(tns))))
    );
  }
}

/// One round trying every parameterized impl over matching demanded tuples.
// local
[[nodiscard]] AlVal xal_t18b_inst_round(auto tns, auto dem, auto st) {
  if (al_is_null(tns)) {
    return st;
  } else {
    return xal_t18b_inst_round(
      al_tail(tns),
      dem,
      xal_t18b_inst_pimpls(al_get(al_at_c<3>(st), al_head(tns)), dem, st)
    );
  }
}

/// Try each parameterized impl in `pis`.
// local
[[nodiscard]] AlVal xal_t18b_inst_pimpls(auto pis, auto dem, auto st) {
  if (al_is_null(pis)) {
    return st;
  } else {
    return xal_t18b_inst_pimpls(
      al_tail(pis),
      dem,
      xal_t18b_inst_tuples(
        al_head(pis),
        xal_t18b_pimpl_cands(
          al_at_c<4>(al_head(pis)),
          xal_t18b_map_car(al_at_c<1>(al_head(pis))),
          dem
        ),
        st
      )
    );
  }
}

/// Candidate tuples for parameterized impl patterns from demanded types.
// local
[[nodiscard]] AlVal xal_t18b_pimpl_cands(auto pats, auto vars, auto dem) {
  if (al_is_null(pats)) {
    return al_list(nullptr);
  } else {
    return xal_t18b_cross(
      xal_t18b_pos_cands(al_head(pats), vars, dem, nullptr),
      xal_t18b_pimpl_cands(al_tail(pats), vars, dem),
      nullptr
    );
  }
}

/// Demanded types matching one pattern position.
// local
[[nodiscard]] AlVal xal_t18b_pos_cands(auto p, auto vars, auto dem, auto acc) {
  if (al_is_null(dem)) {
    return acc;
  } else if (al_truthy(al_head(xal_t15_match(p, al_head(dem), vars, AlMap{}, AlMap{})))) {
    return xal_t18b_pos_cands(p, vars, al_tail(dem), al_cons(al_head(dem), acc));
  } else {
    return xal_t18b_pos_cands(p, vars, al_tail(dem), acc);
  }
}

/// Bounded Cartesian product.
// local
[[nodiscard]] AlVal xal_t18b_cross(auto xs, auto rest, auto acc) {
  if (al_is_null(xs) || (xal_proper_list_len(acc) > int64_t{256})) {
    return acc;
  } else {
    return xal_t18b_cross(
      al_tail(xs),
      rest,
      xal_append_fast(xal_t18b_cons_each(al_head(xs), rest, nullptr), acc)
    );
  }
}

/// Prefix `x` onto each tuple in `ts`.
// local
[[nodiscard]] AlVal xal_t18b_cons_each(auto x, auto ts, auto acc) {
  if (al_is_null(ts)) {
    return acc;
  } else {
    return xal_t18b_cons_each(x, al_tail(ts), al_cons(al_cons(x, al_head(ts)), acc));
  }
}

/// Try `pi` on every candidate tuple in `tuples`.
// local
[[nodiscard]] AlVal xal_t18b_inst_tuples(auto pi, auto tuples, auto st) {
  if (al_is_null(tuples)) {
    return st;
  } else {
    return xal_t18b_inst_tuples(
      pi,
      al_tail(tuples),
      xal_t18b_add_inst(xal_t18b_pimpl_try(pi, al_head(tuples), st), st)
    );
  }
}

/// Try serving an on-demand missing instance `(tn . tup)` from parameterized impls.
// local
[[nodiscard]] AlVal xal_t18b_serve_need(auto need, auto st) {
  return xal_t18b_serve_loop(
    al_map_get_or(al_at_c<3>(st), al_head(need), nullptr),
    al_tail(need),
    st
  );
}

/// Loop helper of `xal-t18b-serve-need`.
// local
[[nodiscard]] AlVal xal_t18b_serve_loop(auto pis, auto tup, auto st) {
  if (al_is_null(pis)) {
    return nullptr;
  } else {
    const auto i = xal_t18b_pimpl_try(al_head(pis), tup, st);
    if (al_is_null(i)) {
      return xal_t18b_serve_loop(al_tail(pis), tup, st);
    } else {
      return i;
    }
  }
}

/// Split generic header `(g ... [:where c ...])` into `#(name tvars geps cs)`.
// local
[[nodiscard]] AlVal xal_t18b_parse_gen_hdr(auto hdr) {
  const auto g = al_string_downcase(al_str(al_head(hdr)));
  const auto sw = xal_t18b_split_where(al_tail(hdr), nullptr);
  return xal_t18b_split_gen_pre(
    al_head(sw),
    g,
    nullptr,
    nullptr,
    al_if(al_eq(al_tail(sw), al_sym("none")), [&]() { return nullptr; }, [&]() { return al_tail(sw); })
  );
}

/// Split a list at `:where` into `(cons pre post)` (`'none` if absent).
// local
[[nodiscard]] AlVal xal_t18b_split_where(auto xs, auto acc) {
  if (!al_is_pair(xs)) {
    return al_cons(al_reverse(acc), al_sym("none"));
  } else if (al_eq(al_head(xs), al_sym(":where"))) {
    return al_cons(al_reverse(acc), al_tail(xs));
  } else {
    return xal_t18b_split_where(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Partition generic pre-`:where` params into type vars, shorthand constraints, and effect vars.
// local
[[nodiscard]] AlVal xal_t18b_split_gen_pre(auto ps, std::string g, auto tvs, auto eps, auto cs) {
  if (!al_is_pair(ps)) {
    return std::vector<AlVal>{g, al_reverse(tvs), al_reverse(eps), cs};
  } else if (al_truthy(xal_sym_bang_p(al_head(ps)))) {
    return xal_t18b_split_gen_pre(
      al_tail(ps),
      g,
      tvs,
      al_cons(al_string_downcase(al_str(al_head(ps))), eps),
      cs
    );
  } else if (al_is_pair(al_head(ps)) && al_is_sym(al_head(al_head(ps)))) {
    return xal_t18b_split_gen_pre(
      al_tail(ps),
      g,
      al_cons(al_str(al_head(al_head(ps))), tvs),
      eps,
      xal_t18b_shorthand_cs(al_tail(al_head(ps)), al_head(al_head(ps)), cs)
    );
  } else if (al_is_sym(al_head(ps)) && (!al_is_null(al_head(ps)))) {
    return xal_t18b_split_gen_pre(al_tail(ps), g, al_cons(al_str(al_head(ps)), tvs), eps, cs);
  } else {
    return xal_t18b_split_gen_pre(al_tail(ps), g, tvs, eps, cs);
  }
}

/// Expand `(a T1 T2)` into `(T1 a)` and `(T2 a)` constraints.
// local
[[nodiscard]] AlVal xal_t18b_shorthand_cs(auto trs, auto v, auto cs) {
  if (!al_is_pair(trs)) {
    return cs;
  } else {
    return xal_t18b_shorthand_cs(al_tail(trs), v, al_cons(al_list(al_head(trs), v), cs));
  }
}

/// True when constraint list `cs` mentions at least one trait in `etraits`.
// local
[[nodiscard]] bool xal_t18b_cs_uses_etrait_p(auto cs, auto etraits) {
  if (!al_is_pair(cs)) {
    return false;
  } else if (al_is_pair(al_head(cs)) &&
    al_is_sym(al_head(al_head(cs))) &&
    al_has(etraits, al_string_downcase(al_str(al_head(al_head(cs)))))) {
    return true;
  } else {
    return xal_t18b_cs_uses_etrait_p(al_tail(cs), etraits);
  }
}

/// Validate every constraint of an effect-trait constrained generic `g`.
// local
[[nodiscard]] AlVal xal_t18b_chk_gen_cs(auto cs, auto geps, auto st, std::string g) {
  if (al_is_null(cs)) {
    return al_cons(true, nullptr);
  } else if (!(al_is_pair(al_head(cs)) &&
    al_truthy(xal_proper_list_p(al_head(cs))) &&
    al_is_sym(al_head(al_head(cs))))) {
    return al_cons(nullptr, al_cat("Type error: malformed constraint in ", g));
  } else if (al_eq(al_head(al_head(cs)), al_sym("="))) {
    if ((xal_proper_list_len(al_head(cs)) == int64_t{3}) &&
      al_is_pair(al_head(al_tail(al_head(cs)))) &&
      al_is_sym(al_head(al_head(al_tail(al_head(cs))))) &&
      al_has(al_at_c<6>(st), al_str(al_head(al_head(al_tail(al_head(cs))))))) {
      return xal_t18b_chk_gen_cs(al_tail(cs), geps, st, g);
    } else {
      return al_cons(nullptr, al_cat("Type error: malformed equality constraint in ", g));
    }
  } else if (al_has(al_at_c<0>(st), al_string_downcase(al_str(al_head(al_head(cs)))))) {
    const auto tn = al_string_downcase(al_str(al_head(al_head(cs))));
    const auto tr = al_get(al_at_c<0>(st), tn);
    const auto n = xal_proper_list_len(al_at_c<1>(tr));
    const auto m = xal_proper_list_len(al_at_c<2>(tr));
    const auto argc = xal_proper_list_len(al_tail(al_head(cs)));
    if ((argc < n) || (argc > al_fx_add(n, m))) {
      return al_cons(nullptr, al_cat("Type error: trait ", tn, " expects ", al_str(n), " type arguments, got ", al_str(argc)));
    } else {
      const auto ea = xal_t15_dropn(al_tail(al_head(cs)), n);
      const auto bad = xal_t18b_first_undecl_eff(ea, geps);
      if (!al_is_null(bad)) {
        return al_cons(nullptr, al_cat("Type error: undeclared effect variable ", bad, " in :where of ", g));
      } else {
        return xal_t18b_chk_gen_cs(al_tail(cs), geps, st, g);
      }
    }
  } else {
    return xal_t18b_chk_gen_cs(al_tail(cs), geps, st, g);
  }
}

/// Solve a constraint list over all instances (pure and impure), returning a list of `#(tm em imp)` solutions.
// local
[[nodiscard]] AlVal xal_t18b_solve_cs(auto cs, auto tvars, auto geps, auto sols, auto st) {
  if (al_is_null(sols) || al_is_null(cs)) {
    return sols;
  } else if (xal_proper_list_len(sols) > int64_t{64}) {
    return sols;
  } else {
    return xal_t18b_solve_cs(
      al_tail(cs),
      tvars,
      geps,
      xal_t18b_solve_one(al_head(cs), tvars, geps, sols, st, nullptr),
      st
    );
  }
}

/// Extend every partial solution by one constraint `c`.
// local
[[nodiscard]] AlVal xal_t18b_solve_one(auto c, auto tvars, auto geps, auto sols, auto st, auto acc) {
  if (al_is_null(sols)) {
    return acc;
  } else {
    return xal_t18b_solve_one(
      c,
      tvars,
      geps,
      al_tail(sols),
      st,
      xal_append_fast(xal_t18b_ext_sol(c, tvars, geps, al_head(sols), st), acc)
    );
  }
}

/// All extensions of one partial solution `#(tm em imp)` by constraint `c`.
// local
[[nodiscard]] AlVal xal_t18b_ext_sol(auto c, auto tvars, auto geps, auto sol, auto st) {
  const auto tn = al_string_downcase(al_str(al_head(c)));
  const auto tm = al_at_c<0>(sol);
  const auto em = al_at_c<1>(sol);
  const auto imp = al_at_c<2>(sol);
  if (al_eq(al_head(c), al_sym("="))) {
    const auto a = xal_t18b_norm_proj(xal_t15_tsubst(al_head(al_tail(c)), tm), st);
    const auto b = xal_t18b_norm_proj(xal_t15_tsubst(al_nth(int64_t{2}, c), tm), st);
    if (al_truthy(al_head(a)) &&
      al_truthy(al_head(b)) &&
      al_equal(al_format_sexp(al_tail(a)), al_format_sexp(al_tail(b)))) {
      return al_list(sol);
    } else {
      return nullptr;
    }
  } else if (al_has(al_at_c<0>(st), tn)) {
    const auto tr = al_get(al_at_c<0>(st), tn);
    const auto n = xal_proper_list_len(al_at_c<1>(tr));
    const auto m = xal_proper_list_len(al_at_c<2>(tr));
    const auto targs = xal_t18b_taken(al_tail(c), n);
    const auto eargs = xal_t18b_pad_effs(xal_t15_dropn(al_tail(c), n), m);
    return xal_t18b_ext_etrait(
      tr,
      targs,
      eargs,
      tvars,
      geps,
      tm,
      em,
      imp,
      al_map_get_or(al_at_c<2>(st), tn, nullptr),
      nullptr
    );
  } else {
    const auto tup = xal_t18b_tsubst_list(al_tail(c), tm);
    if (xal_t18b_other_impl_p(tn, tup, st)) {
      return al_list(sol);
    } else {
      return nullptr;
    }
  }
}

/// Extend a solution over every instance of effect trait `tr` matching `targs` and `eargs`.
// local
[[nodiscard]] AlVal xal_t18b_ext_etrait(auto tr, auto targs, auto eargs, auto tvars, auto geps, auto tm, auto em, auto imp, auto is, auto acc) {
  if (al_is_null(is)) {
    return acc;
  } else {
    const auto inst = al_head(is);
    const auto m = xal_t18b_match_list(targs, al_at_c<1>(inst), tvars, tm, AlMap{});
    if (al_is_null(al_head(m))) {
      return xal_t18b_ext_etrait(tr, targs, eargs, tvars, geps, tm, em, imp, al_tail(is), acc);
    } else {
      const auto er = xal_t18b_match_eff_args(
        eargs,
        al_at_c<2>(inst),
        al_at_c<2>(tr),
        al_at_c<3>(tr),
        em,
        geps,
        al_at_c<0>(tr),
        xal_t18b_tuple_text(al_at_c<1>(inst))
      );
      if (al_is_null(al_head(er))) {
        return xal_t18b_ext_etrait(tr, targs, eargs, tvars, geps, tm, em, imp, al_tail(is), acc);
      } else {
        const auto imp2 = al_if((!al_is_null(imp)), [&]() { return imp; }, [&]() { return al_at_c<7>(inst); });
        return xal_t18b_ext_etrait(
          tr,
          targs,
          eargs,
          tvars,
          geps,
          tm,
          em,
          imp,
          al_tail(is),
          al_cons(std::vector<AlVal>{al_tail(m), al_tail(er), imp2}, acc)
        );
      }
    }
  }
}

/// Normalize an associated-type projection `(Assoc T ...)` through the effect-trait instance table.
// local
[[nodiscard]] AlVal xal_t18b_norm_proj(auto ty, auto st) {
  if (!al_is_pair(ty)) {
    return al_cons(true, ty);
  } else if (al_eq(al_head(ty), al_sym("quote"))) {
    return al_cons(true, ty);
  } else if (al_is_sym(al_head(ty)) && al_has(al_at_c<6>(st), al_str(al_head(ty)))) {
    const auto an = al_str(al_head(ty));
    const auto tn = al_get(al_at_c<6>(st), an);
    const auto inst = xal_t18b_find_inst(tn, al_tail(ty), st);
    if (al_is_null(inst)) {
      return al_cons(nullptr, al_cat("Type error: projection (", an, " ", xal_t18b_tuple_text(al_tail(ty)), ") has no impl"));
    } else {
      return al_cons(true, al_map_get_or(al_at_c<4>(inst), an, nullptr));
    }
  } else {
    return al_cons(true, ty);
  }
}

/// Collect constrained type variables appearing in `cs`.
// local
[[nodiscard]] AlVal xal_t18b_cs_vars(auto cs, auto tvars, auto acc) {
  if (al_is_null(cs)) {
    return acc;
  } else {
    return xal_t18b_cs_vars(al_tail(cs), tvars, xal_t18b_vars_in(al_list(al_head(cs)), tvars, acc));
  }
}

/// Collect variables from `tvars` occurring in `stk`.
// local
[[nodiscard]] AlVal xal_t18b_vars_in(auto stk, auto tvars, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else if (al_is_pair(al_head(stk))) {
    return xal_t18b_vars_in(
      al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))),
      tvars,
      acc
    );
  } else if (al_is_sym(al_head(stk)) &&
    (!al_is_null(al_head(stk))) &&
    (!(al_is_null(al_member(al_str(al_head(stk)), tvars)))) &&
    al_is_null(al_member(al_str(al_head(stk)), acc))) {
    return xal_t18b_vars_in(al_tail(stk), tvars, al_cons(al_str(al_head(stk)), acc));
  } else {
    return xal_t18b_vars_in(al_tail(stk), tvars, acc);
  }
}

/// Deduplicate full solutions and mark each with `pure-p` (checking the generic's own substituted effect clause too).
// local
[[nodiscard]] AlVal xal_t18b_finish_sols(auto sols, auto cvars, auto f, auto geps, auto acc, auto seen) {
  if (al_is_null(sols)) {
    return al_reverse(acc);
  } else {
    const auto s = al_head(sols);
    const auto tm = al_at_c<0>(s);
    const auto em = al_at_c<1>(s);
    const auto imp = al_at_c<2>(s);
    if (!(xal_t18b_all_bound(cvars, tm))) {
      return xal_t18b_finish_sols(al_tail(sols), cvars, f, geps, acc, seen);
    } else {
      const auto k = al_format_sexp(xal_t18b_sol_tuple(tm, cvars));
      if (al_has(seen, k)) {
        return xal_t18b_finish_sols(al_tail(sols), cvars, f, geps, acc, seen);
      } else {
        const auto de = xal_t18b_def_eff(f, em, nullptr);
        const auto pure_p = al_and(
          al_is_null(imp),
          [&]() -> AlVal {
            return al_and(al_head(de), [&]() -> AlVal { return al_is_null(al_tail(de)); });
          }
        );
        return xal_t18b_finish_sols(
          al_tail(sols),
          cvars,
          f,
          geps,
          al_cons(std::vector<AlVal>{tm, em, pure_p, imp}, acc),
          al_put(seen, k, true)
        );
      }
    }
  }
}

/// Tuple of bound types for `cvars` in order.
// local
[[nodiscard]] AlVal xal_t18b_sol_tuple(auto tm, auto cvars) {
  if (al_is_null(cvars)) {
    return nullptr;
  } else {
    return al_cons(al_get(tm, al_head(cvars)), xal_t18b_sol_tuple(tm, al_tail(cvars)));
  }
}

/// Collect and solve every constrained generic in `forms` whose constraints mention an effect trait.
// local
[[nodiscard]] AlVal xal_t18b_collect_gens(auto forms, auto st, auto gens) {
  if (al_is_null(forms)) {
    return al_cons(true, gens);
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_truthy(xal_t15c_def_head_p(al_head(f))) &&
      al_is_pair(al_tail(f)) &&
      al_is_pair(al_head(al_tail(f))) &&
      al_truthy(xal_proper_list_p(al_head(al_tail(f))))) {
      const auto gh = xal_t18b_parse_gen_hdr(al_head(al_tail(f)));
      const auto g = al_at_c<0>(gh);
      const auto tvars = al_at_c<1>(gh);
      const auto geps = al_at_c<2>(gh);
      const auto cs = al_at_c<3>(gh);
      if (!(xal_t18b_cs_uses_etrait_p(cs, al_at_c<0>(st)))) {
        return xal_t18b_collect_gens(al_tail(forms), st, gens);
      } else {
        return xal_let_ok(
          (_c(xal_t18b_chk_gen_cs(cs, geps, st, g)))(),
          [&]() -> AlVal {
            const auto cvars = xal_t18b_cs_vars(cs, tvars, nullptr);
            const auto raw = xal_t18b_solve_cs(
              cs,
              tvars,
              geps,
              al_list(std::vector<AlVal>{AlMap{}, AlMap{}, nullptr}),
              st
            );
            const auto sols = xal_t18b_finish_sols(raw, cvars, f, geps, nullptr, AlMap{});
            return xal_t18b_collect_gens(
              al_tail(forms),
              st,
              al_put(gens, g, std::vector<AlVal>{g, tvars, geps, cvars, cs, f, sols})
            );
          }()
        );
      }
    } else {
      return xal_t18b_collect_gens(al_tail(forms), st, gens);
    }
  }
}

/// Index of last `/` in string `s`, or -1 if absent (used for module-flattened `m/make-s` constructors).
// local
[[nodiscard]] int64_t xal_t18b_last_slash(std::string s, int64_t i, int64_t last) {
  if (i >= al_len(s)) {
    return last;
  } else if (al_at(s, i) == int64_t{47}) {
    return xal_t18b_last_slash(s, al_fx_add(i, int64_t{1}), i);
  } else {
    return xal_t18b_last_slash(s, al_fx_add(i, int64_t{1}), last);
  }
}

/// Register struct constructor (`make-s` and module-flattened `m/make-s`) and field-accessor signatures into `sigs`.
// local
[[nodiscard]] AlVal xal_t18b_struct_sigs(auto f, auto sigs) {
  const auto hdr = al_head(al_tail(f));
  const auto is_p = al_and(al_is_pair(hdr), [&]() -> AlVal { return xal_proper_list_p(hdr); });
  const auto sn = al_if(al_truthy(is_p), [&]() { return al_head(hdr); }, [&]() { return hdr; });
  const auto raw_tps = al_if(al_truthy(is_p), [&]() { return al_tail(hdr); }, [&]() { return nullptr; });
  const auto tvs = xal_t18b_struct_tvs(raw_tps, nullptr);
  const auto self_ty = al_if(al_truthy(is_p), [&]() { return hdr; }, [&]() { return sn; });
  const auto fs = [&]() -> AlVal {
    if (al_is_pair(al_tail(al_tail(f))) &&
      al_is_pair(al_head(al_tail(al_tail(f)))) &&
      al_is_pair(al_head(al_head(al_tail(al_tail(f)))))) {
      return al_head(al_tail(al_tail(f)));
    } else {
      return al_tail(al_tail(f));
    }
  }();
  const auto ftys = xal_t18b_param_tys(fs, nullptr);
  const auto sstr = al_string_downcase(al_str(sn));
  const auto sl = xal_t18b_last_slash(sstr, int64_t{0}, int64_t{-1});
  const auto ctor_sig = al_list(tvs, ftys, self_ty);
  const auto s1 = al_put(sigs, al_cat("make-", sstr), ctor_sig);
  const auto s2 = al_if((sl >= int64_t{0}), [&]() { return al_put(s1, al_cat(al_sub(sstr, int64_t{0}, al_fx_add(sl, int64_t{1})), "make-", al_sub(sstr, al_fx_add(sl, int64_t{1}), al_len(sstr))), ctor_sig); }, [&]() { return s1; });
  return xal_t18b_struct_acc_sigs(sstr, tvs, self_ty, fs, s2);
}

/// Extract type-variable names (excluding effect variables) from a struct header tail.
// local
[[nodiscard]] AlVal xal_t18b_struct_tvs(auto ps, auto acc) {
  if (!al_is_pair(ps)) {
    return al_reverse(acc);
  } else if (al_is_sym(al_head(ps)) &&
    (!al_is_null(al_head(ps))) &&
    (!al_truthy(xal_sym_bang_p(al_head(ps))))) {
    return xal_t18b_struct_tvs(al_tail(ps), al_cons(al_str(al_head(ps)), acc));
  } else {
    return xal_t18b_struct_tvs(al_tail(ps), acc);
  }
}

/// Register `struct-field` accessor and `struct-with-field` updater signatures for each field.
// local
[[nodiscard]] AlVal xal_t18b_struct_acc_sigs(std::string sstr, auto tvs, auto self_ty, auto fs, auto sigs) {
  if (!al_is_pair(fs)) {
    return sigs;
  } else {
    const auto fl = al_head(fs);
    if (al_is_pair(fl) && al_is_sym(al_head(fl)) && al_is_pair(al_tail(fl))) {
      const auto fn = al_string_downcase(al_str(al_head(fl)));
      const auto ft = al_head(al_tail(fl));
      const auto s1 = al_put(sigs, al_cat(sstr, "-", fn), al_list(tvs, al_list(self_ty), ft));
      const auto s2 = al_put(s1, al_cat(sstr, "-with-", fn), al_list(tvs, al_list(self_ty, ft), self_ty));
      return xal_t18b_struct_acc_sigs(sstr, tvs, self_ty, al_tail(fs), s2);
    } else {
      return xal_t18b_struct_acc_sigs(sstr, tvs, self_ty, al_tail(fs), sigs);
    }
  }
}

/// Collect plain def and struct constructor/accessor signatures `(tvars ptys ret)` for local type inference.
// local
[[nodiscard]] AlVal xal_t18b_collect_psigs(auto forms, auto gens, auto sigs) {
  if (al_is_null(forms)) {
    return sigs;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      (al_eq(al_head(f), al_sym("struct")) || al_eq(al_head(f), al_sym("defstruct"))) &&
      al_truthy(xal_proper_list_p(f)) &&
      al_is_pair(al_tail(f))) {
      return xal_t18b_collect_psigs(al_tail(forms), gens, xal_t18b_struct_sigs(f, sigs));
    } else if (al_is_pair(f) &&
      al_truthy(xal_t15c_def_head_p(al_head(f))) &&
      al_truthy(xal_proper_list_p(f)) &&
      (xal_proper_list_len(f) >= int64_t{4}) &&
      al_truthy(xal_proper_list_p(al_nth(int64_t{2}, f)))) {
      const auto hdr = al_head(al_tail(f));
      const auto nm = al_if(al_is_pair(hdr), [&]() { return al_head(hdr); }, [&]() { return hdr; });
      const auto low = al_if(al_is_sym(nm), [&]() { return al_string_downcase(al_str(nm)); }, [&]() { return ""; });
      const auto rest0 = al_tail(al_tail(al_tail(f)));
      const auto rt = [&]() -> AlVal {
        if (al_is_pair(rest0) &&
          al_truthy(xal_arrow_sym_p(al_head(rest0))) &&
          al_is_pair(al_tail(rest0))) {
          return al_head(al_tail(rest0));
        } else {
          return nullptr;
        }
      }();
      return xal_t18b_collect_psigs(
        al_tail(forms),
        gens,
        [&]() -> AlVal {
          if (al_is_sym(nm) && (!(al_has(gens, low)))) {
            return al_put(sigs, low, al_list(
              al_if(al_is_pair(hdr), [&]() { return al_at_c<1>(xal_t18b_parse_gen_hdr(hdr)); }, [&]() { return nullptr; }),
              xal_t18b_param_tys(al_nth(int64_t{2}, f), nullptr),
              rt
            ));
          } else {
            return sigs;
          }
        }()
      );
    } else {
      return xal_t18b_collect_psigs(al_tail(forms), gens, sigs);
    }
  }
}

/// True when def form `f` declares a concrete capability clause (and no contracts).
// local
[[nodiscard]] bool xal_t18b_uncontracted_eff_def_p(auto f) {
  if (!(al_is_pair(f) &&
    al_truthy(xal_t15c_def_head_p(al_head(f))) &&
    al_truthy(xal_proper_list_p(f)) &&
    (xal_proper_list_len(f) >= int64_t{4}))) {
    return false;
  } else {
    const auto rest0 = al_tail(al_tail(al_tail(f)));
    const auto rest1 = [&]() -> AlVal {
      if (al_is_pair(rest0) &&
        al_truthy(xal_arrow_sym_p(al_head(rest0))) &&
        al_is_pair(al_tail(rest0))) {
        return al_tail(al_tail(rest0));
      } else {
        return rest0;
      }
    }();
    return (al_is_pair(rest1) &&
      al_truthy(xal_t15c_cap_form_p(al_head(rest1))) &&
      al_is_pair(al_tail(rest1)) &&
      (!xal_t18b_has_contract_p(al_tail(rest1))));
  }
}

/// True when any leading clause of a def body is `requires`, `ensures`, or `decreases`.
// local
[[nodiscard]] bool xal_t18b_has_contract_p(auto xs) {
  if (!al_is_pair(xs)) {
    return false;
  } else if (al_is_pair(al_head(xs)) &&
    al_is_sym(al_head(al_head(xs))) &&
    al_truthy([&]() -> AlVal {
      const auto h = al_string_downcase(al_str(al_head(al_head(xs))));
      return (al_equal(h, "requires") || al_equal(h, "ensures") || al_equal(h, "decreases"));
    }())) {
    return true;
  } else {
    return false;
  }
}

/// Map lowercased top-level def names to their forms and seed requested targets when `roots` is nil.
// local
[[nodiscard]] AlVal xal_t18b_reach_seeds(auto forms, auto defs, auto seeds) {
  if (al_is_null(forms)) {
    return al_cons(defs, seeds);
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_truthy(xal_t15c_def_head_p(al_head(f))) && al_is_pair(al_tail(f))) {
      const auto hdr = al_head(al_tail(f));
      const auto nm = al_if(al_is_pair(hdr), [&]() { return al_head(hdr); }, [&]() { return hdr; });
      const auto low = al_if(al_is_sym(nm), [&]() { return al_string_downcase(al_str(nm)); }, [&]() { return ""; });
      const auto defs2 = al_if((al_len(low) > int64_t{0}), [&]() { return al_put(defs, low, f); }, [&]() { return defs; });
      const auto eff_only = xal_t18b_uncontracted_eff_def_p(f);
      return xal_t18b_reach_seeds(
        al_tail(forms),
        defs2,
        al_if(al_truthy(eff_only), [&]() { return seeds; }, [&]() { return al_cons(f, seeds); })
      );
    } else if (al_is_pair(f) &&
      al_truthy(al_member(al_head(f), sexp(al_sym("law"), al_sym("bidi-law"), al_sym("verify-theorem"))))) {
      return xal_t18b_reach_seeds(al_tail(forms), defs, al_cons(f, seeds));
    } else if (al_is_pair(f) &&
      (!(al_truthy(al_member(al_head(f), sexp(
        al_sym("trait"),
        al_sym("impl"),
        al_sym("struct"),
        al_sym("defstruct"),
        al_sym("data"),
        al_sym("type"),
        al_sym("export"),
        al_sym("export-c"),
        al_sym("extern-c")
      )))))) {
      return xal_t18b_reach_seeds(al_tail(forms), defs, al_cons(f, seeds));
    } else {
      return xal_t18b_reach_seeds(al_tail(forms), defs, seeds);
    }
  }
}

/// Match requested `--roots` names against lowercased def keys (exact or `m/root` suffix).
// local
[[nodiscard]] AlVal xal_t18b_match_root(std::string r, auto keys, auto acc) {
  if (al_is_null(keys)) {
    return acc;
  } else {
    const auto k = al_head(keys);
    const auto rl = al_string_downcase(r);
    const auto hit = (al_equal(k, rl) ||
      ((al_len(k) > al_len(rl)) &&
        al_equal(al_sub(k, al_fx_sub(al_len(k), al_fx_add(al_len(rl), int64_t{1})), al_len(k)), al_cat("/", rl))));
    return xal_t18b_match_root(
      r,
      al_tail(keys),
      al_if(al_truthy(hit), [&]() { return al_cons(k, acc); }, [&]() { return acc; })
    );
  }
}

/// Collect seed forms and initial reach map from explicit `--roots` names.
// local
[[nodiscard]] AlVal xal_t18b_root_seeds(auto roots, auto defs, auto seeds, auto reach) {
  if (al_is_null(roots)) {
    return al_cons(seeds, reach);
  } else {
    const auto ms = xal_t18b_match_root(al_head(roots), al_map_keys(defs), nullptr);
    return xal_t18b_root_seeds(
      al_tail(roots),
      defs,
      xal_t18b_add_root_forms(ms, defs, seeds),
      xal_t18b_add_root_keys(ms, reach)
    );
  }
}

/// Add matched root forms to seed worklist.
// local
[[nodiscard]] AlVal xal_t18b_add_root_forms(auto ms, auto defs, auto acc) {
  if (al_is_null(ms)) {
    return acc;
  } else {
    return xal_t18b_add_root_forms(al_tail(ms), defs, al_cons(al_get(defs, al_head(ms)), acc));
  }
}

/// Mark matched root keys in `reach`.
// local
[[nodiscard]] AlVal xal_t18b_add_root_keys(auto ms, auto reach) {
  if (al_is_null(ms)) {
    return reach;
  } else {
    return xal_t18b_add_root_keys(al_tail(ms), al_put(reach, al_head(ms), true));
  }
}

/// Compute conservative transitive call-graph closure of reachable top-level def names from `seeds`.
// local
[[nodiscard]] AlVal xal_t18b_reach_close(auto stk, auto defs, auto reach) {
  if (al_is_null(stk)) {
    return reach;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_pair(x)) {
      if (al_eq(al_head(x), al_sym("quote"))) {
        return xal_t18b_reach_close(rem, defs, reach);
      } else {
        return xal_t18b_reach_close(al_cons(al_head(x), al_cons(al_tail(x), rem)), defs, reach);
      }
    } else if (al_is_sym(x) && (!al_is_null(x))) {
      const auto low = al_string_downcase(al_str(x));
      if (al_has(defs, low) && (!(al_has(reach, low)))) {
        return xal_t18b_reach_close(al_cons(al_get(defs, low), rem), defs, al_put(reach, low, true));
      } else {
        return xal_t18b_reach_close(rem, defs, reach);
      }
    } else {
      return xal_t18b_reach_close(rem, defs, reach);
    }
  }
}

/// Compute reachable def names: from explicit `--roots` when non-nil, else from all pure/contracted defs, laws, and exprs.
// local
[[nodiscard]] AlVal xal_t18b_compute_reach(auto forms, auto roots) {
  const auto ds = xal_t18b_reach_seeds(forms, AlMap{}, nullptr);
  const auto defs = al_head(ds);
  if (al_is_null(roots)) {
    return xal_t18b_reach_close(al_tail(ds), defs, xal_t18b_mark_seed_defs(al_tail(ds), AlMap{}));
  } else {
    const auto rs = xal_t18b_root_seeds(roots, defs, nullptr, AlMap{});
    return xal_t18b_reach_close(al_head(rs), defs, al_tail(rs));
  }
}

/// Mark every seed def's lowercased name in `reach`.
// local
[[nodiscard]] AlVal xal_t18b_mark_seed_defs(auto seeds, auto reach) {
  if (al_is_null(seeds)) {
    return reach;
  } else {
    const auto f = al_head(seeds);
    return xal_t18b_mark_seed_defs(
      al_tail(seeds),
      [&]() -> AlVal {
        if (al_is_pair(f) && al_truthy(xal_t15c_def_head_p(al_head(f))) && al_is_pair(al_tail(f))) {
          const auto nm = al_if(al_is_pair(al_head(al_tail(f))), [&]() { return al_head(al_head(al_tail(f))); }, [&]() { return al_head(al_tail(f)); });
          if (al_is_sym(nm)) {
            return al_put(reach, al_string_downcase(al_str(nm)), true);
          } else {
            return reach;
          }
        } else {
          return reach;
        }
      }()
    );
  }
}

/// Fail closed on any `(dyn <t>)` or `(pack-dyn <t> ...)` in any requested/reachable form (Section 10.1 lean text).
// local
[[nodiscard]] AlVal xal_t18b_chk_reach_dyn(auto forms, auto reach, auto dts, auto has_roots) {
  if (al_is_null(forms)) {
    return al_cons(true, nullptr);
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_truthy(xal_t15c_def_head_p(al_head(f))) && al_is_pair(al_tail(f))) {
      const auto nm = al_if(al_is_pair(al_head(al_tail(f))), [&]() { return al_head(al_head(al_tail(f))); }, [&]() { return al_head(al_tail(f)); });
      const auto low = al_if(al_is_sym(nm), [&]() { return al_string_downcase(al_str(nm)); }, [&]() { return ""; });
      if (!(al_has(reach, low))) {
        return xal_t18b_chk_reach_dyn(al_tail(forms), reach, dts, has_roots);
      } else {
        const auto hit = xal_t18b_find_dyn_work(al_list(al_tail(al_tail(f))), dts);
        if (!al_is_null(hit)) {
          return al_cons(nullptr, al_cat("Unmodelled dyn type (dyn ", hit, ") in defun ", low));
        } else {
          return xal_t18b_chk_reach_dyn(al_tail(forms), reach, dts, has_roots);
        }
      }
    } else if ((!al_truthy(has_roots)) &&
      al_is_pair(f) &&
      al_truthy(al_member(al_head(f), sexp(al_sym("law"), al_sym("bidi-law"), al_sym("verify-theorem")))) &&
      al_is_pair(al_tail(f))) {
      const auto hit = xal_t18b_find_dyn_work(al_list(al_tail(al_tail(f))), dts);
      if (!al_is_null(hit)) {
        return al_cons(nullptr, al_cat("Unmodelled dyn type (dyn ", hit, ") in law ", al_string_downcase(al_str(al_head(al_tail(f))))));
      } else {
        return xal_t18b_chk_reach_dyn(al_tail(forms), reach, dts, has_roots);
      }
    } else if ((!al_truthy(has_roots)) &&
      al_is_pair(f) &&
      (!(al_truthy(al_member(al_head(f), sexp(
        al_sym("trait"),
        al_sym("impl"),
        al_sym("struct"),
        al_sym("defstruct"),
        al_sym("data"),
        al_sym("type"),
        al_sym("export"),
        al_sym("export-c"),
        al_sym("extern-c")
      )))))) {
      const auto hit = xal_t18b_find_dyn_work(al_list(f), dts);
      if (!al_is_null(hit)) {
        return al_cons(nullptr, al_cat("Unmodelled dyn type (dyn ", hit, ") in top-level"));
      } else {
        return xal_t18b_chk_reach_dyn(al_tail(forms), reach, dts, has_roots);
      }
    } else {
      return xal_t18b_chk_reach_dyn(al_tail(forms), reach, dts, has_roots);
    }
  }
}

/// Lowered name of an effect-trait method at concrete tuple `tup`.
[[nodiscard]] AlVal xal_t18b_impl_name(std::string tn, auto tup, std::string m) {
  return al_sym(al_cat("__xt18_impl_", xal_t15c_zenc(tn), "_", xal_t18b_comps(tup), "_", xal_t15c_zenc(m)));
}

/// Lowered name of an effect-trait constrained generic at solution tuple `tup`.
[[nodiscard]] AlVal xal_t18b_gen_inst_name(std::string g, auto tup) {
  return al_sym(al_cat(g, "__xt18_", al_if(al_is_null(tup), [&]() { return "unit"; }, [&]() { return xal_t18b_comps(tup); })));
}

/// Join z-encoded type keys of `tup` with `__`.
// local
[[nodiscard]] std::string xal_t18b_comps(auto tup) {
  if (al_is_null(al_tail(tup))) {
    return xal_t15c_zenc(al_format_sexp(al_head(tup)));
  } else {
    return al_cat(xal_t15c_zenc(al_format_sexp(al_head(tup))), "__", xal_t18b_comps(al_tail(tup)));
  }
}

/// Format the exact Section 3.3 alien-lean diagnostic for an impure trait instance.
// local
[[nodiscard]] std::string xal_t18b_impure_err(auto info) {
  return al_cat("Trait error: instance ", al_at_c<0>(info), " for ", al_at_c<1>(info), " is effectful (", al_at_c<3>(info), ") and cannot be extracted");
}

/// Walker success/failure records: `#(ok expr ty need)`.
// local
[[nodiscard]] AlVal xal_t18b_wok(auto e, auto ty) {
  return std::vector<AlVal>{true, e, ty, nullptr};
}

// local
[[nodiscard]] AlVal xal_t18b_wbad(std::string msg, auto need) {
  return std::vector<AlVal>{nullptr, msg, nullptr, need};
}

/// Resolve a trait method call to a pure monomorphic impl, failing closed with Section 3.3 text on impure instances.
// local
[[nodiscard]] AlVal xal_t18b_res_method(auto tr, auto mrec, auto atys, auto want, auto st) {
  const auto tps = al_at_c<1>(tr);
  const auto ptys = xal_t18b_param_tys(al_at_c<1>(mrec), nullptr);
  const auto m1 = xal_t18b_match_list(ptys, atys, tps, AlMap{}, al_at_c<6>(st));
  const auto m2 = al_if((al_truthy(al_head(m1)) && (!al_is_null(want)) && (!al_is_null(al_at_c<2>(mrec)))), [&]() { return xal_t15_match(al_at_c<2>(mrec), want, tps, al_tail(m1), al_at_c<6>(st)); }, [&]() { return m1; });
  if (al_is_null(al_head(m1))) {
    return xal_t18b_wbad(
      al_cat("Type error: arguments of trait method ", al_at_c<0>(mrec), " do not match its declared types"),
      nullptr
    );
  } else if (al_is_null(al_head(m2))) {
    return xal_t18b_wbad(
      al_cat("Type error: result of trait method ", al_at_c<0>(mrec), " does not match the expected type"),
      nullptr
    );
  } else if (!(xal_t18b_all_bound(tps, al_tail(m2)))) {
    return xal_t18b_wbad(
      al_cat("Type error: cannot determine type parameter of trait ", al_at_c<0>(tr), " at call to ", al_at_c<0>(mrec)),
      nullptr
    );
  } else {
    const auto tup = xal_t18b_sol_tuple(al_tail(m2), tps);
    const auto inst = xal_t18b_find_inst(al_at_c<0>(tr), tup, st);
    if (al_is_null(inst)) {
      return xal_t18b_wbad(
        al_cat("Type error: types (", xal_t18b_tuple_text(tup), ") do not implement trait ", al_at_c<0>(tr)),
        al_cons(al_at_c<0>(tr), tup)
      );
    } else if (!al_truthy(al_at_c<6>(inst))) {
      return xal_t18b_wbad(xal_t18b_impure_err(al_at_c<7>(inst)), nullptr);
    } else {
      const auto bm = xal_t15_zip_map(tps, tup, AlMap{});
      const auto rt0 = xal_t15_tsubst(al_at_c<2>(mrec), bm);
      const auto nr = xal_t18b_norm_proj(rt0, st);
      return xal_t18b_wok(
        xal_t18b_impl_name(al_at_c<0>(tr), tup, al_at_c<0>(mrec)),
        al_if(al_truthy(al_head(nr)), [&]() { return al_tail(nr); }, [&]() { return nullptr; })
      );
    }
  }
}

/// Diagnose why concrete binding `bm` failed a constrained generic `gr`: check Rule 12 effect variance first.
// local
[[nodiscard]] std::string xal_t18b_gen_miss_msg(auto gr, auto bm, auto st) {
  const auto emiss = xal_t18b_first_eff_miss(al_at_c<4>(gr), al_at_c<2>(gr), bm, st, al_at_c<0>(gr));
  if (!al_is_null(emiss)) {
    return emiss;
  } else {
    return al_cat("Type error: types (", xal_t18b_tuple_text(xal_t18b_sol_tuple(bm, al_at_c<3>(gr))), ") do not satisfy the constraints of ", al_at_c<0>(gr));
  }
}

/// First `:where` constraint failing due to effect variance mismatch, formatted per Section 3.2 rule 12.
// local
[[nodiscard]] AlVal xal_t18b_first_eff_miss(auto cs, auto geps, auto bm, auto st, std::string g) {
  if (al_is_null(cs)) {
    return nullptr;
  } else {
    const auto c = al_head(cs);
    if (al_is_pair(c) &&
      al_is_sym(al_head(c)) &&
      al_has(al_at_c<0>(st), al_string_downcase(al_str(al_head(c))))) {
      const auto tn = al_string_downcase(al_str(al_head(c)));
      const auto tr = al_get(al_at_c<0>(st), tn);
      const auto n = xal_proper_list_len(al_at_c<1>(tr));
      const auto m = xal_proper_list_len(al_at_c<2>(tr));
      const auto tup = xal_t18b_tsubst_list(xal_t18b_taken(al_tail(c), n), bm);
      const auto ea = xal_t18b_pad_effs(xal_t15_dropn(al_tail(c), n), m);
      const auto inst = xal_t18b_find_inst(tn, tup, st);
      if (al_is_null(inst)) {
        return xal_t18b_first_eff_miss(al_tail(cs), geps, bm, st, g);
      } else {
        const auto mr = xal_t18b_match_eff_args(
          ea,
          al_at_c<2>(inst),
          al_at_c<2>(tr),
          al_at_c<3>(tr),
          AlMap{},
          geps,
          tn,
          xal_t18b_tuple_text(tup)
        );
        if (al_is_null(al_head(mr))) {
          const auto v = al_tail(mr);
          return al_cat("Type error: impl ", al_at_c<0>(v), " for ", al_at_c<1>(v), " has effects ", al_at_c<3>(v), " incompatible with ", al_at_c<4>(v), " required by ", g, " (", al_at_c<5>(v), " effect parameter ", al_at_c<2>(v), ")");
        } else {
          return xal_t18b_first_eff_miss(al_tail(cs), geps, bm, st, g);
        }
      }
    } else {
      return xal_t18b_first_eff_miss(al_tail(cs), geps, bm, st, g);
    }
  }
}

/// Find a solution matching tuple key `k` in `sols`.
// local
[[nodiscard]] AlVal xal_t18b_find_sol(auto sols, std::string k, auto cvars) {
  if (al_is_null(sols)) {
    return nullptr;
  } else if (al_equal(al_format_sexp(xal_t18b_sol_tuple(al_at_c<0>(al_head(sols)), cvars)), k)) {
    return al_head(sols);
  } else {
    return xal_t18b_find_sol(al_tail(sols), k, cvars);
  }
}

/// Resolve a call to an effect-trait constrained generic `gr`, failing closed on impure specializations or variance mismatch.
// local
[[nodiscard]] AlVal xal_t18b_res_gen(auto gr, auto atys, auto want, auto st) {
  const auto f = al_at_c<5>(gr);
  const auto ptys = xal_t18b_param_tys(al_nth(int64_t{2}, f), nullptr);
  const auto rest0 = al_tail(al_tail(al_tail(f)));
  const auto rt = [&]() -> AlVal {
    if (al_is_pair(rest0) &&
      al_truthy(xal_arrow_sym_p(al_head(rest0))) &&
      al_is_pair(al_tail(rest0))) {
      return al_head(al_tail(rest0));
    } else {
      return nullptr;
    }
  }();
  const auto m1 = xal_t18b_match_list(ptys, atys, al_at_c<1>(gr), AlMap{}, al_at_c<6>(st));
  const auto m2 = al_if((al_truthy(al_head(m1)) && (!al_is_null(want)) && (!al_is_null(rt))), [&]() { return xal_t15_match(rt, want, al_at_c<1>(gr), al_tail(m1), al_at_c<6>(st)); }, [&]() { return m1; });
  if (!(al_truthy(al_head(m1)) && al_truthy(al_head(m2)))) {
    return xal_t18b_wbad(
      al_cat("Type error: arguments of ", al_at_c<0>(gr), " do not match its declared types"),
      nullptr
    );
  } else if (!(xal_t18b_all_bound(al_at_c<3>(gr), al_tail(m2)))) {
    return xal_t18b_wbad(
      al_cat("Type error: cannot determine type parameter of ", al_at_c<0>(gr), " at this call"),
      nullptr
    );
  } else {
    const auto tup = xal_t18b_sol_tuple(al_tail(m2), al_at_c<3>(gr));
    const auto sol = xal_t18b_find_sol(al_at_c<6>(gr), al_format_sexp(tup), al_at_c<3>(gr));
    if (al_is_null(sol)) {
      return xal_t18b_wbad(xal_t18b_gen_miss_msg(gr, al_tail(m2), st), nullptr);
    } else if (!al_truthy(al_at_c<2>(sol))) {
      return xal_t18b_wbad(
        (al_is_null(al_at_c<3>(sol)) ? al_str(al_cat("Trait error: instance ", al_at_c<0>(gr), " for ", xal_t18b_tuple_text(tup), " is effectful and cannot be extracted")) : al_str(xal_t18b_impure_err(al_at_c<3>(sol)))),
        nullptr
      );
    } else {
      const auto nr = xal_t18b_norm_proj(xal_t15_tsubst(rt, al_tail(m2)), st);
      return xal_t18b_wok(
        xal_t18b_gen_inst_name(al_at_c<0>(gr), tup),
        al_if(al_truthy(al_head(nr)), [&]() { return al_tail(nr); }, [&]() { return nullptr; })
      );
    }
  }
}

/// Rewrite an expression, resolving effect-trait method and generic calls while threading local types.
// local
[[nodiscard]] AlVal xal_t18b_tw(auto e, auto env, auto want, auto st) {
  if (al_is_int(e)) {
    return xal_t18b_wok(e, (al_truthy(xal_t15c_bigint_p(e)) ? al_sym("int") : al_sym("i64")));
  } else if (al_is_str(e)) {
    return xal_t18b_wok(e, al_sym("str"));
  } else if (al_eq(e, true)) {
    return xal_t18b_wok(e, al_sym("bool"));
  } else if (al_is_sym(e)) {
    return xal_t18b_wok(
      e,
      al_if(((!al_is_null(e)) && al_has(env, e) && (!(al_eq(al_get(env, e), al_sym("none"))))), [&]() { return al_get(env, e); }, [&]() { return nullptr; })
    );
  } else if (!(al_is_pair(e) && al_truthy(xal_proper_list_p(e)))) {
    return xal_t18b_wok(e, nullptr);
  } else if (al_eq(al_head(e), al_sym("quote"))) {
    return xal_t18b_wok(
      e,
      al_if((al_is_pair(al_tail(e)) && al_is_sym(al_head(al_tail(e)))), [&]() { return al_sym("sym"); }, [&]() { return nullptr; })
    );
  } else if (!al_is_sym(al_head(e))) {
    const auto r = xal_t18b_tw_args(e, env, st, nullptr, nullptr);
    if (al_is_null(al_at_c<0>(r))) {
      return r;
    } else {
      return xal_t18b_wok(al_at_c<1>(r), nullptr);
    }
  } else if (al_has(env, al_head(e))) {
    return xal_t18b_tw_plain(e, env, st);
  } else if (al_truthy(al_member(al_head(e), sexp(al_sym("let"), al_sym("let*"), al_sym("par-let"))))) {
    return xal_t18b_tw_let(e, env, want, st);
  } else if (al_truthy(al_member(al_head(e), sexp(al_sym("bind"), al_sym("mv-let"), al_sym("match"), al_sym("case"))))) {
    return xal_t18b_tw_scoped(e, env, st);
  } else if (al_eq(al_head(e), al_sym("lambda"))) {
    return xal_t18b_tw_lambda(e, env, st);
  } else if (al_truthy(al_member(al_head(e), sexp(al_sym("if"), al_sym("progn"), al_sym("when"), al_sym("unless"))))) {
    return xal_t18b_tw_ctl(e, env, want, st);
  } else if (al_eq(al_head(e), al_sym("cond"))) {
    return xal_t18b_tw_cond(e, env, want, st);
  } else {
    return xal_t18b_tw_call(e, env, want, st);
  }
}

/// Rewrite an argument list, returning `#(ok exprs types need)`.
// local
[[nodiscard]] AlVal xal_t18b_tw_args(auto xs, auto env, auto st, auto acc, auto tacc) {
  if (!al_is_pair(xs)) {
    return std::vector<AlVal>{true, al_reverse(acc), al_reverse(tacc), nullptr};
  } else {
    const auto r = xal_t18b_tw(al_head(xs), env, nullptr, st);
    if (al_is_null(al_at_c<0>(r))) {
      return r;
    } else {
      return xal_t18b_tw_args(
        al_tail(xs),
        env,
        st,
        al_cons(al_at_c<1>(r), acc),
        al_cons(al_at_c<2>(r), tacc)
      );
    }
  }
}

/// Rewrite a non-trait call and infer builtin return types where known.
// local
[[nodiscard]] AlVal xal_t18b_tw_plain(auto e, auto env, auto st) {
  const auto r = xal_t18b_tw_args(al_tail(e), env, st, nullptr, nullptr);
  if (al_is_null(al_at_c<0>(r))) {
    return r;
  } else {
    return xal_t18b_wok(
      al_cons(al_head(e), al_at_c<1>(r)),
      al_if(al_has(env, al_head(e)), [&]() { return nullptr; }, [&]() { return xal_t18b_plain_ret(al_head(e), al_at_c<2>(r), st); })
    );
  }
}

/// Return type of a builtin or known plain def / struct constructor or field accessor (instantiating type vars).
// local
[[nodiscard]] AlVal xal_t18b_plain_ret(auto hd, auto atys, auto st) {
  const auto s = al_string_downcase(al_str(hd));
  if (al_truthy(xal_t15c_bool_op_p(s))) {
    return al_sym("bool");
  } else if (al_truthy(xal_t15c_int_op_p(s))) {
    return al_sym("i64");
  } else if (al_truthy(xal_t15c_str_op_p(s))) {
    return al_sym("str");
  } else if (al_equal(s, "car") && al_is_pair(atys)) {
    return xal_t15c_car_ty(al_head(atys));
  } else if (al_equal(s, "cdr") && al_is_pair(atys)) {
    return xal_t15c_cdr_ty(al_head(atys));
  } else if (al_has(al_at_c<7>(st), s)) {
    const auto sig = al_get(al_at_c<7>(st), s);
    const auto tvs = al_head(sig);
    const auto ptys = al_head(al_tail(sig));
    const auto rt = al_nth(int64_t{2}, sig);
    if (al_is_null(rt)) {
      return nullptr;
    } else if (al_is_null(tvs)) {
      return rt;
    } else {
      const auto m = xal_t18b_match_list(ptys, atys, tvs, AlMap{}, AlMap{});
      if (al_truthy(al_head(m))) {
        return xal_t15_tsubst(rt, al_tail(m));
      } else {
        return nullptr;
      }
    }
  } else {
    return nullptr;
  }
}

/// Rewrite a call form: dispatch effect-trait methods, effect-trait generics, or plain calls.
// local
[[nodiscard]] AlVal xal_t18b_tw_call(auto e, auto env, auto want, auto st) {
  const auto h = al_string_downcase(al_str(al_head(e)));
  if (al_has(al_at_c<1>(st), h)) {
    const auto tr = al_get(al_at_c<0>(st), al_get(al_at_c<1>(st), h));
    const auto mrec = xal_t18b_find_mrec(al_at_c<5>(tr), h);
    const auto r = xal_t18b_tw_args(al_tail(e), env, st, nullptr, nullptr);
    if (al_is_null(al_at_c<0>(r))) {
      return r;
    } else {
      const auto rr = xal_t18b_res_method(tr, mrec, al_at_c<2>(r), want, st);
      if (al_is_null(al_at_c<0>(rr))) {
        return rr;
      } else {
        return xal_t18b_wok(al_cons(al_at_c<1>(rr), al_at_c<1>(r)), al_at_c<2>(rr));
      }
    }
  } else if (al_has(al_at_c<4>(st), h)) {
    const auto gr = al_get(al_at_c<4>(st), h);
    const auto r = xal_t18b_tw_args(al_tail(e), env, st, nullptr, nullptr);
    if (al_is_null(al_at_c<0>(r))) {
      return r;
    } else {
      const auto rr = xal_t18b_res_gen(gr, al_at_c<2>(r), want, st);
      if (al_is_null(al_at_c<0>(rr))) {
        return rr;
      } else {
        return xal_t18b_wok(al_cons(al_at_c<1>(rr), al_at_c<1>(r)), al_at_c<2>(rr));
      }
    }
  } else {
    return xal_t18b_tw_plain(e, env, st);
  }
}

/// Look up method record `h` in trait method list `ms`.
// local
[[nodiscard]] AlVal xal_t18b_find_mrec(auto ms, std::string h) {
  if (al_is_null(ms)) {
    return nullptr;
  } else if (al_equal(al_at_c<0>(al_head(ms)), h)) {
    return al_head(ms);
  } else {
    return xal_t18b_find_mrec(al_tail(ms), h);
  }
}

/// Rewrite `let`/`let*`/`par-let`, extending `env` with annotated or inferred binder types.
// local
[[nodiscard]] AlVal xal_t18b_tw_let(auto e, auto env, auto want, auto st) {
  if (!(al_is_pair(al_tail(e)) && al_truthy(xal_proper_list_p(al_head(al_tail(e)))))) {
    return xal_t18b_tw_plain(e, env, st);
  } else {
    const auto br = xal_t18b_tw_binds(
      al_head(al_tail(e)),
      env,
      al_eq(al_head(e), al_sym("let*")),
      env,
      st,
      nullptr
    );
    if (al_is_null(al_at_c<0>(br))) {
      return br;
    } else {
      const auto r = xal_t18b_tw_tails(al_tail(al_tail(e)), al_at_c<2>(br), want, st, nullptr, nullptr);
      if (al_is_null(al_at_c<0>(r))) {
        return r;
      } else {
        return xal_t18b_wok(al_cons(al_head(e), al_cons(al_at_c<1>(br), al_at_c<1>(r))), al_at_c<2>(r));
      }
    }
  }
}

/// Rewrite let bindings sequentially or in parallel.
// local
[[nodiscard]] AlVal xal_t18b_tw_binds(auto bs, auto env, bool seq, auto outer, auto st, auto acc) {
  if (!al_is_pair(bs)) {
    return std::vector<AlVal>{true, al_reverse(acc), env, nullptr};
  } else {
    const auto b = al_head(bs);
    if (!(al_is_pair(b) && al_is_pair(al_tail(b)) && al_is_null(al_tail(al_tail(b))))) {
      return xal_t18b_tw_binds(al_tail(bs), env, seq, outer, st, al_cons(b, acc));
    } else {
      const auto typed = al_is_pair(al_head(b));
      const auto nm = al_if(al_truthy(typed), [&]() { return al_head(al_head(b)); }, [&]() { return al_head(b); });
      const auto ty = al_if(al_truthy(typed), [&]() { return al_head(al_tail(al_head(b))); }, [&]() { return nullptr; });
      const auto r = xal_t18b_tw(
        al_head(al_tail(b)),
        al_if(seq, [&]() { return env; }, [&]() { return outer; }),
        ty,
        st
      );
      if (al_is_null(al_at_c<0>(r))) {
        return r;
      } else {
        return xal_t18b_tw_binds(
          al_tail(bs),
          [&]() -> AlVal {
            if (al_is_sym(nm)) {
              return al_put(env, nm, [&]() -> AlVal {
                if (al_truthy(typed)) {
                  return ty;
                } else if (al_is_null(al_at_c<2>(r))) {
                  return al_sym("none");
                } else {
                  return al_at_c<2>(r);
                }
              }());
            } else {
              return env;
            }
          }(),
          seq,
          outer,
          st,
          al_cons(al_list(al_head(b), al_at_c<1>(r)), acc)
        );
      }
    }
  }
}

/// Rewrite body forms, passing `want` to the tail expression.
// local
[[nodiscard]] AlVal xal_t18b_tw_tails(auto xs, auto env, auto want, auto st, auto acc, auto ty) {
  if (!al_is_pair(xs)) {
    return std::vector<AlVal>{true, al_reverse(acc), ty, nullptr};
  } else {
    const auto r = xal_t18b_tw(
      al_head(xs),
      env,
      al_if(al_is_null(al_tail(xs)), [&]() { return want; }, [&]() { return nullptr; }),
      st
    );
    if (al_is_null(al_at_c<0>(r))) {
      return r;
    } else {
      return xal_t18b_tw_tails(
        al_tail(xs),
        env,
        want,
        st,
        al_cons(al_at_c<1>(r), acc),
        al_at_c<2>(r)
      );
    }
  }
}

/// Rewrite `bind`/`mv-let`/`match`/`case`, shadowing pattern variables.
// local
[[nodiscard]] AlVal xal_t18b_tw_scoped(auto e, auto env, auto st) {
  if (!(al_is_pair(al_tail(e)) && al_is_pair(al_tail(al_tail(e))))) {
    return xal_t18b_tw_plain(e, env, st);
  } else {
    const auto bind_p = al_member(al_head(e), sexp(al_sym("bind"), al_sym("mv-let")));
    const auto pr = xal_t18b_tw(
      al_if(al_truthy(bind_p), [&]() { return al_nth(int64_t{2}, e); }, [&]() { return al_head(al_tail(e)); }),
      env,
      nullptr,
      st
    );
    if (al_is_null(al_at_c<0>(pr))) {
      return pr;
    } else if (al_truthy(bind_p)) {
      const auto r = xal_t18b_tw_tails(
        al_tail(al_tail(al_tail(e))),
        xal_t15_env_none(xal_t15_pat_syms(al_head(al_tail(e)), nullptr), env),
        nullptr,
        st,
        nullptr,
        nullptr
      );
      if (al_is_null(al_at_c<0>(r))) {
        return r;
      } else {
        return xal_t18b_wok(
          al_cons(al_head(e), al_cons(al_head(al_tail(e)), al_cons(al_at_c<1>(pr), al_at_c<1>(r)))),
          nullptr
        );
      }
    } else {
      const auto r = xal_t18b_tw_arms(
        al_tail(al_tail(e)),
        env,
        al_eq(al_head(e), al_sym("match")),
        st,
        nullptr
      );
      if (al_is_null(al_at_c<0>(r))) {
        return r;
      } else {
        return xal_t18b_wok(al_cons(al_head(e), al_cons(al_at_c<1>(pr), al_at_c<1>(r))), nullptr);
      }
    }
  }
}

/// Rewrite `match`/`case` arms.
// local
[[nodiscard]] AlVal xal_t18b_tw_arms(auto cls, auto env, bool pat, auto st, auto acc) {
  if (!al_is_pair(cls)) {
    return std::vector<AlVal>{true, al_reverse(acc), nullptr, nullptr};
  } else {
    const auto cl = al_head(cls);
    if (!(al_is_pair(cl) && al_truthy(xal_proper_list_p(cl)))) {
      return xal_t18b_wbad("Trait error: malformed match or case clause", nullptr);
    } else {
      const auto r = xal_t18b_tw_tails(
        al_tail(cl),
        al_if(pat, [&]() { return xal_t15_env_none(xal_t15_pat_syms(al_head(cl), nullptr), env); }, [&]() { return env; }),
        nullptr,
        st,
        nullptr,
        nullptr
      );
      if (al_is_null(al_at_c<0>(r))) {
        return r;
      } else {
        return xal_t18b_tw_arms(
          al_tail(cls),
          env,
          pat,
          st,
          al_cons(al_cons(al_head(cl), al_at_c<1>(r)), acc)
        );
      }
    }
  }
}

/// Rewrite `lambda` bodies under parameter types.
// local
[[nodiscard]] AlVal xal_t18b_tw_lambda(auto e, auto env, auto st) {
  if (!(al_is_pair(al_tail(e)) && al_truthy(xal_proper_list_p(al_head(al_tail(e)))))) {
    return xal_t18b_tw_plain(e, env, st);
  } else {
    const auto has_ret = al_and(
      al_is_pair(al_tail(al_tail(e))),
      [&]() -> AlVal {
        return al_and(
          xal_arrow_sym_p(al_nth(int64_t{2}, e)),
          [&]() -> AlVal {
            return al_is_pair(al_tail(al_tail(al_tail(e))));
          }
        );
      }
    );
    const auto head = [&]() -> AlVal {
      if (al_truthy(has_ret)) {
        return al_list(
          al_sym("lambda"),
          al_head(al_tail(e)),
          al_nth(int64_t{2}, e),
          al_nth(int64_t{3}, e)
        );
      } else {
        return al_list(al_sym("lambda"), al_head(al_tail(e)));
      }
    }();
    const auto body = al_if(al_truthy(has_ret), [&]() { return al_tail(al_tail(al_tail(al_tail(e)))); }, [&]() { return al_tail(al_tail(e)); });
    const auto r = xal_t18b_tw_tails(
      body,
      xal_t18b_param_env(al_head(al_tail(e)), env),
      al_if(al_truthy(has_ret), [&]() { return al_nth(int64_t{3}, e); }, [&]() { return nullptr; }),
      st,
      nullptr,
      nullptr
    );
    if (al_is_null(al_at_c<0>(r))) {
      return r;
    } else {
      return xal_t18b_wok(xal_append_fast(head, al_at_c<1>(r)), nullptr);
    }
  }
}

/// Rewrite `if`/`progn`/`when`/`unless`.
// local
[[nodiscard]] AlVal xal_t18b_tw_ctl(auto e, auto env, auto want, auto st) {
  if (al_eq(al_head(e), al_sym("progn"))) {
    const auto r = xal_t18b_tw_tails(al_tail(e), env, want, st, nullptr, nullptr);
    if (al_is_null(al_at_c<0>(r))) {
      return r;
    } else {
      return xal_t18b_wok(al_cons(al_sym("progn"), al_at_c<1>(r)), al_at_c<2>(r));
    }
  } else if (!al_is_pair(al_tail(e))) {
    return xal_t18b_wok(e, nullptr);
  } else {
    const auto c = xal_t18b_tw(al_head(al_tail(e)), env, nullptr, st);
    if (al_is_null(al_at_c<0>(c))) {
      return c;
    } else {
      const auto r = xal_t18b_tw_branches(
        al_tail(al_tail(e)),
        env,
        want,
        st,
        nullptr,
        nullptr,
        al_eq(al_head(e), al_sym("if"))
      );
      if (al_is_null(al_at_c<0>(r))) {
        return r;
      } else {
        return xal_t18b_wok(al_cons(al_head(e), al_cons(al_at_c<1>(c), al_at_c<1>(r))), al_at_c<2>(r));
      }
    }
  }
}

/// Rewrite `if`/`when`/`unless` branches.
// local
[[nodiscard]] AlVal xal_t18b_tw_branches(auto xs, auto env, auto want, auto st, auto acc, auto tys, bool all) {
  if (!al_is_pair(xs)) {
    return std::vector<AlVal>{
      true,
      al_reverse(acc),
      al_if((all && al_is_pair(tys) && (!al_is_null(al_head(tys)))), [&]() { return al_head(tys); }, [&]() { return nullptr; }),
      nullptr,
    };
  } else {
    const auto r = xal_t18b_tw(
      al_head(xs),
      env,
      al_if((all || al_is_null(al_tail(xs))), [&]() { return want; }, [&]() { return nullptr; }),
      st
    );
    if (al_is_null(al_at_c<0>(r))) {
      return r;
    } else {
      return xal_t18b_tw_branches(
        al_tail(xs),
        env,
        want,
        st,
        al_cons(al_at_c<1>(r), acc),
        al_cons(al_at_c<2>(r), tys),
        all
      );
    }
  }
}

/// Rewrite `cond` clauses.
// local
[[nodiscard]] AlVal xal_t18b_tw_cond(auto e, auto env, auto want, auto st) {
  const auto r = xal_t18b_tw_cls(al_tail(e), env, want, st, nullptr);
  if (al_is_null(al_at_c<0>(r))) {
    return r;
  } else {
    return xal_t18b_wok(al_cons(al_sym("cond"), al_at_c<1>(r)), nullptr);
  }
}

/// Loop helper for `cond` clauses.
// local
[[nodiscard]] AlVal xal_t18b_tw_cls(auto cls, auto env, auto want, auto st, auto acc) {
  if (!al_is_pair(cls)) {
    return std::vector<AlVal>{true, al_reverse(acc), nullptr, nullptr};
  } else {
    const auto cl = al_head(cls);
    if (!(al_is_pair(cl) && al_truthy(xal_proper_list_p(cl)))) {
      return xal_t18b_tw_cls(al_tail(cls), env, want, st, al_cons(cl, acc));
    } else {
      const auto r = xal_t18b_tw_tails(cl, env, want, st, nullptr, nullptr);
      if (al_is_null(al_at_c<0>(r))) {
        return r;
      } else {
        return xal_t18b_tw_cls(al_tail(cls), env, want, st, al_cons(al_at_c<1>(r), acc));
      }
    }
  }
}

/// Bind declared parameter types into `env`.
// local
[[nodiscard]] AlVal xal_t18b_param_env(auto ps, auto env) {
  if (!al_is_pair(ps)) {
    return env;
  } else if (al_is_sym(al_head(ps)) && (!al_is_null(al_head(ps)))) {
    return xal_t18b_param_env(al_tail(ps), al_put(env, al_head(ps), al_sym("none")));
  } else if (al_is_pair(al_head(ps)) &&
    al_is_sym(al_head(al_head(ps))) &&
    al_is_pair(al_tail(al_head(ps)))) {
    return xal_t18b_param_env(
      al_tail(ps),
      al_put(env, al_head(al_head(ps)), al_head(al_tail(al_head(ps))))
    );
  } else {
    return xal_t18b_param_env(al_tail(ps), env);
  }
}

/// Expected tail type of a declared return: an inline refined scalar return `(T pred)` over a builtin scalar
/// contributes its base `T`, since the predicate is a contract and never part of the type a trait method's
/// declared result must match (a scalar name takes no type arguments, so no applied type is unwrapped here).
// local
[[nodiscard]] AlVal xal_t18b_want_ret(auto rt) {
  if (al_is_pair(rt) &&
    al_truthy(xal_proper_list_p(rt)) &&
    (xal_proper_list_len(rt) == int64_t{2}) &&
    al_is_sym(al_head(rt)) &&
    (!al_is_null(al_head(rt))) &&
    al_is_pair(al_head(al_tail(rt))) &&
    xal_t18b_scalar_ty_p(al_string_downcase(al_str(al_head(rt))))) {
    return al_head(rt);
  } else {
    return rt;
  }
}

/// Builtin scalar type names, the only ones an inline refined return may wrap.
// local
[[nodiscard]] bool xal_t18b_scalar_ty_p(std::string s) {
  return (al_equal(s, "i64") ||
    al_equal(s, "int") ||
    al_equal(s, "integer") ||
    al_equal(s, "fixnum") ||
    al_equal(s, "num") ||
    al_equal(s, "number") ||
    al_equal(s, "f64") ||
    al_equal(s, "float") ||
    al_equal(s, "bool") ||
    al_equal(s, "boolean") ||
    al_equal(s, "str") ||
    al_equal(s, "string") ||
    al_equal(s, "sym") ||
    al_equal(s, "symbol"));
}

/// Rewrite one `def` form under its parameter types.
// local
[[nodiscard]] AlVal xal_t18b_tw_def(auto d, auto st) {
  if (!(al_truthy(xal_proper_list_p(d)) &&
    (xal_proper_list_len(d) >= int64_t{4}) &&
    al_truthy(xal_proper_list_p(al_nth(int64_t{2}, d))))) {
    return xal_t18b_wok(d, nullptr);
  } else {
    const auto rest0 = al_tail(al_tail(al_tail(d)));
    const auto has_ret = al_and(
      al_is_pair(rest0),
      [&]() -> AlVal {
        return al_and(
          xal_arrow_sym_p(al_head(rest0)),
          [&]() -> AlVal {
            return al_is_pair(al_tail(rest0));
          }
        );
      }
    );
    const auto rt = al_if(al_truthy(has_ret), [&]() { return al_head(al_tail(rest0)); }, [&]() { return nullptr; });
    const auto rest1 = al_if(al_truthy(has_ret), [&]() { return al_tail(al_tail(rest0)); }, [&]() { return rest0; });
    const auto has_cap = al_and(
      al_is_pair(rest1),
      [&]() -> AlVal {
        return al_and(
          xal_t15c_cap_form_p(al_head(rest1)),
          [&]() -> AlVal {
            return al_is_pair(al_tail(rest1));
          }
        );
      }
    );
    const auto body = al_if(al_truthy(has_cap), [&]() { return al_tail(rest1); }, [&]() { return rest1; });
    const auto r = xal_t18b_tw_tails(
      body,
      xal_t18b_param_env(al_nth(int64_t{2}, d), AlMap{}),
      xal_t18b_want_ret(rt),
      st,
      nullptr,
      nullptr
    );
    if (al_is_null(al_at_c<0>(r))) {
      return r;
    } else {
      const auto t1 = al_if(al_truthy(has_cap), [&]() { return al_cons(al_head(rest1), al_at_c<1>(r)); }, [&]() { return al_at_c<1>(r); });
      const auto t2 = al_if(al_truthy(has_ret), [&]() { return al_cons(al_head(rest0), al_cons(rt, t1)); }, [&]() { return t1; });
      return xal_t18b_wok(
        al_cons(al_head(d), al_cons(al_head(al_tail(d)), al_cons(al_nth(int64_t{2}, d), t2))),
        nullptr
      );
    }
  }
}

/// Scrub `(dyn ...)` annotations to `any` in an unreached effectful def.
// local
[[nodiscard]] AlVal xal_t18b_scrub_ty(auto ty, auto dts) {
  if (al_is_null(ty)) {
    return nullptr;
  } else if (al_is_sym(ty)) {
    if (al_has(dts, al_string_downcase(al_str(ty)))) {
      return al_sym("any");
    } else {
      return ty;
    }
  } else if (!al_is_pair(ty)) {
    return ty;
  } else if (al_eq(al_head(ty), al_sym("quote"))) {
    return ty;
  } else if (xal_t18b_is(al_head(ty), "dyn")) {
    return al_sym("any");
  } else if (al_is_sym(al_head(ty)) && al_has(dts, al_string_downcase(al_str(al_head(ty))))) {
    return al_sym("any");
  } else {
    return al_cons(xal_t18b_scrub_ty(al_head(ty), dts), xal_t18b_scrub_ty_list(al_tail(ty), dts));
  }
}

/// Scrub a list of type expressions.
// local
[[nodiscard]] AlVal xal_t18b_scrub_ty_list(auto xs, auto dts) {
  if (!al_is_pair(xs)) {
    return xs;
  } else {
    return al_cons(xal_t18b_scrub_ty(al_head(xs), dts), xal_t18b_scrub_ty_list(al_tail(xs), dts));
  }
}

/// Scrub an expression inside an unreached effectful def while preserving all non-dyn/non-etrait subexpressions.
// local
[[nodiscard]] AlVal xal_t18b_scrub_expr(auto e, auto st, auto dts) {
  if (!(al_is_pair(e) && al_truthy(xal_proper_list_p(e)))) {
    return e;
  } else if (al_eq(al_head(e), al_sym("quote"))) {
    return e;
  } else if (xal_t18b_is(al_head(e), "pack-dyn") && (xal_proper_list_len(e) == int64_t{3})) {
    return al_list(
      al_sym("progn"),
      xal_t18b_scrub_expr(al_nth(int64_t{2}, e), st, dts),
      int64_t{0}
    );
  } else if (al_is_sym(al_head(e)) &&
    (al_has(al_at_c<1>(st), al_string_downcase(al_str(al_head(e)))) ||
      al_has(al_at_c<4>(st), al_string_downcase(al_str(al_head(e)))))) {
    return al_cons(al_sym("progn"), xal_append_fast(xal_t18b_scrub_expr_list(al_tail(e), st, dts), al_list(int64_t{0})));
  } else {
    return al_cons(al_head(e), xal_t18b_scrub_expr_list(al_tail(e), st, dts));
  }
}

/// Scrub a list of expressions in an unreached effectful def.
// local
[[nodiscard]] AlVal xal_t18b_scrub_expr_list(auto xs, auto st, auto dts) {
  if (!al_is_pair(xs)) {
    return xs;
  } else {
    return al_cons(xal_t18b_scrub_expr(al_head(xs), st, dts), xal_t18b_scrub_expr_list(al_tail(xs), st, dts));
  }
}

/// Scrub an unreached effectful def so downstream parsing skips it cleanly without dropping other subexpressions.
// local
[[nodiscard]] AlVal xal_t18b_scrub_eff_def(auto d, auto st, auto dts) {
  const auto d1 = xal_t15_map_annots(
    d,
    [=](auto ty) -> AlVal {
      return xal_t18b_scrub_ty(ty, dts);
    }
  );
  const auto rest0 = al_tail(al_tail(al_tail(d1)));
  const auto has_ret = al_and(
    al_is_pair(rest0),
    [&]() -> AlVal {
      return al_and(
        xal_arrow_sym_p(al_head(rest0)),
        [&]() -> AlVal {
          return al_is_pair(al_tail(rest0));
        }
      );
    }
  );
  const auto rest1 = al_if(al_truthy(has_ret), [&]() { return al_tail(al_tail(rest0)); }, [&]() { return rest0; });
  const auto has_cap = al_and(
    al_is_pair(rest1),
    [&]() -> AlVal {
      return al_and(
        xal_t15c_cap_form_p(al_head(rest1)),
        [&]() -> AlVal {
          return al_is_pair(al_tail(rest1));
        }
      );
    }
  );
  const auto body = al_if(al_truthy(has_cap), [&]() { return al_tail(rest1); }, [&]() { return rest1; });
  const auto sb = xal_t18b_scrub_expr_list(body, st, dts);
  const auto t1 = al_if(al_truthy(has_cap), [&]() { return al_cons(al_head(rest1), sb); }, [&]() { return sb; });
  const auto t2 = al_if(al_truthy(has_ret), [&]() { return al_cons(al_head(rest0), al_cons(al_head(al_tail(rest0)), t1)); }, [&]() { return t1; });
  return al_cons(al_head(d1), al_cons(al_head(al_tail(d1)), al_cons(al_nth(int64_t{2}, d1), t2)));
}

/// Emit monomorphic pure methods for every pure instance of every effect trait.
// local
[[nodiscard]] AlVal xal_t18b_emit_pure_insts(auto tns, auto st, auto acc) {
  if (al_is_null(tns)) {
    return std::vector<AlVal>{true, acc, nullptr, nullptr};
  } else {
    const auto r = xal_t18b_emit_inst_list(al_get(al_at_c<2>(st), al_head(tns)), st, acc);
    if (al_is_null(al_at_c<0>(r))) {
      return r;
    } else {
      return xal_t18b_emit_pure_insts(al_tail(tns), st, al_at_c<1>(r));
    }
  }
}

/// Emit pure instances of one trait (skipping impure instances: reachable calls to them already fail closed).
// local
[[nodiscard]] AlVal xal_t18b_emit_inst_list(auto is, auto st, auto acc) {
  if (al_is_null(is)) {
    return std::vector<AlVal>{true, acc, nullptr, nullptr};
  } else if (!al_truthy(al_at_c<6>(al_head(is)))) {
    return xal_t18b_emit_inst_list(al_tail(is), st, acc);
  } else {
    const auto inst = al_head(is);
    const auto tr = al_get(al_at_c<0>(st), al_at_c<0>(inst));
    const auto r = xal_t18b_emit_inst_methods(al_at_c<5>(tr), tr, inst, st, acc);
    if (al_is_null(al_at_c<0>(r))) {
      return r;
    } else {
      return xal_t18b_emit_inst_list(al_tail(is), st, al_at_c<1>(r));
    }
  }
}

/// Emit every method of one pure instance, substituting types, associated types, and pure effects.
// local
[[nodiscard]] AlVal xal_t18b_emit_inst_methods(auto ms, auto tr, auto inst, auto st, auto acc) {
  if (al_is_null(ms)) {
    return std::vector<AlVal>{true, acc, nullptr, nullptr};
  } else {
    const auto m = al_head(ms);
    const auto own = al_map_get_or(al_at_c<3>(inst), al_at_c<0>(m), nullptr);
    const auto bm0 = al_if(al_is_null(own), [&]() { return xal_t15_zip_map(al_at_c<1>(tr), al_at_c<1>(inst), AlMap{}); }, [&]() { return AlMap{}; });
    const auto bm = xal_t18b_bind_assocs(al_map_keys(al_at_c<4>(tr)), inst, bm0);
    const auto em = xal_t15_zip_map(al_at_c<2>(tr), al_at_c<2>(inst), AlMap{});
    const auto d0 = xal_t18b_subst_def(
      al_if(al_is_null(own), [&]() { return al_at_c<5>(m); }, [&]() { return own; }),
      bm,
      em
    );
    const auto d1 = xal_t15_map_annots(
      d0,
      [=](auto ty) -> AlVal {
        const auto nr = xal_t18b_norm_proj(ty, st);
        if (al_truthy(al_head(nr))) {
          return al_tail(nr);
        } else {
          return ty;
        }
      }
    );
    const auto d2 = al_cons(al_head(d1), al_cons(xal_t18b_impl_name(al_at_c<0>(tr), al_at_c<1>(inst), al_at_c<0>(m)), al_tail(al_tail(d1))));
    const auto r = xal_t18b_tw_def(d2, st);
    if (al_is_null(al_at_c<0>(r))) {
      return r;
    } else {
      return xal_t18b_emit_inst_methods(al_tail(ms), tr, inst, st, al_cons(al_at_c<1>(r), acc));
    }
  }
}

/// Bind bare associated type names to an instance's bound types.
// local
[[nodiscard]] AlVal xal_t18b_bind_assocs(auto as, auto inst, auto bm) {
  if (al_is_null(as)) {
    return bm;
  } else {
    return xal_t18b_bind_assocs(
      al_tail(as),
      inst,
      al_put(bm, al_head(as), al_map_get_or(al_at_c<4>(inst), al_head(as), nullptr))
    );
  }
}

/// Emit pure specializations of every effect-trait constrained generic.
// local
[[nodiscard]] AlVal xal_t18b_emit_pure_gens(auto gns, auto st, auto acc) {
  if (al_is_null(gns)) {
    return std::vector<AlVal>{true, acc, nullptr, nullptr};
  } else {
    const auto gr = al_get(al_at_c<4>(st), al_head(gns));
    const auto r = xal_t18b_emit_gen_sols(gr, al_at_c<6>(gr), st, acc);
    if (al_is_null(al_at_c<0>(r))) {
      return r;
    } else {
      return xal_t18b_emit_pure_gens(al_tail(gns), st, al_at_c<1>(r));
    }
  }
}

/// Emit pure specializations of one generic `gr`.
// local
[[nodiscard]] AlVal xal_t18b_emit_gen_sols(auto gr, auto sols, auto st, auto acc) {
  if (al_is_null(sols)) {
    return std::vector<AlVal>{true, acc, nullptr, nullptr};
  } else if (!al_truthy(al_at_c<2>(al_head(sols)))) {
    return xal_t18b_emit_gen_sols(gr, al_tail(sols), st, acc);
  } else {
    const auto s = al_head(sols);
    const auto tup = xal_t18b_sol_tuple(al_at_c<0>(s), al_at_c<3>(gr));
    const auto nm = xal_t18b_gen_inst_name(al_at_c<0>(gr), tup);
    const auto d0 = xal_t18b_subst_def(al_at_c<5>(gr), al_at_c<0>(s), al_at_c<1>(s));
    const auto d1 = xal_t15_map_annots(
      d0,
      [=](auto ty) -> AlVal {
        const auto nr = xal_t18b_norm_proj(ty, st);
        if (al_truthy(al_head(nr))) {
          return al_tail(nr);
        } else {
          return ty;
        }
      }
    );
    const auto d2 = al_cons(al_head(d1), al_cons(nm, al_tail(al_tail(d1))));
    const auto r = xal_t18b_tw_def(d2, st);
    if (al_is_null(al_at_c<0>(r))) {
      return r;
    } else {
      return xal_t18b_emit_gen_sols(gr, al_tail(sols), st, al_cons(al_at_c<1>(r), acc));
    }
  }
}

/// Rewrite all top-level forms: drop consumed effect traits/impls/generics, rewrite reachable defs, scrub unreached eff defs.
// local
[[nodiscard]] AlVal xal_t18b_emit_forms(auto forms, auto st, auto reach, auto dts, auto has_roots, auto acc) {
  if (al_is_null(forms)) {
    return std::vector<AlVal>{true, al_reverse(acc), nullptr, nullptr};
  } else {
    const auto f = al_head(forms);
    if (!al_is_pair(f)) {
      return xal_t18b_emit_forms(al_tail(forms), st, reach, dts, has_roots, al_cons(f, acc));
    } else if (al_eq(al_head(f), al_sym("trait")) &&
      al_is_pair(al_tail(f)) &&
      al_is_pair(al_head(al_tail(f))) &&
      al_is_sym(al_head(al_head(al_tail(f)))) &&
      al_has(al_at_c<0>(st), al_string_downcase(al_str(al_head(al_head(al_tail(f))))))) {
      return xal_t18b_emit_forms(al_tail(forms), st, reach, dts, has_roots, acc);
    } else if (xal_t18b_impl_of_etrait_p(f, al_at_c<0>(st))) {
      return xal_t18b_emit_forms(al_tail(forms), st, reach, dts, has_roots, acc);
    } else if (al_truthy(xal_t15c_def_head_p(al_head(f))) &&
      al_is_pair(al_tail(f)) &&
      al_is_pair(al_head(al_tail(f))) &&
      al_is_sym(al_head(al_head(al_tail(f)))) &&
      al_has(al_at_c<4>(st), al_string_downcase(al_str(al_head(al_head(al_tail(f))))))) {
      return xal_t18b_emit_forms(al_tail(forms), st, reach, dts, has_roots, acc);
    } else if (al_truthy(xal_t15c_def_head_p(al_head(f))) && al_is_pair(al_tail(f))) {
      const auto nm = al_if(al_is_pair(al_head(al_tail(f))), [&]() { return al_head(al_head(al_tail(f))); }, [&]() { return al_head(al_tail(f)); });
      const auto low = al_if(al_is_sym(nm), [&]() { return al_string_downcase(al_str(nm)); }, [&]() { return ""; });
      if (!(al_has(reach, low))) {
        return xal_t18b_emit_forms(
          al_tail(forms),
          st,
          reach,
          dts,
          has_roots,
          al_cons(xal_t18b_scrub_eff_def(f, st, dts), acc)
        );
      } else {
        const auto r = xal_t18b_tw_def(f, st);
        if (al_is_null(al_at_c<0>(r))) {
          return r;
        } else {
          return xal_t18b_emit_forms(
            al_tail(forms),
            st,
            reach,
            dts,
            has_roots,
            al_cons(al_at_c<1>(r), acc)
          );
        }
      }
    } else if ((!al_truthy(has_roots)) &&
      al_truthy(al_member(al_head(f), sexp(al_sym("law"), al_sym("bidi-law"), al_sym("verify-theorem")))) &&
      (xal_proper_list_len(f) == int64_t{5})) {
      const auto rl = xal_t18b_tw(
        al_nth(int64_t{3}, f),
        xal_t18b_param_env(al_nth(int64_t{2}, f), AlMap{}),
        nullptr,
        st
      );
      if (al_is_null(al_at_c<0>(rl))) {
        return rl;
      } else {
        const auto rr = xal_t18b_tw(
          al_nth(int64_t{4}, f),
          xal_t18b_param_env(al_nth(int64_t{2}, f), AlMap{}),
          nullptr,
          st
        );
        if (al_is_null(al_at_c<0>(rr))) {
          return rr;
        } else {
          return xal_t18b_emit_forms(
            al_tail(forms),
            st,
            reach,
            dts,
            has_roots,
            al_cons(al_list(
              al_head(f),
              al_head(al_tail(f)),
              al_nth(int64_t{2}, f),
              al_at_c<1>(rl),
              al_at_c<1>(rr)
            ), acc)
          );
        }
      }
    } else if (al_eq(al_head(f), al_sym("type")) &&
      al_is_pair(al_tail(f)) &&
      (!(al_is_null(xal_t18b_dyn_in_type(al_nth(int64_t{2}, f), dts))))) {
      return xal_t18b_emit_forms(al_tail(forms), st, reach, dts, has_roots, acc);
    } else if (al_truthy(al_member(al_head(f), sexp(al_sym("struct"), al_sym("defstruct"), al_sym("data")))) &&
      al_is_pair(al_tail(f)) &&
      (!(al_is_null(xal_t18b_dyn_in_type(al_tail(al_tail(f)), dts))))) {
      return xal_t18b_emit_forms(al_tail(forms), st, reach, dts, has_roots, acc);
    } else {
      return xal_t18b_emit_forms(al_tail(forms), st, reach, dts, has_roots, al_cons(f, acc));
    }
  }
}

/// If `--roots` directly requested an effect-trait generic `g` that has an impure solution, fail closed with Section 3.3 text.
// local
[[nodiscard]] AlVal xal_t18b_chk_root_gens(auto gns, auto gens, auto reach) {
  if (al_is_null(gns)) {
    return al_cons(true, nullptr);
  } else {
    const auto g = al_head(gns);
    const auto gr = al_get(gens, g);
    if (!(al_has(reach, g))) {
      return xal_t18b_chk_root_gens(al_tail(gns), gens, reach);
    } else {
      const auto bad = xal_t18b_first_impure_sol(al_at_c<6>(gr));
      if (!al_is_null(bad)) {
        return al_cons(nullptr, al_if(al_is_null(al_at_c<3>(bad)), [&]() { return al_cat("Trait error: instance ", g, " is effectful and cannot be extracted"); }, [&]() { return xal_t18b_impure_err(al_at_c<3>(bad)); }));
      } else {
        return xal_t18b_chk_root_gens(al_tail(gns), gens, reach);
      }
    }
  }
}

/// First impure solution in `sols`, or nil.
// local
[[nodiscard]] AlVal xal_t18b_first_impure_sol(auto sols) {
  if (al_is_null(sols)) {
    return nullptr;
  } else if (!al_truthy(al_at_c<2>(al_head(sols)))) {
    return al_head(sols);
  } else {
    return xal_t18b_first_impure_sol(al_tail(sols));
  }
}

/// Zero-instance check: every target effect-trait constrained generic must have >= 1 pure instance.
// local
[[nodiscard]] AlVal xal_t18b_chk_zero_gens(auto gns, auto gens, auto reach, auto has_roots) {
  if (al_is_null(gns)) {
    return al_cons(true, nullptr);
  } else {
    const auto g = al_head(gns);
    const auto gr = al_get(gens, g);
    if (al_truthy(has_roots) && (!(al_has(reach, g)))) {
      return xal_t18b_chk_zero_gens(al_tail(gns), gens, reach, has_roots);
    } else if (xal_t18b_count_pure_sols(al_at_c<6>(gr), int64_t{0}) == int64_t{0}) {
      return al_cons(nullptr, al_cat("Verification target ", al_at_c<0>(gr), " has zero checked instances: no pure impl satisfies its constraints"));
    } else {
      return xal_t18b_chk_zero_gens(al_tail(gns), gens, reach, has_roots);
    }
  }
}

/// Count pure solutions in `sols`.
// local
[[nodiscard]] int64_t xal_t18b_count_pure_sols(auto sols, int64_t n) {
  if (al_is_null(sols)) {
    return n;
  } else {
    return xal_t18b_count_pure_sols(
      al_tail(sols),
      al_if(al_truthy(al_at_c<2>(al_head(sols))), [&]() { return al_fx_add(n, int64_t{1}); }, [&]() { return n; })
    );
  }
}

/// Zero-instance check: every effect-trait parameterized impl must yield >= 1 pure instance (whole-file mode).
// local
[[nodiscard]] AlVal xal_t18b_chk_zero_pimpls(auto tns, auto st) {
  if (al_is_null(tns)) {
    return al_cons(true, nullptr);
  } else {
    const auto tn = al_head(tns);
    const auto pis = al_get(al_at_c<3>(st), tn);
    const auto pure_is = xal_t18b_pure_insts(al_map_get_or(al_at_c<2>(st), tn, nullptr), nullptr);
    const auto bad = xal_t18b_unused_pimpl(pis, pure_is);
    if (!al_is_null(bad)) {
      return al_cons(nullptr, al_cat("Verification target impl of ", tn, " for (", xal_t18b_tuple_text(al_at_c<4>(bad)), ") has zero checked instances"));
    } else {
      return xal_t18b_chk_zero_pimpls(al_tail(tns), st);
    }
  }
}

/// First parameterized impl with no pure generated instance matching its patterns.
// local
[[nodiscard]] AlVal xal_t18b_unused_pimpl(auto pis, auto is) {
  if (al_is_null(pis)) {
    return nullptr;
  } else if (xal_t18b_pimpl_has_inst_p(al_head(pis), is)) {
    return xal_t18b_unused_pimpl(al_tail(pis), is);
  } else {
    return al_head(pis);
  }
}

/// True when some parameterized-origin pure instance in `is` matches `pi`'s patterns.
// local
[[nodiscard]] bool xal_t18b_pimpl_has_inst_p(auto pi, auto is) {
  if (al_is_null(is)) {
    return false;
  } else if (al_eq(al_at_c<5>(al_head(is)), al_sym("param")) &&
    al_truthy(al_head(xal_t18b_match_list(
      al_at_c<4>(pi),
      al_at_c<1>(al_head(is)),
      xal_t18b_map_car(al_at_c<1>(pi)),
      AlMap{},
      AlMap{}
    )))) {
    return true;
  } else {
    return xal_t18b_pimpl_has_inst_p(pi, al_tail(is));
  }
}

/// Zero-instance check: every effect-trait default method must be inherited by >= 1 pure instance (whole-file mode).
// local
[[nodiscard]] AlVal xal_t18b_chk_zero_defaults(auto tns, auto st) {
  if (al_is_null(tns)) {
    return al_cons(true, nullptr);
  } else {
    const auto tr = al_get(al_at_c<0>(st), al_head(tns));
    const auto is = xal_t18b_pure_insts(al_map_get_or(al_at_c<2>(st), al_head(tns), nullptr), nullptr);
    const auto bad = xal_t18b_unused_default(al_at_c<5>(tr), is);
    if (!al_is_null(bad)) {
      return al_cons(nullptr, al_cat("Verification target default method ", bad, " of trait ", al_head(tns), " has zero checked instances (no pure instance inherits it)"));
    } else {
      return xal_t18b_chk_zero_defaults(al_tail(tns), st);
    }
  }
}

/// Filter pure instances of a trait.
// local
[[nodiscard]] AlVal xal_t18b_pure_insts(auto is, auto acc) {
  if (al_is_null(is)) {
    return al_reverse(acc);
  } else if (al_truthy(al_at_c<6>(al_head(is)))) {
    return xal_t18b_pure_insts(al_tail(is), al_cons(al_head(is), acc));
  } else {
    return xal_t18b_pure_insts(al_tail(is), acc);
  }
}

/// First default method not inherited by any pure instance.
// local
[[nodiscard]] AlVal xal_t18b_unused_default(auto ms, auto is) {
  if (al_is_null(ms)) {
    return nullptr;
  } else if ((!al_is_null(al_at_c<5>(al_head(ms)))) &&
    (!(xal_t18b_inherits_p(al_at_c<0>(al_head(ms)), is)))) {
    return al_at_c<0>(al_head(ms));
  } else {
    return xal_t18b_unused_default(al_tail(ms), is);
  }
}

/// True when some instance in `is` does not override method `m`.
// local
[[nodiscard]] bool xal_t18b_inherits_p(std::string m, auto is) {
  if (al_is_null(is)) {
    return false;
  } else if (!(al_has(al_at_c<3>(al_head(is)), m))) {
    return true;
  } else {
    return xal_t18b_inherits_p(m, al_tail(is));
  }
}

/// Check supertrait obligations on every concrete instance (including effect variance compatibility).
// local
[[nodiscard]] AlVal xal_t18b_chk_all_supers(auto tns, auto st) {
  if (al_is_null(tns)) {
    return al_cons(true, nullptr);
  } else {
    return xal_let_ok(
      (_r(xal_t18b_chk_inst_list_supers(al_map_get_or(al_at_c<2>(st), al_head(tns), nullptr), st)))(),
      xal_t18b_chk_all_supers(al_tail(tns), st)
    );
  }
}

/// Check supertrait obligations for one trait's instance list.
// local
[[nodiscard]] AlVal xal_t18b_chk_inst_list_supers(auto is, auto st) {
  if (al_is_null(is)) {
    return al_cons(true, nullptr);
  } else {
    const auto inst = al_head(is);
    const auto tr = al_get(al_at_c<0>(st), al_at_c<0>(inst));
    return xal_let_ok(
      (_s(xal_t18b_chk_inst_supers(al_at_c<6>(tr), tr, inst, st)))(),
      xal_t18b_chk_inst_list_supers(al_tail(is), st)
    );
  }
}

/// Check every supertrait of instance `inst`.
// local
[[nodiscard]] AlVal xal_t18b_chk_inst_supers(auto ss, auto tr, auto inst, auto st) {
  if (al_is_null(ss)) {
    return al_cons(true, nullptr);
  } else {
    const auto sup = al_string_downcase(al_str(al_head(al_head(ss))));
    const auto bm = xal_t15_zip_map(al_at_c<1>(tr), al_at_c<1>(inst), AlMap{});
    const auto em = xal_t15_zip_map(al_at_c<2>(tr), al_at_c<2>(inst), AlMap{});
    if (al_has(al_at_c<0>(st), sup)) {
      const auto str0 = al_get(al_at_c<0>(st), sup);
      const auto n = xal_proper_list_len(al_at_c<1>(str0));
      const auto m = xal_proper_list_len(al_at_c<2>(str0));
      const auto tup = xal_t18b_tsubst_list(xal_t18b_taken(al_tail(al_head(ss)), n), bm);
      const auto ea = xal_t18b_pad_effs(xal_t15_dropn(al_tail(al_head(ss)), n), m);
      const auto sinst = xal_t18b_find_inst(sup, tup, st);
      if (al_is_null(sinst)) {
        return al_cons(nullptr, al_cat("Type error: types (", xal_t18b_tuple_text(tup), ") do not implement trait ", sup, " required by the impl of ", al_at_c<0>(tr), " for (", xal_t18b_tuple_text(al_at_c<1>(inst)), ")"));
      } else {
        const auto req = xal_t18b_norm_eff_list(ea, em, nullptr, nullptr);
        const auto ok = al_and(
          al_head(req),
          [&]() -> AlVal {
            return xal_t18b_super_effs_ok(
              al_at_c<2>(sinst),
              al_tail(req),
              al_at_c<2>(str0),
              al_at_c<3>(str0)
            );
          }
        );
        if (al_truthy(ok)) {
          return xal_t18b_chk_inst_supers(al_tail(ss), tr, inst, st);
        } else {
          return al_cons(nullptr, al_cat("Type error: supertrait ", sup, " for (", xal_t18b_tuple_text(tup), ") has incompatible effects for impl of ", al_at_c<0>(tr)));
        }
      }
    } else {
      const auto tup = xal_t18b_tsubst_list(al_tail(al_head(ss)), bm);
      if (xal_t18b_other_impl_p(sup, tup, st)) {
        return xal_t18b_chk_inst_supers(al_tail(ss), tr, inst, st);
      } else {
        return al_cons(nullptr, al_cat("Type error: types (", xal_t18b_tuple_text(tup), ") do not implement trait ", sup, " required by the impl of ", al_at_c<0>(tr), " for (", xal_t18b_tuple_text(al_at_c<1>(inst)), ")"));
      }
    }
  }
}

/// True when every supertrait effect argument satisfies its variance against `req`.
// local
[[nodiscard]] bool xal_t18b_super_effs_ok(auto actuals, auto reqs, auto eps, auto varmap) {
  if (al_is_null(actuals) || al_is_null(reqs) || al_is_null(eps)) {
    return true;
  } else if (xal_t18b_eff_compat_p(al_get(varmap, al_head(eps)), al_head(actuals), al_head(reqs))) {
    return xal_t18b_super_effs_ok(al_tail(actuals), al_tail(reqs), al_tail(eps), varmap);
  } else {
    return false;
  }
}

/// Emission round with bounded on-demand parameterized impl instantiation.
// local
[[nodiscard]] AlVal xal_t18b_rounds(auto forms, auto st, auto reach, auto direct_roots, auto dts, auto has_roots, int64_t n) {
  return xal_let_ok(
    (_o(xal_t18b_chk_overlap(al_map_keys(al_at_c<0>(st)), st)))(_s(xal_t18b_chk_all_supers(al_map_keys(al_at_c<0>(st)), st)), gens(xal_t18b_collect_gens(forms, st, AlMap{})), _rg(al_if(al_truthy(has_roots), [&]() { return xal_t18b_chk_root_gens(al_map_keys(gens), gens, direct_roots); }, [&]() { return al_cons(true, nullptr); }))),
    [&]() -> AlVal {
      const auto sigs = xal_t18b_collect_psigs(forms, gens, AlMap{});
      const auto st2 = std::vector<AlVal>{
        al_at_c<0>(st),
        al_at_c<1>(st),
        al_at_c<2>(st),
        al_at_c<3>(st),
        gens,
        al_at_c<5>(st),
        al_at_c<6>(st),
        sigs,
      };
      const auto r = xal_t18b_emit_forms(forms, st2, reach, dts, has_roots, nullptr);
      const auto gi = al_if(al_truthy(al_at_c<0>(r)), [&]() { return xal_t18b_emit_pure_insts(al_map_keys(al_at_c<2>(st2)), st2, nullptr); }, [&]() { return r; });
      const auto gg = al_if((al_truthy(al_at_c<0>(r)) && al_truthy(al_at_c<0>(gi))), [&]() { return xal_t18b_emit_pure_gens(al_map_keys(gens), st2, al_at_c<1>(gi)); }, [&]() { return gi; });
      if (al_truthy(al_at_c<0>(r)) && al_truthy(al_at_c<0>(gi)) && al_truthy(al_at_c<0>(gg))) {
        return xal_let_ok(
          (_zg(xal_t18b_chk_zero_gens(al_map_keys(gens), gens, reach, has_roots)))(_zp(al_if(al_truthy(has_roots), [&]() { return al_cons(true, nullptr); }, [&]() { return xal_t18b_chk_zero_pimpls(al_map_keys(al_at_c<3>(st2)), st2); })), _zd(al_if(al_truthy(has_roots), [&]() { return al_cons(true, nullptr); }, [&]() { return xal_t18b_chk_zero_defaults(al_map_keys(al_at_c<0>(st2)), st2); }))),
          al_cons(true, xal_append_fast(al_at_c<1>(r), al_reverse(al_at_c<1>(gg))))
        );
      } else if ((!al_is_null(al_at_c<3>(gg))) &&
        (n < int64_t{8}) &&
        (!(al_is_null(xal_t18b_serve_need(al_at_c<3>(gg), st))))) {
        return xal_t18b_rounds(
          forms,
          xal_t18b_add_inst(xal_t18b_serve_need(al_at_c<3>(gg), st), st),
          reach,
          direct_roots,
          dts,
          has_roots,
          al_fx_add(n, int64_t{1})
        );
      } else {
        return al_cons(nullptr, al_at_c<1>(gg));
      }
    }()
  );
}

/// Entry point for Wave-T18B proof-tool parity in alien-lean (runs right before xal-t15-desugar).
[[nodiscard]] AlVal xal_t18b_desugar(auto forms, auto roots) {
  if (!xal_t18b_present_p(forms)) {
    return al_cons(true, forms);
  } else {
    const auto rs = xal_t18b_find_sym(al_list(forms), "__xt18_");
    const auto re = xal_t15_rec_impl_err(forms);
    if (!al_is_null(rs)) {
      return al_cons(nullptr, al_cat("Trait error: symbol ", al_str(rs), " uses the reserved __xt18_ namespace"));
    } else if (!al_is_null(re)) {
      return al_cons(nullptr, re);
    } else {
      const auto has_roots = (!al_is_null(roots));
      const auto dts = xal_t18b_collect_dyn_types(forms, AlMap{}, int64_t{16});
      const auto ds = xal_t18b_reach_seeds(forms, AlMap{}, nullptr);
      const auto direct_roots = al_if(al_truthy(has_roots), [&]() { return al_tail(xal_t18b_root_seeds(roots, al_head(ds), nullptr, AlMap{})); }, [&]() { return AlMap{}; });
      const auto reach = xal_t18b_compute_reach(forms, roots);
      return xal_let_ok(
        (_dn(xal_t18b_chk_reach_dyn(forms, reach, dts, has_roots)))(_al(
          xal_t15_alias_targets(
            forms,
            xal_t15_alias_names(forms, AlMap{}),
            xal_t15_trait_names(forms, AlMap{})
          )
        ), st1(
          xal_t18b_collect_traits(
            forms,
            std::vector<AlVal>{
              AlMap{},
              AlMap{},
              AlMap{},
              AlMap{},
              AlMap{},
              AlMap{},
              AlMap{},
              AlMap{},
            }
          )
        ), _sh(xal_t18b_chk_all_shorthand(forms, al_at_c<0>(st1))), st2(xal_t18b_collect_impls(forms, st1))),
        [&]() -> AlVal {
          if (al_len(al_at_c<0>(st2)) == int64_t{0}) {
            const auto r = xal_t18b_emit_forms(forms, st2, reach, dts, has_roots, nullptr);
            if (al_truthy(al_at_c<0>(r))) {
              return al_cons(true, al_at_c<1>(r));
            } else {
              return al_cons(nullptr, al_at_c<1>(r));
            }
          } else {
            const auto st3 = xal_t18b_inst_fix(xal_t18b_demand(forms, st2, nullptr), st2, int64_t{16});
            return xal_t18b_rounds(forms, st3, reach, direct_roots, dts, has_roots, int64_t{0});
          }
        }()
      );
    }
  }
}

