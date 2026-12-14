// [Alien pure view (cpp) | 59 fns, 0 structs | 0 effectful]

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
template <typename C, typename V> inline C al_vec_push(C c, const V& v) {
  using DC = std::decay_t<C>;
  if constexpr (requires { typename DC::value_type; c.size(); c.push_back(std::declval<typename DC::value_type>()); } && !std::is_same_v<DC, std::string>) {
    using E = typename DC::value_type;
    using DV = std::decay_t<V>;
    constexpr std::size_t max_len = std::is_same_v<E, uint8_t> ? 268435456u : ((std::is_same_v<E, int32_t> || std::is_same_v<E, float>) ? 134217724u : 33554432u);
    if constexpr (std::is_same_v<E, uint8_t>) {
      if constexpr (!std::is_integral_v<DV> || std::is_same_v<DV, bool>) throw std::runtime_error("u8-vec: expected integer");
      const int64_t iv = static_cast<int64_t>(v);
      if (iv < 0 || iv > 255) throw std::runtime_error("u8 out of range");
      if (c.size() >= max_len) throw std::out_of_range("vector size limit exceeded");
      c.push_back(static_cast<uint8_t>(iv));
    } else if constexpr (std::is_same_v<E, int32_t>) {
      if constexpr (!std::is_integral_v<DV> || std::is_same_v<DV, bool>) throw std::runtime_error("i32-vec: expected integer");
      const int64_t iv = static_cast<int64_t>(v);
      if (iv < -2147483648LL || iv > 2147483647LL) throw std::runtime_error("i32 out of range");
      if (c.size() >= max_len) throw std::out_of_range("vector size limit exceeded");
      c.push_back(static_cast<int32_t>(iv));
    } else if constexpr (std::is_same_v<E, int64_t>) {
      if constexpr (!std::is_integral_v<DV> || std::is_same_v<DV, bool>) throw std::runtime_error("i64-vec: expected integer");
      if (c.size() >= max_len) throw std::out_of_range("vector size limit exceeded");
      c.push_back(static_cast<int64_t>(v));
    } else if constexpr (std::is_same_v<E, float> || std::is_same_v<E, double>) {
      if constexpr (!std::is_arithmetic_v<DV> || std::is_same_v<DV, bool>) throw std::runtime_error("float-vec: expected number");
      if (c.size() >= max_len) throw std::out_of_range("vector size limit exceeded");
      c.push_back(static_cast<E>(v));
    } else {
      if (c.size() >= max_len) throw std::out_of_range("vector size limit exceeded");
      c.push_back(static_cast<E>(v));
    }
    return c;
  } else { (void)v; throw std::runtime_error("vec-push: expected vector"); }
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
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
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
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline int64_t al_bytes_find_byte(const std::string& s, int64_t start, int64_t b) {
  if (start < 0 || static_cast<std::size_t>(start) >= s.size()) return -1;
  const auto pos = s.find(static_cast<char>(b & 255), static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
template <typename E> inline std::vector<E> al_vec_append(const std::vector<E>& a, const std::vector<E>& b) {
  constexpr std::size_t max_len = std::is_same_v<E, uint8_t> ? 268435456u : ((std::is_same_v<E, int32_t> || std::is_same_v<E, float>) ? 134217724u : 33554432u);
  if (a.size() > max_len || b.size() > max_len - a.size()) throw std::out_of_range("vector size limit exceeded");
  std::vector<E> out; out.reserve(a.size() + b.size());
  out.insert(out.end(), a.begin(), a.end());
  out.insert(out.end(), b.begin(), b.end());
  return out;
}
template <typename E> inline std::vector<E> al_vec_sub(const std::vector<E>& v, int64_t lo, int64_t hi) {
  if (lo < 0 || hi < lo || static_cast<std::size_t>(hi) > v.size()) throw std::out_of_range("Index out of bounds");
  return std::vector<E>(v.begin() + lo, v.begin() + hi);
}
template <typename E> inline std::vector<E> al_vec_take(const std::vector<E>& v, int64_t k) { return al_vec_sub(v, 0, k); }
template <typename E> inline std::vector<E> al_vec_drop(const std::vector<E>& v, int64_t k) { return al_vec_sub(v, k, static_cast<int64_t>(v.size())); }
template <typename E> inline std::vector<E> al_vec_tail(const std::vector<E>& v) { return al_vec_sub(v, 1, static_cast<int64_t>(v.size())); }

[[nodiscard]] AlVal xar_t21_collect_len_vars_loop(auto stk, auto lens, int64_t fuel);
[[nodiscard]] std::pair<bool, int64_t> xar_t21_len_node_ok_p(auto x, auto stbl, auto tpset, int64_t depth, int64_t budget);
[[nodiscard]] AlVal xar_t21_shadow_pat_list(auto ps, auto vmap);
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t21_walk_expr(auto x, auto vmap, auto idx, std::string scope, std::string lang);

/// Recognize an exact non-negative surface length integer literal in 0..1048576.
// local
[[nodiscard]] bool xar_t21_len_lit_p(auto x) {
  return (al_is_int(x) && (!al_is_f64(x)) && (x >= int64_t{0}) && (x <= int64_t{1048576}));
}

/// Recognize a linear length arithmetic operator head (`+`, `-`, or `*`).
// local
[[nodiscard]] bool xar_t21_len_op_p(auto x) {
  return (al_is_sym(x) &&
    (!al_is_null(x)) &&
    (!(al_eq(x, true))) &&
    al_truthy([&]() -> AlVal {
      const auto s = al_string_downcase(al_str(x));
      return (al_equal(s, "+") || al_equal(s, "-") || al_equal(s, "*"));
    }()));
}

/// Syntactic shape check for a compound length slot (`(+ ...)`, `(- ...)`, or `(* ...)`), used during header pre-scan.
[[nodiscard]] bool xar_t21_len_shape_p(auto x) {
  return (al_is_pair(x) &&
    al_truthy(xar_proper_list_p(x)) &&
    xar_t21_len_op_p(al_head(x)) &&
    al_is_pair(al_tail(x)) &&
    al_is_pair(al_tail(al_tail(x))));
}

/// Collect every symbol inside a compound length expression into the length-parameter set `lens`.
[[nodiscard]] AlVal xar_t21_collect_len_vars(auto x, auto lens) {
  return xar_t21_collect_len_vars_loop(al_list(x), lens, int64_t{64});
}

/// Explicit-stack walk recording every variable symbol occurring inside a compound length slot into `lens`.
// local
[[nodiscard]] AlVal xar_t21_collect_len_vars_loop(auto stk, auto lens, int64_t fuel) {
  if (al_is_null(stk) || (fuel <= int64_t{0})) {
    return lens;
  } else {
    const auto cur = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(cur) && (!al_is_null(cur)) && (!(al_eq(cur, true)))) {
      return xar_t21_collect_len_vars_loop(
        rem,
        al_put(lens, al_string_downcase(al_str(cur)), true),
        al_fx_sub(fuel, int64_t{1})
      );
    } else if (al_is_pair(cur) && al_truthy(xar_proper_list_p(cur)) && xar_t21_len_op_p(al_head(cur))) {
      return xar_t21_collect_len_vars_loop(
        xar_push_list_rev(al_tail(cur), rem),
        lens,
        al_fx_sub(fuel, int64_t{1})
      );
    } else {
      return xar_t21_collect_len_vars_loop(rem, lens, al_fx_sub(fuel, int64_t{1}));
    }
  }
}

/// Validate a list of operands of a `(+ ...)` compound length expression within depth/node budgets.
// local
[[nodiscard]] std::pair<bool, int64_t> xar_t21_len_args_ok_p(auto xs, auto stbl, auto tpset, int64_t depth, int64_t budget) {
  if (al_is_null(xs)) {
    return std::pair<bool, int64_t>{true, budget};
  } else {
    const auto r = xar_t21_len_node_ok_p(al_head(xs), stbl, tpset, depth, budget);
    if (al_is_null(al_head(r))) {
      return r;
    } else {
      return xar_t21_len_args_ok_p(al_tail(xs), stbl, tpset, depth, al_tail(r));
    }
  }
}

/// Validate one length AST node against Section 4.1 grammar (`n`, `N`, `(+ ...)`, `(- l1 l2)`, `(* k l)` / `(* l k)`).
// local
[[nodiscard]] std::pair<bool, int64_t> xar_t21_len_node_ok_p(auto x, auto stbl, auto tpset, int64_t depth, int64_t budget) {
  const auto b1 = al_fx_sub(budget, int64_t{1});
  if ((depth > int64_t{8}) || (b1 < int64_t{0})) {
    return std::pair<bool, int64_t>{nullptr, b1};
  } else if (xar_t21_len_lit_p(x)) {
    return std::pair<bool, int64_t>{true, b1};
  } else if (al_truthy(xar_t12_len_var_p(x, stbl, tpset))) {
    return std::pair<bool, int64_t>{true, b1};
  } else if (al_is_pair(x) && al_truthy(xar_proper_list_p(x)) && xar_t21_len_op_p(al_head(x))) {
    const auto op = al_string_downcase(al_str(al_head(x)));
    const auto args = al_tail(x);
    const auto n = xar_proper_list_len(args);
    const auto d1 = al_fx_add(depth, int64_t{1});
    if (al_equal(op, "+") && (n >= int64_t{2}) && (n <= int64_t{8})) {
      return xar_t21_len_args_ok_p(args, stbl, tpset, d1, b1);
    } else if (al_equal(op, "-") && (n == int64_t{2})) {
      return xar_t21_len_args_ok_p(args, stbl, tpset, d1, b1);
    } else if (al_equal(op, "*") && (n == int64_t{2})) {
      const auto a = al_head(args);
      const auto b = al_head(al_tail(args));
      if (xar_t21_len_lit_p(a)) {
        return xar_t21_len_node_ok_p(b, stbl, tpset, d1, al_fx_sub(b1, int64_t{1}));
      } else if (xar_t21_len_lit_p(b)) {
        return xar_t21_len_node_ok_p(a, stbl, tpset, d1, al_fx_sub(b1, int64_t{1}));
      } else {
        return std::pair<bool, int64_t>{nullptr, b1};
      }
    } else {
      return std::pair<bool, int64_t>{nullptr, b1};
    }
  } else {
    return std::pair<bool, int64_t>{nullptr, b1};
  }
}

/// Return true when `x` is a compound linear length expression (`+`/`-`/`*`) valid under `stbl`/`tpset`.
[[nodiscard]] bool xar_t21_compound_len_p(auto x, auto stbl, auto tpset) {
  return (xar_t21_len_shape_p(x) &&
    al_truthy(al_head(xar_t21_len_node_ok_p(x, stbl, tpset, int64_t{0}, int64_t{32}))));
}

/// Print a compound length expression in lowercase canonical S-exp form (`(+ m n)`) for `xar-t12-len-ident`.
[[nodiscard]] std::string xar_t21_len_raw_str(auto x) {
  if (xar_t21_len_lit_p(x)) {
    return al_str(x);
  } else if (al_is_sym(x) && (!al_is_null(x)) && (!(al_eq(x, true)))) {
    return al_string_downcase(al_str(x));
  } else if (al_is_pair(x) && al_truthy(xar_proper_list_p(x))) {
    return al_cat("(", al_string_downcase(al_str(al_head(x))), " ", al_string_join(xar_map_list(al_tail(x), xar_t21_len_raw_str), " "), ")");
  } else {
    return "";
  }
}

/// Check whether byte `b` is an ASCII identifier character inside a printed compound length string.
// local
[[nodiscard]] bool xar_t21_ident_byte_p(int64_t b) {
  return (((b >= int64_t{97}) && (b <= int64_t{122})) ||
    ((b >= int64_t{65}) && (b <= int64_t{90})) ||
    ((b >= int64_t{48}) && (b <= int64_t{57})) ||
    (b == int64_t{95}) ||
    (b == int64_t{45}));
}

/// Advance past one identifier token inside a printed compound length string.
// local
[[nodiscard]] int64_t xar_t21_scan_ident_end(std::string s, int64_t i, int64_t n) {
  if ((i < n) && xar_t21_ident_byte_p(al_at(s, i))) {
    return xar_t21_scan_ident_end(s, al_fx_add(i, int64_t{1}), n);
  } else {
    return i;
  }
}

/// Pascal-case every variable identifier token inside a printed compound length string `(+ m n)` -> `(+ M N)`.
// local
[[nodiscard]] std::string xar_t21_len_ident_loop(std::string s, int64_t i, int64_t n, auto kw, std::vector<std::string> acc) {
  if (i >= n) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto b = al_at(s, i);
    if (((b >= int64_t{97}) && (b <= int64_t{122})) ||
      ((b >= int64_t{65}) && (b <= int64_t{90})) ||
      (b == int64_t{95})) {
      const auto j = xar_t21_scan_ident_end(s, i, n);
      const auto tok = al_sub(s, i, j);
      return xar_t21_len_ident_loop(s, j, n, kw, al_cons(xar_pascal_ident(tok, kw), acc));
    } else {
      return xar_t21_len_ident_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        kw,
        al_cons(al_sub(s, i, al_fx_add(i, int64_t{1})), acc)
      );
    }
  }
}

/// Format a symbolic or compound length string for target provenance comments, keeping compound structure intact.
[[nodiscard]] std::string xar_t21_len_ident(std::string s, auto kw) {
  if ((al_len(s) > int64_t{0}) && (al_at_c<0>(s) == int64_t{40})) {
    return xar_t21_len_ident_loop(s, int64_t{0}, al_len(s), kw, {});
  } else if (al_len(s) == int64_t{0}) {
    return s;
  } else {
    return xar_pascal_ident(s, kw);
  }
}

/// Recognize the six Pillar C vector builtins and return their fixed arity, or -1 for any other head.
// local
[[nodiscard]] int64_t xar_t21_vecop_arity(std::string hn) {
  if (al_equal(hn, "vec-append") ||
    al_equal(hn, "vec-push") ||
    al_equal(hn, "vec-take") ||
    al_equal(hn, "vec-drop")) {
    return int64_t{2};
  } else if (al_equal(hn, "vec-sub")) {
    return int64_t{3};
  } else if (al_equal(hn, "vec-tail")) {
    return int64_t{1};
  } else {
    return int64_t{-1};
  }
}

/// Fast O(N) scan checking whether `forms` mentions any of the six Pillar C vector builtins outside quotes.
// local
[[nodiscard]] bool xar_t21_forms_has_vecop_p(auto stk) {
  if (al_is_null(stk)) {
    return false;
  } else {
    const auto cur = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(cur) && (!al_is_null(cur)) && (!(al_eq(cur, true)))) {
      if (xar_t21_vecop_arity(al_string_downcase(al_str(cur))) > int64_t{0}) {
        return true;
      } else {
        return xar_t21_forms_has_vecop_p(rem);
      }
    } else if (al_is_pair(cur)) {
      if (al_is_sym(al_head(cur)) &&
        (!al_is_null(al_head(cur))) &&
        (al_equal(al_string_downcase(al_str(al_head(cur))), "quote") ||
          al_equal(al_string_downcase(al_str(al_head(cur))), "quasiquote"))) {
        return xar_t21_forms_has_vecop_p(rem);
      } else {
        return xar_t21_forms_has_vecop_p(al_cons(al_head(cur), al_cons(al_tail(cur), rem)));
      }
    } else {
      return xar_t21_forms_has_vecop_p(rem);
    }
  }
}

/// Qualify a lowercased declaration name with the enclosing module scope when inside a `(module ...)` body.
// local
[[nodiscard]] std::string xar_t21_scope_key(std::string scope, std::string nm) {
  if (al_equal(scope, "")) {
    return nm;
  } else {
    return al_cat(scope, "/", nm);
  }
}

/// Look up an indexed key (`"alias/"`, `"ret/"`, `"def/"`) in current module scope first, then top level.
// local
[[nodiscard]] AlVal xar_t21_idx_get(auto idx, std::string pfx, std::string nm, std::string scope) {
  const auto hit = al_if((al_equal(scope, "") || (al_bytes_find_byte(nm, int64_t{0}, int64_t{47}) >= int64_t{0})), [&]() { return nullptr; }, [&]() { return al_get(idx, al_cat(pfx, scope, "/", nm)); });
  if (!al_is_null(hit)) {
    return hit;
  } else {
    return al_get(idx, al_cat(pfx, nm));
  }
}

/// Register struct field accessors (`<skey>-<field> -> fty`) in `idx` for family inference on field reads.
// local
[[nodiscard]] AlVal xar_t21_index_struct_fields(auto fields, std::string skey, auto idx) {
  if (!al_is_pair(fields)) {
    return idx;
  } else {
    const auto [fsym, has_ty, ty] = xar_split_typed_item(al_head(fields));
    const auto fl = al_string_downcase(al_str(fsym));
    const auto i1 = al_if(al_truthy(has_ty), [&]() { return al_put(idx, al_cat("ret/", skey, "-", fl), ty); }, [&]() { return idx; });
    return xar_t21_index_struct_fields(al_tail(fields), skey, i1);
  }
}

/// Index top-level and module declarations (`type` aliases, `def` return types & shadow defs, `struct` fields, `trait` methods).
// local
[[nodiscard]] AlVal xar_t21_build_idx(auto forms, std::string scope, auto idx) {
  if (!al_is_pair(forms)) {
    return idx;
  } else {
    const auto f = al_head(forms);
    const auto rem = al_tail(forms);
    if (!(al_is_pair(f) && al_is_sym(al_head(f)) && (!al_is_null(al_head(f))))) {
      return xar_t21_build_idx(rem, scope, idx);
    } else {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      const auto flen = xar_proper_list_len(f);
      if (al_equal(hn, "module") && (flen >= int64_t{2}) && al_is_sym(al_head(al_tail(f)))) {
        return xar_t21_build_idx(
          rem,
          scope,
          xar_t21_build_idx(
            al_tail(al_tail(f)),
            al_string_downcase(al_str(al_head(al_tail(f)))),
            idx
          )
        );
      } else if (al_equal(hn, "type") && (flen == int64_t{3})) {
        const auto [_ts, traw, _tps] = xar_split_type_hdr(al_head(al_tail(f)));
        return xar_t21_build_idx(
          rem,
          scope,
          al_put(idx, al_cat("alias/", xar_t21_scope_key(scope, al_string_downcase(traw))), al_nth(int64_t{2}, f))
        );
      } else if ((flen >= int64_t{3}) &&
        (al_equal(hn, "def") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "defun-local")) &&
        al_truthy(xar_fn_hdr_p(al_head(al_tail(f))))) {
        const auto [_fs, fraw, _tps] = xar_split_fn_hdr(al_head(al_tail(f)));
        const auto [has_ret, raw_ret, _hc, _cs, _rq, _en, _dc, _bd] = xar_split_defun_parts_ev(al_tail(al_tail(al_tail(f))), nullptr);
        const auto fk = xar_t21_scope_key(scope, al_string_downcase(fraw));
        const auto i1 = al_put(idx, al_cat("def/", fk), true);
        const auto i2 = al_if(al_truthy(has_ret), [&]() { return al_put(i1, al_cat("ret/", fk), raw_ret); }, [&]() { return i1; });
        return xar_t21_build_idx(rem, scope, i2);
      } else if ((al_equal(hn, "struct") || al_equal(hn, "defstruct")) &&
        (flen >= int64_t{2}) &&
        (al_is_sym(al_head(al_tail(f))) ||
          (al_is_pair(al_head(al_tail(f))) && al_is_sym(al_head(al_head(al_tail(f))))))) {
        const auto [_ss, sraw, _tps] = xar_split_type_hdr(al_head(al_tail(f)));
        const auto sk = xar_t21_scope_key(scope, al_string_downcase(sraw));
        return xar_t21_build_idx(rem, scope, xar_t21_index_struct_fields(al_tail(al_tail(f)), sk, idx));
      } else if (al_truthy(xar_impl_form_p(f))) {
        return xar_t21_build_idx(rem, scope, xar_t21_build_idx(xar_impl_members(f), scope, idx));
      } else {
        return xar_t21_build_idx(rem, scope, idx);
      }
    }
  }
}

/// Strip a leading `!` or `&` qualifier sigil from a lowercased type name.
// local
[[nodiscard]] std::string xar_t21_strip_sigil(std::string s) {
  if ((al_len(s) > int64_t{1}) &&
    ((al_at_c<0>(s) == int64_t{33}) || (al_at_c<0>(s) == int64_t{38}))) {
    return al_sub(s, int64_t{1}, al_len(s));
  } else {
    return s;
  }
}

/// Map a bare lowercased type head (after stripping `!`/`&`) to one of the six vector family names, or nil.
// local
[[nodiscard]] AlVal xar_t21_head_to_family(std::string nm) {
  if (al_equal(nm, "vec") || al_equal(nm, "vector")) {
    return "vec";
  } else if (al_equal(nm, "i64-vec") ||
    al_equal(nm, "f64-vec") ||
    al_equal(nm, "f32-vec") ||
    al_equal(nm, "i32-vec") ||
    al_equal(nm, "u8-vec")) {
    return nm;
  } else {
    return nullptr;
  }
}

/// Resolve a raw Alien type expression (following aliases and unwrapping refinements) to one of the six vector families, or nil.
// local
[[nodiscard]] AlVal xar_t21_type_family(auto ty, auto idx, std::string scope, int64_t depth) {
  if (al_is_null(ty) || (depth >= int64_t{8})) {
    return nullptr;
  } else if (al_is_sym(ty) && (!(al_eq(ty, true)))) {
    const auto low = xar_t21_strip_sigil(al_string_downcase(al_str(ty)));
    const auto fam = xar_t21_head_to_family(low);
    if (!al_is_null(fam)) {
      return fam;
    } else {
      const auto al = xar_t21_idx_get(idx, "alias/", low, scope);
      if (!al_is_null(al)) {
        return xar_t21_type_family(al, idx, scope, al_fx_add(depth, int64_t{1}));
      } else {
        return nullptr;
      }
    }
  } else if (al_is_pair(ty) && al_is_sym(al_head(ty)) && (!al_is_null(al_head(ty)))) {
    const auto low = xar_t21_strip_sigil(al_string_downcase(al_str(al_head(ty))));
    const auto fam = xar_t21_head_to_family(low);
    if (!al_is_null(fam)) {
      return fam;
    } else {
      const auto al = xar_t21_idx_get(idx, "alias/", low, scope);
      if (!al_is_null(al)) {
        return xar_t21_type_family(al, idx, scope, al_fx_add(depth, int64_t{1}));
      } else if (al_is_pair(al_tail(ty)) &&
        al_is_pair(al_tail(al_tail(ty))) &&
        al_is_sym(al_head(al_tail(ty))) &&
        al_is_pair(al_head(al_tail(al_tail(ty))))) {
        return xar_t21_type_family(al_head(ty), idx, scope, al_fx_add(depth, int64_t{1}));
      } else {
        return nullptr;
      }
    }
  } else {
    return nullptr;
  }
}

/// Human-readable label for a non-vector or unknown operand type in fail-closed diagnostics.
// local
[[nodiscard]] std::string xar_t21_nonvec_label(auto ty, auto idx, std::string scope, int64_t depth) {
  if (al_is_null(ty) || (depth >= int64_t{8})) {
    return "unknown";
  } else if (al_is_sym(ty) && (!(al_eq(ty, true)))) {
    const auto low = al_string_downcase(al_str(ty));
    if (al_equal(low, "any") || al_equal(low, "val")) {
      return "unknown";
    } else {
      const auto al = xar_t21_idx_get(idx, "alias/", xar_t21_strip_sigil(low), scope);
      if (!al_is_null(al)) {
        return xar_t21_nonvec_label(al, idx, scope, al_fx_add(depth, int64_t{1}));
      } else {
        return low;
      }
    }
  } else if (al_is_pair(ty) && al_is_sym(al_head(ty)) && (!al_is_null(al_head(ty)))) {
    return al_string_downcase(al_str(al_head(ty)));
  } else {
    return "unknown";
  }
}

/// Infer the vector family produced by a built-in vector constructor or vector-preserving builtin head, or nil.
// local
[[nodiscard]] AlVal xar_t21_builtin_ret_ty(std::string hn) {
  if (al_equal(hn, "vec") ||
    al_equal(hn, "__xa_vec_lit") ||
    al_equal(hn, "vec-make") ||
    al_equal(hn, "vec-set") ||
    al_equal(hn, "list->vec") ||
    al_equal(hn, "list-to-vec")) {
    return al_sym("vec");
  } else if (al_equal(hn, "i64-vec-make") ||
    al_equal(hn, "i64-vec-from-list") ||
    al_equal(hn, "i64-vec-set")) {
    return al_sym("i64-vec");
  } else if (al_equal(hn, "f64-vec-make") ||
    al_equal(hn, "f64-vec-from-list") ||
    al_equal(hn, "f64-vec-set") ||
    al_equal(hn, "f64-vec-add") ||
    al_equal(hn, "f64-vec-mul") ||
    al_equal(hn, "f64-vec-scale") ||
    al_equal(hn, "f64-vec-axpy")) {
    return al_sym("f64-vec");
  } else if (al_equal(hn, "f32-vec-make") ||
    al_equal(hn, "f32-vec-from-list") ||
    al_equal(hn, "f32-vec-set") ||
    al_equal(hn, "f32-vec-add") ||
    al_equal(hn, "f32-vec-scale")) {
    return al_sym("f32-vec");
  } else if (al_equal(hn, "i32-vec-make") ||
    al_equal(hn, "i32-vec-from-list") ||
    al_equal(hn, "i32-vec-set") ||
    al_equal(hn, "i32-vec-add")) {
    return al_sym("i32-vec");
  } else if (al_equal(hn, "u8-vec-make") ||
    al_equal(hn, "u8-vec-from-list") ||
    al_equal(hn, "u8-vec-set")) {
    return al_sym("u8-vec");
  } else {
    return nullptr;
  }
}

/// Bind a list of `bind`/`mv-let` variables (possibly typed) into `vmap`.
// local
[[nodiscard]] AlVal xar_t21_bind_vars(auto vs, auto vmap) {
  if (!al_is_pair(vs)) {
    return vmap;
  } else {
    const auto [sym, ht, ty] = xar_split_let_lhs(al_head(vs));
    return xar_t21_bind_vars(
      al_tail(vs),
      al_put(vmap, al_string_downcase(al_str(sym)), al_if(al_truthy(ht), [&]() { return ty; }, [&]() { return nullptr; }))
    );
  }
}

/// Clear pattern-bound symbols from `vmap` (setting them to nil so they shadow outer names cleanly).
// local
[[nodiscard]] AlVal xar_t21_shadow_pat(auto pat, auto vmap) {
  if (al_is_sym(pat) && (!al_is_null(pat)) && (!(al_eq(pat, true)))) {
    const auto s = al_string_downcase(al_str(pat));
    if (al_equal(s, "_") || al_equal(s, "else") || (al_at_c<0>(s) == int64_t{58})) {
      return vmap;
    } else {
      return al_put(vmap, s, nullptr);
    }
  } else if (al_is_pair(pat)) {
    if (al_is_sym(al_head(pat)) &&
      (!al_is_null(al_head(pat))) &&
      al_equal(al_string_downcase(al_str(al_head(pat))), "quote")) {
      return vmap;
    } else {
      return xar_t21_shadow_pat_list(al_tail(pat), vmap);
    }
  } else {
    return vmap;
  }
}

/// Shadow every pattern variable across a sub-pattern list.
// local
[[nodiscard]] AlVal xar_t21_shadow_pat_list(auto ps, auto vmap) {
  if (!al_is_pair(ps)) {
    return vmap;
  } else {
    return xar_t21_shadow_pat_list(al_tail(ps), xar_t21_shadow_pat(al_head(ps), vmap));
  }
}

/// Walk a list of expressions under `vmap`, returning `(values new-exprs inferred-types)`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t21_walk_exprs(auto xs, auto vmap, auto idx, std::string scope, std::string lang, auto acc_e, auto acc_t) {
  if (!al_is_pair(xs)) {
    return std::make_tuple(al_reverse(acc_e), al_reverse(acc_t));
  } else {
    const auto [e, ty] = xar_t21_walk_expr(al_head(xs), vmap, idx, scope, lang);
    return xar_t21_walk_exprs(
      al_tail(xs),
      vmap,
      idx,
      scope,
      lang,
      al_cons(e, acc_e),
      al_cons(ty, acc_t)
    );
  }
}

/// Walk `let` / `let*` / `par-let` bindings, propagating declared or inferred RHS types into `inner`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t21_walk_let(auto bs, auto outer, auto inner, bool star, auto idx, std::string scope, std::string lang, auto acc) {
  if (!al_is_pair(bs)) {
    return std::make_tuple(al_reverse(acc), inner);
  } else {
    const auto b = al_head(bs);
    if (!(al_is_pair(b) && al_is_pair(al_tail(b)))) {
      return xar_t21_walk_let(al_tail(bs), outer, inner, star, idx, scope, lang, al_cons(b, acc));
    } else {
      const auto [sym, ht, dty] = xar_split_let_lhs(al_head(b));
      const auto [e, ity] = xar_t21_walk_expr(
        al_head(al_tail(b)),
        al_if(star, [&]() { return inner; }, [&]() { return outer; }),
        idx,
        scope,
        lang
      );
      const auto ty = al_if(al_truthy(ht), [&]() { return dty; }, [&]() { return ity; });
      return xar_t21_walk_let(
        al_tail(bs),
        outer,
        al_put(inner, al_string_downcase(al_str(sym)), ty),
        star,
        idx,
        scope,
        lang,
        al_cons(al_cons(al_head(b), al_cons(e, al_tail(al_tail(b)))), acc)
      );
    }
  }
}

/// Walk `cond`, `case`, or `match` clauses, respecting pattern binder shadowing in `match`.
// local
[[nodiscard]] AlVal xar_t21_walk_clauses(auto cls, std::string mode, auto vmap, auto idx, std::string scope, std::string lang, auto acc) {
  if (!al_is_pair(cls)) {
    return al_reverse(acc);
  } else {
    const auto c = al_head(cls);
    if (!al_is_pair(c)) {
      return xar_t21_walk_clauses(al_tail(cls), mode, vmap, idx, scope, lang, al_cons(c, acc));
    } else {
      const auto vm1 = al_if(al_equal(mode, "match"), [&]() { return xar_t21_shadow_pat(al_head(c), vmap); }, [&]() { return vmap; });
      const auto [hd, _ht] = [&]() -> std::tuple<AlVal, AlVal> {
        if (al_equal(mode, "cond")) {
          return xar_t21_walk_expr(al_head(c), vmap, idx, scope, lang);
        } else {
          return std::make_tuple(al_head(c), nullptr);
        }
      }();
      const auto [bs, _ts] = xar_t21_walk_exprs(al_tail(c), vm1, idx, scope, lang, nullptr, nullptr);
      return xar_t21_walk_clauses(
        al_tail(cls),
        mode,
        vmap,
        idx,
        scope,
        lang,
        al_cons(al_cons(hd, bs), acc)
      );
    }
  }
}

/// Unwrap a nullable `(? T)` type when passing through `__xar_t18_nonnil`.
// local
[[nodiscard]] AlVal xar_t21_unwrap_opt(auto ty) {
  if (al_is_pair(ty) &&
    al_is_sym(al_head(ty)) &&
    al_equal(al_string_downcase(al_str(al_head(ty))), "?") &&
    al_is_pair(al_tail(ty))) {
    return al_head(al_tail(ty));
  } else {
    return ty;
  }
}

/// Lower an unshadowed Pillar C vector builtin call into `(__xar_t21_vecop op fam args...)`, failing closed when unknown or mismatched.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t21_lower_vecop(std::string hn, auto es, auto ts, auto idx, std::string scope, std::string lang) {
  const auto want = xar_t21_vecop_arity(hn);
  const auto got = xar_proper_list_len(es);
  if (!(got == want)) {
    throw std::runtime_error(al_str(al_cat("render: ", hn, " arity mismatch is not supported in ", lang)));
  } else {
    const auto t0 = al_if(al_is_pair(ts), [&]() { return al_head(ts); }, [&]() { return nullptr; });
    const auto fam0 = xar_t21_type_family(t0, idx, scope, int64_t{0});
    if (al_is_null(fam0)) {
      throw std::runtime_error(al_str(al_cat("render: ", hn, " on ", xar_t21_nonvec_label(t0, idx, scope, int64_t{0}), " is not supported in ", lang)));
    } else if (al_equal(hn, "vec-append")) {
      const auto t1 = al_head(al_tail(ts));
      const auto fam1 = xar_t21_type_family(t1, idx, scope, int64_t{0});
      if (al_is_null(fam1)) {
        throw std::runtime_error(al_str(al_cat("render: vec-append on ", xar_t21_nonvec_label(t1, idx, scope, int64_t{0}), " is not supported in ", lang)));
      } else if (!(al_equal(fam0, fam1))) {
        throw std::runtime_error(al_str(al_cat("render: vec-append on ", fam0, " and ", fam1, " is not supported in ", lang)));
      } else {
        return std::make_tuple(al_cons(al_sym("__xar_t21_vecop"), al_cons(hn, al_cons(fam0, es))), t0);
      }
    } else {
      return std::make_tuple(al_cons(al_sym("__xar_t21_vecop"), al_cons(hn, al_cons(fam0, es))), t0);
    }
  }
}

/// Walk one expression for Pillar C vector builtins, preserving all metadata slots of T15/T18/T18B markers.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t21_walk_expr(auto x, auto vmap, auto idx, std::string scope, std::string lang) {
  if (al_is_null(x)) {
    return std::make_tuple(nullptr, nullptr);
  } else if (al_eq(x, true)) {
    return std::make_tuple(true, al_sym("bool"));
  } else if (al_is_int(x)) {
    return std::make_tuple(x, (al_is_f64(x) ? al_sym("f64") : al_sym("i64")));
  } else if (al_is_str(x)) {
    return std::make_tuple(x, al_sym("str"));
  } else if (al_is_sym(x)) {
    return std::make_tuple(x, al_get(vmap, al_string_downcase(al_str(x))));
  } else if (!(al_is_pair(x) &&
    al_truthy(xar_proper_list_p(x)) &&
    al_is_sym(al_head(x)) &&
    (!al_is_null(al_head(x))))) {
    if (al_is_pair(x)) {
      const auto [es, _ts] = xar_t21_walk_exprs(x, vmap, idx, scope, lang, nullptr, nullptr);
      return std::make_tuple(es, nullptr);
    } else {
      return std::make_tuple(x, nullptr);
    }
  } else {
    const auto hd = al_head(x);
    const auto hn = al_string_downcase(al_str(al_head(x)));
    if (al_equal(hn, "quote") || al_equal(hn, "quasiquote")) {
      return std::make_tuple(x, nullptr);
    } else if (al_equal(hn, "->>") &&
      (!(al_has(vmap, "->>"))) &&
      xar_t21_forms_has_vecop_p(al_list(al_tail(x)))) {
      return xar_t21_walk_expr(xar_desugar_thread(al_tail(x), nullptr), vmap, idx, scope, lang);
    } else if ((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) &&
      al_is_pair(al_tail(x))) {
      const auto [bs, vm2] = xar_t21_walk_let(
        al_head(al_tail(x)),
        vmap,
        vmap,
        al_equal(hn, "let*"),
        idx,
        scope,
        lang,
        nullptr
      );
      const auto [es, ts] = xar_t21_walk_exprs(al_tail(al_tail(x)), vm2, idx, scope, lang, nullptr, nullptr);
      return std::make_tuple(al_cons(hd, al_cons(bs, es)), al_if(al_is_null(ts), [&]() { return nullptr; }, [&]() { return al_head(al_reverse(ts)); }));
    } else if ((al_equal(hn, "bind") || al_equal(hn, "mv-let")) &&
      al_is_pair(al_tail(x)) &&
      al_is_pair(al_tail(al_tail(x)))) {
      const auto [rhs, _rt] = xar_t21_walk_expr(al_nth(int64_t{2}, x), vmap, idx, scope, lang);
      const auto vm2 = xar_t21_bind_vars(al_head(al_tail(x)), vmap);
      const auto [es, ts] = xar_t21_walk_exprs(
        al_tail(al_tail(al_tail(x))),
        vm2,
        idx,
        scope,
        lang,
        nullptr,
        nullptr
      );
      return std::make_tuple(al_cons(hd, al_cons(al_head(al_tail(x)), al_cons(rhs, es))), al_if(al_is_null(ts), [&]() { return nullptr; }, [&]() { return al_head(al_reverse(ts)); }));
    } else if (al_equal(hn, "lambda") && al_is_pair(al_tail(x))) {
      const auto vm2 = xar_t18b_bind_params(al_head(al_tail(x)), vmap);
      const auto [es, _ts] = xar_t21_walk_exprs(al_tail(al_tail(x)), vm2, idx, scope, lang, nullptr, nullptr);
      return std::make_tuple(al_cons(hd, al_cons(al_head(al_tail(x)), es)), nullptr);
    } else if (al_equal(hn, "if") && (xar_proper_list_len(x) >= int64_t{3})) {
      const auto [es, ts] = xar_t21_walk_exprs(al_tail(x), vmap, idx, scope, lang, nullptr, nullptr);
      const auto ft = al_if(al_is_pair(al_tail(ts)), [&]() { return xar_t21_type_family(al_head(al_tail(ts)), idx, scope, int64_t{0}); }, [&]() { return nullptr; });
      const auto fe = al_if(al_is_pair(al_tail(al_tail(ts))), [&]() { return xar_t21_type_family(al_nth(int64_t{2}, ts), idx, scope, int64_t{0}); }, [&]() { return nullptr; });
      const auto rt = al_if(((!al_is_null(ft)) && al_equal(ft, fe)), [&]() { return al_head(al_tail(ts)); }, [&]() { return nullptr; });
      return std::make_tuple(al_cons(hd, es), rt);
    } else if (al_equal(hn, "progn") || al_equal(hn, "with-arena")) {
      const auto [es, ts] = xar_t21_walk_exprs(al_tail(x), vmap, idx, scope, lang, nullptr, nullptr);
      return std::make_tuple(al_cons(hd, es), al_if(al_is_null(ts), [&]() { return nullptr; }, [&]() { return al_head(al_reverse(ts)); }));
    } else if (al_equal(hn, "cond")) {
      return std::make_tuple(al_cons(hd, xar_t21_walk_clauses(al_tail(x), "cond", vmap, idx, scope, lang, nullptr)), nullptr);
    } else if ((al_equal(hn, "case") || al_equal(hn, "match")) && al_is_pair(al_tail(x))) {
      const auto [sc, _st] = xar_t21_walk_expr(al_head(al_tail(x)), vmap, idx, scope, lang);
      return std::make_tuple(al_cons(hd, al_cons(sc, xar_t21_walk_clauses(al_tail(al_tail(x)), hn, vmap, idx, scope, lang, nullptr))), nullptr);
    } else if (al_equal(hn, "__xar_t18_nonnil") && al_is_pair(al_tail(x))) {
      const auto [e2, t2] = xar_t21_walk_expr(al_head(al_tail(x)), vmap, idx, scope, lang);
      return std::make_tuple(al_list(hd, e2), xar_t21_unwrap_opt(t2));
    } else if (al_equal(hn, "__xar_t18_as") && al_is_pair(al_tail(x)) && al_is_pair(al_tail(al_tail(x)))) {
      const auto [e2, _t2] = xar_t21_walk_expr(al_nth(int64_t{2}, x), vmap, idx, scope, lang);
      return std::make_tuple(al_list(hd, al_head(al_tail(x)), e2), al_head(al_tail(x)));
    } else if (al_equal(hn, "__xar_t18b_dyn_pack") ||
      al_equal(hn, "__xar_t18b_dyn_call") ||
      al_equal(hn, "__xar_t15_call") ||
      al_equal(hn, "__xar_t15_generic") ||
      al_equal(hn, "__xar_t18_kind") ||
      al_equal(hn, "__xar_t18_nominal")) {
      if (al_is_pair(al_tail(x))) {
        const auto [es, _ts] = xar_t21_walk_exprs(al_tail(al_tail(x)), vmap, idx, scope, lang, nullptr, nullptr);
        return std::make_tuple(al_cons(hd, al_cons(al_head(al_tail(x)), es)), nullptr);
      } else {
        return std::make_tuple(x, nullptr);
      }
    } else if (al_equal(hn, "__xar_t18_field") && (xar_proper_list_len(x) == int64_t{4})) {
      const auto [e2, _t2] = xar_t21_walk_expr(al_nth(int64_t{2}, x), vmap, idx, scope, lang);
      return std::make_tuple(al_list(hd, al_head(al_tail(x)), e2, al_nth(int64_t{3}, x)), nullptr);
    } else {
      const auto [es, ts] = xar_t21_walk_exprs(al_tail(x), vmap, idx, scope, lang, nullptr, nullptr);
      const auto is_vecop = ((xar_t21_vecop_arity(hn) > int64_t{0}) &&
        (!(al_has(vmap, hn))) &&
        al_is_null(xar_t21_idx_get(idx, "def/", hn, scope)));
      if (al_truthy(is_vecop)) {
        return xar_t21_lower_vecop(hn, es, ts, idx, scope, lang);
      } else {
        const auto bty = al_if(al_has(vmap, hn), [&]() { return nullptr; }, [&]() { return xar_t21_builtin_ret_ty(hn); });
        return std::make_tuple(al_cons(hd, es), [&]() -> AlVal {
          if (!al_is_null(bty)) {
            return bty;
          } else if (al_has(vmap, hn)) {
            return nullptr;
          } else {
            return xar_t21_idx_get(idx, "ret/", hn, scope);
          }
        }());
      }
    }
  }
}

/// Split a `def` tail past optional `-> ret`, `!caps`, and `requires`/`ensures`/`decreases` clauses into `(values pre body)`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t21_split_def_prefix(auto rest, auto acc) {
  if (!al_is_pair(rest)) {
    return std::make_tuple(al_reverse(acc), nullptr);
  } else if (al_is_sym(al_head(rest)) &&
    al_eq(al_head(rest), al_sym("->")) &&
    al_is_pair(al_tail(rest)) &&
    al_is_pair(al_tail(al_tail(rest)))) {
    return xar_t21_split_def_prefix(
      al_tail(al_tail(rest)),
      al_cons(al_head(al_tail(rest)), al_cons(al_head(rest), acc))
    );
  } else if (al_is_pair(al_tail(rest)) &&
    ((al_is_sym(al_head(rest)) &&
        (!al_is_null(al_head(rest))) &&
        (al_len(al_str(al_head(rest))) > int64_t{1}) &&
        (al_at_c<0>(al_str(al_head(rest))) == int64_t{33})) ||
      (al_is_pair(al_head(rest)) &&
        al_is_sym(al_head(al_head(rest))) &&
        (!al_is_null(al_head(al_head(rest)))) &&
        (al_len(al_str(al_head(al_head(rest)))) > int64_t{1}) &&
        (al_at_c<0>(al_str(al_head(al_head(rest)))) == int64_t{33})))) {
    return xar_t21_split_def_prefix(al_tail(rest), al_cons(al_head(rest), acc));
  } else if (al_is_pair(al_tail(rest)) &&
    al_is_pair(al_head(rest)) &&
    al_is_sym(al_head(al_head(rest))) &&
    (!al_is_null(al_head(al_head(rest)))) &&
    al_truthy([&]() -> AlVal {
      const auto ch = al_string_downcase(al_str(al_head(al_head(rest))));
      return (al_equal(ch, "requires") || al_equal(ch, "ensures") || al_equal(ch, "decreases"));
    }())) {
    return xar_t21_split_def_prefix(al_tail(rest), al_cons(al_head(rest), acc));
  } else {
    return std::make_tuple(al_reverse(acc), rest);
  }
}

/// Walk a `def`/`def-`/`defun`/`defun-local` body under its declared parameter types.
// local
[[nodiscard]] AlVal xar_t21_walk_def(auto f, auto idx, std::string scope, std::string lang) {
  const auto params = al_nth(int64_t{2}, f);
  const auto vmap = xar_t18b_bind_params(params, AlMap{});
  const auto rest = al_tail(al_tail(al_tail(f)));
  const auto [pre, body] = xar_t21_split_def_prefix(rest, nullptr);
  const auto [b2, _ts] = xar_t21_walk_exprs(body, vmap, idx, scope, lang, nullptr, nullptr);
  return al_cons(al_head(f), al_cons(al_head(al_tail(f)), al_cons(params, xar_append_fast(pre, b2))));
}

/// Walk top-level and inline-module forms for Pillar C vector builtins.
// local
[[nodiscard]] AlVal xar_t21_walk_forms(auto forms, auto idx, std::string scope, std::string lang, auto acc) {
  if (!al_is_pair(forms)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(forms);
    const auto rem = al_tail(forms);
    if (!(al_is_pair(f) && al_is_sym(al_head(f)) && (!al_is_null(al_head(f))))) {
      const auto [e2, _t] = xar_t21_walk_expr(f, AlMap{}, idx, scope, lang);
      return xar_t21_walk_forms(rem, idx, scope, lang, al_cons(e2, acc));
    } else {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      const auto flen = xar_proper_list_len(f);
      if (al_equal(hn, "module") && (flen >= int64_t{2}) && al_is_sym(al_head(al_tail(f)))) {
        const auto body2 = xar_t21_walk_forms(
          al_tail(al_tail(f)),
          idx,
          al_string_downcase(al_str(al_head(al_tail(f)))),
          lang,
          nullptr
        );
        return xar_t21_walk_forms(
          rem,
          idx,
          scope,
          lang,
          al_cons(al_cons(al_head(f), al_cons(al_head(al_tail(f)), body2)), acc)
        );
      } else if ((flen >= int64_t{3}) &&
        (al_equal(hn, "def") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "defun-local")) &&
        al_truthy(xar_fn_hdr_p(al_head(al_tail(f))))) {
        return xar_t21_walk_forms(
          rem,
          idx,
          scope,
          lang,
          al_cons(xar_t21_walk_def(f, idx, scope, lang), acc)
        );
      } else if (al_truthy(xar_impl_form_p(f))) {
        const auto mems = xar_impl_members(f);
        const auto mems2 = xar_t21_walk_forms(mems, idx, scope, lang, nullptr);
        const auto nf = al_if(al_eq(al_tail(al_tail(f)), mems), [&]() { return al_cons(al_head(f), al_cons(al_head(al_tail(f)), mems2)); }, [&]() { return al_cons(al_head(f), al_cons(al_head(al_tail(f)), al_cons(al_nth(int64_t{2}, f), mems2))); });
        return xar_t21_walk_forms(rem, idx, scope, lang, al_cons(nf, acc));
      } else if (al_equal(hn, "struct") ||
        al_equal(hn, "defstruct") ||
        al_equal(hn, "data") ||
        al_equal(hn, "type") ||
        al_equal(hn, "trait") ||
        al_equal(hn, "import") ||
        al_equal(hn, "export") ||
        al_equal(hn, "defmacro")) {
        return xar_t21_walk_forms(rem, idx, scope, lang, al_cons(f, acc));
      } else {
        const auto [e2, _t] = xar_t21_walk_expr(f, AlMap{}, idx, scope, lang);
        return xar_t21_walk_forms(rem, idx, scope, lang, al_cons(e2, acc));
      }
    }
  }
}

/// Entry point called by `xar-t11-prepare`: lower Pillar C vector builtins with six-family checking and fail-closed diagnostics.
[[nodiscard]] AlVal xar_t21_prepare_vecops(auto forms, std::string lang) {
  if (!xar_t21_forms_has_vecop_p(al_list(forms))) {
    return forms;
  } else {
    const auto idx = xar_t21_build_idx(forms, "", AlMap{});
    return xar_t21_walk_forms(forms, idx, "", lang, nullptr);
  }
}

/// Map `(op, fam)` to the checked Python or Erlang helper function name.
// local
[[nodiscard]] std::string xar_t21_snake_helper(std::string op, std::string fam, bool is_erl) {
  if (al_equal(op, "vec-append")) {
    if (is_erl) {
      if (al_equal(fam, "u8-vec")) {
        return "al_vec_append_u8";
      } else if (al_equal(fam, "i32-vec") || al_equal(fam, "f32-vec")) {
        return "al_vec_append32";
      } else {
        return "al_vec_append";
      }
    } else if (al_equal(fam, "i64-vec")) {
      return "al_i64_vec_append";
    } else if (al_equal(fam, "f64-vec")) {
      return "al_f64_vec_append";
    } else if (al_equal(fam, "f32-vec")) {
      return "al_f32_vec_append";
    } else if (al_equal(fam, "i32-vec")) {
      return "al_i32_vec_append";
    } else if (al_equal(fam, "u8-vec")) {
      return "al_u8_vec_append";
    } else {
      return "al_vec_append";
    }
  } else if (al_equal(op, "vec-push")) {
    if (al_equal(fam, "i64-vec")) {
      return "al_i64_vec_push";
    } else if (al_equal(fam, "f64-vec")) {
      return "al_f64_vec_push";
    } else if (al_equal(fam, "f32-vec")) {
      return "al_f32_vec_push";
    } else if (al_equal(fam, "i32-vec")) {
      return "al_i32_vec_push";
    } else if (al_equal(fam, "u8-vec")) {
      return "al_u8_vec_push";
    } else {
      return "al_vec_push";
    }
  } else if (al_equal(op, "vec-sub")) {
    return "al_vec_sub";
  } else if (al_equal(op, "vec-take")) {
    return "al_vec_take";
  } else if (al_equal(op, "vec-drop")) {
    return "al_vec_drop";
  } else {
    return "al_vec_tail";
  }
}

/// Map `(op, fam)` to the checked Rust helper function name.
// local
[[nodiscard]] std::string xar_t21_rust_helper(std::string op, std::string fam) {
  if (al_equal(op, "vec-append")) {
    if (al_equal(fam, "u8-vec")) {
      return "al_vec_append_u8";
    } else if (al_equal(fam, "i32-vec") || al_equal(fam, "f32-vec")) {
      return "al_vec_append_32";
    } else {
      return "al_vec_append";
    }
  } else if (al_equal(op, "vec-push")) {
    if (al_equal(fam, "i32-vec")) {
      return "al_vec_push_i32";
    } else if (al_equal(fam, "u8-vec")) {
      return "al_vec_push_u8";
    } else if (al_equal(fam, "f32-vec")) {
      return "al_vec_push_f32";
    } else {
      return "al_vec_push";
    }
  } else if (al_equal(op, "vec-sub")) {
    return "al_vec_sub";
  } else if (al_equal(op, "vec-take")) {
    return "al_vec_take";
  } else if (al_equal(op, "vec-drop")) {
    return "al_vec_drop";
  } else {
    return "al_vec_tail";
  }
}

/// Map `(op, fam)` to the checked camelCase helper name for JS/TS, Go, Swift, or Kotlin.
// local
[[nodiscard]] std::string xar_t21_camel_helper(std::string op, std::string fam, std::string lang) {
  if (al_equal(op, "vec-append")) {
    return "alVecAppend";
  } else if (al_equal(op, "vec-push")) {
    if ((al_equal(lang, "js") || al_equal(lang, "ts")) && al_equal(fam, "i64-vec")) {
      return "alVecPushI64";
    } else if ((al_equal(lang, "go") || al_equal(lang, "swift")) && al_equal(fam, "i32-vec")) {
      return "alVecPushI32";
    } else if ((al_equal(lang, "go") || al_equal(lang, "swift")) && al_equal(fam, "u8-vec")) {
      return "alVecPushU8";
    } else if ((al_equal(lang, "go") || al_equal(lang, "swift")) && al_equal(fam, "f32-vec")) {
      return "alVecPushF32";
    } else {
      return "alVecPush";
    }
  } else if (al_equal(op, "vec-sub")) {
    return "alVecSub";
  } else if (al_equal(op, "vec-take")) {
    return "alVecTake";
  } else if (al_equal(op, "vec-drop")) {
    return "alVecDrop";
  } else {
    return "alVecTail";
  }
}

/// Render `(__xar_t21_vecop op fam args...)` for Python, JavaScript, TypeScript, and Rust.
[[nodiscard]] std::string xar_t21_render_pjtr(auto args, auto env, auto stbl, std::string lang) {
  const auto op = al_head(args);
  const auto fam = al_head(al_tail(args));
  const auto vals = xar_render_expr_list(al_tail(al_tail(args)), env, stbl, lang, nullptr);
  if (al_equal(lang, "py")) {
    return al_cat(xar_t21_snake_helper(op, fam, false), "(", al_string_join(vals, ", "), ")");
  } else if (al_equal(lang, "js") || al_equal(lang, "ts")) {
    return al_cat(xar_t21_camel_helper(op, fam, lang), "(", al_string_join(vals, ", "), ")");
  } else {
    const auto fn = xar_t21_rust_helper(op, fam);
    const auto raws = al_tail(al_tail(args));
    const auto a0 = al_if(al_truthy(xar_t21_rust_is_bor_var_p(al_head(raws), stbl)), [&]() { return al_head(vals); }, [&]() { return al_cat("&(", al_head(vals), ")"); });
    if (al_equal(op, "vec-append")) {
      const auto a1 = al_if(al_truthy(xar_t21_rust_is_bor_var_p(al_head(al_tail(raws)), stbl)), [&]() { return al_head(al_tail(vals)); }, [&]() { return al_cat("&(", al_head(al_tail(vals)), ")"); });
      return al_cat(fn, "(", a0, ", ", a1, ")");
    } else if (al_equal(op, "vec-tail")) {
      return al_cat(fn, "(", a0, ")");
    } else {
      return al_cat(fn, "(", a0, ", ", al_string_join(al_tail(vals), ", "), ")");
    }
  }
}

/// Render `(__xar_t21_vecop op fam args...)` for Go.
[[nodiscard]] std::string xar_t21_render_go(auto args, auto env, auto stbl) {
  const auto op = al_head(args);
  const auto fam = al_head(al_tail(args));
  const auto vals = xar_go_render_expr_list(al_tail(al_tail(args)), env, stbl, nullptr);
  return al_cat(xar_t21_camel_helper(op, fam, "go"), "(", al_string_join(vals, ", "), ")");
}

/// Render `(__xar_t21_vecop op fam args...)` for C++20.
[[nodiscard]] std::string xar_t21_render_cpp(auto args, auto env, auto stbl) {
  const auto op = al_head(args);
  const auto vals = xar_cpp_render_expr_list(al_tail(al_tail(args)), env, stbl, nullptr);
  const auto fn = [&]() -> AlVal {
    if (al_equal(op, "vec-append")) {
      return "al_vec_append";
    } else if (al_equal(op, "vec-push")) {
      return "al_vec_push";
    } else if (al_equal(op, "vec-sub")) {
      return "al_vec_sub";
    } else if (al_equal(op, "vec-take")) {
      return "al_vec_take";
    } else if (al_equal(op, "vec-drop")) {
      return "al_vec_drop";
    } else {
      return "al_vec_tail";
    }
  }();
  return al_cat(fn, "(", al_string_join(vals, ", "), ")");
}

/// Render `(__xar_t21_vecop op fam args...)` for Erlang, returning `(values code used)`.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t21_render_erl(auto args, auto env, auto stbl) {
  const auto op = al_head(args);
  const auto fam = al_head(al_tail(args));
  const auto [vals, u1] = xar_erl_expr_list(al_tail(al_tail(args)), env, stbl, nullptr);
  return std::make_tuple(al_cat(xar_t21_snake_helper(op, fam, true), "(", al_string_join(vals, ", "), ")"), u1);
}

/// Render `(__xar_t21_vecop op fam args...)` for Swift.
[[nodiscard]] std::string xar_t21_render_swift(auto args, auto env, auto stbl) {
  const auto op = al_head(args);
  const auto fam = al_head(al_tail(args));
  const auto vals = xar_sw_render_expr_list(al_tail(al_tail(args)), env, stbl, nullptr);
  return al_cat(xar_t21_camel_helper(op, fam, "swift"), "(", al_string_join(vals, ", "), ")");
}

/// Render `(__xar_t21_vecop op fam args...)` for Kotlin.
[[nodiscard]] std::string xar_t21_render_kotlin(auto args, auto env, auto stbl) {
  const auto op = al_head(args);
  const auto fam = al_head(al_tail(args));
  const auto vals = xar_kt_render_expr_list(al_tail(al_tail(args)), env, stbl, nullptr);
  return al_cat(xar_t21_camel_helper(op, fam, "kotlin"), "(", al_string_join(vals, ", "), ")");
}

/// Test whether `body` calls helper `name(` so preludes emit only referenced helpers.
// local
[[nodiscard]] bool xar_t21_uses_p(std::string body, std::string name) {
  return al_truthy(xar_str_contains_p(body, al_cat(name, "(")));
}

/// Emit checked Python prelude helpers for all six vector families used in `body`.
// local
[[nodiscard]] std::string xar_t21_py_prelude(std::string body) {
  const auto u_app = xar_t21_uses_p(body, "al_vec_append");
  const auto u_ai64 = xar_t21_uses_p(body, "al_i64_vec_append");
  const auto u_af64 = xar_t21_uses_p(body, "al_f64_vec_append");
  const auto u_af32 = xar_t21_uses_p(body, "al_f32_vec_append");
  const auto u_ai32 = xar_t21_uses_p(body, "al_i32_vec_append");
  const auto u_au8 = xar_t21_uses_p(body, "al_u8_vec_append");
  const auto u_p = xar_t21_uses_p(body, "al_vec_push");
  const auto u_pi64 = xar_t21_uses_p(body, "al_i64_vec_push");
  const auto u_pf64 = xar_t21_uses_p(body, "al_f64_vec_push");
  const auto u_pf32 = xar_t21_uses_p(body, "al_f32_vec_push");
  const auto u_pi32 = xar_t21_uses_p(body, "al_i32_vec_push");
  const auto u_pu8 = xar_t21_uses_p(body, "al_u8_vec_push");
  const auto u_tk = xar_t21_uses_p(body, "al_vec_take");
  const auto u_dr = xar_t21_uses_p(body, "al_vec_drop");
  const auto u_tl = xar_t21_uses_p(body, "al_vec_tail");
  const auto u_sub = al_or(
    xar_t21_uses_p(body, "al_vec_sub"),
    [&]() -> AlVal {
      return al_or(u_tk, [&]() -> AlVal { return al_or(u_dr, [&]() -> AlVal { return u_tl; }); });
    }
  );
  const auto u_any_app = al_or(
    u_app,
    [&]() -> AlVal {
      return al_or(
        u_ai64,
        [&]() -> AlVal {
          return al_or(
            u_af64,
            [&]() -> AlVal {
              return al_or(u_af32, [&]() -> AlVal { return al_or(u_ai32, [&]() -> AlVal { return u_au8; }); });
            }
          );
        }
      );
    }
  );
  return al_cat(al_if(al_truthy(u_any_app), [&]() { return al_cat("def _al_vec_append_max(a, b, max_len):\n", "    if not isinstance(a, list) or not isinstance(b, list): raise TypeError(\"vec-append: expected vector\")\n", "    if len(a) + len(b) > max_len: raise IndexError(\"vector size limit exceeded\")\n", "    return [*a, *b]\n"); }, [&]() { return ""; }), (al_truthy(u_app) ? "def al_vec_append(a, b): return _al_vec_append_max(a, b, 33554432)\n" : ""), (al_truthy(u_ai64) ? "def al_i64_vec_append(a, b): return _al_vec_append_max(a, b, 33554432)\n" : ""), (al_truthy(u_af64) ? "def al_f64_vec_append(a, b): return _al_vec_append_max(a, b, 33554432)\n" : ""), (al_truthy(u_af32) ? "def al_f32_vec_append(a, b): return _al_vec_append_max(a, b, 134217724)\n" : ""), (al_truthy(u_ai32) ? "def al_i32_vec_append(a, b): return _al_vec_append_max(a, b, 134217724)\n" : ""), (al_truthy(u_au8) ? "def al_u8_vec_append(a, b): return _al_vec_append_max(a, b, 268435456)\n" : ""), al_if(al_truthy(u_p), [&]() { return al_cat("def al_vec_push(v, x):\n", "    if not isinstance(v, list): raise TypeError(\"vec-push: expected vector\")\n", "    if len(v) >= 33554432: raise IndexError(\"vector size limit exceeded\")\n", "    return [*v, x]\n"); }, [&]() { return ""; }), al_if(al_truthy(u_pi64), [&]() { return al_cat("def al_i64_vec_push(v, x):\n", "    if not isinstance(v, list): raise TypeError(\"vec-push: expected i64-vec\")\n", "    if type(x) is not int or x < -(1 << 63) or x > (1 << 63) - 1: raise ValueError(\"i64 out of range\")\n", "    if len(v) >= 33554432: raise IndexError(\"vector size limit exceeded\")\n", "    return [*v, x]\n"); }, [&]() { return ""; }), al_if(al_truthy(u_pf64), [&]() { return al_cat("def al_f64_vec_push(v, x):\n", "    if not isinstance(v, list): raise TypeError(\"vec-push: expected f64-vec\")\n", "    if type(x) not in (int, float): raise TypeError(\"f64-vec: expected number\")\n", "    if len(v) >= 33554432: raise IndexError(\"vector size limit exceeded\")\n", "    return [*v, float(x)]\n"); }, [&]() { return ""; }), al_if(al_truthy(u_pf32), [&]() { return al_cat("def al_f32_vec_push(v, x):\n", "    import math, struct\n", "    if not isinstance(v, list): raise TypeError(\"vec-push: expected f32-vec\")\n", "    if type(x) not in (int, float): raise TypeError(\"f32-vec: expected number\")\n", "    fx = float(x)\n", "    try: fx = struct.unpack(\"f\", struct.pack(\"f\", fx))[0]\n", "    except OverflowError: fx = math.copysign(float(\"inf\"), fx)\n", "    if len(v) >= 134217724: raise IndexError(\"vector size limit exceeded\")\n", "    return [*v, fx]\n"); }, [&]() { return ""; }), al_if(al_truthy(u_pi32), [&]() { return al_cat("def al_i32_vec_push(v, x):\n", "    if not isinstance(v, list): raise TypeError(\"vec-push: expected i32-vec\")\n", "    if type(x) is not int or x < -2147483648 or x > 2147483647: raise ValueError(\"i32 out of range\")\n", "    if len(v) >= 134217724: raise IndexError(\"vector size limit exceeded\")\n", "    return [*v, x]\n"); }, [&]() { return ""; }), al_if(al_truthy(u_pu8), [&]() { return al_cat("def al_u8_vec_push(v, x):\n", "    if not isinstance(v, list): raise TypeError(\"vec-push: expected u8-vec\")\n", "    if type(x) is not int or x < 0 or x > 255: raise ValueError(\"u8 out of range\")\n", "    if len(v) >= 268435456: raise IndexError(\"vector size limit exceeded\")\n", "    return [*v, x]\n"); }, [&]() { return ""; }), al_if(al_truthy(u_sub), [&]() { return al_cat("def al_vec_sub(v, lo, hi):\n", "    if not isinstance(v, list): raise TypeError(\"vec-sub: expected vector\")\n", "    if type(lo) is not int or type(hi) is not int: raise TypeError(\"vec-sub: expected integer bounds\")\n", "    if lo < 0 or hi < lo or hi > len(v): raise IndexError(\"Index out of bounds\")\n", "    return v[lo:hi]\n"); }, [&]() { return ""; }), al_if(al_truthy(u_tk), [&]() { return al_cat("def al_vec_take(v, k):\n", "    if not isinstance(v, list): raise TypeError(\"vec-take: expected vector\")\n", "    if type(k) is not int: raise TypeError(\"vec-take: expected integer\")\n", "    return al_vec_sub(v, 0, k)\n"); }, [&]() { return ""; }), al_if(al_truthy(u_dr), [&]() { return al_cat("def al_vec_drop(v, k):\n", "    if not isinstance(v, list): raise TypeError(\"vec-drop: expected vector\")\n", "    if type(k) is not int: raise TypeError(\"vec-drop: expected integer\")\n", "    return al_vec_sub(v, k, len(v))\n"); }, [&]() { return ""; }), al_if(al_truthy(u_tl), [&]() { return al_cat("def al_vec_tail(v):\n", "    if not isinstance(v, list): raise TypeError(\"vec-tail: expected vector\")\n", "    return al_vec_sub(v, 1, len(v))\n"); }, [&]() { return ""; }));
}

/// Emit checked family-preserving JavaScript or TypeScript prelude helpers for `alVecAppend` / `alVecPush*` / `alVecSub*`.
// local
[[nodiscard]] std::string xar_t21_jsts_prelude(std::string body, bool ts) {
  const auto u_app = xar_t21_uses_p(body, "alVecAppend");
  const auto u_p = xar_t21_uses_p(body, "alVecPush");
  const auto u_pi64 = xar_t21_uses_p(body, "alVecPushI64");
  const auto u_tk = xar_t21_uses_p(body, "alVecTake");
  const auto u_dr = xar_t21_uses_p(body, "alVecDrop");
  const auto u_tl = xar_t21_uses_p(body, "alVecTail");
  const auto u_sub = al_or(
    xar_t21_uses_p(body, "alVecSub"),
    [&]() -> AlVal {
      return al_or(u_tk, [&]() -> AlVal { return al_or(u_dr, [&]() -> AlVal { return u_tl; }); });
    }
  );
  const auto u_max = al_or(u_app, [&]() -> AlVal { return al_or(u_p, [&]() -> AlVal { return u_sub; }); });
  const auto a = (ts ? ": any" : "");
  const auto r = (ts ? ": any" : "");
  return al_cat(al_if(al_truthy(u_max), [&]() { return al_cat("function _alVecMax(v", a, ")", (ts ? ": number" : ""), " {\n", "  if (Array.isArray(v) || v instanceof Float64Array) return 33554432;\n", "  if (v instanceof Float32Array || v instanceof Int32Array) return 134217724;\n", "  if (v instanceof Uint8Array) return 268435456;\n", "  return -1;\n", "}\n"); }, [&]() { return ""; }), al_if(al_truthy(u_app), [&]() { return al_cat(al_if(ts, [&]() { return al_cat("function alVecAppend(a: Readonly<Float64Array>, b: Readonly<Float64Array>): Float64Array;\n", "function alVecAppend(a: Readonly<Float32Array>, b: Readonly<Float32Array>): Float32Array;\n", "function alVecAppend(a: Readonly<Int32Array>, b: Readonly<Int32Array>): Int32Array;\n", "function alVecAppend(a: Readonly<Uint8Array>, b: Readonly<Uint8Array>): Uint8Array;\n", "function alVecAppend<T>(a: readonly T[], b: readonly T[]): T[];\n"); }, [&]() { return ""; }), "function alVecAppend(a", a, ", b", a, ")", r, " {\n", "  const maxLen = _alVecMax(a);\n", "  if (maxLen < 0) throw new TypeError(\"vec-append: expected vector\");\n", "  if (_alVecMax(b) < 0 || a.constructor !== b.constructor) throw new TypeError(\"vec-append: vector family mismatch\");\n", "  if (a.length + b.length > maxLen) throw new RangeError(\"vector size limit exceeded\");\n", "  if (Array.isArray(a)) return [...a, ...b];\n", "  const out = new a.constructor(a.length + b.length);\n", "  out.set(a, 0); out.set(b, a.length); return out;\n", "}\n"); }, [&]() { return ""; }), al_if(al_truthy(u_p), [&]() { return al_cat(al_if(ts, [&]() { return al_cat("function alVecPush(v: Readonly<Float64Array>, x: number | bigint): Float64Array;\n", "function alVecPush(v: Readonly<Float32Array>, x: number | bigint): Float32Array;\n", "function alVecPush(v: Readonly<Int32Array>, x: bigint): Int32Array;\n", "function alVecPush(v: Readonly<Uint8Array>, x: bigint): Uint8Array;\n", "function alVecPush<T>(v: readonly T[], x: T): T[];\n"); }, [&]() { return ""; }), "function alVecPush(v", a, ", x", a, ")", r, " {\n", "  const maxLen = _alVecMax(v);\n", "  if (maxLen < 0) throw new TypeError(\"vec-push: expected vector\");\n", "  if (Array.isArray(v)) {\n", "    if (v.length >= maxLen) throw new RangeError(\"vector size limit exceeded\");\n", "    return [...v, x];\n", "  }\n", "  let elem", (ts ? ": number" : ""), ";\n", "  if (v instanceof Float64Array) {\n", "    if (typeof x !== \"number\" && typeof x !== \"bigint\") throw new TypeError(\"f64-vec: expected number\");\n", "    elem = Number(x);\n", "  } else if (v instanceof Float32Array) {\n", "    if (typeof x !== \"number\" && typeof x !== \"bigint\") throw new TypeError(\"f32-vec: expected number\");\n", "    elem = Math.fround(Number(x));\n", "  } else if (v instanceof Int32Array) {\n", "    if (typeof x !== \"bigint\" || x < -2147483648n || x > 2147483647n) throw new RangeError(\"i32 out of range\");\n", "    elem = Number(x);\n", "  } else {\n", "    if (typeof x !== \"bigint\" || x < 0n || x > 255n) throw new RangeError(\"u8 out of range\");\n", "    elem = Number(x);\n", "  }\n", "  if (v.length >= maxLen) throw new RangeError(\"vector size limit exceeded\");\n", "  const out = new v.constructor(v.length + 1);\n", "  out.set(v, 0); out[v.length] = elem; return out;\n", "}\n"); }, [&]() { return ""; }), al_if(al_truthy(u_pi64), [&]() { return al_cat("function alVecPushI64(v", (ts ? ": readonly bigint[]" : ""), ", x", (ts ? ": bigint" : ""), ")", (ts ? ": bigint[]" : ""), " {\n", "  if (!Array.isArray(v)) throw new TypeError(\"vec-push: expected i64-vec\");\n", "  if (typeof x !== \"bigint\" || x < -9223372036854775808n || x > 9223372036854775807n) throw new RangeError(\"i64 out of range\");\n", "  if (v.length >= 33554432) throw new RangeError(\"vector size limit exceeded\");\n", "  return [...v, x];\n", "}\n"); }, [&]() { return ""; }), al_if(al_truthy(u_sub), [&]() { return al_cat(al_if(ts, [&]() { return al_cat("function alVecSub(v: Readonly<Float64Array>, lo: bigint, hi: bigint): Float64Array;\n", "function alVecSub(v: Readonly<Float32Array>, lo: bigint, hi: bigint): Float32Array;\n", "function alVecSub(v: Readonly<Int32Array>, lo: bigint, hi: bigint): Int32Array;\n", "function alVecSub(v: Readonly<Uint8Array>, lo: bigint, hi: bigint): Uint8Array;\n", "function alVecSub<T>(v: readonly T[], lo: bigint, hi: bigint): T[];\n"); }, [&]() { return ""; }), "function alVecSub(v", a, ", lo", a, ", hi", a, ")", r, " {\n", "  if (_alVecMax(v) < 0) throw new TypeError(\"vec-sub: expected vector\");\n", "  if (typeof lo !== \"bigint\" || typeof hi !== \"bigint\") throw new TypeError(\"index must be an integer\");\n", "  const i = Number(lo), j = Number(hi);\n", "  if (i < 0 || j < i || j > v.length) throw new RangeError(\"Index out of bounds\");\n", "  return Array.isArray(v) ? v.slice(i, j) : new v.constructor(v.subarray(i, j));\n", "}\n"); }, [&]() { return ""; }), al_if(al_truthy(u_tk), [&]() { return al_cat(al_if(ts, [&]() { return al_cat("function alVecTake(v: Readonly<Float64Array>, k: bigint): Float64Array;\n", "function alVecTake(v: Readonly<Float32Array>, k: bigint): Float32Array;\n", "function alVecTake(v: Readonly<Int32Array>, k: bigint): Int32Array;\n", "function alVecTake(v: Readonly<Uint8Array>, k: bigint): Uint8Array;\n", "function alVecTake<T>(v: readonly T[], k: bigint): T[];\n"); }, [&]() { return ""; }), "function alVecTake(v", a, ", k", a, ")", r, " { return alVecSub(v, 0n, k); }\n"); }, [&]() { return ""; }), al_if(al_truthy(u_dr), [&]() { return al_cat(al_if(ts, [&]() { return al_cat("function alVecDrop(v: Readonly<Float64Array>, k: bigint): Float64Array;\n", "function alVecDrop(v: Readonly<Float32Array>, k: bigint): Float32Array;\n", "function alVecDrop(v: Readonly<Int32Array>, k: bigint): Int32Array;\n", "function alVecDrop(v: Readonly<Uint8Array>, k: bigint): Uint8Array;\n", "function alVecDrop<T>(v: readonly T[], k: bigint): T[];\n"); }, [&]() { return ""; }), "function alVecDrop(v", a, ", k", a, ")", r, " {\n", "  if (_alVecMax(v) < 0) throw new TypeError(\"vec-drop: expected vector\");\n", "  return alVecSub(v, k, BigInt(v.length));\n", "}\n"); }, [&]() { return ""; }), al_if(al_truthy(u_tl), [&]() { return al_cat(al_if(ts, [&]() { return al_cat("function alVecTail(v: Readonly<Float64Array>): Float64Array;\n", "function alVecTail(v: Readonly<Float32Array>): Float32Array;\n", "function alVecTail(v: Readonly<Int32Array>): Int32Array;\n", "function alVecTail(v: Readonly<Uint8Array>): Uint8Array;\n", "function alVecTail<T>(v: readonly T[]): T[];\n"); }, [&]() { return ""; }), "function alVecTail(v", a, ")", r, " {\n", "  if (_alVecMax(v) < 0) throw new TypeError(\"vec-tail: expected vector\");\n", "  return alVecSub(v, 1n, BigInt(v.length));\n", "}\n"); }, [&]() { return ""; }));
}

/// Emit checked family-preserving Rust prelude helpers for `al_vec_*` used in `body`.
// local
[[nodiscard]] std::string xar_t21_rust_prelude(std::string body) {
  const auto u_a = xar_t21_uses_p(body, "al_vec_append");
  const auto u_a32 = xar_t21_uses_p(body, "al_vec_append_32");
  const auto u_au8 = xar_t21_uses_p(body, "al_vec_append_u8");
  const auto u_p = xar_t21_uses_p(body, "al_vec_push");
  const auto u_pi32 = xar_t21_uses_p(body, "al_vec_push_i32");
  const auto u_pu8 = xar_t21_uses_p(body, "al_vec_push_u8");
  const auto u_pf32 = xar_t21_uses_p(body, "al_vec_push_f32");
  const auto u_tk = xar_t21_uses_p(body, "al_vec_take");
  const auto u_dr = xar_t21_uses_p(body, "al_vec_drop");
  const auto u_tl = xar_t21_uses_p(body, "al_vec_tail");
  const auto u_sub = al_or(
    xar_t21_uses_p(body, "al_vec_sub"),
    [&]() -> AlVal {
      return al_or(u_tk, [&]() -> AlVal { return al_or(u_dr, [&]() -> AlVal { return u_tl; }); });
    }
  );
  return al_cat(((al_truthy(u_a) || al_truthy(u_a32) || al_truthy(u_au8)) ? "fn _al_vec_append_max<T: Clone>(a: &[T], b: &[T], max_len: usize) -> Vec<T> { if a.len().checked_add(b.len()).map_or(true, |n| n > max_len) { panic!(\"vector size limit exceeded\"); } [a, b].concat() }\n" : ""), (al_truthy(u_a) ? "fn al_vec_append<T: Clone>(a: &[T], b: &[T]) -> Vec<T> { _al_vec_append_max(a, b, 33554432) }\n" : ""), (al_truthy(u_a32) ? "fn al_vec_append_32<T: Clone>(a: &[T], b: &[T]) -> Vec<T> { _al_vec_append_max(a, b, 134217724) }\n" : ""), (al_truthy(u_au8) ? "fn al_vec_append_u8(a: &[u8], b: &[u8]) -> Vec<u8> { _al_vec_append_max(a, b, 268435456) }\n" : ""), (al_truthy(u_p) ? "fn al_vec_push<T: Clone>(v: &[T], x: T) -> Vec<T> { if v.len() >= 33554432 { panic!(\"vector size limit exceeded\"); } let mut out = v.to_vec(); out.push(x); out }\n" : ""), (al_truthy(u_pi32) ? "fn al_vec_push_i32(v: &[i32], x: i64) -> Vec<i32> { let e = i32::try_from(x).expect(\"i32 out of range\"); if v.len() >= 134217724 { panic!(\"vector size limit exceeded\"); } let mut out = v.to_vec(); out.push(e); out }\n" : ""), (al_truthy(u_pu8) ? "fn al_vec_push_u8(v: &[u8], x: i64) -> Vec<u8> { let e = u8::try_from(x).expect(\"u8 out of range\"); if v.len() >= 268435456 { panic!(\"vector size limit exceeded\"); } let mut out = v.to_vec(); out.push(e); out }\n" : ""), (al_truthy(u_pf32) ? "fn al_vec_push_f32(v: &[f32], x: f64) -> Vec<f32> { if v.len() >= 134217724 { panic!(\"vector size limit exceeded\"); } let mut out = v.to_vec(); out.push(x as f32); out }\n" : ""), (al_truthy(u_sub) ? "fn al_vec_sub<T: Clone>(v: &[T], lo: i64, hi: i64) -> Vec<T> { if lo < 0 || hi < lo || (hi as usize) > v.len() { panic!(\"Index out of bounds\"); } v[lo as usize..hi as usize].to_vec() }\n" : ""), (al_truthy(u_tk) ? "fn al_vec_take<T: Clone>(v: &[T], k: i64) -> Vec<T> { al_vec_sub(v, 0, k) }\n" : ""), (al_truthy(u_dr) ? "fn al_vec_drop<T: Clone>(v: &[T], k: i64) -> Vec<T> { al_vec_sub(v, k, v.len() as i64) }\n" : ""), (al_truthy(u_tl) ? "fn al_vec_tail<T: Clone>(v: &[T]) -> Vec<T> { al_vec_sub(v, 1, v.len() as i64) }\n" : ""));
}

/// Dispatch Pillar C prelude emission for Python, JavaScript, TypeScript, and Rust.
[[nodiscard]] std::string xar_t21_pjtr_prelude(std::string body, std::string lang) {
  if (al_equal(lang, "py")) {
    return xar_t21_py_prelude(body);
  } else if (al_equal(lang, "js")) {
    return xar_t21_jsts_prelude(body, false);
  } else if (al_equal(lang, "ts")) {
    return xar_t21_jsts_prelude(body, true);
  } else {
    return xar_t21_rust_prelude(body);
  }
}

/// Emit checked family-preserving Go prelude helpers for `alVecAppend`, `alVecPush*`, and `alVecSub*`.
[[nodiscard]] std::string xar_t21_go_prelude(std::string body) {
  const auto u_app = xar_t21_uses_p(body, "alVecAppend");
  const auto u_p = xar_t21_uses_p(body, "alVecPush");
  const auto u_pi32 = xar_t21_uses_p(body, "alVecPushI32");
  const auto u_pu8 = xar_t21_uses_p(body, "alVecPushU8");
  const auto u_pf32 = xar_t21_uses_p(body, "alVecPushF32");
  const auto u_tk = xar_t21_uses_p(body, "alVecTake");
  const auto u_dr = xar_t21_uses_p(body, "alVecDrop");
  const auto u_tl = xar_t21_uses_p(body, "alVecTail");
  const auto u_sub = al_or(
    xar_t21_uses_p(body, "alVecSub"),
    [&]() -> AlVal {
      return al_or(u_tk, [&]() -> AlVal { return al_or(u_dr, [&]() -> AlVal { return u_tl; }); });
    }
  );
  return al_cat(al_if(al_truthy(u_app), [&]() { return al_cat("func alVecMaxLen[T any](v []T) int {\n", "\tswitch any(v).(type) {\n", "\tcase []uint8:\n\t\treturn 268435456\n", "\tcase []int32, []float32:\n\t\treturn 134217724\n", "\tdefault:\n\t\treturn 33554432\n", "\t}\n}\n", "func alVecAppend[T any](a, b []T) []T {\n", "\tif len(a)+len(b) > alVecMaxLen(a) {\n\t\tpanic(\"vector size limit exceeded\")\n\t}\n", "\tout := make([]T, len(a)+len(b))\n", "\tcopy(out, a)\n\tcopy(out[len(a):], b)\n\treturn out\n}\n"); }, [&]() { return ""; }), al_if(al_truthy(u_p), [&]() { return al_cat("func alVecPush[T any](v []T, x T) []T {\n", "\tif len(v) >= 33554432 {\n\t\tpanic(\"vector size limit exceeded\")\n\t}\n", "\tout := make([]T, len(v)+1)\n", "\tcopy(out, v)\n\tout[len(v)] = x\n\treturn out\n}\n"); }, [&]() { return ""; }), al_if(al_truthy(u_pi32), [&]() { return al_cat("func alVecPushI32(v []int32, x int64) []int32 {\n", "\tif x < -2147483648 || x > 2147483647 {\n\t\tpanic(\"i32 out of range\")\n\t}\n", "\tif len(v) >= 134217724 {\n\t\tpanic(\"vector size limit exceeded\")\n\t}\n", "\tout := make([]int32, len(v)+1)\n", "\tcopy(out, v)\n\tout[len(v)] = int32(x)\n\treturn out\n}\n"); }, [&]() { return ""; }), al_if(al_truthy(u_pu8), [&]() { return al_cat("func alVecPushU8(v []uint8, x int64) []uint8 {\n", "\tif x < 0 || x > 255 {\n\t\tpanic(\"u8 out of range\")\n\t}\n", "\tif len(v) >= 268435456 {\n\t\tpanic(\"vector size limit exceeded\")\n\t}\n", "\tout := make([]uint8, len(v)+1)\n", "\tcopy(out, v)\n\tout[len(v)] = uint8(x)\n\treturn out\n}\n"); }, [&]() { return ""; }), al_if(al_truthy(u_pf32), [&]() { return al_cat("func alVecPushF32(v []float32, x float64) []float32 {\n", "\tif len(v) >= 134217724 {\n\t\tpanic(\"vector size limit exceeded\")\n\t}\n", "\tout := make([]float32, len(v)+1)\n", "\tcopy(out, v)\n\tout[len(v)] = float32(x)\n\treturn out\n}\n"); }, [&]() { return ""; }), al_if(al_truthy(u_sub), [&]() { return al_cat("func alVecSub[T any](v []T, lo, hi int64) []T {\n", "\tif lo < 0 || hi < lo || hi > int64(len(v)) {\n\t\tpanic(\"Index out of bounds\")\n\t}\n", "\tout := make([]T, hi-lo)\n", "\tcopy(out, v[lo:hi])\n\treturn out\n}\n"); }, [&]() { return ""; }), (al_truthy(u_tk) ? "func alVecTake[T any](v []T, k int64) []T { return alVecSub(v, 0, k) }\n" : ""), (al_truthy(u_dr) ? "func alVecDrop[T any](v []T, k int64) []T { return alVecSub(v, k, int64(len(v))) }\n" : ""), (al_truthy(u_tl) ? "func alVecTail[T any](v []T) []T { return alVecSub(v, 1, int64(len(v))) }\n" : ""));
}

/// Checked C++20 `al_vec_push` definition validating six-family lane conversions, types, and max sizes.
[[nodiscard]] std::string xar_t21_cpp_vec_push_def() {
  return al_cat("template <typename C, typename V> inline C al_vec_push(C c, const V& v) {\n", "  using DC = std::decay_t<C>;\n", "  if constexpr (requires { typename DC::value_type; c.size(); c.push_back(std::declval<typename DC::value_type>()); } && !std::is_same_v<DC, std::string>) {\n", "    using E = typename DC::value_type;\n", "    using DV = std::decay_t<V>;\n", "    constexpr std::size_t max_len = std::is_same_v<E, uint8_t> ? 268435456u : ((std::is_same_v<E, int32_t> || std::is_same_v<E, float>) ? 134217724u : 33554432u);\n", "    if constexpr (std::is_same_v<E, uint8_t>) {\n", "      if constexpr (!std::is_integral_v<DV> || std::is_same_v<DV, bool>) throw std::runtime_error(\"u8-vec: expected integer\");\n", "      const int64_t iv = static_cast<int64_t>(v);\n", "      if (iv < 0 || iv > 255) throw std::runtime_error(\"u8 out of range\");\n", "      if (c.size() >= max_len) throw std::out_of_range(\"vector size limit exceeded\");\n", "      c.push_back(static_cast<uint8_t>(iv));\n", "    } else if constexpr (std::is_same_v<E, int32_t>) {\n", "      if constexpr (!std::is_integral_v<DV> || std::is_same_v<DV, bool>) throw std::runtime_error(\"i32-vec: expected integer\");\n", "      const int64_t iv = static_cast<int64_t>(v);\n", "      if (iv < -2147483648LL || iv > 2147483647LL) throw std::runtime_error(\"i32 out of range\");\n", "      if (c.size() >= max_len) throw std::out_of_range(\"vector size limit exceeded\");\n", "      c.push_back(static_cast<int32_t>(iv));\n", "    } else if constexpr (std::is_same_v<E, int64_t>) {\n", "      if constexpr (!std::is_integral_v<DV> || std::is_same_v<DV, bool>) throw std::runtime_error(\"i64-vec: expected integer\");\n", "      if (c.size() >= max_len) throw std::out_of_range(\"vector size limit exceeded\");\n", "      c.push_back(static_cast<int64_t>(v));\n", "    } else if constexpr (std::is_same_v<E, float> || std::is_same_v<E, double>) {\n", "      if constexpr (!std::is_arithmetic_v<DV> || std::is_same_v<DV, bool>) throw std::runtime_error(\"float-vec: expected number\");\n", "      if (c.size() >= max_len) throw std::out_of_range(\"vector size limit exceeded\");\n", "      c.push_back(static_cast<E>(v));\n", "    } else {\n", "      if (c.size() >= max_len) throw std::out_of_range(\"vector size limit exceeded\");\n", "      c.push_back(static_cast<E>(v));\n", "    }\n", "    return c;\n", "  } else { (void)v; throw std::runtime_error(\"vec-push: expected vector\"); }\n", "}\n");
}

/// Emit checked C++20 prelude helpers for `al_vec_append`, `al_vec_sub`, `al_vec_take`, `al_vec_drop`, and `al_vec_tail`.
[[nodiscard]] std::string xar_t21_cpp_prelude(std::string body) {
  const auto u_app = xar_t21_uses_p(body, "al_vec_append");
  const auto u_tk = xar_t21_uses_p(body, "al_vec_take");
  const auto u_dr = xar_t21_uses_p(body, "al_vec_drop");
  const auto u_tl = xar_t21_uses_p(body, "al_vec_tail");
  const auto u_sub = al_or(
    xar_t21_uses_p(body, "al_vec_sub"),
    [&]() -> AlVal {
      return al_or(u_tk, [&]() -> AlVal { return al_or(u_dr, [&]() -> AlVal { return u_tl; }); });
    }
  );
  return al_cat(al_if(al_truthy(u_app), [&]() { return al_cat("template <typename E> inline std::vector<E> al_vec_append(const std::vector<E>& a, const std::vector<E>& b) {\n", "  constexpr std::size_t max_len = std::is_same_v<E, uint8_t> ? 268435456u : ((std::is_same_v<E, int32_t> || std::is_same_v<E, float>) ? 134217724u : 33554432u);\n", "  if (a.size() > max_len || b.size() > max_len - a.size()) throw std::out_of_range(\"vector size limit exceeded\");\n", "  std::vector<E> out; out.reserve(a.size() + b.size());\n", "  out.insert(out.end(), a.begin(), a.end());\n", "  out.insert(out.end(), b.begin(), b.end());\n", "  return out;\n", "}\n"); }, [&]() { return ""; }), al_if(al_truthy(u_sub), [&]() { return al_cat("template <typename E> inline std::vector<E> al_vec_sub(const std::vector<E>& v, int64_t lo, int64_t hi) {\n", "  if (lo < 0 || hi < lo || static_cast<std::size_t>(hi) > v.size()) throw std::out_of_range(\"Index out of bounds\");\n", "  return std::vector<E>(v.begin() + lo, v.begin() + hi);\n", "}\n"); }, [&]() { return ""; }), (al_truthy(u_tk) ? "template <typename E> inline std::vector<E> al_vec_take(const std::vector<E>& v, int64_t k) { return al_vec_sub(v, 0, k); }\n" : ""), (al_truthy(u_dr) ? "template <typename E> inline std::vector<E> al_vec_drop(const std::vector<E>& v, int64_t k) { return al_vec_sub(v, k, static_cast<int64_t>(v.size())); }\n" : ""), (al_truthy(u_tl) ? "template <typename E> inline std::vector<E> al_vec_tail(const std::vector<E>& v) { return al_vec_sub(v, 1, static_cast<int64_t>(v.size())); }\n" : ""));
}

/// Emit checked Erlang prelude helpers for all six vector families used in `body`.
[[nodiscard]] std::string xar_t21_erl_prelude(std::string body) {
  const auto u_a = xar_t21_uses_p(body, "al_vec_append");
  const auto u_a32 = xar_t21_uses_p(body, "al_vec_append32");
  const auto u_au8 = xar_t21_uses_p(body, "al_vec_append_u8");
  const auto u_p = xar_t21_uses_p(body, "al_vec_push");
  const auto u_pi64 = xar_t21_uses_p(body, "al_i64_vec_push");
  const auto u_pi32 = xar_t21_uses_p(body, "al_i32_vec_push");
  const auto u_pu8 = xar_t21_uses_p(body, "al_u8_vec_push");
  const auto u_pf64 = xar_t21_uses_p(body, "al_f64_vec_push");
  const auto u_pf32 = xar_t21_uses_p(body, "al_f32_vec_push");
  const auto u_tk = xar_t21_uses_p(body, "al_vec_take");
  const auto u_dr = xar_t21_uses_p(body, "al_vec_drop");
  const auto u_tl = xar_t21_uses_p(body, "al_vec_tail");
  const auto u_sub = al_or(
    xar_t21_uses_p(body, "al_vec_sub"),
    [&]() -> AlVal {
      return al_or(u_tk, [&]() -> AlVal { return al_or(u_dr, [&]() -> AlVal { return u_tl; }); });
    }
  );
  return al_cat(al_if((al_truthy(u_a) || al_truthy(u_a32) || al_truthy(u_au8)), [&]() { return al_cat("al_vec_append_max({al_vec, A}, {al_vec, B}, Max) when is_list(A), is_list(B) ->\n", "    case length(A) + length(B) =< Max of true -> {al_vec, A ++ B}; false -> erlang:error(badarg) end;\n", "al_vec_append_max(_, _, _) -> erlang:error(badarg).\n\n"); }, [&]() { return ""; }), (al_truthy(u_a) ? "al_vec_append(A, B) -> al_vec_append_max(A, B, 33554432).\n\n" : ""), (al_truthy(u_a32) ? "al_vec_append32(A, B) -> al_vec_append_max(A, B, 134217724).\n\n" : ""), (al_truthy(u_au8) ? "al_vec_append_u8(A, B) -> al_vec_append_max(A, B, 268435456).\n\n" : ""), al_if(al_truthy(u_p), [&]() { return al_cat("al_vec_push({al_vec, V}, X) when is_list(V) ->\n", "    case length(V) < 33554432 of true -> {al_vec, V ++ [X]}; false -> erlang:error(badarg) end;\n", "al_vec_push(_, _) -> erlang:error(badarg).\n\n"); }, [&]() { return ""; }), al_if(al_truthy(u_pi64), [&]() { return al_cat("al_i64_vec_push({al_vec, V}, X) when is_list(V), is_integer(X), X >= -9223372036854775808, X =< 9223372036854775807 ->\n", "    case length(V) < 33554432 of true -> {al_vec, V ++ [X]}; false -> erlang:error(badarg) end;\n", "al_i64_vec_push(_, _) -> erlang:error(badarg).\n\n"); }, [&]() { return ""; }), al_if(al_truthy(u_pi32), [&]() { return al_cat("al_i32_vec_push({al_vec, V}, X) when is_list(V), is_integer(X), X >= -2147483648, X =< 2147483647 ->\n", "    case length(V) < 134217724 of true -> {al_vec, V ++ [X]}; false -> erlang:error(badarg) end;\n", "al_i32_vec_push(_, _) -> erlang:error(badarg).\n\n"); }, [&]() { return ""; }), al_if(al_truthy(u_pu8), [&]() { return al_cat("al_u8_vec_push({al_vec, V}, X) when is_list(V), is_integer(X), X >= 0, X =< 255 ->\n", "    case length(V) < 268435456 of true -> {al_vec, V ++ [X]}; false -> erlang:error(badarg) end;\n", "al_u8_vec_push(_, _) -> erlang:error(badarg).\n\n"); }, [&]() { return ""; }), al_if(al_truthy(u_pf64), [&]() { return al_cat("al_f64_vec_push({al_vec, V}, X) when is_list(V), is_number(X) ->\n", "    case length(V) < 33554432 of true -> {al_vec, V ++ [float(X)]}; false -> erlang:error(badarg) end;\n", "al_f64_vec_push(_, _) -> erlang:error(badarg).\n\n"); }, [&]() { return ""; }), al_if(al_truthy(u_pf32), [&]() { return al_cat("al_f32_vec_push({al_vec, V}, X) when is_list(V), is_number(X) ->\n", "    <<F:32/float>> = <<(float(X)):32/float>>,\n", "    case length(V) < 134217724 of true -> {al_vec, V ++ [F]}; false -> erlang:error(badarg) end;\n", "al_f32_vec_push(_, _) -> erlang:error(badarg).\n\n"); }, [&]() { return ""; }), al_if(al_truthy(u_sub), [&]() { return al_cat("al_vec_sub({al_vec, V}, Lo, Hi) when is_list(V), is_integer(Lo), is_integer(Hi), Lo >= 0, Lo =< Hi ->\n", "    case Hi =< length(V) of true -> {al_vec, lists:sublist(V, Lo + 1, Hi - Lo)}; false -> erlang:error(badarg) end;\n", "al_vec_sub(_, _, _) -> erlang:error(badarg).\n\n"); }, [&]() { return ""; }), al_if(al_truthy(u_tk), [&]() { return al_cat("al_vec_take({al_vec, V}, K) when is_list(V), is_integer(K) -> al_vec_sub({al_vec, V}, 0, K);\n", "al_vec_take(_, _) -> erlang:error(badarg).\n\n"); }, [&]() { return ""; }), al_if(al_truthy(u_dr), [&]() { return al_cat("al_vec_drop({al_vec, V}, K) when is_list(V), is_integer(K) -> al_vec_sub({al_vec, V}, K, length(V));\n", "al_vec_drop(_, _) -> erlang:error(badarg).\n\n"); }, [&]() { return ""; }), al_if(al_truthy(u_tl), [&]() { return al_cat("al_vec_tail({al_vec, V}) when is_list(V) -> al_vec_sub({al_vec, V}, 1, length(V));\n", "al_vec_tail(_) -> erlang:error(badarg).\n\n"); }, [&]() { return ""; }));
}

/// Emit checked family-preserving Swift prelude helpers for `alVecAppend`, `alVecPush*`, and `alVecSub*`.
[[nodiscard]] std::string xar_t21_swift_prelude(std::string body) {
  const auto u_app = xar_t21_uses_p(body, "alVecAppend");
  const auto u_p = xar_t21_uses_p(body, "alVecPush");
  const auto u_pi32 = xar_t21_uses_p(body, "alVecPushI32");
  const auto u_pu8 = xar_t21_uses_p(body, "alVecPushU8");
  const auto u_pf32 = xar_t21_uses_p(body, "alVecPushF32");
  const auto u_tk = xar_t21_uses_p(body, "alVecTake");
  const auto u_dr = xar_t21_uses_p(body, "alVecDrop");
  const auto u_tl = xar_t21_uses_p(body, "alVecTail");
  const auto u_sub = al_or(
    xar_t21_uses_p(body, "alVecSub"),
    [&]() -> AlVal {
      return al_or(u_tk, [&]() -> AlVal { return al_or(u_dr, [&]() -> AlVal { return u_tl; }); });
    }
  );
  const auto code = al_cat(al_if(al_truthy(u_app), [&]() { return al_cat("private func alVecAppend<T>(_ a: [T], _ b: [T]) -> [T] {\n", "    let maxLen = T.self == UInt8.self ? 268435456 : ((T.self == Int32.self || T.self == Float.self) ? 134217724 : 33554432)\n", "    if a.count + b.count > maxLen { fatalError(\"vector size limit exceeded\") }\n", "    return a + b\n}\n"); }, [&]() { return ""; }), al_if(al_truthy(u_p), [&]() { return al_cat("private func alVecPush<T>(_ v: [T], _ x: T) -> [T] {\n", "    if v.count >= 33554432 { fatalError(\"vector size limit exceeded\") }\n", "    return v + [x]\n}\n"); }, [&]() { return ""; }), al_if(al_truthy(u_pi32), [&]() { return al_cat("private func alVecPushI32(_ v: [Int32], _ x: Int64) -> [Int32] {\n", "    guard let e = Int32(exactly: x) else { fatalError(\"i32 out of range\") }\n", "    if v.count >= 134217724 { fatalError(\"vector size limit exceeded\") }\n", "    return v + [e]\n}\n"); }, [&]() { return ""; }), al_if(al_truthy(u_pu8), [&]() { return al_cat("private func alVecPushU8(_ v: [UInt8], _ x: Int64) -> [UInt8] {\n", "    guard let e = UInt8(exactly: x) else { fatalError(\"u8 out of range\") }\n", "    if v.count >= 268435456 { fatalError(\"vector size limit exceeded\") }\n", "    return v + [e]\n}\n"); }, [&]() { return ""; }), al_if(al_truthy(u_pf32), [&]() { return al_cat("private func alVecPushF32(_ v: [Float], _ x: Double) -> [Float] {\n", "    if v.count >= 134217724 { fatalError(\"vector size limit exceeded\") }\n", "    return v + [Float(x)]\n}\n"); }, [&]() { return ""; }), al_if(al_truthy(u_sub), [&]() { return al_cat("private func alVecSub<T>(_ v: [T], _ lo: Int64, _ hi: Int64) -> [T] {\n", "    if lo < 0 || hi < lo || hi > Int64(v.count) { fatalError(\"Index out of bounds\") }\n", "    return Array(v[Int(lo)..<Int(hi)])\n}\n"); }, [&]() { return ""; }), (al_truthy(u_tk) ? "private func alVecTake<T>(_ v: [T], _ k: Int64) -> [T] { alVecSub(v, 0, k) }\n" : ""), (al_truthy(u_dr) ? "private func alVecDrop<T>(_ v: [T], _ k: Int64) -> [T] { alVecSub(v, k, Int64(v.count)) }\n" : ""), (al_truthy(u_tl) ? "private func alVecTail<T>(_ v: [T]) -> [T] { alVecSub(v, 1, Int64(v.count)) }\n" : ""));
  if (al_len(code) == int64_t{0}) {
    return "";
  } else {
    return al_cat(code, "\n");
  }
}

/// Emit Kotlin six-family overloads for `alVecAppend` and `alVecPush`.
// local
[[nodiscard]] std::string xar_t21_kotlin_prelude_ap(bool u_app, bool u_p) {
  return al_cat(al_if(u_app, [&]() { return al_cat("private fun <T> alVecAppend(a: List<T>, b: List<T>): List<T> { if (a.size + b.size > 33554432) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return a + b }\n", "private fun alVecAppend(a: LongArray, b: LongArray): LongArray { if (a.size + b.size > 33554432) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return a + b }\n", "private fun alVecAppend(a: DoubleArray, b: DoubleArray): DoubleArray { if (a.size + b.size > 33554432) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return a + b }\n", "private fun alVecAppend(a: FloatArray, b: FloatArray): FloatArray { if (a.size + b.size > 134217724) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return a + b }\n", "private fun alVecAppend(a: IntArray, b: IntArray): IntArray { if (a.size + b.size > 134217724) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return a + b }\n", "private fun alVecAppend(a: ByteArray, b: ByteArray): ByteArray { if (a.size + b.size > 268435456) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return a + b }\n"); }, [&]() { return ""; }), al_if(u_p, [&]() { return al_cat("private fun <T> alVecPush(v: List<T>, x: T): List<T> { if (v.size >= 33554432) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return v + x }\n", "private fun alVecPush(v: LongArray, x: Long): LongArray { if (v.size >= 33554432) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return v + x }\n", "private fun alVecPush(v: DoubleArray, x: Double): DoubleArray { if (v.size >= 33554432) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return v + x }\n", "private fun alVecPush(v: FloatArray, x: Double): FloatArray { if (v.size >= 134217724) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return v + x.toFloat() }\n", "private fun alVecPush(v: IntArray, x: Long): IntArray { if (x < Int.MIN_VALUE || x > Int.MAX_VALUE) throw IllegalArgumentException(\"i32 out of range\"); if (v.size >= 134217724) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return v + x.toInt() }\n", "private fun alVecPush(v: ByteArray, x: Long): ByteArray { if (x < 0L || x > 255L) throw IllegalArgumentException(\"u8 out of range\"); if (v.size >= 268435456) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return v + x.toByte() }\n"); }, [&]() { return ""; }));
}

/// Emit Kotlin six-family overloads for `alVecSub`, `alVecTake`, `alVecDrop`, and `alVecTail`.
// local
[[nodiscard]] std::string xar_t21_kotlin_prelude_slice(bool u_sub, bool u_tk, bool u_dr, bool u_tl) {
  return al_cat(al_if(u_sub, [&]() { return al_cat("private fun <T> alVecSub(v: List<T>, lo: Long, hi: Long): List<T> { if (lo < 0L || hi < lo || hi > v.size.toLong()) throw IndexOutOfBoundsException(\"Index out of bounds\"); return v.subList(lo.toInt(), hi.toInt()).toList() }\n", "private fun alVecSub(v: LongArray, lo: Long, hi: Long): LongArray { if (lo < 0L || hi < lo || hi > v.size.toLong()) throw IndexOutOfBoundsException(\"Index out of bounds\"); return v.copyOfRange(lo.toInt(), hi.toInt()) }\n", "private fun alVecSub(v: DoubleArray, lo: Long, hi: Long): DoubleArray { if (lo < 0L || hi < lo || hi > v.size.toLong()) throw IndexOutOfBoundsException(\"Index out of bounds\"); return v.copyOfRange(lo.toInt(), hi.toInt()) }\n", "private fun alVecSub(v: FloatArray, lo: Long, hi: Long): FloatArray { if (lo < 0L || hi < lo || hi > v.size.toLong()) throw IndexOutOfBoundsException(\"Index out of bounds\"); return v.copyOfRange(lo.toInt(), hi.toInt()) }\n", "private fun alVecSub(v: IntArray, lo: Long, hi: Long): IntArray { if (lo < 0L || hi < lo || hi > v.size.toLong()) throw IndexOutOfBoundsException(\"Index out of bounds\"); return v.copyOfRange(lo.toInt(), hi.toInt()) }\n", "private fun alVecSub(v: ByteArray, lo: Long, hi: Long): ByteArray { if (lo < 0L || hi < lo || hi > v.size.toLong()) throw IndexOutOfBoundsException(\"Index out of bounds\"); return v.copyOfRange(lo.toInt(), hi.toInt()) }\n"); }, [&]() { return ""; }), al_if(u_tk, [&]() { return al_cat("private fun <T> alVecTake(v: List<T>, k: Long): List<T> = alVecSub(v, 0L, k)\n", "private fun alVecTake(v: LongArray, k: Long): LongArray = alVecSub(v, 0L, k)\n", "private fun alVecTake(v: DoubleArray, k: Long): DoubleArray = alVecSub(v, 0L, k)\n", "private fun alVecTake(v: FloatArray, k: Long): FloatArray = alVecSub(v, 0L, k)\n", "private fun alVecTake(v: IntArray, k: Long): IntArray = alVecSub(v, 0L, k)\n", "private fun alVecTake(v: ByteArray, k: Long): ByteArray = alVecSub(v, 0L, k)\n"); }, [&]() { return ""; }), al_if(u_dr, [&]() { return al_cat("private fun <T> alVecDrop(v: List<T>, k: Long): List<T> = alVecSub(v, k, v.size.toLong())\n", "private fun alVecDrop(v: LongArray, k: Long): LongArray = alVecSub(v, k, v.size.toLong())\n", "private fun alVecDrop(v: DoubleArray, k: Long): DoubleArray = alVecSub(v, k, v.size.toLong())\n", "private fun alVecDrop(v: FloatArray, k: Long): FloatArray = alVecSub(v, k, v.size.toLong())\n", "private fun alVecDrop(v: IntArray, k: Long): IntArray = alVecSub(v, k, v.size.toLong())\n", "private fun alVecDrop(v: ByteArray, k: Long): ByteArray = alVecSub(v, k, v.size.toLong())\n"); }, [&]() { return ""; }), al_if(u_tl, [&]() { return al_cat("private fun <T> alVecTail(v: List<T>): List<T> = alVecSub(v, 1L, v.size.toLong())\n", "private fun alVecTail(v: LongArray): LongArray = alVecSub(v, 1L, v.size.toLong())\n", "private fun alVecTail(v: DoubleArray): DoubleArray = alVecSub(v, 1L, v.size.toLong())\n", "private fun alVecTail(v: FloatArray): FloatArray = alVecSub(v, 1L, v.size.toLong())\n", "private fun alVecTail(v: IntArray): IntArray = alVecSub(v, 1L, v.size.toLong())\n", "private fun alVecTail(v: ByteArray): ByteArray = alVecSub(v, 1L, v.size.toLong())\n"); }, [&]() { return ""; }));
}

/// Emit checked six-family Kotlin prelude helpers referenced by `body`.
[[nodiscard]] std::string xar_t21_kotlin_prelude(std::string body) {
  const auto u_app = xar_t21_uses_p(body, "alVecAppend");
  const auto u_p = xar_t21_uses_p(body, "alVecPush");
  const auto u_tk = xar_t21_uses_p(body, "alVecTake");
  const auto u_dr = xar_t21_uses_p(body, "alVecDrop");
  const auto u_tl = xar_t21_uses_p(body, "alVecTail");
  const auto u_sub = al_or(
    xar_t21_uses_p(body, "alVecSub"),
    [&]() -> AlVal {
      return al_or(u_tk, [&]() -> AlVal { return al_or(u_dr, [&]() -> AlVal { return u_tl; }); });
    }
  );
  const auto code = al_cat(xar_t21_kotlin_prelude_ap(al_truthy(u_app), al_truthy(u_p)), xar_t21_kotlin_prelude_slice(
    al_truthy(u_sub),
    al_truthy(u_tk),
    al_truthy(u_dr),
    al_truthy(u_tl)
  ));
  if (al_len(code) == int64_t{0}) {
    return "";
  } else {
    return al_cat(code, "\n");
  }
}

