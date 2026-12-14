// [Alien pure view (cpp) | 87 fns, 0 structs | 0 effectful]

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
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}

[[nodiscard]] AlVal xal_t18a_dx_list(auto xs, int64_t d, auto acc);
[[nodiscard]] AlVal xal_t18a_dx(auto e, int64_t d);
[[nodiscard]] AlVal xal_t18a_dx_case(auto cls, int64_t d, auto acc);
[[nodiscard]] AlVal xal_t18a_bad_step(auto steps);
[[nodiscard]] AlVal xal_t18a_zip_binds(auto bs, auto gs, auto acc);
[[nodiscard]] AlVal xal_t18a_gens(int64_t n, int64_t d, int64_t i, auto acc);
[[nodiscard]] AlVal xal_t18a_inits_full(auto bs, auto gs, auto pbs, auto acc);
[[nodiscard]] AlVal xal_t18a_taken(auto xs, int64_t n);
[[nodiscard]] AlVal xal_t18a_lower_bform(auto e, int64_t d);
[[nodiscard]] AlVal xal_t18a_rw_pat(auto p, bool inor, auto ds);
[[nodiscard]] AlVal xal_t18a_rw_pat_list(auto ps, bool inor, auto ds, auto acc);
[[nodiscard]] AlVal xal_t18a_pat_syms_list(auto ps, auto acc);
[[nodiscard]] AlVal xal_t18a_arm_out(auto pat, auto ds, auto sr, int64_t d);
[[nodiscard]] AlVal xal_t18a_dx_match(auto e, int64_t d);
[[nodiscard]] AlVal xal_t18a_variants(auto forms, auto acc);
[[nodiscard]] AlVal xal_t18a_put_variants(auto vs, auto dn, auto acc);
[[nodiscard]] AlVal xal_t18a_adt_pass(auto e, auto vars);
[[nodiscard]] AlVal xal_t18a_wrap_variant(auto cl, auto vars);
[[nodiscard]] AlVal xal_t18a_lower_top(auto cl);
[[nodiscard]] AlVal xal_t18a_ty_ctx(auto forms, auto aliases, auto noms);
[[nodiscard]] AlVal xal_t18a_ty_exp_list(auto tys, auto ctx, auto tps, int64_t depth, auto acc);
[[nodiscard]] AlVal xal_t18a_alias_exp(auto ty, auto body, auto ctx, auto tps, int64_t depth);
[[nodiscard]] AlVal xal_t18a_filter_syms(auto xs, auto acc);
[[nodiscard]] AlVal xal_t18a_ty_pass(auto e, auto ctx, auto tps, auto acc);
[[nodiscard]] AlVal xal_t18a_ty_node(auto e, auto ctx, auto tps);
[[nodiscard]] AlVal xal_t18a_ty_test_form(auto ty, std::string sv, auto vmap, auto smap);
[[nodiscard]] AlVal xal_t18a_variant_tags(auto d, auto vmap);
[[nodiscard]] AlVal xal_t18a_vtags_loop(auto ks, auto vmap, std::string dn, auto acc);
[[nodiscard]] AlVal xal_t18a_field_conds(auto fs, std::string sv, auto vmap, auto smap, auto acc);
[[nodiscard]] std::string xal_t18a_count(auto fs, std::string sv);
[[nodiscard]] AlVal xal_t18a_field_binds(auto fs, std::string sv, auto vmap, auto smap, auto bnds, auto bvs);
[[nodiscard]] AlVal xal_t18a_dflt_vec(auto ps, std::string sv, int64_t i, auto vmap, auto smap, auto acc);
[[nodiscard]] AlVal xal_t18a_dflt_fields(auto fs, std::string sv, auto vmap, auto smap, auto acc);
[[nodiscard]] bool xal_t18a_typed_cls_p(auto cls);
[[nodiscard]] std::string xal_t18a_wrap_dflts(auto pres, auto ds, std::string inner, auto nf, auto int_vars, auto tenv, auto bvars);
[[nodiscard]] AlVal xal_t18a_filter(auto pred, auto xs);
[[nodiscard]] bool xal_t18a_any_p(auto pred, auto xs);
[[nodiscard]] AlVal xal_t18a_map(auto f, auto xs);

/// A bindable name: a symbol other than nil and t.
// local
[[nodiscard]] bool xal_t18a_name_sym_p(auto x) {
  return (al_is_sym(x) && (!al_is_null(x)) && (!(al_eq(x, true))));
}

/// Lowercased name of a non-nil symbol, or "" for anything else.
// local
[[nodiscard]] std::string xal_t18a_nm(auto x) {
  if (al_is_sym(x) && (!al_is_null(x))) {
    return al_string_downcase(al_str(x));
  } else {
    return "";
  }
}

/// True for one of the four reserved optional-binding form names.
[[nodiscard]] bool xal_t18a_bform_p(auto x) {
  const auto s = xal_t18a_nm(x);
  return (al_equal(s, "if-some") ||
    al_equal(s, "when-some") ||
    al_equal(s, "if-match") ||
    al_equal(s, "when-match"));
}

/// A bindable variable of a binding form: a name symbol that is not a keyword.
// local
[[nodiscard]] bool xal_t18a_var_p(auto x) {
  return (xal_t18a_name_sym_p(x) && (!al_truthy(xal_t15_kw_p(x))));
}

/// Shallow scan for a symbol spelling the reserved `__xt18a_` prefix; quoted data is skipped.
// local
[[nodiscard]] AlVal xal_t18a_find_res(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else if (al_is_pair(al_head(stk))) {
    if (al_eq(al_head(al_head(stk)), al_sym("quote"))) {
      return xal_t18a_find_res(al_tail(stk));
    } else {
      return xal_t18a_find_res(al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))));
    }
  } else if (al_truthy(xal_str_contains_p(xal_t18a_nm(al_head(stk)), "__xt18a_"))) {
    return al_head(stk);
  } else {
    return xal_t18a_find_res(al_tail(stk));
  }
}

/// Fast path: does the program spell any Wave-T18A head (`record`, `:` or a binding form) outside quoted data?
// local
[[nodiscard]] bool xal_t18a_present_p(auto stk) {
  if (al_is_null(stk)) {
    return false;
  } else if (al_is_pair(al_head(stk))) {
    if (al_eq(al_head(al_head(stk)), al_sym("quote"))) {
      return xal_t18a_present_p(al_tail(stk));
    } else {
      return xal_t18a_present_p(al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))));
    }
  } else if (al_truthy([&]() -> AlVal {
    const auto s = xal_t18a_nm(al_head(stk));
    return (al_equal(s, "record") || al_equal(s, ":") || xal_t18a_bform_p(al_head(stk)));
  }())) {
    return true;
  } else {
    return xal_t18a_present_p(al_tail(stk));
  }
}

/// Wave-T18A pre-pass entry: reject reserved spellings, then validate and lower every form.
[[nodiscard]] AlVal xal_t18a_desugar(auto forms) {
  const auto rs = xal_t18a_find_res(al_list(forms));
  if (!al_is_null(rs)) {
    return al_cons(nullptr, al_cat("Reserved extractor name is not allowed in source: ", al_str(rs)));
  } else if (!xal_t18a_present_p(al_list(forms))) {
    return al_cons(true, xal_t18a_adt_pass(forms, xal_t18a_variants(forms, AlMap{})));
  } else {
    return xal_let_ok(
      (fs(xal_t18a_dx_list(forms, int64_t{0}, nullptr)))(),
      xal_t18a_ty_pass(
        xal_t18a_adt_pass(fs, xal_t18a_variants(fs, AlMap{})),
        xal_t18a_ty_ctx(fs, AlMap{}, AlMap{}),
        nullptr,
        nullptr
      )
    );
  }
}

/// Rewrite every element of a list at gensym depth `d`.
// local
[[nodiscard]] AlVal xal_t18a_dx_list(auto xs, int64_t d, auto acc) {
  if (!al_is_pair(xs)) {
    return al_cons(true, xal_append_fast(al_reverse(acc), xs));
  } else {
    return xal_let_ok(
      (e(xal_t18a_dx(al_head(xs), d)))(),
      xal_t18a_dx_list(al_tail(xs), d, al_cons(e, acc))
    );
  }
}

/// Name a definition form binds, or nil.
// local
[[nodiscard]] AlVal xal_t18a_def_name(auto e) {
  if (!al_is_pair(al_tail(e))) {
    return nullptr;
  } else if (al_is_pair(al_head(al_tail(e)))) {
    return al_head(al_head(al_tail(e)));
  } else {
    return al_head(al_tail(e));
  }
}

/// Rewrite one expression: binding forms are lowered, `match` arms re-encoded, `case` datums and quoted data kept.
// local
[[nodiscard]] AlVal xal_t18a_dx(auto e, int64_t d) {
  if (!(al_is_pair(e) && al_truthy(xal_proper_list_p(e)))) {
    return al_cons(true, e);
  } else if (al_eq(al_head(e), al_sym("quote"))) {
    return al_cons(true, e);
  } else if (xal_t18a_bform_p(al_head(e))) {
    return xal_let_ok(
      (lo(xal_t18a_lower_bform(e, d)))(),
      xal_t18a_dx(lo, al_fx_add(d, int64_t{1}))
    );
  } else if ((al_truthy(xal_t15c_def_head_p(al_head(e))) || al_eq(al_head(e), al_sym("defmacro"))) &&
    xal_t18a_bform_p(xal_t18a_def_name(e))) {
    return al_cons(nullptr, al_cat("Cannot redefine builtin/special op '", xal_t18a_nm(xal_t18a_def_name(e)), "'"));
  } else if (al_eq(al_head(e), al_sym("match"))) {
    return xal_t18a_dx_match(e, d);
  } else if (al_eq(al_head(e), al_sym("case")) && al_is_pair(al_tail(e))) {
    return xal_let_ok(
      (k(xal_t18a_dx(al_head(al_tail(e)), d)))(cls(xal_t18a_dx_case(al_tail(al_tail(e)), d, nullptr))),
      al_cons(true, al_cons(al_sym("case"), al_cons(k, cls)))
    );
  } else if (al_eq(al_head(e), al_sym("->>"))) {
    const auto bad = xal_t18a_bad_step(al_tail(e));
    if (al_is_null(bad)) {
      return xal_t18a_dx_list(e, d, nullptr);
    } else {
      return al_cons(nullptr, al_cat("Invalid ->> step: ", al_format_sexp(bad)));
    }
  } else {
    return xal_t18a_dx_list(e, d, nullptr);
  }
}

/// `case` clauses: datums verbatim, bodies rewritten.
// local
[[nodiscard]] AlVal xal_t18a_dx_case(auto cls, int64_t d, auto acc) {
  if (!al_is_pair(cls)) {
    return al_cons(true, al_reverse(acc));
  } else if (!(al_is_pair(al_head(cls)) && al_truthy(xal_proper_list_p(al_head(cls))))) {
    return xal_t18a_dx_case(al_tail(cls), d, al_cons(al_head(cls), acc));
  } else {
    return xal_let_ok(
      (b(xal_t18a_dx_list(al_tail(al_head(cls)), d, nullptr)))(),
      xal_t18a_dx_case(al_tail(cls), d, al_cons(al_cons(al_head(al_head(cls)), b), acc))
    );
  }
}

/// First `->>` step headed by a binding form (a bad thread head, like every other special form), or nil.
// local
[[nodiscard]] AlVal xal_t18a_bad_step(auto steps) {
  if (!al_is_pair(steps)) {
    return nullptr;
  } else if (xal_t18a_bform_p(al_head(steps)) ||
    (al_is_pair(al_head(steps)) && xal_t18a_bform_p(al_head(al_head(steps))))) {
    return al_head(steps);
  } else {
    return xal_t18a_bad_step(al_tail(steps));
  }
}

/// Gensym `__xt18a_g<d>_<i>`: depth-indexed so a nested form never captures an outer one's temporaries.
// local
[[nodiscard]] AlVal xal_t18a_gs(int64_t d, int64_t i) {
  return al_sym(al_cat("__xt18a_g", al_str(d), "_", al_str(i)));
}

/// Validate one binding-list entry `(x e)` or `((x T) e)`.
// local
[[nodiscard]] bool xal_t18a_bind_ok_p(auto b) {
  return (al_is_pair(b) &&
    al_truthy(xal_proper_list_p(b)) &&
    (xal_proper_list_len(b) == int64_t{2}) &&
    (xal_t18a_var_p(al_head(b)) ||
      (al_is_pair(al_head(b)) &&
        al_truthy(xal_proper_list_p(al_head(b))) &&
        (xal_proper_list_len(al_head(b)) == int64_t{2}) &&
        xal_t18a_var_p(al_head(al_head(b))))));
}

/// Parse the binding part of `if-some` / `when-some` into a list of `(lhs e)` entries, or an error.
// local
[[nodiscard]] AlVal xal_t18a_parse_binds(auto b, std::string who) {
  const auto msg = al_cat(who, ": expected (var expr) or ((var expr) ...) with valid variable symbols");
  if (!(al_is_pair(b) && al_truthy(xal_proper_list_p(b)))) {
    return al_cons(nullptr, msg);
  } else if (al_is_sym(al_head(b))) {
    if (xal_t18a_bind_ok_p(b)) {
      return al_cons(true, al_list(b));
    } else {
      return al_cons(nullptr, msg);
    }
  } else if (al_truthy(xal_list_all_p(
    [=](auto x) -> AlVal {
      return xal_t18a_bind_ok_p(x);
    },
    b
  ))) {
    return al_cons(true, b);
  } else {
    return al_cons(nullptr, msg);
  }
}

/// `(if (null g1) dflt (if (null g2) dflt ... inner))` over a list of gensyms.
// local
[[nodiscard]] AlVal xal_t18a_nest(auto gs, auto dflt, auto inner) {
  if (al_is_null(gs)) {
    return inner;
  } else {
    return al_list(
      al_sym("if"),
      al_list(al_sym("null"), al_head(gs)),
      dflt,
      xal_t18a_nest(al_tail(gs), dflt, inner)
    );
  }
}

/// `let` binding each user binder (exactly as written, typed or not) to its gensym.
// local
[[nodiscard]] AlVal xal_t18a_user_let(auto bs, auto gs, auto body) {
  return al_list(al_sym("let"), xal_t18a_zip_binds(bs, gs, nullptr), body);
}

/// Pair binders with gensyms: `((lhs1 g1) ...)`.
// local
[[nodiscard]] AlVal xal_t18a_zip_binds(auto bs, auto gs, auto acc) {
  if (al_is_null(bs) || al_is_null(gs)) {
    return al_reverse(acc);
  } else {
    return xal_t18a_zip_binds(
      al_tail(bs),
      al_tail(gs),
      al_cons(al_list(al_head(al_head(bs)), al_head(gs)), acc)
    );
  }
}

/// Lower `(if-some binds then else)`: one else, no capture, every binder re-narrowed before `then` (exact: a later
/// gensym is non-nil only when every earlier one was).
// local
[[nodiscard]] AlVal xal_t18a_lower_some(auto bs, auto then, auto els, int64_t d) {
  const auto gs = xal_t18a_gens(xal_proper_list_len(bs), d, int64_t{0}, nullptr);
  const auto inits = xal_t18a_inits_full(bs, gs, nullptr, nullptr);
  const auto last_g = al_head(al_reverse(gs));
  const auto body = xal_t18a_nest(al_reverse(al_tail(al_reverse(gs))), els, xal_t18a_user_let(bs, gs, then));
  return al_list(
    al_sym("let*"),
    inits,
    al_list(al_sym("if"), al_list(al_sym("null"), last_g), els, body)
  );
}

/// Gensyms g0 .. g(n-1) at depth `d`.
// local
[[nodiscard]] AlVal xal_t18a_gens(int64_t n, int64_t d, int64_t i, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    return xal_t18a_gens(n, d, al_fx_add(i, int64_t{1}), al_cons(xal_t18a_gs(d, i), acc));
  }
}

/// Initializers with each earlier binder in scope: `(gi (if (null g1) nil ... (let ((b1 g1) ...) ei)))`.
// local
[[nodiscard]] AlVal xal_t18a_inits_full(auto bs, auto gs, auto pbs, auto acc) {
  if (al_is_null(bs)) {
    return al_reverse(acc);
  } else {
    const auto pgs = xal_t18a_taken(gs, xal_proper_list_len(pbs));
    const auto e = al_head(al_tail(al_head(bs)));
    const auto init = al_if(al_is_null(pbs), [&]() { return e; }, [&]() { return xal_t18a_nest(pgs, nullptr, xal_t18a_user_let(al_reverse(pbs), pgs, e)); });
    return xal_t18a_inits_full(
      al_tail(bs),
      gs,
      al_cons(al_head(bs), pbs),
      al_cons(al_list(al_nth(xal_proper_list_len(pbs), gs), init), acc)
    );
  }
}

/// First `n` elements of a list.
// local
[[nodiscard]] AlVal xal_t18a_taken(auto xs, int64_t n) {
  if ((n <= int64_t{0}) || (!al_is_pair(xs))) {
    return nullptr;
  } else {
    return al_cons(al_head(xs), xal_t18a_taken(al_tail(xs), al_fx_sub(n, int64_t{1})));
  }
}

/// `(progn body ...)` or nil for an empty body.
// local
[[nodiscard]] AlVal xal_t18a_progn(auto body) {
  if (al_is_null(body)) {
    return nullptr;
  } else {
    return al_cons(al_sym("progn"), body);
  }
}

/// Lower one binding form (contract section 5), with the expander's diagnostics.
// local
[[nodiscard]] AlVal xal_t18a_lower_bform(auto e, int64_t d) {
  const auto s = xal_t18a_nm(al_head(e));
  const auto n = xal_proper_list_len(e);
  if (al_equal(s, "if-some")) {
    if (n < int64_t{3}) {
      return al_cons(nullptr, "if-some: expected (var expr) or ((var expr) ...) with valid variable symbols");
    } else if (n > int64_t{4}) {
      return al_cons(nullptr, "if-some: expected at most 1 else expression");
    } else {
      return xal_let_ok(
        (bs(xal_t18a_parse_binds(al_nth(int64_t{1}, e), "if-some")))(),
        al_cons(true, xal_t18a_lower_some(
          bs,
          al_nth(int64_t{2}, e),
          al_if((n == int64_t{4}), [&]() { return al_nth(int64_t{3}, e); }, [&]() { return nullptr; }),
          d
        ))
      );
    }
  } else if (al_equal(s, "when-some")) {
    if (n < int64_t{2}) {
      return al_cons(nullptr, "when-some: expected (var expr) or ((var expr) ...) with valid variable symbols");
    } else {
      return xal_let_ok(
        (bs(xal_t18a_parse_binds(al_nth(int64_t{1}, e), "when-some")))(),
        al_cons(true, xal_t18a_lower_some(bs, xal_t18a_progn(al_tail(al_tail(e))), nullptr, d))
      );
    }
  } else if (al_equal(s, "if-match")) {
    if ((n < int64_t{4}) || (n > int64_t{5})) {
      return al_cons(nullptr, "if-match: expected (if-match pattern expr then [else])");
    } else {
      return al_cons(true, al_list(
        al_sym("match"),
        al_nth(int64_t{2}, e),
        al_list(al_nth(int64_t{1}, e), al_nth(int64_t{3}, e)),
        al_list(
          al_sym("_"),
          al_if((n == int64_t{5}), [&]() { return al_nth(int64_t{4}, e); }, [&]() { return nullptr; })
        )
      ));
    }
  } else {
    if (n < int64_t{3}) {
      return al_cons(nullptr, "when-match: expected (when-match pattern expr body ...)");
    } else {
      return al_cons(true, al_list(
        al_sym("match"),
        al_nth(int64_t{2}, e),
        al_list(al_nth(int64_t{1}, e), xal_t18a_progn(al_tail(al_tail(al_tail(e))))),
        al_list(al_sym("_"), nullptr)
      ));
    }
  }
}

/// Pattern rewrite result: `(vec t pattern defaults)` with defaults in written order, or `(vec nil msg nil)`.
// local
[[nodiscard]] AlVal xal_t18a_pr(auto p, auto ds) {
  return std::vector<AlVal>{true, p, ds};
}

/// Failure result of the pattern rewrite.
// local
[[nodiscard]] AlVal xal_t18a_pbad(std::string msg) {
  return std::vector<AlVal>{nullptr, msg, nullptr};
}

/// The malformed-field diagnostic.
// local
[[nodiscard]] AlVal xal_t18a_bad_field(auto it) {
  return xal_t18a_pbad(al_cat("Match error: malformed record field pattern ", al_format_sexp(it), ", expected (:k), (:k p), (:k :opt p) or (:k :opt binder default)"));
}

/// The pun / defaulted-binder diagnostic for a `t` or `nil` binder.
// local
[[nodiscard]] AlVal xal_t18a_tnil_err(auto it, std::string k, std::string nm) {
  return xal_t18a_pbad(al_cat("Match error: record pattern pun ", al_format_sexp(it), " cannot bind ", nm, "; write (", k, " name)"));
}

/// `t` or `nil` (also spelled as symbols), the literals that may never bind.
// local
[[nodiscard]] bool xal_t18a_tnil_p(auto x) {
  return (al_is_null(x) ||
    al_eq(x, true) ||
    al_equal(xal_t18a_nm(x), "t") ||
    al_equal(xal_t18a_nm(x), "nil"));
}

/// Split record items into `(fields . open-p)`, or nil when an `&open` is not last.
// local
[[nodiscard]] AlVal xal_t18a_rec_items(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_cons(al_reverse(acc), nullptr);
  } else if (al_equal(xal_t18a_nm(al_head(xs)), "&open")) {
    if (al_is_null(al_tail(xs))) {
      return al_cons(al_reverse(acc), true);
    } else {
      return nullptr;
    }
  } else {
    return xal_t18a_rec_items(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Parse one field item into `(vec t (key mode sub dflt))` (mode `req`, `opt` or `dflt`), or a failure.
// local
[[nodiscard]] AlVal xal_t18a_parse_field(auto it) {
  if (!(al_is_pair(it) && al_truthy(xal_proper_list_p(it)))) {
    return xal_t18a_bad_field(it);
  } else {
    const auto k = al_head(it);
    const auto ks = xal_t18a_nm(k);
    const auto n = xal_proper_list_len(it);
    const auto opt2 = ((n >= int64_t{2}) && al_equal(xal_t18a_nm(al_nth(int64_t{1}, it)), ":opt"));
    if (!al_truthy(xal_t15_kw_p(k))) {
      return xal_t18a_pbad(al_cat("Match error: record pattern key must be a keyword symbol, got ", al_format_sexp(k)));
    } else if (n == int64_t{1}) {
      const auto nm = al_sub(ks, int64_t{1}, al_len(ks));
      if (al_equal(nm, "t") || al_equal(nm, "nil")) {
        return xal_t18a_tnil_err(it, ks, nm);
      } else {
        return std::vector<AlVal>{true, al_list(ks, al_sym("req"), al_sym(nm), nullptr), nullptr};
      }
    } else if ((n == int64_t{2}) && (!al_truthy(opt2))) {
      return std::vector<AlVal>{
        true,
        al_list(ks, al_sym("req"), al_nth(int64_t{1}, it), nullptr),
        nullptr,
      };
    } else if ((n == int64_t{3}) && al_truthy(opt2)) {
      return std::vector<AlVal>{
        true,
        al_list(ks, al_sym("opt"), al_nth(int64_t{2}, it), nullptr),
        nullptr,
      };
    } else if ((n == int64_t{4}) && al_truthy(opt2)) {
      const auto x = al_nth(int64_t{2}, it);
      if (xal_t18a_tnil_p(x)) {
        return xal_t18a_tnil_err(it, ks, (al_is_null(x) ? al_str("nil") : al_str(xal_t18a_nm(x))));
      } else if (al_is_sym(x)) {
        return std::vector<AlVal>{
          true,
          al_list(ks, al_sym("dflt"), x, al_nth(int64_t{3}, it)),
          nullptr,
        };
      } else {
        return xal_t18a_pbad(al_cat("Match error: record pattern default for ", ks, " needs a binder or _ (a refutable pattern cannot follow a default)"));
      }
    } else {
      return xal_t18a_bad_field(it);
    }
  }
}

/// A literal sub-pattern of a record field becomes a class test followed by the literal, the same runtime test,
/// so the model never compares an unvalidated map value against a literal directly.
// local
[[nodiscard]] AlVal xal_t18a_lit_lower(auto p) {
  if (al_is_str(p)) {
    return al_list(al_sym("__xt18a_ty"), al_list(al_sym("quote"), al_sym("str")), p);
  } else if (al_is_int(p)) {
    return al_list(
      al_sym("__xt18a_ty"),
      al_list(
        al_sym("quote"),
        (((p >= int64_t{-1152921504606846976LL}) && (p <= int64_t{1152921504606846975LL})) ? al_sym("i64") : al_sym("int"))
      ),
      p
    );
  } else if (al_is_null(p)) {
    return al_list(al_sym("__xt18a_ty"), al_list(al_sym("quote"), nullptr), al_sym("_"));
  } else if (al_eq(p, true)) {
    return al_list(
      al_sym("__xt18a_ty"),
      al_list(al_sym("quote"), al_list(al_sym("quote"), true)),
      al_sym("_")
    );
  } else if (al_is_pair(p) && al_eq(al_head(p), al_sym("quote"))) {
    return al_list(al_sym("__xt18a_ty"), al_list(al_sym("quote"), p), al_sym("_"));
  } else {
    return p;
  }
}

/// Rewrite the fields of one record pattern in written order, threading the arm's default list.
// local
[[nodiscard]] AlVal xal_t18a_rw_fields(auto its, bool inor, auto seen, auto ds, auto acc) {
  if (al_is_null(its)) {
    return std::vector<AlVal>{true, al_reverse(acc), ds};
  } else {
    const auto fr = xal_t18a_parse_field(al_head(its));
    if (al_is_null(al_at_c<0>(fr))) {
      return fr;
    } else {
      const auto f = al_at_c<1>(fr);
      const auto k = al_nth(int64_t{0}, f);
      const auto mode = al_nth(int64_t{1}, f);
      if (al_has(seen, k)) {
        return xal_t18a_pbad(al_cat("Match error: duplicate record pattern key ", k));
      } else if (inor && al_eq(mode, al_sym("dflt"))) {
        return xal_t18a_pbad("Match error: record pattern defaults are not allowed inside an or pattern");
      } else if (al_eq(mode, al_sym("dflt"))) {
        const auto enc = al_list(
          al_sym("__xt18a_f"),
          al_list(al_sym("quote"), al_list(al_sym(k), al_sym("dflt"), xal_proper_list_len(ds))),
          al_nth(int64_t{2}, f)
        );
        return xal_t18a_rw_fields(
          al_tail(its),
          inor,
          al_put(seen, k, true),
          xal_append_fast(ds, al_list(al_nth(int64_t{3}, f))),
          al_cons(enc, acc)
        );
      } else {
        const auto sr = xal_t18a_rw_pat(al_nth(int64_t{2}, f), inor, ds);
        if (al_is_null(al_at_c<0>(sr))) {
          return sr;
        } else {
          return xal_t18a_rw_fields(
            al_tail(its),
            inor,
            al_put(seen, k, true),
            al_at_c<2>(sr),
            al_cons(al_list(
              al_sym("__xt18a_f"),
              al_list(al_sym("quote"), al_list(al_sym(k), mode, int64_t{0})),
              xal_t18a_lit_lower(al_at_c<1>(sr))
            ), acc)
          );
        }
      }
    }
  }
}

/// Rewrite a pattern: `(record ...)` and `(: p T)` get their reserved encodings, every other compound pattern
/// is rewritten argument by argument (an `or` marks its alternatives), literals and binders are kept.
// local
[[nodiscard]] AlVal xal_t18a_rw_pat(auto p, bool inor, auto ds) {
  const auto hn = al_if((al_is_pair(p) && al_truthy(xal_proper_list_p(p))), [&]() { return xal_t18a_nm(al_head(p)); }, [&]() { return ""; });
  if (al_equal(hn, "")) {
    return xal_t18a_pr(p, ds);
  } else if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit") || al_equal(hn, "__xan_float")) {
    return xal_t18a_pr(p, ds);
  } else if (al_equal(hn, "record")) {
    const auto ir = xal_t18a_rec_items(al_tail(p), nullptr);
    if (al_is_null(ir)) {
      return xal_t18a_pbad("Match error: &open must end a record pattern");
    } else {
      const auto fr = xal_t18a_rw_fields(al_head(ir), inor, AlMap{}, ds, nullptr);
      if (al_is_null(al_at_c<0>(fr))) {
        return fr;
      } else {
        return xal_t18a_pr(
          al_cons(al_sym("__xt18a_rec"), al_cons(al_list(
            al_sym("quote"),
            al_list((al_truthy(al_tail(ir)) ? al_sym("open") : al_sym("closed")))
          ), al_at_c<1>(fr))),
          al_at_c<2>(fr)
        );
      }
    }
  } else if (al_equal(hn, ":")) {
    if (!(xal_proper_list_len(p) == int64_t{3})) {
      return xal_t18a_pbad(al_cat("Match error: type pattern expects (: pattern type), got ", al_format_sexp(p)));
    } else {
      const auto sr = xal_t18a_rw_pat(al_nth(int64_t{1}, p), inor, ds);
      if (al_is_null(al_at_c<0>(sr))) {
        return sr;
      } else {
        return xal_t18a_pr(
          al_list(
            al_sym("__xt18a_ty"),
            al_list(al_sym("quote"), al_nth(int64_t{2}, p)),
            al_at_c<1>(sr)
          ),
          al_at_c<2>(sr)
        );
      }
    }
  } else {
    const auto ar = xal_t18a_rw_pat_list(al_tail(p), (inor || al_equal(hn, "or")), ds, nullptr);
    if (al_is_null(al_at_c<0>(ar))) {
      return ar;
    } else {
      return xal_t18a_pr(al_cons(al_head(p), al_at_c<1>(ar)), al_at_c<2>(ar));
    }
  }
}

/// Rewrite a list of sub-patterns left to right.
// local
[[nodiscard]] AlVal xal_t18a_rw_pat_list(auto ps, bool inor, auto ds, auto acc) {
  if (al_is_null(ps)) {
    return std::vector<AlVal>{true, al_reverse(acc), ds};
  } else {
    const auto r = xal_t18a_rw_pat(al_head(ps), inor, ds);
    if (al_is_null(al_at_c<0>(r))) {
      return r;
    } else {
      return xal_t18a_rw_pat_list(al_tail(ps), inor, al_at_c<2>(r), al_cons(al_at_c<1>(r), acc));
    }
  }
}

/// Binder-like symbols of a rewritten pattern (every non-head symbol outside quoted data).
// local
[[nodiscard]] AlVal xal_t18a_pat_syms(auto p, auto acc) {
  if (al_is_sym(p) && (!al_is_null(p))) {
    return al_cons(p, acc);
  } else if (!(al_is_pair(p) && al_truthy(xal_proper_list_p(p)))) {
    return acc;
  } else if (al_eq(al_head(p), al_sym("quote"))) {
    return acc;
  } else {
    return xal_t18a_pat_syms_list(al_tail(p), acc);
  }
}

/// xal-t18a-pat-syms over a list.
// local
[[nodiscard]] AlVal xal_t18a_pat_syms_list(auto ps, auto acc) {
  if (al_is_null(ps)) {
    return acc;
  } else {
    return xal_t18a_pat_syms_list(al_tail(ps), xal_t18a_pat_syms(al_head(ps), acc));
  }
}

/// First symbol of an expression (outside quoted data) that is in `names`, or nil.
// local
[[nodiscard]] AlVal xal_t18a_mentions(auto stk, auto names) {
  if (al_is_null(stk)) {
    return nullptr;
  } else if (al_is_pair(al_head(stk))) {
    if (al_eq(al_head(al_head(stk)), al_sym("quote"))) {
      return xal_t18a_mentions(al_tail(stk), names);
    } else {
      return xal_t18a_mentions(
        al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))),
        names
      );
    }
  } else if (al_is_sym(al_head(stk)) &&
    (!al_is_null(al_head(stk))) &&
    (!(al_eq(al_head(stk), al_sym("_")))) &&
    al_truthy(al_member(al_head(stk), names))) {
    return al_head(stk);
  } else {
    return xal_t18a_mentions(al_tail(stk), names);
  }
}

/// True for a rewritten record or type pattern head.
[[nodiscard]] bool xal_t18a_new_pat_p(auto p) {
  return (al_is_pair(p) &&
    (al_eq(al_head(p), al_sym("__xt18a_rec")) || al_eq(al_head(p), al_sym("__xt18a_ty"))));
}

/// Rewrite one match clause, returning `(vec t clause typed-p)`: the pattern is re-encoded, the guard and body
/// rewritten, and the arm's defaults moved into a synthetic `:when (__xt18a_dg (__xt18a_ds d ...) guard)`.
// local
[[nodiscard]] AlVal xal_t18a_dx_arm(auto cl, int64_t d) {
  const auto sr = xal_split_match_clause(cl);
  if (al_is_null(al_at_c<0>(sr))) {
    return std::vector<AlVal>{true, cl, nullptr};
  } else {
    const auto pr = xal_t18a_rw_pat(al_at_c<1>(sr), false, nullptr);
    if (al_is_null(al_at_c<0>(pr))) {
      return pr;
    } else {
      const auto ds = al_at_c<2>(pr);
      const auto hit = xal_t18a_mentions(al_list(ds), xal_t18a_pat_syms(al_at_c<1>(pr), nullptr));
      if (!al_is_null(hit)) {
        return xal_t18a_pbad(al_cat("Unmodelled record pattern default: a default names ", al_str(hit), ", a binder of its own arm (a default sees only the scope enclosing the match)"));
      } else {
        return xal_t18a_arm_out(al_at_c<1>(pr), ds, sr, d);
      }
    }
  }
}

/// Rewrite the guard, body and defaults of a clause and assemble it.
// local
[[nodiscard]] AlVal xal_t18a_arm_out(auto pat, auto ds, auto sr, int64_t d) {
  const auto gr = al_if(al_truthy(al_at_c<2>(sr)), [&]() { return xal_t18a_dx(al_at_c<3>(sr), d); }, [&]() { return al_cons(true, true); });
  const auto br = xal_t18a_dx_list(al_at_c<4>(sr), d, nullptr);
  const auto dr = xal_t18a_dx_list(ds, d, nullptr);
  if (al_is_null(al_head(gr))) {
    return std::vector<AlVal>{nullptr, al_tail(gr), nullptr};
  } else if (al_is_null(al_head(br))) {
    return std::vector<AlVal>{nullptr, al_tail(br), nullptr};
  } else if (al_is_null(al_head(dr))) {
    return std::vector<AlVal>{nullptr, al_tail(dr), nullptr};
  } else {
    const auto g = [&]() -> AlVal {
      if (!al_is_null(ds)) {
        return al_list(al_sym("__xt18a_dg"), al_cons(al_sym("__xt18a_ds"), al_tail(dr)), al_tail(gr));
      } else if (al_truthy(al_at_c<2>(sr))) {
        return al_tail(gr);
      } else {
        return nullptr;
      }
    }();
    return std::vector<AlVal>{
      true,
      al_if(al_is_null(g), [&]() { return al_cons(pat, al_tail(br)); }, [&]() { return al_cons(pat, al_cons(al_sym(":when"), al_cons(g, al_tail(br)))); }),
      xal_t18a_new_pat_p(pat),
    };
  }
}

/// Rewrite every arm; a typed match (a top-level record or type arm) gains the `__xt18a_end` arm that models its
/// runtime `Match failure` fallthrough.
// local
[[nodiscard]] AlVal xal_t18a_dx_arms(auto cls, int64_t d, bool typed, auto acc) {
  if (!al_is_pair(cls)) {
    return al_cons(true, al_reverse(al_if(typed, [&]() { return al_cons(al_list(al_sym("__xt18a_end"), nullptr), acc); }, [&]() { return acc; })));
  } else {
    const auto r = xal_t18a_dx_arm(al_head(cls), d);
    if (al_is_null(al_at_c<0>(r))) {
      return al_cons(nullptr, al_at_c<1>(r));
    } else {
      return xal_t18a_dx_arms(
        al_tail(cls),
        d,
        (typed || al_truthy(al_at_c<2>(r))),
        al_cons(al_at_c<1>(r), acc)
      );
    }
  }
}

/// `match`: scrutinee and arms rewritten; the top-level literal arms of a typed match become class tests followed
/// by the literal (the same runtime test), so a `nil` or string arm also works on a union scrutinee.
// local
[[nodiscard]] AlVal xal_t18a_dx_match(auto e, int64_t d) {
  if (!al_is_pair(al_tail(e))) {
    return al_cons(true, e);
  } else {
    return xal_let_ok(
      (s(xal_t18a_dx(al_head(al_tail(e)), d)))(cls(xal_t18a_dx_arms(al_tail(al_tail(e)), d, false, nullptr))),
      al_cons(true, al_cons(al_sym("match"), al_cons(s, [&]() -> AlVal {
        if (xal_t18a_typed_cls_p(cls)) {
          return xal_list_map(
            [=](auto cl) -> AlVal {
              return xal_t18a_lower_top(cl);
            },
            cls
          );
        } else {
          return cls;
        }
      }())))
    );
  }
}

/// Variant name -> data type name over every `data` declaration of the program (module bodies included).
// local
[[nodiscard]] AlVal xal_t18a_variants(auto forms, auto acc) {
  if (!al_is_pair(forms)) {
    return acc;
  } else if (!(al_is_pair(al_head(forms)) && al_is_pair(al_tail(al_head(forms))))) {
    return xal_t18a_variants(al_tail(forms), acc);
  } else if (al_equal(xal_t18a_nm(al_head(al_head(forms))), "module")) {
    return xal_t18a_variants(
      al_tail(forms),
      xal_t18a_variants(al_tail(al_tail(al_head(forms))), acc)
    );
  } else if (al_equal(xal_t18a_nm(al_head(al_head(forms))), "data")) {
    const auto dn = al_if(al_is_pair(al_head(al_tail(al_head(forms)))), [&]() { return al_head(al_head(al_tail(al_head(forms)))); }, [&]() { return al_head(al_tail(al_head(forms))); });
    return xal_t18a_variants(
      al_tail(forms),
      xal_t18a_put_variants(al_tail(al_tail(al_head(forms))), dn, acc)
    );
  } else {
    return xal_t18a_variants(al_tail(forms), acc);
  }
}

/// Record the variants of one data declaration.
// local
[[nodiscard]] AlVal xal_t18a_put_variants(auto vs, auto dn, auto acc) {
  if (!al_is_pair(vs)) {
    return acc;
  } else if (al_is_pair(al_head(vs))) {
    return xal_t18a_put_variants(al_tail(vs), dn, al_put(acc, al_head(al_head(vs)), dn));
  } else if (al_is_sym(al_head(vs))) {
    return xal_t18a_put_variants(al_tail(vs), dn, al_put(acc, al_head(vs), dn));
  } else {
    return xal_t18a_put_variants(al_tail(vs), dn, acc);
  }
}

/// Data type of a top-level variant arm pattern, or nil.
// local
[[nodiscard]] AlVal xal_t18a_arm_data(auto pat, auto vars) {
  if (al_is_sym(pat) && (!al_is_null(pat)) && al_has(vars, pat)) {
    return al_get(vars, pat);
  } else if (al_is_pair(pat) &&
    al_is_sym(al_head(pat)) &&
    (!al_is_null(al_head(pat))) &&
    al_has(vars, al_head(pat))) {
    return al_get(vars, al_head(pat));
  } else {
    return nullptr;
  }
}

/// Typed by its variant arms (contract section 4): a `nil` arm beside variant arms, or variants of two data types.
// local
[[nodiscard]] bool xal_t18a_adt_typed_p(auto cls, auto vars) {
  const auto ds = xal_t18a_filter(
    [=](auto x) -> AlVal {
      return (!al_is_null(x));
    },
    xal_t18a_map(
      [=](auto cl) -> AlVal {
        if (al_is_pair(cl)) {
          return xal_t18a_arm_data(al_head(cl), vars);
        } else {
          return nullptr;
        }
      },
      cls
    )
  );
  return ((!al_is_null(ds)) &&
    (xal_t18a_any_p(
        [=](auto cl) -> AlVal {
          return (al_is_pair(cl) && al_is_null(al_head(cl)));
        },
        cls
      ) ||
      xal_t18a_any_p(
        [=](auto d) -> AlVal {
          return (!(al_eq(d, al_head(ds))));
        },
        ds
      )));
}

/// Second pass over the rewritten program: matches typed by their variant arms gain the fallthrough arm, and in every
/// typed match a variant arm first tests its data type (so it reads from a value narrowed to that type).
// local
[[nodiscard]] AlVal xal_t18a_adt_pass(auto e, auto vars) {
  if (!(al_is_pair(e) && al_truthy(xal_proper_list_p(e)))) {
    return e;
  } else if (al_eq(al_head(e), al_sym("quote"))) {
    return e;
  } else if (al_eq(al_head(e), al_sym("match")) && al_is_pair(al_tail(e))) {
    const auto cls = xal_t18a_map(
      [=](auto cl) -> AlVal {
        if (al_is_pair(cl)) {
          return al_cons(al_head(cl), xal_t18a_adt_pass(al_tail(cl), vars));
        } else {
          return cl;
        }
      },
      al_tail(al_tail(e))
    );
    const auto typed = (xal_t18a_typed_cls_p(cls) || xal_t18a_adt_typed_p(cls, vars));
    const auto cls2 = [&]() -> AlVal {
      if (!al_truthy(typed)) {
        return cls;
      } else if (xal_t18a_typed_cls_p(cls)) {
        return cls;
      } else {
        return xal_append_fast(
          xal_t18a_map(
            [=](auto cl) -> AlVal {
              return xal_t18a_lower_top(cl);
            },
            cls
          ),
          al_list(al_list(al_sym("__xt18a_end"), nullptr))
        );
      }
    }();
    return al_cons(al_sym("match"), al_cons(xal_t18a_adt_pass(al_head(al_tail(e)), vars), [&]() -> AlVal {
      if (al_truthy(typed)) {
        return xal_t18a_map(
          [=](auto cl) -> AlVal {
            return xal_t18a_wrap_variant(cl, vars);
          },
          cls2
        );
      } else {
        return cls2;
      }
    }()));
  } else {
    return xal_t18a_map(
      [=](auto x) -> AlVal {
        return xal_t18a_adt_pass(x, vars);
      },
      e
    );
  }
}

/// A variant arm of a typed match tests its data type first: `(__xt18a_ty (quote D) pattern)`.
// local
[[nodiscard]] AlVal xal_t18a_wrap_variant(auto cl, auto vars) {
  const auto d = al_if(al_is_pair(cl), [&]() { return xal_t18a_arm_data(al_head(cl), vars); }, [&]() { return nullptr; });
  if (al_is_null(d)) {
    return cl;
  } else {
    return al_cons(al_list(al_sym("__xt18a_ty"), al_list(al_sym("quote"), d), al_head(cl)), al_tail(cl));
  }
}

/// Lower the literal pattern of one clause (the `__xt18a_end` marker and non-literals are kept).
// local
[[nodiscard]] AlVal xal_t18a_lower_top(auto cl) {
  if (al_is_pair(cl) && (!(al_eq(al_head(cl), al_sym("__xt18a_end"))))) {
    return al_cons(xal_t18a_lit_lower(al_head(cl)), al_tail(cl));
  } else {
    return cl;
  }
}

/// Type context of the pre-pass: `(vec aliases nominals)` over every declaration in the program (modules included):
/// plain aliases map a name to its body, nominals map a struct or data name to its type-parameter count.
// local
[[nodiscard]] AlVal xal_t18a_ty_ctx(auto forms, auto aliases, auto noms) {
  if (!al_is_pair(forms)) {
    return std::vector<AlVal>{aliases, noms};
  } else if (!(al_is_pair(al_head(forms)) && al_is_pair(al_tail(al_head(forms))))) {
    return xal_t18a_ty_ctx(al_tail(forms), aliases, noms);
  } else {
    const auto f = al_head(forms);
    const auto hd = xal_t18a_nm(al_head(f));
    const auto nm = al_if(al_is_pair(al_head(al_tail(f))), [&]() { return al_head(al_head(al_tail(f))); }, [&]() { return al_head(al_tail(f)); });
    const auto np = al_if(al_is_pair(al_head(al_tail(f))), [&]() { return xal_proper_list_len(al_tail(al_head(al_tail(f)))); }, [&]() { return int64_t{0}; });
    if (al_equal(hd, "module")) {
      const auto c = xal_t18a_ty_ctx(al_tail(al_tail(f)), aliases, noms);
      return xal_t18a_ty_ctx(al_tail(forms), al_at_c<0>(c), al_at_c<1>(c));
    } else if (al_equal(hd, "type") && al_is_sym(al_head(al_tail(f))) && al_is_pair(al_tail(al_tail(f)))) {
      return xal_t18a_ty_ctx(
        al_tail(forms),
        al_put(aliases, xal_t18a_nm(al_head(al_tail(f))), al_if(al_has(aliases, xal_t18a_nm(al_head(al_tail(f)))), [&]() { return al_sym("__xt18a_dup"); }, [&]() { return al_nth(int64_t{2}, f); })),
        noms
      );
    } else if (al_truthy(al_member(hd, sexp("struct", "defstruct", "data")))) {
      return xal_t18a_ty_ctx(al_tail(forms), aliases, al_put(noms, xal_t18a_nm(nm), np));
    } else {
      return xal_t18a_ty_ctx(al_tail(forms), aliases, noms);
    }
  }
}

/// Builtin type names a type pattern tests directly.
// local
[[nodiscard]] bool xal_t18a_builtin_ty_p(std::string s) {
  return (!(al_is_null(al_member(s, sexp(
    "i64",
    "fixnum",
    "int",
    "integer",
    "num",
    "number",
    "f64",
    "float",
    "str",
    "string",
    "sym",
    "symbol",
    "bool",
    "boolean",
    "any",
    "val",
    "list",
    "vec",
    "vector",
    "map",
    "i64-vec",
    "i32-vec",
    "u8-vec",
    "f32-vec",
    "f64-vec"
  )))));
}

/// Expand and check a type pattern's type: `(cons t type)` over builtins, 0-arity declared nominals, quoted symbols
/// and the `?` / `or` / container forms, or the fail-closed diagnostic.
// local
[[nodiscard]] AlVal xal_t18a_ty_exp(auto ty, auto ctx, auto tps, int64_t depth) {
  const auto s = xal_t18a_nm(al_if(al_is_pair(ty), [&]() { return al_head(ty); }, [&]() { return ty; }));
  if (depth > int64_t{16}) {
    return al_cons(nullptr, al_cat("Match error: type pattern cannot test ", al_format_sexp(ty)));
  } else if (al_is_null(ty)) {
    return al_cons(true, nullptr);
  } else if (al_is_sym(ty)) {
    if (xal_t18a_builtin_ty_p(s)) {
      return al_cons(true, ty);
    } else if (al_truthy(al_member(s, sexp("fn", "function", "slice", "pid", "future", "strbuf", "pvec")))) {
      return al_cons(nullptr, al_cat("Unmodelled type pattern ", al_format_sexp(ty)));
    } else if (al_truthy(al_member(ty, tps))) {
      return al_cons(nullptr, al_cat("Match error: type pattern cannot test ", al_format_sexp(ty)));
    } else if (al_has(al_at_c<1>(ctx), s)) {
      if (al_get(al_at_c<1>(ctx), s) == int64_t{0}) {
        return al_cons(true, ty);
      } else {
        return al_cons(nullptr, al_cat("Unmodelled type pattern ", al_format_sexp(ty)));
      }
    } else if (al_has(al_at_c<0>(ctx), s)) {
      return xal_t18a_alias_exp(ty, al_get(al_at_c<0>(ctx), s), ctx, tps, depth);
    } else {
      return al_cons(nullptr, al_cat("Match error: type pattern cannot test ", al_format_sexp(ty)));
    }
  } else if (!(al_is_pair(ty) && al_truthy(xal_proper_list_p(ty)))) {
    return al_cons(nullptr, al_cat("Match error: type pattern cannot test ", al_format_sexp(ty)));
  } else if (al_equal(s, "quote") &&
    (xal_proper_list_len(ty) == int64_t{2}) &&
    (al_eq(al_head(al_tail(ty)), true) || xal_t18a_name_sym_p(al_head(al_tail(ty))))) {
    return al_cons(true, ty);
  } else if (al_equal(s, "?") && (xal_proper_list_len(ty) == int64_t{2})) {
    return xal_let_ok(
      (x(xal_t18a_ty_exp(al_head(al_tail(ty)), ctx, tps, al_fx_add(depth, int64_t{1}))))(),
      al_cons(true, al_list(al_sym("?"), x))
    );
  } else if (al_equal(s, "or") && (xal_proper_list_len(ty) >= int64_t{3})) {
    return xal_let_ok(
      (xs(xal_t18a_ty_exp_list(al_tail(ty), ctx, tps, depth, nullptr)))(),
      al_cons(true, al_cons(al_sym("or"), xs))
    );
  } else if (al_truthy(al_member(s, sexp("list", "vec", "tuple", "map")))) {
    return al_cons(true, al_if(al_equal(s, "tuple"), [&]() { return al_sym("vec"); }, [&]() { return al_sym(s); }));
  } else {
    return al_cons(nullptr, al_cat("Unmodelled type pattern ", al_format_sexp(ty)));
  }
}

/// xal-t18a-ty-exp over the members of an `or` type.
// local
[[nodiscard]] AlVal xal_t18a_ty_exp_list(auto tys, auto ctx, auto tps, int64_t depth, auto acc) {
  if (al_is_null(tys)) {
    return al_cons(true, al_reverse(acc));
  } else {
    return xal_let_ok(
      (x(xal_t18a_ty_exp(al_head(tys), ctx, tps, al_fx_add(depth, int64_t{1}))))(),
      xal_t18a_ty_exp_list(al_tail(tys), ctx, tps, depth, al_cons(x, acc))
    );
  }
}

/// Expand an alias body: a record or refined alias fails closed (a pattern tests only the runtime class, and
/// alien-lean models record shapes only at typed boundaries), an ambiguous alias cannot be tested.
// local
[[nodiscard]] AlVal xal_t18a_alias_exp(auto ty, auto body, auto ctx, auto tps, int64_t depth) {
  const auto bh = al_if(al_is_pair(body), [&]() { return xal_t18a_nm(al_head(body)); }, [&]() { return ""; });
  if (al_eq(body, al_sym("__xt18a_dup"))) {
    return al_cons(nullptr, al_cat("Match error: type pattern cannot test ", al_format_sexp(ty)));
  } else if (al_equal(bh, "record") || al_equal(bh, "!record")) {
    return al_cons(nullptr, al_cat("Unmodelled type pattern ", al_format_sexp(ty)));
  } else if (al_is_pair(body) &&
    (xal_proper_list_len(body) >= int64_t{3}) &&
    al_is_sym(al_head(al_tail(body))) &&
    (!(al_truthy(al_member(bh, sexp(
      "or",
      "?",
      "list",
      "vec",
      "tuple",
      "map",
      "quote",
      "fn",
      "pid",
      "future",
      "pvec",
      "pair"
    )))))) {
    return al_cons(nullptr, al_cat("Unmodelled type pattern ", al_format_sexp(ty)));
  } else {
    const auto r = xal_t18a_ty_exp(body, ctx, tps, al_fx_add(depth, int64_t{1}));
    if (al_truthy(al_head(r))) {
      return r;
    } else if (al_truthy(xal_str_contains_p(al_tail(r), "Unmodelled"))) {
      return al_cons(nullptr, al_cat("Unmodelled type pattern ", al_format_sexp(ty)));
    } else {
      return r;
    }
  }
}

/// Type parameters a definition header declares (keywords such as `:where` and constraint lists excluded).
// local
[[nodiscard]] AlVal xal_t18a_def_tps(auto f) {
  if (al_is_pair(al_tail(f)) && al_is_pair(al_head(al_tail(f)))) {
    return xal_t18a_filter_syms(al_tail(al_head(al_tail(f))), nullptr);
  } else {
    return nullptr;
  }
}

/// Plain symbols of a header tail, stopping at the first keyword.
// local
[[nodiscard]] AlVal xal_t18a_filter_syms(auto xs, auto acc) {
  if (!al_is_pair(xs)) {
    return al_reverse(acc);
  } else if (al_truthy(xal_t15_kw_p(al_head(xs)))) {
    return al_reverse(acc);
  } else if (xal_t18a_name_sym_p(al_head(xs))) {
    return xal_t18a_filter_syms(al_tail(xs), al_cons(al_head(xs), acc));
  } else {
    return xal_t18a_filter_syms(al_tail(xs), acc);
  }
}

/// Prepend reversed list `rxs` onto `tail`, preserving improper dotted tails without tripping list guards.
// local
[[nodiscard]] AlVal xal_t18a_rev_onto(auto rxs, auto tail) {
  if (al_is_null(rxs)) {
    return tail;
  } else {
    return xal_t18a_rev_onto(al_tail(rxs), al_cons(al_head(rxs), tail));
  }
}

/// Rewrite every type pattern's type (inside its quote) through xal-t18a-ty-exp, tracking the enclosing type
/// parameters; returns `(cons t forms)` or the first diagnostic.
// local
[[nodiscard]] AlVal xal_t18a_ty_pass(auto e, auto ctx, auto tps, auto acc) {
  if (!al_is_pair(e)) {
    return al_cons(true, xal_t18a_rev_onto(acc, e));
  } else {
    return xal_let_ok(
      (x(xal_t18a_ty_node(al_head(e), ctx, tps)))(),
      xal_t18a_ty_pass(al_tail(e), ctx, tps, al_cons(x, acc))
    );
  }
}

/// One node of xal-t18a-ty-pass.
// local
[[nodiscard]] AlVal xal_t18a_ty_node(auto e, auto ctx, auto tps) {
  if (!al_is_pair(e)) {
    return al_cons(true, e);
  } else if (al_eq(al_head(e), al_sym("quote"))) {
    return al_cons(true, e);
  } else if (al_eq(al_head(e), al_sym("__xt18a_ty")) && (xal_proper_list_len(e) == int64_t{3})) {
    return xal_let_ok(
      (ty(xal_t18a_ty_exp(al_head(al_tail(al_head(al_tail(e)))), ctx, tps, int64_t{0})))(p(xal_t18a_ty_node(al_nth(int64_t{2}, e), ctx, tps))),
      al_cons(true, al_list(al_sym("__xt18a_ty"), al_list(al_sym("quote"), ty), p))
    );
  } else if (al_truthy(xal_t15c_def_head_p(al_head(e)))) {
    return xal_t18a_ty_pass(e, ctx, xal_append_fast(xal_t18a_def_tps(e), tps), nullptr);
  } else {
    return xal_t18a_ty_pass(e, ctx, tps, nullptr);
  }
}

/// True for a pattern encoding this shard emits.
[[nodiscard]] bool xal_t18a_pat_p(auto pat) {
  return (al_is_pair(pat) &&
    (al_eq(al_head(pat), al_sym("__xt18a_rec")) || al_eq(al_head(pat), al_sym("__xt18a_ty"))));
}

/// Lean key of a record field key symbol.
// local
[[nodiscard]] std::string xal_t18a_key(AlVal k) {
  return al_cat("(AVal.sym ", xal_lean_str(al_string_downcase(al_str(k))), ")");
}

/// `(aMapGet sv key)`, a field's value (nil when the key is absent).
// local
[[nodiscard]] std::string xal_t18a_get(std::string sv, auto k) {
  return al_cat("(aMapGet ", sv, " ", xal_t18a_key(k), ")");
}

/// `(aMapHasB sv key)`, a field's presence.
// local
[[nodiscard]] std::string xal_t18a_has(std::string sv, auto k) {
  return al_cat("(aMapHasB ", sv, " ", xal_t18a_key(k), ")");
}

/// The field specs `(k mode idx sub)` of a record pattern encoding.
// local
[[nodiscard]] AlVal xal_t18a_fields(auto pat) {
  return xal_list_map(
    [=](auto f) -> AlVal {
      const auto sp = al_head(al_tail(al_head(al_tail(f))));
      return al_list(
        al_nth(int64_t{0}, sp),
        al_nth(int64_t{1}, sp),
        al_nth(int64_t{2}, sp),
        al_nth(int64_t{2}, f)
      );
    },
    al_tail(al_tail(pat))
  );
}

/// Lean `Option Bool` test of a type pattern's runtime class (contract section 3); `i64` is aIsFix61, never `int`.
[[nodiscard]] AlVal xal_t18a_ty_test(auto ty, std::string sv, auto vmap, auto smap) {
  const auto s = xal_t18a_nm(ty);
  if (al_is_null(ty)) {
    return al_cat("(some (decide (", sv, " = AVal.nil)))");
  } else if (al_equal(s, "i64") || al_equal(s, "fixnum")) {
    return al_cat("(some (aTruth (aIsFix61 ", sv, ")))");
  } else if (al_equal(s, "int") || al_equal(s, "integer")) {
    return al_cat("(some (aIsInt ", sv, "))");
  } else if (al_equal(s, "num") || al_equal(s, "number")) {
    return al_cat("(some (aIsNum ", sv, "))");
  } else if (al_equal(s, "f64") || al_equal(s, "float")) {
    return al_cat("(some (aIsFloat ", sv, "))");
  } else if (al_equal(s, "str") || al_equal(s, "string")) {
    return al_cat("(some (aIsStr ", sv, "))");
  } else if (al_equal(s, "sym") || al_equal(s, "symbol")) {
    return al_cat("(some (aIsSym ", sv, "))");
  } else if (al_equal(s, "bool") || al_equal(s, "boolean")) {
    return al_cat("(some (decide (", sv, " = aTrue) || decide (", sv, " = AVal.nil)))");
  } else if (al_equal(s, "any") || al_equal(s, "val")) {
    return "(some true)";
  } else if (al_equal(s, "list")) {
    return al_cat("(some (aIsList ", sv, "))");
  } else if (al_equal(s, "vec") || al_equal(s, "vector")) {
    return al_cat("(some (aTruth (aVecP ", sv, ")))");
  } else if (al_equal(s, "map")) {
    return al_cat("(some (aTruth (aMapP ", sv, ")))");
  } else if (al_truthy(al_member(s, sexp("i64-vec", "i32-vec", "u8-vec", "f32-vec", "f64-vec")))) {
    return al_cat("(some (aTruth (", al_tail(al_assoc(s, sexp(
      al_cons("i64-vec", "aI64VecP"),
      al_cons("i32-vec", "aI32VecP"),
      al_cons("u8-vec", "aU8VecP"),
      al_cons("f32-vec", "aF32VecP"),
      al_cons("f64-vec", "aF64VecP")
    ))), " ", sv, ")))");
  } else if (al_is_pair(ty)) {
    return xal_t18a_ty_test_form(ty, sv, vmap, smap);
  } else if ((!al_is_null(smap)) && al_has(smap, ty)) {
    return al_cat("(some (", xal_struct_guard_pred(ty, al_get(smap, ty)), " ", sv, "))");
  } else if (!(al_is_null(xal_t18a_variant_tags(ty, vmap)))) {
    return al_cat("(some (", xal_join(
      xal_list_map(
        [=](auto tg) -> AlVal {
          return al_cat("aIsDataTag ", xal_lean_str(tg), " ", sv);
        },
        xal_t18a_variant_tags(ty, vmap)
      ),
      " || "
    ), "))");
  } else {
    return "none";
  }
}

/// Compound type tests: a quoted symbol, `(? T)` and `(or T ...)`.
// local
[[nodiscard]] AlVal xal_t18a_ty_test_form(auto ty, std::string sv, auto vmap, auto smap) {
  const auto s = xal_t18a_nm(al_head(ty));
  if (al_equal(s, "quote")) {
    return al_cat("(some (decide (", sv, " = ", xal_emit_datum(al_head(al_tail(ty))), ")))");
  } else if (al_equal(s, "?")) {
    return al_cat("(aPatOr (some (decide (", sv, " = AVal.nil))) ", xal_t18a_ty_test(al_head(al_tail(ty)), sv, vmap, smap), ")");
  } else if (al_equal(s, "or")) {
    const auto ts = xal_list_map(
      [=](auto x) -> AlVal {
        return xal_t18a_ty_test(x, sv, vmap, smap);
      },
      al_tail(ty)
    );
    return xal_fold_left("aPatOr", al_tail(ts), al_head(ts));
  } else {
    return "none";
  }
}

/// Data tags of every variant of data type `d` (by its declared name), or nil when `d` is not a data type.
// local
[[nodiscard]] AlVal xal_t18a_variant_tags(auto d, auto vmap) {
  if (al_is_null(vmap)) {
    return nullptr;
  } else {
    return xal_t18a_vtags_loop(al_map_keys(vmap), vmap, xal_t18a_nm(d), nullptr);
  }
}

/// Loop of xal-t18a-variant-tags.
// local
[[nodiscard]] AlVal xal_t18a_vtags_loop(auto ks, auto vmap, std::string dn, auto acc) {
  if (al_is_null(ks)) {
    return al_reverse(acc);
  } else {
    const auto vi = al_get(vmap, al_head(ks));
    return xal_t18a_vtags_loop(
      al_tail(ks),
      vmap,
      dn,
      al_if(al_equal(xal_t18a_nm(al_at_c<0>(vi)), dn), [&]() { return al_cons(xal_data_tag(al_at_c<0>(vi), al_at_c<1>(vi)), acc); }, [&]() { return acc; })
    );
  }
}

/// Conditions of a record or type pattern, appended to the reversed accumulator like xal-aval-pat-conds.
[[nodiscard]] AlVal xal_t18a_pat_conds(auto pat, std::string sv, auto vmap, auto smap, auto acc) {
  if (al_eq(al_head(pat), al_sym("__xt18a_ty"))) {
    return xal_aval_pat_conds(
      al_nth(int64_t{2}, pat),
      sv,
      vmap,
      smap,
      al_cons(xal_t18a_ty_test(al_head(al_tail(al_head(al_tail(pat)))), sv, vmap, smap), acc)
    );
  } else {
    const auto fs = xal_t18a_fields(pat);
    const auto acc1 = xal_t18a_field_conds(
      fs,
      sv,
      vmap,
      smap,
      al_cons(al_cat("(some (aTruth (aMapP ", sv, ")))"), acc)
    );
    if (al_eq(al_head(al_head(al_tail(al_head(al_tail(pat))))), al_sym("closed"))) {
      return al_cons(al_cat("(some (decide (aMapLenN ", sv, " = ", xal_t18a_count(fs, sv), ")))"), acc1);
    } else {
      return acc1;
    }
  }
}

/// Field conditions in written order: presence for a required key, the sub-pattern over the value (nil when an
/// optional key is absent), nothing for a defaulted field.
// local
[[nodiscard]] AlVal xal_t18a_field_conds(auto fs, std::string sv, auto vmap, auto smap, auto acc) {
  if (al_is_null(fs)) {
    return acc;
  } else {
    const auto f = al_head(fs);
    const auto k = al_nth(int64_t{0}, f);
    const auto mode = al_nth(int64_t{1}, f);
    return xal_t18a_field_conds(
      al_tail(fs),
      sv,
      vmap,
      smap,
      [&]() -> AlVal {
        if (al_eq(mode, al_sym("dflt"))) {
          return acc;
        } else if (al_eq(mode, al_sym("req"))) {
          return xal_aval_pat_conds(
            al_nth(int64_t{3}, f),
            xal_t18a_get(sv, k),
            vmap,
            smap,
            al_cons(al_cat("(some ", xal_t18a_has(sv, k), ")"), acc)
          );
        } else {
          return xal_aval_pat_conds(al_nth(int64_t{3}, f), xal_t18a_get(sv, k), vmap, smap, acc);
        }
      }()
    );
  }
}

/// Number of listed keys present, as a Lean Nat expression (a closed pattern requires it to equal the map's length).
// local
[[nodiscard]] std::string xal_t18a_count(auto fs, std::string sv) {
  if (al_is_null(fs)) {
    return "0";
  } else {
    return xal_join(
      xal_list_map(
        [=](auto f) -> AlVal {
          return al_cat("(if ", xal_t18a_has(sv, al_head(f)), " then 1 else 0)");
        },
        fs
      ),
      " + "
    );
  }
}

/// Bindings of a record or type pattern: field values (a defaulted binder reads the value when present, else the
/// arm's evaluated default `__xal_t18d<i>`).
[[nodiscard]] AlVal xal_t18a_pat_binds(auto pat, std::string sv, auto vmap, auto smap, auto bnds, auto bvs) {
  if (al_eq(al_head(pat), al_sym("__xt18a_ty"))) {
    return xal_aval_pat_binds(al_nth(int64_t{2}, pat), sv, vmap, smap, bnds, bvs);
  } else {
    return xal_t18a_field_binds(xal_t18a_fields(pat), sv, vmap, smap, bnds, bvs);
  }
}

/// Loop of xal-t18a-pat-binds over the fields.
// local
[[nodiscard]] AlVal xal_t18a_field_binds(auto fs, std::string sv, auto vmap, auto smap, auto bnds, auto bvs) {
  if (al_is_null(fs)) {
    return al_cons(bnds, bvs);
  } else {
    const auto f = al_head(fs);
    const auto k = al_nth(int64_t{0}, f);
    const auto sub = al_nth(int64_t{3}, f);
    if (al_eq(al_nth(int64_t{1}, f), al_sym("dflt"))) {
      return xal_t18a_field_binds(
        al_tail(fs),
        sv,
        vmap,
        smap,
        al_if(al_eq(sub, al_sym("_")), [&]() { return bnds; }, [&]() { return al_cons(al_cons(xal_lean_var(sub), al_cat("(if ", xal_t18a_has(sv, k), " then ", xal_t18a_get(sv, k), " else __xal_t18d", al_str(al_nth(int64_t{2}, f)), ")")), bnds); }),
        al_if(al_eq(sub, al_sym("_")), [&]() { return bvs; }, [&]() { return al_cons(sub, bvs); })
      );
    } else {
      const auto r = xal_aval_pat_binds(sub, xal_t18a_get(sv, k), vmap, smap, bnds, bvs);
      return xal_t18a_field_binds(al_tail(fs), sv, vmap, smap, al_head(r), al_tail(r));
    }
  }
}

/// Presence expressions `(idx . has-expr)` of every defaulted field of a pattern, in written depth-first order.
// local
[[nodiscard]] AlVal xal_t18a_dflt_presence(auto pat, std::string sv, auto vmap, auto smap, auto acc) {
  if (!(al_is_pair(pat) && al_truthy(xal_proper_list_p(pat)) && al_is_sym(al_head(pat)))) {
    return acc;
  } else if (al_eq(al_head(pat), al_sym("__xt18a_ty"))) {
    return xal_t18a_dflt_presence(al_nth(int64_t{2}, pat), sv, vmap, smap, acc);
  } else if (al_eq(al_head(pat), al_sym("__xt18a_rec"))) {
    return xal_t18a_dflt_fields(xal_t18a_fields(pat), sv, vmap, smap, acc);
  } else if (al_eq(al_head(pat), al_sym("quote"))) {
    return acc;
  } else if (al_eq(al_head(pat), al_sym("cons")) && (xal_proper_list_len(pat) == int64_t{3})) {
    return xal_t18a_dflt_presence(
      al_nth(int64_t{2}, pat),
      al_cat("(aCdr ", sv, ")"),
      vmap,
      smap,
      xal_t18a_dflt_presence(
        al_nth(int64_t{1}, pat),
        al_cat("(aCar ", sv, ")"),
        vmap,
        smap,
        acc
      )
    );
  } else if (al_eq(al_head(pat), al_sym("list"))) {
    return xal_t18a_dflt_presence(xal_desugar_list_pat(al_tail(pat)), sv, vmap, smap, acc);
  } else if (al_eq(al_head(pat), al_sym("vec"))) {
    return xal_t18a_dflt_vec(al_tail(pat), sv, int64_t{0}, vmap, smap, acc);
  } else if (((!al_is_null(vmap)) && al_has(vmap, al_head(pat))) ||
    ((!al_is_null(smap)) && al_has(smap, al_head(pat)))) {
    return xal_t18a_dflt_vec(al_tail(pat), sv, int64_t{1}, vmap, smap, acc);
  } else {
    return acc;
  }
}

/// xal-t18a-dflt-presence over vector, struct and variant slots.
// local
[[nodiscard]] AlVal xal_t18a_dflt_vec(auto ps, std::string sv, int64_t i, auto vmap, auto smap, auto acc) {
  if (al_is_null(ps)) {
    return acc;
  } else {
    return xal_t18a_dflt_vec(
      al_tail(ps),
      sv,
      al_fx_add(i, int64_t{1}),
      vmap,
      smap,
      xal_t18a_dflt_presence(
        al_head(ps),
        al_cat("(aVecRef ", sv, " (AVal.int ", al_str(i), "))"),
        vmap,
        smap,
        acc
      )
    );
  }
}

/// xal-t18a-dflt-presence over record fields (a nested record's defaults follow its parent field's).
// local
[[nodiscard]] AlVal xal_t18a_dflt_fields(auto fs, std::string sv, auto vmap, auto smap, auto acc) {
  if (al_is_null(fs)) {
    return acc;
  } else {
    const auto f = al_head(fs);
    return xal_t18a_dflt_fields(
      al_tail(fs),
      sv,
      vmap,
      smap,
      [&]() -> AlVal {
        if (al_eq(al_nth(int64_t{1}, f), al_sym("dflt"))) {
          return xal_append_fast(
            acc,
            al_list(al_cons(al_nth(int64_t{2}, f), xal_t18a_has(sv, al_nth(int64_t{0}, f))))
          );
        } else {
          return xal_t18a_dflt_presence(
            al_nth(int64_t{3}, f),
            xal_t18a_get(sv, al_nth(int64_t{0}, f)),
            vmap,
            smap,
            acc
          );
        }
      }()
    );
  }
}

/// Synthetic guard carrying an arm's defaults: `(__xt18a_dg (__xt18a_ds d ...) guard)`.
[[nodiscard]] bool xal_t18a_dg_p(auto g) {
  return (al_is_pair(g) &&
    al_eq(al_head(g), al_sym("__xt18a_dg")) &&
    al_is_pair(al_tail(g)) &&
    al_is_pair(al_head(al_tail(g))) &&
    al_eq(al_head(al_head(al_tail(g))), al_sym("__xt18a_ds")));
}

/// Clauses this shard emits itself: the typed-match fallthrough marker and arms carrying defaults.
[[nodiscard]] bool xal_t18a_clause_p(auto sr) {
  return (al_eq(al_at_c<1>(sr), al_sym("__xt18a_end")) ||
    (al_truthy(al_at_c<2>(sr)) && xal_t18a_dg_p(al_at_c<3>(sr))));
}

/// A typed match carries the `__xt18a_end` arm.
[[nodiscard]] bool xal_t18a_typed_cls_p(auto cls) {
  if (!al_is_pair(cls)) {
    return false;
  } else if (al_is_pair(al_head(cls)) && al_eq(al_head(al_head(cls)), al_sym("__xt18a_end"))) {
    return true;
  } else {
    return xal_t18a_typed_cls_p(al_tail(cls));
  }
}

/// Prepare a T18a default-carrying match arm as `(cons cond-str-or-nil arm-body)` without recursing on REST.
[[nodiscard]] AlVal xal_t18a_prep_clause(auto sr, auto nf, auto int_vars, auto tenv, auto bvars) {
  const auto pat = al_at_c<1>(sr);
  const auto guard = al_at_c<3>(sr);
  const auto ds = al_tail(al_head(al_tail(guard)));
  const auto g = al_nth(int64_t{2}, guard);
  const auto body = al_if(al_is_null(al_at_c<4>(sr)), [&]() { return al_list(nullptr); }, [&]() { return al_at_c<4>(sr); });
  const auto vmap = xal_tenv_vmap(tenv);
  const auto smap = xal_tenv_smap(tenv);
  const auto conds = al_reverse(xal_aval_pat_conds(pat, "__xal_m", vmap, smap, nullptr));
  const auto bres = xal_aval_pat_binds(pat, "__xal_m", vmap, smap, nullptr, nullptr);
  const auto new_bvs = xal_append_fast(al_tail(bres), bvars);
  const auto iv2 = xal_remove_syms(al_tail(bres), int_vars);
  const auto raw = xal_emit_progn(body, nf, iv2, tenv, new_bvs);
  const auto inner = al_if(al_eq(g, true), [&]() { return raw; }, [&]() { return al_cat("(if aTruth ", xal_emit_expr(g, nf, iv2, tenv, new_bvs), " then ", raw, " else __xal_fall ())"); });
  const auto arm = xal_t18a_wrap_dflts(
    xal_t18a_dflt_presence(pat, "__xal_m", vmap, smap, nullptr),
    ds,
    xal_aval_wrap_binds_rev(al_head(bres), inner),
    nf,
    int_vars,
    tenv,
    bvars
  );
  return al_cons(al_if(al_is_null(conds), [&]() { return nullptr; }, [&]() { return xal_aval_join_pat_conds(conds); }), arm);
}

/// Emit a shard clause: the fallthrough marker yields `AVal.err "Match failure"`; an arm with defaults tests its
/// pattern, then evaluates each absent default in written order in the scope enclosing the match (an `AVal.err`
/// default is the arm's result, never a fallthrough), then binds, then runs the real guard and the body.
[[nodiscard]] AlVal xal_t18a_emit_clause(auto sr, auto rest, auto nf, auto int_vars, auto tenv, auto bvars, auto is_adt) {
  if (al_eq(al_at_c<1>(sr), al_sym("__xt18a_end"))) {
    return "(AVal.err \"Match failure\")";
  } else {
    const auto pr = xal_t18a_prep_clause(sr, nf, int_vars, tenv, bvars);
    const auto cstr = al_head(pr);
    const auto arm = al_tail(pr);
    const auto next_str = xal_emit_match_clauses(rest, nf, int_vars, tenv, bvars, is_adt);
    return al_cat("(let __xal_fall := fun (_ : Unit) => ", next_str, "; ", al_if(al_is_null(cstr), [&]() { return arm; }, [&]() { return xal_match_pat_test_as(cstr, arm, next_str, "__xal_fall ()"); }), ")");
  }
}

/// Wrap an arm in its defaults, first default outermost: `__xal_t18d<i>` is nil when the key is present (the default
/// is never evaluated) and the default's value otherwise; an `AVal.err` default is returned as the arm's result.
// local
[[nodiscard]] std::string xal_t18a_wrap_dflts(auto pres, auto ds, std::string inner, auto nf, auto int_vars, auto tenv, auto bvars) {
  if (al_is_null(pres)) {
    return inner;
  } else {
    const auto p = al_head(pres);
    const auto v = al_cat("__xal_t18d", al_str(al_head(p)));
    return al_cat("(let ", v, " := (if ", al_tail(p), " then AVal.nil else ", xal_emit_expr(al_nth(al_head(p), ds), nf, int_vars, tenv, bvars), "); ", "if aIsErr ", v, " then ", v, " else ", xal_t18a_wrap_dflts(al_tail(pres), ds, inner, nf, int_vars, tenv, bvars), ")");
  }
}

/// Expression heads of the synthetic default carrier (the purity audit walks their arguments as expressions).
[[nodiscard]] bool xal_t18a_expr_head_p(auto hd) {
  return (al_eq(hd, al_sym("__xt18a_dg")) || al_eq(hd, al_sym("__xt18a_ds")));
}

/// Keep the elements satisfying `pred`.
// local
[[nodiscard]] AlVal xal_t18a_filter(auto pred, auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_truthy(pred(al_head(xs)))) {
    return al_cons(al_head(xs), xal_t18a_filter(pred, al_tail(xs)));
  } else {
    return xal_t18a_filter(pred, al_tail(xs));
  }
}

/// True when some element satisfies `pred`.
// local
[[nodiscard]] bool xal_t18a_any_p(auto pred, auto xs) {
  if (!al_is_pair(xs)) {
    return false;
  } else if (al_truthy(pred(al_head(xs)))) {
    return true;
  } else {
    return xal_t18a_any_p(pred, al_tail(xs));
  }
}

/// Untyped map (the pre-pass walks arbitrary source data).
// local
[[nodiscard]] AlVal xal_t18a_map(auto f, auto xs) {
  if (!al_is_pair(xs)) {
    return nullptr;
  } else {
    return al_cons(f(al_head(xs)), xal_t18a_map(f, al_tail(xs)));
  }
}

