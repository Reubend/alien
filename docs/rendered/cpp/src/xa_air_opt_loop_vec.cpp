// [Alien pure view (cpp) | 195 fns, 0 structs | 0 effectful]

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
template <typename T> inline bool al_list_empty(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (requires { x.has_value(); *x; }) return !x.has_value() || al_list_empty(*x);
  else if constexpr (!std::is_same_v<D, std::string> &&
                     requires { typename D::value_type; x.empty(); std::declval<D&>().push_back(std::declval<typename D::value_type>()); }) return x.empty();
  else return al_is_null(x);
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
template <typename A, typename B> inline auto al_shr(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a))) >> (static_cast<uint64_t>(static_cast<int64_t>(b)) & 63ULL);
  } else { (void)a; (void)b; return AlVal{}; }
}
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
template <typename T> inline bool al_is_vec(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (requires { x.size(); x.data(); } && !std::is_same_v<D, std::string>) { (void)x; return true; }
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_vec(*x);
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
template <typename C, typename I> inline auto al_vec_ref(const C& c, const I& i) { return al_at(c, i); }
template <typename C1, typename C2> inline auto al_append(C1 a, const C2& b) {
  if constexpr (requires { a.insert(a.end(), b.begin(), b.end()); }) a.insert(a.end(), b.begin(), b.end());
  else { (void)b; }
  return a;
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
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}

[[nodiscard]] AlVal xa_air_opt_lv_mem_i64_p(int64_t x, auto xs);
[[nodiscard]] AlVal xa_air_opt_lv_pure_insts_p(auto insts, int64_t i, int64_t n);
[[nodiscard]] AlVal xa_air_opt_lv_find_bparam(auto bids, auto h, auto blocks, auto vn);
[[nodiscard]] AlVal xa_air_opt_lv_uniq_edge_arg(auto bids, auto blocks, auto bname, int64_t pidx, auto found);
[[nodiscard]] AlVal xa_air_opt_lv_uniq_refs_arg(auto refs, auto bname, int64_t pidx, auto found);
[[nodiscard]] AlVal xa_air_opt_lv_avx2_names(auto blocks, int64_t b, int64_t nb, auto m);
[[nodiscard]] AlVal xa_air_opt_lv_beq_body(auto vb_nm, auto vh_nm, auto hvars, auto xv, auto msrc, auto vt, auto iv, auto spec, auto fx, auto taken);
[[nodiscard]] AlVal xa_air_opt_lv_find_red_param(auto hps, int64_t k, auto lp, auto iv, auto fx, auto chk61_src);
[[nodiscard]] AlVal xa_air_opt_lv_trap_blk_p(auto bid, auto blocks);
[[nodiscard]] AlVal xa_air_opt_lv_find_val_bits(auto insts, int64_t i, int64_t n, auto vn);
[[nodiscard]] AlVal xa_air_opt_lv_i64_red_body(auto vb_nm, auto vh_nm, auto hvars, auto evars, auto xv, auto msrc, auto vbias, auto iv, auto spec, auto fx, auto taken);
[[nodiscard]] AlVal xa_air_opt_lv_i64_red_exit(auto ve_nm, auto lp, auto hvars, auto evars, auto dps, auto iv, auto spec, auto fx, auto taken);
[[nodiscard]] AlVal xa_air_opt_lv_map_fused(auto op, auto args, auto ety, auto kind, int64_t sc, auto lp, auto iv, auto fx);
[[nodiscard]] AlVal xa_air_opt_lv_map_fused_leaves(auto args, auto ety, auto kind, int64_t sc, auto lp, auto iv, auto fx, auto acc);
[[nodiscard]] AlVal xa_air_opt_lv_fused_bases(auto ls, auto acc);
[[nodiscard]] AlVal xa_air_opt_lv_match_i32_mul(auto a0, auto a1, auto lp, auto iv, auto fx);
[[nodiscard]] AlVal xa_air_opt_lv_match_axpy(auto mul_op, auto b_vec, auto ety, auto kind, int64_t sc, auto add_swap, auto lp, auto iv, auto fx);
[[nodiscard]] AlVal xa_air_opt_lv_find_storex_insts(auto insts, int64_t i, int64_t n, auto bid, auto found);
[[nodiscard]] AlVal xa_air_opt_lv_find_pwf_idx(auto hps, int64_t k, auto attrs);
[[nodiscard]] AlVal xa_air_opt_lv_pwf_store_ok_p(auto sbid, auto dnm, int64_t didx, auto dead, auto lp, auto fx);
[[nodiscard]] AlVal xa_air_opt_lv_store_each_iter_p(auto sbid, auto dead, auto lp, auto fx);
[[nodiscard]] AlVal xa_air_opt_lv_no_bypass_p(auto wl, auto seen, auto sbid, auto lp, auto fx);
[[nodiscard]] AlVal xa_air_opt_lv_succ_ids(auto b, auto fx);
[[nodiscard]] AlVal xa_air_opt_lv_ref_ids(auto refs, auto blkidx, auto acc);
[[nodiscard]] AlVal xa_air_opt_lv_body_safe_map_p(auto bids, auto blocks, auto dead);
[[nodiscard]] AlVal xa_air_opt_lv_slow_blks(auto bids, auto st, auto lp, auto fx, auto acc);
[[nodiscard]] AlVal xa_air_opt_lv_slow_path_p(int64_t b, auto st, auto lp, auto fx);
[[nodiscard]] AlVal xa_air_opt_lv_setter_rt_p(auto cn);
[[nodiscard]] AlVal xa_air_opt_lv_box_insts_p(auto insts, int64_t i, int64_t n);
[[nodiscard]] AlVal xa_air_opt_lv_guarded_preds_p(auto ps, auto bn, auto st, auto lp, auto fx);
[[nodiscard]] AlVal xa_air_opt_lv_slow_guard_p(auto c, auto st, auto fx);
[[nodiscard]] AlVal xa_air_opt_lv_probe_of_p(auto w, auto dst, auto fx);
[[nodiscard]] AlVal xa_air_opt_lv_safe_map_insts_p(auto insts, int64_t i, int64_t n);
[[nodiscard]] AlVal xa_air_opt_lv_expr_vecs(auto expr);
[[nodiscard]] AlVal xa_air_opt_lv_mmt_bases(auto vs, auto acc);
[[nodiscard]] AlVal xa_air_opt_lv_map_sc_val(auto ety, auto expr, auto lp, auto fx, auto am, auto conds, auto ms);
[[nodiscard]] AlVal xa_air_opt_lv_emit_map_build(auto fn, auto fx, auto lp, auto iv, auto spec, auto dk, auto pr, auto mdst, auto msrcs, auto conds, auto ms);
[[nodiscard]] AlVal xa_air_opt_lv_map_wide(auto spec);
[[nodiscard]] AlVal xa_air_opt_lv_emit_map_dual(auto fn, auto fx, auto lp, auto iv, auto spec, auto dk, auto pr, auto mdst, auto msrcs, auto conds, auto ms);
[[nodiscard]] AlVal xa_air_opt_lv_emit_map_w2(auto fn, auto fx, auto lp, auto iv, auto spec, auto dk, auto pr, auto mdst, auto msrcs, auto conds, auto ms);
[[nodiscard]] AlVal xa_air_opt_lv_fused_broadcasts(auto ls, auto vty, auto lp, auto fx, auto am, auto conds, auto ms, auto acc);
[[nodiscard]] AlVal xa_air_opt_lv_map_body(auto vb_nm, auto vh_nm, auto hvars, auto evars, auto xv, auto mdst, auto msrcs, auto vsc, auto v32k, auto ovf_k, auto iv, auto spec, auto vty, auto fx, auto taken);
[[nodiscard]] AlVal xa_air_opt_lv_find_i32_sd_param(auto hps, int64_t k, int64_t nl, auto lp, auto iv, auto fx);
[[nodiscard]] AlVal xa_air_opt_lv_i32_sd_body(auto vb_nm, auto vh_nm, auto hvars, auto evars, auto xv, auto msa, auto msb, auto vk, auto iv, auto dot_p, auto fx, auto taken);
[[nodiscard]] AlVal xa_air_opt_lv_i32_sd_exit(auto ve_nm, auto lp, auto dps, auto spec, auto fx, auto taken);
[[nodiscard]] AlVal xa_air_opt_lv_find_latch_param(auto hps, int64_t k, auto vn, auto lp);
[[nodiscard]] AlVal xa_air_opt_lv_match_i64_mm_chk61(auto tblk, auto lp, auto iv, auto fx);
[[nodiscard]] AlVal xa_air_opt_lv_int_mm_body(auto vb_nm, auto vh_nm, auto hvars, auto evars, auto xv, auto msrc, auto vbias, auto iv, auto spec, auto vty, int64_t lanes, auto fx, auto taken);
[[nodiscard]] AlVal xa_air_opt_lv_int_mm_exit(auto ve_nm, auto lp, auto dps, auto spec, auto vty, auto fx, auto taken);
[[nodiscard]] AlVal xa_air_opt_lv_match_flt_mm_3b(auto tblk, auto lp, auto iv, auto fx);
[[nodiscard]] AlVal xa_air_opt_lv_fmm_cache_p(int64_t cidx, int64_t aidx, auto f_is_a, auto t_as, auto f_as, auto lp, auto iv, auto fx);
[[nodiscard]] AlVal xa_air_opt_lv_fmm_rebox_p(auto cnm, auto anm, auto iv, auto fx);
[[nodiscard]] AlVal xa_air_opt_lv_ret_blk_p(auto bid, auto cv, auto blocks);
[[nodiscard]] AlVal xa_air_opt_lv_box_blk_p(auto bid, auto anm, auto blocks);
[[nodiscard]] AlVal xa_air_opt_lv_var_uses(auto blocks, int64_t b, int64_t nb, auto cv, int64_t acc);
[[nodiscard]] AlVal xa_air_opt_lv_inst_uses(auto insts, int64_t i, int64_t n, auto cv, int64_t acc);
[[nodiscard]] AlVal xa_air_opt_lv_term_uses(auto as, auto cv, int64_t acc);
[[nodiscard]] AlVal xa_air_opt_lv_flat_uses(auto as, auto cv, int64_t acc);
[[nodiscard]] AlVal xa_air_opt_lv_flt_mm_body(auto vb_nm, auto vh_nm, auto hvars, auto evars, auto xv, auto smap, auto iv, auto spec, auto vty, int64_t lanes, auto fx, auto taken);
[[nodiscard]] AlVal xa_air_opt_lv_flt_mm_exit(auto ve_nm, auto lp, auto dps, auto spec, auto vty, auto fx, auto taken);
[[nodiscard]] AlVal xa_air_opt_lv_fmm_cz_all(auto rfs, auto acc, auto ms, auto fx);
[[nodiscard]] AlVal xa_air_opt_lv_mmt_ref_p(auto refs, auto jn);
[[nodiscard]] AlVal xa_air_opt_lv_mmt_fwd_ok_p(auto ta, auto jn, auto lp, auto fx);
[[nodiscard]] AlVal xa_air_opt_lv_mmt_flt_node(auto vop, auto args, auto ety, auto kind, int64_t sc, int64_t d, auto lp, auto iv, auto fx);
[[nodiscard]] AlVal xa_air_opt_lv_mmt_leaves(auto node, auto k, auto acc);
[[nodiscard]] AlVal xa_air_opt_lv_mmt_leaves_stk(auto stk, auto k, auto acc);
[[nodiscard]] AlVal xa_air_opt_lv_mmt_expr(auto val, auto ety, auto kind, int64_t sc, auto lp, auto iv, auto fx);
[[nodiscard]] AlVal xa_air_opt_lv_mmt_emit_mm(auto node, auto vty, auto msrcs, auto vscs, auto off, auto ms, auto fx);
[[nodiscard]] AlVal xa_air_opt_lv_emit_mmt_build(auto fn, auto fx, auto lp, auto iv, auto spec, auto dk, auto pr, auto mdst, auto msrcs, auto conds, auto ms);
[[nodiscard]] AlVal xa_air_opt_lv_refs_in_or_trap_p(auto refs, auto body, auto blocks, auto blkidx);
[[nodiscard]] AlVal xa_air_opt_lv_done_vhs(auto done, auto vhs);
[[nodiscard]] AlVal xa_air_opt_lv_st_fmm(auto name, auto win, auto exit);
[[nodiscard]] AlVal xa_air_opt_lv_st_fn(auto name, auto body, auto back);
[[nodiscard]] AlVal xa_air_opt_lv_st_sar_ovf_ok_p();
[[nodiscard]] AlVal xa_air_opt_lv_st_vsum_dom_ok_p();
[[nodiscard]] AlVal xa_air_opt_loop_idx_sar_u_base(auto a, auto iv, auto fx);
[[nodiscard]] AlVal xa_air_opt_loop_lin_sar_u(auto x, auto iv, auto fx);
[[nodiscard]] AlVal xa_air_s3_collect_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto def_m);
[[nodiscard]] AlVal xa_air_s3_uw_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto uw_m, auto valtbl);
[[nodiscard]] AlVal xa_air_s3_uw_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto uw_m, auto valtbl);
[[nodiscard]] AlVal xa_air_opt_lv_fr_tree_op(auto op, int64_t delta, auto lp, auto iv, auto fx, int64_t d);
[[nodiscard]] AlVal xa_air_opt_lv_fr_find_a(auto want, auto d1, auto used);

/// True when indexed memory op scale `isc` and index `idx` access unit-strided lane `u` of stride `sc`: either
/// untagged IV `u` with scale `sc`, or (for 8-byte lanes on a tagged IV) raw tagged bits `X` with scale 1.
[[nodiscard]] AlVal xa_air_opt_lv_idx_ok_p(auto idx, auto isc, int64_t sc, auto iv, auto fx) {
  return al_or(
    al_and(
      al_equal(isc, sc),
      [&]() -> AlVal {
        return xa_air_opt_loop_u_p(idx, al_at_c<1>(iv), al_at_c<2>(iv), fx);
      }
    ),
    [&]() -> AlVal {
      return al_and(
        (sc == int64_t{8}),
        [&]() -> AlVal {
          return al_and(
            al_at_c<2>(iv),
            [&]() -> AlVal {
              return al_and(
                al_equal(isc, int64_t{1}),
                [&]() -> AlVal {
                  return xa_air_opt_loop_x_p(idx, al_at_c<1>(iv), true, fx);
                }
              );
            }
          );
        }
      );
    }
  );
}

/// True when `op` is a `l.loadx` reading a contiguous unit-indexed element of type `ety`, scale `sc`, offset `off`
/// from an invariant vector/string with kind `kind`, using the loop's IV. Returns the base operand or nil.
[[nodiscard]] AlVal xa_air_opt_lv_loadx_base(auto ins, auto ety, int64_t sc, int64_t off, auto kind, auto lp, auto iv, auto fx) {
  const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
  const auto args = xa_air_inst_args(ins);
  if (al_equal(op, "l.loadx") &&
    (xa_list_len(args) == int64_t{5}) &&
    al_is_pair(al_nth(int64_t{0}, args)) &&
    al_eq(al_head(al_nth(int64_t{0}, args)), al_sym("imm-type")) &&
    al_equal(al_str(al_nth(int64_t{1}, al_nth(int64_t{0}, args))), ety) &&
    al_equal(xa_air_opt_loop_imm(al_nth(int64_t{4}, args)), off) &&
    al_truthy(xa_air_opt_lv_idx_ok_p(
      al_nth(int64_t{2}, args),
      xa_air_opt_loop_imm(al_nth(int64_t{3}, args)),
      sc,
      iv,
      fx
    )) &&
    al_truthy(xa_air_opt_licm_var_p(al_nth(int64_t{1}, args))) &&
    al_truthy(xa_air_opt_loop_kind_p(
      xa_air_opt_licm_facts_of(al_nth(int64_t{1}, al_nth(int64_t{1}, args)), al_at_c<2>(fx)),
      kind
    )) &&
    al_truthy(xa_air_opt_loop_inv_p(al_nth(int64_t{1}, args), lp, fx))) {
    return al_nth(int64_t{1}, args);
  } else {
    return nullptr;
  }
}

/// True when operand `a` is `(l.loadx ...)` matching `xa-air-opt-lv-loadx-base`; returns base operand or nil.
[[nodiscard]] AlVal xa_air_opt_lv_loadx_op(auto a, auto ety, int64_t sc, int64_t off, auto kind, auto lp, auto iv, auto fx) {
  const auto ins = al_if(al_truthy(xa_air_opt_licm_var_p(a)), [&]() { return xa_air_opt_loop_def(al_nth(int64_t{1}, a), fx); }, [&]() { return nullptr; });
  if (al_is_null(ins)) {
    return nullptr;
  } else {
    return xa_air_opt_lv_loadx_base(ins, ety, sc, off, kind, lp, iv, fx);
  }
}

/// True when `a` is an `i64` zero-extension of a contiguous `i8` load from `kind` at offset `off`: returns (base .
/// nil) for untagged `(l.zext i64 b)` or (base . t) for tagged `(l.shl (l.zext i64 b) 3)`, else nil.
[[nodiscard]] AlVal xa_air_opt_lv_byte_op(auto a, auto kind, int64_t off, auto lp, auto iv, auto fx) {
  const auto op = xa_air_opt_loop_def_op(a, fx);
  const auto args = xa_air_opt_loop_def_args(a, fx);
  if (al_equal(op, "l.zext") && (xa_list_len(args) == int64_t{2})) {
    const auto b = xa_air_opt_lv_loadx_op(
      al_nth(int64_t{1}, args),
      "i8",
      int64_t{1},
      off,
      kind,
      lp,
      iv,
      fx
    );
    if (al_is_null(b)) {
      return nullptr;
    } else {
      return al_cons(b, nullptr);
    }
  } else if (al_equal(op, "l.shl") &&
    (xa_list_len(args) == int64_t{2}) &&
    al_equal(xa_air_opt_loop_imm(al_nth(int64_t{1}, args)), int64_t{3})) {
    const auto z = al_nth(int64_t{0}, args);
    const auto za = al_if(al_equal(xa_air_opt_loop_def_op(z, fx), "l.zext"), [&]() { return xa_air_opt_loop_def_args(z, fx); }, [&]() { return nullptr; });
    const auto b = al_if((al_is_pair(za) && (xa_list_len(za) == int64_t{2})), [&]() { return xa_air_opt_lv_loadx_op(al_nth(int64_t{1}, za), "i8", int64_t{1}, off, kind, lp, iv, fx); }, [&]() { return nullptr; });
    if (al_is_null(b)) {
      return nullptr;
    } else {
      return al_cons(b, true);
    }
  } else {
    return nullptr;
  }
}

/// Checks that every header parameter of `lp` other than `pidx` and the allowed varying indices `ok-idxs` is loop
/// invariant (passed back unchanged by the latch).
[[nodiscard]] AlVal xa_air_opt_lv_other_inv_p(auto hps, int64_t k, auto pidx, auto ok_idxs, auto lp, auto fx) {
  if (al_is_null(hps)) {
    return true;
  } else if ((k == pidx) ||
    al_truthy(xa_air_opt_lv_mem_i64_p(k, ok_idxs)) ||
    al_equal(al_nth(k, al_at_c<6>(lp)), al_list(al_sym("var"), al_nth(int64_t{0}, al_head(hps))))) {
    return xa_air_opt_lv_other_inv_p(al_tail(hps), al_fx_add(k, int64_t{1}), pidx, ok_idxs, lp, fx);
  } else {
    return nullptr;
  }
}

/// True when integer `x` appears in list `xs`.
[[nodiscard]] AlVal xa_air_opt_lv_mem_i64_p(int64_t x, auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (x == al_head(xs)) {
    return true;
  } else {
    return xa_air_opt_lv_mem_i64_p(x, al_tail(xs));
  }
}

/// Replaces element at index `idx` of list `xs` with `val`.
[[nodiscard]] AlVal xa_air_opt_lv_set_nth(auto xs, int64_t idx, auto val, int64_t k, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_lv_set_nth(
      al_tail(xs),
      idx,
      val,
      al_fx_add(k, int64_t{1}),
      al_cons(al_if((k == idx), [&]() { return val; }, [&]() { return al_head(xs); }), acc)
    );
  }
}

/// True when `op` is a pure integer/unsigned/float comparison producing `b1`.
[[nodiscard]] AlVal xa_air_opt_lv_cmp_op_p(auto op) {
  return (al_equal(op, "l.eq") ||
    al_equal(op, "l.ne") ||
    al_equal(op, "l.lt") ||
    al_equal(op, "l.le") ||
    al_equal(op, "l.gt") ||
    al_equal(op, "l.ge") ||
    al_equal(op, "l.ult") ||
    al_equal(op, "l.ule") ||
    al_equal(op, "l.ugt") ||
    al_equal(op, "l.uge") ||
    al_equal(op, "l.fcmp"));
}

/// True when a block contains no calls, allocs, stores, or region/sync ops (pure reads/ALU/comparisons only).
[[nodiscard]] AlVal xa_air_opt_lv_pure_blk_p(auto blk) {
  return xa_air_opt_lv_pure_insts_p(
    xa_air_blk_insts(blk),
    int64_t{0},
    al_len(xa_air_blk_insts(blk))
  );
}

/// Tail-recursive instruction scan for xa-air-opt-lv-pure-blk-p.
[[nodiscard]] AlVal xa_air_opt_lv_pure_insts_p(auto insts, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else {
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(al_vec_ref(insts, i)));
    if (al_eq(xa_air_opt_licm_op_class(op), al_sym("pure")) ||
      al_truthy(xa_air_opt_lv_cmp_op_p(op)) ||
      al_equal(op, "l.load") ||
      al_equal(op, "l.loadx") ||
      al_equal(op, "l.mul.ovf")) {
      return xa_air_opt_lv_pure_insts_p(insts, al_fx_add(i, int64_t{1}), n);
    } else {
      return nullptr;
    }
  }
}

/// True when every non-cold block in `bids` is pure (no calls, allocs, stores, or region/sync ops).
[[nodiscard]] AlVal xa_air_opt_lv_noncold_pure_p(auto bids, auto blocks) {
  if (al_is_null(bids)) {
    return true;
  } else {
    const auto blk = al_vec_ref(blocks, al_head(bids));
    if (al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold")) ||
      al_truthy(xa_air_opt_lv_pure_blk_p(blk))) {
      return xa_air_opt_lv_noncold_pure_p(al_tail(bids), blocks);
    } else {
      return nullptr;
    }
  }
}

/// Counts `l.loadx` and `l.storex` instructions in `blk`: returns `(nloads . nstores)`.
[[nodiscard]] AlVal xa_air_opt_lv_mem_counts(auto insts, int64_t i, int64_t n, int64_t nl, int64_t ns) {
  if (i >= n) {
    return al_cons(nl, ns);
  } else {
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(al_vec_ref(insts, i)));
    return xa_air_opt_lv_mem_counts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      al_if(al_equal(op, "l.loadx"), [&]() { return al_fx_add(nl, int64_t{1}); }, [&]() { return nl; }),
      al_if(al_equal(op, "l.storex"), [&]() { return al_fx_add(ns, int64_t{1}); }, [&]() { return ns; })
    );
  }
}

/// Builds the common vector loop header block `vhdr`: params copied from `H` (plus `extra-ps`), tests `X <= lim_v`,
/// branches to `vbody` or `exit-ref`. Returns `(vhdr-blk vhdr-name h-vars extra-vars xv taken)`.
[[nodiscard]] AlVal xa_air_opt_lv_mk_vhdr(auto lp, auto iv, auto fx, auto lim_v, auto extra_ps, auto vbody_name, auto exit_ref_fn, auto taken) {
  const auto hps = xa_air_blk_params(al_vec_ref(al_at_c<0>(fx), al_at_c<0>(lp)));
  const auto vn = xa_air_opt_loop_fresh_blk(al_at_c<5>(lp), "_vec", int64_t{0}, al_at_c<1>(fx), taken);
  const auto r = xa_air_opt_loop_name_vals(hps, fx, AlMap{}, al_put(taken, vn, true));
  const auto vps = xa_air_opt_loop_ren_params(hps, al_head(r), nullptr);
  const auto hvars = xa_air_opt_loop_param_vars(vps, nullptr);
  const auto evars = xa_air_opt_loop_param_vars(extra_ps, nullptr);
  const auto ms0 = xa_air_opt_loop_ms(al_tail(r));
  const auto ivop = al_nth(al_at_c<0>(iv), hvars);
  const auto xv = al_if(al_truthy(al_at_c<2>(iv)), [&]() { return xa_air_opt_loop_emit(ms0, "lv_vx", "i64", "l.val.bits", al_list(ivop), fx); }, [&]() { return al_cons(ivop, ms0); });
  const auto cv = xa_air_opt_loop_emit(
    al_tail(xv),
    "lv_vc",
    "b1",
    "l.le",
    al_list(al_head(xv), lim_v),
    fx
  );
  const auto eref = al_if(al_is_str(exit_ref_fn), [&]() { return al_list(al_sym("blk-ref"), exit_ref_fn, al_append(hvars, evars)); }, [&]() { return al_list(al_sym("blk-ref"), al_at_c<5>(lp), hvars); });
  const auto term = xa_air_mk_term(
    "br",
    al_list(al_head(cv), al_list(al_sym("blk-ref"), vbody_name, nullptr), eref),
    nullptr,
    nullptr
  );
  const auto blk = xa_air_mk_blk(
    int64_t{-1},
    vn,
    al_append(vps, extra_ps),
    xa_air_list_to_vec(al_reverse(al_at_c<0>(al_tail(cv)))),
    term,
    al_list("loop-header")
  );
  return al_list(blk, vn, hvars, evars, al_head(xv), al_at_c<1>(al_tail(cv)));
}

/// Emits the common vector preheader range checks (`b0 >= 0`, `lim_v = L - W*step`, `lim_v < L`, `b0 <= lim_v`, `L +
/// step > L`, and `u_hi = untag(L - 1)`): returns `#(conds lim_v ml uhi ms)` or nil.
[[nodiscard]] AlVal xa_air_opt_lv_pre_range(auto lp, auto iv, auto fx, auto dk, int64_t w) {
  const auto am = al_at_c<2>(dk);
  const auto pval = al_at_c<2>(iv);
  const auto step = al_at_c<5>(iv);
  const auto wstep = al_fx_mul(w, step);
  const auto b0 = xa_air_opt_loop_b0(iv, dk, xa_air_opt_loop_ms(al_at_c<3>(dk)), fx);
  const auto ml = xa_air_opt_loop_mat(al_at_c<4>(iv), lp, fx, am, al_tail(b0), int64_t{0});
  if (al_is_null(ml)) {
    return nullptr;
  } else {
    const auto c1 = xa_air_opt_loop_emit(
      al_tail(ml),
      "lv_nn",
      "b1",
      "l.ge",
      al_list(al_head(b0), al_list(al_sym("imm-i"), int64_t{0})),
      fx
    );
    const auto limv = xa_air_opt_loop_emit(
      al_tail(c1),
      "lv_vl",
      "i64",
      "l.sub",
      al_list(al_head(ml), al_list(al_sym("imm-i"), wstep)),
      fx
    );
    const auto c2 = xa_air_opt_loop_emit(
      al_tail(limv),
      "lv_vw",
      "b1",
      "l.lt",
      al_list(al_head(limv), al_head(ml)),
      fx
    );
    const auto c3 = xa_air_opt_loop_emit(
      al_tail(c2),
      "lv_vt",
      "b1",
      "l.le",
      al_list(al_head(b0), al_head(limv)),
      fx
    );
    const auto lc = xa_air_opt_loop_emit(
      al_tail(c3),
      "lv_lc",
      "i64",
      "l.add",
      al_list(al_head(ml), al_list(al_sym("imm-i"), step)),
      fx
    );
    const auto c4 = xa_air_opt_loop_emit(
      al_tail(lc),
      "lv_nw",
      "b1",
      "l.gt",
      al_list(al_head(lc), al_head(ml)),
      fx
    );
    const auto lm1 = xa_air_opt_loop_emit(
      al_tail(c4),
      "lv_m1",
      "i64",
      "l.sub",
      al_list(al_head(ml), al_list(al_sym("imm-i"), int64_t{1})),
      fx
    );
    const auto uhi = [&]() -> AlVal {
      if (al_truthy(pval)) {
        return xa_air_opt_loop_emit(
          al_tail(lm1),
          "lv_uh",
          "i64",
          "l.sar",
          al_list(al_head(lm1), al_list(al_sym("imm-i"), int64_t{3})),
          fx
        );
      } else {
        return lm1;
      }
    }();
    return std::vector<AlVal>{
      al_list(al_head(c1), al_head(c2), al_head(c3), al_head(c4)),
      al_head(limv),
      al_head(ml),
      al_head(uhi),
      al_tail(uhi),
    };
  }
}

/// Emits a bounds check `uhi < len(v)` for vector/string `v` (length offset `loff`: 3 for pvec, 6 for string): returns
/// `(cond . state)`.
[[nodiscard]] AlVal xa_air_opt_lv_chk_len(auto v, int64_t loff, auto uhi, auto ms, auto fx) {
  const auto ln = xa_air_opt_loop_emit(
    ms,
    "lv_ln",
    "i64",
    "l.load",
    al_list(al_list(al_sym("imm-type"), "i64"), v, al_list(al_sym("imm-i"), loff)),
    fx
  );
  return xa_air_opt_loop_emit(al_tail(ln), "lv_bl", "b1", "l.lt", al_list(uhi, al_head(ln)), fx);
}

/// Emits the vector IV advance `i_v + w*step` (re-tagged if `pval`): returns `(iv-next . state)`.
[[nodiscard]] AlVal xa_air_opt_lv_step_iv(auto xv, auto iv, int64_t w, auto ms, auto fx) {
  const auto xn = xa_air_opt_loop_emit(
    ms,
    "lv_vn",
    "i64",
    "l.add",
    al_list(xv, al_list(al_sym("imm-i"), al_fx_mul(w, al_at_c<5>(iv)))),
    fx
  );
  if (al_truthy(al_at_c<2>(iv))) {
    return xa_air_opt_loop_emit(
      al_tail(xn),
      "lv_vf",
      "val",
      "l.fix.word",
      al_list(al_head(xn)),
      fx
    );
  } else {
    return xn;
  }
}

/// Emits the byte offset `base_off + idx*sc` for vector load/store (`sc` in 1, 4, 8): returns `(off . state)`.
[[nodiscard]] AlVal xa_air_opt_lv_byte_off(auto xv, auto iv, int64_t sc, int64_t boff, auto ms, auto fx) {
  if (sc == int64_t{8}) {
    if (al_truthy(al_at_c<2>(iv))) {
      return xa_air_opt_loop_emit(
        ms,
        "lv_of",
        "i64",
        "l.add",
        al_list(xv, al_list(al_sym("imm-i"), boff)),
        fx
      );
    } else {
      const auto sh = xa_air_opt_loop_emit(
        ms,
        "lv_sh",
        "i64",
        "l.shl",
        al_list(xv, al_list(al_sym("imm-i"), int64_t{3})),
        fx
      );
      return xa_air_opt_loop_emit(
        al_tail(sh),
        "lv_of",
        "i64",
        "l.add",
        al_list(al_head(sh), al_list(al_sym("imm-i"), boff)),
        fx
      );
    }
  } else if (sc == int64_t{4}) {
    const auto s = [&]() -> AlVal {
      if (al_truthy(al_at_c<2>(iv))) {
        return xa_air_opt_loop_emit(
          ms,
          "lv_s4",
          "i64",
          "l.sar",
          al_list(xv, al_list(al_sym("imm-i"), int64_t{1})),
          fx
        );
      } else {
        return xa_air_opt_loop_emit(
          ms,
          "lv_s4",
          "i64",
          "l.shl",
          al_list(xv, al_list(al_sym("imm-i"), int64_t{2})),
          fx
        );
      }
    }();
    return xa_air_opt_loop_emit(
      al_tail(s),
      "lv_of",
      "i64",
      "l.add",
      al_list(al_head(s), al_list(al_sym("imm-i"), boff)),
      fx
    );
  } else {
    const auto u = [&]() -> AlVal {
      if (al_truthy(al_at_c<2>(iv))) {
        return xa_air_opt_loop_emit(
          ms,
          "lv_vu",
          "i64",
          "l.sar",
          al_list(xv, al_list(al_sym("imm-i"), int64_t{3})),
          fx
        );
      } else {
        return al_cons(xv, ms);
      }
    }();
    return xa_air_opt_loop_emit(
      al_tail(u),
      "lv_of",
      "i64",
      "l.add",
      al_list(al_head(u), al_list(al_sym("imm-i"), boff)),
      fx
    );
  }
}

/// Resolves a single-predecessor non-header block parameter `(var vn)` inside `lp` to its unique incoming argument.
[[nodiscard]] AlVal xa_air_opt_lv_follow_1pred(auto op, auto lp, auto fx) {
  if (!al_truthy(xa_air_opt_licm_var_p(op))) {
    return op;
  } else {
    const auto vn = al_nth(int64_t{1}, op);
    const auto blocks = al_at_c<0>(fx);
    const auto hit = xa_air_opt_lv_find_bparam(al_at_c<2>(lp), al_at_c<0>(lp), blocks, vn);
    if (al_is_null(hit)) {
      return op;
    } else {
      const auto arg = xa_air_opt_lv_uniq_edge_arg(al_at_c<2>(lp), blocks, al_head(hit), al_tail(hit), nullptr);
      if (al_is_null(arg) || al_eq(arg, al_sym("many"))) {
        return op;
      } else {
        return arg;
      }
    }
  }
}

/// Finds non-header block `(bname . pidx)` defining block param `vn`, or nil.
[[nodiscard]] AlVal xa_air_opt_lv_find_bparam(auto bids, auto h, auto blocks, auto vn) {
  if (al_is_null(bids)) {
    return nullptr;
  } else if (al_head(bids) == h) {
    return xa_air_opt_lv_find_bparam(al_tail(bids), h, blocks, vn);
  } else {
    const auto blk = al_vec_ref(blocks, al_head(bids));
    const auto idx = xa_air_opt_loop_param_idx(xa_air_blk_params(blk), vn, int64_t{0});
    if (idx >= int64_t{0}) {
      return al_cons(xa_air_blk_name(blk), idx);
    } else {
      return xa_air_opt_lv_find_bparam(al_tail(bids), h, blocks, vn);
    }
  }
}

/// Scans block refs in `bids` targeting `bname` and returns the unique `pidx`-th arg, nil if none, or 'many.
[[nodiscard]] AlVal xa_air_opt_lv_uniq_edge_arg(auto bids, auto blocks, auto bname, int64_t pidx, auto found) {
  if (al_is_null(bids)) {
    return found;
  } else {
    const auto r = xa_air_opt_lv_uniq_refs_arg(
      xa_air_opt_loop_blk_refs(al_vec_ref(blocks, al_head(bids))),
      bname,
      pidx,
      found
    );
    if (al_eq(r, al_sym("many"))) {
      return al_sym("many");
    } else {
      return xa_air_opt_lv_uniq_edge_arg(al_tail(bids), blocks, bname, pidx, r);
    }
  }
}

/// Scans block refs list for edges targeting `bname` and extracts `pidx`-th arg.
[[nodiscard]] AlVal xa_air_opt_lv_uniq_refs_arg(auto refs, auto bname, int64_t pidx, auto found) {
  if (al_is_null(refs)) {
    return found;
  } else {
    const auto rf = al_head(refs);
    if (al_equal(al_nth(int64_t{1}, rf), bname)) {
      if (!al_is_null(found)) {
        return al_sym("many");
      } else {
        return xa_air_opt_lv_uniq_refs_arg(
          al_tail(refs),
          bname,
          pidx,
          al_nth(pidx, al_nth(int64_t{2}, rf))
        );
      }
    } else {
      return xa_air_opt_lv_uniq_refs_arg(al_tail(refs), bname, pidx, found);
    }
  }
}

/// Matches an `i32-vec` load: untagged `(l.sext i64 (l.loadx i32 ...))` when `tag-p = nil`, or tagged `(l.shl ... 3)`
/// when `tag-p = t`. Returns the base vector operand or nil.
[[nodiscard]] AlVal xa_air_opt_lv_i32_load(auto a, auto tag_p, auto lp, auto iv, auto fx) {
  const auto s = [&]() -> AlVal {
    if (al_truthy(tag_p)) {
      if (al_equal(xa_air_opt_loop_def_op(a, fx), "l.shl") &&
        al_equal(al_nth(int64_t{1}, xa_air_opt_loop_def_args(a, fx)), al_list(al_sym("imm-i"), int64_t{3}))) {
        return al_nth(int64_t{0}, xa_air_opt_loop_def_args(a, fx));
      } else {
        return nullptr;
      }
    } else {
      return a;
    }
  }();
  if ((!al_is_null(s)) &&
    al_equal(xa_air_opt_loop_def_op(s, fx), "l.sext") &&
    (xa_list_len(xa_air_opt_loop_def_args(s, fx)) == int64_t{2})) {
    return xa_air_opt_lv_loadx_op(
      al_nth(int64_t{1}, xa_air_opt_loop_def_args(s, fx)),
      "i32",
      int64_t{4},
      int64_t{11},
      "i32-vec",
      lp,
      iv,
      fx
    );
  } else {
    return nullptr;
  }
}

/// Matches an `f32-vec` load: `(l.cvt.f64.f32 (l.loadx f32 ...))` or direct `(l.loadx f32 ...)`. Returns base or nil.
[[nodiscard]] AlVal xa_air_opt_lv_f32_load(auto a, auto lp, auto iv, auto fx) {
  const auto op = xa_air_opt_loop_def_op(a, fx);
  const auto args = xa_air_opt_loop_def_args(a, fx);
  if (al_equal(op, "l.cvt.f64.f32") && (xa_list_len(args) == int64_t{1})) {
    return xa_air_opt_lv_loadx_op(
      al_head(args),
      "f32",
      int64_t{4},
      int64_t{11},
      "f32-vec",
      lp,
      iv,
      fx
    );
  } else {
    return xa_air_opt_lv_loadx_op(a, "f32", int64_t{4}, int64_t{11}, "f32-vec", lp, iv, fx);
  }
}

/// Extracts lane `k` of a `(vec i32 4)` and sign-extends it to `i64`: returns `(i64-op . state)`.
[[nodiscard]] AlVal xa_air_opt_lv_ext_i32(auto vop, int64_t k, auto ms, auto fx) {
  const auto e = xa_air_opt_loop_emit(
    ms,
    "lv_e32",
    "i32",
    "v.extract",
    al_list(al_list(al_sym("imm-type"), "i32"), vop, al_list(al_sym("imm-i"), k)),
    fx
  );
  return xa_air_opt_loop_emit(
    al_tail(e),
    "lv_sx",
    "i64",
    "l.sext",
    al_list(al_list(al_sym("imm-type"), "i64"), al_head(e)),
    fx
  );
}

/// Reduces all 4 lanes of a `(vec i32 4)` with `l.or` (or `l.add` when `rop = "l.add"`): returns `(i64-op . state)`.
[[nodiscard]] AlVal xa_air_opt_lv_red4_i32(auto vop, auto rop, auto ms, auto fx) {
  const auto e0 = xa_air_opt_lv_ext_i32(vop, int64_t{0}, ms, fx);
  const auto e1 = xa_air_opt_lv_ext_i32(vop, int64_t{1}, al_tail(e0), fx);
  const auto e2 = xa_air_opt_lv_ext_i32(vop, int64_t{2}, al_tail(e1), fx);
  const auto e3 = xa_air_opt_lv_ext_i32(vop, int64_t{3}, al_tail(e2), fx);
  const auto r0 = xa_air_opt_loop_emit(
    al_tail(e3),
    "lv_r0",
    "i64",
    rop,
    al_list(al_head(e0), al_head(e1)),
    fx
  );
  const auto r1 = xa_air_opt_loop_emit(
    al_tail(r0),
    "lv_r1",
    "i64",
    rop,
    al_list(al_head(e2), al_head(e3)),
    fx
  );
  return xa_air_opt_loop_emit(
    al_tail(r1),
    "lv_r2",
    "i64",
    rop,
    al_list(al_head(r0), al_head(r1)),
    fx
  );
}

/// Select block `sel-nm` of a dual-width rewrite: `(l.cpu.has (sym avx2-fma))` picks the 256-bit arm `t-nm` or the
/// 128-bit arm `f-nm`; marked `lv-avx2` for xa-air-opt-lv-avx2-strip-fn. Returns (blk . taken).
[[nodiscard]] AlVal xa_air_opt_lv_avx2_sel(auto sel_nm, auto t_nm, auto f_nm, auto taken, auto fx) {
  const auto e = xa_air_opt_loop_emit(
    xa_air_opt_loop_ms(taken),
    "lv_hx",
    "b1",
    "l.cpu.has",
    al_list(al_list(al_sym("imm-sym"), "avx2-fma")),
    fx
  );
  return al_cons(xa_air_mk_blk(
    int64_t{-1},
    sel_nm,
    nullptr,
    xa_air_list_to_vec(al_reverse(al_at_c<0>(al_tail(e)))),
    xa_air_mk_term(
      "br",
      al_list(
        al_head(e),
        al_list(al_sym("blk-ref"), t_nm, nullptr),
        al_list(al_sym("blk-ref"), f_nm, nullptr)
      ),
      nullptr,
      nullptr
    ),
    al_list("lv-avx2")
  ), al_at_c<1>(al_tail(e)));
}

/// Exit block `vz-nm` of a 256-bit arm: `v.zeroupper` (no YMM value is live past the loop), then the original loop
/// header `href-nm` with the vector header's own parameters `hvars` (in scope: the header is the only predecessor), so
/// any edge copies run after the upper halves are clean.
[[nodiscard]] AlVal xa_air_opt_lv_avx2_vz(auto vz_nm, auto href_nm, auto hvars) {
  return xa_air_mk_blk(
    int64_t{-1},
    vz_nm,
    nullptr,
    std::vector<AlVal>{xa_air_mk_inst(nullptr, "v.zeroupper", nullptr, nullptr, nullptr, nullptr)},
    xa_air_opt_loop_jump(al_list(al_sym("blk-ref"), href_nm, hvars)),
    nullptr
  );
}

/// Vector header block `b` (a `br c body exit`) with its exit edge redirected to the argument-free block `vz-nm`.
[[nodiscard]] AlVal xa_air_opt_lv_avx2_hexit(auto b, auto vz_nm) {
  const auto ta = xa_air_term_args(xa_air_blk_term(b));
  return xa_air_mk_blk(
    xa_air_blk_id(b),
    xa_air_blk_name(b),
    xa_air_blk_params(b),
    xa_air_blk_insts(b),
    xa_air_mk_term(
      "br",
      al_list(
        al_nth(int64_t{0}, ta),
        al_nth(int64_t{1}, ta),
        al_list(al_sym("blk-ref"), vz_nm, nullptr)
      ),
      nullptr,
      nullptr
    ),
    xa_air_blk_attrs(b)
  );
}

/// Function `fn` (just given a dual-width rewrite) with the `sync` effect bit (128) of its `v.zeroupper` exit added to
/// its declared effects, which must cover every effect its instructions use.
[[nodiscard]] AlVal xa_air_opt_lv_avx2_eff(auto fn) {
  const auto e = xa_air_fn_effects(fn);
  return xa_air_mk_fn(
    xa_air_fn_name(fn),
    xa_air_fn_params(fn),
    xa_air_fn_rets(fn),
    (al_if(al_is_int(e), [&]() { return e; }, [&]() { return int64_t{0}; }) | int64_t{128}),
    xa_air_fn_caps(fn),
    xa_air_fn_blocks(fn),
    xa_air_fn_valtbl(fn),
    xa_air_fn_valord(fn),
    xa_air_fn_blkidx(fn),
    xa_air_fn_attrs(fn)
  );
}

/// True when AIR-L function `fn` holds a dual-width `lv-avx2` select.
[[nodiscard]] AlVal xa_air_opt_lv_avx2_p(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  return al_and(
    al_is_vec(blocks),
    [&]() -> AlVal {
      return xa_air_opt_loop_attr_any_p(blocks, int64_t{0}, al_len(blocks), "lv-avx2");
    }
  );
}

/// The blocks `b..nb-1` with every `lv-avx2` select `br c A F` replaced by an unmarked `jump F` (its 128-bit arm)
/// keeping its instructions, as a list.
[[nodiscard]] AlVal xa_air_opt_lv_avx2_unsel(auto blocks, int64_t b, int64_t nb, auto acc) {
  if (b >= nb) {
    return al_reverse(acc);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto term = xa_air_blk_term(blk);
    const auto targs = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
    return xa_air_opt_lv_avx2_unsel(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      al_cons([&]() -> AlVal {
        if (al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "lv-avx2")) &&
          (!al_is_null(term)) &&
          al_equal(xa_air_opt_licm_opstr(xa_air_term_op(term)), "br") &&
          (xa_list_len(targs) == int64_t{3})) {
          return xa_air_mk_blk(
            xa_air_blk_id(blk),
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            xa_air_blk_insts(blk),
            xa_air_opt_loop_jump(al_nth(int64_t{2}, targs)),
            nullptr
          );
        } else {
          return blk;
        }
      }(), acc)
    );
  }
}

/// Function `fn` with every dual-width select statically sent to its 128-bit arm: the 256-bit loops become unreachable
/// and are removed, and so is the dead CPU test. Run by every backend without 256-bit vectors (AArch64, wasm32) before
/// lowering, and by x86-64 when a 256-bit value would not stay in a register. A 256-bit arm still reachable afterwards
/// is a compiler error (fail closed).
[[nodiscard]] AlVal xa_air_opt_lv_avx2_strip_fn(auto fn) {
  if (!al_truthy(xa_air_opt_lv_avx2_p(fn))) {
    return fn;
  } else {
    const auto blocks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blocks);
    const auto rw = xa_air_opt_lv_avx2_names(blocks, int64_t{0}, nb, AlMap{});
    const auto f1 = xa_air_opt_l_cfg_dce(
      xa_air_opt_rebuild_fn(
        fn,
        xa_air_list_to_vec(xa_air_opt_lv_avx2_unsel(blocks, int64_t{0}, nb, nullptr))
      )
    );
    const auto b1 = xa_air_fn_blocks(f1);
    const auto n1 = al_len(b1);
    if (al_truthy(xa_air_opt_loop_attr_any_p(b1, int64_t{0}, n1, "lv-avx2"))) {
      throw std::runtime_error(al_str(al_cat("loop-opt: AVX2 select not removable in ", al_str(xa_air_fn_name(fn)))));
    } else {
      return xa_air_opt_rebuild_fn(
        f1,
        xa_air_list_to_vec(
          xa_air_opt_loop_dce_blks(
            b1,
            int64_t{0},
            n1,
            rw,
            xa_air_pwf_uses(b1, int64_t{0}, n1, AlMap{}),
            nullptr
          )
        )
      );
    }
  }
}

/// Names of the `lv-avx2` blocks of `b..nb-1` as a set.
[[nodiscard]] AlVal xa_air_opt_lv_avx2_names(auto blocks, int64_t b, int64_t nb, auto m) {
  if (b >= nb) {
    return m;
  } else if (al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "lv-avx2"))) {
    return xa_air_opt_lv_avx2_names(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      al_put(m, xa_air_blk_name(al_vec_ref(blocks, b)), true)
    );
  } else {
    return xa_air_opt_lv_avx2_names(blocks, al_fx_add(b, int64_t{1}), nb, m);
  }
}

/// Matches an accumulator increment block `iblk`: computes `acc + step` (8 for tagged `val`, 1 for `i64`) and jumps to
/// `jname` with that single result. Returns `acc-val-p` (t or nil) or 'no.
[[nodiscard]] AlVal xa_air_opt_lv_beq_inc_p(auto iblk, auto jname, auto acc_nm, auto acc_val, auto fx) {
  const auto term = xa_air_blk_term(iblk);
  const auto args = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
  if (!(al_truthy(xa_air_opt_lv_pure_blk_p(iblk)) &&
    (!al_is_null(term)) &&
    al_equal(xa_air_opt_licm_opstr(xa_air_term_op(term)), "jump") &&
    (xa_list_len(args) == int64_t{1}) &&
    al_equal(al_nth(int64_t{1}, al_head(args)), jname) &&
    (xa_list_len(al_nth(int64_t{2}, al_head(args))) == int64_t{1}))) {
    return nullptr;
  } else {
    const auto v = al_head(al_nth(int64_t{2}, al_head(args)));
    const auto st = xa_air_opt_loop_plain_step(v, acc_nm, acc_val, fx);
    return al_equal(st, (al_truthy(acc_val) ? int64_t{8} : int64_t{1}));
  }
}

/// Recognizes a 16-wide byte-equal-count loop: returns `#(src tgt tagged-cmp off loff acc-idx acc-val)` or nil.
[[nodiscard]] AlVal xa_air_opt_lv_match_beq(auto lp, auto iv, auto fx) {
  const auto blocks = al_at_c<0>(fx);
  const auto blkidx = al_at_c<1>(fx);
  const auto bids = al_at_c<2>(lp);
  const auto tbid = al_get(blkidx, al_nth(int64_t{1}, al_at_c<6>(iv)));
  const auto tblk = al_if(al_is_int(tbid), [&]() { return al_vec_ref(blocks, tbid); }, [&]() { return nullptr; });
  const auto tterm = al_if(al_is_null(tblk), [&]() { return nullptr; }, [&]() { return xa_air_blk_term(tblk); });
  const auto targs = al_if(al_is_null(tterm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tterm); });
  if ((xa_list_len(bids) == int64_t{2}) && al_is_int(tbid) && (tbid == al_at_c<3>(lp))) {
    return xa_air_opt_lv_match_beq_sel(lp, iv, fx, tblk, tterm);
  } else if (!((xa_list_len(bids) == int64_t{4}) &&
    (!al_is_null(tblk)) &&
    al_truthy(xa_air_opt_lv_pure_blk_p(tblk)) &&
    al_equal(xa_air_opt_lv_mem_counts(
      xa_air_blk_insts(tblk),
      int64_t{0},
      al_len(xa_air_blk_insts(tblk)),
      int64_t{0},
      int64_t{0}
    ), al_cons(int64_t{1}, int64_t{0})) &&
    (!al_is_null(tterm)) &&
    al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tterm)), "br") &&
    (xa_list_len(targs) == int64_t{3}) &&
    al_equal(xa_air_opt_loop_def_op(al_nth(int64_t{0}, targs), fx), "l.eq"))) {
    return nullptr;
  } else {
    const auto eqa = xa_air_opt_loop_def_args(al_nth(int64_t{0}, targs), fx);
    const auto b0 = xa_air_opt_lv_byte_op(al_nth(int64_t{0}, eqa), "u8-vec", int64_t{11}, lp, iv, fx);
    const auto b1 = al_if(al_is_null(b0), [&]() { return xa_air_opt_lv_byte_op(al_nth(int64_t{0}, eqa), "string", int64_t{14}, lp, iv, fx); }, [&]() { return nullptr; });
    const auto b2 = al_if((al_is_null(b0) && al_is_null(b1)), [&]() { return xa_air_opt_lv_byte_op(al_nth(int64_t{1}, eqa), "u8-vec", int64_t{11}, lp, iv, fx); }, [&]() { return nullptr; });
    const auto b3 = al_if((al_is_null(b0) && al_is_null(b1) && al_is_null(b2)), [&]() { return xa_air_opt_lv_byte_op(al_nth(int64_t{1}, eqa), "string", int64_t{14}, lp, iv, fx); }, [&]() { return nullptr; });
    const auto bt = [&]() -> AlVal {
      if (!al_is_null(b0)) {
        return b0;
      } else if (!al_is_null(b1)) {
        return b1;
      } else if (!al_is_null(b2)) {
        return b2;
      } else {
        return b3;
      }
    }();
    const auto str_p = ((!al_is_null(b1)) || (!al_is_null(b3)));
    const auto tgt = al_if(((!al_is_null(b0)) || (!al_is_null(b1))), [&]() { return al_nth(int64_t{1}, eqa); }, [&]() { return al_nth(int64_t{0}, eqa); });
    const auto inm = al_nth(int64_t{1}, al_nth(int64_t{1}, targs));
    const auto jnm = al_nth(int64_t{1}, al_nth(int64_t{2}, targs));
    const auto jargs = al_nth(int64_t{2}, al_nth(int64_t{2}, targs));
    const auto ibid = al_get(blkidx, inm);
    const auto jbid = al_get(blkidx, jnm);
    const auto jblk = al_if(al_is_int(jbid), [&]() { return al_vec_ref(blocks, jbid); }, [&]() { return nullptr; });
    const auto jps = al_if(al_is_null(jblk), [&]() { return nullptr; }, [&]() { return xa_air_blk_params(jblk); });
    const auto hps = xa_air_blk_params(al_vec_ref(blocks, al_at_c<0>(lp)));
    if (!((!al_is_null(bt)) &&
      al_truthy(xa_air_opt_loop_inv_i64_p(tgt, lp, fx)) &&
      al_is_int(ibid) &&
      al_is_int(jbid) &&
      (jbid == al_at_c<3>(lp)) &&
      (xa_list_len(jps) == int64_t{1}) &&
      (al_len(xa_air_blk_insts(jblk)) == int64_t{0}) &&
      (xa_list_len(jargs) == int64_t{1}) &&
      al_truthy(xa_air_opt_licm_var_p(al_head(jargs))))) {
      return nullptr;
    } else {
      const auto anm = al_nth(int64_t{1}, al_head(jargs));
      const auto aidx = xa_air_opt_loop_param_idx(hps, anm, int64_t{0});
      const auto aty = al_if((aidx >= int64_t{0}), [&]() { return al_nth(int64_t{1}, al_nth(aidx, hps)); }, [&]() { return nullptr; });
      const auto aval = al_equal(aty, "val");
      if ((aidx >= int64_t{0}) &&
        (!(aidx == al_at_c<0>(iv))) &&
        (al_equal(aty, "i64") ||
          (al_truthy(aval) && al_truthy(xa_air_opt_loop_fix_param_p(anm, lp, fx)))) &&
        al_equal(al_nth(aidx, al_at_c<6>(lp)), al_list(al_sym("var"), al_nth(int64_t{0}, al_head(jps)))) &&
        al_truthy(xa_air_opt_lv_other_inv_p(hps, int64_t{0}, al_at_c<0>(iv), al_list(aidx), lp, fx)) &&
        al_truthy(xa_air_opt_lv_beq_inc_p(al_vec_ref(blocks, ibid), jnm, anm, aval, fx))) {
        return std::vector<AlVal>{
          al_head(bt),
          tgt,
          al_tail(bt),
          (al_truthy(str_p) ? int64_t{14} : int64_t{11}),
          (al_truthy(str_p) ? int64_t{6} : int64_t{3}),
          aidx,
          aval,
        };
      } else {
        return nullptr;
      }
    }
  }
}

/// Emits the 16-wide `v16i8` byte-equal-count loop in front of `lp`: returns `(new-fn . vhdr-name)` or nil.
[[nodiscard]] AlVal xa_air_opt_lv_emit_beq(auto fn, auto fx, auto lp, auto iv, auto spec) {
  const auto dk = xa_air_opt_loop_disp(lp, fx, AlMap{});
  const auto am = al_at_c<2>(dk);
  const auto pr = xa_air_opt_lv_pre_range(lp, iv, fx, dk, int64_t{16});
  const auto msrc = al_if(al_is_null(pr), [&]() { return nullptr; }, [&]() { return xa_air_opt_loop_mat(al_at_c<0>(spec), lp, fx, am, al_at_c<4>(pr), int64_t{0}); });
  const auto mtgt = al_if(al_is_null(msrc), [&]() { return nullptr; }, [&]() { return xa_air_opt_loop_mat(al_at_c<1>(spec), lp, fx, am, al_tail(msrc), int64_t{0}); });
  if (al_is_null(mtgt)) {
    return nullptr;
  } else {
    const auto tlow = [&]() -> AlVal {
      if (al_truthy(al_at_c<2>(spec))) {
        return xa_air_opt_loop_emit(
          al_tail(mtgt),
          "lv_tl",
          "i64",
          "l.and",
          al_list(al_head(mtgt), al_list(al_sym("imm-i"), int64_t{7})),
          fx
        );
      } else {
        return al_cons(nullptr, al_tail(mtgt));
      }
    }();
    const auto ctag = [&]() -> AlVal {
      if (al_truthy(al_at_c<2>(spec))) {
        return xa_air_opt_loop_emit(
          al_tail(tlow),
          "lv_tf",
          "b1",
          "l.eq",
          al_list(al_head(tlow), al_list(al_sym("imm-i"), int64_t{0})),
          fx
        );
      } else {
        return al_cons(nullptr, al_tail(tlow));
      }
    }();
    const auto tgu = [&]() -> AlVal {
      if (al_truthy(al_at_c<2>(spec))) {
        return xa_air_opt_loop_emit(
          al_tail(ctag),
          "lv_tu",
          "i64",
          "l.sar",
          al_list(al_head(mtgt), al_list(al_sym("imm-i"), int64_t{3})),
          fx
        );
      } else {
        return mtgt;
      }
    }();
    const auto ct = xa_air_opt_loop_emit(
      al_tail(tgu),
      "lv_tb",
      "b1",
      "l.ult",
      al_list(al_head(tgu), al_list(al_sym("imm-i"), int64_t{256})),
      fx
    );
    const auto cl = xa_air_opt_lv_chk_len(al_head(msrc), al_at_c<4>(spec), al_at_c<3>(pr), al_tail(ct), fx);
    const auto vt = xa_air_opt_loop_emit(
      al_tail(cl),
      "lv_vt",
      al_list(al_sym("vec"), "i8", int64_t{16}),
      "v.broadcast",
      al_list(
        al_list(al_sym("imm-type"), al_list(al_sym("vec"), "i8", int64_t{16})),
        al_head(tgu)
      ),
      fx
    );
    const auto cs0 = al_cons(al_head(ct), al_cons(al_head(cl), al_at_c<0>(pr)));
    const auto cs = al_if(al_truthy(al_at_c<2>(spec)), [&]() { return al_cons(al_head(ctag), cs0); }, [&]() { return cs0; });
    const auto all = xa_air_opt_loop_all(cs, al_tail(vt), fx);
    const auto vb_nm = xa_air_opt_loop_fresh_blk(
      al_at_c<5>(lp),
      "_vb",
      int64_t{0},
      al_at_c<1>(fx),
      al_at_c<1>(al_tail(all))
    );
    const auto vh = xa_air_opt_lv_mk_vhdr(
      lp,
      iv,
      fx,
      al_at_c<1>(pr),
      nullptr,
      vb_nm,
      nullptr,
      al_put(al_at_c<1>(al_tail(all)), vb_nm, true)
    );
    const auto vbody = xa_air_opt_lv_beq_body(
      vb_nm,
      al_nth(int64_t{1}, vh),
      al_nth(int64_t{2}, vh),
      al_nth(int64_t{4}, vh),
      al_head(msrc),
      al_head(vt),
      iv,
      spec,
      fx,
      al_nth(int64_t{5}, vh)
    );
    const auto dps = xa_air_opt_loop_param_vars(al_at_c<1>(dk), nullptr);
    const auto dterm = xa_air_mk_term(
      "br",
      al_list(
        al_head(all),
        al_list(al_sym("blk-ref"), al_nth(int64_t{1}, vh), dps),
        al_list(al_sym("blk-ref"), al_at_c<5>(lp), dps)
      ),
      nullptr,
      nullptr
    );
    const auto dblk = xa_air_opt_loop_disp_blk(dk, al_tail(all), dterm);
    return al_cons(xa_air_opt_loop_assemble(
      fn,
      fx,
      lp,
      AlMap{},
      al_list(dblk, al_nth(int64_t{0}, vh), vbody),
      al_at_c<0>(dk)
    ), al_nth(int64_t{1}, vh));
  }
}

/// Builds the 16-wide `v16i8` loop body block for byte-equal-count.
[[nodiscard]] AlVal xa_air_opt_lv_beq_body(auto vb_nm, auto vh_nm, auto hvars, auto xv, auto msrc, auto vt, auto iv, auto spec, auto fx, auto taken) {
  const auto ms0 = xa_air_opt_loop_ms(taken);
  const auto u = [&]() -> AlVal {
    if (al_truthy(al_at_c<2>(iv))) {
      return xa_air_opt_loop_emit(
        ms0,
        "lv_vu",
        "i64",
        "l.sar",
        al_list(xv, al_list(al_sym("imm-i"), int64_t{3})),
        fx
      );
    } else {
      return al_cons(xv, ms0);
    }
  }();
  const auto off = xa_air_opt_loop_emit(
    al_tail(u),
    "lv_vo",
    "i64",
    "l.add",
    al_list(al_head(u), al_list(al_sym("imm-i"), al_at_c<3>(spec))),
    fx
  );
  const auto ld = xa_air_opt_loop_emit(
    al_tail(off),
    "lv_vl",
    al_list(al_sym("vec"), "i8", int64_t{16}),
    "v.load",
    al_list(
      al_list(al_sym("imm-type"), al_list(al_sym("vec"), "i8", int64_t{16})),
      msrc,
      al_head(off)
    ),
    fx
  );
  const auto eq = xa_air_opt_loop_emit(
    al_tail(ld),
    "lv_ve",
    al_list(al_sym("vec"), "i8", int64_t{16}),
    "v.cmpeq",
    al_list(al_head(ld), vt),
    fx
  );
  const auto mk = xa_air_opt_loop_emit(
    al_tail(eq),
    "lv_vm",
    "i64",
    "v.movemask",
    al_list(
      al_list(al_sym("imm-type"), al_list(al_sym("vec"), "i8", int64_t{16})),
      al_head(eq)
    ),
    fx
  );
  const auto pc = xa_air_opt_loop_emit(al_tail(mk), "lv_vp", "i64", "l.popcnt", al_list(al_head(mk)), fx);
  const auto aidx = al_at_c<5>(spec);
  const auto av = al_nth(aidx, hvars);
  const auto an = [&]() -> AlVal {
    if (al_truthy(al_at_c<6>(spec))) {
      const auto p8 = xa_air_opt_loop_emit(
        al_tail(pc),
        "lv_p8",
        "i64",
        "l.shl",
        al_list(al_head(pc), al_list(al_sym("imm-i"), int64_t{3})),
        fx
      );
      const auto ab = xa_air_opt_loop_emit(al_tail(p8), "lv_ab", "i64", "l.val.bits", al_list(av), fx);
      const auto as = xa_air_opt_loop_emit(
        al_tail(ab),
        "lv_as",
        "i64",
        "l.add",
        al_list(al_head(ab), al_head(p8)),
        fx
      );
      return xa_air_opt_loop_emit(
        al_tail(as),
        "lv_af",
        "val",
        "l.fix.word",
        al_list(al_head(as)),
        fx
      );
    } else {
      return xa_air_opt_loop_emit(al_tail(pc), "lv_as", "i64", "l.add", al_list(av, al_head(pc)), fx);
    }
  }();
  const auto in = xa_air_opt_lv_step_iv(xv, iv, int64_t{16}, al_tail(an), fx);
  const auto args1 = xa_air_opt_lv_set_nth(hvars, al_at_c<0>(iv), al_head(in), int64_t{0}, nullptr);
  const auto args2 = xa_air_opt_lv_set_nth(args1, aidx, al_head(an), int64_t{0}, nullptr);
  return xa_air_mk_blk(
    int64_t{-1},
    vb_nm,
    nullptr,
    xa_air_list_to_vec(al_reverse(al_at_c<0>(al_tail(in)))),
    xa_air_opt_loop_jump(al_list(al_sym("blk-ref"), vh_nm, args2)),
    nullptr
  );
}

/// Maps scalar `i64` reduction op to its SIMD vector op, or nil.
[[nodiscard]] AlVal xa_air_opt_lv_red_vop(auto op) {
  if (al_equal(op, "l.add")) {
    return "v.add";
  } else if (al_equal(op, "l.xor")) {
    return "v.xor";
  } else if (al_equal(op, "l.and")) {
    return "v.and";
  } else if (al_equal(op, "l.or")) {
    return "v.or";
  } else {
    return nullptr;
  }
}

/// Matches `acc OP elem` (or `elem OP acc`) for a direct reduction where `elem` is either `ld` (`i64`) or `(l.shl ld
/// 3)` (tagged `val`): returns `(rop src acc-idx acc-val)` or nil.
[[nodiscard]] AlVal xa_air_opt_lv_match_red_direct(auto lp, auto iv, auto fx) {
  const auto blocks = al_at_c<0>(fx);
  const auto bids = al_at_c<2>(lp);
  const auto tbid = al_get(al_at_c<1>(fx), al_nth(int64_t{1}, al_at_c<6>(iv)));
  const auto tblk = al_if(al_is_int(tbid), [&]() { return al_vec_ref(blocks, tbid); }, [&]() { return nullptr; });
  const auto hps = xa_air_blk_params(al_vec_ref(blocks, al_at_c<0>(lp)));
  if (!((xa_list_len(bids) == int64_t{2}) &&
    al_is_int(tbid) &&
    (tbid == al_at_c<3>(lp)) &&
    al_truthy(xa_air_opt_lv_pure_blk_p(tblk)) &&
    al_equal(xa_air_opt_lv_mem_counts(
      xa_air_blk_insts(tblk),
      int64_t{0},
      al_len(xa_air_blk_insts(tblk)),
      int64_t{0},
      int64_t{0}
    ), al_cons(int64_t{1}, int64_t{0})))) {
    return nullptr;
  } else {
    return xa_air_opt_lv_find_red_param(hps, int64_t{0}, lp, iv, fx, nullptr);
  }
}

/// Finds the unique non-IV varying header parameter that reduces an `i64-vec` load via `add`/`xor`/`and`/`or`.
[[nodiscard]] AlVal xa_air_opt_lv_find_red_param(auto hps, int64_t k, auto lp, auto iv, auto fx, auto chk61_src) {
  if (al_is_null(hps)) {
    return nullptr;
  } else {
    const auto p = al_head(hps);
    const auto pn = al_nth(int64_t{0}, p);
    const auto pty = al_nth(int64_t{1}, p);
    const auto la = al_nth(k, al_at_c<6>(lp));
    if ((k == al_at_c<0>(iv)) || al_equal(la, al_list(al_sym("var"), pn))) {
      return xa_air_opt_lv_find_red_param(
        al_tail(hps),
        al_fx_add(k, int64_t{1}),
        lp,
        iv,
        fx,
        chk61_src
      );
    } else {
      const auto aval = al_equal(pty, "val");
      const auto w = [&]() -> AlVal {
        if (al_truthy(aval) && al_equal(xa_air_opt_loop_def_op(la, fx), "l.fix.word")) {
          return al_head(xa_air_opt_loop_def_args(la, fx));
        } else if (al_equal(pty, "i64")) {
          return la;
        } else {
          return nullptr;
        }
      }();
      const auto rop = al_if(al_is_null(w), [&]() { return nullptr; }, [&]() { return xa_air_opt_loop_def_op(w, fx); });
      const auto wa = al_if(al_is_null(rop), [&]() { return nullptr; }, [&]() { return xa_air_opt_loop_def_args(w, fx); });
      const auto hps0 = xa_air_blk_params(al_vec_ref(al_at_c<0>(fx), al_at_c<0>(lp)));
      if (!((!al_is_null(xa_air_opt_lv_red_vop(rop))) &&
        (xa_list_len(wa) == int64_t{2}) &&
        ((!al_truthy(aval)) || al_truthy(xa_air_opt_loop_fix_param_p(pn, lp, fx))) &&
        al_truthy(xa_air_opt_lv_other_inv_p(hps0, int64_t{0}, al_at_c<0>(iv), al_list(k), lp, fx)))) {
        return nullptr;
      } else {
        const auto a0 = al_nth(int64_t{0}, wa);
        const auto a1 = al_nth(int64_t{1}, wa);
        const auto o0 = xa_air_opt_loop_x_p(a0, pn, aval, fx);
        const auto o1 = xa_air_opt_loop_x_p(a1, pn, aval, fx);
        const auto eop = [&]() -> AlVal {
          if (al_truthy(o0)) {
            return a1;
          } else if (al_truthy(o1)) {
            return a0;
          } else {
            return nullptr;
          }
        }();
        if (al_is_null(eop)) {
          return nullptr;
        } else if (!al_is_null(chk61_src)) {
          if (al_truthy(aval) && al_equal(eop, al_nth(int64_t{1}, chk61_src))) {
            return std::vector<AlVal>{al_nth(int64_t{0}, chk61_src), rop, k, aval, true};
          } else {
            return nullptr;
          }
        } else {
          const auto el = [&]() -> AlVal {
            if (al_truthy(aval)) {
              if (al_equal(xa_air_opt_loop_def_op(eop, fx), "l.shl") &&
                al_equal(al_nth(int64_t{1}, xa_air_opt_loop_def_args(eop, fx)), al_list(al_sym("imm-i"), int64_t{3}))) {
                return al_nth(int64_t{0}, xa_air_opt_loop_def_args(eop, fx));
              } else {
                return nullptr;
              }
            } else {
              return eop;
            }
          }();
          const auto src = al_if(al_is_null(el), [&]() { return nullptr; }, [&]() { return xa_air_opt_lv_loadx_op(el, "i64", int64_t{8}, int64_t{11}, "i64-vec", lp, iv, fx); });
          if (al_is_null(src)) {
            return nullptr;
          } else {
            return std::vector<AlVal>{src, rop, k, aval, nullptr};
          }
        }
      }
    }
  }
}

/// True when `cond-op` is `(l.eq (l.and rvar 7) 0)` (fixnum low-tag check).
[[nodiscard]] AlVal xa_air_opt_lv_fix_tag_cond_p(auto cond_op, auto rvar, auto fx) {
  if (!(al_equal(xa_air_opt_loop_def_op(cond_op, fx), "l.eq"))) {
    return nullptr;
  } else {
    const auto ea = xa_air_opt_loop_def_args(cond_op, fx);
    const auto m = [&]() -> AlVal {
      if (al_equal(al_nth(int64_t{1}, ea), al_list(al_sym("imm-i"), int64_t{0}))) {
        return al_nth(int64_t{0}, ea);
      } else if (al_equal(al_nth(int64_t{0}, ea), al_list(al_sym("imm-i"), int64_t{0}))) {
        return al_nth(int64_t{1}, ea);
      } else {
        return nullptr;
      }
    }();
    const auto ma = al_if(((!al_is_null(m)) && al_equal(xa_air_opt_loop_def_op(m, fx), "l.and")), [&]() { return xa_air_opt_loop_def_args(m, fx); }, [&]() { return nullptr; });
    return ((!al_is_null(ma)) &&
      ((al_equal(al_nth(int64_t{0}, ma), rvar) &&
          al_equal(al_nth(int64_t{1}, ma), al_list(al_sym("imm-i"), int64_t{7}))) ||
        (al_equal(al_nth(int64_t{1}, ma), rvar) &&
          al_equal(al_nth(int64_t{0}, ma), al_list(al_sym("imm-i"), int64_t{7})))));
  }
}

/// Parses the 61-bit fixnum range branch `targs` of an `i64-vec-ref` load block: either the `l.mul.ovf ld 8` form
/// (`(br ov cold ok)`) or the `l.eq (l.sar (l.shl ld 3) 3) ld` form (`(br ok ok cold)`). Returns `(src sh-op okb slb)`
/// or nil.
[[nodiscard]] AlVal xa_air_opt_lv_chk61_branch(auto targs, auto lp, auto iv, auto fx) {
  const auto blkidx = al_at_c<1>(fx);
  const auto c = al_nth(int64_t{0}, targs);
  const auto cop = xa_air_opt_loop_def_op(c, fx);
  if (al_equal(cop, "l.mul.ovf")) {
    const auto cins = xa_air_opt_loop_def(al_nth(int64_t{1}, c), fx);
    const auto ca = al_if(al_is_null(cins), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(cins); });
    const auto ds = al_if(al_is_null(cins), [&]() { return nullptr; }, [&]() { return xa_air_inst_dsts(cins); });
    const auto ld_op = [&]() -> AlVal {
      if ((xa_list_len(ca) == int64_t{2}) &&
        (xa_list_len(ds) == int64_t{2}) &&
        al_equal(al_nth(int64_t{0}, al_nth(int64_t{1}, ds)), al_nth(int64_t{1}, c)) &&
        al_equal(xa_air_opt_loop_imm(al_nth(int64_t{1}, ca)), int64_t{8})) {
        return al_nth(int64_t{0}, ca);
      } else {
        return nullptr;
      }
    }();
    const auto src = al_if(al_is_null(ld_op), [&]() { return nullptr; }, [&]() { return xa_air_opt_lv_loadx_op(ld_op, "i64", int64_t{8}, int64_t{11}, "i64-vec", lp, iv, fx); });
    if (al_is_null(src)) {
      return nullptr;
    } else {
      return al_list(
        src,
        al_list(al_sym("var"), al_nth(int64_t{0}, al_nth(int64_t{0}, ds))),
        al_get(blkidx, al_nth(int64_t{1}, al_nth(int64_t{2}, targs))),
        al_get(blkidx, al_nth(int64_t{1}, al_nth(int64_t{1}, targs)))
      );
    }
  } else if (al_equal(cop, "l.eq")) {
    const auto eqa = xa_air_opt_loop_def_args(c, fx);
    const auto sar_op = al_nth(int64_t{0}, eqa);
    const auto ld_op = al_nth(int64_t{1}, eqa);
    const auto sh_op = [&]() -> AlVal {
      if (al_equal(xa_air_opt_loop_def_op(sar_op, fx), "l.sar") &&
        al_equal(al_nth(int64_t{1}, xa_air_opt_loop_def_args(sar_op, fx)), al_list(al_sym("imm-i"), int64_t{3}))) {
        return al_nth(int64_t{0}, xa_air_opt_loop_def_args(sar_op, fx));
      } else {
        return nullptr;
      }
    }();
    const auto src = [&]() -> AlVal {
      if ((!al_is_null(sh_op)) &&
        al_equal(xa_air_opt_loop_def_op(sh_op, fx), "l.shl") &&
        al_equal(al_nth(int64_t{1}, xa_air_opt_loop_def_args(sh_op, fx)), al_list(al_sym("imm-i"), int64_t{3})) &&
        al_equal(al_nth(int64_t{0}, xa_air_opt_loop_def_args(sh_op, fx)), ld_op)) {
        return xa_air_opt_lv_loadx_op(ld_op, "i64", int64_t{8}, int64_t{11}, "i64-vec", lp, iv, fx);
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(src)) {
      return nullptr;
    } else {
      return al_list(
        src,
        sh_op,
        al_get(blkidx, al_nth(int64_t{1}, al_nth(int64_t{1}, targs))),
        al_get(blkidx, al_nth(int64_t{1}, al_nth(int64_t{2}, targs)))
      );
    }
  } else {
    return nullptr;
  }
}

/// Recognizes a user-level `i64-vec-ref` reduction with the 61-bit fixnum check (either the 6-block returning-call
/// form `lb_3`/`lb_0`/`lb_1`/`lb_4`/`lb_5` or the 3-block direct-trap form): returns `#(src rop acc-idx t t)` or nil.
[[nodiscard]] AlVal xa_air_opt_lv_match_red_chk61(auto lp, auto iv, auto fx) {
  const auto blocks = al_at_c<0>(fx);
  const auto blkidx = al_at_c<1>(fx);
  const auto nb = xa_list_len(al_at_c<2>(lp));
  const auto tbid = al_get(blkidx, al_nth(int64_t{1}, al_at_c<6>(iv)));
  const auto tblk = al_if(al_is_int(tbid), [&]() { return al_vec_ref(blocks, tbid); }, [&]() { return nullptr; });
  const auto tterm = al_if(al_is_null(tblk), [&]() { return nullptr; }, [&]() { return xa_air_blk_term(tblk); });
  const auto targs = al_if(al_is_null(tterm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tterm); });
  const auto br61 = [&]() -> AlVal {
    if (((nb == int64_t{6}) || (nb == int64_t{3})) &&
      (!al_is_null(tblk)) &&
      al_truthy(xa_air_opt_lv_noncold_pure_p(al_at_c<2>(lp), blocks)) &&
      al_equal(xa_air_opt_lv_mem_counts(
        xa_air_blk_insts(tblk),
        int64_t{0},
        al_len(xa_air_blk_insts(tblk)),
        int64_t{0},
        int64_t{0}
      ), al_cons(int64_t{1}, int64_t{0})) &&
      (!al_is_null(tterm)) &&
      al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tterm)), "br")) {
      return xa_air_opt_lv_chk61_branch(targs, lp, iv, fx);
    } else {
      return nullptr;
    }
  }();
  if (al_is_null(br61)) {
    return nullptr;
  } else {
    const auto src = al_nth(int64_t{0}, br61);
    const auto sh_op = al_nth(int64_t{1}, br61);
    const auto okb = al_nth(int64_t{2}, br61);
    const auto slb = al_nth(int64_t{3}, br61);
    const auto lbid = al_at_c<3>(lp);
    const auto lblk = al_vec_ref(blocks, lbid);
    if (!((!al_is_null(src)) &&
      al_is_int(okb) &&
      al_is_int(slb) &&
      al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(blocks, slb)), "cold")))) {
      return nullptr;
    } else if ((nb == int64_t{3}) && (okb == lbid) && al_truthy(xa_air_opt_lv_trap_blk_p(slb, blocks))) {
      return xa_air_opt_lv_find_red_param(
        xa_air_blk_params(al_vec_ref(blocks, al_at_c<0>(lp))),
        int64_t{0},
        lp,
        iv,
        fx,
        al_list(src, sh_op)
      );
    } else if (!(nb == int64_t{6})) {
      return nullptr;
    } else {
      const auto okt = xa_air_blk_term(al_vec_ref(blocks, okb));
      const auto ok_ref = [&]() -> AlVal {
        if ((!al_is_null(okt)) &&
          al_equal(xa_air_opt_licm_opstr(xa_air_term_op(okt)), "jump") &&
          (xa_list_len(xa_air_term_args(okt)) == int64_t{1})) {
          return al_head(xa_air_term_args(okt));
        } else {
          return nullptr;
        }
      }();
      const auto ok_arg = al_if(((!al_is_null(ok_ref)) && (xa_list_len(al_nth(int64_t{2}, ok_ref)) == int64_t{1})), [&]() { return al_head(al_nth(int64_t{2}, ok_ref)); }, [&]() { return nullptr; });
      const auto ok_box_p = ((!al_is_null(ok_arg)) &&
        al_equal(xa_air_opt_loop_def_op(ok_arg, fx), "l.fix.word") &&
        al_equal(xa_air_opt_loop_def_args(ok_arg, fx), al_list(sh_op)));
      const auto jbid = al_if(al_truthy(ok_box_p), [&]() { return al_get(blkidx, al_nth(int64_t{1}, ok_ref)); }, [&]() { return nullptr; });
      const auto jblk = al_if(al_is_int(jbid), [&]() { return al_vec_ref(blocks, jbid); }, [&]() { return nullptr; });
      const auto jps = al_if(al_is_null(jblk), [&]() { return nullptr; }, [&]() { return xa_air_blk_params(jblk); });
      const auto jterm = al_if(al_is_null(jblk), [&]() { return nullptr; }, [&]() { return xa_air_blk_term(jblk); });
      const auto jargs = al_if(al_is_null(jterm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(jterm); });
      if (!((!al_is_null(jblk)) &&
        (xa_list_len(jps) == int64_t{1}) &&
        (!al_is_null(jterm)) &&
        al_equal(xa_air_opt_licm_opstr(xa_air_term_op(jterm)), "br") &&
        al_equal(al_nth(int64_t{1}, al_nth(int64_t{1}, jargs)), xa_air_blk_name(lblk)) &&
        al_truthy(xa_air_opt_lv_trap_blk_p(
          al_get(blkidx, al_nth(int64_t{1}, al_nth(int64_t{2}, jargs))),
          blocks
        )))) {
        return nullptr;
      } else {
        const auto rvar = xa_air_opt_lv_find_val_bits(
          xa_air_blk_insts(jblk),
          int64_t{0},
          al_len(xa_air_blk_insts(jblk)),
          al_nth(int64_t{0}, al_head(jps))
        );
        if (al_is_null(rvar) ||
          (!(al_truthy(xa_air_opt_lv_fix_tag_cond_p(al_nth(int64_t{0}, jargs), rvar, fx))))) {
          return nullptr;
        } else {
          return xa_air_opt_lv_find_red_param(
            xa_air_blk_params(al_vec_ref(blocks, al_at_c<0>(lp))),
            int64_t{0},
            lp,
            iv,
            fx,
            al_list(src, rvar)
          );
        }
      }
    }
  }
}

/// True when block id `bid` is a cold trap block (single `trap` terminator, no instructions).
[[nodiscard]] AlVal xa_air_opt_lv_trap_blk_p(auto bid, auto blocks) {
  if (!al_is_int(bid)) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blocks, bid);
    const auto term = xa_air_blk_term(blk);
    return ((al_len(xa_air_blk_insts(blk)) == int64_t{0}) &&
      (!al_is_null(term)) &&
      al_equal(xa_air_opt_licm_opstr(xa_air_term_op(term)), "trap"));
  }
}

/// Finds `(l.val.bits vn)`.
[[nodiscard]] AlVal xa_air_opt_lv_find_val_bits(auto insts, int64_t i, int64_t n, auto vn) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(insts, i);
    if (al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.val.bits") &&
      al_equal(al_head(xa_air_inst_args(ins)), al_list(al_sym("var"), vn))) {
      return al_list(al_sym("var"), al_nth(int64_t{0}, al_head(xa_air_inst_dsts(ins))));
    } else {
      return xa_air_opt_lv_find_val_bits(insts, al_fx_add(i, int64_t{1}), n, vn);
    }
  }
}

/// Emits the 2-wide `v2i64` integer reduction loop in front of `lp`: returns `(new-fn . vhdr-name)` or nil.
[[nodiscard]] AlVal xa_air_opt_lv_emit_i64_red(auto fn, auto fx, auto lp, auto iv, auto spec) {
  const auto dk = xa_air_opt_loop_disp(lp, fx, AlMap{});
  const auto am = al_at_c<2>(dk);
  const auto pr = xa_air_opt_lv_pre_range(lp, iv, fx, dk, int64_t{2});
  const auto msrc = al_if(al_is_null(pr), [&]() { return nullptr; }, [&]() { return xa_air_opt_loop_mat(al_at_c<0>(spec), lp, fx, am, al_at_c<4>(pr), int64_t{0}); });
  if (al_is_null(msrc)) {
    return nullptr;
  } else {
    const auto cl = xa_air_opt_lv_chk_len(al_head(msrc), int64_t{3}, al_at_c<3>(pr), al_tail(msrc), fx);
    const auto rop = al_at_c<1>(spec);
    const auto chk61 = al_at_c<4>(spec);
    const auto idv = (al_equal(rop, "l.and") ? int64_t{-1} : int64_t{0});
    const auto vid = xa_air_opt_loop_emit(
      al_tail(cl),
      "lv_vi",
      al_list(al_sym("vec"), "i64", int64_t{2}),
      "v.broadcast",
      al_list(
        al_list(al_sym("imm-type"), al_list(al_sym("vec"), "i64", int64_t{2})),
        al_list(al_sym("imm-i"), idv)
      ),
      fx
    );
    const auto vb = [&]() -> AlVal {
      if (al_truthy(chk61)) {
        return xa_air_opt_loop_emit(
          al_tail(vid),
          "lv_vb",
          al_list(al_sym("vec"), "i64", int64_t{2}),
          "v.broadcast",
          al_list(
            al_list(al_sym("imm-type"), al_list(al_sym("vec"), "i64", int64_t{2})),
            al_list(al_sym("imm-i"), int64_t{1152921504606846976LL})
          ),
          fx
        );
      } else {
        return al_cons(nullptr, al_tail(vid));
      }
    }();
    const auto vz = [&]() -> AlVal {
      if (al_truthy(chk61)) {
        return xa_air_opt_loop_emit(
          al_tail(vb),
          "lv_vz",
          al_list(al_sym("vec"), "i64", int64_t{2}),
          "v.broadcast",
          al_list(
            al_list(al_sym("imm-type"), al_list(al_sym("vec"), "i64", int64_t{2})),
            al_list(al_sym("imm-i"), int64_t{0})
          ),
          fx
        );
      } else {
        return al_cons(nullptr, al_tail(vb));
      }
    }();
    const auto all = xa_air_opt_loop_all(al_cons(al_head(cl), al_at_c<0>(pr)), al_tail(vz), fx);
    const auto tk0 = al_at_c<1>(al_tail(all));
    const auto vb_nm = xa_air_opt_loop_fresh_blk(al_at_c<5>(lp), "_vb", int64_t{0}, al_at_c<1>(fx), tk0);
    const auto ve_nm = xa_air_opt_loop_fresh_blk(
      al_at_c<5>(lp),
      "_ve",
      int64_t{0},
      al_at_c<1>(fx),
      al_put(tk0, vb_nm, true)
    );
    const auto va_nm = xa_air_opt_licm_fresh(
      "lv_va",
      "_",
      int64_t{0},
      al_at_c<2>(fx),
      al_put(al_put(tk0, vb_nm, true), ve_nm, true)
    );
    const auto vo_nm = [&]() -> AlVal {
      if (al_truthy(chk61)) {
        return xa_air_opt_licm_fresh(
          "lv_vo",
          "_",
          int64_t{0},
          al_at_c<2>(fx),
          al_put(al_put(al_put(tk0, vb_nm, true), ve_nm, true), va_nm, true)
        );
      } else {
        return nullptr;
      }
    }();
    const auto eps = [&]() -> AlVal {
      if (al_truthy(chk61)) {
        return al_list(
          al_list(va_nm, al_list(al_sym("vec"), "i64", int64_t{2})),
          al_list(vo_nm, al_list(al_sym("vec"), "i64", int64_t{2}))
        );
      } else {
        return al_list(al_list(va_nm, al_list(al_sym("vec"), "i64", int64_t{2})));
      }
    }();
    const auto tk1 = al_if(al_truthy(chk61), [&]() { return al_put(al_put(al_put(al_put(tk0, vb_nm, true), ve_nm, true), va_nm, true), vo_nm, true); }, [&]() { return al_put(al_put(al_put(tk0, vb_nm, true), ve_nm, true), va_nm, true); });
    const auto vh = xa_air_opt_lv_mk_vhdr(lp, iv, fx, al_at_c<1>(pr), eps, vb_nm, ve_nm, tk1);
    const auto vbody = xa_air_opt_lv_i64_red_body(
      vb_nm,
      al_nth(int64_t{1}, vh),
      al_nth(int64_t{2}, vh),
      al_nth(int64_t{3}, vh),
      al_nth(int64_t{4}, vh),
      al_head(msrc),
      al_head(vb),
      iv,
      spec,
      fx,
      al_nth(int64_t{5}, vh)
    );
    const auto dps = xa_air_opt_loop_param_vars(al_at_c<1>(dk), nullptr);
    const auto vexit = xa_air_opt_lv_i64_red_exit(
      ve_nm,
      lp,
      al_nth(int64_t{2}, vh),
      al_nth(int64_t{3}, vh),
      dps,
      iv,
      spec,
      fx,
      al_tail(vbody)
    );
    const auto init_e = al_if(al_truthy(chk61), [&]() { return al_list(al_head(vid), al_head(vz)); }, [&]() { return al_list(al_head(vid)); });
    const auto dterm = xa_air_mk_term(
      "br",
      al_list(
        al_head(all),
        al_list(al_sym("blk-ref"), al_nth(int64_t{1}, vh), al_append(dps, init_e)),
        al_list(al_sym("blk-ref"), al_at_c<5>(lp), dps)
      ),
      nullptr,
      nullptr
    );
    const auto dblk = xa_air_opt_loop_disp_blk(dk, al_tail(all), dterm);
    return al_cons(xa_air_opt_loop_assemble(
      fn,
      fx,
      lp,
      AlMap{},
      al_list(dblk, al_nth(int64_t{0}, vh), al_head(vbody), vexit),
      al_at_c<0>(dk)
    ), al_nth(int64_t{1}, vh));
  }
}

/// Builds the 2-wide `v2i64` loop body block for `i64-vec` reduction: returns `(blk . taken)`.
[[nodiscard]] AlVal xa_air_opt_lv_i64_red_body(auto vb_nm, auto vh_nm, auto hvars, auto evars, auto xv, auto msrc, auto vbias, auto iv, auto spec, auto fx, auto taken) {
  const auto ms0 = xa_air_opt_loop_ms(taken);
  const auto boff = [&]() -> AlVal {
    if (al_truthy(al_at_c<2>(iv))) {
      return xa_air_opt_loop_emit(
        ms0,
        "lv_of",
        "i64",
        "l.add",
        al_list(xv, al_list(al_sym("imm-i"), int64_t{11})),
        fx
      );
    } else {
      const auto sh = xa_air_opt_loop_emit(
        ms0,
        "lv_sh",
        "i64",
        "l.shl",
        al_list(xv, al_list(al_sym("imm-i"), int64_t{3})),
        fx
      );
      return xa_air_opt_loop_emit(
        al_tail(sh),
        "lv_of",
        "i64",
        "l.add",
        al_list(al_head(sh), al_list(al_sym("imm-i"), int64_t{11})),
        fx
      );
    }
  }();
  const auto ld = xa_air_opt_loop_emit(
    al_tail(boff),
    "lv_ld",
    al_list(al_sym("vec"), "i64", int64_t{2}),
    "v.load",
    al_list(
      al_list(al_sym("imm-type"), al_list(al_sym("vec"), "i64", int64_t{2})),
      msrc,
      al_head(boff)
    ),
    fx
  );
  const auto vop = xa_air_opt_lv_red_vop(al_at_c<1>(spec));
  const auto va2 = xa_air_opt_loop_emit(
    al_tail(ld),
    "lv_va",
    al_list(al_sym("vec"), "i64", int64_t{2}),
    vop,
    al_list(al_nth(int64_t{0}, evars), al_head(ld)),
    fx
  );
  const auto vo2 = [&]() -> AlVal {
    if (al_truthy(al_at_c<4>(spec))) {
      const auto bt = xa_air_opt_loop_emit(
        al_tail(va2),
        "lv_bt",
        al_list(al_sym("vec"), "i64", int64_t{2}),
        "v.add",
        al_list(al_head(ld), vbias),
        fx
      );
      return xa_air_opt_loop_emit(
        al_tail(bt),
        "lv_vo",
        al_list(al_sym("vec"), "i64", int64_t{2}),
        "v.or",
        al_list(al_nth(int64_t{1}, evars), al_head(bt)),
        fx
      );
    } else {
      return al_cons(nullptr, al_tail(va2));
    }
  }();
  const auto in = xa_air_opt_lv_step_iv(xv, iv, int64_t{2}, al_tail(vo2), fx);
  const auto args1 = xa_air_opt_lv_set_nth(hvars, al_at_c<0>(iv), al_head(in), int64_t{0}, nullptr);
  const auto eargs = al_if(al_truthy(al_at_c<4>(spec)), [&]() { return al_list(al_head(va2), al_head(vo2)); }, [&]() { return al_list(al_head(va2)); });
  const auto blk = xa_air_mk_blk(
    int64_t{-1},
    vb_nm,
    nullptr,
    xa_air_list_to_vec(al_reverse(al_at_c<0>(al_tail(in)))),
    xa_air_opt_loop_jump(al_list(al_sym("blk-ref"), vh_nm, al_append(args1, eargs))),
    nullptr
  );
  return al_cons(blk, al_at_c<1>(al_tail(in)));
}

/// Builds the `v2i64` horizontal reduction + optional 61-bit trap-check exit block jumping to scalar `H`.
[[nodiscard]] AlVal xa_air_opt_lv_i64_red_exit(auto ve_nm, auto lp, [[maybe_unused]] auto hvars, [[maybe_unused]] auto evars, auto dps, [[maybe_unused]] auto iv, auto spec, auto fx, auto taken) {
  const auto hps = xa_air_blk_params(al_vec_ref(al_at_c<0>(fx), al_at_c<0>(lp)));
  const auto r = xa_air_opt_loop_name_vals(hps, fx, AlMap{}, taken);
  const auto eps0 = xa_air_opt_loop_ren_params(hps, al_head(r), nullptr);
  const auto hvs = xa_air_opt_loop_param_vars(eps0, nullptr);
  const auto va_n = xa_air_opt_licm_fresh("lv_ea", "_", int64_t{0}, al_at_c<2>(fx), al_tail(r));
  const auto tk1 = al_put(al_tail(r), va_n, true);
  const auto vo_n = al_if(al_truthy(al_at_c<4>(spec)), [&]() { return xa_air_opt_licm_fresh("lv_eo", "_", int64_t{0}, al_at_c<2>(fx), tk1); }, [&]() { return nullptr; });
  const auto tk2 = al_if(al_truthy(al_at_c<4>(spec)), [&]() { return al_put(tk1, vo_n, true); }, [&]() { return tk1; });
  const auto epx = [&]() -> AlVal {
    if (al_truthy(al_at_c<4>(spec))) {
      return al_list(
        al_list(va_n, al_list(al_sym("vec"), "i64", int64_t{2})),
        al_list(vo_n, al_list(al_sym("vec"), "i64", int64_t{2}))
      );
    } else {
      return al_list(al_list(va_n, al_list(al_sym("vec"), "i64", int64_t{2})));
    }
  }();
  const auto ms0 = xa_air_opt_loop_ms(tk2);
  const auto rop = al_at_c<1>(spec);
  const auto e0 = xa_air_opt_loop_emit(
    ms0,
    "lv_e0",
    "i64",
    "v.extract",
    al_list(
      al_list(al_sym("imm-type"), "i64"),
      al_list(al_sym("var"), va_n),
      al_list(al_sym("imm-i"), int64_t{0})
    ),
    fx
  );
  const auto e1 = xa_air_opt_loop_emit(
    al_tail(e0),
    "lv_e1",
    "i64",
    "v.extract",
    al_list(
      al_list(al_sym("imm-type"), "i64"),
      al_list(al_sym("var"), va_n),
      al_list(al_sym("imm-i"), int64_t{1})
    ),
    fx
  );
  const auto rd = xa_air_opt_loop_emit(
    al_tail(e1),
    "lv_rd",
    "i64",
    rop,
    al_list(al_head(e0), al_head(e1)),
    fx
  );
  const auto aidx = al_at_c<2>(spec);
  const auto av = al_nth(aidx, hvs);
  const auto comb = [&]() -> AlVal {
    if (al_truthy(al_at_c<3>(spec))) {
      const auto r8 = xa_air_opt_loop_emit(
        al_tail(rd),
        "lv_r8",
        "i64",
        "l.shl",
        al_list(al_head(rd), al_list(al_sym("imm-i"), int64_t{3})),
        fx
      );
      const auto ab = xa_air_opt_loop_emit(al_tail(r8), "lv_ab", "i64", "l.val.bits", al_list(av), fx);
      const auto ac = xa_air_opt_loop_emit(
        al_tail(ab),
        "lv_ac",
        "i64",
        rop,
        al_list(al_head(ab), al_head(r8)),
        fx
      );
      return xa_air_opt_loop_emit(
        al_tail(ac),
        "lv_af",
        "val",
        "l.fix.word",
        al_list(al_head(ac)),
        fx
      );
    } else {
      return xa_air_opt_loop_emit(al_tail(rd), "lv_ac", "i64", rop, al_list(av, al_head(rd)), fx);
    }
  }();
  const auto rem_args = xa_air_opt_lv_set_nth(hvs, aidx, al_head(comb), int64_t{0}, nullptr);
  if (!al_truthy(al_at_c<4>(spec))) {
    return xa_air_mk_blk(
      int64_t{-1},
      ve_nm,
      al_append(eps0, epx),
      xa_air_list_to_vec(al_reverse(al_at_c<0>(al_tail(comb)))),
      xa_air_opt_loop_jump(al_list(al_sym("blk-ref"), al_at_c<5>(lp), rem_args)),
      nullptr
    );
  } else {
    const auto o0 = xa_air_opt_loop_emit(
      al_tail(comb),
      "lv_o0",
      "i64",
      "v.extract",
      al_list(
        al_list(al_sym("imm-type"), "i64"),
        al_list(al_sym("var"), vo_n),
        al_list(al_sym("imm-i"), int64_t{0})
      ),
      fx
    );
    const auto o1 = xa_air_opt_loop_emit(
      al_tail(o0),
      "lv_o1",
      "i64",
      "v.extract",
      al_list(
        al_list(al_sym("imm-type"), "i64"),
        al_list(al_sym("var"), vo_n),
        al_list(al_sym("imm-i"), int64_t{1})
      ),
      fx
    );
    const auto oo = xa_air_opt_loop_emit(
      al_tail(o1),
      "lv_oo",
      "i64",
      "l.or",
      al_list(al_head(o0), al_head(o1)),
      fx
    );
    const auto om = xa_air_opt_loop_emit(
      al_tail(oo),
      "lv_om",
      "i64",
      "l.and",
      al_list(al_head(oo), al_list(al_sym("imm-i"), int64_t{-2305843009213693952LL})),
      fx
    );
    const auto ok = xa_air_opt_loop_emit(
      al_tail(om),
      "lv_ok",
      "b1",
      "l.eq",
      al_list(al_head(om), al_list(al_sym("imm-i"), int64_t{0})),
      fx
    );
    return xa_air_mk_blk(
      int64_t{-1},
      ve_nm,
      al_append(eps0, epx),
      xa_air_list_to_vec(al_reverse(al_at_c<0>(al_tail(ok)))),
      xa_air_mk_term(
        "br",
        al_list(
          al_head(ok),
          al_list(al_sym("blk-ref"), al_at_c<5>(lp), rem_args),
          al_list(al_sym("blk-ref"), al_at_c<5>(lp), dps)
        ),
        nullptr,
        nullptr
      ),
      nullptr
    );
  }
}

/// Maps scalar elementwise op to SIMD op for element type `ety`, or nil. `f64` lanes also map `l.fdiv` / `l.fsqrt` to
/// `v.div` / `v.sqrt` (`divpd`/`sqrtpd`, `fdiv`/`fsqrt` .2d, `f64x2.div`/`.sqrt`), each lane exactly the scalar op.
[[nodiscard]] AlVal xa_air_opt_lv_map_vop(auto op, auto ety) {
  if (al_equal(ety, "f64") && al_equal(op, "l.fdiv")) {
    return "v.div";
  } else if (al_equal(ety, "f64") && al_equal(op, "l.fsqrt")) {
    return "v.sqrt";
  } else if (al_equal(ety, "f64") || al_equal(ety, "f32")) {
    if (al_equal(op, "l.fadd")) {
      return "v.add";
    } else if (al_equal(op, "l.fsub")) {
      return "v.sub";
    } else if (al_equal(op, "l.fmul")) {
      return "v.mul";
    } else if (al_equal(op, "l.fmin")) {
      return "v.min";
    } else if (al_equal(op, "l.fmax")) {
      return "v.max";
    } else if (al_equal(op, "l.fma")) {
      return "v.fma";
    } else {
      return nullptr;
    }
  } else if (al_equal(ety, "i64")) {
    if (al_equal(op, "l.add")) {
      return "v.add";
    } else if (al_equal(op, "l.sub")) {
      return "v.sub";
    } else if (al_equal(op, "l.xor")) {
      return "v.xor";
    } else if (al_equal(op, "l.and")) {
      return "v.and";
    } else if (al_equal(op, "l.or")) {
      return "v.or";
    } else {
      return nullptr;
    }
  } else if (al_equal(ety, "i32")) {
    if (al_equal(op, "l.add")) {
      return "v.add";
    } else if (al_equal(op, "l.sub")) {
      return "v.sub";
    } else if (al_equal(op, "l.mul")) {
      return "v.mul";
    } else if (al_equal(op, "l.xor")) {
      return "v.xor";
    } else if (al_equal(op, "l.and")) {
      return "v.and";
    } else if (al_equal(op, "l.or")) {
      return "v.or";
    } else {
      return nullptr;
    }
  } else if (al_equal(ety, "i8")) {
    if (al_equal(op, "l.xor")) {
      return "v.xor";
    } else if (al_equal(op, "l.and")) {
      return "v.and";
    } else if (al_equal(op, "l.or")) {
      return "v.or";
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Matches one leaf of an elementwise map expression: `('vec base-op)` for a contiguous load or `('sc inv-op tag-p)`
/// for a loop-invariant scalar, else nil.
[[nodiscard]] AlVal xa_air_opt_lv_map_leaf(auto a, auto ety, auto kind, int64_t sc, auto tag_p, auto lp, auto iv, auto fx) {
  if (al_equal(ety, "i8")) {
    const auto bo = xa_air_opt_lv_byte_op(a, kind, int64_t{11}, lp, iv, fx);
    if ((!al_is_null(bo)) && al_equal(al_tail(bo), tag_p)) {
      return al_list(al_sym("vec"), al_head(bo));
    } else if (al_truthy(xa_air_opt_loop_inv_i64_p(a, lp, fx))) {
      return al_list(al_sym("sc"), a, tag_p);
    } else {
      return nullptr;
    }
  } else if (al_equal(ety, "f32")) {
    const auto b = xa_air_opt_lv_f32_load(a, lp, iv, fx);
    if (!al_is_null(b)) {
      return al_list(al_sym("vec"), b);
    } else if (((!al_truthy(xa_air_opt_licm_var_p(a))) ||
        al_equal(xa_air_opt_licm_type_of(al_nth(int64_t{1}, a), al_at_c<2>(fx)), "f64")) &&
      al_truthy(xa_air_opt_loop_inv_p(a, lp, fx))) {
      return al_list(al_sym("sc"), a, nullptr);
    } else {
      return nullptr;
    }
  } else if (al_equal(ety, "i32")) {
    const auto b = xa_air_opt_lv_i32_load(a, tag_p, lp, iv, fx);
    if (!al_is_null(b)) {
      return al_list(al_sym("vec"), b);
    } else if (al_truthy(xa_air_opt_loop_inv_i64_p(a, lp, fx))) {
      return al_list(al_sym("sc"), a, tag_p);
    } else {
      return nullptr;
    }
  } else {
    const auto b = xa_air_opt_lv_loadx_op(a, ety, sc, int64_t{11}, kind, lp, iv, fx);
    if (!al_is_null(b)) {
      return al_list(al_sym("vec"), b);
    } else if (((!al_truthy(xa_air_opt_licm_var_p(a))) ||
        al_equal(xa_air_opt_licm_type_of(al_nth(int64_t{1}, a), al_at_c<2>(fx)), ety)) &&
      al_truthy(xa_air_opt_loop_inv_p(a, lp, fx))) {
      return al_list(al_sym("sc"), a, nullptr);
    } else {
      return nullptr;
    }
  }
}

/// Sole argument of an exact typed conversion `a`, or nil; this checks the SSA destination type as well as the opcode.
[[nodiscard]] AlVal xa_air_opt_lv_cvt_arg(auto a, auto op, auto ty, auto fx) {
  const auto args = [&]() -> AlVal {
    if (al_truthy(xa_air_opt_licm_var_p(a)) &&
      al_equal(xa_air_opt_licm_type_of(al_nth(int64_t{1}, a), al_at_c<2>(fx)), ty) &&
      al_equal(xa_air_opt_loop_def_op(a, fx), op)) {
      return xa_air_opt_loop_def_args(a, fx);
    } else {
      return nullptr;
    }
  }();
  if (al_is_pair(args) && (xa_list_len(args) == int64_t{1})) {
    return al_head(args);
  } else {
    return nullptr;
  }
}

/// Peel only the H2L store chain `f32(f64(f32 FMA/FMSUB))`, returning the fused value or nil. The widening is exact
/// and the narrowing returns that f32 lane, with NaNs already quiet by the FMA. No instruction is changed or deleted.
[[nodiscard]] AlVal xa_air_opt_lv_f32_fused_root(auto a, auto lp, auto fx) {
  const auto w0 = xa_air_opt_lv_cvt_arg(a, "l.cvt.f32.f64", "f32", fx);
  const auto w = al_if(al_truthy(w0), [&]() { return xa_air_opt_lv_follow_1pred(w0, lp, fx); }, [&]() { return nullptr; });
  const auto f0 = al_if(al_truthy(w), [&]() { return xa_air_opt_lv_cvt_arg(w, "l.cvt.f64.f32", "f64", fx); }, [&]() { return nullptr; });
  const auto f = al_if(al_truthy(f0), [&]() { return xa_air_opt_lv_follow_1pred(f0, lp, fx); }, [&]() { return nullptr; });
  if (al_truthy(f) &&
    al_truthy(xa_air_opt_licm_var_p(f)) &&
    al_equal(xa_air_opt_licm_type_of(al_nth(int64_t{1}, f), al_at_c<2>(fx)), "f32") &&
    (al_equal(xa_air_opt_loop_def_op(f, fx), "l.fma") ||
      al_equal(xa_air_opt_loop_def_op(f, fx), "l.fmsub"))) {
    return f;
  } else {
    return nullptr;
  }
}

/// Matches a masked wrapping byte add `((a + b) & 255)` (or tagged `& 2040`) for `u8-vec` maps: returns `('bin "v.add" l0 l1)` or nil.
// local
[[nodiscard]] AlVal xa_air_opt_lv_match_u8_add(auto op, auto args, auto tag_p, auto lp, auto iv, auto fx) {
  const auto mask = (al_truthy(tag_p) ? int64_t{2040} : int64_t{255});
  const auto m1 = (al_equal(op, "l.and") &&
    (xa_list_len(args) == int64_t{2}) &&
    al_equal(xa_air_opt_loop_imm(al_nth(int64_t{1}, args)), mask));
  const auto m0 = ((!al_truthy(m1)) &&
    al_equal(op, "l.and") &&
    (xa_list_len(args) == int64_t{2}) &&
    al_equal(xa_air_opt_loop_imm(al_nth(int64_t{0}, args)), mask));
  const auto in = [&]() -> AlVal {
    if (al_truthy(m1)) {
      return al_nth(int64_t{0}, args);
    } else if (al_truthy(m0)) {
      return al_nth(int64_t{1}, args);
    } else {
      return nullptr;
    }
  }();
  const auto ia = al_if(((!al_is_null(in)) && al_equal(xa_air_opt_loop_def_op(in, fx), "l.add")), [&]() { return xa_air_opt_loop_def_args(in, fx); }, [&]() { return nullptr; });
  if (!(xa_list_len(ia) == int64_t{2})) {
    return nullptr;
  } else {
    const auto l0 = xa_air_opt_lv_map_leaf(
      al_nth(int64_t{0}, ia),
      "i8",
      "u8-vec",
      int64_t{1},
      tag_p,
      lp,
      iv,
      fx
    );
    const auto l1 = xa_air_opt_lv_map_leaf(
      al_nth(int64_t{1}, ia),
      "i8",
      "u8-vec",
      int64_t{1},
      tag_p,
      lp,
      iv,
      fx
    );
    if ((!al_is_null(l0)) &&
      (!al_is_null(l1)) &&
      (al_eq(al_head(l0), al_sym("vec")) || al_eq(al_head(l1), al_sym("vec")))) {
      return al_list(al_sym("bin"), "v.add", l0, l1);
    } else {
      return nullptr;
    }
  }
}

/// Matches an elementwise map expression tree: a binary op, unfused axpy, or an already fused ternary op. A fused op
/// comes from an explicit builtin or fast H2L contraction, never from an unfused vector expression.
[[nodiscard]] AlVal xa_air_opt_lv_map_expr(auto val, auto ety, auto kind, int64_t sc, auto lp, auto iv, auto fx) {
  const auto v1 = xa_air_opt_lv_follow_1pred(val, lp, fx);
  const auto cv_p = (al_equal(ety, "f32") && al_equal(xa_air_opt_loop_def_op(v1, fx), "l.cvt.f32.f64"));
  const auto v2 = al_if(al_truthy(cv_p), [&]() { return xa_air_opt_lv_follow_1pred(al_head(xa_air_opt_loop_def_args(v1, fx)), lp, fx); }, [&]() { return v1; });
  const auto tr_p = ((al_equal(ety, "i8") || al_equal(ety, "i32")) &&
    al_equal(xa_air_opt_loop_def_op(v2, fx), "l.trunc"));
  const auto ta = al_if(al_truthy(tr_p), [&]() { return al_nth(int64_t{1}, xa_air_opt_loop_def_args(v2, fx)); }, [&]() { return v2; });
  const auto tag_p = al_and(
    tr_p,
    [&]() -> AlVal {
      return (al_equal(xa_air_opt_loop_def_op(ta, fx), "l.sar") &&
        al_equal(al_nth(int64_t{1}, xa_air_opt_loop_def_args(ta, fx)), al_list(al_sym("imm-i"), int64_t{3})));
    }
  );
  const auto fw = al_if(al_truthy(cv_p), [&]() { return xa_air_opt_lv_f32_fused_root(v1, lp, fx); }, [&]() { return nullptr; });
  const auto v0 = [&]() -> AlVal {
    if (al_truthy(fw)) {
      return fw;
    } else if (al_truthy(tag_p)) {
      return al_nth(int64_t{0}, xa_air_opt_loop_def_args(ta, fx));
    } else {
      return ta;
    }
  }();
  const auto op = xa_air_opt_loop_def_op(v0, fx);
  const auto vop = xa_air_opt_lv_map_vop(op, ety);
  const auto args = xa_air_opt_loop_def_args(v0, fx);
  if ((al_equal(op, "l.fma") || al_equal(op, "l.fmsub")) &&
    (xa_list_len(args) == int64_t{3}) &&
    (al_equal(ety, "f64") || (al_equal(ety, "f32") && ((!al_truthy(cv_p)) || al_truthy(fw)))) &&
    al_truthy(xa_air_opt_licm_var_p(v0)) &&
    al_equal(xa_air_opt_licm_type_of(al_nth(int64_t{1}, v0), al_at_c<2>(fx)), ety)) {
    return xa_air_opt_lv_map_fused(op, args, ety, kind, sc, lp, iv, fx);
  } else if (al_equal(ety, "i8") &&
    al_truthy(tr_p) &&
    al_equal(op, "l.and") &&
    (!(al_is_null(xa_air_opt_lv_match_u8_add(op, args, tag_p, lp, iv, fx))))) {
    return xa_air_opt_lv_match_u8_add(op, args, tag_p, lp, iv, fx);
  } else if (al_is_null(vop) || (!(xa_list_len(args) == int64_t{2}))) {
    return nullptr;
  } else if (al_equal(ety, "i32") && al_equal(op, "l.mul") && al_truthy(tag_p)) {
    return xa_air_opt_lv_match_i32_mul(
      al_nth(int64_t{0}, args),
      al_nth(int64_t{1}, args),
      lp,
      iv,
      fx
    );
  } else {
    const auto l0 = xa_air_opt_lv_map_leaf(al_nth(int64_t{0}, args), ety, kind, sc, tag_p, lp, iv, fx);
    const auto l1 = xa_air_opt_lv_map_leaf(al_nth(int64_t{1}, args), ety, kind, sc, tag_p, lp, iv, fx);
    if ((!al_is_null(l0)) &&
      (!al_is_null(l1)) &&
      (al_eq(al_head(l0), al_sym("vec")) || al_eq(al_head(l1), al_sym("vec")))) {
      return al_list(al_sym("bin"), vop, l0, l1);
    } else if (al_equal(ety, "f64") &&
      al_equal(op, "l.fadd") &&
      (!al_is_null(l1)) &&
      al_eq(al_head(l1), al_sym("vec"))) {
      return xa_air_opt_lv_match_axpy(
        al_nth(int64_t{0}, args),
        al_nth(int64_t{1}, l1),
        ety,
        kind,
        sc,
        nullptr,
        lp,
        iv,
        fx
      );
    } else if (al_equal(ety, "f64") &&
      al_equal(op, "l.fadd") &&
      (!al_is_null(l0)) &&
      al_eq(al_head(l0), al_sym("vec"))) {
      return xa_air_opt_lv_match_axpy(
        al_nth(int64_t{1}, args),
        al_nth(int64_t{1}, l0),
        ety,
        kind,
        sc,
        true,
        lp,
        iv,
        fx
      );
    } else {
      return nullptr;
    }
  }
}

/// Recognize three ordered scalar lanes, requiring at least one contiguous load.
[[nodiscard]] AlVal xa_air_opt_lv_map_fused(auto op, auto args, auto ety, auto kind, int64_t sc, auto lp, auto iv, auto fx) {
  const auto ls = xa_air_opt_lv_map_fused_leaves(args, ety, kind, sc, lp, iv, fx, nullptr);
  if (al_is_pair(ls) && al_is_pair(xa_air_opt_lv_fused_bases(ls, nullptr))) {
    return al_list(al_sym("fused"), op, ls);
  } else {
    return nullptr;
  }
}

/// Load base under the exact H2L f32 operand chain `f32(f64(l.loadx f32))`, or nil. A peeled lane must still quiet a
/// signaling NaN before FMA's operand selection.
[[nodiscard]] AlVal xa_air_opt_lv_f32_fused_load(auto a, auto kind, int64_t sc, auto lp, auto iv, auto fx) {
  const auto w0 = xa_air_opt_lv_cvt_arg(a, "l.cvt.f32.f64", "f32", fx);
  const auto w = al_if(al_truthy(w0), [&]() { return xa_air_opt_lv_follow_1pred(w0, lp, fx); }, [&]() { return nullptr; });
  const auto r0 = al_if(al_truthy(w), [&]() { return xa_air_opt_lv_cvt_arg(w, "l.cvt.f64.f32", "f64", fx); }, [&]() { return nullptr; });
  const auto r = al_if(al_truthy(r0), [&]() { return xa_air_opt_lv_follow_1pred(r0, lp, fx); }, [&]() { return nullptr; });
  if (al_truthy(r)) {
    return xa_air_opt_lv_loadx_op(r, "f32", sc, int64_t{11}, kind, lp, iv, fx);
  } else {
    return nullptr;
  }
}

/// One f32 fused leaf: a raw or exact-chain load, or an invariant f32 value retained as is (so an invariant
/// `l.cvt.f32.f64` keeps scalar rounding and NaN quieting, and is materialized only if its input is invariant).
[[nodiscard]] AlVal xa_air_opt_lv_f32_fused_leaf(auto a, auto kind, int64_t sc, auto lp, auto iv, auto fx) {
  const auto base = xa_air_opt_lv_loadx_op(a, "f32", sc, int64_t{11}, kind, lp, iv, fx);
  const auto quiet_base = al_if(al_truthy(base), [&]() { return nullptr; }, [&]() { return xa_air_opt_lv_f32_fused_load(a, kind, sc, lp, iv, fx); });
  if (al_truthy(base)) {
    return al_list(al_sym("vec"), base);
  } else if (al_truthy(quiet_base)) {
    return al_list(al_sym("vec"), quiet_base, true);
  } else if (al_truthy(xa_air_opt_licm_var_p(a)) &&
    al_equal(xa_air_opt_licm_type_of(al_nth(int64_t{1}, a), al_at_c<2>(fx)), "f32") &&
    al_truthy(xa_air_opt_loop_inv_p(a, lp, fx))) {
    return al_list(al_sym("sc"), a, nullptr);
  } else {
    return nullptr;
  }
}

/// Resolve the operands of an FMA map at its true lane width, preserving operand order.
[[nodiscard]] AlVal xa_air_opt_lv_map_fused_leaves(auto args, auto ety, auto kind, int64_t sc, auto lp, auto iv, auto fx, auto acc) {
  if (al_is_null(args)) {
    return al_reverse(acc);
  } else {
    const auto a = xa_air_opt_lv_follow_1pred(al_head(args), lp, fx);
    const auto l = al_if(al_equal(ety, "f32"), [&]() { return xa_air_opt_lv_f32_fused_leaf(a, kind, sc, lp, iv, fx); }, [&]() { return xa_air_opt_lv_map_leaf(a, ety, kind, sc, nullptr, lp, iv, fx); });
    if (al_is_null(l)) {
      return nullptr;
    } else {
      return xa_air_opt_lv_map_fused_leaves(
        al_tail(args),
        ety,
        kind,
        sc,
        lp,
        iv,
        fx,
        al_cons(l, acc)
      );
    }
  }
}

/// Collect fused map load bases in operand order for the ordinary range and alias checks.
[[nodiscard]] AlVal xa_air_opt_lv_fused_bases(auto ls, auto acc) {
  if (al_is_null(ls)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_lv_fused_bases(
      al_tail(ls),
      al_if(al_eq(al_head(al_head(ls)), al_sym("vec")), [&]() { return al_cons(al_nth(int64_t{1}, al_head(ls)), acc); }, [&]() { return acc; })
    );
  }
}

/// Matches tagged `i32` `fx*` (`l.mul` with one untagged and one tagged operand): returns `('bin "v.mul" l0 l1)` or nil.
[[nodiscard]] AlVal xa_air_opt_lv_match_i32_mul(auto a0, auto a1, auto lp, auto iv, auto fx) {
  const auto u0 = xa_air_opt_lv_map_leaf(a0, "i32", "i32-vec", int64_t{4}, nullptr, lp, iv, fx);
  const auto t1 = xa_air_opt_lv_map_leaf(a1, "i32", "i32-vec", int64_t{4}, true, lp, iv, fx);
  if ((!al_is_null(u0)) &&
    (!al_is_null(t1)) &&
    (al_eq(al_head(u0), al_sym("vec")) || al_eq(al_head(t1), al_sym("vec")))) {
    return al_list(al_sym("bin"), "v.mul", u0, t1);
  } else {
    const auto t0 = xa_air_opt_lv_map_leaf(a0, "i32", "i32-vec", int64_t{4}, true, lp, iv, fx);
    const auto u1 = xa_air_opt_lv_map_leaf(a1, "i32", "i32-vec", int64_t{4}, nullptr, lp, iv, fx);
    if ((!al_is_null(t0)) &&
      (!al_is_null(u1)) &&
      (al_eq(al_head(t0), al_sym("vec")) || al_eq(al_head(u1), al_sym("vec")))) {
      return al_list(al_sym("bin"), "v.mul", t0, u1);
    } else {
      return nullptr;
    }
  }
}

/// Matches `fmul(alpha, a[i])` or `fmul(a[i], alpha)` inside `fadd(..., b[i])` for `f64` only (scalar `f32` saxpy
/// widens to `f64` before adding and rounds once, whereas `mulps+addps` rounds the intermediate product), preserving
/// scalar operand order for IEEE-754 NaN payload parity: returns `('axpy a b alpha mul-swap add-swap)` or nil.
[[nodiscard]] AlVal xa_air_opt_lv_match_axpy(auto mul_op, auto b_vec, auto ety, auto kind, int64_t sc, auto add_swap, auto lp, auto iv, auto fx) {
  if ((!(al_equal(ety, "f64"))) || (!(al_equal(xa_air_opt_loop_def_op(mul_op, fx), "l.fmul")))) {
    return nullptr;
  } else {
    const auto ma = xa_air_opt_loop_def_args(mul_op, fx);
    const auto m0 = xa_air_opt_lv_map_leaf(al_nth(int64_t{0}, ma), ety, kind, sc, nullptr, lp, iv, fx);
    const auto m1 = xa_air_opt_lv_map_leaf(al_nth(int64_t{1}, ma), ety, kind, sc, nullptr, lp, iv, fx);
    if ((!al_is_null(m0)) &&
      (!al_is_null(m1)) &&
      al_eq(al_head(m0), al_sym("vec")) &&
      al_eq(al_head(m1), al_sym("sc"))) {
      return al_list(
        al_sym("axpy"),
        al_nth(int64_t{1}, m0),
        b_vec,
        al_nth(int64_t{1}, m1),
        nullptr,
        add_swap
      );
    } else if ((!al_is_null(m0)) &&
      (!al_is_null(m1)) &&
      al_eq(al_head(m1), al_sym("vec")) &&
      al_eq(al_head(m0), al_sym("sc"))) {
      return al_list(
        al_sym("axpy"),
        al_nth(int64_t{1}, m1),
        b_vec,
        al_nth(int64_t{1}, m0),
        true,
        add_swap
      );
    } else {
      return nullptr;
    }
  }
}

/// Finds the unique `l.storex` instruction inside blocks `bids`: returns `(blk-id . inst)` or nil if != 1 storex.
[[nodiscard]] AlVal xa_air_opt_lv_find_storex(auto bids, auto blocks, auto found) {
  if (al_is_null(bids)) {
    return found;
  } else {
    const auto blk = al_vec_ref(blocks, al_head(bids));
    const auto r = xa_air_opt_lv_find_storex_insts(
      xa_air_blk_insts(blk),
      int64_t{0},
      al_len(xa_air_blk_insts(blk)),
      al_head(bids),
      found
    );
    if (al_eq(r, al_sym("many"))) {
      return nullptr;
    } else {
      return xa_air_opt_lv_find_storex(al_tail(bids), blocks, r);
    }
  }
}

/// Scans insts[i..n) for `l.storex`, returning 'many if more than one is found.
[[nodiscard]] AlVal xa_air_opt_lv_find_storex_insts(auto insts, int64_t i, int64_t n, auto bid, auto found) {
  if (i >= n) {
    return found;
  } else {
    const auto ins = al_vec_ref(insts, i);
    if (al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.storex")) {
      if (al_is_null(found)) {
        return xa_air_opt_lv_find_storex_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          bid,
          al_cons(bid, ins)
        );
      } else {
        return al_sym("many");
      }
    } else {
      return xa_air_opt_lv_find_storex_insts(insts, al_fx_add(i, int64_t{1}), n, bid, found);
    }
  }
}

/// Recognizes an elementwise map loop (`f64-vec`, `f32-vec`, `i64-vec`, `i32-vec`, or `u8-vec`, either 1-block pure
/// store or `pwf`-guarded FBIP loop) whose single store runs on every iteration: returns `#(ety kind sc lanes dst-op
/// dst-idx pwf-idx expr)` or nil.
[[nodiscard]] AlVal xa_air_opt_lv_match_map(auto lp, auto iv, auto fx) {
  const auto blocks = al_at_c<0>(fx);
  const auto bids = al_at_c<2>(lp);
  const auto st = xa_air_opt_lv_find_storex(bids, blocks, nullptr);
  if (al_is_null(st)) {
    return nullptr;
  } else {
    const auto sins = al_tail(st);
    const auto sargs = xa_air_inst_args(sins);
    const auto ety = [&]() -> AlVal {
      if ((xa_list_len(sargs) == int64_t{6}) &&
        al_is_pair(al_nth(int64_t{0}, sargs)) &&
        al_eq(al_head(al_nth(int64_t{0}, sargs)), al_sym("imm-type"))) {
        return al_str(al_nth(int64_t{1}, al_nth(int64_t{0}, sargs)));
      } else {
        return nullptr;
      }
    }();
    const auto sc = [&]() -> AlVal {
      if (al_equal(ety, "f64") || al_equal(ety, "i64")) {
        return int64_t{8};
      } else if (al_equal(ety, "f32") || al_equal(ety, "i32")) {
        return int64_t{4};
      } else if (al_equal(ety, "i8")) {
        return int64_t{1};
      } else {
        return int64_t{0};
      }
    }();
    const auto kind = [&]() -> AlVal {
      if (al_equal(ety, "f64")) {
        return "f64-vec";
      } else if (al_equal(ety, "f32")) {
        return "f32-vec";
      } else if (al_equal(ety, "i64")) {
        return "i64-vec";
      } else if (al_equal(ety, "i32")) {
        return "i32-vec";
      } else if (al_equal(ety, "i8")) {
        return "u8-vec";
      } else {
        return nullptr;
      }
    }();
    const auto lanes = [&]() -> AlVal {
      if (al_equal(ety, "i8")) {
        return int64_t{16};
      } else if (al_equal(ety, "f32") || al_equal(ety, "i32")) {
        return int64_t{4};
      } else {
        return int64_t{2};
      }
    }();
    const auto dstop = al_if((sc > int64_t{0}), [&]() { return al_nth(int64_t{1}, sargs); }, [&]() { return nullptr; });
    const auto hps = xa_air_blk_params(al_vec_ref(blocks, al_at_c<0>(lp)));
    if (!((sc > int64_t{0}) &&
      al_equal(xa_air_opt_loop_imm(al_nth(int64_t{4}, sargs)), int64_t{11}) &&
      al_truthy(xa_air_opt_lv_idx_ok_p(
        al_nth(int64_t{2}, sargs),
        xa_air_opt_loop_imm(al_nth(int64_t{3}, sargs)),
        sc,
        iv,
        fx
      )) &&
      al_truthy(xa_air_opt_licm_var_p(dstop)) &&
      al_truthy(xa_air_opt_loop_kind_p(
        xa_air_opt_licm_facts_of(al_nth(int64_t{1}, dstop), al_at_c<2>(fx)),
        kind
      )))) {
      return nullptr;
    } else {
      const auto didx = xa_air_opt_loop_param_idx(hps, al_nth(int64_t{1}, dstop), int64_t{0});
      const auto pwf_idx = xa_air_opt_lv_find_pwf_idx(
        hps,
        int64_t{0},
        xa_air_blk_attrs(al_vec_ref(blocks, al_at_c<0>(lp)))
      );
      const auto ok_idxs = [&]() -> AlVal {
        if ((didx >= int64_t{0}) && (pwf_idx >= int64_t{0})) {
          return al_list(didx, pwf_idx);
        } else if (didx >= int64_t{0}) {
          return al_list(didx);
        } else {
          return nullptr;
        }
      }();
      const auto dead = al_if((didx >= int64_t{0}), [&]() { return xa_air_opt_lv_slow_blks(bids, st, lp, fx, AlMap{}); }, [&]() { return AlMap{}; });
      const auto each = xa_air_opt_lv_store_each_iter_p(al_head(st), dead, lp, fx);
      const auto inv_ok = al_and(
        each,
        [&]() -> AlVal {
          return al_and(
            xa_air_opt_loop_inv_p(dstop, lp, fx),
            [&]() -> AlVal {
              return xa_air_opt_lv_body_safe_map_p(bids, blocks, AlMap{});
            }
          );
        }
      );
      const auto pwf_ok = al_and(
        each,
        [&]() -> AlVal {
          return al_and(
            (didx >= int64_t{0}),
            [&]() -> AlVal {
              return xa_air_opt_lv_pwf_store_ok_p(al_head(st), al_nth(int64_t{1}, dstop), didx, dead, lp, fx);
            }
          );
        }
      );
      const auto oinv = al_and(
        each,
        [&]() -> AlVal {
          return xa_air_opt_lv_other_inv_p(hps, int64_t{0}, al_at_c<0>(iv), ok_idxs, lp, fx);
        }
      );
      const auto e3 = [&]() -> AlVal {
        if (al_truthy(oinv) &&
          (al_truthy(pwf_ok) || (al_truthy(inv_ok) && (xa_list_len(bids) == int64_t{2})))) {
          return xa_air_opt_lv_map_expr(al_nth(int64_t{5}, sargs), ety, kind, sc, lp, iv, fx);
        } else {
          return nullptr;
        }
      }();
      const auto expr = [&]() -> AlVal {
        if (al_is_null(e3) &&
          al_truthy(oinv) &&
          (al_truthy(pwf_ok) || (al_truthy(inv_ok) && (al_head(st) == al_at_c<3>(lp))))) {
          return xa_air_opt_lv_mmt_expr(al_nth(int64_t{5}, sargs), ety, kind, sc, lp, iv, fx);
        } else {
          return e3;
        }
      }();
      if (al_is_null(expr) ||
        al_truthy(xa_air_opt_list_has_eq_p(xa_air_opt_lv_expr_vecs(expr), dstop))) {
        return nullptr;
      } else {
        return std::vector<AlVal>{ety, kind, sc, lanes, dstop, didx, pwf_idx, expr};
      }
    }
  }
}

/// Index of the `pwf` header parameter named by `(pwfc-<name>)` attribute, or -1.
[[nodiscard]] AlVal xa_air_opt_lv_find_pwf_idx(auto hps, int64_t k, auto attrs) {
  if (al_is_null(hps)) {
    return int64_t{-1};
  } else if (al_truthy(xa_air_opt_licm_tag_p(attrs, al_cat("pwfc-", al_nth(int64_t{0}, al_head(hps)))))) {
    return k;
  } else {
    return xa_air_opt_lv_find_pwf_idx(al_tail(hps), al_fx_add(k, int64_t{1}), attrs);
  }
}

/// Verifies that a `pwf`-guarded store block `sbid` jumps to the latch passing `(dst, 1)`, that the latch hands that
/// value (or `dst` itself) back to header parameter `didx`, and that every body block outside `dead` (the proven-dead
/// setter slow paths, xa-air-opt-lv-slow-blks) has no calls other than `rt_w1d_vec_writable`.
[[nodiscard]] AlVal xa_air_opt_lv_pwf_store_ok_p(auto sbid, auto dnm, int64_t didx, auto dead, auto lp, auto fx) {
  const auto blocks = al_at_c<0>(fx);
  const auto sblk = al_vec_ref(blocks, sbid);
  const auto sterm = xa_air_blk_term(sblk);
  const auto sargs = al_if(al_is_null(sterm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(sterm); });
  const auto lbid = al_at_c<3>(lp);
  const auto lblk = al_vec_ref(blocks, lbid);
  const auto lps = xa_air_blk_params(lblk);
  const auto la = al_nth(didx, al_at_c<6>(lp));
  return al_and(
    (!al_is_null(sterm)),
    [&]() -> AlVal {
      return al_and(
        al_equal(xa_air_opt_licm_opstr(xa_air_term_op(sterm)), "jump"),
        [&]() -> AlVal {
          return al_and(
            (xa_list_len(sargs) == int64_t{1}),
            [&]() -> AlVal {
              return al_and(
                al_equal(al_nth(int64_t{1}, al_head(sargs)), xa_air_blk_name(lblk)),
                [&]() -> AlVal {
                  return al_and(
                    (al_equal(al_nth(int64_t{2}, al_head(sargs)), al_list(al_list(al_sym("var"), dnm))) ||
                      al_equal(al_nth(int64_t{2}, al_head(sargs)), al_list(al_list(al_sym("var"), dnm), al_list(al_sym("imm-i"), int64_t{1})))),
                    [&]() -> AlVal {
                      return al_and(
                        (al_equal(la, al_list(al_sym("var"), dnm)) ||
                          (al_is_pair(lps) && al_equal(la, al_list(al_sym("var"), al_nth(int64_t{0}, al_head(lps)))))),
                        [&]() -> AlVal {
                          return xa_air_opt_lv_body_safe_map_p(al_at_c<2>(lp), blocks, dead);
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

/// True when every path from the header to the latch that avoids the proven-dead setter slow paths `dead` runs through
/// store block `sbid`, so the store executes on every vector iteration and a conditional store such as `(if c
/// (f64-vec-set v i x) v)` stays scalar. Any other cold block (a generic `vec-ref`, `at` or `vec-len` slow path that
/// rejoins the body) is walked like a hot one, and xa-air-opt-lv-body-safe-map-p rejects its call.
[[nodiscard]] AlVal xa_air_opt_lv_store_each_iter_p(auto sbid, auto dead, auto lp, auto fx) {
  const auto h = al_at_c<0>(lp);
  return xa_air_opt_lv_no_bypass_p(
    xa_air_opt_lv_succ_ids(h, fx),
    al_put(dead, h, true),
    sbid,
    lp,
    fx
  );
}

/// Worklist walk of the loop body from the header that never enters `sbid` or a block of `seen` (the visited and the
/// proven-dead ones): nil as soon as it reaches the latch (a path that skips the store), t when the worklist drains.
[[nodiscard]] AlVal xa_air_opt_lv_no_bypass_p(auto wl, auto seen, auto sbid, auto lp, auto fx) {
  if (al_is_null(wl)) {
    return true;
  } else {
    const auto b = al_head(wl);
    if (al_has(seen, b) || (b == sbid) || (!(al_has(al_at_c<1>(lp), b)))) {
      return xa_air_opt_lv_no_bypass_p(al_tail(wl), seen, sbid, lp, fx);
    } else if (b == al_at_c<3>(lp)) {
      return nullptr;
    } else {
      return xa_air_opt_lv_no_bypass_p(
        al_append(xa_air_opt_lv_succ_ids(b, fx), al_tail(wl)),
        al_put(seen, b, true),
        sbid,
        lp,
        fx
      );
    }
  }
}

/// Block ids of the targets of block `b`'s terminator (names missing from the block index are dropped).
[[nodiscard]] AlVal xa_air_opt_lv_succ_ids(auto b, auto fx) {
  return xa_air_opt_lv_ref_ids(
    xa_air_opt_loop_blk_refs(al_vec_ref(al_at_c<0>(fx), b)),
    al_at_c<1>(fx),
    nullptr
  );
}

/// Tail-recursive block-reference to block-id mapping for xa-air-opt-lv-succ-ids.
[[nodiscard]] AlVal xa_air_opt_lv_ref_ids(auto refs, auto blkidx, auto acc) {
  if (al_is_null(refs)) {
    return acc;
  } else {
    const auto tid = al_get(blkidx, al_nth(int64_t{1}, al_head(refs)));
    return xa_air_opt_lv_ref_ids(
      al_tail(refs),
      blkidx,
      al_if(al_is_int(tid), [&]() { return al_cons(tid, acc); }, [&]() { return acc; })
    );
  }
}

/// True when every block in `bids` outside `dead` (the proven-dead setter slow paths, xa-air-opt-lv-slow-blks), cold
/// ones included, has no calls other than `rt_w1d_vec_writable` and no allocations: the vector loop runs none of the
/// scalar body's blocks, so a cold block that calls a raising runtime routine (a generic `vec-ref` slow path) must
/// keep the loop scalar.
[[nodiscard]] AlVal xa_air_opt_lv_body_safe_map_p(auto bids, auto blocks, auto dead) {
  if (al_is_null(bids)) {
    return true;
  } else if (al_has(dead, al_head(bids)) ||
    al_truthy(xa_air_opt_lv_safe_map_insts_p(
      xa_air_blk_insts(al_vec_ref(blocks, al_head(bids))),
      int64_t{0},
      al_len(xa_air_blk_insts(al_vec_ref(blocks, al_head(bids))))
    ))) {
    return xa_air_opt_lv_body_safe_map_p(al_tail(bids), blocks, dead);
  } else {
    return nullptr;
  }
}

/// Map of the blocks among `bids` that are the in-place setter's own slow path for map store `st` (`(sbid . storex)`):
/// a cold `rt_fbip_<k>_vec_set` / `rt_b_<k>_vec_set` call on the stored container, after at most a boxing of the
/// value, that rejoins the store block's successor and is entered only on the failure arm of guards the vector loop
/// proves (xa-air-opt-lv-slow-guard-p). Such a block never runs in the vector range; no other block is exempt.
[[nodiscard]] AlVal xa_air_opt_lv_slow_blks(auto bids, auto st, auto lp, auto fx, auto acc) {
  if (al_is_null(bids)) {
    return acc;
  } else {
    return xa_air_opt_lv_slow_blks(
      al_tail(bids),
      st,
      lp,
      fx,
      al_if(al_truthy(xa_air_opt_lv_slow_path_p(al_head(bids), st, lp, fx)), [&]() { return al_put(acc, al_head(bids), true); }, [&]() { return acc; })
    );
  }
}

/// True when block id `b` is a setter slow path for map store `st` as described at xa-air-opt-lv-slow-blks.
[[nodiscard]] AlVal xa_air_opt_lv_slow_path_p(int64_t b, auto st, auto lp, auto fx) {
  const auto blocks = al_at_c<0>(fx);
  const auto blk = al_vec_ref(blocks, b);
  const auto ins = xa_air_blk_insts(blk);
  const auto n = al_len(ins);
  const auto term = xa_air_blk_term(blk);
  const auto sterm = xa_air_blk_term(al_vec_ref(blocks, al_head(st)));
  const auto call = al_if((n > int64_t{0}), [&]() { return al_vec_ref(ins, al_fx_sub(n, int64_t{1})); }, [&]() { return nullptr; });
  const auto cargs = al_if(al_is_null(call), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(call); });
  return al_and(
    (!(b == al_head(st))),
    [&]() -> AlVal {
      return al_and(
        xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold"),
        [&]() -> AlVal {
          return al_and(
            (!al_is_null(call)),
            [&]() -> AlVal {
              return al_and(
                al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(call)), "call.rt"),
                [&]() -> AlVal {
                  return al_and(
                    xa_air_opt_lv_setter_rt_p(xa_air_v_callee_name(cargs)),
                    [&]() -> AlVal {
                      return al_and(
                        al_equal(al_nth(int64_t{1}, cargs), al_nth(int64_t{1}, xa_air_inst_args(al_tail(st)))),
                        [&]() -> AlVal {
                          return al_and(
                            xa_air_opt_lv_box_insts_p(ins, int64_t{0}, al_fx_sub(n, int64_t{1})),
                            [&]() -> AlVal {
                              return al_and(
                                (!al_is_null(term)),
                                [&]() -> AlVal {
                                  return al_and(
                                    (!al_is_null(sterm)),
                                    [&]() -> AlVal {
                                      return al_and(
                                        al_equal(xa_air_opt_licm_opstr(xa_air_term_op(term)), "jump"),
                                        [&]() -> AlVal {
                                          return al_and(
                                            al_equal(xa_air_opt_licm_opstr(xa_air_term_op(sterm)), "jump"),
                                            [&]() -> AlVal {
                                              return al_and(
                                                al_equal(al_nth(int64_t{1}, al_head(xa_air_term_args(term))), al_nth(int64_t{1}, al_head(xa_air_term_args(sterm)))),
                                                [&]() -> AlVal {
                                                  return xa_air_opt_lv_guarded_preds_p(
                                                    al_get(al_at_c<3>(fx), b),
                                                    xa_air_blk_name(blk),
                                                    st,
                                                    lp,
                                                    fx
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

/// True when runtime routine name `cn` is a packed-vector setter (`rt_fbip_<k>_vec_set` or `rt_b_<k>_vec_set`).
[[nodiscard]] AlVal xa_air_opt_lv_setter_rt_p(auto cn) {
  return (al_equal(cn, "rt_fbip_f64_vec_set") ||
    al_equal(cn, "rt_fbip_f32_vec_set") ||
    al_equal(cn, "rt_fbip_i64_vec_set") ||
    al_equal(cn, "rt_fbip_i32_vec_set") ||
    al_equal(cn, "rt_fbip_u8_vec_set") ||
    al_equal(cn, "rt_b_f64_vec_set") ||
    al_equal(cn, "rt_b_f32_vec_set") ||
    al_equal(cn, "rt_b_i64_vec_set") ||
    al_equal(cn, "rt_b_i32_vec_set") ||
    al_equal(cn, "rt_b_u8_vec_set"));
}

/// True when insts[i..n) only box the stored value (`l.alloc`, `l.store`.
[[nodiscard]] AlVal xa_air_opt_lv_box_insts_p(auto insts, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(al_vec_ref(insts, i)));
    return (al_equal(op, "l.alloc") || al_equal(op, "l.store") || al_equal(op, "l.tag"));
  }())) {
    return xa_air_opt_lv_box_insts_p(insts, al_fx_add(i, int64_t{1}), n);
  } else {
    return nullptr;
  }
}

/// True when every predecessor (ids `ps`) of the block named `bn` is a loop block ending in `(br c T bn)` with `bn`
/// only on the failure arm (passing no values) of a guard `c` the vector loop proves for map store `st`.
[[nodiscard]] AlVal xa_air_opt_lv_guarded_preds_p(auto ps, auto bn, auto st, auto lp, auto fx) {
  if (al_is_null(ps)) {
    return true;
  } else {
    const auto pt = xa_air_blk_term(al_vec_ref(al_at_c<0>(fx), al_head(ps)));
    const auto pa = al_if(al_is_null(pt), [&]() { return nullptr; }, [&]() { return xa_air_term_args(pt); });
    if (al_has(al_at_c<1>(lp), al_head(ps)) &&
      (!al_is_null(pt)) &&
      al_equal(xa_air_opt_licm_opstr(xa_air_term_op(pt)), "br") &&
      (xa_list_len(pa) == int64_t{3}) &&
      al_truthy(xa_air_opt_loop_ref_p(al_nth(int64_t{1}, pa))) &&
      al_truthy(xa_air_opt_loop_ref_p(al_nth(int64_t{2}, pa))) &&
      (!(al_equal(al_nth(int64_t{1}, al_nth(int64_t{1}, pa)), bn))) &&
      al_equal(al_nth(int64_t{1}, al_nth(int64_t{2}, pa)), bn) &&
      al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, pa))) &&
      al_truthy(xa_air_opt_lv_slow_guard_p(al_nth(int64_t{0}, pa), st, fx))) {
      return xa_air_opt_lv_guarded_preds_p(al_tail(ps), bn, st, lp, fx);
    } else {
      return nullptr;
    }
  }
}

/// True when branch condition `c` is a setter guard the vector map loop proves for store `st` on every vector
/// iteration: `sandbox != 2` and the stored container's `rt_w1d_vec_writable` probe (checked by the preheader, no call
/// in between), `index <u len(dst)` on the store index (the preheader's length check), or the stored value's byte
/// (`<=u 255`) or `i32` range test (byte xor/and/or is closed; `i32` maps replay the scalar loop on overflow and range
/// check their scalars in the preheader).
[[nodiscard]] AlVal xa_air_opt_lv_slow_guard_p(auto c, auto st, auto fx) {
  const auto sargs = xa_air_inst_args(al_tail(st));
  const auto dst = al_nth(int64_t{1}, sargs);
  const auto ety = al_str(al_nth(int64_t{1}, al_nth(int64_t{0}, sargs)));
  const auto op = xa_air_opt_loop_def_op(c, fx);
  const auto ca = xa_air_opt_loop_def_args(c, fx);
  const auto k = al_if((xa_list_len(ca) == int64_t{2}), [&]() { return xa_air_opt_loop_imm(al_nth(int64_t{1}, ca)); }, [&]() { return nullptr; });
  const auto vt = al_if(al_equal(xa_air_opt_loop_def_op(al_nth(int64_t{5}, sargs), fx), "l.trunc"), [&]() { return al_nth(int64_t{1}, xa_air_opt_loop_def_args(al_nth(int64_t{5}, sargs), fx)); }, [&]() { return nullptr; });
  const auto w = al_if((xa_list_len(ca) == int64_t{2}), [&]() { return al_nth(int64_t{0}, ca); }, [&]() { return nullptr; });
  const auto wa = xa_air_opt_loop_def_args(w, fx);
  if (al_is_null(w)) {
    return nullptr;
  } else if (al_equal(op, "l.ne") && al_equal(k, int64_t{2})) {
    return xa_air_opt_licm_sandbox_tc_p(xa_air_opt_loop_def_op(w, fx), wa);
  } else if (al_equal(op, "l.ne") && al_equal(k, int64_t{0})) {
    return xa_air_opt_lv_probe_of_p(w, dst, fx);
  } else if (al_equal(op, "l.ult")) {
    return (al_equal(w, al_nth(int64_t{2}, sargs)) &&
      al_equal(xa_air_opt_loop_def_op(al_nth(int64_t{1}, ca), fx), "l.load") &&
      al_equal(al_nth(int64_t{1}, xa_air_opt_loop_def_args(al_nth(int64_t{1}, ca), fx)), dst) &&
      al_equal(xa_air_opt_loop_imm(al_nth(int64_t{2}, xa_air_opt_loop_def_args(al_nth(int64_t{1}, ca), fx))), int64_t{3}));
  } else if (al_is_null(vt)) {
    return nullptr;
  } else if (al_equal(ety, "i8")) {
    return (al_equal(op, "l.ule") && al_equal(k, int64_t{255}) && al_equal(w, vt));
  } else if (al_equal(ety, "i32")) {
    return (al_equal(w, vt) &&
      ((al_equal(op, "l.ge") && al_equal(k, int64_t{-2147483648})) ||
        (al_equal(op, "l.le") && al_equal(k, int64_t{2147483647}))));
  } else {
    return nullptr;
  }
}

/// True when `w` is `(call.rt rt_w1d_vec_writable (l.sub (l.val.bits dst) 5))`, the ownership probe of container `dst`.
[[nodiscard]] AlVal xa_air_opt_lv_probe_of_p(auto w, auto dst, auto fx) {
  const auto wa = xa_air_opt_loop_def_args(w, fx);
  const auto q = al_if((xa_list_len(wa) == int64_t{2}), [&]() { return al_nth(int64_t{1}, wa); }, [&]() { return nullptr; });
  const auto qa = xa_air_opt_loop_def_args(q, fx);
  return (al_equal(xa_air_opt_loop_def_op(w, fx), "call.rt") &&
    al_equal(xa_air_v_callee_name(wa), "rt_w1d_vec_writable") &&
    al_equal(xa_air_opt_loop_def_op(q, fx), "l.sub") &&
    (xa_list_len(qa) == int64_t{2}) &&
    al_equal(xa_air_opt_loop_imm(al_nth(int64_t{1}, qa)), int64_t{5}) &&
    al_equal(xa_air_opt_loop_def_op(al_nth(int64_t{0}, qa), fx), "l.val.bits") &&
    al_equal(xa_air_opt_loop_def_args(al_nth(int64_t{0}, qa), fx), al_list(dst)));
}

/// Tail-recursive instruction check for xa-air-opt-lv-body-safe-map-p.
[[nodiscard]] AlVal xa_air_opt_lv_safe_map_insts_p(auto insts, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    if (al_eq(xa_air_opt_licm_op_class(op), al_sym("pure")) ||
      al_truthy(xa_air_opt_lv_cmp_op_p(op)) ||
      al_equal(op, "l.load") ||
      al_equal(op, "l.loadx") ||
      al_equal(op, "l.storex") ||
      al_equal(op, "l.tc.load") ||
      (al_equal(op, "call.rt") &&
        al_equal(xa_air_v_callee_name(xa_air_inst_args(ins)), "rt_w1d_vec_writable"))) {
      return xa_air_opt_lv_safe_map_insts_p(insts, al_fx_add(i, int64_t{1}), n);
    } else {
      return nullptr;
    }
  }
}

/// Collects all source vector operands referenced by a map expression `expr` (tree leaves in order for `'mmt`).
[[nodiscard]] AlVal xa_air_opt_lv_expr_vecs(auto expr) {
  if (al_eq(al_head(expr), al_sym("axpy"))) {
    return al_list(al_nth(int64_t{1}, expr), al_nth(int64_t{2}, expr));
  } else if (al_eq(al_head(expr), al_sym("fused"))) {
    return xa_air_opt_lv_fused_bases(al_nth(int64_t{2}, expr), nullptr);
  } else if (al_eq(al_head(expr), al_sym("mmt"))) {
    return xa_air_opt_lv_mmt_bases(
      xa_air_opt_lv_mmt_leaves(al_nth(int64_t{1}, expr), al_sym("vec"), nullptr),
      nullptr
    );
  } else {
    const auto l0 = al_nth(int64_t{2}, expr);
    const auto l1 = al_nth(int64_t{3}, expr);
    return al_append(al_if(al_eq(al_head(l0), al_sym("vec")), [&]() { return al_list(al_nth(int64_t{1}, l0)); }, [&]() { return nullptr; }), al_if(al_eq(al_head(l1), al_sym("vec")), [&]() { return al_list(al_nth(int64_t{1}, l1)); }, [&]() { return nullptr; }));
  }
}

/// Base operands of `('vec base)` leaves vs (in reverse leaf order), prepended to acc so the result is in leaf order.
[[nodiscard]] AlVal xa_air_opt_lv_mmt_bases(auto vs, auto acc) {
  if (al_is_null(vs)) {
    return acc;
  } else {
    return xa_air_opt_lv_mmt_bases(al_tail(vs), al_cons(al_nth(int64_t{1}, al_head(vs)), acc));
  }
}

/// Materializes all source vectors and emits bounds + pointer-disjointness (`dst != src`) checks: returns `(list
/// mat-vecs conds state)` or nil.
[[nodiscard]] AlVal xa_air_opt_lv_mat_srcs(auto srcs, auto dst_bits, auto uhi, auto lp, auto fx, auto am, auto ms, auto mvs, auto conds) {
  if (al_is_null(srcs)) {
    return al_list(al_reverse(mvs), conds, ms);
  } else {
    const auto r = xa_air_opt_loop_mat(al_head(srcs), lp, fx, am, ms, int64_t{0});
    if (al_is_null(r)) {
      return nullptr;
    } else {
      const auto cl = xa_air_opt_lv_chk_len(al_head(r), int64_t{3}, uhi, al_tail(r), fx);
      const auto sb = xa_air_opt_loop_emit(al_tail(cl), "lv_sb", "i64", "l.val.bits", al_list(al_head(r)), fx);
      const auto cd = xa_air_opt_loop_emit(
        al_tail(sb),
        "lv_dj",
        "b1",
        "l.ne",
        al_list(dst_bits, al_head(sb)),
        fx
      );
      return xa_air_opt_lv_mat_srcs(
        al_tail(srcs),
        dst_bits,
        uhi,
        lp,
        fx,
        am,
        al_tail(cd),
        al_cons(al_head(r), mvs),
        al_cons(al_head(cl), al_cons(al_head(cd), conds))
      );
    }
  }
}

/// Emits FBIP writability checks (`sandbox != 2` and `rt_w1d_vec_writable`) when `didx >= 0`: returns `(conds . state)`.
[[nodiscard]] AlVal xa_air_opt_lv_map_wr_chks(int64_t didx, auto mdst, auto ms, auto fx, auto conds) {
  if (didx < int64_t{0}) {
    return al_cons(conds, ms);
  } else {
    const auto sb = xa_air_opt_loop_emit(
      ms,
      "lv_sb",
      "i64",
      "l.tc.load",
      al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("imm-sym"), "sandbox")),
      fx
    );
    const auto csb = xa_air_opt_loop_emit(
      al_tail(sb),
      "lv_ns",
      "b1",
      "l.ne",
      al_list(al_head(sb), al_list(al_sym("imm-i"), int64_t{2})),
      fx
    );
    const auto db0 = xa_air_opt_loop_emit(al_tail(csb), "lv_d0", "i64", "l.val.bits", al_list(mdst), fx);
    const auto dp = xa_air_opt_loop_emit(
      al_tail(db0),
      "lv_dp",
      "i64",
      "l.sub",
      al_list(al_head(db0), al_list(al_sym("imm-i"), int64_t{5})),
      fx
    );
    const auto wr = xa_air_opt_loop_emit(
      al_tail(dp),
      "lv_wr",
      "i64",
      "call.rt",
      al_list(al_list(al_sym("imm-sym"), "rt_w1d_vec_writable"), al_head(dp)),
      fx
    );
    const auto cwr = xa_air_opt_loop_emit(
      al_tail(wr),
      "lv_cw",
      "b1",
      "l.ne",
      al_list(al_head(wr), al_list(al_sym("imm-i"), int64_t{0})),
      fx
    );
    return al_cons(al_cons(al_head(csb), al_cons(al_head(cwr), conds)), al_tail(cwr));
  }
}

/// Emits the 128-bit SIMD elementwise map loop in front of `lp`: returns `(new-fn . vhdr-name)` or nil.
[[nodiscard]] AlVal xa_air_opt_lv_emit_map(auto fn, auto fx, auto lp, auto iv, auto spec) {
  const auto dk = xa_air_opt_loop_disp(lp, fx, AlMap{});
  const auto am = al_at_c<2>(dk);
  const auto lanes = al_at_c<3>(spec);
  const auto pr = xa_air_opt_lv_pre_range(lp, iv, fx, dk, lanes);
  const auto didx = al_at_c<5>(spec);
  const auto mdst = [&]() -> AlVal {
    if (al_is_null(pr)) {
      return nullptr;
    } else if (didx >= int64_t{0}) {
      return al_cons(al_get(am, al_nth(int64_t{1}, al_at_c<4>(spec))), al_at_c<4>(pr));
    } else {
      return xa_air_opt_loop_mat(al_at_c<4>(spec), lp, fx, am, al_at_c<4>(pr), int64_t{0});
    }
  }();
  if (al_is_null(mdst)) {
    return nullptr;
  } else {
    const auto wc = xa_air_opt_lv_map_wr_chks(didx, al_head(mdst), al_tail(mdst), fx, al_at_c<0>(pr));
    const auto cdl = xa_air_opt_lv_chk_len(al_head(mdst), int64_t{3}, al_at_c<3>(pr), al_tail(wc), fx);
    const auto db = xa_air_opt_loop_emit(
      al_tail(cdl),
      "lv_db",
      "i64",
      "l.val.bits",
      al_list(al_head(mdst)),
      fx
    );
    const auto sr = xa_air_opt_lv_mat_srcs(
      xa_air_opt_lv_expr_vecs(al_at_c<7>(spec)),
      al_head(db),
      al_at_c<3>(pr),
      lp,
      fx,
      am,
      al_tail(db),
      nullptr,
      al_cons(al_head(cdl), al_head(wc))
    );
    if (al_is_null(sr)) {
      return nullptr;
    } else if (al_eq(al_head(al_at_c<7>(spec)), al_sym("mmt"))) {
      return xa_air_opt_lv_emit_mmt_build(
        fn,
        fx,
        lp,
        iv,
        spec,
        dk,
        pr,
        al_head(mdst),
        al_nth(int64_t{0}, sr),
        al_nth(int64_t{1}, sr),
        al_nth(int64_t{2}, sr)
      );
    } else {
      return xa_air_opt_lv_emit_map_build(
        fn,
        fx,
        lp,
        iv,
        spec,
        dk,
        pr,
        al_head(mdst),
        al_nth(int64_t{0}, sr),
        al_nth(int64_t{1}, sr),
        al_nth(int64_t{2}, sr)
      );
    }
  }
}

/// Prepares and broadcasts a scalar operand for a map expression, adding exact-f32 or i32-range preheader guards:
/// returns `(list vsc conds state)` or nil.
[[nodiscard]] AlVal xa_air_opt_lv_map_prep_sc(auto ety, auto vty, auto expr, auto lp, auto fx, auto am, auto conds, auto ms) {
  const auto sv = xa_air_opt_lv_map_sc_val(ety, expr, lp, fx, am, conds, ms);
  if (al_is_null(sv)) {
    return nullptr;
  } else if (al_is_null(al_nth(int64_t{0}, sv))) {
    return sv;
  } else {
    const auto vsc = xa_air_opt_loop_emit(
      al_nth(int64_t{2}, sv),
      "lv_vs",
      vty,
      "v.broadcast",
      al_list(al_list(al_sym("imm-type"), vty), al_nth(int64_t{0}, sv)),
      fx
    );
    return al_list(al_head(vsc), al_nth(int64_t{1}, sv), al_tail(vsc));
  }
}

/// The loop-invariant scalar operand of map expression `expr` (an axpy multiplier or a `('sc op tag-p)` leaf)
/// materialized in the preheader as the lane value every width broadcasts: an `f32` lane takes the scalar narrowed to
/// `f32` (guarded by an exact round trip, so the scalar op is the lane op), an `i32` lane the untagged scalar (guarded
/// to the `i32` range, or to 16 bits for a multiply), any other lane the scalar itself. Returns `(list scalar-or-nil
/// conds state)`, the guards consed onto `conds`, or nil when it cannot be materialized.
[[nodiscard]] AlVal xa_air_opt_lv_map_sc_val(auto ety, auto expr, auto lp, auto fx, auto am, auto conds, auto ms) {
  const auto sc_info = [&]() -> AlVal {
    if (al_eq(al_head(expr), al_sym("axpy"))) {
      return al_list(al_nth(int64_t{3}, expr), nullptr);
    } else if (al_eq(al_head(al_nth(int64_t{2}, expr)), al_sym("sc"))) {
      return al_list(
        al_nth(int64_t{1}, al_nth(int64_t{2}, expr)),
        al_nth(int64_t{2}, al_nth(int64_t{2}, expr))
      );
    } else if (al_eq(al_head(al_nth(int64_t{3}, expr)), al_sym("sc"))) {
      return al_list(
        al_nth(int64_t{1}, al_nth(int64_t{3}, expr)),
        al_nth(int64_t{2}, al_nth(int64_t{3}, expr))
      );
    } else {
      return nullptr;
    }
  }();
  const auto msc = al_if(al_is_null(sc_info), [&]() { return nullptr; }, [&]() { return xa_air_opt_loop_mat(al_nth(int64_t{0}, sc_info), lp, fx, am, ms, int64_t{0}); });
  if (al_is_null(sc_info)) {
    return al_list(nullptr, conds, ms);
  } else if (al_is_null(msc)) {
    return nullptr;
  } else if (al_equal(ety, "f32")) {
    const auto f32s = xa_air_opt_loop_emit(
      al_tail(msc),
      "lv_sf",
      "f32",
      "l.cvt.f32.f64",
      al_list(al_head(msc)),
      fx
    );
    const auto f64b = xa_air_opt_loop_emit(
      al_tail(f32s),
      "lv_sb",
      "f64",
      "l.cvt.f64.f32",
      al_list(al_head(f32s)),
      fx
    );
    const auto ceq = xa_air_opt_loop_emit(
      al_tail(f64b),
      "lv_se",
      "b1",
      "l.fcmp",
      al_list(al_list(al_sym("imm-sym"), "oeq"), al_head(f64b), al_head(msc)),
      fx
    );
    return al_list(al_head(f32s), al_cons(al_head(ceq), conds), al_tail(ceq));
  } else if (al_equal(ety, "i32")) {
    const auto tag_p = al_nth(int64_t{1}, sc_info);
    const auto su = [&]() -> AlVal {
      if (al_truthy(tag_p)) {
        return xa_air_opt_loop_emit(
          al_tail(msc),
          "lv_su",
          "i64",
          "l.sar",
          al_list(al_head(msc), al_list(al_sym("imm-i"), int64_t{3})),
          fx
        );
      } else {
        return msc;
      }
    }();
    const auto mul_p = (al_eq(al_head(expr), al_sym("bin")) && al_equal(al_nth(int64_t{1}, expr), "v.mul"));
    const auto lo = (al_truthy(mul_p) ? int64_t{-32768} : int64_t{-2147483648});
    const auto hi = (al_truthy(mul_p) ? int64_t{32767} : int64_t{2147483647});
    const auto cge = xa_air_opt_loop_emit(
      al_tail(su),
      "lv_s1",
      "b1",
      "l.ge",
      al_list(al_head(su), al_list(al_sym("imm-i"), lo)),
      fx
    );
    const auto cle = xa_air_opt_loop_emit(
      al_tail(cge),
      "lv_s2",
      "b1",
      "l.le",
      al_list(al_head(su), al_list(al_sym("imm-i"), hi)),
      fx
    );
    return al_list(al_head(su), al_cons(al_head(cge), al_cons(al_head(cle), conds)), al_tail(cle));
  } else if (al_equal(ety, "i8")) {
    const auto tag_p = al_nth(int64_t{1}, sc_info);
    const auto tl = [&]() -> AlVal {
      if (al_truthy(tag_p)) {
        return xa_air_opt_loop_emit(
          al_tail(msc),
          "lv_tl",
          "i64",
          "l.and",
          al_list(al_head(msc), al_list(al_sym("imm-i"), int64_t{7})),
          fx
        );
      } else {
        return nullptr;
      }
    }();
    const auto ct = [&]() -> AlVal {
      if (al_truthy(tag_p)) {
        return xa_air_opt_loop_emit(
          al_tail(tl),
          "lv_tf",
          "b1",
          "l.eq",
          al_list(al_head(tl), al_list(al_sym("imm-i"), int64_t{0})),
          fx
        );
      } else {
        return nullptr;
      }
    }();
    const auto su = [&]() -> AlVal {
      if (al_truthy(tag_p)) {
        return xa_air_opt_loop_emit(
          al_tail(ct),
          "lv_su",
          "i64",
          "l.sar",
          al_list(al_head(msc), al_list(al_sym("imm-i"), int64_t{3})),
          fx
        );
      } else {
        return msc;
      }
    }();
    const auto cs0 = al_if(al_truthy(tag_p), [&]() { return al_cons(al_head(ct), conds); }, [&]() { return conds; });
    const auto wrap_p = (al_eq(al_head(expr), al_sym("bin")) && al_equal(al_nth(int64_t{1}, expr), "v.add"));
    if (al_truthy(wrap_p)) {
      return al_list(al_head(su), cs0, al_tail(su));
    } else {
      const auto cu = xa_air_opt_loop_emit(
        al_tail(su),
        "lv_s8",
        "b1",
        "l.ult",
        al_list(al_head(su), al_list(al_sym("imm-i"), int64_t{256})),
        fx
      );
      return al_list(al_head(su), al_cons(al_head(cu), cs0), al_tail(cu));
    }
  } else {
    return al_list(al_head(msc), conds, al_tail(msc));
  }
}

/// Returns the `i32` overflow tracking kind for a map (`'add`, `'sub`, `'mul`), or nil when no overflow check is needed.
[[nodiscard]] AlVal xa_air_opt_lv_map_ovf_kind(auto ety, auto expr) {
  if (al_equal(ety, "i32") && al_eq(al_head(expr), al_sym("bin"))) {
    if (al_equal(al_nth(int64_t{1}, expr), "v.add")) {
      return al_sym("add");
    } else if (al_equal(al_nth(int64_t{1}, expr), "v.sub")) {
      return al_sym("sub");
    } else if (al_equal(al_nth(int64_t{1}, expr), "v.mul")) {
      return al_sym("mul");
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Builds the `v_ovf` exit check block for `i32-vec` add/sub/mul maps: jumps to scalar remainder `H(hvs)` on ok or
/// replays scalar `H(dps)` if any lane overflowed (or exceeded 16-bit safe mul range).
[[nodiscard]] AlVal xa_air_opt_lv_map_ovf_exit(auto ve_nm, auto lp, auto dps, auto ovf_kind, auto fx, auto taken) {
  const auto hps = xa_air_blk_params(al_vec_ref(al_at_c<0>(fx), al_at_c<0>(lp)));
  const auto r = xa_air_opt_loop_name_vals(hps, fx, AlMap{}, taken);
  const auto eps0 = xa_air_opt_loop_ren_params(hps, al_head(r), nullptr);
  const auto hvs = xa_air_opt_loop_param_vars(eps0, nullptr);
  const auto vo_n = xa_air_opt_licm_fresh("lv_eo", "_", int64_t{0}, al_at_c<2>(fx), al_tail(r));
  const auto epx = al_list(al_list(vo_n, al_list(al_sym("vec"), "i32", int64_t{4})));
  const auto ms0 = xa_air_opt_loop_ms(al_put(al_tail(r), vo_n, true));
  const auto oo = xa_air_opt_lv_red4_i32(al_list(al_sym("var"), vo_n), "l.or", ms0, fx);
  const auto mask = (al_eq(ovf_kind, al_sym("mul")) ? int64_t{-65536} : int64_t{-2147483648});
  const auto om = xa_air_opt_loop_emit(
    al_tail(oo),
    "lv_om",
    "i64",
    "l.and",
    al_list(al_head(oo), al_list(al_sym("imm-i"), mask)),
    fx
  );
  const auto ok = xa_air_opt_loop_emit(
    al_tail(om),
    "lv_ok",
    "b1",
    "l.eq",
    al_list(al_head(om), al_list(al_sym("imm-i"), int64_t{0})),
    fx
  );
  return xa_air_mk_blk(
    int64_t{-1},
    ve_nm,
    al_append(eps0, epx),
    xa_air_list_to_vec(al_reverse(al_at_c<0>(al_tail(ok)))),
    xa_air_mk_term(
      "br",
      al_list(
        al_head(ok),
        al_list(al_sym("blk-ref"), al_at_c<5>(lp), hvs),
        al_list(al_sym("blk-ref"), al_at_c<5>(lp), dps)
      ),
      nullptr,
      nullptr
    ),
    nullptr
  );
}

/// Second half of xa-air-opt-lv-emit-map: a map that also runs on 256-bit vectors (xa-air-opt-lv-map-wide) goes to
/// xa-air-opt-lv-emit-map-dual; otherwise broadcasts any scalar operand and builds `vhdr`, `vbody`, optional `vexit`,
/// and `dblk`.
[[nodiscard]] AlVal xa_air_opt_lv_emit_map_build(auto fn, auto fx, auto lp, auto iv, auto spec, auto dk, auto pr, auto mdst, auto msrcs, auto conds, auto ms) {
  if (xa_air_opt_lv_map_wide(spec) > int64_t{0}) {
    return xa_air_opt_lv_emit_map_dual(fn, fx, lp, iv, spec, dk, pr, mdst, msrcs, conds, ms);
  } else {
    return xa_air_opt_lv_emit_map_w2(fn, fx, lp, iv, spec, dk, pr, mdst, msrcs, conds, ms);
  }
}

/// Lanes of the 256-bit arm of a family 3 map, or 0 for a 128-bit-only map: every lane of the vector op must be
/// exactly the scalar op and have a register-resident AVX2 form (xa-be-x64-v-binop-opc). `f64` takes 4 lanes for an
/// add, sub, mul, div, axpy or fused FMA (`l.fmsub` and `min`/`max` keep the 2-lane form), `f32` 8 lanes for an add or
/// mul (vaddps / vmulps, each lane correctly rounded like the scalar op it replaces), `i64` 4 lanes for a wrapping
/// add, xor or or, and `i32` 8 or `i8` 32 lanes for an xor or or. An `i32` add, sub or mul, whose overflow tracking
/// needs per-lane AND and SUB forms, keeps the 128-bit loop.
[[nodiscard]] AlVal xa_air_opt_lv_map_wide(auto spec) {
  const auto ety = al_at_c<0>(spec);
  const auto expr = al_at_c<7>(spec);
  const auto vop = al_if(al_eq(al_head(expr), al_sym("bin")), [&]() { return al_nth(int64_t{1}, expr); }, [&]() { return ""; });
  const auto bits_p = (al_equal(vop, "v.xor") || al_equal(vop, "v.or"));
  if (al_equal(ety, "f64")) {
    if (al_eq(al_head(expr), al_sym("axpy")) ||
      (al_eq(al_head(expr), al_sym("fused")) && al_equal(al_nth(int64_t{1}, expr), "l.fma")) ||
      al_equal(vop, "v.add") ||
      al_equal(vop, "v.sub") ||
      al_equal(vop, "v.mul") ||
      al_equal(vop, "v.div")) {
      return int64_t{4};
    } else {
      return int64_t{0};
    }
  } else if (al_equal(ety, "f32")) {
    if (al_equal(vop, "v.add") || al_equal(vop, "v.mul")) {
      return int64_t{8};
    } else {
      return int64_t{0};
    }
  } else if (al_equal(ety, "i64")) {
    if (al_truthy(bits_p) || al_equal(vop, "v.add")) {
      return int64_t{4};
    } else {
      return int64_t{0};
    }
  } else if (al_equal(ety, "i32")) {
    if (al_truthy(bits_p)) {
      return int64_t{8};
    } else {
      return int64_t{0};
    }
  } else if (al_equal(ety, "i8")) {
    if (al_truthy(bits_p)) {
      return int64_t{32};
    } else {
      return int64_t{0};
    }
  } else {
    return int64_t{0};
  }
}

/// Materialize each invariant scalar leaf of a fused FMA expression once in the dispatch block.
// local
[[nodiscard]] AlVal xa_air_opt_lv_fused_mat(auto ls, auto lp, auto fx, auto am, auto ms, auto acc) {
  if (al_is_null(ls)) {
    return al_cons(al_reverse(acc), ms);
  } else if (al_eq(al_head(al_head(ls)), al_sym("vec"))) {
    return xa_air_opt_lv_fused_mat(al_tail(ls), lp, fx, am, ms, al_cons(nullptr, acc));
  } else {
    const auto r = xa_air_opt_loop_mat(al_nth(int64_t{1}, al_head(ls)), lp, fx, am, ms, int64_t{0});
    if (al_is_null(r)) {
      return nullptr;
    } else {
      return xa_air_opt_lv_fused_mat(al_tail(ls), lp, fx, am, al_tail(r), al_cons(al_head(r), acc));
    }
  }
}

/// Broadcast each materialized scalar of a fused FMA expression at width `vty` in an arm preheader.
// local
[[nodiscard]] AlVal xa_air_opt_lv_fused_bcast(auto scs, auto vty, auto ms, auto fx, auto acc) {
  if (al_is_null(scs)) {
    return al_cons(al_reverse(acc), ms);
  } else if (al_is_null(al_head(scs))) {
    return xa_air_opt_lv_fused_bcast(al_tail(scs), vty, ms, fx, al_cons(nullptr, acc));
  } else {
    const auto b = xa_air_opt_loop_emit(
      ms,
      "lv_vs",
      vty,
      "v.broadcast",
      al_list(al_list(al_sym("imm-type"), vty), al_head(scs)),
      fx
    );
    return xa_air_opt_lv_fused_bcast(al_tail(scs), vty, al_tail(b), fx, al_cons(al_head(b), acc));
  }
}

/// One arm of a dual-width map at `w` lanes: the vector header `X <= lim` (exit redirected to the `v.zeroupper` block
/// `vz-nm` when given), a preheader `pre-nm` broadcasting the prepared scalar `msc` (nil: none, see
/// xa-air-opt-lv-map-sc-val) at that width, and the map body. Returns (list vhdr-blk pre-blk body-blk vh-name taken
/// hvars).
[[nodiscard]] AlVal xa_air_opt_lv_map_arm(auto fx, auto lp, auto iv, auto spec, int64_t w, auto lim, auto msc, auto mdst, auto msrcs, auto pre_nm, auto vb_nm, auto vz_nm, auto vh_args, auto taken) {
  const auto vty = al_list(al_sym("vec"), al_at_c<0>(spec), w);
  const auto vh = xa_air_opt_lv_mk_vhdr(lp, iv, fx, lim, nullptr, vb_nm, nullptr, taken);
  const auto bc = [&]() -> AlVal {
    if (al_eq(al_head(al_at_c<7>(spec)), al_sym("fused"))) {
      return xa_air_opt_lv_fused_bcast(
        msc,
        vty,
        xa_air_opt_loop_ms(al_nth(int64_t{5}, vh)),
        fx,
        nullptr
      );
    } else if (al_is_null(msc)) {
      return al_cons(nullptr, xa_air_opt_loop_ms(al_nth(int64_t{5}, vh)));
    } else {
      return xa_air_opt_loop_emit(
        xa_air_opt_loop_ms(al_nth(int64_t{5}, vh)),
        "lv_vs",
        vty,
        "v.broadcast",
        al_list(al_list(al_sym("imm-type"), vty), msc),
        fx
      );
    }
  }();
  const auto spw = std::vector<AlVal>{
    al_at_c<0>(spec),
    al_at_c<1>(spec),
    al_at_c<2>(spec),
    w,
    al_at_c<4>(spec),
    al_at_c<5>(spec),
    al_at_c<6>(spec),
    al_at_c<7>(spec),
  };
  const auto body = xa_air_opt_lv_map_body(
    vb_nm,
    al_nth(int64_t{1}, vh),
    al_nth(int64_t{2}, vh),
    al_nth(int64_t{3}, vh),
    al_nth(int64_t{4}, vh),
    mdst,
    msrcs,
    al_head(bc),
    nullptr,
    nullptr,
    iv,
    spw,
    vty,
    fx,
    al_at_c<1>(al_tail(bc))
  );
  return al_list(
    al_if(al_is_null(vz_nm), [&]() { return al_nth(int64_t{0}, vh); }, [&]() { return xa_air_opt_lv_avx2_hexit(al_nth(int64_t{0}, vh), vz_nm); }),
    xa_air_mk_blk(
      int64_t{-1},
      pre_nm,
      nullptr,
      xa_air_list_to_vec(al_reverse(al_at_c<0>(al_tail(bc)))),
      xa_air_opt_loop_jump(al_list(al_sym("blk-ref"), al_nth(int64_t{1}, vh), vh_args)),
      nullptr
    ),
    al_head(body),
    al_nth(int64_t{1}, vh),
    al_tail(body),
    al_nth(int64_t{2}, vh)
  );
}

/// Dual-width elementwise map: the dispatch of xa-air-opt-lv-emit-map (bounds, writability and disjointness) also
/// prepares the scalar operand once (xa-air-opt-lv-map-sc-val, its guards joining the dispatch conditions) and the
/// wide limit L - W step for the W = xa-air-opt-lv-map-wide lanes (exact: the 128-bit conditions give L >= W/2 step >=
/// 0), then an `lv-avx2` select (xa-air-opt-lv-avx2-sel) picks the W-lane loop (its broadcast in its own preheader,
/// exit through `v.zeroupper`) or the 128-bit loop; both leave fewer than one vector of iterations to the original
/// scalar loop. Returns (new-fn . (vh2-name vh4-name)) or nil.
[[nodiscard]] AlVal xa_air_opt_lv_emit_map_dual(auto fn, auto fx, auto lp, auto iv, auto spec, auto dk, auto pr, auto mdst, auto msrcs, auto conds, auto ms) {
  const auto expr = al_at_c<7>(spec);
  const auto scv = [&]() -> AlVal {
    if (al_eq(al_head(expr), al_sym("fused"))) {
      const auto fm = xa_air_opt_lv_fused_mat(al_nth(int64_t{2}, expr), lp, fx, al_at_c<2>(dk), ms, nullptr);
      if (al_is_null(fm)) {
        return nullptr;
      } else {
        return al_list(al_head(fm), conds, al_tail(fm));
      }
    } else {
      return xa_air_opt_lv_map_sc_val(al_at_c<0>(spec), expr, lp, fx, al_at_c<2>(dk), conds, ms);
    }
  }();
  const auto wide = xa_air_opt_lv_map_wide(spec);
  if (al_is_null(scv)) {
    return nullptr;
  } else {
    const auto l4 = xa_air_opt_loop_emit(
      al_nth(int64_t{2}, scv),
      "lv_v4",
      "i64",
      "l.sub",
      al_list(al_at_c<2>(pr), al_list(al_sym("imm-i"), al_fx_mul(wide, al_at_c<5>(iv)))),
      fx
    );
    const auto all = xa_air_opt_loop_all(al_nth(int64_t{1}, scv), al_tail(l4), fx);
    const auto nm = xa_air_opt_lv_u_dual_names(lp, fx, al_at_c<1>(al_tail(all)));
    const auto dps = xa_air_opt_loop_param_vars(al_at_c<1>(dk), nullptr);
    const auto pwf_idx = al_at_c<6>(spec);
    const auto vh_args = [&]() -> AlVal {
      if (pwf_idx >= int64_t{0}) {
        return xa_air_opt_lv_set_nth(
          dps,
          pwf_idx,
          al_list(al_sym("imm-i"), int64_t{1}),
          int64_t{0},
          nullptr
        );
      } else {
        return dps;
      }
    }();
    const auto arm2 = xa_air_opt_lv_map_arm(
      fx,
      lp,
      iv,
      spec,
      al_at_c<3>(spec),
      al_at_c<1>(pr),
      al_nth(int64_t{0}, scv),
      mdst,
      msrcs,
      al_at_c<3>(nm),
      al_at_c<5>(nm),
      nullptr,
      vh_args,
      al_at_c<7>(nm)
    );
    const auto arm4 = xa_air_opt_lv_map_arm(
      fx,
      lp,
      iv,
      spec,
      wide,
      al_head(l4),
      al_nth(int64_t{0}, scv),
      mdst,
      msrcs,
      al_at_c<2>(nm),
      al_at_c<4>(nm),
      al_at_c<6>(nm),
      vh_args,
      al_nth(int64_t{4}, arm2)
    );
    const auto sel = xa_air_opt_lv_avx2_sel(
      al_at_c<1>(nm),
      al_at_c<2>(nm),
      al_at_c<3>(nm),
      al_nth(int64_t{4}, arm4),
      fx
    );
    const auto dblk = xa_air_opt_loop_disp_blk(
      dk,
      al_tail(all),
      xa_air_mk_term(
        "br",
        al_list(
          al_head(all),
          al_list(al_sym("blk-ref"), al_at_c<1>(nm), nullptr),
          al_list(al_sym("blk-ref"), al_at_c<5>(lp), dps)
        ),
        nullptr,
        nullptr
      )
    );
    const auto vz = xa_air_opt_lv_avx2_vz(al_at_c<6>(nm), al_at_c<5>(lp), al_nth(int64_t{5}, arm4));
    return al_cons(xa_air_opt_lv_avx2_eff(
      xa_air_opt_loop_assemble(
        fn,
        fx,
        lp,
        AlMap{},
        al_list(
          dblk,
          al_head(sel),
          al_nth(int64_t{1}, arm4),
          al_nth(int64_t{0}, arm4),
          al_nth(int64_t{2}, arm4),
          vz,
          al_nth(int64_t{1}, arm2),
          al_nth(int64_t{0}, arm2),
          al_nth(int64_t{2}, arm2)
        ),
        al_at_c<0>(dk)
      )
    ), al_list(al_nth(int64_t{3}, arm2), al_nth(int64_t{3}, arm4)));
  }
}

/// The 2-lane (or single-width) map build of xa-air-opt-lv-emit-map-build: broadcasts any scalar operand, builds
/// `vhdr`, `vbody`, optional `vexit`, and `dblk`.
[[nodiscard]] AlVal xa_air_opt_lv_emit_map_w2(auto fn, auto fx, auto lp, auto iv, auto spec, auto dk, auto pr, auto mdst, auto msrcs, auto conds, auto ms) {
  const auto ety = al_at_c<0>(spec);
  const auto lanes = al_at_c<3>(spec);
  const auto vty = al_list(al_sym("vec"), ety, lanes);
  const auto expr = al_at_c<7>(spec);
  const auto ovf_k = xa_air_opt_lv_map_ovf_kind(ety, expr);
  const auto scp = [&]() -> AlVal {
    if (al_eq(al_head(expr), al_sym("fused"))) {
      return xa_air_opt_lv_fused_broadcasts(
        al_nth(int64_t{2}, expr),
        vty,
        lp,
        fx,
        al_at_c<2>(dk),
        conds,
        ms,
        nullptr
      );
    } else {
      return xa_air_opt_lv_map_prep_sc(ety, vty, expr, lp, fx, al_at_c<2>(dk), conds, ms);
    }
  }();
  if (al_is_null(scp)) {
    return nullptr;
  } else {
    const auto vsc = al_nth(int64_t{0}, scp);
    const auto vz = [&]() -> AlVal {
      if (!al_is_null(ovf_k)) {
        return xa_air_opt_loop_emit(
          al_nth(int64_t{2}, scp),
          "lv_vz",
          vty,
          "v.broadcast",
          al_list(al_list(al_sym("imm-type"), vty), al_list(al_sym("imm-i"), int64_t{0})),
          fx
        );
      } else {
        return al_cons(nullptr, al_nth(int64_t{2}, scp));
      }
    }();
    const auto vb = [&]() -> AlVal {
      if (al_eq(ovf_k, al_sym("mul"))) {
        return xa_air_opt_loop_emit(
          al_tail(vz),
          "lv_vm",
          vty,
          "v.broadcast",
          al_list(al_list(al_sym("imm-type"), vty), al_list(al_sym("imm-i"), int64_t{32768})),
          fx
        );
      } else {
        return al_cons(nullptr, al_tail(vz));
      }
    }();
    const auto all = xa_air_opt_loop_all(al_nth(int64_t{1}, scp), al_tail(vb), fx);
    const auto tk0 = al_at_c<1>(al_tail(all));
    const auto vb_nm = xa_air_opt_loop_fresh_blk(al_at_c<5>(lp), "_vb", int64_t{0}, al_at_c<1>(fx), tk0);
    const auto ve_nm = [&]() -> AlVal {
      if (!al_is_null(ovf_k)) {
        return xa_air_opt_loop_fresh_blk(
          al_at_c<5>(lp),
          "_ve",
          int64_t{0},
          al_at_c<1>(fx),
          al_put(tk0, vb_nm, true)
        );
      } else {
        return nullptr;
      }
    }();
    const auto tk1 = al_if((!al_is_null(ovf_k)), [&]() { return al_put(al_put(tk0, vb_nm, true), ve_nm, true); }, [&]() { return al_put(tk0, vb_nm, true); });
    const auto vo_nm = al_if((!al_is_null(ovf_k)), [&]() { return xa_air_opt_licm_fresh("lv_vo", "_", int64_t{0}, al_at_c<2>(fx), tk1); }, [&]() { return nullptr; });
    const auto eps = al_if((!al_is_null(ovf_k)), [&]() { return al_list(al_list(vo_nm, vty)); }, [&]() { return nullptr; });
    const auto tk2 = al_if((!al_is_null(ovf_k)), [&]() { return al_put(tk1, vo_nm, true); }, [&]() { return tk1; });
    const auto vh = xa_air_opt_lv_mk_vhdr(lp, iv, fx, al_at_c<1>(pr), eps, vb_nm, ve_nm, tk2);
    const auto vbody_r = xa_air_opt_lv_map_body(
      vb_nm,
      al_nth(int64_t{1}, vh),
      al_nth(int64_t{2}, vh),
      al_nth(int64_t{3}, vh),
      al_nth(int64_t{4}, vh),
      mdst,
      msrcs,
      vsc,
      al_head(vb),
      ovf_k,
      iv,
      spec,
      vty,
      fx,
      al_nth(int64_t{5}, vh)
    );
    const auto dps = xa_air_opt_loop_param_vars(al_at_c<1>(dk), nullptr);
    const auto pwf_idx = al_at_c<6>(spec);
    const auto vh_args0 = [&]() -> AlVal {
      if (pwf_idx >= int64_t{0}) {
        return xa_air_opt_lv_set_nth(
          dps,
          pwf_idx,
          al_list(al_sym("imm-i"), int64_t{1}),
          int64_t{0},
          nullptr
        );
      } else {
        return dps;
      }
    }();
    const auto vh_args = al_if((!al_is_null(ovf_k)), [&]() { return al_append(vh_args0, al_list(al_head(vz))); }, [&]() { return vh_args0; });
    const auto dterm = xa_air_mk_term(
      "br",
      al_list(
        al_head(all),
        al_list(al_sym("blk-ref"), al_nth(int64_t{1}, vh), vh_args),
        al_list(al_sym("blk-ref"), al_at_c<5>(lp), dps)
      ),
      nullptr,
      nullptr
    );
    const auto dblk = xa_air_opt_loop_disp_blk(dk, al_tail(all), dterm);
    const auto new_blks = [&]() -> AlVal {
      if (!al_is_null(ovf_k)) {
        return al_list(
          dblk,
          al_nth(int64_t{0}, vh),
          al_head(vbody_r),
          xa_air_opt_lv_map_ovf_exit(ve_nm, lp, dps, ovf_k, fx, al_tail(vbody_r))
        );
      } else {
        return al_list(dblk, al_nth(int64_t{0}, vh), al_head(vbody_r));
      }
    }();
    return al_cons(xa_air_opt_loop_assemble(fn, fx, lp, AlMap{}, new_blks, al_at_c<0>(dk)), al_nth(int64_t{1}, vh));
  }
}

/// Materialize each invariant fused operand once, leaving a nil slot for each vector load.
[[nodiscard]] AlVal xa_air_opt_lv_fused_broadcasts(auto ls, auto vty, auto lp, auto fx, auto am, auto conds, auto ms, auto acc) {
  if (al_is_null(ls)) {
    return al_list(al_reverse(acc), conds, ms);
  } else if (al_eq(al_head(al_head(ls)), al_sym("vec"))) {
    return xa_air_opt_lv_fused_broadcasts(
      al_tail(ls),
      vty,
      lp,
      fx,
      am,
      conds,
      ms,
      al_cons(nullptr, acc)
    );
  } else {
    const auto r = xa_air_opt_loop_mat(al_nth(int64_t{1}, al_head(ls)), lp, fx, am, ms, int64_t{0});
    if (al_is_null(r)) {
      return nullptr;
    } else {
      const auto b = xa_air_opt_loop_emit(
        al_tail(r),
        "lv_vs",
        vty,
        "v.broadcast",
        al_list(al_list(al_sym("imm-type"), vty), al_head(r)),
        fx
      );
      return xa_air_opt_lv_fused_broadcasts(
        al_tail(ls),
        vty,
        lp,
        fx,
        am,
        conds,
        al_tail(b),
        al_cons(al_head(b), acc)
      );
    }
  }
}

/// Multiply peeled lanes by +1 before fusion to preserve the scalar conversions' NaN quieting order.
// local
[[nodiscard]] AlVal xa_air_opt_lv_fused_quiet(auto r, auto vty, auto fx) {
  const auto one = xa_air_opt_loop_emit(
    al_tail(r),
    "lv_f1",
    vty,
    "v.broadcast",
    al_list(al_list(al_sym("imm-type"), vty), sexp(al_sym("imm-f"), "1.0")),
    fx
  );
  return xa_air_opt_loop_emit(
    al_tail(one),
    "lv_fq",
    vty,
    "v.mul",
    al_list(al_head(r), al_head(one)),
    fx
  );
}

/// Assemble ordered FMA operands from vector loads and preheader broadcasts.
[[nodiscard]] AlVal xa_air_opt_lv_fused_loads(auto srcs, auto scs, auto leaves, auto off, auto vty, auto ms, auto fx, auto acc) {
  if (al_is_null(scs)) {
    return al_cons(al_reverse(acc), ms);
  } else if (al_truthy(al_head(scs))) {
    return xa_air_opt_lv_fused_loads(
      srcs,
      al_tail(scs),
      al_tail(leaves),
      off,
      vty,
      ms,
      fx,
      al_cons(al_head(scs), acc)
    );
  } else {
    const auto r = xa_air_opt_loop_emit(
      ms,
      "lv_fl",
      vty,
      "v.load",
      al_list(al_list(al_sym("imm-type"), vty), al_head(srcs), off),
      fx
    );
    const auto q = al_if(al_truthy(al_nth(int64_t{2}, al_head(leaves))), [&]() { return xa_air_opt_lv_fused_quiet(r, vty, fx); }, [&]() { return r; });
    return xa_air_opt_lv_fused_loads(
      al_tail(srcs),
      al_tail(scs),
      al_tail(leaves),
      off,
      vty,
      al_tail(q),
      fx,
      al_cons(al_head(q), acc)
    );
  }
}

/// Lower a fused negative product per lane: no portable vector FMSUB, and negating a multiplicand changes NaN bits.
[[nodiscard]] AlVal xa_air_opt_lv_fmsub_stores(auto args, auto dst, auto off, auto vty, int64_t k, auto ms, auto fx) {
  if (k == al_nth(int64_t{2}, vty)) {
    return ms;
  } else {
    const auto ety = al_nth(int64_t{1}, vty);
    const auto ty = al_list(al_sym("imm-type"), ety);
    const auto ix = al_list(al_sym("imm-i"), k);
    const auto a = xa_air_opt_loop_emit(
      ms,
      "lv_fa",
      ety,
      "v.extract",
      al_list(ty, al_nth(int64_t{0}, args), ix),
      fx
    );
    const auto b = xa_air_opt_loop_emit(
      al_tail(a),
      "lv_fb",
      ety,
      "v.extract",
      al_list(ty, al_nth(int64_t{1}, args), ix),
      fx
    );
    const auto c = xa_air_opt_loop_emit(
      al_tail(b),
      "lv_fc",
      ety,
      "v.extract",
      al_list(ty, al_nth(int64_t{2}, args), ix),
      fx
    );
    const auto r = xa_air_opt_loop_emit(
      al_tail(c),
      "lv_fs",
      ety,
      "l.fmsub",
      al_list(al_head(a), al_head(b), al_head(c)),
      fx
    );
    const auto delta = al_fx_mul(k, (al_equal(ety, "f64") ? int64_t{8} : int64_t{4}));
    const auto st = xa_air_mk_inst(
      nullptr,
      "l.storex",
      al_list(
        ty,
        dst,
        off,
        al_list(al_sym("imm-i"), int64_t{1}),
        al_list(al_sym("imm-i"), delta),
        al_head(r)
      ),
      nullptr,
      nullptr,
      nullptr
    );
    const auto m = al_tail(r);
    return xa_air_opt_lv_fmsub_stores(
      args,
      dst,
      off,
      vty,
      al_fx_add(k, int64_t{1}),
      std::vector<AlVal>{al_cons(st, al_at_c<0>(m)), al_at_c<1>(m), al_at_c<2>(m)},
      fx
    );
  }
}

/// Emit a fused map body after alias and bounds proofs, without changing the scalar epilogue.
[[nodiscard]] AlVal xa_air_opt_lv_fused_map_store(auto expr, auto msrcs, auto vsc, auto mdst, auto off, auto vty, auto fx) {
  const auto r = xa_air_opt_lv_fused_loads(
    msrcs,
    vsc,
    al_nth(int64_t{2}, expr),
    al_head(off),
    vty,
    al_tail(off),
    fx,
    nullptr
  );
  if (al_equal(al_nth(int64_t{1}, expr), "l.fmsub")) {
    return xa_air_opt_lv_fmsub_stores(
      al_head(r),
      mdst,
      al_head(off),
      vty,
      int64_t{0},
      al_tail(r),
      fx
    );
  } else {
    const auto v = xa_air_opt_loop_emit(al_tail(r), "lv_fm", vty, "v.fma", al_head(r), fx);
    const auto st = xa_air_mk_inst(
      nullptr,
      "v.store",
      al_list(al_list(al_sym("imm-type"), vty), mdst, al_head(off), al_head(v)),
      nullptr,
      nullptr,
      nullptr
    );
    const auto m = al_tail(v);
    return std::vector<AlVal>{al_cons(st, al_at_c<0>(m)), al_at_c<1>(m), al_at_c<2>(m)};
  }
}

/// Updates `v_ovf` in `i32-vec` add/sub/mul map bodies: returns `(vo2 . state)`.
[[nodiscard]] AlVal xa_air_opt_lv_map_ovf_step(auto ovf_k, auto vo, auto o0, auto o1, auto res, auto v32k, auto vty, auto ms, auto fx) {
  if (al_eq(ovf_k, al_sym("add"))) {
    const auto x0 = xa_air_opt_loop_emit(ms, "lv_x0", vty, "v.xor", al_list(o0, res), fx);
    const auto x1 = xa_air_opt_loop_emit(al_tail(x0), "lv_x1", vty, "v.xor", al_list(o1, res), fx);
    const auto an = xa_air_opt_loop_emit(
      al_tail(x1),
      "lv_oa",
      vty,
      "v.and",
      al_list(al_head(x0), al_head(x1)),
      fx
    );
    return xa_air_opt_loop_emit(al_tail(an), "lv_vo", vty, "v.or", al_list(vo, al_head(an)), fx);
  } else if (al_eq(ovf_k, al_sym("sub"))) {
    const auto x0 = xa_air_opt_loop_emit(ms, "lv_x0", vty, "v.xor", al_list(o0, o1), fx);
    const auto x1 = xa_air_opt_loop_emit(al_tail(x0), "lv_x1", vty, "v.xor", al_list(o0, res), fx);
    const auto an = xa_air_opt_loop_emit(
      al_tail(x1),
      "lv_oa",
      vty,
      "v.and",
      al_list(al_head(x0), al_head(x1)),
      fx
    );
    return xa_air_opt_loop_emit(al_tail(an), "lv_vo", vty, "v.or", al_list(vo, al_head(an)), fx);
  } else {
    const auto b0 = xa_air_opt_loop_emit(ms, "lv_b0", vty, "v.add", al_list(o0, v32k), fx);
    const auto b1 = xa_air_opt_loop_emit(al_tail(b0), "lv_b1", vty, "v.add", al_list(o1, v32k), fx);
    const auto or0 = xa_air_opt_loop_emit(
      al_tail(b1),
      "lv_or",
      vty,
      "v.or",
      al_list(al_head(b0), al_head(b1)),
      fx
    );
    return xa_air_opt_loop_emit(al_tail(or0), "lv_vo", vty, "v.or", al_list(vo, al_head(or0)), fx);
  }
}

/// Builds the 128-bit SIMD elementwise map body block: returns `(blk . taken)`.
[[nodiscard]] AlVal xa_air_opt_lv_map_body(auto vb_nm, auto vh_nm, auto hvars, auto evars, auto xv, auto mdst, auto msrcs, auto vsc, auto v32k, auto ovf_k, auto iv, auto spec, auto vty, auto fx, auto taken) {
  const auto ms0 = xa_air_opt_loop_ms(taken);
  const auto sc = al_at_c<2>(spec);
  const auto lanes = al_at_c<3>(spec);
  const auto off = xa_air_opt_lv_byte_off(xv, iv, sc, int64_t{11}, ms0, fx);
  const auto expr = al_at_c<7>(spec);
  const auto comp = [&]() -> AlVal {
    if (al_eq(al_head(expr), al_sym("fused"))) {
      return nullptr;
    } else if (al_eq(al_head(expr), al_sym("axpy"))) {
      const auto la = xa_air_opt_loop_emit(
        al_tail(off),
        "lv_la",
        vty,
        "v.load",
        al_list(al_list(al_sym("imm-type"), vty), al_nth(int64_t{0}, msrcs), al_head(off)),
        fx
      );
      const auto lb = xa_air_opt_loop_emit(
        al_tail(la),
        "lv_lb",
        vty,
        "v.load",
        al_list(al_list(al_sym("imm-type"), vty), al_nth(int64_t{1}, msrcs), al_head(off)),
        fx
      );
      const auto margs = al_if(al_truthy(al_nth(int64_t{4}, expr)), [&]() { return al_list(vsc, al_head(la)); }, [&]() { return al_list(al_head(la), vsc); });
      const auto mp = xa_air_opt_loop_emit(al_tail(lb), "lv_mp", vty, "v.mul", margs, fx);
      const auto aargs = al_if(al_truthy(al_nth(int64_t{5}, expr)), [&]() { return al_list(al_head(lb), al_head(mp)); }, [&]() { return al_list(al_head(mp), al_head(lb)); });
      const auto ad = xa_air_opt_loop_emit(al_tail(mp), "lv_ad", vty, "v.add", aargs, fx);
      return al_list(al_head(ad), al_head(la), al_head(lb), al_tail(ad));
    } else {
      const auto l0 = al_nth(int64_t{2}, expr);
      const auto l1 = al_nth(int64_t{3}, expr);
      const auto o0 = [&]() -> AlVal {
        if (al_eq(al_head(l0), al_sym("vec"))) {
          return xa_air_opt_loop_emit(
            al_tail(off),
            "lv_la",
            vty,
            "v.load",
            al_list(al_list(al_sym("imm-type"), vty), al_nth(int64_t{0}, msrcs), al_head(off)),
            fx
          );
        } else {
          return al_cons(vsc, al_tail(off));
        }
      }();
      const auto s1 = al_if(al_eq(al_head(l0), al_sym("vec")), [&]() { return al_nth(int64_t{1}, msrcs); }, [&]() { return al_nth(int64_t{0}, msrcs); });
      const auto o1 = [&]() -> AlVal {
        if (al_eq(al_head(l1), al_sym("vec"))) {
          return xa_air_opt_loop_emit(
            al_tail(o0),
            "lv_lb",
            vty,
            "v.load",
            al_list(al_list(al_sym("imm-type"), vty), s1, al_head(off)),
            fx
          );
        } else {
          return al_cons(vsc, al_tail(o0));
        }
      }();
      const auto vr = xa_air_opt_loop_emit(
        al_tail(o1),
        "lv_vr",
        vty,
        al_nth(int64_t{1}, expr),
        al_list(al_head(o0), al_head(o1)),
        fx
      );
      return al_list(al_head(vr), al_head(o0), al_head(o1), al_tail(vr));
    }
  }();
  const auto ms1 = [&]() -> AlVal {
    if (al_is_null(comp)) {
      return xa_air_opt_lv_fused_map_store(expr, msrcs, vsc, mdst, off, vty, fx);
    } else {
      const auto st_ins = xa_air_mk_inst(
        nullptr,
        "v.store",
        al_list(al_list(al_sym("imm-type"), vty), mdst, al_head(off), al_nth(int64_t{0}, comp)),
        nullptr,
        nullptr,
        nullptr
      );
      return std::vector<AlVal>{
        al_cons(st_ins, al_at_c<0>(al_nth(int64_t{3}, comp))),
        al_at_c<1>(al_nth(int64_t{3}, comp)),
        al_at_c<2>(al_nth(int64_t{3}, comp)),
      };
    }
  }();
  const auto vo2 = [&]() -> AlVal {
    if (!al_is_null(ovf_k)) {
      return xa_air_opt_lv_map_ovf_step(
        ovf_k,
        al_nth(int64_t{0}, evars),
        al_nth(int64_t{1}, comp),
        al_nth(int64_t{2}, comp),
        al_nth(int64_t{0}, comp),
        v32k,
        vty,
        ms1,
        fx
      );
    } else {
      return al_cons(nullptr, ms1);
    }
  }();
  const auto in = xa_air_opt_lv_step_iv(xv, iv, lanes, al_tail(vo2), fx);
  const auto args1 = xa_air_opt_lv_set_nth(hvars, al_at_c<0>(iv), al_head(in), int64_t{0}, nullptr);
  const auto args2 = al_if((!al_is_null(ovf_k)), [&]() { return al_append(args1, al_list(al_head(vo2))); }, [&]() { return args1; });
  const auto blk = xa_air_mk_blk(
    int64_t{-1},
    vb_nm,
    nullptr,
    xa_air_list_to_vec(al_reverse(al_at_c<0>(al_tail(in)))),
    xa_air_opt_loop_jump(al_list(al_sym("blk-ref"), vh_nm, args2)),
    nullptr
  );
  return al_cons(blk, al_at_c<1>(al_tail(in)));
}

/// Matches an `i32-vec` sum (1 load) or dot-product (2 loads) reduction loop: returns `#(kind srcA srcB aidx aval)` or nil.
[[nodiscard]] AlVal xa_air_opt_lv_match_i32_sumdot(auto lp, auto iv, auto fx) {
  const auto blocks = al_at_c<0>(fx);
  const auto bids = al_at_c<2>(lp);
  const auto tbid = al_get(al_at_c<1>(fx), al_nth(int64_t{1}, al_at_c<6>(iv)));
  const auto tblk = al_if(al_is_int(tbid), [&]() { return al_vec_ref(blocks, tbid); }, [&]() { return nullptr; });
  const auto mc = [&]() -> AlVal {
    if (al_is_null(tblk)) {
      return nullptr;
    } else {
      return xa_air_opt_lv_mem_counts(
        xa_air_blk_insts(tblk),
        int64_t{0},
        al_len(xa_air_blk_insts(tblk)),
        int64_t{0},
        int64_t{0}
      );
    }
  }();
  if (!((xa_list_len(bids) == int64_t{2}) &&
    al_is_int(tbid) &&
    (tbid == al_at_c<3>(lp)) &&
    al_truthy(xa_air_opt_lv_pure_blk_p(tblk)) &&
    (al_equal(mc, al_cons(int64_t{1}, int64_t{0})) ||
      al_equal(mc, al_cons(int64_t{2}, int64_t{0}))))) {
    return nullptr;
  } else {
    return xa_air_opt_lv_find_i32_sd_param(
      xa_air_blk_params(al_vec_ref(blocks, al_at_c<0>(lp))),
      int64_t{0},
      al_head(mc),
      lp,
      iv,
      fx
    );
  }
}

/// Finds the unique non-IV varying header parameter that accumulates an `i32-vec` sum or dot-product.
[[nodiscard]] AlVal xa_air_opt_lv_find_i32_sd_param(auto hps, int64_t k, int64_t nl, auto lp, auto iv, auto fx) {
  if (al_is_null(hps)) {
    return nullptr;
  } else {
    const auto p = al_head(hps);
    const auto pn = al_nth(int64_t{0}, p);
    const auto pty = al_nth(int64_t{1}, p);
    const auto la = al_nth(k, al_at_c<6>(lp));
    if ((k == al_at_c<0>(iv)) || al_equal(la, al_list(al_sym("var"), pn))) {
      return xa_air_opt_lv_find_i32_sd_param(al_tail(hps), al_fx_add(k, int64_t{1}), nl, lp, iv, fx);
    } else {
      const auto aval = al_equal(pty, "val");
      const auto w = [&]() -> AlVal {
        if (al_truthy(aval) && al_equal(xa_air_opt_loop_def_op(la, fx), "l.fix.word")) {
          return al_head(xa_air_opt_loop_def_args(la, fx));
        } else if (al_equal(pty, "i64")) {
          return la;
        } else {
          return nullptr;
        }
      }();
      const auto wa = al_if(((!al_is_null(w)) && al_equal(xa_air_opt_loop_def_op(w, fx), "l.add")), [&]() { return xa_air_opt_loop_def_args(w, fx); }, [&]() { return nullptr; });
      const auto hps0 = xa_air_blk_params(al_vec_ref(al_at_c<0>(fx), al_at_c<0>(lp)));
      if (!((!al_is_null(wa)) &&
        (xa_list_len(wa) == int64_t{2}) &&
        ((!al_truthy(aval)) || al_truthy(xa_air_opt_loop_fix_param_p(pn, lp, fx))) &&
        al_truthy(xa_air_opt_lv_other_inv_p(hps0, int64_t{0}, al_at_c<0>(iv), al_list(k), lp, fx)))) {
        return nullptr;
      } else {
        const auto o0 = xa_air_opt_loop_x_p(al_nth(int64_t{0}, wa), pn, aval, fx);
        const auto o1 = xa_air_opt_loop_x_p(al_nth(int64_t{1}, wa), pn, aval, fx);
        const auto eop = [&]() -> AlVal {
          if (al_truthy(o0)) {
            return al_nth(int64_t{1}, wa);
          } else if (al_truthy(o1)) {
            return al_nth(int64_t{0}, wa);
          } else {
            return nullptr;
          }
        }();
        if (al_is_null(eop)) {
          return nullptr;
        } else if (nl == int64_t{1}) {
          const auto s = xa_air_opt_lv_i32_load(eop, aval, lp, iv, fx);
          if (al_is_null(s)) {
            return nullptr;
          } else {
            return std::vector<AlVal>{al_sym("sum"), s, nullptr, k, aval};
          }
        } else if (al_equal(xa_air_opt_loop_def_op(eop, fx), "l.mul")) {
          const auto ma = xa_air_opt_loop_def_args(eop, fx);
          const auto s0 = xa_air_opt_lv_i32_load(al_nth(int64_t{0}, ma), nullptr, lp, iv, fx);
          const auto s1 = xa_air_opt_lv_i32_load(al_nth(int64_t{1}, ma), aval, lp, iv, fx);
          const auto t0 = al_if((al_truthy(aval) && (al_is_null(s0) || al_is_null(s1))), [&]() { return xa_air_opt_lv_i32_load(al_nth(int64_t{0}, ma), true, lp, iv, fx); }, [&]() { return nullptr; });
          const auto t1 = al_if((!al_is_null(t0)), [&]() { return xa_air_opt_lv_i32_load(al_nth(int64_t{1}, ma), nullptr, lp, iv, fx); }, [&]() { return nullptr; });
          if ((!al_is_null(s0)) && (!al_is_null(s1))) {
            return std::vector<AlVal>{al_sym("dot"), s0, s1, k, aval};
          } else if ((!al_is_null(t0)) && (!al_is_null(t1))) {
            return std::vector<AlVal>{al_sym("dot"), t0, t1, k, aval};
          } else {
            return xa_air_opt_lv_match_u8_mul(ma, k, aval, lp, iv, fx);
          }
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Emits the 4-wide `v4i32` sum or dot-product loop with exact signed-32 overflow fallback to scalar `H(dps)`.
[[nodiscard]] AlVal xa_air_opt_lv_emit_i32_sumdot(auto fn, auto fx, auto lp, auto iv, auto spec) {
  const auto dk = xa_air_opt_loop_disp(lp, fx, AlMap{});
  const auto am = al_at_c<2>(dk);
  const auto dot_p = al_eq(al_at_c<0>(spec), al_sym("dot"));
  const auto pr = xa_air_opt_lv_pre_range(lp, iv, fx, dk, int64_t{4});
  const auto msa = al_if(al_is_null(pr), [&]() { return nullptr; }, [&]() { return xa_air_opt_loop_mat(al_at_c<1>(spec), lp, fx, am, al_at_c<4>(pr), int64_t{0}); });
  const auto msb = [&]() -> AlVal {
    if (al_is_null(msa)) {
      return nullptr;
    } else if (al_truthy(dot_p)) {
      return xa_air_opt_loop_mat(al_at_c<2>(spec), lp, fx, am, al_tail(msa), int64_t{0});
    } else {
      return al_cons(nullptr, al_tail(msa));
    }
  }();
  if (al_is_null(msb)) {
    return nullptr;
  } else {
    const auto vty = al_list(al_sym("vec"), "i32", int64_t{4});
    const auto cla = xa_air_opt_lv_chk_len(al_head(msa), int64_t{3}, al_at_c<3>(pr), al_tail(msb), fx);
    const auto clb = [&]() -> AlVal {
      if (al_truthy(dot_p)) {
        return xa_air_opt_lv_chk_len(al_head(msb), int64_t{3}, al_at_c<3>(pr), al_tail(cla), fx);
      } else {
        const auto b0 = xa_air_opt_loop_b0(iv, dk, al_tail(cla), fx);
        const auto tc = xa_air_opt_loop_emit(
          al_tail(b0),
          "lv_tc",
          "i64",
          "l.sub",
          al_list(al_at_c<2>(pr), al_head(b0)),
          fx
        );
        return xa_air_opt_loop_emit(
          al_tail(tc),
          "lv_cm",
          "b1",
          "l.le",
          al_list(
            al_head(tc),
            al_list(
              al_sym("imm-i"),
              (al_truthy(al_at_c<2>(iv)) ? int64_t{2097152} : int64_t{262144})
            )
          ),
          fx
        );
      }
    }();
    const auto vz = xa_air_opt_loop_emit(
      al_tail(clb),
      "lv_vz",
      vty,
      "v.broadcast",
      al_list(al_list(al_sym("imm-type"), vty), al_list(al_sym("imm-i"), int64_t{0})),
      fx
    );
    const auto vb = xa_air_opt_loop_emit(
      al_tail(vz),
      "lv_vb",
      vty,
      "v.broadcast",
      al_list(al_list(al_sym("imm-type"), vty), al_list(al_sym("imm-i"), int64_t{32768})),
      fx
    );
    const auto vg = [&]() -> AlVal {
      if (al_truthy(dot_p)) {
        return xa_air_opt_loop_emit(
          al_tail(vb),
          "lv_vg",
          vty,
          "v.broadcast",
          al_list(al_list(al_sym("imm-type"), vty), al_list(al_sym("imm-i"), int64_t{1073741824})),
          fx
        );
      } else {
        return al_cons(nullptr, al_tail(vb));
      }
    }();
    const auto cs = al_cons(al_head(clb), al_cons(al_head(cla), al_at_c<0>(pr)));
    const auto all = xa_air_opt_loop_all(cs, al_tail(vg), fx);
    const auto tk0 = al_at_c<1>(al_tail(all));
    const auto vb_nm = xa_air_opt_loop_fresh_blk(al_at_c<5>(lp), "_vb", int64_t{0}, al_at_c<1>(fx), tk0);
    const auto ve_nm = xa_air_opt_loop_fresh_blk(
      al_at_c<5>(lp),
      "_ve",
      int64_t{0},
      al_at_c<1>(fx),
      al_put(tk0, vb_nm, true)
    );
    const auto tk1 = al_put(al_put(tk0, vb_nm, true), ve_nm, true);
    const auto va_n = xa_air_opt_licm_fresh("lv_va", "_", int64_t{0}, al_at_c<2>(fx), tk1);
    const auto vo_n = xa_air_opt_licm_fresh("lv_vo", "_", int64_t{0}, al_at_c<2>(fx), al_put(tk1, va_n, true));
    const auto vr_n = [&]() -> AlVal {
      if (al_truthy(dot_p)) {
        return xa_air_opt_licm_fresh(
          "lv_vr",
          "_",
          int64_t{0},
          al_at_c<2>(fx),
          al_put(al_put(tk1, va_n, true), vo_n, true)
        );
      } else {
        return nullptr;
      }
    }();
    const auto eps = al_if(al_truthy(dot_p), [&]() { return al_list(al_list(va_n, vty), al_list(vo_n, vty), al_list(vr_n, vty)); }, [&]() { return al_list(al_list(va_n, vty), al_list(vo_n, vty)); });
    const auto tk2 = al_if(al_truthy(dot_p), [&]() { return al_put(al_put(al_put(tk1, va_n, true), vo_n, true), vr_n, true); }, [&]() { return al_put(al_put(tk1, va_n, true), vo_n, true); });
    const auto vh = xa_air_opt_lv_mk_vhdr(lp, iv, fx, al_at_c<1>(pr), eps, vb_nm, ve_nm, tk2);
    const auto vbody = xa_air_opt_lv_i32_sd_body(
      vb_nm,
      al_nth(int64_t{1}, vh),
      al_nth(int64_t{2}, vh),
      al_nth(int64_t{3}, vh),
      al_nth(int64_t{4}, vh),
      al_head(msa),
      al_head(msb),
      al_cons(al_head(vb), al_head(vg)),
      iv,
      dot_p,
      fx,
      al_nth(int64_t{5}, vh)
    );
    const auto dps = xa_air_opt_loop_param_vars(al_at_c<1>(dk), nullptr);
    const auto vexit = xa_air_opt_lv_i32_sd_exit(ve_nm, lp, dps, spec, fx, al_tail(vbody));
    const auto init_e = al_if(al_truthy(dot_p), [&]() { return al_list(al_head(vz), al_head(vz), al_head(vz)); }, [&]() { return al_list(al_head(vz), al_head(vz)); });
    const auto dterm = xa_air_mk_term(
      "br",
      al_list(
        al_head(all),
        al_list(al_sym("blk-ref"), al_nth(int64_t{1}, vh), al_append(dps, init_e)),
        al_list(al_sym("blk-ref"), al_at_c<5>(lp), dps)
      ),
      nullptr,
      nullptr
    );
    const auto dblk = xa_air_opt_loop_disp_blk(dk, al_tail(all), dterm);
    return al_cons(xa_air_opt_loop_assemble(
      fn,
      fx,
      lp,
      AlMap{},
      al_list(dblk, al_nth(int64_t{0}, vh), al_head(vbody), vexit),
      al_at_c<0>(dk)
    ), al_nth(int64_t{1}, vh));
  }
}

/// Builds the 4-wide `v4i32` sum/dot body block with overflow and range tracking.
[[nodiscard]] AlVal xa_air_opt_lv_i32_sd_body(auto vb_nm, auto vh_nm, auto hvars, auto evars, auto xv, auto msa, auto msb, auto vk, auto iv, auto dot_p, auto fx, auto taken) {
  const auto vty = al_list(al_sym("vec"), "i32", int64_t{4});
  const auto v32k = al_head(vk);
  const auto ms0 = xa_air_opt_loop_ms(taken);
  const auto off = xa_air_opt_lv_byte_off(xv, iv, int64_t{4}, int64_t{11}, ms0, fx);
  const auto la = xa_air_opt_loop_emit(
    al_tail(off),
    "lv_la",
    vty,
    "v.load",
    al_list(al_list(al_sym("imm-type"), vty), msa, al_head(off)),
    fx
  );
  const auto step = [&]() -> AlVal {
    if (al_truthy(dot_p)) {
      const auto lb = xa_air_opt_loop_emit(
        al_tail(la),
        "lv_lb",
        vty,
        "v.load",
        al_list(al_list(al_sym("imm-type"), vty), msb, al_head(off)),
        fx
      );
      const auto pr = xa_air_opt_loop_emit(
        al_tail(lb),
        "lv_pr",
        vty,
        "v.mul",
        al_list(al_head(la), al_head(lb)),
        fx
      );
      const auto rn = xa_air_opt_lv_map_ovf_step(
        al_sym("mul"),
        al_nth(int64_t{2}, evars),
        al_head(la),
        al_head(lb),
        al_head(pr),
        v32k,
        vty,
        al_tail(pr),
        fx
      );
      const auto va2 = xa_air_opt_loop_emit(
        al_tail(rn),
        "lv_va",
        vty,
        "v.add",
        al_list(al_nth(int64_t{0}, evars), al_head(pr)),
        fx
      );
      const auto ag = xa_air_opt_loop_emit(
        al_tail(va2),
        "lv_ag",
        vty,
        "v.add",
        al_list(al_nth(int64_t{0}, evars), al_tail(vk)),
        fx
      );
      const auto vo2 = xa_air_opt_loop_emit(
        al_tail(ag),
        "lv_vo",
        vty,
        "v.or",
        al_list(al_nth(int64_t{1}, evars), al_head(ag)),
        fx
      );
      return al_list(al_list(al_head(va2), al_head(vo2), al_head(rn)), al_tail(vo2));
    } else {
      const auto va2 = xa_air_opt_loop_emit(
        al_tail(la),
        "lv_va",
        vty,
        "v.add",
        al_list(al_nth(int64_t{0}, evars), al_head(la)),
        fx
      );
      const auto b0 = xa_air_opt_loop_emit(
        al_tail(va2),
        "lv_b0",
        vty,
        "v.add",
        al_list(al_head(la), v32k),
        fx
      );
      const auto vo2 = xa_air_opt_loop_emit(
        al_tail(b0),
        "lv_vo",
        vty,
        "v.or",
        al_list(al_nth(int64_t{1}, evars), al_head(b0)),
        fx
      );
      return al_list(al_list(al_head(va2), al_head(vo2)), al_tail(vo2));
    }
  }();
  const auto in = xa_air_opt_lv_step_iv(xv, iv, int64_t{4}, al_nth(int64_t{1}, step), fx);
  const auto args1 = xa_air_opt_lv_set_nth(hvars, al_at_c<0>(iv), al_head(in), int64_t{0}, nullptr);
  const auto blk = xa_air_mk_blk(
    int64_t{-1},
    vb_nm,
    nullptr,
    xa_air_list_to_vec(al_reverse(al_at_c<0>(al_tail(in)))),
    xa_air_opt_loop_jump(al_list(al_sym("blk-ref"), vh_nm, al_append(args1, al_nth(int64_t{0}, step)))),
    nullptr
  );
  return al_cons(blk, al_at_c<1>(al_tail(in)));
}

/// Adds an untagged `i64` horizontal sum `sm` into raw or tagged-fixnum accumulator `av`.
[[nodiscard]] AlVal xa_air_opt_lv_add_acc(auto sm, auto av, auto aval, auto ms, auto fx) {
  if (al_truthy(aval)) {
    const auto r8 = xa_air_opt_loop_emit(
      ms,
      "lv_r8",
      "i64",
      "l.shl",
      al_list(sm, al_list(al_sym("imm-i"), int64_t{3})),
      fx
    );
    const auto ab = xa_air_opt_loop_emit(al_tail(r8), "lv_ab", "i64", "l.val.bits", al_list(av), fx);
    const auto ac = xa_air_opt_loop_emit(
      al_tail(ab),
      "lv_ac",
      "i64",
      "l.add",
      al_list(al_head(ab), al_head(r8)),
      fx
    );
    return xa_air_opt_loop_emit(
      al_tail(ac),
      "lv_af",
      "val",
      "l.fix.word",
      al_list(al_head(ac)),
      fx
    );
  } else {
    return xa_air_opt_loop_emit(ms, "lv_ac", "i64", "l.add", al_list(av, sm), fx);
  }
}

/// Builds the `v4i32` sum/dot horizontal reduction + overflow/range check exit block.
[[nodiscard]] AlVal xa_air_opt_lv_i32_sd_exit(auto ve_nm, auto lp, auto dps, auto spec, auto fx, auto taken) {
  const auto vty = al_list(al_sym("vec"), "i32", int64_t{4});
  const auto dot_p = al_eq(al_at_c<0>(spec), al_sym("dot"));
  const auto hps = xa_air_blk_params(al_vec_ref(al_at_c<0>(fx), al_at_c<0>(lp)));
  const auto r = xa_air_opt_loop_name_vals(hps, fx, AlMap{}, taken);
  const auto eps0 = xa_air_opt_loop_ren_params(hps, al_head(r), nullptr);
  const auto hvs = xa_air_opt_loop_param_vars(eps0, nullptr);
  const auto va_n = xa_air_opt_licm_fresh("lv_ea", "_", int64_t{0}, al_at_c<2>(fx), al_tail(r));
  const auto vo_n = xa_air_opt_licm_fresh(
    "lv_eo",
    "_",
    int64_t{0},
    al_at_c<2>(fx),
    al_put(al_tail(r), va_n, true)
  );
  const auto vr_n = [&]() -> AlVal {
    if (al_truthy(dot_p)) {
      return xa_air_opt_licm_fresh(
        "lv_er",
        "_",
        int64_t{0},
        al_at_c<2>(fx),
        al_put(al_put(al_tail(r), va_n, true), vo_n, true)
      );
    } else {
      return nullptr;
    }
  }();
  const auto epx = al_if(al_truthy(dot_p), [&]() { return al_list(al_list(va_n, vty), al_list(vo_n, vty), al_list(vr_n, vty)); }, [&]() { return al_list(al_list(va_n, vty), al_list(vo_n, vty)); });
  const auto tk1 = al_if(al_truthy(dot_p), [&]() { return al_put(al_put(al_put(al_tail(r), va_n, true), vo_n, true), vr_n, true); }, [&]() { return al_put(al_put(al_tail(r), va_n, true), vo_n, true); });
  const auto ms0 = xa_air_opt_loop_ms(tk1);
  const auto sm = xa_air_opt_lv_red4_i32(al_list(al_sym("var"), va_n), "l.add", ms0, fx);
  const auto aidx = al_at_c<3>(spec);
  const auto av = al_nth(aidx, hvs);
  const auto comb = xa_air_opt_lv_add_acc(al_head(sm), av, al_at_c<4>(spec), al_tail(sm), fx);
  const auto rem_args = xa_air_opt_lv_set_nth(hvs, aidx, al_head(comb), int64_t{0}, nullptr);
  const auto oo = xa_air_opt_lv_red4_i32(al_list(al_sym("var"), vo_n), "l.or", al_tail(comb), fx);
  const auto om = xa_air_opt_loop_emit(
    al_tail(oo),
    "lv_om",
    "i64",
    "l.and",
    al_list(
      al_head(oo),
      al_list(al_sym("imm-i"), (al_truthy(dot_p) ? int64_t{-2147483648} : int64_t{-65536}))
    ),
    fx
  );
  const auto chk = [&]() -> AlVal {
    if (al_truthy(dot_p)) {
      const auto ro = xa_air_opt_lv_red4_i32(al_list(al_sym("var"), vr_n), "l.or", al_tail(om), fx);
      const auto rm = xa_air_opt_loop_emit(
        al_tail(ro),
        "lv_rm",
        "i64",
        "l.and",
        al_list(al_head(ro), al_list(al_sym("imm-i"), int64_t{-65536})),
        fx
      );
      return xa_air_opt_loop_emit(
        al_tail(rm),
        "lv_ob",
        "i64",
        "l.or",
        al_list(al_head(om), al_head(rm)),
        fx
      );
    } else {
      return om;
    }
  }();
  const auto ok = xa_air_opt_loop_emit(
    al_tail(chk),
    "lv_ok",
    "b1",
    "l.eq",
    al_list(al_head(chk), al_list(al_sym("imm-i"), int64_t{0})),
    fx
  );
  return xa_air_mk_blk(
    int64_t{-1},
    ve_nm,
    al_append(eps0, epx),
    xa_air_list_to_vec(al_reverse(al_at_c<0>(al_tail(ok)))),
    xa_air_mk_term(
      "br",
      al_list(
        al_head(ok),
        al_list(al_sym("blk-ref"), al_at_c<5>(lp), rem_args),
        al_list(al_sym("blk-ref"), al_at_c<5>(lp), dps)
      ),
      nullptr,
      nullptr
    ),
    nullptr
  );
}

/// Classifies `(br (cmp c0 c1) (J t-arg) (J f-arg))` as `("v.min" . acc-first-p)` or `("v.max" . acc-first-p)`, or nil.
[[nodiscard]] AlVal xa_air_opt_lv_mm_dir(auto cop, auto c0, auto c1, auto x_cmp, auto a_cmp, auto t_is_x) {
  const auto lt_p = (al_equal(cop, "l.lt") || al_equal(cop, "l.le") || al_equal(cop, "olt"));
  const auto gt_p = (al_equal(cop, "l.gt") || al_equal(cop, "l.ge") || al_equal(cop, "ogt"));
  if (al_truthy(t_is_x) && al_equal(c0, x_cmp) && al_equal(c1, a_cmp)) {
    if (al_truthy(lt_p)) {
      return al_cons("v.min", nullptr);
    } else if (al_truthy(gt_p)) {
      return al_cons("v.max", nullptr);
    } else {
      return nullptr;
    }
  } else if (al_truthy(t_is_x) && al_equal(c0, a_cmp) && al_equal(c1, x_cmp)) {
    if (al_truthy(gt_p)) {
      return al_cons("v.min", nullptr);
    } else if (al_truthy(lt_p)) {
      return al_cons("v.max", nullptr);
    } else {
      return nullptr;
    }
  } else if ((!al_truthy(t_is_x)) && al_equal(c0, a_cmp) && al_equal(c1, x_cmp)) {
    if (al_truthy(lt_p)) {
      return al_cons("v.min", true);
    } else if (al_truthy(gt_p)) {
      return al_cons("v.max", true);
    } else {
      return nullptr;
    }
  } else if ((!al_truthy(t_is_x)) && al_equal(c0, x_cmp) && al_equal(c1, a_cmp)) {
    if (al_truthy(gt_p)) {
      return al_cons("v.min", true);
    } else if (al_truthy(lt_p)) {
      return al_cons("v.max", true);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Extracts integer compare `(cop c0 c1 x-val t-is-x acc-idx aval pn)` from a `br` diamond or if-converted `l.select` latch.
[[nodiscard]] AlVal xa_air_opt_lv_int_mm_br(auto cblk, auto lp, auto iv, auto fx) {
  const auto blocks = al_at_c<0>(fx);
  const auto blkidx = al_at_c<1>(fx);
  const auto cterm = xa_air_blk_term(cblk);
  const auto cargs = al_if(al_is_null(cterm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(cterm); });
  const auto lbid = al_at_c<3>(lp);
  const auto lblk = al_vec_ref(blocks, lbid);
  const auto lps = xa_air_blk_params(lblk);
  if ((!al_is_null(cterm)) && al_equal(xa_air_opt_licm_opstr(xa_air_term_op(cterm)), "jump")) {
    return xa_air_opt_lv_int_mm_sel(cblk, lp, iv, fx);
  } else if (!((!al_is_null(cterm)) &&
    al_equal(xa_air_opt_licm_opstr(xa_air_term_op(cterm)), "br") &&
    (xa_list_len(cargs) == int64_t{3}) &&
    (xa_list_len(lps) == int64_t{1}) &&
    (al_len(xa_air_blk_insts(lblk)) == int64_t{0}) &&
    al_equal(al_nth(int64_t{1}, al_nth(int64_t{1}, cargs)), xa_air_blk_name(lblk)) &&
    al_equal(al_nth(int64_t{1}, al_nth(int64_t{2}, cargs)), xa_air_blk_name(lblk)) &&
    (xa_list_len(al_nth(int64_t{2}, al_nth(int64_t{1}, cargs))) == int64_t{1}) &&
    (xa_list_len(al_nth(int64_t{2}, al_nth(int64_t{2}, cargs))) == int64_t{1}))) {
    return nullptr;
  } else {
    const auto cop = xa_air_opt_loop_def_op(al_nth(int64_t{0}, cargs), fx);
    const auto ca = xa_air_opt_loop_def_args(al_nth(int64_t{0}, cargs), fx);
    const auto ta = al_head(al_nth(int64_t{2}, al_nth(int64_t{1}, cargs)));
    const auto fa = al_head(al_nth(int64_t{2}, al_nth(int64_t{2}, cargs)));
    const auto hps = xa_air_blk_params(al_vec_ref(blocks, al_at_c<0>(lp)));
    const auto aidx = xa_air_opt_lv_find_latch_param(hps, int64_t{0}, al_nth(int64_t{0}, al_head(lps)), lp);
    if ((aidx < int64_t{0}) ||
      (aidx == al_at_c<0>(iv)) ||
      (!(xa_list_len(ca) == int64_t{2})) ||
      (!(al_truthy(xa_air_opt_lv_other_inv_p(hps, int64_t{0}, al_at_c<0>(iv), al_list(aidx), lp, fx))))) {
      return nullptr;
    } else {
      const auto p = al_nth(aidx, hps);
      const auto pn = al_nth(int64_t{0}, p);
      const auto aval = al_equal(al_nth(int64_t{1}, p), "val");
      const auto t_is_a = al_equal(ta, al_list(al_sym("var"), pn));
      const auto f_is_a = al_equal(fa, al_list(al_sym("var"), pn));
      if (!((al_equal(al_nth(int64_t{1}, p), "i64") ||
          (al_truthy(aval) && al_truthy(xa_air_opt_loop_fix_param_p(pn, lp, fx)))) &&
        ((al_truthy(t_is_a) && (!al_truthy(f_is_a))) || (al_truthy(f_is_a) && (!al_truthy(t_is_a)))))) {
        return nullptr;
      } else {
        return al_list(
          cop,
          al_nth(int64_t{0}, ca),
          al_nth(int64_t{1}, ca),
          al_if(al_truthy(f_is_a), [&]() { return ta; }, [&]() { return fa; }),
          f_is_a,
          aidx,
          aval,
          pn
        );
      }
    }
  }
}

/// Finds the header parameter index whose latch arg is `(var vn)`, or -1.
[[nodiscard]] AlVal xa_air_opt_lv_find_latch_param(auto hps, int64_t k, auto vn, auto lp) {
  if (al_is_null(hps)) {
    return int64_t{-1};
  } else if (al_equal(al_nth(k, al_at_c<6>(lp)), al_list(al_sym("var"), vn))) {
    return k;
  } else {
    return xa_air_opt_lv_find_latch_param(al_tail(hps), al_fx_add(k, int64_t{1}), vn, lp);
  }
}

/// Recognizes an `i32-vec` or `i64-vec` `min`/`max` reduction (direct 2/3-block or `i64` `chk61` 3/4/6/7-block): returns
/// `#(ety vop src aidx aval chk61)` or nil.
[[nodiscard]] AlVal xa_air_opt_lv_match_int_mm(auto lp, auto iv, auto fx) {
  const auto blocks = al_at_c<0>(fx);
  const auto blkidx = al_at_c<1>(fx);
  const auto bids = al_at_c<2>(lp);
  const auto nb = xa_list_len(bids);
  const auto tbid = al_get(blkidx, al_nth(int64_t{1}, al_at_c<6>(iv)));
  const auto tblk = al_if(al_is_int(tbid), [&]() { return al_vec_ref(blocks, tbid); }, [&]() { return nullptr; });
  const auto dres = [&]() -> AlVal {
    if (((nb == int64_t{2}) || (nb == int64_t{3})) &&
      (!al_is_null(tblk)) &&
      al_truthy(xa_air_opt_lv_pure_blk_p(tblk)) &&
      al_eq((nb == int64_t{2}), (tbid == al_at_c<3>(lp))) &&
      al_equal(xa_air_opt_lv_mem_counts(
        xa_air_blk_insts(tblk),
        int64_t{0},
        al_len(xa_air_blk_insts(tblk)),
        int64_t{0},
        int64_t{0}
      ), al_cons(int64_t{1}, int64_t{0}))) {
      const auto b = xa_air_opt_lv_int_mm_br(tblk, lp, iv, fx);
      if (al_is_null(b)) {
        return nullptr;
      } else {
        const auto xv = al_nth(int64_t{3}, b);
        const auto aval = al_nth(int64_t{6}, b);
        const auto pn = al_nth(int64_t{7}, b);
        const auto xb = [&]() -> AlVal {
          if (al_truthy(aval)) {
            if (al_equal(xa_air_opt_loop_def_op(xv, fx), "l.fix.word")) {
              return al_head(xa_air_opt_loop_def_args(xv, fx));
            } else {
              return nullptr;
            }
          } else {
            return xv;
          }
        }();
        const auto a_cmp = [&]() -> AlVal {
          if (al_truthy(xa_air_opt_loop_x_p(al_nth(int64_t{1}, b), pn, aval, fx))) {
            return al_nth(int64_t{1}, b);
          } else if (al_truthy(xa_air_opt_loop_x_p(al_nth(int64_t{2}, b), pn, aval, fx))) {
            return al_nth(int64_t{2}, b);
          } else {
            return nullptr;
          }
        }();
        const auto dir = [&]() -> AlVal {
          if (al_is_null(xb) || al_is_null(a_cmp)) {
            return nullptr;
          } else {
            return xa_air_opt_lv_mm_dir(
              al_nth(int64_t{0}, b),
              al_nth(int64_t{1}, b),
              al_nth(int64_t{2}, b),
              xb,
              a_cmp,
              al_nth(int64_t{4}, b)
            );
          }
        }();
        const auto s32 = al_if(al_is_null(dir), [&]() { return nullptr; }, [&]() { return xa_air_opt_lv_i32_load(xb, aval, lp, iv, fx); });
        const auto s64 = [&]() -> AlVal {
          if (al_is_null(dir) || (!al_is_null(s32))) {
            return nullptr;
          } else {
            const auto el = [&]() -> AlVal {
              if (al_truthy(aval)) {
                if (al_equal(xa_air_opt_loop_def_op(xb, fx), "l.shl") &&
                  al_equal(al_nth(int64_t{1}, xa_air_opt_loop_def_args(xb, fx)), al_list(al_sym("imm-i"), int64_t{3}))) {
                  return al_nth(int64_t{0}, xa_air_opt_loop_def_args(xb, fx));
                } else {
                  return nullptr;
                }
              } else {
                return xb;
              }
            }();
            if (al_is_null(el)) {
              return nullptr;
            } else {
              return xa_air_opt_lv_loadx_op(el, "i64", int64_t{8}, int64_t{11}, "i64-vec", lp, iv, fx);
            }
          }
        }();
        if (!al_is_null(s32)) {
          return std::vector<AlVal>{"i32", al_head(dir), s32, al_nth(int64_t{5}, b), aval, nullptr};
        } else if (!al_is_null(s64)) {
          return std::vector<AlVal>{"i64", al_head(dir), s64, al_nth(int64_t{5}, b), aval, nullptr};
        } else {
          return nullptr;
        }
      }
    } else {
      return nullptr;
    }
  }();
  if (!al_is_null(dres)) {
    return dres;
  } else if (((nb == int64_t{3}) || (nb == int64_t{4}) || (nb == int64_t{6}) || (nb == int64_t{7})) &&
    (!al_is_null(tblk)) &&
    al_truthy(xa_air_opt_lv_noncold_pure_p(bids, blocks)) &&
    al_equal(xa_air_opt_lv_mem_counts(
      xa_air_blk_insts(tblk),
      int64_t{0},
      al_len(xa_air_blk_insts(tblk)),
      int64_t{0},
      int64_t{0}
    ), al_cons(int64_t{1}, int64_t{0}))) {
    return xa_air_opt_lv_match_i64_mm_chk61(tblk, lp, iv, fx);
  } else {
    return nullptr;
  }
}

/// Recognizes the 6/7-block (or 3/4-block direct-trap) user-level `i64-vec-ref` `min`/`max` reduction with 61-bit fixnum check.
[[nodiscard]] AlVal xa_air_opt_lv_match_i64_mm_chk61(auto tblk, auto lp, auto iv, auto fx) {
  const auto blocks = al_at_c<0>(fx);
  const auto blkidx = al_at_c<1>(fx);
  const auto nb = xa_list_len(al_at_c<2>(lp));
  const auto tterm = xa_air_blk_term(tblk);
  const auto br61 = al_if(((!al_is_null(tterm)) && al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tterm)), "br")), [&]() { return xa_air_opt_lv_chk61_branch(xa_air_term_args(tterm), lp, iv, fx); }, [&]() { return nullptr; });
  if (al_is_null(br61)) {
    return nullptr;
  } else {
    const auto src = al_nth(int64_t{0}, br61);
    const auto sh_op = al_nth(int64_t{1}, br61);
    const auto okb = al_nth(int64_t{2}, br61);
    const auto slb = al_nth(int64_t{3}, br61);
    if (!((!al_is_null(src)) &&
      al_is_int(okb) &&
      al_is_int(slb) &&
      al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(blocks, slb)), "cold")))) {
      return nullptr;
    } else if (((nb == int64_t{3}) || (nb == int64_t{4})) &&
      al_eq((nb == int64_t{3}), (okb == al_at_c<3>(lp))) &&
      al_truthy(xa_air_opt_lv_trap_blk_p(slb, blocks))) {
      const auto b = xa_air_opt_lv_int_mm_br(al_vec_ref(blocks, okb), lp, iv, fx);
      if (al_is_null(b) ||
        (!(al_truthy(al_nth(int64_t{6}, b)))) ||
        (!(al_equal(xa_air_opt_loop_def_op(al_nth(int64_t{3}, b), fx), "l.fix.word") &&
          al_equal(xa_air_opt_loop_def_args(al_nth(int64_t{3}, b), fx), al_list(sh_op))))) {
        return nullptr;
      } else {
        const auto a_cmp = [&]() -> AlVal {
          if (al_truthy(xa_air_opt_loop_x_p(al_nth(int64_t{1}, b), al_nth(int64_t{7}, b), true, fx))) {
            return al_nth(int64_t{1}, b);
          } else if (al_truthy(xa_air_opt_loop_x_p(al_nth(int64_t{2}, b), al_nth(int64_t{7}, b), true, fx))) {
            return al_nth(int64_t{2}, b);
          } else {
            return nullptr;
          }
        }();
        const auto dir = [&]() -> AlVal {
          if (al_is_null(a_cmp)) {
            return nullptr;
          } else {
            return xa_air_opt_lv_mm_dir(
              al_nth(int64_t{0}, b),
              al_nth(int64_t{1}, b),
              al_nth(int64_t{2}, b),
              sh_op,
              a_cmp,
              al_nth(int64_t{4}, b)
            );
          }
        }();
        if (al_is_null(dir)) {
          return nullptr;
        } else {
          return std::vector<AlVal>{"i64", al_head(dir), src, al_nth(int64_t{5}, b), true, true};
        }
      }
    } else if (!((nb == int64_t{6}) || (nb == int64_t{7}))) {
      return nullptr;
    } else {
      const auto okt = xa_air_blk_term(al_vec_ref(blocks, okb));
      const auto ok_ref = al_if(((!al_is_null(okt)) && al_equal(xa_air_opt_licm_opstr(xa_air_term_op(okt)), "jump")), [&]() { return al_head(xa_air_term_args(okt)); }, [&]() { return nullptr; });
      const auto ok_arg = al_if(((!al_is_null(ok_ref)) && (xa_list_len(al_nth(int64_t{2}, ok_ref)) == int64_t{1})), [&]() { return al_head(al_nth(int64_t{2}, ok_ref)); }, [&]() { return nullptr; });
      const auto ok_box = ((!al_is_null(ok_arg)) &&
        al_equal(xa_air_opt_loop_def_op(ok_arg, fx), "l.fix.word") &&
        al_equal(xa_air_opt_loop_def_args(ok_arg, fx), al_list(sh_op)));
      const auto jbid = al_if(al_truthy(ok_box), [&]() { return al_get(blkidx, al_nth(int64_t{1}, ok_ref)); }, [&]() { return nullptr; });
      const auto jblk = al_if(al_is_int(jbid), [&]() { return al_vec_ref(blocks, jbid); }, [&]() { return nullptr; });
      const auto jps = al_if(al_is_null(jblk), [&]() { return nullptr; }, [&]() { return xa_air_blk_params(jblk); });
      const auto jterm = al_if(al_is_null(jblk), [&]() { return nullptr; }, [&]() { return xa_air_blk_term(jblk); });
      const auto jargs = al_if(al_is_null(jterm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(jterm); });
      const auto cbid = [&]() -> AlVal {
        if ((!al_is_null(jblk)) &&
          (xa_list_len(jps) == int64_t{1}) &&
          (!al_is_null(jterm)) &&
          al_equal(xa_air_opt_licm_opstr(xa_air_term_op(jterm)), "br") &&
          al_truthy(xa_air_opt_lv_trap_blk_p(
            al_get(blkidx, al_nth(int64_t{1}, al_nth(int64_t{2}, jargs))),
            blocks
          ))) {
          return al_get(blkidx, al_nth(int64_t{1}, al_nth(int64_t{1}, jargs)));
        } else {
          return nullptr;
        }
      }();
      const auto rvar = [&]() -> AlVal {
        if (al_is_int(cbid) && al_eq((nb == int64_t{6}), (cbid == al_at_c<3>(lp)))) {
          return xa_air_opt_lv_find_val_bits(
            xa_air_blk_insts(jblk),
            int64_t{0},
            al_len(xa_air_blk_insts(jblk)),
            al_nth(int64_t{0}, al_head(jps))
          );
        } else {
          return nullptr;
        }
      }();
      if (al_is_null(rvar) ||
        (!(al_truthy(xa_air_opt_lv_fix_tag_cond_p(al_nth(int64_t{0}, jargs), rvar, fx))))) {
        return nullptr;
      } else {
        const auto b = xa_air_opt_lv_int_mm_br(al_vec_ref(blocks, cbid), lp, iv, fx);
        if (al_is_null(b) ||
          (!(al_truthy(al_nth(int64_t{6}, b)))) ||
          (!(al_equal(al_nth(int64_t{3}, b), al_list(al_sym("var"), al_nth(int64_t{0}, al_head(jps))))))) {
          return nullptr;
        } else {
          const auto a_cmp = [&]() -> AlVal {
            if (al_truthy(xa_air_opt_loop_x_p(al_nth(int64_t{1}, b), al_nth(int64_t{7}, b), true, fx))) {
              return al_nth(int64_t{1}, b);
            } else if (al_truthy(xa_air_opt_loop_x_p(al_nth(int64_t{2}, b), al_nth(int64_t{7}, b), true, fx))) {
              return al_nth(int64_t{2}, b);
            } else {
              return nullptr;
            }
          }();
          const auto dir = [&]() -> AlVal {
            if (al_is_null(a_cmp)) {
              return nullptr;
            } else {
              return xa_air_opt_lv_mm_dir(
                al_nth(int64_t{0}, b),
                al_nth(int64_t{1}, b),
                al_nth(int64_t{2}, b),
                rvar,
                a_cmp,
                al_nth(int64_t{4}, b)
              );
            }
          }();
          if (al_is_null(dir)) {
            return nullptr;
          } else {
            return std::vector<AlVal>{"i64", al_head(dir), src, al_nth(int64_t{5}, b), true, true};
          }
        }
      }
    }
  }
}

/// Emits the 4-wide `v4i32` or 2-wide `v2i64` `min`/`max` reduction loop: returns `(new-fn . vhdr-name)` or nil.
[[nodiscard]] AlVal xa_air_opt_lv_emit_int_mm(auto fn, auto fx, auto lp, auto iv, auto spec) {
  const auto ety = al_at_c<0>(spec);
  const auto vop = al_at_c<1>(spec);
  const auto i32_p = al_equal(ety, "i32");
  const auto lanes = (al_truthy(i32_p) ? int64_t{4} : int64_t{2});
  const auto vty = al_list(al_sym("vec"), ety, lanes);
  const auto chk61 = al_at_c<5>(spec);
  const auto dk = xa_air_opt_loop_disp(lp, fx, AlMap{});
  const auto am = al_at_c<2>(dk);
  const auto pr = xa_air_opt_lv_pre_range(lp, iv, fx, dk, lanes);
  const auto msrc = al_if(al_is_null(pr), [&]() { return nullptr; }, [&]() { return xa_air_opt_loop_mat(al_at_c<2>(spec), lp, fx, am, al_at_c<4>(pr), int64_t{0}); });
  if (al_is_null(msrc)) {
    return nullptr;
  } else {
    const auto cl = xa_air_opt_lv_chk_len(al_head(msrc), int64_t{3}, al_at_c<3>(pr), al_tail(msrc), fx);
    const auto dps = xa_air_opt_loop_param_vars(al_at_c<1>(dk), nullptr);
    const auto va0 = [&]() -> AlVal {
      if (al_truthy(i32_p)) {
        return xa_air_opt_loop_emit(
          al_tail(cl),
          "lv_vi",
          vty,
          "v.broadcast",
          al_list(
            al_list(al_sym("imm-type"), vty),
            al_list(
              al_sym("imm-i"),
              (al_equal(vop, "v.min") ? int64_t{2147483647} : int64_t{-2147483648})
            )
          ),
          fx
        );
      } else {
        const auto a0 = al_nth(al_at_c<3>(spec), dps);
        const auto au = [&]() -> AlVal {
          if (al_truthy(al_at_c<4>(spec))) {
            const auto ab = xa_air_opt_loop_emit(al_tail(cl), "lv_ab", "i64", "l.val.bits", al_list(a0), fx);
            return xa_air_opt_loop_emit(
              al_tail(ab),
              "lv_au",
              "i64",
              "l.sar",
              al_list(al_head(ab), al_list(al_sym("imm-i"), int64_t{3})),
              fx
            );
          } else {
            return al_cons(a0, al_tail(cl));
          }
        }();
        return xa_air_opt_loop_emit(
          al_tail(au),
          "lv_vi",
          vty,
          "v.broadcast",
          al_list(al_list(al_sym("imm-type"), vty), al_head(au)),
          fx
        );
      }
    }();
    const auto vb = [&]() -> AlVal {
      if (al_truthy(chk61)) {
        return xa_air_opt_loop_emit(
          al_tail(va0),
          "lv_vb",
          vty,
          "v.broadcast",
          al_list(
            al_list(al_sym("imm-type"), vty),
            al_list(al_sym("imm-i"), int64_t{1152921504606846976LL})
          ),
          fx
        );
      } else {
        return al_cons(nullptr, al_tail(va0));
      }
    }();
    const auto vz = [&]() -> AlVal {
      if (al_truthy(chk61)) {
        return xa_air_opt_loop_emit(
          al_tail(vb),
          "lv_vz",
          vty,
          "v.broadcast",
          al_list(al_list(al_sym("imm-type"), vty), al_list(al_sym("imm-i"), int64_t{0})),
          fx
        );
      } else {
        return al_cons(nullptr, al_tail(vb));
      }
    }();
    const auto all = xa_air_opt_loop_all(al_cons(al_head(cl), al_at_c<0>(pr)), al_tail(vz), fx);
    const auto tk0 = al_at_c<1>(al_tail(all));
    const auto vb_nm = xa_air_opt_loop_fresh_blk(al_at_c<5>(lp), "_vb", int64_t{0}, al_at_c<1>(fx), tk0);
    const auto ve_nm = xa_air_opt_loop_fresh_blk(
      al_at_c<5>(lp),
      "_ve",
      int64_t{0},
      al_at_c<1>(fx),
      al_put(tk0, vb_nm, true)
    );
    const auto tk1 = al_put(al_put(tk0, vb_nm, true), ve_nm, true);
    const auto va_n = xa_air_opt_licm_fresh("lv_va", "_", int64_t{0}, al_at_c<2>(fx), tk1);
    const auto vo_n = al_if(al_truthy(chk61), [&]() { return xa_air_opt_licm_fresh("lv_vo", "_", int64_t{0}, al_at_c<2>(fx), al_put(tk1, va_n, true)); }, [&]() { return nullptr; });
    const auto eps = al_if(al_truthy(chk61), [&]() { return al_list(al_list(va_n, vty), al_list(vo_n, vty)); }, [&]() { return al_list(al_list(va_n, vty)); });
    const auto tk2 = al_if(al_truthy(chk61), [&]() { return al_put(al_put(tk1, va_n, true), vo_n, true); }, [&]() { return al_put(tk1, va_n, true); });
    const auto vh = xa_air_opt_lv_mk_vhdr(lp, iv, fx, al_at_c<1>(pr), eps, vb_nm, ve_nm, tk2);
    const auto vbody = xa_air_opt_lv_int_mm_body(
      vb_nm,
      al_nth(int64_t{1}, vh),
      al_nth(int64_t{2}, vh),
      al_nth(int64_t{3}, vh),
      al_nth(int64_t{4}, vh),
      al_head(msrc),
      al_head(vb),
      iv,
      spec,
      vty,
      lanes,
      fx,
      al_nth(int64_t{5}, vh)
    );
    const auto vexit = xa_air_opt_lv_int_mm_exit(ve_nm, lp, dps, spec, vty, fx, al_tail(vbody));
    const auto init_e = al_if(al_truthy(chk61), [&]() { return al_list(al_head(va0), al_head(vz)); }, [&]() { return al_list(al_head(va0)); });
    const auto dterm = xa_air_mk_term(
      "br",
      al_list(
        al_head(all),
        al_list(al_sym("blk-ref"), al_nth(int64_t{1}, vh), al_append(dps, init_e)),
        al_list(al_sym("blk-ref"), al_at_c<5>(lp), dps)
      ),
      nullptr,
      nullptr
    );
    const auto dblk = xa_air_opt_loop_disp_blk(dk, al_tail(all), dterm);
    return al_cons(xa_air_opt_loop_assemble(
      fn,
      fx,
      lp,
      AlMap{},
      al_list(dblk, al_nth(int64_t{0}, vh), al_head(vbody), vexit),
      al_at_c<0>(dk)
    ), al_nth(int64_t{1}, vh));
  }
}

/// Builds the `i32`/`i64` `min`/`max` reduction loop body: returns `(blk . taken)`.
[[nodiscard]] AlVal xa_air_opt_lv_int_mm_body(auto vb_nm, auto vh_nm, auto hvars, auto evars, auto xv, auto msrc, auto vbias, auto iv, auto spec, auto vty, int64_t lanes, auto fx, auto taken) {
  const auto sc = ((lanes == int64_t{4}) ? int64_t{4} : int64_t{8});
  const auto ms0 = xa_air_opt_loop_ms(taken);
  const auto off = xa_air_opt_lv_byte_off(xv, iv, sc, int64_t{11}, ms0, fx);
  const auto ld = xa_air_opt_loop_emit(
    al_tail(off),
    "lv_ld",
    vty,
    "v.load",
    al_list(al_list(al_sym("imm-type"), vty), msrc, al_head(off)),
    fx
  );
  const auto va2 = xa_air_opt_loop_emit(
    al_tail(ld),
    "lv_va",
    vty,
    al_at_c<1>(spec),
    al_list(al_nth(int64_t{0}, evars), al_head(ld)),
    fx
  );
  const auto vo2 = [&]() -> AlVal {
    if (al_truthy(al_at_c<5>(spec))) {
      const auto bt = xa_air_opt_loop_emit(
        al_tail(va2),
        "lv_bt",
        vty,
        "v.add",
        al_list(al_head(ld), vbias),
        fx
      );
      return xa_air_opt_loop_emit(
        al_tail(bt),
        "lv_vo",
        vty,
        "v.or",
        al_list(al_nth(int64_t{1}, evars), al_head(bt)),
        fx
      );
    } else {
      return al_cons(nullptr, al_tail(va2));
    }
  }();
  const auto in = xa_air_opt_lv_step_iv(xv, iv, lanes, al_tail(vo2), fx);
  const auto args1 = xa_air_opt_lv_set_nth(hvars, al_at_c<0>(iv), al_head(in), int64_t{0}, nullptr);
  const auto eargs = al_if(al_truthy(al_at_c<5>(spec)), [&]() { return al_list(al_head(va2), al_head(vo2)); }, [&]() { return al_list(al_head(va2)); });
  const auto blk = xa_air_mk_blk(
    int64_t{-1},
    vb_nm,
    nullptr,
    xa_air_list_to_vec(al_reverse(al_at_c<0>(al_tail(in)))),
    xa_air_opt_loop_jump(al_list(al_sym("blk-ref"), vh_nm, al_append(args1, eargs))),
    nullptr
  );
  return al_cons(blk, al_at_c<1>(al_tail(in)));
}

/// Emits scalar `i64` min/max of `a` and `b` via `l.lt`/`l.gt` + `l.select`: returns `(res . state)`.
[[nodiscard]] AlVal xa_air_opt_lv_sc_imm(auto min_p, auto a, auto b, auto ms, auto fx) {
  const auto c = xa_air_opt_loop_emit(
    ms,
    "lv_mc",
    "b1",
    (al_truthy(min_p) ? "l.lt" : "l.gt"),
    al_list(a, b),
    fx
  );
  return xa_air_opt_loop_emit(
    al_tail(c),
    "lv_ms",
    "i64",
    "l.select",
    al_list(al_head(c), a, b),
    fx
  );
}

/// Builds the `i32`/`i64` `min`/`max` horizontal reduction + optional `chk61` exit block.
[[nodiscard]] AlVal xa_air_opt_lv_int_mm_exit(auto ve_nm, auto lp, auto dps, auto spec, auto vty, auto fx, auto taken) {
  const auto i32_p = al_equal(al_at_c<0>(spec), "i32");
  const auto min_p = al_equal(al_at_c<1>(spec), "v.min");
  const auto chk61 = al_at_c<5>(spec);
  const auto hps = xa_air_blk_params(al_vec_ref(al_at_c<0>(fx), al_at_c<0>(lp)));
  const auto r = xa_air_opt_loop_name_vals(hps, fx, AlMap{}, taken);
  const auto eps0 = xa_air_opt_loop_ren_params(hps, al_head(r), nullptr);
  const auto hvs = xa_air_opt_loop_param_vars(eps0, nullptr);
  const auto va_n = xa_air_opt_licm_fresh("lv_ea", "_", int64_t{0}, al_at_c<2>(fx), al_tail(r));
  const auto tk1 = al_put(al_tail(r), va_n, true);
  const auto vo_n = al_if(al_truthy(chk61), [&]() { return xa_air_opt_licm_fresh("lv_eo", "_", int64_t{0}, al_at_c<2>(fx), tk1); }, [&]() { return nullptr; });
  const auto epx = al_if(al_truthy(chk61), [&]() { return al_list(al_list(va_n, vty), al_list(vo_n, vty)); }, [&]() { return al_list(al_list(va_n, vty)); });
  const auto ms0 = xa_air_opt_loop_ms(al_if(al_truthy(chk61), [&]() { return al_put(tk1, vo_n, true); }, [&]() { return tk1; }));
  const auto e0 = [&]() -> AlVal {
    if (al_truthy(i32_p)) {
      return xa_air_opt_lv_ext_i32(al_list(al_sym("var"), va_n), int64_t{0}, ms0, fx);
    } else {
      return xa_air_opt_loop_emit(
        ms0,
        "lv_e0",
        "i64",
        "v.extract",
        al_list(
          al_list(al_sym("imm-type"), "i64"),
          al_list(al_sym("var"), va_n),
          al_list(al_sym("imm-i"), int64_t{0})
        ),
        fx
      );
    }
  }();
  const auto e1 = [&]() -> AlVal {
    if (al_truthy(i32_p)) {
      return xa_air_opt_lv_ext_i32(al_list(al_sym("var"), va_n), int64_t{1}, al_tail(e0), fx);
    } else {
      return xa_air_opt_loop_emit(
        al_tail(e0),
        "lv_e1",
        "i64",
        "v.extract",
        al_list(
          al_list(al_sym("imm-type"), "i64"),
          al_list(al_sym("var"), va_n),
          al_list(al_sym("imm-i"), int64_t{1})
        ),
        fx
      );
    }
  }();
  const auto r01 = xa_air_opt_lv_sc_imm(min_p, al_head(e0), al_head(e1), al_tail(e1), fx);
  const auto rd = [&]() -> AlVal {
    if (al_truthy(i32_p)) {
      const auto e2 = xa_air_opt_lv_ext_i32(al_list(al_sym("var"), va_n), int64_t{2}, al_tail(r01), fx);
      const auto e3 = xa_air_opt_lv_ext_i32(al_list(al_sym("var"), va_n), int64_t{3}, al_tail(e2), fx);
      const auto r23 = xa_air_opt_lv_sc_imm(min_p, al_head(e2), al_head(e3), al_tail(e3), fx);
      return xa_air_opt_lv_sc_imm(min_p, al_head(r01), al_head(r23), al_tail(r23), fx);
    } else {
      return r01;
    }
  }();
  const auto aidx = al_at_c<3>(spec);
  const auto av = al_nth(aidx, hvs);
  const auto comb = [&]() -> AlVal {
    if (al_truthy(al_at_c<4>(spec))) {
      const auto r8 = xa_air_opt_loop_emit(
        al_tail(rd),
        "lv_r8",
        "i64",
        "l.shl",
        al_list(al_head(rd), al_list(al_sym("imm-i"), int64_t{3})),
        fx
      );
      const auto ab = xa_air_opt_loop_emit(al_tail(r8), "lv_ab", "i64", "l.val.bits", al_list(av), fx);
      const auto ac = xa_air_opt_lv_sc_imm(min_p, al_head(r8), al_head(ab), al_tail(ab), fx);
      return xa_air_opt_loop_emit(
        al_tail(ac),
        "lv_af",
        "val",
        "l.fix.word",
        al_list(al_head(ac)),
        fx
      );
    } else {
      return xa_air_opt_lv_sc_imm(min_p, al_head(rd), av, al_tail(rd), fx);
    }
  }();
  const auto rem_args = xa_air_opt_lv_set_nth(hvs, aidx, al_head(comb), int64_t{0}, nullptr);
  if (!al_truthy(chk61)) {
    return xa_air_mk_blk(
      int64_t{-1},
      ve_nm,
      al_append(eps0, epx),
      xa_air_list_to_vec(al_reverse(al_at_c<0>(al_tail(comb)))),
      xa_air_opt_loop_jump(al_list(al_sym("blk-ref"), al_at_c<5>(lp), rem_args)),
      nullptr
    );
  } else {
    const auto o0 = xa_air_opt_loop_emit(
      al_tail(comb),
      "lv_o0",
      "i64",
      "v.extract",
      al_list(
        al_list(al_sym("imm-type"), "i64"),
        al_list(al_sym("var"), vo_n),
        al_list(al_sym("imm-i"), int64_t{0})
      ),
      fx
    );
    const auto o1 = xa_air_opt_loop_emit(
      al_tail(o0),
      "lv_o1",
      "i64",
      "v.extract",
      al_list(
        al_list(al_sym("imm-type"), "i64"),
        al_list(al_sym("var"), vo_n),
        al_list(al_sym("imm-i"), int64_t{1})
      ),
      fx
    );
    const auto oo = xa_air_opt_loop_emit(
      al_tail(o1),
      "lv_oo",
      "i64",
      "l.or",
      al_list(al_head(o0), al_head(o1)),
      fx
    );
    const auto om = xa_air_opt_loop_emit(
      al_tail(oo),
      "lv_om",
      "i64",
      "l.and",
      al_list(al_head(oo), al_list(al_sym("imm-i"), int64_t{-2305843009213693952LL})),
      fx
    );
    const auto ok = xa_air_opt_loop_emit(
      al_tail(om),
      "lv_ok",
      "b1",
      "l.eq",
      al_list(al_head(om), al_list(al_sym("imm-i"), int64_t{0})),
      fx
    );
    return xa_air_mk_blk(
      int64_t{-1},
      ve_nm,
      al_append(eps0, epx),
      xa_air_list_to_vec(al_reverse(al_at_c<0>(al_tail(ok)))),
      xa_air_mk_term(
        "br",
        al_list(
          al_head(ok),
          al_list(al_sym("blk-ref"), al_at_c<5>(lp), rem_args),
          al_list(al_sym("blk-ref"), al_at_c<5>(lp), dps)
        ),
        nullptr,
        nullptr
      ),
      nullptr
    );
  }
}

/// Match one element-first `f64`/`f32` `min`/`max` op on `(var pn)`: `(list vop xop)` for `l.fmin`/`l.fmax` or `l.select`.
// local
[[nodiscard]] AlVal xa_air_opt_lv_fmm2_op(auto la, auto pn, auto fx) {
  const auto op = xa_air_opt_loop_def_op(la, fx);
  const auto args = xa_air_opt_loop_def_args(la, fx);
  const auto av = al_list(al_sym("var"), pn);
  if ((al_equal(op, "l.fmin") || al_equal(op, "l.fmax")) &&
    (xa_list_len(args) == int64_t{2}) &&
    al_equal(al_nth(int64_t{1}, args), av)) {
    return al_list((al_equal(op, "l.fmin") ? "v.min" : "v.max"), al_nth(int64_t{0}, args));
  } else if (al_equal(op, "l.select") &&
    (xa_list_len(args) == int64_t{3}) &&
    al_equal(xa_air_opt_loop_def_op(al_nth(int64_t{0}, args), fx), "l.fcmp")) {
    const auto fa = xa_air_opt_loop_def_args(al_nth(int64_t{0}, args), fx);
    const auto cc = [&]() -> AlVal {
      if ((xa_list_len(fa) == int64_t{3}) &&
        al_is_pair(al_nth(int64_t{0}, fa)) &&
        al_eq(al_head(al_nth(int64_t{0}, fa)), al_sym("imm-sym"))) {
        return al_str(al_nth(int64_t{1}, al_nth(int64_t{0}, fa)));
      } else {
        return nullptr;
      }
    }();
    const auto t_is_a = al_equal(al_nth(int64_t{1}, args), av);
    const auto f_is_a = al_equal(al_nth(int64_t{2}, args), av);
    const auto xop = [&]() -> AlVal {
      if (al_truthy(f_is_a) && (!al_truthy(t_is_a))) {
        return al_nth(int64_t{1}, args);
      } else if (al_truthy(t_is_a) && (!al_truthy(f_is_a))) {
        return al_nth(int64_t{2}, args);
      } else {
        return nullptr;
      }
    }();
    const auto dir = [&]() -> AlVal {
      if ((al_equal(cc, "olt") || al_equal(cc, "ogt")) && (!al_is_null(xop))) {
        return xa_air_opt_lv_mm_dir(
          cc,
          al_nth(int64_t{1}, fa),
          al_nth(int64_t{2}, fa),
          xop,
          av,
          f_is_a
        );
      } else {
        return nullptr;
      }
    }();
    if ((!al_is_null(dir)) && (!al_truthy(al_tail(dir)))) {
      return al_list(al_head(dir), xop);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Match `(l.loadx (type f64) base idx sc 11|19)` at lane `delta` (0 or 1) for unit-stride or 2x-unrolled `min`/`max`.
// local
[[nodiscard]] AlVal xa_air_opt_lv_fmm2_ld(auto xop, int64_t delta, auto lp, auto iv, auto fx) {
  const auto ins = al_if(al_truthy(xa_air_opt_licm_var_p(xop)), [&]() { return xa_air_opt_loop_def(al_nth(int64_t{1}, xop), fx); }, [&]() { return nullptr; });
  const auto as = al_if(((!al_is_null(ins)) && al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.loadx")), [&]() { return xa_air_inst_args(ins); }, [&]() { return nullptr; });
  const auto pval = al_at_c<2>(iv);
  const auto unit = (al_truthy(pval) ? int64_t{8} : int64_t{1});
  const auto sc = al_if((xa_list_len(as) == int64_t{5}), [&]() { return xa_air_opt_loop_imm(al_nth(int64_t{3}, as)); }, [&]() { return nullptr; });
  const auto disp = al_if((xa_list_len(as) == int64_t{5}), [&]() { return xa_air_opt_loop_imm(al_nth(int64_t{4}, as)); }, [&]() { return nullptr; });
  const auto idx = al_if((xa_list_len(as) == int64_t{5}), [&]() { return al_nth(int64_t{2}, as); }, [&]() { return nullptr; });
  const auto idx_ok = [&]() -> AlVal {
    if (delta == int64_t{0}) {
      return al_and(
        al_equal(disp, int64_t{11}),
        [&]() -> AlVal {
          return xa_air_opt_lv_idx_ok_p(idx, sc, int64_t{8}, iv, fx);
        }
      );
    } else if (al_equal(disp, int64_t{19}) &&
      al_truthy(xa_air_opt_lv_idx_ok_p(idx, sc, int64_t{8}, iv, fx))) {
      return true;
    } else if (al_equal(disp, int64_t{11}) &&
      al_equal(sc, (al_truthy(pval) ? int64_t{1} : int64_t{8})) &&
      al_equal(xa_air_opt_loop_def_op(idx, fx), "l.add")) {
      const auto ia = xa_air_opt_loop_def_args(idx, fx);
      return al_and(
        (xa_list_len(ia) == int64_t{2}),
        [&]() -> AlVal {
          return al_or(
            al_and(
              al_equal(xa_air_opt_loop_imm(al_nth(int64_t{1}, ia)), unit),
              [&]() -> AlVal {
                return xa_air_opt_lv_idx_ok_p(al_nth(int64_t{0}, ia), sc, int64_t{8}, iv, fx);
              }
            ),
            [&]() -> AlVal {
              return al_and(
                al_equal(xa_air_opt_loop_imm(al_nth(int64_t{0}, ia)), unit),
                [&]() -> AlVal {
                  return xa_air_opt_lv_idx_ok_p(al_nth(int64_t{1}, ia), sc, int64_t{8}, iv, fx);
                }
              );
            }
          );
        }
      );
    } else {
      return nullptr;
    }
  }();
  if (al_truthy(idx_ok) &&
    al_is_pair(al_nth(int64_t{0}, as)) &&
    al_eq(al_head(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
    al_equal(al_str(al_nth(int64_t{1}, al_nth(int64_t{0}, as))), "f64") &&
    al_truthy(xa_air_opt_licm_var_p(al_nth(int64_t{1}, as))) &&
    al_truthy(xa_air_opt_loop_kind_p(
      xa_air_opt_licm_facts_of(al_nth(int64_t{1}, al_nth(int64_t{1}, as)), al_at_c<2>(fx)),
      "f64-vec"
    )) &&
    al_truthy(xa_air_opt_loop_inv_p(al_nth(int64_t{1}, as), lp, fx))) {
    return al_nth(int64_t{1}, as);
  } else {
    return nullptr;
  }
}

/// Match 2x-unrolled same-acc `min(x[i+1], min(x[i], acc))` (or `max`) returning `(list "f64" vop src)` or nil.
// local
[[nodiscard]] AlVal xa_air_opt_lv_fmm2_s2(auto la, auto pn, auto lp, auto iv, auto fx) {
  const auto op = xa_air_opt_loop_def_op(la, fx);
  const auto args = xa_air_opt_loop_def_args(la, fx);
  const auto vop = [&]() -> AlVal {
    if (al_equal(op, "l.fmin")) {
      return "v.min";
    } else if (al_equal(op, "l.fmax")) {
      return "v.max";
    } else {
      return nullptr;
    }
  }();
  const auto s1 = al_if(((!al_is_null(vop)) && (xa_list_len(args) == int64_t{2})), [&]() { return xa_air_opt_lv_fmm2_ld(al_nth(int64_t{0}, args), int64_t{1}, lp, iv, fx); }, [&]() { return nullptr; });
  const auto m0 = al_if(al_is_null(s1), [&]() { return nullptr; }, [&]() { return xa_air_opt_lv_fmm2_op(al_nth(int64_t{1}, args), pn, fx); });
  const auto s0 = al_if(((!al_is_null(m0)) && al_equal(al_head(m0), vop)), [&]() { return xa_air_opt_lv_fmm2_ld(al_nth(int64_t{1}, m0), int64_t{0}, lp, iv, fx); }, [&]() { return nullptr; });
  if ((!al_is_null(s0)) && al_equal(s0, s1)) {
    return al_list("f64", vop, s0);
  } else {
    return nullptr;
  }
}

/// Scan 2-block header params for 1..4 element-first `f64`/`f32` `min`/`max` accumulators (and proven caches): spec or nil.
// local
[[nodiscard]] AlVal xa_air_opt_lv_find_fmm2_all(auto hps, int64_t k, auto step2_p, auto cmap, auto lp, auto iv, auto fx, auto ety, auto items, auto cidxs) {
  if (al_is_null(hps)) {
    if (al_is_pair(items) &&
      (xa_list_len(items) <= int64_t{4}) &&
      al_truthy(xa_air_opt_lv_fmm_cidxs_ok_p(cidxs, items))) {
      return std::vector<AlVal>{
        ety,
        al_reverse(items),
        al_reverse(cidxs),
        [&]() -> AlVal {
          if (al_truthy(step2_p)) {
            return int64_t{1};
          } else if (al_equal(ety, "f32")) {
            return int64_t{4};
          } else {
            return int64_t{2};
          }
        }(),
      };
    } else {
      return nullptr;
    }
  } else {
    const auto p = al_head(hps);
    const auto pn = al_nth(int64_t{0}, p);
    const auto la = al_nth(k, al_at_c<6>(lp));
    if ((k == al_at_c<0>(iv)) || al_equal(la, al_list(al_sym("var"), pn))) {
      return xa_air_opt_lv_find_fmm2_all(
        al_tail(hps),
        al_fx_add(k, int64_t{1}),
        step2_p,
        cmap,
        lp,
        iv,
        fx,
        ety,
        items,
        cidxs
      );
    } else if (al_has(cmap, k) &&
      al_truthy(xa_air_opt_lv_fmm_cache_la_ok_p(la, pn, al_get(cmap, k), lp, fx))) {
      return xa_air_opt_lv_find_fmm2_all(
        al_tail(hps),
        al_fx_add(k, int64_t{1}),
        step2_p,
        cmap,
        lp,
        iv,
        fx,
        ety,
        items,
        al_cons(al_cons(k, al_get(cmap, k)), cidxs)
      );
    } else if (!(al_equal(al_nth(int64_t{1}, p), "f64"))) {
      return nullptr;
    } else if (al_truthy(step2_p)) {
      const auto m2 = xa_air_opt_lv_fmm2_s2(la, pn, lp, iv, fx);
      if (al_is_null(m2) || ((!al_is_null(ety)) && (!(al_equal(ety, "f64"))))) {
        return nullptr;
      } else {
        return xa_air_opt_lv_find_fmm2_all(
          al_tail(hps),
          al_fx_add(k, int64_t{1}),
          step2_p,
          cmap,
          lp,
          iv,
          fx,
          "f64",
          al_cons(al_list(al_nth(int64_t{1}, m2), al_nth(int64_t{2}, m2), k), items),
          cidxs
        );
      }
    } else {
      const auto m1 = xa_air_opt_lv_fmm2_op(la, pn, fx);
      const auto s64 = [&]() -> AlVal {
        if (al_is_null(m1)) {
          return nullptr;
        } else {
          return xa_air_opt_lv_loadx_op(
            al_nth(int64_t{1}, m1),
            "f64",
            int64_t{8},
            int64_t{11},
            "f64-vec",
            lp,
            iv,
            fx
          );
        }
      }();
      const auto s32 = al_if((al_is_null(m1) || (!al_is_null(s64))), [&]() { return nullptr; }, [&]() { return xa_air_opt_lv_f32_load(al_nth(int64_t{1}, m1), lp, iv, fx); });
      const auto nt = [&]() -> AlVal {
        if (!al_is_null(s64)) {
          return "f64";
        } else if (!al_is_null(s32)) {
          return "f32";
        } else {
          return nullptr;
        }
      }();
      const auto src = al_if((!al_is_null(s64)), [&]() { return s64; }, [&]() { return s32; });
      if (al_is_null(nt) || ((!al_is_null(ety)) && (!(al_equal(ety, nt))))) {
        return nullptr;
      } else {
        return xa_air_opt_lv_find_fmm2_all(
          al_tail(hps),
          al_fx_add(k, int64_t{1}),
          step2_p,
          cmap,
          lp,
          iv,
          fx,
          nt,
          al_cons(al_list(al_head(m1), src, k), items),
          cidxs
        );
      }
    }
  }
}

/// Recognizes 1..4 element-first `f64-vec`/`f32-vec` `min`/`max` reductions (2-block `l.fmin`/`l.fmax`/`l.select`,
/// including 2x-unrolled `step=2` and multi-value `(values lo hi ...)`, or 3-block `br l.fcmp`): `#(ety items cidxs step-k)`.
[[nodiscard]] AlVal xa_air_opt_lv_match_flt_mm(auto lp, auto iv, auto fx) {
  const auto blocks = al_at_c<0>(fx);
  const auto blkidx = al_at_c<1>(fx);
  const auto bids = al_at_c<2>(lp);
  const auto nb = xa_list_len(bids);
  const auto unit = (al_truthy(al_at_c<2>(iv)) ? int64_t{8} : int64_t{1});
  const auto step2_p = (al_at_c<5>(iv) == al_fx_mul(int64_t{2}, unit));
  const auto tbid = al_get(blkidx, al_nth(int64_t{1}, al_at_c<6>(iv)));
  const auto tblk = al_if(al_is_int(tbid), [&]() { return al_vec_ref(blocks, tbid); }, [&]() { return nullptr; });
  const auto mc = [&]() -> AlVal {
    if ((!al_is_null(tblk)) && al_truthy(xa_air_opt_lv_pure_blk_p(tblk))) {
      return xa_air_opt_lv_mem_counts(
        xa_air_blk_insts(tblk),
        int64_t{0},
        al_len(xa_air_blk_insts(tblk)),
        int64_t{0},
        int64_t{0}
      );
    } else {
      return nullptr;
    }
  }();
  if (!(((nb == int64_t{2}) || ((nb == int64_t{3}) && (!al_truthy(step2_p)))) &&
    al_is_pair(mc) &&
    (al_head(mc) >= int64_t{1}) &&
    (al_tail(mc) == int64_t{0}))) {
    return nullptr;
  } else if (nb == int64_t{2}) {
    if (al_head(mc) > int64_t{4}) {
      return nullptr;
    } else {
      const auto hps = xa_air_blk_params(al_vec_ref(blocks, al_at_c<0>(lp)));
      const auto cmap = xa_air_opt_lv_mv_cache_map(lp, iv, fx);
      return xa_air_opt_lv_find_fmm2_all(
        hps,
        int64_t{0},
        step2_p,
        cmap,
        lp,
        iv,
        fx,
        nullptr,
        nullptr,
        nullptr
      );
    }
  } else if (al_head(mc) == int64_t{1}) {
    return xa_air_opt_lv_match_flt_mm_3b(tblk, lp, iv, fx);
  } else {
    return nullptr;
  }
}

/// Matches a 3-block element-first `br (l.fcmp olt/ogt ...)` float reduction loop; a second latch value `cidx` is
/// accepted only as the proven boxed-`f64` cache of the accumulator (xa-air-opt-lv-fmm-cache-p), never as an argmin
/// index, flag or other loop-carried value the vector exit would clobber.
[[nodiscard]] AlVal xa_air_opt_lv_match_flt_mm_3b(auto tblk, auto lp, auto iv, auto fx) {
  const auto blocks = al_at_c<0>(fx);
  const auto lbid = al_at_c<3>(lp);
  const auto lblk = al_vec_ref(blocks, lbid);
  const auto lps = xa_air_blk_params(lblk);
  const auto nlps = xa_list_len(lps);
  const auto tterm = xa_air_blk_term(tblk);
  const auto targs = al_if(al_is_null(tterm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tterm); });
  if (!((!al_is_null(tterm)) &&
    al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tterm)), "br") &&
    (xa_list_len(targs) == int64_t{3}) &&
    (al_len(xa_air_blk_insts(lblk)) == int64_t{0}) &&
    ((nlps == int64_t{1}) || (nlps == int64_t{2})) &&
    al_equal(al_nth(int64_t{1}, al_nth(int64_t{1}, targs)), xa_air_blk_name(lblk)) &&
    al_equal(al_nth(int64_t{1}, al_nth(int64_t{2}, targs)), xa_air_blk_name(lblk)) &&
    al_equal(xa_air_opt_loop_def_op(al_nth(int64_t{0}, targs), fx), "l.fcmp"))) {
    return nullptr;
  } else {
    const auto fa = xa_air_opt_loop_def_args(al_nth(int64_t{0}, targs), fx);
    const auto cc = [&]() -> AlVal {
      if ((xa_list_len(fa) == int64_t{3}) &&
        al_is_pair(al_nth(int64_t{0}, fa)) &&
        al_eq(al_head(al_nth(int64_t{0}, fa)), al_sym("imm-sym"))) {
        return al_str(al_nth(int64_t{1}, al_nth(int64_t{0}, fa)));
      } else {
        return nullptr;
      }
    }();
    const auto t_as = al_nth(int64_t{2}, al_nth(int64_t{1}, targs));
    const auto f_as = al_nth(int64_t{2}, al_nth(int64_t{2}, targs));
    const auto hps = xa_air_blk_params(al_vec_ref(blocks, al_at_c<0>(lp)));
    const auto aidx = xa_air_opt_lv_find_latch_param(
      hps,
      int64_t{0},
      al_nth(int64_t{0}, al_nth(int64_t{0}, lps)),
      lp
    );
    const auto cidx = [&]() -> AlVal {
      if (nlps == int64_t{2}) {
        return xa_air_opt_lv_find_latch_param(
          hps,
          int64_t{0},
          al_nth(int64_t{0}, al_nth(int64_t{1}, lps)),
          lp
        );
      } else {
        return int64_t{-1};
      }
    }();
    const auto ok_is = al_if((cidx >= int64_t{0}), [&]() { return al_list(aidx, cidx); }, [&]() { return al_list(aidx); });
    if (!((al_equal(cc, "olt") || al_equal(cc, "ogt")) &&
      (aidx >= int64_t{0}) &&
      (!(aidx == al_at_c<0>(iv))) &&
      al_equal(al_nth(int64_t{1}, al_nth(aidx, hps)), "f64") &&
      ((cidx < int64_t{0}) || al_equal(al_nth(int64_t{1}, al_nth(cidx, hps)), "val")) &&
      al_truthy(xa_air_opt_lv_other_inv_p(hps, int64_t{0}, al_at_c<0>(iv), ok_is, lp, fx)))) {
      return nullptr;
    } else {
      const auto anm = al_nth(int64_t{0}, al_nth(aidx, hps));
      const auto t_is_a = al_equal(al_nth(int64_t{0}, t_as), al_list(al_sym("var"), anm));
      const auto f_is_a = al_equal(al_nth(int64_t{0}, f_as), al_list(al_sym("var"), anm));
      const auto xop = [&]() -> AlVal {
        if (al_truthy(f_is_a) && (!al_truthy(t_is_a))) {
          return al_nth(int64_t{0}, t_as);
        } else if (al_truthy(t_is_a) && (!al_truthy(f_is_a))) {
          return al_nth(int64_t{0}, f_as);
        } else {
          return nullptr;
        }
      }();
      const auto dir = [&]() -> AlVal {
        if (al_is_null(xop)) {
          return nullptr;
        } else {
          return xa_air_opt_lv_mm_dir(
            cc,
            al_nth(int64_t{1}, fa),
            al_nth(int64_t{2}, fa),
            xop,
            al_list(al_sym("var"), anm),
            f_is_a
          );
        }
      }();
      const auto s64 = al_if((al_is_null(dir) || al_truthy(al_tail(dir))), [&]() { return nullptr; }, [&]() { return xa_air_opt_lv_loadx_op(xop, "f64", int64_t{8}, int64_t{11}, "f64-vec", lp, iv, fx); });
      const auto s32 = al_if((al_is_null(dir) || al_truthy(al_tail(dir)) || (!al_is_null(s64))), [&]() { return nullptr; }, [&]() { return xa_air_opt_lv_f32_load(xop, lp, iv, fx); });
      if (al_is_null(s64) && al_is_null(s32)) {
        return nullptr;
      } else if ((cidx >= int64_t{0}) &&
        (!(al_truthy(xa_air_opt_lv_fmm_cache_p(cidx, aidx, f_is_a, t_as, f_as, lp, iv, fx))))) {
        return nullptr;
      } else if (!al_is_null(s64)) {
        return std::vector<AlVal>{
          "f64",
          al_list(al_list(al_head(dir), s64, aidx)),
          al_if((cidx >= int64_t{0}), [&]() { return al_list(al_cons(cidx, aidx)); }, [&]() { return nullptr; }),
          int64_t{2},
        };
      } else {
        return std::vector<AlVal>{
          "f32",
          al_list(al_list(al_head(dir), s32, aidx)),
          al_if((cidx >= int64_t{0}), [&]() { return al_list(al_cons(cidx, aidx)); }, [&]() { return nullptr; }),
          int64_t{4},
        };
      }
    }
  }
}

/// True when the second latch value (header parameter `cidx`) is the boxed-`f64` cache h2l keeps beside the unboxed
/// accumulator `aidx`, the only value the vector exit may reset to nil: the loop enters with a box whose payload the
/// accumulator loads, the winning edge passes nil and the other edge the cache unchanged (so the cache is nil or a box
/// of the accumulator's bits), and the exit only re-boxes the accumulator when it is nil (xa-air-opt-lv-fmm-rebox-p).
[[nodiscard]] AlVal xa_air_opt_lv_fmm_cache_p(int64_t cidx, int64_t aidx, auto f_is_a, auto t_as, auto f_as, auto lp, auto iv, auto fx) {
  const auto hps = xa_air_blk_params(al_vec_ref(al_at_c<0>(fx), al_at_c<0>(lp)));
  const auto cnm = al_nth(int64_t{0}, al_nth(cidx, hps));
  const auto win = al_if(al_truthy(f_is_a), [&]() { return t_as; }, [&]() { return f_as; });
  const auto keep = al_if(al_truthy(f_is_a), [&]() { return f_as; }, [&]() { return t_as; });
  const auto pc = al_nth(cidx, al_at_c<7>(lp));
  const auto pacc = al_nth(aidx, al_at_c<7>(lp));
  const auto la = xa_air_opt_loop_def_args(pacc, fx);
  return al_and(
    (xa_list_len(win) == int64_t{2}),
    [&]() -> AlVal {
      return al_and(
        (xa_list_len(keep) == int64_t{2}),
        [&]() -> AlVal {
          return al_and(
            al_equal(al_nth(int64_t{1}, keep), al_list(al_sym("var"), cnm)),
            [&]() -> AlVal {
              return al_and(
                al_equal(xa_air_opt_loop_def_op(al_nth(int64_t{1}, win), fx), "h.const"),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(xa_air_opt_loop_def_args(al_nth(int64_t{1}, win), fx), al_list(al_list(al_sym("imm-nil")))),
                    [&]() -> AlVal {
                      return al_and(
                        xa_air_opt_licm_var_p(pc),
                        [&]() -> AlVal {
                          return al_and(
                            al_equal(xa_air_opt_loop_def_op(pacc, fx), "l.load"),
                            [&]() -> AlVal {
                              return al_and(
                                (xa_list_len(la) == int64_t{3}),
                                [&]() -> AlVal {
                                  return al_and(
                                    al_is_pair(al_nth(int64_t{0}, la)),
                                    [&]() -> AlVal {
                                      return al_and(
                                        al_eq(al_head(al_nth(int64_t{0}, la)), al_sym("imm-type")),
                                        [&]() -> AlVal {
                                          return al_and(
                                            al_equal(al_str(al_nth(int64_t{1}, al_nth(int64_t{0}, la))), "f64"),
                                            [&]() -> AlVal {
                                              return al_and(
                                                al_equal(al_nth(int64_t{1}, la), pc),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    al_equal(xa_air_opt_loop_imm(al_nth(int64_t{2}, la)), int64_t{3}),
                                                    [&]() -> AlVal {
                                                      return xa_air_opt_lv_fmm_rebox_p(cnm, al_nth(int64_t{0}, al_nth(aidx, hps)), iv, fx);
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

/// True when the loop exit E (the guard's exit edge, passing no values) is `(br (l.eq (l.val.bits C) 7) N R)` with R
/// `(ret C)` and N returning a fresh box of accumulator `anm`, and the cache C (header parameter `cnm`) has no use in
/// the function besides E, R and the keeping latch edge, so the result is the same `f64` whether C is nil or the box.
[[nodiscard]] AlVal xa_air_opt_lv_fmm_rebox_p(auto cnm, auto anm, auto iv, auto fx) {
  const auto blocks = al_at_c<0>(fx);
  const auto blkidx = al_at_c<1>(fx);
  const auto eref = al_at_c<7>(iv);
  const auto eb = al_get(blkidx, al_nth(int64_t{1}, eref));
  const auto eblk = al_if(al_is_int(eb), [&]() { return al_vec_ref(blocks, eb); }, [&]() { return nullptr; });
  const auto ins = al_if(al_is_null(eblk), [&]() { return nullptr; }, [&]() { return xa_air_blk_insts(eblk); });
  const auto eterm = al_if(al_is_null(eblk), [&]() { return nullptr; }, [&]() { return xa_air_blk_term(eblk); });
  const auto ta = al_if(al_is_null(eterm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(eterm); });
  const auto cv = al_list(al_sym("var"), cnm);
  return al_and(
    (!al_is_null(eblk)),
    [&]() -> AlVal {
      return al_and(
        al_is_null(al_nth(int64_t{2}, eref)),
        [&]() -> AlVal {
          return al_and(
            al_is_null(xa_air_blk_params(eblk)),
            [&]() -> AlVal {
              return al_and(
                (al_len(ins) == int64_t{2}),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(al_at_c<0>(ins))), "l.val.bits"),
                    [&]() -> AlVal {
                      return al_and(
                        al_equal(xa_air_inst_args(al_at_c<0>(ins)), al_list(cv)),
                        [&]() -> AlVal {
                          return al_and(
                            al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(al_at_c<1>(ins))), "l.eq"),
                            [&]() -> AlVal {
                              return al_and(
                                al_equal(xa_air_inst_args(al_at_c<1>(ins)), al_list(
                                  al_list(al_sym("var"), al_nth(int64_t{0}, al_head(xa_air_inst_dsts(al_at_c<0>(ins))))),
                                  al_list(al_sym("imm-i"), int64_t{7})
                                )),
                                [&]() -> AlVal {
                                  return al_and(
                                    al_equal(xa_air_opt_licm_opstr(xa_air_term_op(eterm)), "br"),
                                    [&]() -> AlVal {
                                      return al_and(
                                        (xa_list_len(ta) == int64_t{3}),
                                        [&]() -> AlVal {
                                          return al_and(
                                            al_equal(al_nth(int64_t{0}, ta), al_list(al_sym("var"), al_nth(int64_t{0}, al_head(xa_air_inst_dsts(al_at_c<1>(ins)))))),
                                            [&]() -> AlVal {
                                              return al_and(
                                                xa_air_opt_loop_ref_p(al_nth(int64_t{1}, ta)),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    xa_air_opt_loop_ref_p(al_nth(int64_t{2}, ta)),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, ta))),
                                                        [&]() -> AlVal {
                                                          return al_and(
                                                            al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, ta))),
                                                            [&]() -> AlVal {
                                                              return al_and(
                                                                xa_air_opt_lv_ret_blk_p(
                                                                  al_get(blkidx, al_nth(int64_t{1}, al_nth(int64_t{2}, ta))),
                                                                  cv,
                                                                  blocks
                                                                ),
                                                                [&]() -> AlVal {
                                                                  return al_and(
                                                                    xa_air_opt_lv_box_blk_p(
                                                                      al_get(blkidx, al_nth(int64_t{1}, al_nth(int64_t{1}, ta))),
                                                                      anm,
                                                                      blocks
                                                                    ),
                                                                    [&]() -> AlVal {
                                                                      return (xa_air_opt_lv_var_uses(blocks, int64_t{0}, al_len(blocks), cv, int64_t{0}) == int64_t{3});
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

/// True when block id `bid` has no parameters or instructions and ends in `(ret v)` with `v` the operand `cv`.
[[nodiscard]] AlVal xa_air_opt_lv_ret_blk_p(auto bid, auto cv, auto blocks) {
  const auto blk = al_if(al_is_int(bid), [&]() { return al_vec_ref(blocks, bid); }, [&]() { return nullptr; });
  const auto term = al_if(al_is_null(blk), [&]() { return nullptr; }, [&]() { return xa_air_blk_term(blk); });
  return ((!al_is_null(term)) &&
    al_is_null(xa_air_blk_params(blk)) &&
    (al_len(xa_air_blk_insts(blk)) == int64_t{0}) &&
    al_equal(xa_air_opt_licm_opstr(xa_air_term_op(term)), "ret") &&
    al_equal(xa_air_term_args(term), al_list(cv)));
}

/// True when block id `bid` has no parameters and is exactly `p = alloc; store f64 p+8 <- anm; b = tag p 5; ret b`,
/// the re-boxing of accumulator `anm`.
[[nodiscard]] AlVal xa_air_opt_lv_box_blk_p(auto bid, auto anm, auto blocks) {
  const auto blk = al_if(al_is_int(bid), [&]() { return al_vec_ref(blocks, bid); }, [&]() { return nullptr; });
  const auto ins = al_if(al_is_null(blk), [&]() { return nullptr; }, [&]() { return xa_air_blk_insts(blk); });
  const auto term = al_if(al_is_null(blk), [&]() { return nullptr; }, [&]() { return xa_air_blk_term(blk); });
  const auto p = al_if(((!al_is_null(ins)) && (al_len(ins) == int64_t{3})), [&]() { return al_list(al_sym("var"), al_nth(int64_t{0}, al_head(xa_air_inst_dsts(al_at_c<0>(ins))))); }, [&]() { return nullptr; });
  const auto sa = al_if(al_list_empty(p), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(al_at_c<1>(ins)); });
  return ((!al_list_empty(p)) &&
    (!al_is_null(term)) &&
    al_is_null(xa_air_blk_params(blk)) &&
    al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(al_at_c<0>(ins))), "l.alloc") &&
    al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(al_at_c<1>(ins))), "l.store") &&
    (xa_list_len(sa) == int64_t{4}) &&
    al_is_pair(al_nth(int64_t{0}, sa)) &&
    al_equal(al_str(al_nth(int64_t{1}, al_nth(int64_t{0}, sa))), "f64") &&
    al_equal(al_nth(int64_t{1}, sa), p) &&
    al_equal(xa_air_opt_loop_imm(al_nth(int64_t{2}, sa)), int64_t{8}) &&
    al_equal(al_nth(int64_t{3}, sa), al_list(al_sym("var"), anm)) &&
    al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(al_at_c<2>(ins))), "l.tag") &&
    al_equal(xa_air_inst_args(al_at_c<2>(ins)), al_list(p, al_list(al_sym("imm-i"), int64_t{5}))) &&
    al_equal(xa_air_opt_licm_opstr(xa_air_term_op(term)), "ret") &&
    al_equal(xa_air_term_args(term), al_list(al_list(al_sym("var"), al_nth(int64_t{0}, al_head(xa_air_inst_dsts(al_at_c<2>(ins))))))));
}

/// Number of operands equal to `cv` in the instructions and terminators (edge arguments included) of blocks b..nb-1.
[[nodiscard]] AlVal xa_air_opt_lv_var_uses(auto blocks, int64_t b, int64_t nb, auto cv, int64_t acc) {
  if (b >= nb) {
    return acc;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto term = xa_air_blk_term(blk);
    return xa_air_opt_lv_var_uses(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      cv,
      xa_air_opt_lv_term_uses(
        al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); }),
        cv,
        xa_air_opt_lv_inst_uses(insts, int64_t{0}, al_len(insts), cv, acc)
      )
    );
  }
}

/// Adds the operands equal to `cv` in the arguments.
[[nodiscard]] AlVal xa_air_opt_lv_inst_uses(auto insts, int64_t i, int64_t n, auto cv, int64_t acc) {
  if (i >= n) {
    return acc;
  } else {
    return xa_air_opt_lv_inst_uses(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      cv,
      xa_air_opt_lv_flat_uses(xa_air_inst_args(al_vec_ref(insts, i)), cv, acc)
    );
  }
}

/// Adds the terminator operands equal to `cv` to a count, edge arguments of block references and switch arms included.
[[nodiscard]] AlVal xa_air_opt_lv_term_uses(auto as, auto cv, int64_t acc) {
  if (al_is_null(as)) {
    return acc;
  } else if (al_truthy(xa_air_opt_loop_ref_p(al_head(as)))) {
    return xa_air_opt_lv_term_uses(
      al_tail(as),
      cv,
      xa_air_opt_lv_flat_uses(al_nth(int64_t{2}, al_head(as)), cv, acc)
    );
  } else if (al_is_pair(al_head(as)) &&
    al_eq(al_head(al_head(as)), al_sym("sw-arm")) &&
    al_truthy(xa_air_opt_loop_ref_p(al_nth(int64_t{2}, al_head(as))))) {
    return xa_air_opt_lv_term_uses(
      al_tail(as),
      cv,
      xa_air_opt_lv_flat_uses(al_nth(int64_t{2}, al_nth(int64_t{2}, al_head(as))), cv, acc)
    );
  } else {
    return xa_air_opt_lv_term_uses(
      al_tail(as),
      cv,
      al_if(al_equal(al_head(as), cv), [&]() { return al_fx_add(acc, int64_t{1}); }, [&]() { return acc; })
    );
  }
}

/// Adds the elements of the flat operand list `as` equal to `cv` to a count.
[[nodiscard]] AlVal xa_air_opt_lv_flat_uses(auto as, auto cv, int64_t acc) {
  if (al_is_null(as)) {
    return acc;
  } else if (al_equal(al_head(as), cv)) {
    return xa_air_opt_lv_flat_uses(al_tail(as), cv, al_fx_add(acc, int64_t{1}));
  } else {
    return xa_air_opt_lv_flat_uses(al_tail(as), cv, acc);
  }
}

/// Materialize & length-check each unique source vector of `items` into `smap` (`(str src) -> msrc`): `(list smap conds ms)` or nil.
// local
[[nodiscard]] AlVal xa_air_opt_lv_fmm_srcs(auto items, auto hi, auto lp, auto fx, auto am, auto smap, auto conds, auto ms) {
  if (al_is_null(items)) {
    return al_list(smap, conds, ms);
  } else {
    const auto src = al_nth(int64_t{1}, al_head(items));
    const auto k = al_str(src);
    if (al_has(smap, k)) {
      return xa_air_opt_lv_fmm_srcs(al_tail(items), hi, lp, fx, am, smap, conds, ms);
    } else {
      const auto msrc = xa_air_opt_loop_mat(src, lp, fx, am, ms, int64_t{0});
      if (al_is_null(msrc)) {
        return nullptr;
      } else {
        const auto cl = xa_air_opt_lv_chk_len(al_head(msrc), int64_t{3}, hi, al_tail(msrc), fx);
        return xa_air_opt_lv_fmm_srcs(
          al_tail(items),
          hi,
          lp,
          fx,
          am,
          al_put(smap, k, al_head(msrc)),
          al_cons(al_head(cl), conds),
          al_tail(cl)
        );
      }
    }
  }
}

/// Broadcast initial accumulators for `items` (with exact-`f32` guard when `f32-p`): `(list vinits conds ms)`.
// local
[[nodiscard]] AlVal xa_air_opt_lv_fmm_inits(auto items, auto dps, auto f32_p, auto vty, auto fx, auto vinits, auto conds, auto ms) {
  if (al_is_null(items)) {
    return al_list(al_reverse(vinits), conds, ms);
  } else {
    const auto a0 = al_nth(al_nth(int64_t{2}, al_head(items)), dps);
    if (al_truthy(f32_p)) {
      const auto sf = xa_air_opt_loop_emit(ms, "lv_sf", "f32", "l.cvt.f32.f64", al_list(a0), fx);
      const auto sb = xa_air_opt_loop_emit(
        al_tail(sf),
        "lv_sb",
        "f64",
        "l.cvt.f64.f32",
        al_list(al_head(sf)),
        fx
      );
      const auto ce = xa_air_opt_loop_emit(
        al_tail(sb),
        "lv_se",
        "b1",
        "l.fcmp",
        al_list(al_list(al_sym("imm-sym"), "oeq"), al_head(sb), a0),
        fx
      );
      const auto va = xa_air_opt_loop_emit(
        al_tail(ce),
        "lv_vi",
        vty,
        "v.broadcast",
        al_list(al_list(al_sym("imm-type"), vty), al_head(sf)),
        fx
      );
      return xa_air_opt_lv_fmm_inits(
        al_tail(items),
        dps,
        f32_p,
        vty,
        fx,
        al_cons(al_head(va), vinits),
        al_cons(al_head(ce), conds),
        al_tail(va)
      );
    } else {
      const auto va = xa_air_opt_loop_emit(
        ms,
        "lv_vi",
        vty,
        "v.broadcast",
        al_list(al_list(al_sym("imm-type"), vty), a0),
        fx
      );
      return xa_air_opt_lv_fmm_inits(
        al_tail(items),
        dps,
        f32_p,
        vty,
        fx,
        al_cons(al_head(va), vinits),
        conds,
        al_tail(va)
      );
    }
  }
}

/// Allocate fresh `(name vty)` params for `items`: `(eps . taken)`.
// local
[[nodiscard]] AlVal xa_air_opt_lv_fmm_eps(auto items, auto vty, auto fx, auto taken, auto acc) {
  if (al_is_null(items)) {
    return al_cons(al_reverse(acc), taken);
  } else {
    const auto nm = xa_air_opt_licm_fresh("lv_va", "_", int64_t{0}, al_at_c<2>(fx), taken);
    return xa_air_opt_lv_fmm_eps(
      al_tail(items),
      vty,
      fx,
      al_put(taken, nm, true),
      al_cons(al_list(nm, vty), acc)
    );
  }
}

/// Emits the 2-wide `v2f64` or 4-wide `v4f32` `min`/`max` reduction loop for 1..4 accumulators with D1 trip filter and exact exit guard.
[[nodiscard]] AlVal xa_air_opt_lv_emit_flt_mm(auto fn, auto fx, auto lp, auto iv, auto spec) {
  const auto ety = al_at_c<0>(spec);
  const auto items = al_at_c<1>(spec);
  const auto step_k = al_at_c<3>(spec);
  const auto f32_p = al_equal(ety, "f32");
  const auto lanes = (al_truthy(f32_p) ? int64_t{4} : int64_t{2});
  const auto vty = al_list(al_sym("vec"), ety, lanes);
  const auto dk = xa_air_opt_loop_disp(lp, fx, AlMap{});
  const auto am = al_at_c<2>(dk);
  const auto pr = xa_air_opt_lv_pre_range(lp, iv, fx, dk, step_k);
  const auto unit = (al_truthy(al_at_c<2>(iv)) ? int64_t{8} : int64_t{1});
  const auto min_d = al_fx_mul(int64_t{8}, unit);
  const auto b0 = al_if(al_is_null(pr), [&]() { return nullptr; }, [&]() { return xa_air_opt_loop_b0(iv, dk, al_at_c<4>(pr), fx); });
  const auto mt = [&]() -> AlVal {
    if (al_is_null(b0)) {
      return nullptr;
    } else {
      return xa_air_opt_loop_emit2(
        al_tail(b0),
        "lv_mt",
        "i64",
        "lv_mo",
        "b1",
        "l.sub.ovf",
        al_list(al_at_c<2>(pr), al_list(al_sym("imm-i"), min_d)),
        fx
      );
    }
  }();
  const auto mc = [&]() -> AlVal {
    if (al_is_null(mt)) {
      return nullptr;
    } else {
      return xa_air_opt_loop_emit(
        al_nth(int64_t{2}, mt),
        "lv_mc",
        "b1",
        "l.le",
        al_list(al_head(b0), al_nth(int64_t{0}, mt)),
        fx
      );
    }
  }();
  const auto nf = [&]() -> AlVal {
    if (al_is_null(mc)) {
      return nullptr;
    } else {
      return xa_air_opt_lv_u_noflags(
        al_list(al_nth(int64_t{1}, mt)),
        al_tail(mc),
        fx,
        al_cons(al_head(mc), al_at_c<0>(pr))
      );
    }
  }();
  const auto sr = [&]() -> AlVal {
    if (al_is_null(nf)) {
      return nullptr;
    } else {
      return xa_air_opt_lv_fmm_srcs(
        items,
        al_at_c<3>(pr),
        lp,
        fx,
        am,
        AlMap{},
        al_head(nf),
        al_tail(nf)
      );
    }
  }();
  if (al_is_null(sr)) {
    return nullptr;
  } else {
    const auto dps = xa_air_opt_loop_param_vars(al_at_c<1>(dk), nullptr);
    const auto prep = xa_air_opt_lv_fmm_inits(
      items,
      dps,
      f32_p,
      vty,
      fx,
      nullptr,
      al_nth(int64_t{1}, sr),
      al_nth(int64_t{2}, sr)
    );
    const auto all = xa_air_opt_loop_all(al_nth(int64_t{1}, prep), al_nth(int64_t{2}, prep), fx);
    const auto tk0 = al_at_c<1>(al_tail(all));
    const auto vb_nm = xa_air_opt_loop_fresh_blk(al_at_c<5>(lp), "_vb", int64_t{0}, al_at_c<1>(fx), tk0);
    const auto ve_nm = xa_air_opt_loop_fresh_blk(
      al_at_c<5>(lp),
      "_ve",
      int64_t{0},
      al_at_c<1>(fx),
      al_put(tk0, vb_nm, true)
    );
    const auto epr = xa_air_opt_lv_fmm_eps(
      items,
      vty,
      fx,
      al_put(al_put(tk0, vb_nm, true), ve_nm, true),
      nullptr
    );
    const auto vh = xa_air_opt_lv_mk_vhdr(
      lp,
      iv,
      fx,
      al_at_c<1>(pr),
      al_head(epr),
      vb_nm,
      ve_nm,
      al_tail(epr)
    );
    const auto vbody = xa_air_opt_lv_flt_mm_body(
      vb_nm,
      al_nth(int64_t{1}, vh),
      al_nth(int64_t{2}, vh),
      al_nth(int64_t{3}, vh),
      al_nth(int64_t{4}, vh),
      al_nth(int64_t{0}, sr),
      iv,
      spec,
      vty,
      lanes,
      fx,
      al_nth(int64_t{5}, vh)
    );
    const auto vexit = xa_air_opt_lv_flt_mm_exit(ve_nm, lp, dps, spec, vty, fx, al_tail(vbody));
    const auto dterm = xa_air_mk_term(
      "br",
      al_list(
        al_head(all),
        al_list(
          al_sym("blk-ref"),
          al_nth(int64_t{1}, vh),
          al_append(dps, al_nth(int64_t{0}, prep))
        ),
        al_list(al_sym("blk-ref"), al_at_c<5>(lp), dps)
      ),
      nullptr,
      nullptr
    );
    const auto dblk = xa_air_opt_loop_disp_blk(dk, al_tail(all), dterm);
    return al_cons(xa_air_opt_loop_assemble(
      fn,
      fx,
      lp,
      AlMap{},
      al_list(dblk, al_nth(int64_t{0}, vh), al_head(vbody), vexit),
      al_at_c<0>(dk)
    ), al_nth(int64_t{1}, vh));
  }
}

/// Emit shared `v.load`s and element-first `v.min`/`v.max` updates for `items`: `(new-vas . ms)`.
// local
[[nodiscard]] AlVal xa_air_opt_lv_fmm_steps(auto items, auto evars, auto smap, auto off, auto vty, auto ms, auto fx, auto acc) {
  if (al_is_null(items)) {
    return al_cons(al_reverse(acc), ms);
  } else {
    const auto it = al_head(items);
    const auto k = al_str(al_nth(int64_t{1}, it));
    const auto ld = [&]() -> AlVal {
      if (al_has(al_at_c<2>(ms), k)) {
        return al_cons(al_get(al_at_c<2>(ms), k), ms);
      } else {
        const auto r = xa_air_opt_loop_emit(
          ms,
          "lv_ld",
          vty,
          "v.load",
          al_list(al_list(al_sym("imm-type"), vty), al_get(smap, k), off),
          fx
        );
        return al_cons(al_head(r), std::vector<AlVal>{
          al_at_c<0>(al_tail(r)),
          al_at_c<1>(al_tail(r)),
          al_put(al_at_c<2>(al_tail(r)), k, al_head(r)),
        });
      }
    }();
    const auto va2 = xa_air_opt_loop_emit(
      al_tail(ld),
      "lv_va",
      vty,
      al_nth(int64_t{0}, it),
      al_list(al_head(ld), al_head(evars)),
      fx
    );
    return xa_air_opt_lv_fmm_steps(
      al_tail(items),
      al_tail(evars),
      smap,
      off,
      vty,
      al_tail(va2),
      fx,
      al_cons(al_head(va2), acc)
    );
  }
}

/// Builds the element-first `f32`/`f64` `min`/`max` reduction loop body for 1..4 accumulators: returns `(blk . taken)`.
[[nodiscard]] AlVal xa_air_opt_lv_flt_mm_body(auto vb_nm, auto vh_nm, auto hvars, auto evars, auto xv, auto smap, auto iv, auto spec, auto vty, int64_t lanes, auto fx, auto taken) {
  const auto sc = ((lanes == int64_t{4}) ? int64_t{4} : int64_t{8});
  const auto ms0 = xa_air_opt_loop_ms(taken);
  const auto off = xa_air_opt_lv_byte_off(xv, iv, sc, int64_t{11}, ms0, fx);
  const auto st = xa_air_opt_lv_fmm_steps(
    al_at_c<1>(spec),
    evars,
    smap,
    al_head(off),
    vty,
    al_tail(off),
    fx,
    nullptr
  );
  const auto in = xa_air_opt_lv_step_iv(xv, iv, al_at_c<3>(spec), al_tail(st), fx);
  const auto args1 = xa_air_opt_lv_set_nth(hvars, al_at_c<0>(iv), al_head(in), int64_t{0}, nullptr);
  const auto blk = xa_air_mk_blk(
    int64_t{-1},
    vb_nm,
    nullptr,
    xa_air_list_to_vec(al_reverse(al_at_c<0>(al_tail(in)))),
    xa_air_opt_loop_jump(al_list(al_sym("blk-ref"), vh_nm, al_append(args1, al_head(st)))),
    nullptr
  );
  return al_cons(blk, al_at_c<1>(al_tail(in)));
}

/// Extracts lane `k` of `vop` (`f64` or `f32` widened to `f64`) and combines element-first with `acc` via `l.fmin`/`l.fmax`.
[[nodiscard]] AlVal xa_air_opt_lv_flt_mm_lane(auto vop, int64_t k, auto f32_p, auto sop, auto acc, auto ms, auto fx) {
  const auto e0 = xa_air_opt_loop_emit(
    ms,
    "lv_el",
    (al_truthy(f32_p) ? "f32" : "f64"),
    "v.extract",
    al_list(
      al_list(al_sym("imm-type"), (al_truthy(f32_p) ? "f32" : "f64")),
      vop,
      al_list(al_sym("imm-i"), k)
    ),
    fx
  );
  const auto ef = [&]() -> AlVal {
    if (al_truthy(f32_p)) {
      return xa_air_opt_loop_emit(
        al_tail(e0),
        "lv_ew",
        "f64",
        "l.cvt.f64.f32",
        al_list(al_head(e0)),
        fx
      );
    } else {
      return e0;
    }
  }();
  return xa_air_opt_loop_emit(al_tail(ef), "lv_rd", "f64", sop, al_list(al_head(ef), acc), fx);
}

/// Horizontally reduce each accumulator in `items` and collect reduced float results `rfs`: `(list hvs rfs ms)`.
// local
[[nodiscard]] AlVal xa_air_opt_lv_fmm_ex_all(auto items, auto evars, auto f32_p, auto hvs, auto rfs, auto ms, auto fx) {
  if (al_is_null(items)) {
    return al_list(hvs, rfs, ms);
  } else {
    const auto it = al_head(items);
    const auto sop = (al_equal(al_nth(int64_t{0}, it), "v.min") ? "l.fmin" : "l.fmax");
    const auto aidx = al_nth(int64_t{2}, it);
    const auto vop = al_head(evars);
    const auto r0 = xa_air_opt_lv_flt_mm_lane(vop, int64_t{0}, f32_p, sop, al_nth(aidx, hvs), ms, fx);
    const auto r1 = xa_air_opt_lv_flt_mm_lane(vop, int64_t{1}, f32_p, sop, al_head(r0), al_tail(r0), fx);
    const auto rf = [&]() -> AlVal {
      if (al_truthy(f32_p)) {
        const auto r2 = xa_air_opt_lv_flt_mm_lane(vop, int64_t{2}, true, sop, al_head(r1), al_tail(r1), fx);
        return xa_air_opt_lv_flt_mm_lane(vop, int64_t{3}, true, sop, al_head(r2), al_tail(r2), fx);
      } else {
        return r1;
      }
    }();
    return xa_air_opt_lv_fmm_ex_all(
      al_tail(items),
      al_tail(evars),
      f32_p,
      xa_air_opt_lv_set_nth(hvs, aidx, al_head(rf), int64_t{0}, nullptr),
      al_cons(al_head(rf), rfs),
      al_tail(rf),
      fx
    );
  }
}

/// For each `(cidx . uidx)` pair in `cprs`, keep entry cache box when `uidx` is bit-identical to entry, else `nl`: `(hvs . ms)`.
// local
[[nodiscard]] AlVal xa_air_opt_lv_fmm_upd_cs(auto cprs, auto hvs0, auto hvs1, auto nl, auto ms, auto fx) {
  if (al_is_null(cprs)) {
    return al_cons(hvs1, ms);
  } else {
    const auto ci = al_head(al_head(cprs));
    const auto ui = al_tail(al_head(cprs));
    const auto b0 = xa_air_opt_loop_emit(
      ms,
      "lv_c0",
      "i64",
      "l.bitcast",
      al_list(al_list(al_sym("imm-type"), "i64"), al_nth(ui, hvs0)),
      fx
    );
    const auto b1 = xa_air_opt_loop_emit(
      al_tail(b0),
      "lv_c1",
      "i64",
      "l.bitcast",
      al_list(al_list(al_sym("imm-type"), "i64"), al_nth(ui, hvs1)),
      fx
    );
    const auto eq = xa_air_opt_loop_emit(
      al_tail(b1),
      "lv_ce",
      "b1",
      "l.eq",
      al_list(al_head(b0), al_head(b1)),
      fx
    );
    const auto sv = xa_air_opt_loop_emit(
      al_tail(eq),
      "lv_cs",
      "val",
      "l.select",
      al_list(al_head(eq), al_nth(ci, hvs0), nl),
      fx
    );
    return xa_air_opt_lv_fmm_upd_cs(
      al_tail(cprs),
      hvs0,
      xa_air_opt_lv_set_nth(hvs1, ci, al_head(sv), int64_t{0}, nullptr),
      nl,
      al_tail(sv),
      fx
    );
  }
}

/// Builds the `f32`/`f64` `min`/`max` horizontal reduction + signed-zero fallback exit block for 1..4 accumulators.
[[nodiscard]] AlVal xa_air_opt_lv_flt_mm_exit(auto ve_nm, auto lp, auto dps, auto spec, auto vty, auto fx, auto taken) {
  const auto f32_p = al_equal(al_at_c<0>(spec), "f32");
  const auto items = al_at_c<1>(spec);
  const auto cprs = al_at_c<2>(spec);
  const auto hps = xa_air_blk_params(al_vec_ref(al_at_c<0>(fx), al_at_c<0>(lp)));
  const auto r = xa_air_opt_loop_name_vals(hps, fx, AlMap{}, taken);
  const auto eps0 = xa_air_opt_loop_ren_params(hps, al_head(r), nullptr);
  const auto hvs = xa_air_opt_loop_param_vars(eps0, nullptr);
  const auto epr = xa_air_opt_lv_fmm_eps(items, vty, fx, al_tail(r), nullptr);
  const auto ex = xa_air_opt_lv_fmm_ex_all(
    items,
    xa_air_opt_loop_param_vars(al_head(epr), nullptr),
    f32_p,
    hvs,
    nullptr,
    xa_air_opt_loop_ms(al_tail(epr)),
    fx
  );
  const auto cnil = [&]() -> AlVal {
    if (al_is_pair(cprs)) {
      return xa_air_opt_loop_emit(
        al_nth(int64_t{2}, ex),
        "lv_nl",
        "val",
        "h.const",
        al_list(al_list(al_sym("imm-nil"))),
        fx
      );
    } else {
      return al_cons(nullptr, al_nth(int64_t{2}, ex));
    }
  }();
  const auto cu = [&]() -> AlVal {
    if (al_is_pair(cprs)) {
      return xa_air_opt_lv_fmm_upd_cs(
        cprs,
        hvs,
        al_nth(int64_t{0}, ex),
        al_head(cnil),
        al_tail(cnil),
        fx
      );
    } else {
      return al_cons(al_nth(int64_t{0}, ex), al_tail(cnil));
    }
  }();
  const auto cz = [&]() -> AlVal {
    if (al_is_null(al_tail(al_nth(int64_t{1}, ex)))) {
      return xa_air_opt_loop_emit(
        al_tail(cu),
        "lv_cz",
        "b1",
        "l.fcmp",
        al_list(
          al_list(al_sym("imm-sym"), "oeq"),
          al_head(al_nth(int64_t{1}, ex)),
          al_list(al_sym("imm-f"), "0.0")
        ),
        fx
      );
    } else {
      const auto zs = xa_air_opt_lv_fmm_cz_all(al_nth(int64_t{1}, ex), nullptr, al_tail(cu), fx);
      const auto o = xa_air_opt_loop_fold("l.or", al_head(zs), al_tail(zs), fx);
      return xa_air_opt_loop_emit(
        al_tail(o),
        "lv_az",
        "b1",
        "l.ne",
        al_list(al_head(o), al_list(al_sym("imm-i"), int64_t{0})),
        fx
      );
    }
  }();
  return xa_air_mk_blk(
    int64_t{-1},
    ve_nm,
    al_append(eps0, al_head(epr)),
    xa_air_list_to_vec(al_reverse(al_at_c<0>(al_tail(cz)))),
    xa_air_mk_term(
      "br",
      al_list(
        al_head(cz),
        al_list(al_sym("blk-ref"), al_at_c<5>(lp), dps),
        al_list(al_sym("blk-ref"), al_at_c<5>(lp), al_head(cu))
      ),
      nullptr,
      nullptr
    ),
    nullptr
  );
}

/// Emit `(l.fcmp (sym oeq) rf 0.0)` for every reduced float value in `rfs`: `(czs . ms)`.
// local
[[nodiscard]] AlVal xa_air_opt_lv_fmm_cz_all(auto rfs, auto acc, auto ms, auto fx) {
  if (al_is_null(rfs)) {
    return al_cons(acc, ms);
  } else {
    const auto cz = xa_air_opt_loop_emit(
      ms,
      "lv_cz",
      "b1",
      "l.fcmp",
      al_list(
        al_list(al_sym("imm-sym"), "oeq"),
        al_head(rfs),
        al_list(al_sym("imm-f"), "0.0")
      ),
      fx
    );
    return xa_air_opt_lv_fmm_cz_all(al_tail(rfs), al_cons(al_head(cz), acc), al_tail(cz), fx);
  }
}

/// Whether operand c is the compare-side form of phi argument arg: c itself (float diamonds), `(l.val.bits arg)`, the
/// word of `(l.fix.word c)`, or the tagged immediate `8k` of a forwarded fixnum constant `('kconst k)`.
[[nodiscard]] AlVal xa_air_opt_lv_mmt_same_p(auto arg, auto c, auto fx) {
  if (al_is_pair(arg) && al_eq(al_head(arg), al_sym("kconst"))) {
    return al_equal(c, al_list(al_sym("imm-i"), (int64_t{8} * al_nth(int64_t{1}, arg))));
  } else if (al_equal(arg, c)) {
    return true;
  } else if (al_equal(xa_air_opt_loop_def_op(c, fx), "l.val.bits") &&
    al_equal(al_head(xa_air_opt_loop_def_args(c, fx)), arg)) {
    return true;
  } else {
    return (al_equal(xa_air_opt_loop_def_op(arg, fx), "l.fix.word") &&
      al_equal(al_head(xa_air_opt_loop_def_args(arg, fx)), c));
  }
}

/// The compare operand (c0 or c1) standing for phi argument arg, or nil.
[[nodiscard]] AlVal xa_air_opt_lv_mmt_corr(auto arg, auto c0, auto c1, auto fx) {
  if (al_truthy(xa_air_opt_lv_mmt_same_p(arg, c0, fx))) {
    return c0;
  } else if (al_truthy(xa_air_opt_lv_mmt_same_p(arg, c1, fx))) {
    return c1;
  } else {
    return nullptr;
  }
}

/// Loop blocks among bids whose terminator references block name jn.
[[nodiscard]] AlVal xa_air_opt_lv_mmt_preds(auto bids, auto blocks, auto jn, auto acc) {
  if (al_is_null(bids)) {
    return acc;
  } else {
    const auto blk = al_vec_ref(blocks, al_head(bids));
    return xa_air_opt_lv_mmt_preds(
      al_tail(bids),
      blocks,
      jn,
      al_if(al_truthy(xa_air_opt_lv_mmt_ref_p(xa_air_opt_loop_blk_refs(blk), jn)), [&]() { return al_cons(blk, acc); }, [&]() { return acc; })
    );
  }
}

/// Whether any block reference in refs targets block name jn.
[[nodiscard]] AlVal xa_air_opt_lv_mmt_ref_p(auto refs, auto jn) {
  if (al_is_null(refs)) {
    return nullptr;
  } else if (al_equal(al_nth(int64_t{1}, al_head(refs)), jn)) {
    return true;
  } else {
    return xa_air_opt_lv_mmt_ref_p(al_tail(refs), jn);
  }
}

/// Phi argument that branch target ref delivers to join jn: its one argument when ref targets jn, `('kconst k)` when
/// it targets a forwarding block holding only `(h.const (i k))` and a jump to jn with that value, else nil.
[[nodiscard]] AlVal xa_air_opt_lv_mmt_edge_arg(auto ref, auto jn, auto fx) {
  if (al_equal(al_nth(int64_t{1}, ref), jn)) {
    if (xa_list_len(al_nth(int64_t{2}, ref)) == int64_t{1}) {
      return al_head(al_nth(int64_t{2}, ref));
    } else {
      return nullptr;
    }
  } else {
    const auto eb = al_get(al_at_c<1>(fx), al_nth(int64_t{1}, ref));
    const auto blk = al_if((al_is_int(eb) && al_is_null(al_nth(int64_t{2}, ref))), [&]() { return al_vec_ref(al_at_c<0>(fx), eb); }, [&]() { return nullptr; });
    const auto ins = al_if(((!al_is_null(blk)) && (al_len(xa_air_blk_insts(blk)) == int64_t{1})), [&]() { return al_at_c<0>(xa_air_blk_insts(blk)); }, [&]() { return nullptr; });
    const auto term = al_if(al_is_null(ins), [&]() { return nullptr; }, [&]() { return xa_air_blk_term(blk); });
    const auto ja = al_if(((!al_is_null(term)) && al_equal(xa_air_opt_licm_opstr(xa_air_term_op(term)), "jump")), [&]() { return al_head(xa_air_term_args(term)); }, [&]() { return nullptr; });
    const auto ia = al_if(al_is_null(ins), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ins); });
    const auto dn = al_if(al_is_null(ins), [&]() { return nullptr; }, [&]() { return xa_air_inst_dsts(ins); });
    if ((!al_is_null(ja)) &&
      al_equal(al_nth(int64_t{1}, ja), jn) &&
      al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "h.const") &&
      (xa_list_len(dn) == int64_t{1}) &&
      al_equal(al_nth(int64_t{2}, ja), al_list(al_list(al_sym("var"), al_nth(int64_t{0}, al_head(dn))))) &&
      (xa_list_len(ia) == int64_t{1}) &&
      al_eq(al_head(al_head(ia)), al_sym("imm-i")) &&
      al_is_int(al_nth(int64_t{1}, al_head(ia))) &&
      (al_nth(int64_t{1}, al_head(ia)) < int64_t{1073741824}) &&
      (al_nth(int64_t{1}, al_head(ia)) > int64_t{-1073741824})) {
      return al_list(al_sym("kconst"), al_nth(int64_t{1}, al_head(ia)));
    } else {
      return nullptr;
    }
  }
}

/// Compare `(cop c0 c1)` of branch condition operand c (integer compares, or `l.fcmp` with its `olt`/`ogt` predicate).
[[nodiscard]] AlVal xa_air_opt_lv_mmt_cmp(auto c, auto fx) {
  const auto op = xa_air_opt_loop_def_op(c, fx);
  const auto ca = xa_air_opt_loop_def_args(c, fx);
  if (al_equal(op, "l.fcmp") &&
    (xa_list_len(ca) == int64_t{3}) &&
    al_eq(al_head(al_head(ca)), al_sym("imm-sym"))) {
    const auto pr = al_string_downcase(al_str(al_nth(int64_t{1}, al_head(ca))));
    return al_list(
      [&]() -> AlVal {
        if (al_equal(pr, "<")) {
          return "olt";
        } else if (al_equal(pr, ">")) {
          return "ogt";
        } else {
          return pr;
        }
      }(),
      al_nth(int64_t{1}, ca),
      al_nth(int64_t{2}, ca)
    );
  } else if (al_is_str(op) && (xa_list_len(ca) == int64_t{2})) {
    return al_list(op, al_nth(int64_t{0}, ca), al_nth(int64_t{1}, ca));
  } else {
    return nullptr;
  }
}

/// The `(cop c0 c1 t-arg f-arg)` of join block jn (one parameter) whose loop predecessors are one block ending in `(br
/// (cmp c0 c1) T F)` (T, F reaching jn directly or through a constant forwarding block), or nil.
[[nodiscard]] AlVal xa_air_opt_lv_mmt_dmd(auto jn, auto lp, auto fx) {
  const auto blocks = al_at_c<0>(fx);
  const auto jb = al_get(al_at_c<1>(fx), jn);
  const auto ps = xa_air_opt_lv_mmt_preds(al_at_c<2>(lp), blocks, jn, nullptr);
  const auto br = [&]() -> AlVal {
    if (!(al_is_int(jb) && (xa_list_len(xa_air_blk_params(al_vec_ref(blocks, jb))) == int64_t{1}))) {
      return nullptr;
    } else if (xa_list_len(ps) == int64_t{1}) {
      return al_head(ps);
    } else if (xa_list_len(ps) == int64_t{2}) {
      if (al_equal(xa_air_opt_licm_opstr(xa_air_term_op(xa_air_blk_term(al_head(ps)))), "br")) {
        return al_head(ps);
      } else {
        return al_nth(int64_t{1}, ps);
      }
    } else {
      return nullptr;
    }
  }();
  const auto term = al_if(al_is_null(br), [&]() { return nullptr; }, [&]() { return xa_air_blk_term(br); });
  const auto ta = al_if(((!al_is_null(term)) && al_equal(xa_air_opt_licm_opstr(xa_air_term_op(term)), "br")), [&]() { return xa_air_term_args(term); }, [&]() { return nullptr; });
  const auto cm = al_if((xa_list_len(ta) == int64_t{3}), [&]() { return xa_air_opt_lv_mmt_cmp(al_nth(int64_t{0}, ta), fx); }, [&]() { return nullptr; });
  const auto t_arg = al_if(al_is_null(cm), [&]() { return nullptr; }, [&]() { return xa_air_opt_lv_mmt_edge_arg(al_nth(int64_t{1}, ta), jn, fx); });
  const auto f_arg = al_if(al_is_null(t_arg), [&]() { return nullptr; }, [&]() { return xa_air_opt_lv_mmt_edge_arg(al_nth(int64_t{2}, ta), jn, fx); });
  const auto fwd = al_fx_sub(int64_t{2}, al_fx_add((al_equal(al_nth(int64_t{1}, al_nth(int64_t{1}, ta)), jn) ? int64_t{1} : int64_t{0}), (al_equal(al_nth(int64_t{1}, al_nth(int64_t{2}, ta)), jn) ? int64_t{1} : int64_t{0})));
  if ((!al_is_null(f_arg)) &&
    (fwd < int64_t{2}) &&
    (xa_list_len(ps) == al_fx_add(int64_t{1}, fwd)) &&
    ((fwd == int64_t{0}) || al_truthy(xa_air_opt_lv_mmt_fwd_ok_p(ta, jn, lp, fx)))) {
    return al_list(
      al_nth(int64_t{0}, cm),
      al_nth(int64_t{1}, cm),
      al_nth(int64_t{2}, cm),
      t_arg,
      f_arg
    );
  } else {
    return nullptr;
  }
}

/// Whether every forwarding block of branch args ta (a target other than jn) has the branch block as its only loop
/// predecessor.
[[nodiscard]] AlVal xa_air_opt_lv_mmt_fwd_ok_p(auto ta, auto jn, auto lp, auto fx) {
  const auto r1 = al_nth(int64_t{1}, ta);
  const auto r2 = al_nth(int64_t{2}, ta);
  return ((al_equal(al_nth(int64_t{1}, r1), jn) ||
      (xa_list_len(xa_air_opt_lv_mmt_preds(al_at_c<2>(lp), al_at_c<0>(fx), al_nth(int64_t{1}, r1), nullptr)) == int64_t{1})) &&
    (al_equal(al_nth(int64_t{1}, r2), jn) ||
      (xa_list_len(xa_air_opt_lv_mmt_preds(al_at_c<2>(lp), al_at_c<0>(fx), al_nth(int64_t{1}, r2), nullptr)) == int64_t{1})));
}

/// Resolves a float operand: `l.fmin`/`l.fmax`, or a diamond join on `olt`/`ogt` (`(T < F) ? T : F` is exactly `v.min
/// T F`), becomes `('mm vop A B)` (depth d left), else a float map leaf. An `f32` node needs a load or node first and
/// an (exact-f32, so non-NaN) scalar second, so no NaN lane is ever selected.
[[nodiscard]] AlVal xa_air_opt_lv_mmt_flt(auto a, auto ety, auto kind, int64_t sc, int64_t d, auto lp, auto iv, auto fx) {
  const auto op = xa_air_opt_loop_def_op(a, fx);
  const auto mm_p = (al_equal(op, "l.fmin") || al_equal(op, "l.fmax"));
  const auto hit = [&]() -> AlVal {
    if ((d > int64_t{0}) && (!al_truthy(mm_p)) && al_truthy(xa_air_opt_licm_var_p(a))) {
      return xa_air_opt_lv_find_bparam(
        al_at_c<2>(lp),
        al_at_c<0>(lp),
        al_at_c<0>(fx),
        al_nth(int64_t{1}, a)
      );
    } else {
      return nullptr;
    }
  }();
  const auto dm = al_if(al_is_null(hit), [&]() { return nullptr; }, [&]() { return xa_air_opt_lv_mmt_dmd(al_head(hit), lp, fx); });
  const auto dir = [&]() -> AlVal {
    if (al_is_null(dm) ||
      (!(al_truthy(xa_air_opt_licm_var_p(al_nth(int64_t{3}, dm))))) ||
      al_equal(al_nth(int64_t{3}, dm), al_nth(int64_t{4}, dm))) {
      return nullptr;
    } else {
      return xa_air_opt_lv_mm_dir(
        al_nth(int64_t{0}, dm),
        al_nth(int64_t{1}, dm),
        al_nth(int64_t{2}, dm),
        al_nth(int64_t{3}, dm),
        al_nth(int64_t{4}, dm),
        true
      );
    }
  }();
  const auto args = [&]() -> AlVal {
    if ((d > int64_t{0}) && al_truthy(mm_p)) {
      return xa_air_opt_loop_def_args(a, fx);
    } else if (!al_is_null(dir)) {
      return al_list(al_nth(int64_t{3}, dm), al_nth(int64_t{4}, dm));
    } else {
      return nullptr;
    }
  }();
  const auto vop = [&]() -> AlVal {
    if (!al_is_null(dir)) {
      return al_head(dir);
    } else if (al_equal(op, "l.fmin")) {
      return "v.min";
    } else {
      return "v.max";
    }
  }();
  if ((!al_is_null(hit)) && al_is_null(dir)) {
    return nullptr;
  } else if (al_is_null(args)) {
    return xa_air_opt_lv_map_leaf(a, ety, kind, sc, nullptr, lp, iv, fx);
  } else {
    return xa_air_opt_lv_mmt_flt_node(vop, args, ety, kind, sc, d, lp, iv, fx);
  }
}

/// `('mm vop A B)` over float operands args (resolved by xa-air-opt-lv-mmt-flt at depth d - 1, with the `f32`
/// load-or-node-first, scalar-second rule), or nil.
[[nodiscard]] AlVal xa_air_opt_lv_mmt_flt_node(auto vop, auto args, auto ety, auto kind, int64_t sc, int64_t d, auto lp, auto iv, auto fx) {
  const auto na = xa_air_opt_lv_mmt_flt(
    al_nth(int64_t{0}, args),
    ety,
    kind,
    sc,
    al_fx_sub(d, int64_t{1}),
    lp,
    iv,
    fx
  );
  const auto nb = [&]() -> AlVal {
    if (al_is_null(na)) {
      return nullptr;
    } else {
      return xa_air_opt_lv_mmt_flt(
        al_nth(int64_t{1}, args),
        ety,
        kind,
        sc,
        al_fx_sub(d, int64_t{1}),
        lp,
        iv,
        fx
      );
    }
  }();
  if (al_is_null(na) || al_is_null(nb)) {
    return nullptr;
  } else if (al_equal(ety, "f32") &&
    (al_eq(al_head(na), al_sym("sc")) || (!(al_eq(al_head(nb), al_sym("sc")))))) {
    return nullptr;
  } else {
    return al_list(al_sym("mm"), vop, na, nb);
  }
}

/// Leaves of min/max tree node tagged k ('vec or 'sc) in reverse left-to-right order, prepended to acc.
[[nodiscard]] AlVal xa_air_opt_lv_mmt_leaves(auto node, auto k, auto acc) {
  return xa_air_opt_lv_mmt_leaves_stk(al_list(node), k, acc);
}

/// Explicit-stack walk of xa-air-opt-lv-mmt-leaves (left child popped first).
[[nodiscard]] AlVal xa_air_opt_lv_mmt_leaves_stk(auto stk, auto k, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else if (al_eq(al_head(al_head(stk)), al_sym("mm"))) {
    return xa_air_opt_lv_mmt_leaves_stk(
      al_cons(al_nth(int64_t{2}, al_head(stk)), al_cons(al_nth(int64_t{3}, al_head(stk)), al_tail(stk))),
      k,
      acc
    );
  } else if (al_eq(al_head(al_head(stk)), k)) {
    return xa_air_opt_lv_mmt_leaves_stk(al_tail(stk), k, al_cons(al_head(stk), acc));
  } else {
    return xa_air_opt_lv_mmt_leaves_stk(al_tail(stk), k, acc);
  }
}

/// Recognizes a min/max tree map value (strips the `i32` store's `trunc`/`sar 3` and the `f32` store's conversion):
/// returns `('mmt tree)` for a depth 1..2 tree with at least one load and at most 3 scalars, or nil.
[[nodiscard]] AlVal xa_air_opt_lv_mmt_expr(auto val, auto ety, auto kind, int64_t sc, auto lp, auto iv, auto fx) {
  const auto v1 = xa_air_opt_lv_follow_1pred(val, lp, fx);
  const auto cv_p = al_equal(xa_air_opt_loop_def_op(v1, fx), "l.cvt.f32.f64");
  const auto v2 = al_if(al_truthy(cv_p), [&]() { return xa_air_opt_lv_follow_1pred(al_head(xa_air_opt_loop_def_args(v1, fx)), lp, fx); }, [&]() { return v1; });
  const auto tr = al_if(al_equal(xa_air_opt_loop_def_op(v2, fx), "l.trunc"), [&]() { return al_nth(int64_t{1}, xa_air_opt_loop_def_args(v2, fx)); }, [&]() { return nullptr; });
  const auto tb = [&]() -> AlVal {
    if ((!al_is_null(tr)) &&
      al_equal(xa_air_opt_loop_def_op(tr, fx), "l.sar") &&
      al_equal(al_nth(int64_t{1}, xa_air_opt_loop_def_args(tr, fx)), al_list(al_sym("imm-i"), int64_t{3}))) {
      return al_nth(int64_t{0}, xa_air_opt_loop_def_args(tr, fx));
    } else {
      return nullptr;
    }
  }();
  const auto tree = [&]() -> AlVal {
    if (al_equal(ety, "i32")) {
      if (!al_is_null(tb)) {
        return xa_air_opt_lv_mmt_i32(tb, int64_t{2}, true, lp, iv, fx);
      } else if (!al_is_null(tr)) {
        return xa_air_opt_lv_mmt_i32(tr, int64_t{2}, nullptr, lp, iv, fx);
      } else {
        return nullptr;
      }
    } else if (al_equal(ety, "f32")) {
      if (al_truthy(cv_p)) {
        return xa_air_opt_lv_mmt_flt(v2, ety, kind, sc, int64_t{2}, lp, iv, fx);
      } else {
        return nullptr;
      }
    } else if (al_equal(ety, "f64")) {
      return xa_air_opt_lv_mmt_flt(v2, ety, kind, sc, int64_t{2}, lp, iv, fx);
    } else {
      return nullptr;
    }
  }();
  if (al_is_pair(tree) &&
    al_eq(al_head(tree), al_sym("mm")) &&
    al_is_pair(xa_air_opt_lv_mmt_leaves(tree, al_sym("vec"), nullptr)) &&
    (xa_list_len(xa_air_opt_lv_mmt_leaves(tree, al_sym("sc"), nullptr)) <= int64_t{3})) {
    return al_list(al_sym("mmt"), tree);
  } else {
    return nullptr;
  }
}

/// Broadcasts the scalar leaves scs (with their `i32` range / exact-`f32` guards): returns `(vscs conds state)` or nil.
[[nodiscard]] AlVal xa_air_opt_lv_mmt_bcast(auto scs, auto ety, auto vty, auto lp, auto fx, auto am, auto conds, auto ms, auto acc) {
  if (al_is_null(scs)) {
    return al_list(al_reverse(acc), conds, ms);
  } else {
    const auto p = xa_air_opt_lv_map_prep_sc(
      ety,
      vty,
      al_list(al_sym("bin"), "v.min", al_list(al_sym("vec"), nullptr), al_head(scs)),
      lp,
      fx,
      am,
      conds,
      ms
    );
    if (al_is_null(p)) {
      return nullptr;
    } else {
      return xa_air_opt_lv_mmt_bcast(
        al_tail(scs),
        ety,
        vty,
        lp,
        fx,
        am,
        al_nth(int64_t{1}, p),
        al_nth(int64_t{2}, p),
        al_cons(al_nth(int64_t{0}, p), acc)
      );
    }
  }
}

/// Emits tree node in the vector body (loads of `msrcs` and broadcasts `vscs` consumed in leaf order): returns `(list
/// vec-op msrcs vscs state)`.
[[nodiscard]] AlVal xa_air_opt_lv_mmt_emit(auto node, auto vty, auto msrcs, auto vscs, auto off, auto ms, auto fx) {
  if (al_eq(al_head(node), al_sym("vec"))) {
    const auto l = xa_air_opt_loop_emit(
      ms,
      "lv_la",
      vty,
      "v.load",
      al_list(al_list(al_sym("imm-type"), vty), al_head(msrcs), off),
      fx
    );
    return al_list(al_head(l), al_tail(msrcs), vscs, al_tail(l));
  } else if (al_eq(al_head(node), al_sym("sc"))) {
    return al_list(al_head(vscs), msrcs, al_tail(vscs), ms);
  } else {
    return xa_air_opt_lv_mmt_emit_mm(node, vty, msrcs, vscs, off, ms, fx);
  }
}

/// Emits a `('mm vop A B)` node of xa-air-opt-lv-mmt-emit: A, then B, then `vop A B` in AIR operand order.
[[nodiscard]] AlVal xa_air_opt_lv_mmt_emit_mm(auto node, auto vty, auto msrcs, auto vscs, auto off, auto ms, auto fx) {
  const auto ra = xa_air_opt_lv_mmt_emit(al_nth(int64_t{2}, node), vty, msrcs, vscs, off, ms, fx);
  const auto rb = xa_air_opt_lv_mmt_emit(
    al_nth(int64_t{3}, node),
    vty,
    al_nth(int64_t{1}, ra),
    al_nth(int64_t{2}, ra),
    off,
    al_nth(int64_t{3}, ra),
    fx
  );
  const auto r = xa_air_opt_loop_emit(
    al_nth(int64_t{3}, rb),
    "lv_vr",
    vty,
    al_nth(int64_t{1}, node),
    al_list(al_nth(int64_t{0}, ra), al_nth(int64_t{0}, rb)),
    fx
  );
  return al_list(al_head(r), al_nth(int64_t{1}, rb), al_nth(int64_t{2}, rb), al_tail(r));
}

/// Builds the min/max tree map body block (loads, tree, `v.store`, IV step): returns `(blk . taken)`.
[[nodiscard]] AlVal xa_air_opt_lv_mmt_body(auto vb_nm, auto vh_nm, auto hvars, auto xv, auto mdst, auto msrcs, auto vscs, auto iv, auto spec, auto vty, auto fx, auto taken) {
  const auto ms0 = xa_air_opt_loop_ms(taken);
  const auto off = xa_air_opt_lv_byte_off(xv, iv, al_at_c<2>(spec), int64_t{11}, ms0, fx);
  const auto r = xa_air_opt_lv_mmt_emit(
    al_nth(int64_t{1}, al_at_c<7>(spec)),
    vty,
    msrcs,
    vscs,
    al_head(off),
    al_tail(off),
    fx
  );
  const auto st_ins = xa_air_mk_inst(
    nullptr,
    "v.store",
    al_list(al_list(al_sym("imm-type"), vty), mdst, al_head(off), al_nth(int64_t{0}, r)),
    nullptr,
    nullptr,
    nullptr
  );
  const auto ms1 = std::vector<AlVal>{
    al_cons(st_ins, al_at_c<0>(al_nth(int64_t{3}, r))),
    al_at_c<1>(al_nth(int64_t{3}, r)),
    al_at_c<2>(al_nth(int64_t{3}, r)),
  };
  const auto in = xa_air_opt_lv_step_iv(xv, iv, al_at_c<3>(spec), ms1, fx);
  const auto blk = xa_air_mk_blk(
    int64_t{-1},
    vb_nm,
    nullptr,
    xa_air_list_to_vec(al_reverse(al_at_c<0>(al_tail(in)))),
    xa_air_opt_loop_jump(
      al_list(
        al_sym("blk-ref"),
        vh_nm,
        xa_air_opt_lv_set_nth(hvars, al_at_c<0>(iv), al_head(in), int64_t{0}, nullptr)
      )
    ),
    nullptr
  );
  return al_cons(blk, al_at_c<1>(al_tail(in)));
}

/// Family 6 counterpart of xa-air-opt-lv-emit-map-build: broadcasts the tree's scalars, then builds `dblk`, `vhdr` and
/// the body (no exit block: the vector header leaves to the untouched scalar loop).
[[nodiscard]] AlVal xa_air_opt_lv_emit_mmt_build(auto fn, auto fx, auto lp, auto iv, auto spec, auto dk, auto pr, auto mdst, auto msrcs, auto conds, auto ms) {
  const auto ety = al_at_c<0>(spec);
  const auto vty = al_list(al_sym("vec"), ety, al_at_c<3>(spec));
  const auto bp = xa_air_opt_lv_mmt_bcast(
    al_reverse(xa_air_opt_lv_mmt_leaves(al_nth(int64_t{1}, al_at_c<7>(spec)), al_sym("sc"), nullptr)),
    ety,
    vty,
    lp,
    fx,
    al_at_c<2>(dk),
    conds,
    ms,
    nullptr
  );
  if (al_is_null(bp)) {
    return nullptr;
  } else {
    const auto all = xa_air_opt_loop_all(al_nth(int64_t{1}, bp), al_nth(int64_t{2}, bp), fx);
    const auto tk0 = al_at_c<1>(al_tail(all));
    const auto vb_nm = xa_air_opt_loop_fresh_blk(al_at_c<5>(lp), "_vb", int64_t{0}, al_at_c<1>(fx), tk0);
    const auto vh = xa_air_opt_lv_mk_vhdr(
      lp,
      iv,
      fx,
      al_at_c<1>(pr),
      nullptr,
      vb_nm,
      nullptr,
      al_put(tk0, vb_nm, true)
    );
    const auto vbody = xa_air_opt_lv_mmt_body(
      vb_nm,
      al_nth(int64_t{1}, vh),
      al_nth(int64_t{2}, vh),
      al_nth(int64_t{4}, vh),
      mdst,
      msrcs,
      al_nth(int64_t{0}, bp),
      iv,
      spec,
      vty,
      fx,
      al_nth(int64_t{5}, vh)
    );
    const auto dps = xa_air_opt_loop_param_vars(al_at_c<1>(dk), nullptr);
    const auto pwf_idx = al_at_c<6>(spec);
    const auto vh_args = [&]() -> AlVal {
      if (pwf_idx >= int64_t{0}) {
        return xa_air_opt_lv_set_nth(
          dps,
          pwf_idx,
          al_list(al_sym("imm-i"), int64_t{1}),
          int64_t{0},
          nullptr
        );
      } else {
        return dps;
      }
    }();
    const auto dterm = xa_air_mk_term(
      "br",
      al_list(
        al_head(all),
        al_list(al_sym("blk-ref"), al_nth(int64_t{1}, vh), vh_args),
        al_list(al_sym("blk-ref"), al_at_c<5>(lp), dps)
      ),
      nullptr,
      nullptr
    );
    return al_cons(xa_air_opt_loop_assemble(
      fn,
      fx,
      lp,
      AlMap{},
      al_list(
        xa_air_opt_loop_disp_blk(dk, al_tail(all), dterm),
        al_nth(int64_t{0}, vh),
        al_head(vbody)
      ),
      al_at_c<0>(dk)
    ), al_nth(int64_t{1}, vh));
  }
}

/// True when every non-header successor of body blocks `bids` is either in `body` or a terminal `trap` block.
[[nodiscard]] AlVal xa_air_opt_lv_closed_or_trap_p(auto bids, auto h, auto body, auto blocks, auto blkidx) {
  if (al_is_null(bids)) {
    return true;
  } else if (al_head(bids) == h) {
    return xa_air_opt_lv_closed_or_trap_p(al_tail(bids), h, body, blocks, blkidx);
  } else if (al_truthy(xa_air_opt_lv_refs_in_or_trap_p(
    xa_air_opt_loop_blk_refs(al_vec_ref(blocks, al_head(bids))),
    body,
    blocks,
    blkidx
  ))) {
    return xa_air_opt_lv_closed_or_trap_p(al_tail(bids), h, body, blocks, blkidx);
  } else {
    return nullptr;
  }
}

/// True when every block reference targets either a body block or a terminal `trap` block.
[[nodiscard]] AlVal xa_air_opt_lv_refs_in_or_trap_p(auto refs, auto body, auto blocks, auto blkidx) {
  if (al_is_null(refs)) {
    return true;
  } else {
    const auto tid = al_get(blkidx, al_nth(int64_t{1}, al_head(refs)));
    if (al_is_int(tid) && (al_has(body, tid) || al_truthy(xa_air_opt_lv_trap_blk_p(tid, blocks)))) {
      return xa_air_opt_lv_refs_in_or_trap_p(al_tail(refs), body, blocks, blkidx);
    } else {
      return nullptr;
    }
  }
}

/// Attempts SIMD auto-vectorization on one canonical unit-stride or 2x-unrolled loop `lp`: `(new-fn . vhdr-name)` or nil.
[[nodiscard]] AlVal xa_air_opt_lv_try_loop(auto fn, auto fx, auto lp, auto iv) {
  const auto step = (al_truthy(al_at_c<2>(iv)) ? int64_t{8} : int64_t{1});
  const auto s1_p = (al_at_c<5>(iv) == step);
  const auto s2_p = (al_at_c<5>(iv) == al_fx_mul(int64_t{2}, step));
  const auto hblk = al_vec_ref(al_at_c<0>(fx), al_at_c<0>(lp));
  const auto closed = xa_air_opt_loop_closed_p(
    al_at_c<2>(lp),
    al_at_c<0>(lp),
    al_at_c<1>(lp),
    al_at_c<0>(fx),
    al_at_c<1>(fx)
  );
  const auto closed_trap = al_or(
    closed,
    [&]() -> AlVal {
      return xa_air_opt_lv_closed_or_trap_p(
        al_at_c<2>(lp),
        al_at_c<0>(lp),
        al_at_c<1>(lp),
        al_at_c<0>(fx),
        al_at_c<1>(fx)
      );
    }
  );
  const auto no_map = xa_air_opt_licm_tag_p(xa_air_fn_attrs(fn), "acr-preempt");
  if (!(al_eq(al_at_c<8>(iv), al_sym("add")) &&
    (al_truthy(s1_p) || al_truthy(s2_p)) &&
    al_truthy(xa_air_opt_lv_pure_blk_p(hblk)))) {
    return nullptr;
  } else if (al_truthy(s2_p)) {
    const auto mm2 = al_if(al_truthy(closed), [&]() { return xa_air_opt_lv_match_flt_mm(lp, iv, fx); }, [&]() { return nullptr; });
    if (!al_is_null(mm2)) {
      return xa_air_opt_lv_emit_flt_mm(fn, fx, lp, iv, mm2);
    } else {
      const auto fr2 = al_if(al_truthy(closed), [&]() { return xa_air_opt_lv_try_f64_red(fn, fx, lp, iv); }, [&]() { return nullptr; });
      if (!al_is_null(fr2)) {
        return fr2;
      } else if (al_truthy(no_map)) {
        return nullptr;
      } else {
        return xa_air_opt_lv_s_try(fn, fx, lp, iv);
      }
    }
  } else {
    const auto s1 = al_if(al_truthy(closed), [&]() { return xa_air_opt_lv_match_beq(lp, iv, fx); }, [&]() { return nullptr; });
    if (!al_is_null(s1)) {
      return xa_air_opt_lv_emit_beq(fn, fx, lp, iv, s1);
    } else {
      const auto s2 = al_if(al_truthy(closed), [&]() { return xa_air_opt_lv_match_red_direct(lp, iv, fx); }, [&]() { return nullptr; });
      if (!al_is_null(s2)) {
        return xa_air_opt_lv_emit_i64_red(fn, fx, lp, iv, s2);
      } else {
        const auto s3 = al_if(al_truthy(closed_trap), [&]() { return xa_air_opt_lv_match_red_chk61(lp, iv, fx); }, [&]() { return nullptr; });
        if (!al_is_null(s3)) {
          return xa_air_opt_lv_emit_i64_red(fn, fx, lp, iv, s3);
        } else {
          const auto s4 = al_if(al_truthy(closed), [&]() { return xa_air_opt_lv_match_i32_sumdot(lp, iv, fx); }, [&]() { return nullptr; });
          if (!al_is_null(s4)) {
            const auto r4 = al_if(al_eq(al_at_c<0>(s4), al_sym("u8sdot")), [&]() { return xa_air_opt_lv_emit_u8_sdot(fn, fx, lp, iv, s4); }, [&]() { return xa_air_opt_lv_emit_i32_sumdot(fn, fx, lp, iv, s4); });
            if (!al_is_null(r4)) {
              return r4;
            } else if (al_truthy(no_map)) {
              return nullptr;
            } else {
              return xa_air_opt_lv_s_try(fn, fx, lp, iv);
            }
          } else {
            const auto s5 = al_if(al_truthy(closed_trap), [&]() { return xa_air_opt_lv_match_int_mm(lp, iv, fx); }, [&]() { return nullptr; });
            if (!al_is_null(s5)) {
              return xa_air_opt_lv_emit_int_mm(fn, fx, lp, iv, s5);
            } else {
              const auto s6 = al_if(al_truthy(closed), [&]() { return xa_air_opt_lv_match_flt_mm(lp, iv, fx); }, [&]() { return nullptr; });
              if (!al_is_null(s6)) {
                return xa_air_opt_lv_emit_flt_mm(fn, fx, lp, iv, s6);
              } else {
                const auto s6b = al_if(al_truthy(closed), [&]() { return xa_air_opt_lv_try_f64_red(fn, fx, lp, iv); }, [&]() { return nullptr; });
                if (!al_is_null(s6b)) {
                  return s6b;
                } else {
                  const auto s7 = al_if((al_truthy(closed) && (!al_truthy(no_map))), [&]() { return xa_air_opt_lv_match_map(lp, iv, fx); }, [&]() { return nullptr; });
                  if (!al_is_null(s7)) {
                    return xa_air_opt_lv_emit_map(fn, fx, lp, iv, s7);
                  } else if (al_truthy(no_map)) {
                    return nullptr;
                  } else {
                    return xa_air_opt_lv_s_try(fn, fx, lp, iv);
                  }
                }
              }
            }
          }
        }
      }
    }
  }
}

/// Tries vectorization on the headers `hdrs` (inner loops first): returns `(fn done real-p)` or nil.
[[nodiscard]] AlVal xa_air_opt_lv_try_hdrs(auto hdrs, auto fn, auto fx, auto done) {
  if (al_is_null(hdrs)) {
    return nullptr;
  } else {
    const auto h = al_head(hdrs);
    const auto hn = xa_air_blk_name(al_vec_ref(al_at_c<0>(fx), h));
    const auto bi = al_at_c<1>(fx);
    const auto key = al_cat("vec:", hn);
    const auto skip = (al_has(done, key) ||
      al_has(bi, al_cat(hn, "_lf0")) ||
      al_has(bi, al_cat(hn, "_lvd0")) ||
      al_has(bi, al_cat(hn, "_lve0")) ||
      al_has(bi, al_cat(hn, "_vec0")));
    const auto lp = al_if(al_truthy(skip), [&]() { return nullptr; }, [&]() { return xa_air_opt_loop_rec(h, fx); });
    const auto iv = al_if(al_is_null(lp), [&]() { return nullptr; }, [&]() { return xa_air_opt_loop_iv(lp, fx); });
    if (al_truthy(skip)) {
      return xa_air_opt_lv_try_hdrs(al_tail(hdrs), fn, fx, al_put(done, key, true));
    } else if (al_is_null(iv) && (!al_is_null(lp))) {
      return xa_air_opt_lv_try_hdrs(al_tail(hdrs), fn, fx, al_put(done, key, true));
    } else if ((!al_is_null(lp)) && al_eq(al_at_c<4>(lp), al_sym("entry"))) {
      return al_list(xa_air_opt_loop_canon_entry(fn, fx), done, nullptr);
    } else {
      const auto r = al_if(al_is_null(lp), [&]() { return xa_air_opt_lv_u_try(fn, fx, h); }, [&]() { return xa_air_opt_lv_try_loop(fn, fx, lp, iv); });
      if (al_eq(r, al_sym("entry"))) {
        return al_list(xa_air_opt_loop_canon_entry(fn, fx), done, nullptr);
      } else if (al_is_null(r) || (!al_truthy(xa_air_opt_loop_fn_ok_p(al_head(r))))) {
        return xa_air_opt_lv_try_hdrs(al_tail(hdrs), fn, fx, al_put(done, key, true));
      } else {
        return al_list(
          al_head(r),
          xa_air_opt_lv_done_vhs(
            al_put(done, key, true),
            al_if(al_is_pair(al_tail(r)), [&]() { return al_tail(r); }, [&]() { return al_list(al_tail(r)); })
          ),
          true
        );
      }
    }
  }
}

/// `done` with the vectorization, strength-reduction and unrolling keys of every new vector header name of `vhs` set,
/// so later phases leave the vector loops (both arms of a dual-width rewrite) alone.
[[nodiscard]] AlVal xa_air_opt_lv_done_vhs(auto done, auto vhs) {
  if (al_is_null(vhs)) {
    return done;
  } else {
    return xa_air_opt_lv_done_vhs(
      al_put(al_put(al_put(done, al_cat("vec:", al_head(vhs)), true), al_cat("lsr:", al_head(vhs)), true), al_cat("unroll:", al_head(vhs)), true),
      al_tail(vhs)
    );
  }
}

/// Runs loop `f64` box unboxing once, then SIMD auto-vectorization until no candidate remains or `left` is spent.
[[nodiscard]] AlVal xa_air_opt_loop_vec_phase(auto fn0, auto done0, int64_t cnt, int64_t left) {
  const auto ub_p = (!(al_has(done0, "ubx")));
  const auto fn1 = al_if(al_truthy(ub_p), [&]() { return xa_air_opt_lv_unbox_f64_fn(fn0, int64_t{8}); }, [&]() { return fn0; });
  const auto fn = al_if(al_eq(fn1, fn0), [&]() { return fn0; }, [&]() { return xa_air_opt_l_fn_core(fn1); });
  const auto cnt1 = al_if(al_eq(fn1, fn0), [&]() { return cnt; }, [&]() { return al_fx_add(cnt, int64_t{1}); });
  const auto done = al_if(al_truthy(ub_p), [&]() { return al_put(done0, "ubx", true); }, [&]() { return done0; });
  const auto fx = al_if(((left <= int64_t{0}) || (al_len(xa_air_fn_blocks(fn)) > int64_t{600})), [&]() { return nullptr; }, [&]() { return xa_air_opt_loop_fcx(fn); });
  if (al_is_null(fx)) {
    return al_list(fn, done, cnt1);
  } else {
    const auto r = xa_air_opt_lv_try_hdrs(
      xa_air_opt_licm_headers(al_at_c<4>(fx), al_at_c<6>(fx), nullptr),
      fn,
      fx,
      done
    );
    if (al_is_null(r)) {
      return al_list(fn, done, cnt1);
    } else {
      return xa_air_opt_loop_vec_phase(
        al_nth(int64_t{0}, r),
        al_nth(int64_t{1}, r),
        al_if(al_truthy(al_nth(int64_t{2}, r)), [&]() { return al_fx_add(cnt1, int64_t{1}); }, [&]() { return cnt1; }),
        al_fx_sub(left, int64_t{1})
      );
    }
  }
}

/// Map fixtures over a loop-carried `dst`: `lp_fcarry` stores on every iteration (vectorized), `lp_fcond` skips the
/// store on odd `i` and `lp_fswap` hands another vector back to the header (both must stay scalar).
[[nodiscard]] AlVal xa_air_opt_lv_st_src() {
  return al_cat(xa_air_opt_lv_st_fn("lp_fcarry", "      (jump st))\n", "(hdr mv i2)"), xa_air_opt_lv_st_fn(
    "lp_fcond",
    "      (= (bt i64) (l.and i (i 1)))\n      (= (on b1) (l.eq bt (i 0)))\n      (br on st (lat dv)))\n",
    "(hdr mv i2)"
  ), xa_air_opt_lv_st_fn("lp_fswap", "      (jump st))\n", "(hdr a i2)"), xa_air_opt_lv_st_fn(
    "lp_fslow",
    al_cat("      (= (el i64) (l.load (type i64) e (i 3)))\n      (= (ok b1) (l.ult i el))\n      (br ok st slow))\n", "    (block slow () (attrs cold)\n      (= (r val) (call.rt (sym rt_b_vec_ref) e e))\n      (jump st))\n"),
    "(hdr mv i2)"
  ), xa_air_opt_lv_st_fmm("lp_amin", "(lat x a)", "      (ret cv)))\n"), xa_air_opt_lv_st_fmm(
    "lp_fcache",
    "(lat x nl)",
    al_cat("      (= (cb i64) (l.val.bits cv))\n      (= (cn b1) (l.eq cb (i 7)))\n      (br cn rebox back))\n", "    (block rebox ()\n      (= (p ptr) (l.alloc (i 16) (i 4312)))\n      (l.store (type f64) p (i 8) acc)\n", "      (= (bx val) (l.tag p (i 5)))\n      (ret bx))\n    (block back ()\n      (ret cv)))\n")
  ));
}

/// One 3-block `f64` minimum fixture named `name` whose winning edge is the block reference text `win` (the other edge
/// keeps the accumulator and the second value `cv`, entered as the box `b` the accumulator loads) and whose exit block
/// `done` holds the text `exit`.
[[nodiscard]] AlVal xa_air_opt_lv_st_fmm(auto name, auto win, auto exit) {
  return al_cat("  (func ", name, " ((a val ((kind f64-vec))) (n i64) (b val ((kind f64)))) -> (val)\n", "    (attrs (effects read write alloc move hp trap div) loop-opt)\n", "    (block entry ((a val ((kind f64-vec))) (n i64) (b val ((kind f64))))\n", "      (= (b0 f64) (l.load (type f64) b (i 3)))\n", "      (jump (hdr (i 0) b0 b)))\n", "    (block hdr ((i i64) (acc f64) (cv val)) (attrs loop-header)\n", "      (= (c b1) (l.lt i n))\n", "      (br c body done))\n", "    (block body ()\n", "      (= (x f64) (l.loadx (type f64) a i (i 8) (i 11)))\n", "      (= (i2 i64) (l.add i (i 1)))\n", "      (= (lt b1) (l.fcmp (sym olt) x acc))\n", "      (= (nl val) (h.const nil))\n", "      (br lt ", win, " (lat acc cv)))\n", "    (block lat ((m f64) (cc val))\n", "      (jump (hdr i2 m cc)))\n", "    (block done ()\n", exit);
}

/// One `dst[i] = a[i] * k` fixture named `name` (with a spare generic vector `e`): the `body` block text runs after
/// the header guard, block `st` stores and jumps to the latch `lat`, whose back edge is the block reference text
/// `back`.
[[nodiscard]] AlVal xa_air_opt_lv_st_fn(auto name, auto body, auto back) {
  return al_cat("  (func ", name, " ((d val ((kind f64-vec))) (a val ((kind f64-vec))) (e val ((kind vec))) (n i64) (k f64)) -> (val)\n", "    (attrs (effects read write alloc move hp trap div) loop-opt)\n", "    (block entry ((d val ((kind f64-vec))) (a val ((kind f64-vec))) (e val ((kind vec))) (n i64) (k f64))\n", "      (jump (hdr d (i 0))))\n", "    (block hdr ((dv val ((kind f64-vec))) (i i64)) (attrs loop-header)\n", "      (= (c b1) (l.lt i n))\n", "      (br c body done))\n", "    (block body ()\n", body, "    (block st ()\n", "      (= (xa f64) (l.loadx (type f64) a i (i 8) (i 11)))\n", "      (= (xm f64) (l.fmul xa k))\n", "      (l.storex (type f64) dv i (i 8) (i 11) xm)\n", "      (jump (lat dv)))\n", "    (block lat ((mv val ((kind f64-vec))))\n", "      (= (i2 i64) (l.add i (i 1)))\n", "      (jump ", back, "))\n", "    (block done ()\n", "      (ret dv)))\n");
}

/// Carried-`dst` map (a dual-width `f64` map whose stripped form is the 2-lane loop), cold-call map, second-value
/// min/max, and soundness guard checks over the transformed loop self-test module `m`: nil when all pass, else
/// failures.
[[nodiscard]] AlVal xa_air_opt_lv_st_checks(auto m) {
  return xa_air_opt_licm_st_fails(
    al_list(
      xa_air_opt_licm_st_check(
        al_and(
          (xa_air_opt_loop_st_n(m, "lp_fcarry", "v.mul") == int64_t{2}),
          [&]() -> AlVal {
            return xa_air_opt_lv_st_dual_ok(m, "lp_fcarry", int64_t{2}, int64_t{1});
          }
        ),
        "loop-vec-carried-map"
      ),
      xa_air_opt_licm_st_check(
        (xa_air_opt_loop_st_n(m, "lp_fcond", "v.mul") == int64_t{0}),
        "loop-vec-cond-store-kept"
      ),
      xa_air_opt_licm_st_check(
        (xa_air_opt_loop_st_n(m, "lp_fswap", "v.mul") == int64_t{0}),
        "loop-vec-swapped-dst-kept"
      ),
      xa_air_opt_licm_st_check(
        (xa_air_opt_loop_st_n(m, "lp_fslow", "v.mul") == int64_t{0}),
        "loop-vec-cold-call-kept"
      ),
      xa_air_opt_licm_st_check(
        (xa_air_opt_loop_st_n(m, "lp_amin", "v.min") == int64_t{0}),
        "loop-vec-fmm-carry-kept"
      ),
      xa_air_opt_licm_st_check(
        (xa_air_opt_loop_st_n(m, "lp_fcache", "v.min") == int64_t{1}),
        "loop-vec-fmm-cache"
      ),
      xa_air_opt_licm_st_check(xa_air_opt_lv_st_sar_ovf_ok_p(), "loop-sar-u-ovf-kept"),
      xa_air_opt_licm_st_check(xa_air_opt_lv_st_vsum_dom_ok_p(), "vsum-jump-dom-kept")
    ),
    nullptr
  );
}

/// Verify `xa-air-opt-loop-fn` does not BCE-version `(l.sub (l.sar (l.add x 80) 3) base)` where `x + 80` can wrap.
// local
[[nodiscard]] AlVal xa_air_opt_lv_st_sar_ovf_ok_p() {
  const auto s = "(air-module m (func f ((v val ((kind u8-vec))) (i0 val (fix)) (lim val (fix)) (base i64)) -> (i64) (attrs loop-opt) (block entry ((v val ((kind u8-vec))) (i0 val (fix)) (lim val (fix)) (base i64)) (= (ln i64) (l.load (type i64) v (i 3))) (jump hdr i0 (i 0))) (block hdr ((bi val (fix)) (acc i64)) (attrs loop-header) (= (x i64) (l.val.bits bi)) (= (lm i64) (l.val.bits lim)) (= (c b1) (l.lt x lm)) (br c bd done)) (block bd () (= (x1 i64) (l.add x (i 80))) (= (u1 i64) (l.sar x1 (i 3))) (= (idx i64) (l.sub u1 base)) (= (ok b1) (l.ult idx ln)) (br ok rd oob)) (block rd () (= (b i8) (l.loadx (type i8) v idx (i 1) (i 11))) (= (bu i64) (l.zext (type i64) b)) (= (nacc i64) (l.add acc bu)) (= (nx i64) (l.add x (i 8))) (= (nbi val) (l.fix.word nx) (attr tag0 t)) (jump hdr nbi nacc)) (block oob () (attrs cold) (trap (sym bounds))) (block done () (ret acc))))";
  const auto m0 = al_tail(xa_air_parse_mod(al_head(xa_std_parse_lisp(s))));
  const auto f1 = xa_air_opt_loop_fn(al_head(xa_air_mod_funcs(m0)));
  return (xa_air_opt_loop_st_count(
    xa_air_fn_blocks(f1),
    int64_t{0},
    al_len(xa_air_fn_blocks(f1)),
    al_sym("loop-header"),
    int64_t{0}
  ) == int64_t{1});
}

/// Verify `xa-air-opt-licm-vsum-fn` does not clone a `jump` exit block when the post-loop block uses header/exit defs.
// local
[[nodiscard]] AlVal xa_air_opt_lv_st_vsum_dom_ok_p() {
  const auto s = "(air-module m (func f ((v val ((kind u8-vec))) (n i64) (acc0 i64)) -> (i64) (attrs (effects read write alloc move hp trap div) loop-opt) (block entry ((v val ((kind u8-vec))) (n i64) (acc0 i64)) (jump hdr (i 0) acc0)) (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.ge i n)) (br c ex bd)) (block ex () (= (ev i64) (l.add acc (i 7))) (jump after)) (block after () (= (out i64) (l.add ev i)) (ret out)) (block bd () (= (s val) (call.rt (sym rt_b_u8_vec_sum) v)) (= (sw i64) (l.val.bits s)) (= (su i64) (l.sar sw (i 3))) (= (nacc i64) (l.add acc su)) (= (ni i64) (l.add i (i 1))) (jump hdr ni nacc))))";
  const auto m0 = al_tail(xa_air_parse_mod(al_head(xa_std_parse_lisp(s))));
  const auto f0 = al_head(xa_air_mod_funcs(m0));
  const auto f1 = xa_air_opt_licm_vsum_fn(f0);
  const auto m1 = xa_air_mk_mod(
    xa_air_mod_name(m0),
    xa_air_mod_attrs(m0),
    xa_air_mod_data(m0),
    al_list(f1)
  );
  return al_and(al_eq(f1, f0), [&]() -> AlVal { return al_head(xa_air_verify_mod(m1)); });
}

/// Top-level `'u` linear form `(1 nil nil q+c)` for `(l.sar (l.add|l.sub X (8*q)) 3)` or that shift plus/minus a small
/// constant `|c| <= 2^20` (no invariant terms or negative scale, so `0 <= u + q + c < len` guarantees `X + 8*q` never
/// wraps).
[[nodiscard]] AlVal xa_air_opt_loop_idx_sar_u(auto i, auto iv, auto fx) {
  const auto op = xa_air_opt_loop_def_op(i, fx);
  const auto as = xa_air_opt_loop_def_args(i, fx);
  if (!(xa_list_len(as) == int64_t{2})) {
    return nullptr;
  } else if (al_equal(op, "l.sar") && al_equal(xa_air_opt_loop_imm(al_nth(int64_t{1}, as)), int64_t{3})) {
    return xa_air_opt_loop_lin_sar_u(al_nth(int64_t{0}, as), iv, fx);
  } else if (al_equal(op, "l.add") || al_equal(op, "l.sub")) {
    const auto sub_p = al_equal(op, "l.sub");
    const auto a0 = al_nth(int64_t{0}, as);
    const auto a1 = al_nth(int64_t{1}, as);
    const auto k0 = xa_air_opt_loop_imm(a0);
    const auto k1 = xa_air_opt_loop_imm(a1);
    const auto sr = [&]() -> AlVal {
      if (al_is_int(k1) && (k1 >= int64_t{-1048576}) && (k1 <= int64_t{1048576})) {
        return al_cons(a0, al_if(al_truthy(sub_p), [&]() { return (int64_t{0} - k1); }, [&]() { return k1; }));
      } else if ((!al_truthy(sub_p)) &&
        al_is_int(k0) &&
        (k0 >= int64_t{-1048576}) &&
        (k0 <= int64_t{1048576})) {
        return al_cons(a1, k0);
      } else {
        return nullptr;
      }
    }();
    const auto base = al_if(al_is_null(sr), [&]() { return nullptr; }, [&]() { return xa_air_opt_loop_idx_sar_u_base(al_head(sr), iv, fx); });
    if (al_is_null(base)) {
      return nullptr;
    } else {
      return al_list(int64_t{1}, nullptr, nullptr, al_fx_add(al_nth(int64_t{3}, base), al_tail(sr)));
    }
  } else {
    return nullptr;
  }
}

/// Unwrap `(l.sar x 3)` into `xa-air-opt-loop-lin-sar-u`, else nil.
// local
[[nodiscard]] AlVal xa_air_opt_loop_idx_sar_u_base(auto a, auto iv, auto fx) {
  const auto as = xa_air_opt_loop_def_args(a, fx);
  if (al_equal(xa_air_opt_loop_def_op(a, fx), "l.sar") &&
    (xa_list_len(as) == int64_t{2}) &&
    al_equal(xa_air_opt_loop_imm(al_nth(int64_t{1}, as)), int64_t{3})) {
    return xa_air_opt_loop_lin_sar_u(al_nth(int64_t{0}, as), iv, fx);
  } else {
    return nullptr;
  }
}

/// Linear form `(1 nil nil q)` in `'u` for `(l.sar (l.add|l.sub X (8*q)) 3)` over a tagged IV `X` (`|q| <= 2^20`),
/// unifying multi-word byte offsets (`bytes-u32-at s (+ i 4)` first & last-byte checks) into one BCE group.
[[nodiscard]] AlVal xa_air_opt_loop_lin_sar_u(auto x, auto iv, auto fx) {
  const auto op = xa_air_opt_loop_def_op(x, fx);
  const auto as = xa_air_opt_loop_def_args(x, fx);
  const auto sub_p = al_equal(op, "l.sub");
  if (!((al_equal(op, "l.add") || al_truthy(sub_p)) && (xa_list_len(as) == int64_t{2}))) {
    return nullptr;
  } else {
    const auto a0 = al_nth(int64_t{0}, as);
    const auto a1 = al_nth(int64_t{1}, as);
    const auto k0 = xa_air_opt_loop_imm(a0);
    const auto k1 = xa_air_opt_loop_imm(a1);
    const auto pn = al_at_c<1>(iv);
    const auto k = [&]() -> AlVal {
      if (al_is_int(k1) && al_truthy(xa_air_opt_loop_x_p(a0, pn, true, fx))) {
        if (al_truthy(sub_p)) {
          return (int64_t{0} - k1);
        } else {
          return k1;
        }
      } else if ((!al_truthy(sub_p)) && al_is_int(k0) && al_truthy(xa_air_opt_loop_x_p(a1, pn, true, fx))) {
        return k0;
      } else {
        return nullptr;
      }
    }();
    if (al_is_int(k) && ((k & int64_t{7}) == int64_t{0})) {
      const auto q = al_shr(k, int64_t{3});
      if ((q >= int64_t{-1048576}) && (q <= int64_t{1048576})) {
        return al_list(int64_t{1}, nullptr, nullptr, q);
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Collect all single-result `i64` SSA instruction defs across every block in the function (excluding block params).
[[nodiscard]] AlVal xa_air_s3_collect_defs(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto def_m) {
  if (b >= nb) {
    return def_m;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    return xa_air_s3_collect_defs(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_s3_collect_insts(insts, int64_t{0}, al_len(insts), def_m)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_s3_collect_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto def_m) {
  if (i >= n) {
    return def_m;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    return xa_air_s3_collect_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      [&]() -> AlVal {
        if (al_is_pair(ds) &&
          al_is_null(al_tail(ds)) &&
          al_equal(al_str(xa_air_v_dst_type(al_head(ds))), "i64")) {
          return al_put(def_m, xa_air_v_dst_name(al_head(ds)), ins);
        } else {
          return def_m;
        }
      }()
    );
  }
}

/// Bounded 3-round unsigned bit-width propagation over function-wide `def-m` (monotone, no phi cycles).
[[nodiscard]] AlVal xa_air_s3_prop_uw(std::vector<AlVal> blocks, int64_t rounds, auto uw_m, auto valtbl) {
  if (rounds <= int64_t{0}) {
    return uw_m;
  } else {
    return xa_air_s3_prop_uw(
      blocks,
      al_fx_sub(rounds, int64_t{1}),
      xa_air_s3_uw_blks(blocks, int64_t{0}, al_len(blocks), uw_m, valtbl),
      valtbl
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_s3_uw_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto uw_m, auto valtbl) {
  if (b >= nb) {
    return uw_m;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    return xa_air_s3_uw_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_s3_uw_insts(insts, int64_t{0}, al_len(insts), uw_m, valtbl),
      valtbl
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_s3_uw_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto uw_m, auto valtbl) {
  if (i >= n) {
    return uw_m;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    if (al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      al_equal(al_str(xa_air_v_dst_type(al_head(ds))), "i64")) {
      const auto d0 = xa_air_v_dst_name(al_head(ds));
      const auto nw = xa_air_s3_inst_uw(al_str(xa_air_inst_op(ins)), xa_air_inst_args(ins), uw_m, valtbl);
      const auto cur = al_get(uw_m, d0);
      return xa_air_s3_uw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        al_if(((nw >= int64_t{0}) && (nw < int64_t{64}) && (al_is_null(cur) || (nw < cur))), [&]() { return al_put(uw_m, d0, nw); }, [&]() { return uw_m; }),
        valtbl
      );
    } else {
      return xa_air_s3_uw_insts(insts, al_fx_add(i, int64_t{1}), n, uw_m, valtbl);
    }
  }
}

/// True when `op` is a signed/equality 64-bit integer comparison safe for `shl 3` cancellation under `fits60`.
[[nodiscard]] AlVal xa_air_s3_cmp_op_p(auto op) {
  return (al_equal(op, "l.eq") ||
    al_equal(op, "l.ne") ||
    al_equal(op, "l.lt") ||
    al_equal(op, "l.le") ||
    al_equal(op, "l.gt") ||
    al_equal(op, "l.ge"));
}

/// Match `(l.shl x (i 3))` with `fits60(x)` -> `x`, else nil.
[[nodiscard]] AlVal xa_air_s3_shl3_fit(auto v, auto def_m, auto uw_m, auto valtbl) {
  const auto ins = al_get(def_m, v);
  if (al_is_null(ins)) {
    return nullptr;
  } else {
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    if (al_equal(op, "l.shl") &&
      al_is_pair(as) &&
      al_is_pair(al_tail(as)) &&
      al_is_null(al_tail(al_tail(as))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{3}) &&
      al_truthy(xa_air_s3_fits60_p(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), def_m, uw_m, valtbl))) {
      return xa_air_v_op_arg1(al_nth(int64_t{0}, as));
    } else {
      return nullptr;
    }
  }
}

/// Match `(l.and (l.shl x (i 3)) (i M))` (either order) with `M >= 0` and `(M & 7) == 0` -> `(cons x (fxshr M 3))`.
[[nodiscard]] AlVal xa_air_s3_and_shl3(auto v, auto def_m) {
  const auto ins = al_get(def_m, v);
  if (al_is_null(ins)) {
    return nullptr;
  } else {
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    if (!(al_equal(op, "l.and") &&
      al_is_pair(as) &&
      al_is_pair(al_tail(as)) &&
      al_is_null(al_tail(al_tail(as))))) {
      return nullptr;
    } else {
      const auto t0 = xa_air_v_op_tag(al_nth(int64_t{0}, as));
      const auto t1 = xa_air_v_op_tag(al_nth(int64_t{1}, as));
      const auto vp = [&]() -> AlVal {
        if (al_eq(t0, al_sym("var")) && al_eq(t1, al_sym("imm-i"))) {
          return al_cons(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), xa_air_v_op_arg1(al_nth(int64_t{1}, as)));
        } else if (al_eq(t1, al_sym("var")) && al_eq(t0, al_sym("imm-i"))) {
          return al_cons(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), xa_air_v_op_arg1(al_nth(int64_t{0}, as)));
        } else {
          return nullptr;
        }
      }();
      if (al_is_null(vp)) {
        return nullptr;
      } else {
        const auto m = al_tail(vp);
        const auto sins = al_get(def_m, al_head(vp));
        if (al_truthy(xa_air_s3_fixnum_p(m)) &&
          (m >= int64_t{0}) &&
          ((m & int64_t{7}) == int64_t{0}) &&
          (!al_is_null(sins)) &&
          al_equal(al_str(xa_air_inst_op(sins)), "l.shl") &&
          al_truthy([&]() -> AlVal {
            const auto sas = xa_air_inst_args(sins);
            return (al_is_pair(sas) &&
              al_is_pair(al_tail(sas)) &&
              al_is_null(al_tail(al_tail(sas))) &&
              al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, sas)), al_sym("var")) &&
              al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, sas)), al_sym("imm-i")) &&
              al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, sas)), int64_t{3}));
          }())) {
          return al_cons(xa_air_v_op_arg1(al_nth(int64_t{0}, xa_air_inst_args(sins))), al_shr(m, int64_t{3}));
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Peel up to `d` invariant `l.add` addends and optional +1 lane step from `idx` down to the IV: `(invs . delta)` or nil.
[[nodiscard]] AlVal xa_air_opt_lv_fr_peel_idx(auto idx, auto iv, auto lp, auto fx, auto invs, int64_t delta, int64_t d) {
  const auto pn = al_at_c<1>(iv);
  const auto pval = al_at_c<2>(iv);
  const auto unit = (al_truthy(pval) ? int64_t{8} : int64_t{1});
  if ((al_truthy(pval) && al_truthy(xa_air_opt_loop_x_p(idx, pn, true, fx))) ||
    ((!al_truthy(pval)) && al_truthy(xa_air_opt_loop_u_p(idx, pn, nullptr, fx)))) {
    if ((delta == int64_t{0}) || (delta == int64_t{1})) {
      return al_cons(al_reverse(invs), delta);
    } else {
      return nullptr;
    }
  } else if (d <= int64_t{0}) {
    return nullptr;
  } else if (al_equal(xa_air_opt_loop_def_op(idx, fx), "l.add") &&
    (xa_list_len(xa_air_opt_loop_def_args(idx, fx)) == int64_t{2})) {
    const auto as = xa_air_opt_loop_def_args(idx, fx);
    const auto a0 = al_nth(int64_t{0}, as);
    const auto a1 = al_nth(int64_t{1}, as);
    const auto k0 = xa_air_opt_loop_imm(a0);
    const auto k1 = xa_air_opt_loop_imm(a1);
    if (al_equal(k1, unit)) {
      return xa_air_opt_lv_fr_peel_idx(
        a0,
        iv,
        lp,
        fx,
        invs,
        al_fx_add(delta, int64_t{1}),
        al_fx_sub(d, int64_t{1})
      );
    } else if (al_equal(k0, unit)) {
      return xa_air_opt_lv_fr_peel_idx(
        a1,
        iv,
        lp,
        fx,
        invs,
        al_fx_add(delta, int64_t{1}),
        al_fx_sub(d, int64_t{1})
      );
    } else if (al_truthy(xa_air_opt_loop_inv_i64_p(a1, lp, fx))) {
      return xa_air_opt_lv_fr_peel_idx(
        a0,
        iv,
        lp,
        fx,
        al_cons(a1, invs),
        delta,
        al_fx_sub(d, int64_t{1})
      );
    } else if (al_truthy(xa_air_opt_loop_inv_i64_p(a0, lp, fx))) {
      return xa_air_opt_lv_fr_peel_idx(
        a1,
        iv,
        lp,
        fx,
        al_cons(a0, invs),
        delta,
        al_fx_sub(d, int64_t{1})
      );
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Match `(l.loadx (type f64) base idx sc 11|19)` from invariant `f64-vec`: `(list base invs delta)` or nil.
[[nodiscard]] AlVal xa_air_opt_lv_fr_ld(auto op, auto lp, auto iv, auto fx) {
  const auto ins = al_if(al_truthy(xa_air_opt_licm_var_p(op)), [&]() { return xa_air_opt_loop_def(al_nth(int64_t{1}, op), fx); }, [&]() { return nullptr; });
  const auto as = al_if(((!al_is_null(ins)) && al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.loadx")), [&]() { return xa_air_inst_args(ins); }, [&]() { return nullptr; });
  const auto sc = al_if((xa_list_len(as) == int64_t{5}), [&]() { return xa_air_opt_loop_imm(al_nth(int64_t{3}, as)); }, [&]() { return nullptr; });
  const auto disp = al_if((xa_list_len(as) == int64_t{5}), [&]() { return xa_air_opt_loop_imm(al_nth(int64_t{4}, as)); }, [&]() { return nullptr; });
  const auto want_sc = (al_truthy(al_at_c<2>(iv)) ? int64_t{1} : int64_t{8});
  const auto d0 = [&]() -> AlVal {
    if (al_equal(disp, int64_t{11})) {
      return int64_t{0};
    } else if (al_equal(disp, int64_t{19})) {
      return int64_t{1};
    } else {
      return int64_t{-1};
    }
  }();
  if ((d0 >= int64_t{0}) &&
    al_equal(sc, want_sc) &&
    al_is_pair(al_nth(int64_t{0}, as)) &&
    al_eq(al_head(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
    al_equal(al_str(al_nth(int64_t{1}, al_nth(int64_t{0}, as))), "f64") &&
    al_truthy(xa_air_opt_licm_var_p(al_nth(int64_t{1}, as))) &&
    al_truthy(xa_air_opt_loop_kind_p(
      xa_air_opt_licm_facts_of(al_nth(int64_t{1}, al_nth(int64_t{1}, as)), al_at_c<2>(fx)),
      "f64-vec"
    )) &&
    al_truthy(xa_air_opt_loop_inv_p(al_nth(int64_t{1}, as), lp, fx))) {
    const auto p = xa_air_opt_lv_fr_peel_idx(al_nth(int64_t{2}, as), iv, lp, fx, nullptr, d0, int64_t{4});
    if (al_is_null(p)) {
      return nullptr;
    } else {
      return al_list(al_nth(int64_t{1}, as), al_head(p), al_tail(p));
    }
  } else {
    return nullptr;
  }
}

/// Match a pure `f64` per-lane expression tree at lane `delta` (depth <= 6): `'ld`, `'sc`, `'un`, `'bin`, or `'fma`.
[[nodiscard]] AlVal xa_air_opt_lv_fr_tree(auto op, int64_t delta, auto lp, auto iv, auto fx, int64_t d) {
  if ((d > int64_t{6}) ||
    (!al_truthy(xa_air_opt_licm_var_p(op))) ||
    (!(al_equal(xa_air_opt_licm_type_of(al_nth(int64_t{1}, op), al_at_c<2>(fx)), "f64")))) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto ld = xa_air_opt_lv_fr_ld(op, lp, iv, fx);
    return ((!al_is_null(ld)) && (al_nth(int64_t{2}, ld) == delta));
  }())) {
    const auto ld = xa_air_opt_lv_fr_ld(op, lp, iv, fx);
    return al_list(al_sym("ld"), al_nth(int64_t{0}, ld), al_nth(int64_t{1}, ld));
  } else if (al_truthy(xa_air_opt_loop_inv_p(op, lp, fx)) ||
    (al_equal(xa_air_opt_loop_def_op(op, fx), "l.bitcast") &&
      (xa_list_len(xa_air_opt_loop_def_args(op, fx)) == int64_t{2}) &&
      al_is_int(xa_air_opt_loop_imm(al_nth(int64_t{1}, xa_air_opt_loop_def_args(op, fx)))))) {
    return al_list(al_sym("sc"), op);
  } else {
    return xa_air_opt_lv_fr_tree_op(op, delta, lp, iv, fx, d);
  }
}

/// Arithmetic node case of `xa-air-opt-lv-fr-tree` (mutual helper, zero non-tail self-recursion).
[[nodiscard]] AlVal xa_air_opt_lv_fr_tree_op(auto op, int64_t delta, auto lp, auto iv, auto fx, int64_t d) {
  const auto iop = xa_air_opt_loop_def_op(op, fx);
  const auto as = xa_air_opt_loop_def_args(op, fx);
  const auto vop = xa_air_opt_lv_map_vop(iop, "f64");
  const auto site = xa_air_opt_licm_site(al_nth(int64_t{1}, op), al_at_c<2>(fx), al_at_c<0>(fx));
  if (al_is_null(vop) ||
    al_equal(vop, "v.min") ||
    al_equal(vop, "v.max") ||
    al_is_null(site) ||
    (!(al_has(al_at_c<1>(lp), al_nth(int64_t{0}, site))))) {
    return nullptr;
  } else if (al_equal(vop, "v.sqrt") && (xa_list_len(as) == int64_t{1})) {
    const auto tx = xa_air_opt_lv_fr_tree(
      al_nth(int64_t{0}, as),
      delta,
      lp,
      iv,
      fx,
      al_fx_add(d, int64_t{1})
    );
    if (al_truthy(tx)) {
      return al_list(al_sym("un"), vop, tx);
    } else {
      return nullptr;
    }
  } else if (al_equal(vop, "v.fma") && (xa_list_len(as) == int64_t{3})) {
    const auto tx = xa_air_opt_lv_fr_tree(
      al_nth(int64_t{0}, as),
      delta,
      lp,
      iv,
      fx,
      al_fx_add(d, int64_t{1})
    );
    const auto ty = [&]() -> AlVal {
      if (al_truthy(tx)) {
        return xa_air_opt_lv_fr_tree(
          al_nth(int64_t{1}, as),
          delta,
          lp,
          iv,
          fx,
          al_fx_add(d, int64_t{1})
        );
      } else {
        return nullptr;
      }
    }();
    const auto tz = [&]() -> AlVal {
      if (al_truthy(ty)) {
        return xa_air_opt_lv_fr_tree(
          al_nth(int64_t{2}, as),
          delta,
          lp,
          iv,
          fx,
          al_fx_add(d, int64_t{1})
        );
      } else {
        return nullptr;
      }
    }();
    if (al_truthy(tz)) {
      return al_list(al_sym("fma"), tx, ty, tz);
    } else {
      return nullptr;
    }
  } else if (xa_list_len(as) == int64_t{2}) {
    const auto tx = xa_air_opt_lv_fr_tree(
      al_nth(int64_t{0}, as),
      delta,
      lp,
      iv,
      fx,
      al_fx_add(d, int64_t{1})
    );
    const auto ty = [&]() -> AlVal {
      if (al_truthy(tx)) {
        return xa_air_opt_lv_fr_tree(
          al_nth(int64_t{1}, as),
          delta,
          lp,
          iv,
          fx,
          al_fx_add(d, int64_t{1})
        );
      } else {
        return nullptr;
      }
    }();
    if (al_truthy(ty)) {
      return al_list(al_sym("bin"), vop, tx, ty);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Collect `(list lds scs has-ld nops)` from tree worklist `wl` (deduplicated).
[[nodiscard]] AlVal xa_air_opt_lv_fr_scan(auto wl, auto lds, auto scs, auto has_ld, int64_t nops) {
  if (al_is_null(wl)) {
    return al_list(lds, scs, has_ld, nops);
  } else {
    const auto nd = al_head(wl);
    const auto tg = al_if(al_is_pair(nd), [&]() { return al_head(nd); }, [&]() { return nullptr; });
    if (al_eq(tg, al_sym("ld"))) {
      const auto lk = al_cons(al_nth(int64_t{1}, nd), al_nth(int64_t{2}, nd));
      return xa_air_opt_lv_fr_scan(
        al_tail(wl),
        al_if(al_truthy(xa_air_opt_lv_mem_op_p(lk, lds)), [&]() { return lds; }, [&]() { return al_cons(lk, lds); }),
        scs,
        true,
        nops
      );
    } else if (al_eq(tg, al_sym("sc"))) {
      const auto s = al_nth(int64_t{1}, nd);
      return xa_air_opt_lv_fr_scan(
        al_tail(wl),
        lds,
        al_if(al_truthy(xa_air_opt_lv_mem_op_p(s, scs)), [&]() { return scs; }, [&]() { return al_cons(s, scs); }),
        has_ld,
        nops
      );
    } else if (al_eq(tg, al_sym("un"))) {
      return xa_air_opt_lv_fr_scan(
        al_cons(al_nth(int64_t{2}, nd), al_tail(wl)),
        lds,
        scs,
        has_ld,
        al_fx_add(nops, int64_t{1})
      );
    } else if (al_eq(tg, al_sym("bin"))) {
      return xa_air_opt_lv_fr_scan(
        al_cons(al_nth(int64_t{2}, nd), al_cons(al_nth(int64_t{3}, nd), al_tail(wl))),
        lds,
        scs,
        has_ld,
        al_fx_add(nops, int64_t{1})
      );
    } else if (al_eq(tg, al_sym("fma"))) {
      return xa_air_opt_lv_fr_scan(
        al_cons(al_nth(int64_t{1}, nd), al_cons(al_nth(int64_t{2}, nd), al_cons(al_nth(int64_t{3}, nd), al_tail(wl)))),
        lds,
        scs,
        has_ld,
        al_fx_add(nops, int64_t{1})
      );
    } else {
      return xa_air_opt_lv_fr_scan(al_tail(wl), lds, scs, has_ld, nops);
    }
  }
}

/// True when latch arg `la` unconditionally resets cache param `cnm` to `nil` and `cnm` has no in-loop uses (2 exit uses).
[[nodiscard]] AlVal xa_air_opt_lv_fr_cache_la_ok_p(auto la, auto cnm, auto fx) {
  const auto blocks = al_at_c<0>(fx);
  return (al_equal(xa_air_opt_loop_def_op(la, fx), "h.const") &&
    al_equal(xa_air_opt_loop_def_args(la, fx), al_list(al_list(al_sym("imm-nil")))) &&
    (xa_air_opt_lv_var_uses(
      blocks,
      int64_t{0},
      al_len(blocks),
      al_list(al_sym("var"), cnm),
      int64_t{0}
    ) == int64_t{2}));
}

/// Classify header params `hps[k..]`: returns `(accs . cidxs)` when every param is IV, invariant, proven cache, or `f64` acc.
[[nodiscard]] AlVal xa_air_opt_lv_fr_params(auto hps, int64_t k, auto iv, auto lp, auto cmap, auto fx, auto accs, auto cidxs) {
  if (al_is_null(hps)) {
    return al_cons(al_reverse(accs), al_reverse(cidxs));
  } else {
    const auto p = al_head(hps);
    const auto pn = al_nth(int64_t{0}, p);
    const auto la = al_nth(k, al_at_c<6>(lp));
    if ((k == al_at_c<0>(iv)) || al_equal(la, al_list(al_sym("var"), pn))) {
      return xa_air_opt_lv_fr_params(
        al_tail(hps),
        al_fx_add(k, int64_t{1}),
        iv,
        lp,
        cmap,
        fx,
        accs,
        cidxs
      );
    } else if (al_has(cmap, k) && al_truthy(xa_air_opt_lv_fr_cache_la_ok_p(la, pn, fx))) {
      return xa_air_opt_lv_fr_params(
        al_tail(hps),
        al_fx_add(k, int64_t{1}),
        iv,
        lp,
        cmap,
        fx,
        accs,
        al_cons(k, cidxs)
      );
    } else if (al_equal(al_nth(int64_t{1}, p), "f64")) {
      return xa_air_opt_lv_fr_params(
        al_tail(hps),
        al_fx_add(k, int64_t{1}),
        iv,
        lp,
        cmap,
        fx,
        al_cons(k, accs),
        cidxs
      );
    } else {
      return nullptr;
    }
  }
}

/// Match Mode A update of `f64` acc `(k, pn)` at lane `delta`: `('ufma tx ty)` or `('ubin vop af t)` or nil.
[[nodiscard]] AlVal xa_air_opt_lv_fr_upd_a(auto la, auto pn, int64_t delta, auto lp, auto iv, auto fx) {
  const auto op = xa_air_opt_loop_def_op(la, fx);
  const auto as = xa_air_opt_loop_def_args(la, fx);
  const auto av = al_list(al_sym("var"), pn);
  if (al_equal(op, "l.fma") &&
    (xa_list_len(as) == int64_t{3}) &&
    al_equal(al_nth(int64_t{2}, as), av)) {
    const auto tx = xa_air_opt_lv_fr_tree(al_nth(int64_t{0}, as), delta, lp, iv, fx, int64_t{0});
    const auto ty = al_if(al_truthy(tx), [&]() { return xa_air_opt_lv_fr_tree(al_nth(int64_t{1}, as), delta, lp, iv, fx, int64_t{0}); }, [&]() { return nullptr; });
    if (al_truthy(tx) &&
      al_truthy(ty) &&
      al_truthy(al_nth(int64_t{2}, xa_air_opt_lv_fr_scan(al_list(tx, ty), nullptr, nullptr, nullptr, int64_t{0})))) {
      return al_list(al_sym("ufma"), tx, ty);
    } else {
      return nullptr;
    }
  } else if ((xa_list_len(as) == int64_t{2}) &&
    (al_equal(op, "l.fadd") || al_equal(op, "l.fsub") || al_equal(op, "l.fmul"))) {
    const auto vop = xa_air_opt_lv_map_vop(op, "f64");
    const auto af = al_equal(al_nth(int64_t{0}, as), av);
    const auto bs = al_equal(al_nth(int64_t{1}, as), av);
    const auto t0 = [&]() -> AlVal {
      if (al_truthy(af) && (!al_truthy(bs))) {
        return xa_air_opt_lv_fr_tree(al_nth(int64_t{1}, as), delta, lp, iv, fx, int64_t{0});
      } else if (al_truthy(bs) && (!al_truthy(af))) {
        return xa_air_opt_lv_fr_tree(al_nth(int64_t{0}, as), delta, lp, iv, fx, int64_t{0});
      } else {
        return nullptr;
      }
    }();
    if (al_truthy(t0) &&
      al_truthy(al_nth(int64_t{2}, xa_air_opt_lv_fr_scan(al_list(t0), nullptr, nullptr, nullptr, int64_t{0})))) {
      return al_list(al_sym("ubin"), vop, af, t0);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Partition `accs` into `(d0-list . d1-list)` of `(k . upd)` for Mode A, or nil.
[[nodiscard]] AlVal xa_air_opt_lv_fr_split_a(auto accs, auto hps, auto lp, auto iv, auto fx, auto d0, auto d1) {
  if (al_is_null(accs)) {
    return al_cons(al_reverse(d0), al_reverse(d1));
  } else {
    const auto k = al_head(accs);
    const auto pn = al_nth(int64_t{0}, al_nth(k, hps));
    const auto la = al_nth(k, al_at_c<6>(lp));
    const auto u0 = xa_air_opt_lv_fr_upd_a(la, pn, int64_t{0}, lp, iv, fx);
    const auto u1 = al_if(al_truthy(u0), [&]() { return nullptr; }, [&]() { return xa_air_opt_lv_fr_upd_a(la, pn, int64_t{1}, lp, iv, fx); });
    if (!al_is_null(u0)) {
      return xa_air_opt_lv_fr_split_a(
        al_tail(accs),
        hps,
        lp,
        iv,
        fx,
        al_cons(al_cons(k, u0), d0),
        d1
      );
    } else if (!al_is_null(u1)) {
      return xa_air_opt_lv_fr_split_a(
        al_tail(accs),
        hps,
        lp,
        iv,
        fx,
        d0,
        al_cons(al_cons(k, u1), d1)
      );
    } else {
      return nullptr;
    }
  }
}

/// Pair every `(k0 . upd)` in `d0` with an unused matching `(k1 . upd)` in `d1`: list of `(list k0 k1 upd)` or nil.
[[nodiscard]] AlVal xa_air_opt_lv_fr_pair_a(auto d0, auto d1, auto used, auto acc) {
  if (al_is_null(d0)) {
    if (al_len(used) == xa_list_len(d1)) {
      return al_reverse(acc);
    } else {
      return nullptr;
    }
  } else {
    const auto m = xa_air_opt_lv_fr_find_a(al_tail(al_head(d0)), d1, used);
    if (al_is_null(m)) {
      return nullptr;
    } else {
      return xa_air_opt_lv_fr_pair_a(
        al_tail(d0),
        d1,
        al_put(used, m, true),
        al_cons(al_list(al_head(al_head(d0)), m, al_tail(al_head(d0))), acc)
      );
    }
  }
}

/// Find first unused `(k1 . u1)` in `d1` with `u1 == want`, returning `k1` or nil.
[[nodiscard]] AlVal xa_air_opt_lv_fr_find_a(auto want, auto d1, auto used) {
  if (al_is_null(d1)) {
    return nullptr;
  } else if ((!(al_has(used, al_head(al_head(d1))))) && al_equal(al_tail(al_head(d1)), want)) {
    return al_head(al_head(d1));
  } else {
    return xa_air_opt_lv_fr_find_a(want, al_tail(d1), used);
  }
}

/// Match Mode B updates for `accs` (`step = 1`, `2..4` accs): list of `(list k sop af tree)` or nil.
[[nodiscard]] AlVal xa_air_opt_lv_fr_match_b(auto accs, auto hps, auto lp, auto iv, auto fx, auto out) {
  if (al_is_null(accs)) {
    return al_reverse(out);
  } else {
    const auto k = al_head(accs);
    const auto pn = al_nth(int64_t{0}, al_nth(k, hps));
    const auto av = al_list(al_sym("var"), pn);
    const auto la = al_nth(k, al_at_c<6>(lp));
    const auto op = xa_air_opt_loop_def_op(la, fx);
    const auto as = xa_air_opt_loop_def_args(la, fx);
    const auto ok = ((xa_list_len(as) == int64_t{2}) && (al_equal(op, "l.fadd") || al_equal(op, "l.fsub")));
    const auto af = al_and(ok, [&]() -> AlVal { return al_equal(al_nth(int64_t{0}, as), av); });
    const auto bs = al_and(
      ok,
      [&]() -> AlVal {
        return (al_equal(op, "l.fadd") && al_equal(al_nth(int64_t{1}, as), av));
      }
    );
    const auto t0 = [&]() -> AlVal {
      if (al_truthy(af) && (!al_truthy(bs))) {
        return xa_air_opt_lv_fr_tree(al_nth(int64_t{1}, as), int64_t{0}, lp, iv, fx, int64_t{0});
      } else if (al_truthy(bs) && (!al_truthy(af))) {
        return xa_air_opt_lv_fr_tree(al_nth(int64_t{0}, as), int64_t{0}, lp, iv, fx, int64_t{0});
      } else {
        return nullptr;
      }
    }();
    if (al_truthy(t0) &&
      al_truthy(al_nth(int64_t{2}, xa_air_opt_lv_fr_scan(al_list(t0), nullptr, nullptr, nullptr, int64_t{0})))) {
      return xa_air_opt_lv_fr_match_b(
        al_tail(accs),
        hps,
        lp,
        iv,
        fx,
        al_cons(al_list(k, op, af, t0), out)
      );
    } else {
      return nullptr;
    }
  }
}

