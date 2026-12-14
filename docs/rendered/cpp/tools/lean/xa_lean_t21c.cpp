// [Alien pure view (cpp) | 66 fns, 0 structs | 0 effectful]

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
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}

[[nodiscard]] std::pair<bool, AlVal> xal_t21c_parse_rec(AlVal e, AlVal tparams, int64_t depth, int64_t nodes, AlVal root);
[[nodiscard]] bool xal_t21c_list_has_lin_p(AlVal xs);
[[nodiscard]] bool xal_t21c_coeffs_nonneg_p(AlVal ts);
[[nodiscard]] bool xal_t21c_nested_len_list(AlVal xs, AlVal tparams);
[[nodiscard]] std::vector<AlVal> xal_t21c_add_term_vars(AlVal ts, std::vector<AlVal> acc);
[[nodiscard]] AlVal xal_t21c_find_self_anchor_loop(AlVal pents, AlVal v);

/// Surface parse node cap per linear length expression (Wave-T21 Section 4.2).
[[nodiscard]] int64_t xal_t21c_max_nodes() {
  return int64_t{32};
}

/// Surface parse nesting depth cap per linear length expression.
[[nodiscard]] int64_t xal_t21c_max_depth() {
  return int64_t{8};
}

/// Distinct length variable cap per linear length expression.
[[nodiscard]] int64_t xal_t21c_max_vars() {
  return int64_t{8};
}

/// Surface literal and final canonical coefficient bound ([-1048576, 1048576]).
[[nodiscard]] int64_t xal_t21c_max_lit() {
  return int64_t{1048576};
}

/// Intermediate exact arithmetic work bound ([-2^30, 2^30]).
[[nodiscard]] int64_t xal_t21c_max_work() {
  return int64_t{1073741824};
}

/// True when a type-position length expression is a compound list rather than an atom.
[[nodiscard]] bool xal_t21c_lin_shape_p(AlVal x) {
  return (al_is_pair(x) &&
    al_truthy(xal_proper_list_p(x)) &&
    al_is_sym(al_head(x)) &&
    (!al_is_null(al_head(x))) &&
    (!(al_eq(al_head(x), true))));
}

/// Build a C10 fail-closed diagnostic for an unmodelled linear-length obligation.
[[nodiscard]] std::pair<bool, AlVal> xal_t21c_c10(std::string ctx, std::string reason) {
  return std::pair<bool, AlVal>{nullptr, al_cat("Unmodelled length obligation in ", ctx, ": ", reason)};
}

/// Test whether an exact integer lies within [-lim, lim].
// local
[[nodiscard]] bool xal_t21c_in_bound_p(AlVal v, int64_t lim) {
  return ((v >= (int64_t{0} - lim)) && (v <= lim));
}

/// Compare two symbols by lowercased string name.
// local
[[nodiscard]] bool xal_t21c_sym_lt_p(AlSym a, AlSym b) {
  const auto sa = al_string_downcase(al_str(a));
  const auto sb = al_string_downcase(al_str(b));
  return al_truthy(xal_t12_str_lt_loop(sa, sb, int64_t{0}, al_len(sa), al_len(sb)));
}

/// Merge two sorted (sym . coeff) lists with exact addition, checking intermediate bounds.
// local
[[nodiscard]] std::pair<bool, AlVal> xal_t21c_merge_terms(AlVal as, AlVal bs, std::vector<AlVal> acc) {
  if (al_is_null(as) && al_is_null(bs)) {
    return std::pair<bool, AlVal>{true, al_reverse(acc)};
  } else if (al_is_null(as)) {
    return std::pair<bool, AlVal>{true, xal_rev_append(acc, bs)};
  } else if (al_is_null(bs)) {
    return std::pair<bool, AlVal>{true, xal_rev_append(acc, as)};
  } else {
    const auto a = al_head(as);
    const auto b = al_head(bs);
    const auto va = al_head(a);
    const auto vb = al_head(b);
    if (al_eq(va, vb)) {
      const auto c = (al_tail(a) + al_tail(b));
      if (!(xal_t21c_in_bound_p(c, xal_t21c_max_work()))) {
        return std::pair<bool, AlVal>{nullptr, "budget"};
      } else {
        return xal_t21c_merge_terms(
          al_tail(as),
          al_tail(bs),
          al_if((c == int64_t{0}), [&]() { return acc; }, [&]() { return al_cons(al_cons(va, c), acc); })
        );
      }
    } else if (xal_t21c_sym_lt_p(va, vb)) {
      return xal_t21c_merge_terms(al_tail(as), bs, al_cons(a, acc));
    } else {
      return xal_t21c_merge_terms(as, al_tail(bs), al_cons(b, acc));
    }
  }
}

/// Scale every coefficient in a term list by non-negative integer k.
// local
[[nodiscard]] std::pair<bool, AlVal> xal_t21c_scale_terms(AlVal ts, AlVal k, std::vector<AlVal> acc) {
  if (al_is_null(ts)) {
    return std::pair<bool, AlVal>{true, al_reverse(acc)};
  } else if (k == int64_t{0}) {
    return std::pair<bool, AlVal>{true, nullptr};
  } else {
    const auto c = (al_tail(al_head(ts)) * k);
    if (!(xal_t21c_in_bound_p(c, xal_t21c_max_work()))) {
      return std::pair<bool, AlVal>{nullptr, "budget"};
    } else {
      return xal_t21c_scale_terms(al_tail(ts), k, al_cons(al_cons(al_head(al_head(ts)), c), acc));
    }
  }
}

/// Negate every coefficient in a term list, checking intermediate bounds.
// local
[[nodiscard]] std::pair<bool, AlVal> xal_t21c_neg_terms(AlVal ts, std::vector<AlVal> acc) {
  if (al_is_null(ts)) {
    return std::pair<bool, AlVal>{true, al_reverse(acc)};
  } else {
    const auto c = (int64_t{0} - al_tail(al_head(ts)));
    if (!(xal_t21c_in_bound_p(c, xal_t21c_max_work()))) {
      return std::pair<bool, AlVal>{nullptr, "budget"};
    } else {
      return xal_t21c_neg_terms(al_tail(ts), al_cons(al_cons(al_head(al_head(ts)), c), acc));
    }
  }
}

/// Add two canonical linear forms (c0 . terms) within intermediate work and variable caps.
// local
[[nodiscard]] std::pair<bool, AlVal> xal_t21c_lin_add(AlVal l1, AlVal l2) {
  const auto c0 = (al_head(l1) + al_head(l2));
  if (!(xal_t21c_in_bound_p(c0, xal_t21c_max_work()))) {
    return std::pair<bool, AlVal>{nullptr, "budget"};
  } else {
    return xal_let_ok(
      (ts(xal_t21c_merge_terms(al_tail(l1), al_tail(l2), {})))(),
      al_if((xal_proper_list_len(ts) > xal_t21c_max_vars()), [&]() { return al_cons(nullptr, "budget"); }, [&]() { return al_cons(true, al_cons(c0, ts)); })
    );
  }
}

/// Subtract canonical linear form l2 from l1.
// local
[[nodiscard]] std::pair<bool, AlVal> xal_t21c_lin_sub(AlVal l1, AlVal l2) {
  const auto c0 = (int64_t{0} - al_head(l2));
  if (!(xal_t21c_in_bound_p(c0, xal_t21c_max_work()))) {
    return std::pair<bool, AlVal>{nullptr, "budget"};
  } else {
    return xal_let_ok(
      (nts(xal_t21c_neg_terms(al_tail(l2), {})))(),
      xal_t21c_lin_add(l1, al_cons(c0, nts))
    );
  }
}

/// Scale canonical linear form l by non-negative integer k.
// local
[[nodiscard]] std::pair<bool, AlVal> xal_t21c_lin_scale(AlVal l, AlVal k) {
  const auto c0 = (al_head(l) * k);
  if (!(xal_t21c_in_bound_p(c0, xal_t21c_max_work()))) {
    return std::pair<bool, AlVal>{nullptr, "budget"};
  } else {
    return xal_let_ok(
      (ts(xal_t21c_scale_terms(al_tail(l), k, {})))(),
      al_cons(true, al_cons(c0, ts))
    );
  }
}

/// Check that every final canonical coefficient lies within [-1048576, 1048576].
// local
[[nodiscard]] bool xal_t21c_canon_bounds_ok_p(AlVal ts) {
  if (al_is_null(ts)) {
    return true;
  } else if (!(xal_t21c_in_bound_p(al_tail(al_head(ts)), xal_t21c_max_lit()))) {
    return false;
  } else {
    return xal_t21c_canon_bounds_ok_p(al_tail(ts));
  }
}

/// Parse + operands and accumulate their canonical sum and AST node count.
// local
[[nodiscard]] std::pair<bool, AlVal> xal_t21c_parse_sum(AlVal args, AlVal tparams, int64_t depth, int64_t nodes, AlVal acc, AlVal root) {
  if (al_is_null(args)) {
    return std::pair<bool, AlVal>{true, al_cons(acc, nodes)};
  } else {
    return xal_let_ok(
      (r(xal_t21c_parse_rec(al_head(args), tparams, depth, nodes, root)))(),
      [&]() -> AlVal {
        const auto sr = xal_t21c_lin_add(acc, al_head(r));
        if (al_is_null(al_head(sr))) {
          return al_cons(nullptr, al_cat("Type error: length ", al_format_sexp(root), " exceeds the length budget"));
        } else {
          return xal_t21c_parse_sum(al_tail(args), tparams, depth, al_tail(r), al_tail(sr), root);
        }
      }()
    );
  }
}

/// Parse (* a b): at least one operand must be a non-negative integer literal within budget.
// local
[[nodiscard]] std::pair<bool, AlVal> xal_t21c_parse_mul(AlVal a, AlVal b, AlVal tparams, int64_t depth, int64_t nodes, AlVal root) {
  const auto a_lit = (al_is_int(a) && (!al_is_f64(a)));
  const auto b_lit = (al_is_int(b) && (!al_is_f64(b)));
  if ((!al_truthy(a_lit)) && (!al_truthy(b_lit))) {
    return std::pair<bool, AlVal>{nullptr, al_cat("Type error: nonlinear length ", al_format_sexp(root), ": a length may multiply a variable only by a non-negative integer literal")};
  } else if ((al_truthy(a_lit) && (a < int64_t{0})) || (al_truthy(b_lit) && (b < int64_t{0}))) {
    return std::pair<bool, AlVal>{nullptr, al_cat("Type error: nonlinear length ", al_format_sexp(root), ": a length may multiply a variable only by a non-negative integer literal")};
  } else if ((al_truthy(a_lit) && (a > xal_t21c_max_lit())) ||
    (al_truthy(b_lit) && (b > xal_t21c_max_lit()))) {
    return std::pair<bool, AlVal>{nullptr, al_cat("Type error: length ", al_format_sexp(root), " exceeds the length budget")};
  } else if (al_truthy(a_lit)) {
    return xal_let_ok(
      (r(xal_t21c_parse_rec(b, tparams, depth, al_fx_add(nodes, int64_t{1}), root)))(),
      [&]() -> AlVal {
        const auto sr = xal_t21c_lin_scale(al_head(r), a);
        if (al_is_null(al_head(sr))) {
          return al_cons(nullptr, al_cat("Type error: length ", al_format_sexp(root), " exceeds the length budget"));
        } else {
          return al_cons(true, al_cons(al_tail(sr), al_tail(r)));
        }
      }()
    );
  } else {
    return xal_let_ok(
      (r(xal_t21c_parse_rec(a, tparams, depth, al_fx_add(nodes, int64_t{1}), root)))(),
      [&]() -> AlVal {
        const auto sr = xal_t21c_lin_scale(al_head(r), b);
        if (al_is_null(al_head(sr))) {
          return al_cons(nullptr, al_cat("Type error: length ", al_format_sexp(root), " exceeds the length budget"));
        } else {
          return al_cons(true, al_cons(al_tail(sr), al_tail(r)));
        }
      }()
    );
  }
}

/// Recursively parse and fold one length expression under node and depth caps.
// local
[[nodiscard]] std::pair<bool, AlVal> xal_t21c_parse_rec(AlVal e, AlVal tparams, int64_t depth, int64_t nodes, AlVal root) {
  const auto n1 = al_fx_add(nodes, int64_t{1});
  if ((depth > xal_t21c_max_depth()) || (n1 > xal_t21c_max_nodes())) {
    return std::pair<bool, AlVal>{nullptr, al_cat("Type error: length ", al_format_sexp(root), " exceeds the length budget")};
  } else if (al_is_f64(e)) {
    return std::pair<bool, AlVal>{nullptr, al_cat("Type error: length ", al_format_sexp(root), " exceeds the length budget")};
  } else if (al_is_int(e)) {
    if (e < int64_t{0}) {
      return std::pair<bool, AlVal>{nullptr, al_cat("Type error: length ", al_format_sexp(e), " is negative")};
    } else if (e > xal_t21c_max_lit()) {
      return std::pair<bool, AlVal>{nullptr, al_cat("Type error: length ", al_format_sexp(root), " exceeds the length budget")};
    } else {
      return std::pair<bool, AlVal>{true, al_cons(al_cons(e, nullptr), n1)};
    }
  } else if (al_is_sym(e) && (!al_is_null(e)) && (!(al_eq(e, true))) && (!(al_eq(e, al_sym("_"))))) {
    if (!(al_is_null(al_member(e, tparams)))) {
      return std::pair<bool, AlVal>{true, al_cons(al_cons(int64_t{0}, al_list(al_cons(e, int64_t{1}))), n1)};
    } else {
      return std::pair<bool, AlVal>{nullptr, al_cat("Type error: undeclared length parameter ", al_str(e))};
    }
  } else if (!xal_t21c_lin_shape_p(e)) {
    return std::pair<bool, AlVal>{nullptr, al_cat("Type error: invalid length expression ", al_format_sexp(e))};
  } else {
    const auto op = al_head(e);
    const auto args = al_tail(e);
    const auto argc = xal_proper_list_len(args);
    const auto d1 = al_fx_add(depth, int64_t{1});
    if (al_eq(op, al_sym("+"))) {
      if ((argc < int64_t{2}) || (argc > int64_t{8})) {
        return std::pair<bool, AlVal>{nullptr, al_cat("Type error: length ", al_format_sexp(root), " exceeds the length budget")};
      } else {
        return xal_t21c_parse_sum(args, tparams, d1, n1, al_cons(int64_t{0}, nullptr), root);
      }
    } else if (al_eq(op, al_sym("-"))) {
      if (!(argc == int64_t{2})) {
        return std::pair<bool, AlVal>{nullptr, al_cat("Type error: length ", al_format_sexp(root), " exceeds the length budget")};
      } else {
        return xal_let_ok(
          (r1(xal_t21c_parse_rec(al_nth(int64_t{0}, args), tparams, d1, n1, root)))(r2(xal_t21c_parse_rec(al_nth(int64_t{1}, args), tparams, d1, al_tail(r1), root))),
          [&]() -> AlVal {
            const auto sr = xal_t21c_lin_sub(al_head(r1), al_head(r2));
            if (al_is_null(al_head(sr))) {
              return al_cons(nullptr, al_cat("Type error: length ", al_format_sexp(root), " exceeds the length budget"));
            } else {
              return al_cons(true, al_cons(al_tail(sr), al_tail(r2)));
            }
          }()
        );
      }
    } else if (al_eq(op, al_sym("*"))) {
      if (!(argc == int64_t{2})) {
        return std::pair<bool, AlVal>{nullptr, al_cat("Type error: length ", al_format_sexp(root), " exceeds the length budget")};
      } else {
        return xal_t21c_parse_mul(
          al_nth(int64_t{0}, args),
          al_nth(int64_t{1}, args),
          tparams,
          d1,
          n1,
          root
        );
      }
    } else {
      return std::pair<bool, AlVal>{nullptr, al_cat("Type error: ", al_str(op), " is not a length operator; lengths use +, - and * by an integer literal")};
    }
  }
}

/// Parse and canonicalize a surface length expression, enforcing final bounds and non-negative constants.
[[nodiscard]] std::pair<bool, AlVal> xal_t21c_parse_lin(AlVal expr, AlVal tparams) {
  return xal_let_ok(
    (r(xal_t21c_parse_rec(expr, tparams, int64_t{0}, int64_t{0}, expr)))(),
    [&]() -> AlVal {
      const auto lin = al_head(r);
      const auto c0 = al_head(lin);
      const auto ts = al_tail(lin);
      if ((!(xal_t21c_in_bound_p(c0, xal_t21c_max_lit()))) ||
        (!xal_t21c_canon_bounds_ok_p(ts)) ||
        (xal_proper_list_len(ts) > xal_t21c_max_vars())) {
        return al_cons(nullptr, al_cat("Type error: length ", al_format_sexp(expr), " exceeds the length budget"));
      } else if (al_is_null(ts) && (c0 < int64_t{0})) {
        return al_cons(nullptr, al_cat("Type error: length ", al_format_sexp(expr), " is negative"));
      } else {
        return al_cons(true, lin);
      }
    }()
  );
}

/// Collect all 0-arity type-parameter symbols from tmap for type-expression validation.
// local
[[nodiscard]] std::vector<AlVal> xal_t21c_tmap_zero_syms(AlVal ks, AlVal tmap, std::vector<AlVal> acc) {
  if (!al_is_pair(ks)) {
    return acc;
  } else {
    return xal_t21c_tmap_zero_syms(
      al_tail(ks),
      tmap,
      al_if(al_truthy(xal_tmap_entry_is_zero_p(al_get(tmap, al_head(ks)))), [&]() { return al_cons(al_head(ks), acc); }, [&]() { return acc; })
    );
  }
}

/// True when x is a valid compound linear length slot under tmap (admitted by xal-t12-vlen-slot-ok-p).
[[nodiscard]] bool xal_t21c_lin_slot_ok_p(AlVal x, AlVal tmap) {
  if (!xal_t21c_lin_shape_p(x)) {
    return false;
  } else {
    const auto tps = al_if(al_is_null(tmap), [&]() { return nullptr; }, [&]() { return xal_t21c_tmap_zero_syms(al_map_keys(tmap), tmap, {}); });
    return (!(al_is_null(al_head(xal_t21c_parse_lin(x, tps)))));
  }
}

/// True when a type expression contains a compound linear vector length anywhere (used to fail closed on let/mv-let).
[[nodiscard]] bool xal_t21c_type_has_lin_p(AlVal ty) {
  if (!al_is_pair(ty)) {
    return false;
  } else if (!al_truthy(xal_proper_list_p(ty))) {
    return false;
  } else if (al_truthy([&]() -> AlVal {
    const auto p = xal_t12_vec_type_parts(ty);
    return ((!al_is_null(p)) && xal_t21c_lin_shape_p(al_tail(p)));
  }())) {
    return true;
  } else {
    return xal_t21c_list_has_lin_p(al_tail(ty));
  }
}

/// True when any element of a type-argument list contains a compound linear vector length.
// local
[[nodiscard]] bool xal_t21c_list_has_lin_p(AlVal xs) {
  if (!al_is_pair(xs)) {
    return false;
  } else if (xal_t21c_type_has_lin_p(al_head(xs))) {
    return true;
  } else {
    return xal_t21c_list_has_lin_p(al_tail(xs));
  }
}

/// True when a length slot is a literal, symbolic variable, or compound linear expression.
[[nodiscard]] bool xal_t21c_len_slot_k_p(AlVal x) {
  return ((!al_is_null(xal_vec_len_lit_p(x))) ||
    al_truthy(xal_t12_len_sym_p(x)) ||
    xal_t21c_lin_shape_p(x));
}

/// True when any parameter or return type has a compound length slot.
[[nodiscard]] bool xal_t21c_sig_has_compound_p(AlVal types, AlVal rawret) {
  if (al_is_pair(types)) {
    const auto p = xal_t12_vec_type_parts(al_head(types));
    if ((!al_is_null(p)) && xal_t21c_lin_shape_p(al_tail(p))) {
      return true;
    } else {
      return xal_t21c_sig_has_compound_p(al_tail(types), rawret);
    }
  } else {
    const auto p = xal_t12_vec_type_parts(rawret);
    return ((!al_is_null(p)) && xal_t21c_lin_shape_p(al_tail(p)));
  }
}

/// True when canonical form c0 + sum(ci * vi) is syntactically non-negative.
// local
[[nodiscard]] bool xal_t21c_nonneg_syn_p(AlVal lin) {
  return ((al_head(lin) >= int64_t{0}) && xal_t21c_coeffs_nonneg_p(al_tail(lin)));
}

/// True when every coefficient in a canonical term list is non-negative.
// local
[[nodiscard]] bool xal_t21c_coeffs_nonneg_p(AlVal ts) {
  if (al_is_null(ts)) {
    return true;
  } else if (al_tail(al_head(ts)) < int64_t{0}) {
    return false;
  } else {
    return xal_t21c_coeffs_nonneg_p(al_tail(ts));
  }
}

/// Build a positive Alien arithmetic term for (v . c) with c > 0 using anchor-expr.
// local
[[nodiscard]] AlVal xal_t21c_pos_term_expr(AlVal c, AlVal aexpr) {
  if (c == int64_t{1}) {
    return aexpr;
  } else {
    return al_list(al_sym("*"), c, aexpr);
  }
}

/// Partition canonical terms into positive and negated-negative Alien arithmetic operand lists.
// local
[[nodiscard]] std::pair<AlVal, AlVal> xal_t21c_split_expr_terms(AlVal ts, std::unordered_map<AlVal, AlVal> amap, std::vector<AlVal> pos, std::vector<AlVal> neg) {
  if (al_is_null(ts)) {
    return std::pair<AlVal, AlVal>{al_reverse(pos), al_reverse(neg)};
  } else {
    const auto v = al_head(al_head(ts));
    const auto c = al_tail(al_head(ts));
    const auto ae = al_at_c<2>(al_get(amap, v));
    if (c > int64_t{0}) {
      return xal_t21c_split_expr_terms(
        al_tail(ts),
        amap,
        al_cons(xal_t21c_pos_term_expr(c, ae), pos),
        neg
      );
    } else {
      return xal_t21c_split_expr_terms(
        al_tail(ts),
        amap,
        pos,
        al_cons(xal_t21c_pos_term_expr((int64_t{0} - c), ae), neg)
      );
    }
  }
}

/// Fold a non-empty list of Alien terms into binary + expressions.
// local
[[nodiscard]] AlVal xal_t21c_fold_plus(AlVal xs) {
  if (al_is_null(xs)) {
    return int64_t{0};
  } else if (al_is_null(al_tail(xs))) {
    return al_head(xs);
  } else {
    return al_list(al_sym("+"), al_head(xs), xal_t21c_fold_plus(al_tail(xs)));
  }
}

/// Instantiate a canonical linear form over the anchor map as an Alien arithmetic expression.
// local
[[nodiscard]] AlVal xal_t21c_subst_lin(AlVal lin, std::unordered_map<AlVal, AlVal> amap) {
  const auto c0 = al_head(lin);
  const auto sp = xal_t21c_split_expr_terms(al_tail(lin), amap, {}, {});
  const auto pos0 = al_head(sp);
  const auto neg0 = al_tail(sp);
  const auto pos = al_if((c0 > int64_t{0}), [&]() { return al_cons(c0, pos0); }, [&]() { return pos0; });
  const auto neg = al_if((c0 < int64_t{0}), [&]() { return al_cons((int64_t{0} - c0), neg0); }, [&]() { return neg0; });
  if (al_is_null(pos) && al_is_null(neg)) {
    return int64_t{0};
  } else if (al_is_null(neg)) {
    return xal_t21c_fold_plus(pos);
  } else if (al_is_null(pos)) {
    return al_list(al_sym("-"), int64_t{0}, xal_t21c_fold_plus(neg));
  } else {
    return al_list(al_sym("-"), xal_t21c_fold_plus(pos), xal_t21c_fold_plus(neg));
  }
}

/// True when any nested (non-top-level) position carries a vector length slot (atomic or compound).
// local
[[nodiscard]] bool xal_t21c_nested_len_p(AlVal ty, bool top_p, AlVal tparams) {
  if (!al_is_pair(ty)) {
    return false;
  } else if (!al_truthy(xal_proper_list_p(ty))) {
    return false;
  } else {
    const auto parts = xal_t12_vec_type_parts(ty);
    if ((!al_is_null(parts)) &&
      (!top_p) &&
      ((!al_is_null(xal_vec_len_lit_p(al_tail(parts)))) ||
        xal_t21c_lin_shape_p(al_tail(parts)) ||
        (al_is_sym(al_tail(parts)) && (!(al_is_null(al_member(al_tail(parts), tparams))))))) {
      return true;
    } else if ((!al_is_null(parts)) && top_p) {
      if (al_equal(al_head(parts), "vec")) {
        return xal_t21c_nested_len_p(al_head(al_tail(ty)), false, tparams);
      } else {
        return false;
      }
    } else {
      return xal_t21c_nested_len_list(al_tail(ty), tparams);
    }
  }
}

/// Scan a type-argument list for nested vector length indices.
// local
[[nodiscard]] bool xal_t21c_nested_len_list(AlVal xs, AlVal tparams) {
  if (!al_is_pair(xs)) {
    return false;
  } else if (xal_t21c_nested_len_p(al_head(xs), false, tparams)) {
    return true;
  } else {
    return xal_t21c_nested_len_list(al_tail(xs), tparams);
  }
}

/// Check that no parameter or return type carries a nested length index.
// local
[[nodiscard]] std::optional<std::string> xal_t21c_check_no_nested(AlVal types, AlVal rawret, AlVal tparams) {
  if (al_is_pair(types)) {
    if (xal_t21c_nested_len_p(al_head(types), true, tparams)) {
      return "Type error: a length index is only allowed at the top level of a parameter or return type";
    } else {
      return xal_t21c_check_no_nested(al_tail(types), rawret, tparams);
    }
  } else if (xal_t21c_nested_len_p(rawret, true, tparams)) {
    return "Type error: a length index is only allowed at the top level of a parameter or return type";
  } else {
    return std::nullopt;
  }
}

/// Parse every parameter's length slot into entries (vec pname fam op lin is-compound).
// local
[[nodiscard]] std::pair<bool, AlVal> xal_t21c_collect_param_lens(AlVal names, AlVal types, AlVal tparams, std::vector<AlVal> acc) {
  if ((!al_is_pair(names)) || (!al_is_pair(types))) {
    return std::pair<bool, AlVal>{true, al_reverse(acc)};
  } else {
    const auto ty = al_head(types);
    const auto parts = xal_t12_vec_type_parts(ty);
    if (al_is_null(parts)) {
      return xal_t21c_collect_param_lens(al_tail(names), al_tail(types), tparams, acc);
    } else {
      return xal_let_ok(
        (lin(xal_t21c_parse_lin(al_tail(parts), tparams)))(),
        [&]() -> AlVal {
          const auto fam = al_head(parts);
          const auto op = xal_t12_family_lenop(al_head(parts));
          return xal_t21c_collect_param_lens(
            al_tail(names),
            al_tail(types),
            tparams,
            al_cons(std::vector<AlVal>{al_head(names), fam, op, lin, xal_t21c_lin_shape_p(al_tail(parts))}, acc)
          );
        }()
      );
    }
  }
}

/// Collect distinct length variables from all parsed parameter entries and an optional return lin.
// local
[[nodiscard]] std::vector<AlVal> xal_t21c_collect_all_lvs(AlVal pents, AlVal ret_lin, std::vector<AlVal> acc) {
  if (al_is_pair(pents)) {
    return xal_t21c_collect_all_lvs(
      al_tail(pents),
      ret_lin,
      xal_t21c_add_term_vars(al_tail(al_at_c<3>(al_head(pents))), acc)
    );
  } else if (!al_is_null(ret_lin)) {
    return xal_t21c_add_term_vars(al_tail(ret_lin), acc);
  } else {
    return al_reverse(acc);
  }
}

/// Push variable names from a canonical term list onto acc without duplicates.
// local
[[nodiscard]] std::vector<AlVal> xal_t21c_add_term_vars(AlVal ts, std::vector<AlVal> acc) {
  if (al_is_null(ts)) {
    return acc;
  } else {
    const auto v = al_head(al_head(ts));
    return xal_t21c_add_term_vars(
      al_tail(ts),
      al_if((!(al_is_null(al_member(v, acc)))), [&]() { return acc; }, [&]() { return al_cons(v, acc); })
    );
  }
}

/// Check whether any collected length variable clashes with an ordinary element/type variable position.
// local
[[nodiscard]] std::optional<std::string> xal_t21c_check_lv_clashes(AlVal lvs, AlVal types, AlVal rawret) {
  if (al_is_null(lvs)) {
    return std::nullopt;
  } else if (al_truthy(xal_t12_lenvar_elem_clash(types, al_head(lvs), rawret))) {
    return al_cat("Type error: header parameter ", al_str(al_head(lvs)), " is used as both a length variable and an element type variable");
  } else {
    return xal_t21c_check_lv_clashes(al_tail(lvs), types, rawret);
  }
}

/// Count how many parameter length entries mention variable v.
// local
[[nodiscard]] int64_t xal_t21c_count_var_params(AlVal pents, AlVal v, int64_t n) {
  if (al_is_null(pents)) {
    return n;
  } else {
    const auto has_v = (!(al_is_null(al_assoc(v, al_tail(al_at_c<3>(al_head(pents)))))));
    return xal_t21c_count_var_params(
      al_tail(pents),
      v,
      al_if(al_truthy(has_v), [&]() { return al_fx_add(n, int64_t{1}); }, [&]() { return n; })
    );
  }
}

/// Find leftmost atomic parameter (c0=0, terms=((v . 1))) for v, preferring modelled families.
// local
[[nodiscard]] AlVal xal_t21c_find_atomic_anchor(AlVal pents, AlVal v, bool want_modelled) {
  if (al_is_null(pents)) {
    return nullptr;
  } else {
    const auto e = al_head(pents);
    const auto op = al_at_c<2>(e);
    const auto lin = al_at_c<3>(e);
    const auto ts = al_tail(lin);
    const auto is_atom = ((al_head(lin) == int64_t{0}) &&
      al_is_pair(ts) &&
      al_is_null(al_tail(ts)) &&
      al_eq(al_head(al_head(ts)), v) &&
      (al_tail(al_head(ts)) == int64_t{1}));
    if (al_truthy(is_atom) && ((!want_modelled) || (!al_is_null(op)))) {
      return e;
    } else {
      return xal_t21c_find_atomic_anchor(al_tail(pents), v, want_modelled);
    }
  }
}

/// Find a unique self-anchor parameter for v: terms=((v . k)) with k >= 1 and v in no other param.
// local
[[nodiscard]] AlVal xal_t21c_find_self_anchor(AlVal pents, AlVal v) {
  if (!(xal_t21c_count_var_params(pents, v, int64_t{0}) == int64_t{1})) {
    return nullptr;
  } else {
    return xal_t21c_find_self_anchor_loop(pents, v);
  }
}

/// Scan parameter entries for the unique single-variable linear entry mentioning v with k > 0.
// local
[[nodiscard]] AlVal xal_t21c_find_self_anchor_loop(AlVal pents, AlVal v) {
  if (al_is_null(pents)) {
    return nullptr;
  } else {
    const auto e = al_head(pents);
    const auto ts = al_tail(al_at_c<3>(e));
    if (al_is_pair(ts) &&
      al_is_null(al_tail(ts)) &&
      al_eq(al_head(al_head(ts)), v) &&
      (al_tail(al_head(ts)) > int64_t{0})) {
      return e;
    } else {
      return xal_t21c_find_self_anchor_loop(al_tail(pents), v);
    }
  }
}

/// Resolve the anchor for one length variable v, failing closed with C10 when unmodelled.
// local
[[nodiscard]] std::pair<bool, AlVal> xal_t21c_resolve_one_anchor(AlVal v, AlVal pents, std::string ctx) {
  const auto mod_at = xal_t21c_find_atomic_anchor(pents, v, true);
  if (!al_is_null(mod_at)) {
    return std::pair<bool, AlVal>{true, al_cons(std::vector<AlVal>{
      al_sym("atomic"),
      al_at_c<0>(mod_at),
      al_list(al_at_c<2>(mod_at), al_at_c<0>(mod_at)),
    }, nullptr)};
  } else {
    const auto flt_at = xal_t21c_find_atomic_anchor(pents, v, false);
    if (!al_is_null(flt_at)) {
      return std::pair<bool, AlVal>{true, al_cons(std::vector<AlVal>{al_sym("float"), al_at_c<0>(flt_at), nullptr}, nullptr)};
    } else {
      const auto sa = xal_t21c_find_self_anchor(pents, v);
      if (al_is_null(sa)) {
        return xal_t21c_c10(
          ctx,
          al_cat("length variable ", al_str(v), " has no modelled anchor parameter")
        );
      } else {
        const auto pname = al_at_c<0>(sa);
        const auto op = al_at_c<2>(sa);
        const auto lin = al_at_c<3>(sa);
        const auto c0 = al_head(lin);
        const auto k = al_tail(al_head(al_tail(lin)));
        if (k > int64_t{1}) {
          return xal_t21c_c10(
            ctx,
            al_cat("self-anchor for ", al_str(v), " requires divisibility by ", al_str(k))
          );
        } else if (al_is_null(op)) {
          return xal_t21c_c10(
            ctx,
            al_cat("self-anchor for ", al_str(v), " depends on an unmodelled float lane")
          );
        } else {
          const auto lt = al_list(op, pname);
          const auto aexpr = [&]() -> AlVal {
            if (c0 == int64_t{0}) {
              return lt;
            } else if (c0 > int64_t{0}) {
              return al_list(al_sym("-"), lt, c0);
            } else {
              return al_list(al_sym("+"), lt, (int64_t{0} - c0));
            }
          }();
          const auto req = al_if((c0 > int64_t{0}), [&]() { return al_list(al_list(al_sym(">="), lt, c0)); }, [&]() { return nullptr; });
          return std::pair<bool, AlVal>{true, al_cons(std::vector<AlVal>{al_sym("self"), pname, aexpr}, req)};
        }
      }
    }
  }
}

/// Resolve anchors for all length variables in a signature.
// local
[[nodiscard]] std::pair<bool, AlVal> xal_t21c_build_anchors(AlVal lvs, AlVal pents, std::string ctx, std::unordered_map<AlVal, AlVal> amap, std::vector<AlVal> reqs) {
  if (al_is_null(lvs)) {
    return std::pair<bool, AlVal>{true, al_cons(amap, al_reverse(reqs))};
  } else {
    return xal_let_ok(
      (r(xal_t21c_resolve_one_anchor(al_head(lvs), pents, ctx)))(),
      xal_t21c_build_anchors(
        al_tail(lvs),
        pents,
        ctx,
        al_put(amap, al_head(lvs), al_head(r)),
        xal_rev_append(al_tail(r), reqs)
      )
    );
  }
}

/// Verify no variable in a canonical term list depends on a float-lane anchor.
// local
[[nodiscard]] std::pair<bool, AlVal> xal_t21c_check_no_float_anchor(AlVal ts, std::unordered_map<AlVal, AlVal> amap, std::string ctx) {
  if (al_is_null(ts)) {
    return std::pair<bool, AlVal>{true, nullptr};
  } else {
    const auto v = al_head(al_head(ts));
    const auto a = al_get(amap, v);
    if (al_is_null(a) || al_eq(al_at_c<0>(a), al_sym("float"))) {
      return xal_t21c_c10(
        ctx,
        al_cat("length variable ", al_str(v), " depends on an unmodelled float-lane anchor")
      );
    } else {
      return xal_t21c_check_no_float_anchor(al_tail(ts), amap, ctx);
    }
  }
}

/// True when parameter entry e is the atomic or self anchor for its sole variable.
// local
[[nodiscard]] bool xal_t21c_is_anchor_param_p(AlVal e, std::unordered_map<AlVal, AlVal> amap) {
  const auto ts = al_tail(al_at_c<3>(e));
  const auto v = al_if((al_is_pair(ts) && al_is_null(al_tail(ts))), [&]() { return al_head(al_head(ts)); }, [&]() { return nullptr; });
  const auto a = al_if(al_is_null(v), [&]() { return nullptr; }, [&]() { return al_get(amap, v); });
  return ((!al_is_null(a)) && al_eq(al_at_c<1>(a), al_at_c<0>(e)));
}

/// Emit implicit linear entry preconditions for each parameter length entry.
// local
[[nodiscard]] std::pair<bool, AlVal> xal_t21c_emit_param_facts(AlVal pents, std::unordered_map<AlVal, AlVal> amap, std::string ctx, std::vector<AlVal> acc) {
  if (al_is_null(pents)) {
    return std::pair<bool, AlVal>{true, al_reverse(acc)};
  } else {
    const auto e = al_head(pents);
    const auto pname = al_at_c<0>(e);
    const auto fam = al_at_c<1>(e);
    const auto op = al_at_c<2>(e);
    const auto lin = al_at_c<3>(e);
    const auto is_cmp = al_at_c<4>(e);
    if (al_is_null(op)) {
      if (al_truthy(is_cmp)) {
        return xal_t21c_c10(ctx, al_cat("compound length on unmodelled float lane ", fam));
      } else {
        return xal_t21c_emit_param_facts(al_tail(pents), amap, ctx, acc);
      }
    } else if (al_is_null(al_tail(lin)) && (!al_truthy(is_cmp))) {
      return xal_t21c_emit_param_facts(al_tail(pents), amap, ctx, acc);
    } else {
      return xal_let_ok(
        (_f(xal_t21c_check_no_float_anchor(al_tail(lin), amap, ctx)))(),
        [&]() -> AlVal {
          const auto expr = xal_t21c_subst_lin(lin, amap);
          const auto acc1 = al_if(xal_t21c_is_anchor_param_p(e, amap), [&]() { return acc; }, [&]() { return al_cons(al_list(al_sym("="), al_list(op, pname), expr), acc); });
          const auto acc2 = al_if((xal_t21c_nonneg_syn_p(lin) || xal_t21c_is_anchor_param_p(e, amap)), [&]() { return acc1; }, [&]() { return al_cons(al_list(al_sym(">="), expr, int64_t{0}), acc1); });
          return xal_t21c_emit_param_facts(al_tail(pents), amap, ctx, acc2);
        }()
      );
    }
  }
}

/// Emit implicit return length obligation and any return-only L >= 0 entry guard.
// local
[[nodiscard]] std::pair<bool, AlVal> xal_t21c_emit_ret_facts(AlVal rawret, AlVal ret_lin, std::unordered_map<AlVal, AlVal> amap, std::string ctx) {
  if (al_is_null(ret_lin)) {
    return std::pair<bool, AlVal>{true, al_cons(nullptr, nullptr)};
  } else {
    const auto parts = xal_t12_vec_type_parts(rawret);
    const auto fam = al_head(parts);
    const auto op = xal_t12_family_lenop(fam);
    const auto is_cmp = xal_t21c_lin_shape_p(al_tail(parts));
    if (al_is_null(op)) {
      return xal_t21c_c10(ctx, al_cat("return length on unmodelled float lane ", fam));
    } else if (al_is_null(al_tail(ret_lin)) && (!al_truthy(is_cmp))) {
      return std::pair<bool, AlVal>{true, al_cons(nullptr, nullptr)};
    } else {
      return xal_let_ok(
        (_f(xal_t21c_check_no_float_anchor(al_tail(ret_lin), amap, ctx)))(),
        [&]() -> AlVal {
          const auto expr = xal_t21c_subst_lin(ret_lin, amap);
          const auto req = al_if(xal_t21c_nonneg_syn_p(ret_lin), [&]() { return nullptr; }, [&]() { return al_list(al_list(al_sym(">="), expr, int64_t{0})); });
          const auto ens = al_list(al_list(al_sym("="), al_list(op, al_sym("result")), expr));
          return al_cons(true, al_cons(req, ens));
        }()
      );
    }
  }
}

/// Whole-signature Pillar C length-fact builder called from xal-t12-pass when a compound length appears.
[[nodiscard]] std::pair<bool, AlVal> xal_t21c_vlen_sig_facts(AlVal names, AlVal types, AlVal rawret, AlVal tparams, std::string ctx) {
  const auto nest_msg = xal_t21c_check_no_nested(types, rawret, tparams);
  if (!al_is_null(nest_msg)) {
    return std::pair<bool, AlVal>{nullptr, nest_msg};
  } else {
    return xal_let_ok(
      (pents(xal_t21c_collect_param_lens(names, types, tparams, {})))(ret_lin(
        [&]() -> AlVal {
          const auto rp = xal_t12_vec_type_parts(rawret);
          if (al_is_null(rp)) {
            return al_cons(true, nullptr);
          } else {
            return xal_t21c_parse_lin(al_tail(rp), tparams);
          }
        }()
      )),
      [&]() -> AlVal {
        const auto lvs = xal_t21c_collect_all_lvs(pents, ret_lin, {});
        const auto clash = xal_t21c_check_lv_clashes(lvs, types, rawret);
        if (!al_is_null(clash)) {
          return al_cons(nullptr, clash);
        } else {
          return xal_let_ok(
            (ar(xal_t21c_build_anchors(lvs, pents, ctx, {}, {})))(preqs(xal_t21c_emit_param_facts(pents, al_head(ar), ctx, {})), rres(xal_t21c_emit_ret_facts(rawret, ret_lin, al_head(ar), ctx))),
            al_cons(true, al_cons(xal_append_fast(al_tail(ar), xal_append_fast(preqs, al_head(rres))), al_tail(rres)))
          );
        }
      }()
    );
  }
}

/// Emit AVal definitions for vec-append, vec-push, vec-sub, vec-take, vec-drop and vec-tail.
// local
[[nodiscard]] std::string xal_emit_prelude_t21c_aval() {
  return al_bytes_concat(al_list(
    "@[simp] def aVecAppend : AVal -> AVal -> AVal\n",
    "  | AVal.vec xs, AVal.vec ys => if xs.length + ys.length ≤ 33554432 then AVal.vec (xs ++ ys) else AVal.err \"oob\"\n",
    "  | AVal.i64vec xs, AVal.i64vec ys => if xs.length + ys.length ≤ 33554432 then AVal.i64vec (xs ++ ys) else AVal.err \"oob\"\n",
    "  | AVal.i32vec xs, AVal.i32vec ys => if xs.length + ys.length ≤ 134217724 then AVal.i32vec (xs ++ ys) else AVal.err \"oob\"\n",
    "  | AVal.u8vec xs, AVal.u8vec ys => if xs.length + ys.length ≤ 268435456 then AVal.u8vec (xs ++ ys) else AVal.err \"oob\"\n",
    "  | AVal.f32vec xs, AVal.f32vec ys => if xs.length + ys.length ≤ 134217724 then AVal.f32vec (xs ++ ys) else AVal.err \"oob\"\n",
    "  | AVal.f64vec xs, AVal.f64vec ys => if xs.length + ys.length ≤ 33554432 then AVal.f64vec (xs ++ ys) else AVal.err \"oob\"\n",
    "  | _, _ => AVal.err \"type\"\n",
    "@[simp] def aVecPush : AVal -> AVal -> AVal\n",
    "  | AVal.vec xs, x => if xs.length + 1 ≤ 33554432 then AVal.vec (xs ++ [x]) else AVal.err \"oob\"\n",
    "  | AVal.i64vec xs, AVal.int n =>\n",
    "    if -9223372036854775808 ≤ n ∧ n ≤ 9223372036854775807 then\n",
    "      if xs.length + 1 ≤ 33554432 then AVal.i64vec (xs ++ [n]) else AVal.err \"oob\"\n",
    "    else AVal.err \"type\"\n",
    "  | AVal.i32vec xs, AVal.int n =>\n",
    "    if -2147483648 ≤ n ∧ n ≤ 2147483647 then\n",
    "      if xs.length + 1 ≤ 134217724 then AVal.i32vec (xs ++ [n]) else AVal.err \"oob\"\n",
    "    else AVal.err \"i32-range\"\n",
    "  | AVal.u8vec xs, AVal.int n =>\n",
    "    if 0 ≤ n ∧ n ≤ 255 then\n",
    "      if xs.length + 1 ≤ 268435456 then AVal.u8vec (xs ++ [n]) else AVal.err \"oob\"\n",
    "    else AVal.err \"u8-range\"\n",
    "  | AVal.f32vec xs, x =>\n",
    "    if aIsNum x then\n",
    "      if xs.length + 1 ≤ 134217724 then AVal.f32vec (xs ++ [aValToF32Bits x]) else AVal.err \"oob\"\n",
    "    else AVal.err \"type\"\n",
    "  | AVal.f64vec xs, x =>\n",
    "    if aIsNum x then\n",
    "      if xs.length + 1 ≤ 33554432 then AVal.f64vec (xs ++ [aValToF64Bits x]) else AVal.err \"oob\"\n",
    "    else AVal.err \"type\"\n",
    "  | _, _ => AVal.err \"type\"\n",
    "@[simp] def aVecSub : AVal -> AVal -> AVal -> AVal\n",
    "  | AVal.vec xs, AVal.int lo, AVal.int hi =>\n",
    "    if 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length then AVal.vec ((xs.drop lo.toNat).take (hi - lo).toNat) else AVal.err \"oob\"\n",
    "  | AVal.i64vec xs, AVal.int lo, AVal.int hi =>\n",
    "    if 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length then AVal.i64vec ((xs.drop lo.toNat).take (hi - lo).toNat) else AVal.err \"oob\"\n",
    "  | AVal.i32vec xs, AVal.int lo, AVal.int hi =>\n",
    "    if 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length then AVal.i32vec ((xs.drop lo.toNat).take (hi - lo).toNat) else AVal.err \"oob\"\n",
    "  | AVal.u8vec xs, AVal.int lo, AVal.int hi =>\n",
    "    if 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length then AVal.u8vec ((xs.drop lo.toNat).take (hi - lo).toNat) else AVal.err \"oob\"\n",
    "  | AVal.f32vec xs, AVal.int lo, AVal.int hi =>\n",
    "    if 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length then AVal.f32vec ((xs.drop lo.toNat).take (hi - lo).toNat) else AVal.err \"oob\"\n",
    "  | AVal.f64vec xs, AVal.int lo, AVal.int hi =>\n",
    "    if 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length then AVal.f64vec ((xs.drop lo.toNat).take (hi - lo).toNat) else AVal.err \"oob\"\n",
    "  | _, _, _ => AVal.err \"type\"\n",
    "@[simp] def aVecTake (v k : AVal) : AVal := aVecSub v (AVal.int 0) k\n",
    "@[simp] def aVecDrop (v k : AVal) : AVal := aVecSub v k (aLen v)\n",
    "@[simp] def aVecTail (v : AVal) : AVal := aVecSub v (AVal.int 1) (aLen v)\n"
  ));
}

/// Emit proved 0-sorry AVal length lemmas for aVecAppend, aVecPush and aVecSub.
// local
[[nodiscard]] std::string xal_emit_prelude_t21c_aval_lemmas() {
  return al_bytes_concat(al_list(
    "theorem aVecAppend_vec_len (xs ys : List AVal) (h : xs.length + ys.length ≤ 33554432) :\n",
    "    aLen (aVecAppend (AVal.vec xs) (AVal.vec ys)) = AVal.int (Int.ofNat xs.length + Int.ofNat ys.length) := by\n",
    "  simp [aVecAppend, h, aLen]\n",
    "theorem aVecAppend_i64_len (xs ys : List Int) (h : xs.length + ys.length ≤ 33554432) :\n",
    "    aLen (aVecAppend (AVal.i64vec xs) (AVal.i64vec ys)) = AVal.int (Int.ofNat xs.length + Int.ofNat ys.length) := by\n",
    "  simp [aVecAppend, h, aLen]\n",
    "theorem aVecAppend_i32_len (xs ys : List Int) (h : xs.length + ys.length ≤ 134217724) :\n",
    "    aLen (aVecAppend (AVal.i32vec xs) (AVal.i32vec ys)) = AVal.int (Int.ofNat xs.length + Int.ofNat ys.length) := by\n",
    "  simp [aVecAppend, h, aLen]\n",
    "theorem aVecAppend_u8_len (xs ys : List Int) (h : xs.length + ys.length ≤ 268435456) :\n",
    "    aLen (aVecAppend (AVal.u8vec xs) (AVal.u8vec ys)) = AVal.int (Int.ofNat xs.length + Int.ofNat ys.length) := by\n",
    "  simp [aVecAppend, h, aLen]\n",
    "theorem aVecPush_vec_len (xs : List AVal) (x : AVal) (h : xs.length + 1 ≤ 33554432) :\n",
    "    aLen (aVecPush (AVal.vec xs) x) = AVal.int (Int.ofNat xs.length + 1) := by\n",
    "  simp [aVecPush, h, aLen]\n",
    "theorem aVecPush_i64_len (xs : List Int) (n : Int)\n",
    "    (hr : -9223372036854775808 ≤ n ∧ n ≤ 9223372036854775807) (h : xs.length + 1 ≤ 33554432) :\n",
    "    aLen (aVecPush (AVal.i64vec xs) (AVal.int n)) = AVal.int (Int.ofNat xs.length + 1) := by\n",
    "  simp [aVecPush, hr, h, aLen]\n",
    "theorem aVecPush_i32_len (xs : List Int) (n : Int)\n",
    "    (hr : -2147483648 ≤ n ∧ n ≤ 2147483647) (h : xs.length + 1 ≤ 134217724) :\n",
    "    aLen (aVecPush (AVal.i32vec xs) (AVal.int n)) = AVal.int (Int.ofNat xs.length + 1) := by\n",
    "  simp [aVecPush, hr, h, aLen]\n",
    "theorem aVecPush_u8_len (xs : List Int) (n : Int)\n",
    "    (hr : 0 ≤ n ∧ n ≤ 255) (h : xs.length + 1 ≤ 268435456) :\n",
    "    aLen (aVecPush (AVal.u8vec xs) (AVal.int n)) = AVal.int (Int.ofNat xs.length + 1) := by\n",
    "  simp [aVecPush, hr, h, aLen]\n",
    "theorem aVecSub_vec_len (xs : List AVal) (lo hi : Int)\n",
    "    (h : 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length) :\n",
    "    aLen (aVecSub (AVal.vec xs) (AVal.int lo) (AVal.int hi)) = AVal.int (hi - lo) := by\n",
    "  simp only [Int.ofNat_eq_natCast] at h; simp [aVecSub, h, aLen]; omega\n",
    "theorem aVecSub_i64_len (xs : List Int) (lo hi : Int)\n",
    "    (h : 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length) :\n",
    "    aLen (aVecSub (AVal.i64vec xs) (AVal.int lo) (AVal.int hi)) = AVal.int (hi - lo) := by\n",
    "  simp only [Int.ofNat_eq_natCast] at h; simp [aVecSub, h, aLen]; omega\n"
  ));
}

/// Emit proof-carrying checked typed vector operations and @[simp] .length lemmas discharged by omega.
// local
[[nodiscard]] std::string xal_emit_prelude_t21c_checked() {
  return al_bytes_concat(al_list(
    "def aVecAppendChecked {α : Type} (cap : Int) (xs ys : List α)\n",
    "    (_h_size : Int.ofNat xs.length + Int.ofNat ys.length ≤ cap := by first | omega | ((try simp [Int.ofNat_eq_natCast]); (try simp_all [Int.ofNat_eq_natCast]); all_goals omega)) : List α :=\n",
    "  xs ++ ys\n",
    "@[simp] theorem aVecAppendChecked_length {α : Type} (cap : Int) (xs ys : List α)\n",
    "    (h : Int.ofNat xs.length + Int.ofNat ys.length ≤ cap) :\n",
    "    (aVecAppendChecked cap xs ys h).length = xs.length + ys.length := by\n",
    "  simp [aVecAppendChecked]\n",
    "def aVecPushChecked {α : Type} (cap : Int) (xs : List α) (x : α)\n",
    "    (_h_size : Int.ofNat xs.length + 1 ≤ cap := by first | omega | ((try simp [Int.ofNat_eq_natCast]); (try simp_all [Int.ofNat_eq_natCast]); all_goals omega)) : List α :=\n",
    "  xs ++ [x]\n",
    "@[simp] theorem aVecPushChecked_length {α : Type} (cap : Int) (xs : List α) (x : α)\n",
    "    (h : Int.ofNat xs.length + 1 ≤ cap) :\n",
    "    (aVecPushChecked cap xs x h).length = xs.length + 1 := by\n",
    "  simp [aVecPushChecked]\n",
    "def aVecPushIntChecked (cap lo hi : Int) (xs : List Int) (x : Int)\n",
    "    (_h_size : Int.ofNat xs.length + 1 ≤ cap := by first | omega | ((try simp [Int.ofNat_eq_natCast]); (try simp_all [Int.ofNat_eq_natCast]); all_goals omega))\n",
    "    (_h_elem : lo ≤ x ∧ x ≤ hi := by first | omega | ((try simp [Int.ofNat_eq_natCast]); (try simp_all [Int.ofNat_eq_natCast]); all_goals omega)) : List Int :=\n",
    "  xs ++ [x]\n",
    "@[simp] theorem aVecPushIntChecked_length (cap lo hi : Int) (xs : List Int) (x : Int)\n",
    "    (hs : Int.ofNat xs.length + 1 ≤ cap) (he : lo ≤ x ∧ x ≤ hi) :\n",
    "    (aVecPushIntChecked cap lo hi xs x hs he).length = xs.length + 1 := by\n",
    "  simp [aVecPushIntChecked]\n",
    "def aVecSubChecked {α : Type} (xs : List α) (lo hi : Int)\n",
    "    (_h_bounds : 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length := by first | omega | ((try simp [Int.ofNat_eq_natCast]); (try simp_all [Int.ofNat_eq_natCast]); all_goals omega)) : List α :=\n",
    "  (xs.drop lo.toNat).take (hi - lo).toNat\n",
    "@[simp] theorem aVecSubChecked_length {α : Type} (xs : List α) (lo hi : Int)\n",
    "    (h : 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length) :\n",
    "    (aVecSubChecked xs lo hi h).length = (hi - lo).toNat := by\n",
    "  simp only [aVecSubChecked, List.length_take, List.length_drop]; simp only [Int.ofNat_eq_natCast] at *; omega\n",
    "def aVecTakeChecked {α : Type} (xs : List α) (k : Int)\n",
    "    (_h_bounds : 0 ≤ k ∧ k ≤ Int.ofNat xs.length := by first | omega | ((try simp [Int.ofNat_eq_natCast]); (try simp_all [Int.ofNat_eq_natCast]); all_goals omega)) : List α :=\n",
    "  xs.take k.toNat\n",
    "@[simp] theorem aVecTakeChecked_length {α : Type} (xs : List α) (k : Int)\n",
    "    (h : 0 ≤ k ∧ k ≤ Int.ofNat xs.length) :\n",
    "    (aVecTakeChecked xs k h).length = k.toNat := by\n",
    "  simp only [aVecTakeChecked, List.length_take]; simp only [Int.ofNat_eq_natCast] at *; omega\n",
    "def aVecDropChecked {α : Type} (xs : List α) (k : Int)\n",
    "    (_h_bounds : 0 ≤ k ∧ k ≤ Int.ofNat xs.length := by first | omega | ((try simp [Int.ofNat_eq_natCast]); (try simp_all [Int.ofNat_eq_natCast]); all_goals omega)) : List α :=\n",
    "  xs.drop k.toNat\n",
    "@[simp] theorem aVecDropChecked_length {α : Type} (xs : List α) (k : Int)\n",
    "    (h : 0 ≤ k ∧ k ≤ Int.ofNat xs.length) :\n",
    "    (aVecDropChecked xs k h).length = xs.length - k.toNat := by\n",
    "  simp only [aVecDropChecked, List.length_drop]\n",
    "def aVecTailChecked {α : Type} (xs : List α)\n",
    "    (_h_nonempty : 1 ≤ Int.ofNat xs.length := by first | omega | ((try simp [Int.ofNat_eq_natCast]); (try simp_all [Int.ofNat_eq_natCast]); all_goals omega)) : List α :=\n",
    "  xs.drop 1\n",
    "@[simp] theorem aVecTailChecked_length {α : Type} (xs : List α)\n",
    "    (h : 1 ≤ Int.ofNat xs.length) :\n",
    "    (aVecTailChecked xs h).length = xs.length - 1 := by\n",
    "  simp only [aVecTailChecked, List.length_drop]\n"
  ));
}

/// Concatenates all Pillar C prelude definitions and proved 0-sorry lemmas.
[[nodiscard]] std::string xal_emit_prelude_t21c() {
  return al_bytes_concat(al_list(
    xal_emit_prelude_t21c_aval(),
    xal_emit_prelude_t21c_aval_lemmas(),
    xal_emit_prelude_t21c_checked()
  ));
}

/// Export list of all Pillar C prelude declarations re-exported into each self-test namespace.
[[nodiscard]] std::string xal_emit_prelude_t21c_exports() {
  return al_bytes_concat(al_list(
    " aVecAppend aVecPush aVecSub aVecTake aVecDrop aVecTail ",
    "aVecAppend_vec_len aVecAppend_i64_len aVecAppend_i32_len aVecAppend_u8_len ",
    "aVecPush_vec_len aVecPush_i64_len aVecPush_i32_len aVecPush_u8_len ",
    "aVecSub_vec_len aVecSub_i64_len ",
    "aVecAppendChecked aVecAppendChecked_length aVecPushChecked aVecPushChecked_length ",
    "aVecPushIntChecked aVecPushIntChecked_length aVecSubChecked aVecSubChecked_length ",
    "aVecTakeChecked aVecTakeChecked_length aVecDropChecked aVecDropChecked_length ",
    "aVecTailChecked aVecTailChecked_length"
  ));
}

/// True when a typed function body contains a proof-carrying Pillar C checked vector call.
[[nodiscard]] bool xal_t21c_checked_body_p(std::string s) {
  return (al_truthy(xal_str_contains_p(s, "aVecAppendChecked")) ||
    al_truthy(xal_str_contains_p(s, "aVecPushChecked")) ||
    al_truthy(xal_str_contains_p(s, "aVecPushIntChecked")) ||
    al_truthy(xal_str_contains_p(s, "aVecSubChecked")) ||
    al_truthy(xal_str_contains_p(s, "aVecTakeChecked")) ||
    al_truthy(xal_str_contains_p(s, "aVecDropChecked")) ||
    al_truthy(xal_str_contains_p(s, "aVecTailChecked")));
}

/// True when op is one of the six Wave-T21 Pillar C vector builtins.
[[nodiscard]] bool xal_t21c_vecx_op_p(AlVal op) {
  return (al_eq(op, al_sym("vec-append")) ||
    al_eq(op, al_sym("vec-push")) ||
    al_eq(op, al_sym("vec-sub")) ||
    al_eq(op, al_sym("vec-take")) ||
    al_eq(op, al_sym("vec-drop")) ||
    al_eq(op, al_sym("vec-tail")));
}

/// Maximum runtime vector length cap for a typed vector kind, or 0 for unmodelled/non-vector kinds.
// local
[[nodiscard]] int64_t xal_t21c_kind_cap(AlVal k) {
  if (al_eq(k, al_sym("i64vec")) || al_eq(k, al_sym("bvec"))) {
    return xal_i64vec_max_len();
  } else if (al_eq(k, al_sym("i32vec")) || al_eq(k, al_sym("f32vec"))) {
    return xal_i32vec_max_len();
  } else if (al_eq(k, al_sym("u8vec"))) {
    return xal_u8vec_max_len();
  } else {
    return int64_t{0};
  }
}

/// True when k is one of the five modelled typed-vector kinds (f64vec fails closed with C10).
// local
[[nodiscard]] bool xal_t21c_modelled_vec_kind_p(AlVal k) {
  return (al_eq(k, al_sym("i64vec")) ||
    al_eq(k, al_sym("i32vec")) ||
    al_eq(k, al_sym("u8vec")) ||
    al_eq(k, al_sym("f32vec")) ||
    al_eq(k, al_sym("bvec")));
}

/// Translate a subexpression in either contract mode (in-c = t) or typed-body mode (in-c = nil).
// local
[[nodiscard]] AlVal xal_t21c_sub(AlVal e, AlVal vt, AlVal tsigs, AlVal tenv, AlVal exp_k, bool in_c) {
  if (in_c) {
    return xal_contract_term(e, vt, tsigs, tenv, exp_k);
  } else {
    return xal_typed_expr(e, vt, tsigs, tenv, nullptr, exp_k);
  }
}

/// Lower (vec-push v x) onto the exact checked helper for each vector family.
// local
[[nodiscard]] AlVal xal_t21c_lower_push([[maybe_unused]] AlVal v_expr, AlVal x_expr, AlVal rv, AlVal vt, AlVal tsigs, AlVal tenv, bool in_c) {
  const auto vk = al_head(rv);
  const auto vs = al_tail(rv);
  if (al_eq(vk, al_sym("i64vec"))) {
    const auto rx = xal_t21c_sub(x_expr, vt, tsigs, tenv, al_sym("int"), in_c);
    if (al_is_null(rx) || (!(al_truthy(xaln_tag_p(rx, al_sym("int")))))) {
      return nullptr;
    } else if (al_truthy(xal_fix61_expr_p(x_expr, vt))) {
      return al_cons(al_sym("i64vec"), al_cat("(aVecPushChecked 33554432 ", vs, " ", al_tail(rx), ")"));
    } else {
      return al_cons(al_sym("i64vec"), al_cat("(aVecPushIntChecked 33554432 (-9223372036854775808) 9223372036854775807 ", vs, " ", al_tail(rx), ")"));
    }
  } else if (al_eq(vk, al_sym("i32vec"))) {
    const auto rx = xal_t21c_sub(x_expr, vt, tsigs, tenv, al_sym("int"), in_c);
    if (al_is_null(rx) || (!(al_truthy(xaln_tag_p(rx, al_sym("int")))))) {
      return nullptr;
    } else {
      return al_cons(al_sym("i32vec"), al_cat("(aVecPushIntChecked 134217724 (-2147483648) 2147483647 ", vs, " ", al_tail(rx), ")"));
    }
  } else if (al_eq(vk, al_sym("u8vec"))) {
    const auto rx = xal_t21c_sub(x_expr, vt, tsigs, tenv, al_sym("int"), in_c);
    if (al_is_null(rx) || (!(al_truthy(xaln_tag_p(rx, al_sym("int")))))) {
      return nullptr;
    } else {
      return al_cons(al_sym("u8vec"), al_cat("(aVecPushIntChecked 268435456 0 255 ", vs, " ", al_tail(rx), ")"));
    }
  } else if (al_eq(vk, al_sym("f32vec"))) {
    const auto fx = al_if(in_c, [&]() { return xal_contract_as_float(x_expr, vt, tsigs, tenv); }, [&]() { return xal_typed_as_float(x_expr, vt, tsigs, tenv); });
    if (al_is_null(fx)) {
      return nullptr;
    } else {
      return al_cons(al_sym("f32vec"), al_cat("(aVecPushChecked 134217724 ", vs, " (aF32Cast ", fx, "))"));
    }
  } else if (al_eq(vk, al_sym("bvec"))) {
    const auto rx = xal_t21c_sub(x_expr, vt, tsigs, tenv, nullptr, in_c);
    if (al_is_null(rx)) {
      return nullptr;
    } else {
      const auto bx = xal_t18_box(al_head(rx), al_tail(rx));
      if (al_is_null(bx)) {
        return nullptr;
      } else {
        return al_cons(al_sym("bvec"), al_cat("(aVecPushChecked 33554432 ", vs, " ", bx, ")"));
      }
    }
  } else {
    return nullptr;
  }
}

/// Lower any of the six Pillar C vector builtins in typed expressions or contract terms.
[[nodiscard]] AlVal xal_t21c_typed_expr(AlSym hd, AlVal args, int64_t alen, AlVal vt, AlVal tsigs, AlVal tenv, bool in_c) {
  if (al_eq(hd, al_sym("vec-append")) && (alen == int64_t{2})) {
    const auto ra = xal_t21c_sub(al_nth(int64_t{0}, args), vt, tsigs, tenv, nullptr, in_c);
    const auto rb = xal_t21c_sub(al_nth(int64_t{1}, args), vt, tsigs, tenv, nullptr, in_c);
    if ((!al_is_null(ra)) &&
      (!al_is_null(rb)) &&
      al_eq(al_head(ra), al_head(rb)) &&
      xal_t21c_modelled_vec_kind_p(al_head(ra))) {
      return al_cons(al_head(ra), al_cat("(aVecAppendChecked ", al_str(xal_t21c_kind_cap(al_head(ra))), " ", al_tail(ra), " ", al_tail(rb), ")"));
    } else {
      return nullptr;
    }
  } else if (al_eq(hd, al_sym("vec-push")) && (alen == int64_t{2})) {
    const auto rv = xal_t21c_sub(al_nth(int64_t{0}, args), vt, tsigs, tenv, nullptr, in_c);
    if (al_is_null(rv)) {
      return nullptr;
    } else {
      return xal_t21c_lower_push(
        al_nth(int64_t{0}, args),
        al_nth(int64_t{1}, args),
        rv,
        vt,
        tsigs,
        tenv,
        in_c
      );
    }
  } else if (al_eq(hd, al_sym("vec-sub")) && (alen == int64_t{3})) {
    const auto rv = xal_t21c_sub(al_nth(int64_t{0}, args), vt, tsigs, tenv, nullptr, in_c);
    const auto rlo = xal_t21c_sub(al_nth(int64_t{1}, args), vt, tsigs, tenv, al_sym("int"), in_c);
    const auto rhi = xal_t21c_sub(al_nth(int64_t{2}, args), vt, tsigs, tenv, al_sym("int"), in_c);
    if ((!al_is_null(rv)) &&
      xal_t21c_modelled_vec_kind_p(al_head(rv)) &&
      (!al_is_null(rlo)) &&
      al_truthy(xaln_tag_p(rlo, al_sym("int"))) &&
      (!al_is_null(rhi)) &&
      al_truthy(xaln_tag_p(rhi, al_sym("int")))) {
      return al_cons(al_head(rv), al_cat("(aVecSubChecked ", al_tail(rv), " ", al_tail(rlo), " ", al_tail(rhi), ")"));
    } else {
      return nullptr;
    }
  } else if ((al_eq(hd, al_sym("vec-take")) || al_eq(hd, al_sym("vec-drop"))) && (alen == int64_t{2})) {
    const auto rv = xal_t21c_sub(al_nth(int64_t{0}, args), vt, tsigs, tenv, nullptr, in_c);
    const auto rk = xal_t21c_sub(al_nth(int64_t{1}, args), vt, tsigs, tenv, al_sym("int"), in_c);
    if ((!al_is_null(rv)) &&
      xal_t21c_modelled_vec_kind_p(al_head(rv)) &&
      (!al_is_null(rk)) &&
      al_truthy(xaln_tag_p(rk, al_sym("int")))) {
      return al_cons(al_head(rv), al_cat("(", (al_eq(hd, al_sym("vec-take")) ? "aVecTakeChecked" : "aVecDropChecked"), " ", al_tail(rv), " ", al_tail(rk), ")"));
    } else {
      return nullptr;
    }
  } else if (al_eq(hd, al_sym("vec-tail")) && (alen == int64_t{1})) {
    const auto rv = xal_t21c_sub(al_nth(int64_t{0}, args), vt, tsigs, tenv, nullptr, in_c);
    if ((!al_is_null(rv)) && xal_t21c_modelled_vec_kind_p(al_head(rv))) {
      return al_cons(al_head(rv), al_cat("(aVecTailChecked ", al_tail(rv), ")"));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Infer the vector kind of a simple expression during the standalone safety audit.
// local
[[nodiscard]] AlVal xal_t21c_audit_vec_kind(AlVal e, AlVal vt) {
  if (al_is_sym(e)) {
    return al_get(vt, e);
  } else if (al_is_pair(e) && al_truthy(xal_proper_list_p(e)) && al_is_sym(al_head(e))) {
    const auto h = al_head(e);
    if (al_eq(h, al_sym("i64-vec-make")) ||
      al_eq(h, al_sym("i64-vec-from-list")) ||
      al_eq(h, al_sym("i64-vec-set"))) {
      return al_sym("i64vec");
    } else if (al_eq(h, al_sym("i32-vec-make")) ||
      al_eq(h, al_sym("i32-vec-from-list")) ||
      al_eq(h, al_sym("i32-vec-set")) ||
      al_eq(h, al_sym("i32-vec-add"))) {
      return al_sym("i32vec");
    } else if (al_eq(h, al_sym("u8-vec-make")) ||
      al_eq(h, al_sym("u8-vec-from-list")) ||
      al_eq(h, al_sym("u8-vec-set")) ||
      al_eq(h, al_sym("u8-vec-set-u16")) ||
      al_eq(h, al_sym("u8-vec-set-u32")) ||
      al_eq(h, al_sym("u8-vec-set-u56")) ||
      al_eq(h, al_sym("u8-vec-copy")) ||
      al_eq(h, al_sym("u8-vec-fill"))) {
      return al_sym("u8vec");
    } else if (al_eq(h, al_sym("f32-vec-make")) ||
      al_eq(h, al_sym("f32-vec-from-list")) ||
      al_eq(h, al_sym("f32-vec-set")) ||
      al_eq(h, al_sym("f32-vec-add")) ||
      al_eq(h, al_sym("f32-vec-scale"))) {
      return al_sym("f32vec");
    } else if (al_eq(h, al_sym("f64-vec-make")) ||
      al_eq(h, al_sym("f64-vec-from-list")) ||
      al_eq(h, al_sym("f64-vec-set"))) {
      return al_sym("f64vec");
    } else if (xal_t21c_vecx_op_p(h) && al_is_pair(al_tail(e))) {
      return xal_t21c_audit_vec_kind(al_head(al_tail(e)), vt);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Standalone safety audit for Pillar C vector builtins: fail closed C10 on f64-vec and obvious mismatches.
[[nodiscard]] std::pair<bool, AlVal> xal_t21c_audit_vecx_expr(AlSym hd, AlVal args, AlVal vt, std::string fn_name) {
  const auto k0 = al_if(al_is_pair(args), [&]() { return xal_t21c_audit_vec_kind(al_nth(int64_t{0}, args), vt); }, [&]() { return nullptr; });
  const auto k1 = al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return xal_t21c_audit_vec_kind(al_nth(int64_t{1}, args), vt); }, [&]() { return nullptr; });
  if (al_eq(k0, al_sym("f64vec")) ||
    (al_eq(hd, al_sym("vec-append")) && al_eq(k1, al_sym("f64vec")))) {
    return xal_t21c_c10(fn_name, "f64-vec is an unmodelled float lane");
  } else if (al_eq(hd, al_sym("vec-append")) &&
    (!al_is_null(k0)) &&
    (!al_is_null(k1)) &&
    (!(al_eq(k0, k1)))) {
    return std::pair<bool, AlVal>{nullptr, al_cat("Lean verify error: vec-append family mismatch in ", fn_name, ": ", al_str(k0), " vs ", al_str(k1))};
  } else if (al_eq(hd, al_sym("vec-push")) &&
    al_is_pair(al_tail(args)) &&
    (al_eq(k0, al_sym("i64vec")) ||
      al_eq(k0, al_sym("i32vec")) ||
      al_eq(k0, al_sym("u8vec")) ||
      al_eq(k0, al_sym("f32vec"))) &&
    (al_is_str(al_nth(int64_t{1}, args)) ||
      al_is_null(al_nth(int64_t{1}, args)) ||
      al_eq(al_nth(int64_t{1}, args), true))) {
    return std::pair<bool, AlVal>{nullptr, al_cat("Lean verify error: vec-push element type mismatch in ", fn_name, " for ", al_str(k0))};
  } else {
    return std::pair<bool, AlVal>{true, nullptr};
  }
}

/// Propagate exact constant length for literal-length return checks (xal-expr-exact-vec-len).
[[nodiscard]] AlVal xal_t21c_exact_vec_len(AlSym hd, AlVal args, AlVal vt, AlVal tsigs) {
  const auto alen = xal_proper_list_len(args);
  if (al_eq(hd, al_sym("vec-append")) && (alen == int64_t{2})) {
    const auto la = xal_expr_exact_vec_len(al_nth(int64_t{0}, args), vt, tsigs);
    const auto lb = xal_expr_exact_vec_len(al_nth(int64_t{1}, args), vt, tsigs);
    if ((!al_is_null(la)) && (!al_is_null(lb))) {
      return (la + lb);
    } else {
      return nullptr;
    }
  } else if (al_eq(hd, al_sym("vec-push")) && (alen == int64_t{2})) {
    const auto lv = xal_expr_exact_vec_len(al_nth(int64_t{0}, args), vt, tsigs);
    if (!al_is_null(lv)) {
      return (lv + int64_t{1});
    } else {
      return nullptr;
    }
  } else if (al_eq(hd, al_sym("vec-sub")) && (alen == int64_t{3})) {
    const auto lv = xal_expr_exact_vec_len(al_nth(int64_t{0}, args), vt, tsigs);
    const auto lo = xal_expr_ibound(al_nth(int64_t{1}, args), vt);
    const auto hi = xal_expr_ibound(al_nth(int64_t{2}, args), vt);
    if ((!al_is_null(lv)) &&
      (!al_is_null(al_head(lo))) &&
      al_equal(al_head(lo), al_tail(lo)) &&
      (!al_is_null(al_head(hi))) &&
      al_equal(al_head(hi), al_tail(hi)) &&
      (al_head(lo) >= int64_t{0}) &&
      (al_head(lo) <= al_head(hi)) &&
      (al_head(hi) <= lv)) {
      return (al_head(hi) - al_head(lo));
    } else {
      return nullptr;
    }
  } else if (al_eq(hd, al_sym("vec-take")) && (alen == int64_t{2})) {
    const auto lv = xal_expr_exact_vec_len(al_nth(int64_t{0}, args), vt, tsigs);
    const auto kb = xal_expr_ibound(al_nth(int64_t{1}, args), vt);
    if ((!al_is_null(lv)) &&
      (!al_is_null(al_head(kb))) &&
      al_equal(al_head(kb), al_tail(kb)) &&
      (al_head(kb) >= int64_t{0}) &&
      (al_head(kb) <= lv)) {
      return al_head(kb);
    } else {
      return nullptr;
    }
  } else if (al_eq(hd, al_sym("vec-drop")) && (alen == int64_t{2})) {
    const auto lv = xal_expr_exact_vec_len(al_nth(int64_t{0}, args), vt, tsigs);
    const auto kb = xal_expr_ibound(al_nth(int64_t{1}, args), vt);
    if ((!al_is_null(lv)) &&
      (!al_is_null(al_head(kb))) &&
      al_equal(al_head(kb), al_tail(kb)) &&
      (al_head(kb) >= int64_t{0}) &&
      (al_head(kb) <= lv)) {
      return (lv - al_head(kb));
    } else {
      return nullptr;
    }
  } else if (al_eq(hd, al_sym("vec-tail")) && (alen == int64_t{1})) {
    const auto lv = xal_expr_exact_vec_len(al_nth(int64_t{0}, args), vt, tsigs);
    if ((!al_is_null(lv)) && (lv >= int64_t{1})) {
      return (lv - int64_t{1});
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Compute (min-len . exact-len) for Pillar C vector builtins in xal-vec-known-len-range.
[[nodiscard]] std::pair<AlVal, AlVal> xal_t21c_vec_known_len_range(AlSym hd, AlVal args, AlVal vt) {
  const auto alen = xal_proper_list_len(args);
  if (al_eq(hd, al_sym("vec-append")) && (alen == int64_t{2})) {
    const auto ra = xal_vec_known_len_range(al_nth(int64_t{0}, args), vt);
    const auto rb = xal_vec_known_len_range(al_nth(int64_t{1}, args), vt);
    return std::pair<AlVal, AlVal>{(al_head(ra) + al_head(rb)), al_if(((!al_is_null(al_tail(ra))) && (!al_is_null(al_tail(rb)))), [&]() { return (al_tail(ra) + al_tail(rb)); }, [&]() { return nullptr; })};
  } else if (al_eq(hd, al_sym("vec-push")) && (alen == int64_t{2})) {
    const auto rv = xal_vec_known_len_range(al_nth(int64_t{0}, args), vt);
    return std::pair<AlVal, AlVal>{(al_head(rv) + int64_t{1}), al_if((!al_is_null(al_tail(rv))), [&]() { return (al_tail(rv) + int64_t{1}); }, [&]() { return nullptr; })};
  } else if (al_eq(hd, al_sym("vec-tail")) && (alen == int64_t{1})) {
    const auto rv = xal_vec_known_len_range(al_nth(int64_t{0}, args), vt);
    return std::pair<AlVal, AlVal>{al_if((al_head(rv) >= int64_t{1}), [&]() { return (al_head(rv) - int64_t{1}); }, [&]() { return int64_t{0}; }), al_if(((!al_is_null(al_tail(rv))) && (al_tail(rv) >= int64_t{1})), [&]() { return (al_tail(rv) - int64_t{1}); }, [&]() { return nullptr; })};
  } else {
    return std::pair<AlVal, AlVal>{int64_t{0}, nullptr};
  }
}

