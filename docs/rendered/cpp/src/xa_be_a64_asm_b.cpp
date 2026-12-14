// [Alien pure view (cpp) | 115 fns, 0 structs | 0 effectful]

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
template <typename A, typename B> inline auto al_shl(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) << (static_cast<uint64_t>(static_cast<int64_t>(b)) & 63ULL));
  } else { (void)a; (void)b; return AlVal{}; }
}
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
template <typename T> inline bool al_is_map(const T& x) {
  if constexpr (requires { typename std::decay_t<T>::mapped_type; }) { (void)x; return true; }
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_map(*x);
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

[[nodiscard]] AlVal xa_be_a64_peep_branch_select(auto br, auto rest, auto tgt);
[[nodiscard]] AlVal xa_be_a64_peep_x16_dead_tail_p(auto xs, auto x16_ok_p, auto fuel);
[[nodiscard]] AlVal xa_be_a64_peep_skip_lbls(auto xs);
[[nodiscard]] AlVal xa_be_a64_peep_run_r6_g2(auto cfg, auto safe_slot_min, auto fpd_env, auto copy_m, auto and_m, auto ext_m, auto kt, auto cmp_sig, auto mvclr_p, auto edge_m, auto acc, auto ins, auto r1, auto op, auto slot_m, auto qslot_m, auto fpd1);
[[nodiscard]] AlVal xa_be_a64_peep_run_r6_g3(auto cfg, auto safe_slot_min, auto fpd_env, auto copy_m, auto and_m, auto ext_m, auto kt, auto cmp_sig, auto mvclr_p, auto edge_m, auto acc, auto ins, auto r1, auto op, auto slot_m, auto qslot_m, auto fpd1);
[[nodiscard]] AlVal xa_be_a64_peep_run_r6_g4(auto cfg, auto safe_slot_min, auto fpd_env, auto copy_m, auto and_m, auto ext_m, auto kt, auto cmp_sig, auto mvclr_p, auto edge_m, auto acc, auto ins, auto r1, auto op, auto slot_m, auto qslot_m, auto fpd1);
[[nodiscard]] AlVal xa_be_a64_peep_run_r6_g5(auto cfg, auto safe_slot_min, auto fpd_env, auto copy_m, auto and_m, auto ext_m, auto kt, auto cmp_sig, auto mvclr_p, auto edge_m, auto acc, auto ins, auto r1, auto op, auto slot_m, auto qslot_m, auto fpd1);
[[nodiscard]] AlVal xa_be_a64_peep_run_r6_g6(auto cfg, auto safe_slot_min, auto fpd_env, auto copy_m, auto and_m, auto ext_m, auto kt, auto cmp_sig, auto mvclr_p, auto edge_m, auto acc, auto ins, auto r1, auto op, auto slot_m, auto qslot_m, auto fpd1);
[[nodiscard]] AlVal xa_be_a64_peep_run_r6_g7(auto cfg, auto safe_slot_min, auto fpd_env, auto copy_m, auto and_m, auto ext_m, auto kt, auto cmp_sig, auto mvclr_p, auto edge_m, auto acc, auto ins, auto r1, auto op, auto slot_m, auto qslot_m, auto fpd1);
[[nodiscard]] AlVal xa_be_a64_str_pfx_p(auto s, auto pfx);
[[nodiscard]] AlVal xa_be_a64_peep_aligned8_lbl_p(auto lbl);
[[nodiscard]] AlVal xa_be_a64_peep_noreturn_trap_p(auto lbl);
[[nodiscard]] AlVal xa_be_a64_post_loop_ins_masks(auto insns, auto touch, auto write);

/// Test whether static data label `lbl` names an immutable startup-initialized `.data` constant safe to read speculatively.
// local
[[nodiscard]] AlVal xa_be_a64_peep_const_data_lbl_p(auto lbl) {
  return al_and(
    al_is_str(lbl),
    [&]() -> AlVal {
      return al_or(
        al_equal(lbl, "rt_val_t"),
        [&]() -> AlVal {
          return al_or(
            al_equal(lbl, "rt_val_empty_str"),
            [&]() -> AlVal {
              return al_or(
                al_and(
                  (al_len(lbl) >= int64_t{5}),
                  [&]() -> AlVal {
                    return [&]() -> AlVal {
                      const auto p5 = al_sub(lbl, int64_t{0}, int64_t{5});
                      return (al_equal(p5, "xsym_") || al_equal(p5, "xstr_") || al_equal(p5, "xbig_"));
                    }();
                  }
                ),
                [&]() -> AlVal {
                  return ((al_len(lbl) >= int64_t{3}) && al_equal(al_sub(lbl, int64_t{0}, int64_t{3}), "xq_"));
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Return the destination GPR `d` (`0..28`, `d != 16`) if `ins` is a pure non-faulting non-flag-setting op reading no `x16`, else `-1`.
// local
[[nodiscard]] AlVal xa_be_a64_peep_csel_op_dst(auto ins) {
  const auto op = al_head(ins);
  const auto d = al_nth(int64_t{1}, ins);
  if (!(al_is_int(d) && (d >= int64_t{0}) && (d <= int64_t{28}) && (!(d == int64_t{16})))) {
    return int64_t{-1};
  } else {
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("movn")) || al_equal(xar_case_k, al_sym("adr-lbl")) || al_equal(xar_case_k, al_sym("adr-lbl-add"))) {
      return d;
    } else if (al_equal(xar_case_k, al_sym("adr-ldr-x"))) {
      if (al_truthy(xa_be_a64_peep_const_data_lbl_p(al_nth(int64_t{2}, ins)))) {
        return d;
      } else {
        return int64_t{-1};
      }
    } else if (al_equal(xar_case_k, al_sym("mov-rr")) || al_equal(xar_case_k, al_sym("neg-r")) || al_equal(xar_case_k, al_sym("mvn-r")) || al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("add-i12")) || al_equal(xar_case_k, al_sym("sub-i12")) || al_equal(xar_case_k, al_sym("and-bm")) || al_equal(xar_case_k, al_sym("orr-bm")) || al_equal(xar_case_k, al_sym("eor-bm")) || al_equal(xar_case_k, al_sym("ubfm")) || al_equal(xar_case_k, al_sym("sbfm"))) {
      const auto s = al_nth(int64_t{2}, ins);
      if ((s >= int64_t{0}) && (s < int64_t{31}) && (!(s == int64_t{16}))) {
        return d;
      } else {
        return int64_t{-1};
      }
    } else if (al_equal(xar_case_k, al_sym("add-r")) || al_equal(xar_case_k, al_sym("sub-r")) || al_equal(xar_case_k, al_sym("and-r")) || al_equal(xar_case_k, al_sym("orr-r")) || al_equal(xar_case_k, al_sym("eor-r")) || al_equal(xar_case_k, al_sym("bic-r")) || al_equal(xar_case_k, al_sym("orn-r")) || al_equal(xar_case_k, al_sym("mul")) || al_equal(xar_case_k, al_sym("add-r-lsl")) || al_equal(xar_case_k, al_sym("add-r-lsr")) || al_equal(xar_case_k, al_sym("add-r-asr")) || al_equal(xar_case_k, al_sym("sub-r-lsl")) || al_equal(xar_case_k, al_sym("sub-r-lsr")) || al_equal(xar_case_k, al_sym("sub-r-asr")) || al_equal(xar_case_k, al_sym("and-r-lsl")) || al_equal(xar_case_k, al_sym("and-r-lsr")) || al_equal(xar_case_k, al_sym("and-r-asr")) || al_equal(xar_case_k, al_sym("orr-r-lsl")) || al_equal(xar_case_k, al_sym("orr-r-lsr")) || al_equal(xar_case_k, al_sym("orr-r-asr")) || al_equal(xar_case_k, al_sym("eor-r-lsl")) || al_equal(xar_case_k, al_sym("eor-r-lsr")) || al_equal(xar_case_k, al_sym("eor-r-asr"))) {
      const auto a = al_nth(int64_t{2}, ins);
      const auto b = al_nth(int64_t{3}, ins);
      if ((a >= int64_t{0}) &&
        (a < int64_t{31}) &&
        (!(a == int64_t{16})) &&
        (b >= int64_t{0}) &&
        (b < int64_t{31}) &&
        (!(b == int64_t{16}))) {
        return d;
      } else {
        return int64_t{-1};
      }
    } else {
      return int64_t{-1};
    }
  }
}

/// Classify a pure `csel` diamond arm as `'zero`, `'one`, `'neg1`, `(cons 'reg s)`, or `'op`.
// local
[[nodiscard]] AlVal xa_be_a64_peep_csel_kind(auto ins) {
  const auto op = al_head(ins);
  if (al_eq(op, al_sym("movz")) &&
    (al_nth(int64_t{3}, ins) == int64_t{0}) &&
    (al_nth(int64_t{2}, ins) == int64_t{0})) {
    return al_sym("zero");
  } else if (al_eq(op, al_sym("movz")) &&
    (al_nth(int64_t{3}, ins) == int64_t{0}) &&
    (al_nth(int64_t{2}, ins) == int64_t{1})) {
    return al_sym("one");
  } else if (al_eq(op, al_sym("movn")) &&
    (al_nth(int64_t{3}, ins) == int64_t{0}) &&
    (al_nth(int64_t{2}, ins) == int64_t{0})) {
    return al_sym("neg1");
  } else if (al_eq(op, al_sym("mov-rr"))) {
    return al_cons(al_sym("reg"), al_nth(int64_t{2}, ins));
  } else {
    return al_sym("op");
  }
}

/// Rewrite the destination GPR of a `csel-op-dst`-verified instruction to `nd` (`16`).
// local
[[nodiscard]] AlVal xa_be_a64_peep_csel_retgt(auto ins, auto nd) {
  return al_cons(al_head(ins), al_cons(nd, al_tail(al_tail(ins))));
}

/// Decode signed 16-bit immediate from `(movz/movn _ imm 0)`, or nil.
// local
[[nodiscard]] AlVal xa_be_a64_peep_movw0_val(auto ins) {
  const auto op = al_head(ins);
  if (al_eq(op, al_sym("movz")) && (al_nth(int64_t{3}, ins) == int64_t{0})) {
    return al_nth(int64_t{2}, ins);
  } else if (al_eq(op, al_sym("movn")) && (al_nth(int64_t{3}, ins) == int64_t{0})) {
    return al_fx_sub(int64_t{-1}, al_nth(int64_t{2}, ins));
  } else {
    return nullptr;
  }
}

/// Build a branchless `csel`/`csinc`/`csinv`/`csneg`/`cset` sequence computing `ins-t` when `cc` holds else `ins-f` into `d`, or nil.
// local
[[nodiscard]] AlVal xa_be_a64_peep_csel_pair(auto d, auto ins_t, auto ins_f, auto cc, auto x16_dead) {
  const auto kt = xa_be_a64_peep_csel_kind(ins_t);
  const auto kf = xa_be_a64_peep_csel_kind(ins_f);
  const auto inv = xa_be_a64_invert_cc(cc);
  if (al_is_null(inv)) {
    return nullptr;
  } else if (al_equal(ins_t, ins_f)) {
    return al_list(ins_t);
  } else if (al_eq(kt, al_sym("one")) && al_eq(kf, al_sym("zero"))) {
    return al_list(al_list(al_sym("cset"), d, cc));
  } else if (al_eq(kt, al_sym("zero")) && al_eq(kf, al_sym("one"))) {
    return al_list(al_list(al_sym("cset"), d, inv));
  } else if (al_eq(kt, al_sym("neg1")) && al_eq(kf, al_sym("zero"))) {
    return al_list(al_list(al_sym("csinv"), d, int64_t{31}, int64_t{31}, inv));
  } else if (al_eq(kt, al_sym("zero")) && al_eq(kf, al_sym("neg1"))) {
    return al_list(al_list(al_sym("csinv"), d, int64_t{31}, int64_t{31}, cc));
  } else if (al_is_pair(kt) && al_is_pair(kf)) {
    return al_list(al_list(al_sym("csel"), d, al_tail(kt), al_tail(kf), cc));
  } else if (al_is_pair(kt) && al_eq(kf, al_sym("zero"))) {
    return al_list(al_list(al_sym("csel"), d, al_tail(kt), int64_t{31}, cc));
  } else if (al_eq(kt, al_sym("zero")) && al_is_pair(kf)) {
    return al_list(al_list(al_sym("csel"), d, int64_t{31}, al_tail(kf), cc));
  } else if (al_is_pair(kt) && al_eq(kf, al_sym("one"))) {
    return al_list(al_list(al_sym("csinc"), d, al_tail(kt), int64_t{31}, cc));
  } else if (al_eq(kt, al_sym("one")) && al_is_pair(kf)) {
    return al_list(al_list(al_sym("csinc"), d, al_tail(kf), int64_t{31}, inv));
  } else if (al_is_pair(kt) && al_eq(kf, al_sym("neg1"))) {
    return al_list(al_list(al_sym("csinv"), d, al_tail(kt), int64_t{31}, cc));
  } else if (al_eq(kt, al_sym("neg1")) && al_is_pair(kf)) {
    return al_list(al_list(al_sym("csinv"), d, al_tail(kf), int64_t{31}, inv));
  } else if (al_eq(kf, al_sym("zero"))) {
    return al_list(ins_t, al_list(al_sym("csel"), d, d, int64_t{31}, cc));
  } else if (al_eq(kt, al_sym("zero"))) {
    return al_list(ins_f, al_list(al_sym("csel"), d, int64_t{31}, d, cc));
  } else if (al_eq(kf, al_sym("one"))) {
    return al_list(ins_t, al_list(al_sym("csinc"), d, d, int64_t{31}, cc));
  } else if (al_eq(kt, al_sym("one"))) {
    return al_list(ins_f, al_list(al_sym("csinc"), d, d, int64_t{31}, inv));
  } else if (al_eq(kf, al_sym("neg1"))) {
    return al_list(ins_t, al_list(al_sym("csinv"), d, d, int64_t{31}, cc));
  } else if (al_eq(kt, al_sym("neg1"))) {
    return al_list(ins_f, al_list(al_sym("csinv"), d, d, int64_t{31}, inv));
  } else if (al_truthy([&]() -> AlVal {
    const auto vt = xa_be_a64_peep_movw0_val(ins_t);
    const auto vf = xa_be_a64_peep_movw0_val(ins_f);
    return ((!al_is_null(vt)) &&
      (!al_is_null(vf)) &&
      ((vf == al_fx_add(vt, int64_t{1})) ||
        (vt == al_fx_add(vf, int64_t{1})) ||
        (vf == al_fx_sub(int64_t{0}, vt)) ||
        (vf == al_fx_sub(int64_t{-1}, vt))));
  }())) {
    const auto vt = xa_be_a64_peep_movw0_val(ins_t);
    const auto vf = xa_be_a64_peep_movw0_val(ins_f);
    if (vf == al_fx_add(vt, int64_t{1})) {
      return al_list(ins_t, al_list(al_sym("csinc"), d, d, d, cc));
    } else if (vt == al_fx_add(vf, int64_t{1})) {
      return al_list(ins_f, al_list(al_sym("csinc"), d, d, d, inv));
    } else if (vf == al_fx_sub(int64_t{0}, vt)) {
      return al_list(ins_t, al_list(al_sym("csneg"), d, d, d, cc));
    } else {
      return al_list(ins_t, al_list(al_sym("csinv"), d, d, d, cc));
    }
  } else if (al_is_pair(kf)) {
    if (!(al_tail(kf) == d)) {
      return al_list(ins_t, al_list(al_sym("csel"), d, d, al_tail(kf), cc));
    } else if (al_truthy(x16_dead)) {
      return al_list(
        xa_be_a64_peep_csel_retgt(ins_t, int64_t{16}),
        al_list(al_sym("csel"), d, int64_t{16}, al_tail(kf), cc)
      );
    } else {
      return nullptr;
    }
  } else if (al_is_pair(kt)) {
    if (!(al_tail(kt) == d)) {
      return al_list(ins_f, al_list(al_sym("csel"), d, al_tail(kt), d, cc));
    } else if (al_truthy(x16_dead)) {
      return al_list(
        xa_be_a64_peep_csel_retgt(ins_f, int64_t{16}),
        al_list(al_sym("csel"), d, al_tail(kt), int64_t{16}, cc)
      );
    } else {
      return nullptr;
    }
  } else if (al_truthy(x16_dead)) {
    return al_list(
      xa_be_a64_peep_csel_retgt(ins_t, int64_t{16}),
      ins_f,
      al_list(al_sym("csel"), d, int64_t{16}, d, cc)
    );
  } else {
    return nullptr;
  }
}

/// Fold zero-scratch skip-1 conditional updates and full 4/5-instruction non-faulting diamonds (`bcond`, `cbz`/`cbnz`,
/// `tbz`/`tbnz`) into branchless `csel`/`csinc`/`csinv`/`cset` sequences while strictly preserving NZCV, `x16` hygiene, and refcounts.
[[nodiscard]] AlVal xa_be_a64_peep_fold_select_ex(auto br, auto r1, auto tgt, auto ref_m, auto back_m, auto flag_m, auto x16_ok_p) {
  const auto op = al_head(br);
  if (al_is_null(r1)) {
    return nullptr;
  } else if (al_eq(op, al_sym("bcond")) && al_truthy(xa_be_a64_peep_leading_lbl_p(al_tail(r1), tgt))) {
    const auto sel0 = xa_be_a64_peep_branch_select(br, r1, tgt);
    if (al_is_null(sel0)) {
      return nullptr;
    } else {
      return al_cons(al_list(sel0), al_tail(r1));
    }
  } else if (al_truthy(xa_be_a64_peep_local_lbl_p(tgt)) &&
    al_equal(al_get(ref_m, tgt), int64_t{1}) &&
    (!(al_has(back_m, tgt))) &&
    al_is_pair(al_tail(r1)) &&
    al_eq(al_head(al_head(al_tail(r1))), al_sym("b")) &&
    al_is_pair(al_tail(al_tail(r1))) &&
    al_eq(al_head(al_head(al_tail(al_tail(r1)))), al_sym("lbl")) &&
    al_equal(al_nth(int64_t{1}, al_head(al_tail(al_tail(r1)))), tgt) &&
    al_is_pair(al_tail(al_tail(al_tail(r1))))) {
    const auto ins_f = al_head(r1);
    const auto lj = al_nth(int64_t{1}, al_head(al_tail(r1)));
    const auto r3 = al_tail(al_tail(al_tail(r1)));
    const auto ins_t = al_head(r3);
    const auto tail = al_tail(r3);
    if (al_equal(tgt, lj) || (!(al_truthy(xa_be_a64_peep_leading_lbl_p(tail, lj))))) {
      return nullptr;
    } else {
      const auto d = xa_be_a64_peep_csel_op_dst(ins_f);
      const auto tpost = xa_be_a64_peep_skip_lbls(tail);
      const auto skip_cmpbr = al_and(
        (d >= int64_t{0}),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(tpost),
            [&]() -> AlVal {
              return al_and(
                (al_eq(al_head(ins_f), al_sym("movz")) ||
                  al_eq(al_head(ins_f), al_sym("adr-ldr-x")) ||
                  al_eq(al_head(ins_t), al_sym("movz")) ||
                  al_eq(al_head(ins_t), al_sym("adr-ldr-x"))),
                [&]() -> AlVal {
                  return [&]() -> AlVal {
                    const auto ti = al_head(tpost);
                    return ((al_eq(al_head(ti), al_sym("cmp-i")) &&
                        al_equal(al_nth(int64_t{1}, ti), d) &&
                        al_is_pair(al_tail(tpost)) &&
                        al_eq(al_head(al_head(al_tail(tpost))), al_sym("bcond"))) ||
                      ((al_eq(al_head(ti), al_sym("cbz")) || al_eq(al_head(ti), al_sym("cbnz"))) &&
                        al_equal(al_nth(int64_t{1}, ti), d)));
                  }();
                }
              );
            }
          );
        }
      );
      if ((d < int64_t{0}) || al_truthy(skip_cmpbr) || (!(xa_be_a64_peep_csel_op_dst(ins_t) == d))) {
        return nullptr;
      } else {
        const auto cond_ok = [&]() -> AlVal {
          if (al_eq(op, al_sym("bcond"))) {
            if (xa_be_a64_cc_code(al_nth(int64_t{1}, br)) < int64_t{14}) {
              return al_cons(nullptr, al_nth(int64_t{1}, br));
            } else {
              return nullptr;
            }
          } else if (al_eq(op, al_sym("cbz")) || al_eq(op, al_sym("cbnz"))) {
            const auto r = al_nth(int64_t{1}, br);
            if ((r >= int64_t{0}) &&
              (r <= int64_t{28}) &&
              (!(r == int64_t{16})) &&
              al_truthy(xa_be_a64_peep_flags_dead_next_p(tail, flag_m, int64_t{16}))) {
              return al_cons(al_list(al_sym("cmp-i"), r, int64_t{0}), (al_eq(op, al_sym("cbz")) ? "eq" : "ne"));
            } else {
              return nullptr;
            }
          } else if (al_eq(op, al_sym("tbz")) || al_eq(op, al_sym("tbnz"))) {
            const auto r = al_nth(int64_t{1}, br);
            const auto bit = al_nth(int64_t{2}, br);
            if ((r >= int64_t{0}) &&
              (r <= int64_t{28}) &&
              (!(r == int64_t{16})) &&
              (bit >= int64_t{0}) &&
              (bit <= int64_t{63}) &&
              al_truthy(xa_be_a64_peep_flags_dead_next_p(tail, flag_m, int64_t{16}))) {
              return al_cons(al_list(al_sym("tst-bm"), r, (al_fx_sub(int64_t{64}, bit) & int64_t{63}), int64_t{0}), (al_eq(op, al_sym("tbz")) ? "eq" : "ne"));
            } else {
              return nullptr;
            }
          } else {
            return nullptr;
          }
        }();
        if (al_is_null(cond_ok)) {
          return nullptr;
        } else {
          const auto pre_cmp = al_head(cond_ok);
          const auto cc = al_tail(cond_ok);
          const auto x16_dead = xa_be_a64_peep_x16_dead_tail_p(tail, x16_ok_p, int64_t{12});
          const auto seq = xa_be_a64_peep_csel_pair(d, ins_t, ins_f, cc, x16_dead);
          if (al_is_null(seq)) {
            return nullptr;
          } else {
            return al_cons(al_if(al_is_null(pre_cmp), [&]() { return seq; }, [&]() { return al_cons(pre_cmp, seq); }), tail);
          }
        }
      }
    }
  } else {
    return nullptr;
  }
}

/// Replace a branch over one register-only assignment with the corresponding conditional select.
/// The fallthrough assignment is not an independent entry point; the join label and NZCV stay intact.
[[nodiscard]] AlVal xa_be_a64_peep_branch_select(auto br, auto rest, auto tgt) {
  if (al_eq(al_head(br), al_sym("bcond")) &&
    al_is_pair(rest) &&
    al_truthy(xa_be_a64_peep_leading_lbl_p(al_tail(rest), tgt)) &&
    (xa_be_a64_cc_code(al_nth(int64_t{1}, br)) < int64_t{14})) {
    const auto ins = al_head(rest);
    const auto op = al_head(ins);
    const auto d = al_nth(int64_t{1}, ins);
    const auto s = al_nth(int64_t{2}, ins);
    const auto cc = al_nth(int64_t{1}, br);
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("mov-rr")) || al_equal(xar_case_k, al_sym("neg-r")) || al_equal(xar_case_k, al_sym("mvn-r")) || al_equal(xar_case_k, al_sym("add-i"))) {
      if ((d < int64_t{31}) &&
        (s < int64_t{31}) &&
        ((!(al_eq(op, al_sym("add-i")))) || al_equal(al_nth(int64_t{3}, ins), int64_t{1}))) {
        return al_list(
          [&]() -> AlVal {
            const auto xar_case_k_2 = op;
            if (al_equal(xar_case_k_2, al_sym("mov-rr"))) {
              return al_sym("csel");
            } else if (al_equal(xar_case_k_2, al_sym("neg-r"))) {
              return al_sym("csneg");
            } else if (al_equal(xar_case_k_2, al_sym("mvn-r"))) {
              return al_sym("csinv");
            } else {
              return al_sym("csinc");
            }
          }(),
          d,
          d,
          s,
          cc
        );
      } else {
        return nullptr;
      }
    } else if (al_equal(xar_case_k, al_sym("movn")) || al_equal(xar_case_k, al_sym("movz"))) {
      if ((d < int64_t{31}) &&
        (al_nth(int64_t{3}, ins) == int64_t{0}) &&
        ((s == int64_t{0}) || (al_eq(op, al_sym("movz")) && (s == int64_t{1})))) {
        return al_list(
          [&]() -> AlVal {
            if (al_eq(op, al_sym("movn"))) {
              return al_sym("csinv");
            } else if (s == int64_t{1}) {
              return al_sym("csinc");
            } else {
              return al_sym("csel");
            }
          }(),
          d,
          d,
          int64_t{31},
          cc
        );
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Exact key-value intersection of two association lists `a1` and `a2`.
[[nodiscard]] AlVal xa_be_a64_peep_al_isect(auto a1, auto a2, auto acc) {
  if (al_is_null(a1) || al_is_null(a2)) {
    return acc;
  } else {
    const auto p = al_head(a1);
    const auto hit = xa_be_a64_peep_al_get(al_head(p), a2);
    if ((!al_is_null(hit)) && al_equal(hit, al_tail(p))) {
      return xa_be_a64_peep_al_isect(al_tail(a1), a2, al_cons(p, acc));
    } else {
      return xa_be_a64_peep_al_isect(al_tail(a1), a2, acc);
    }
  }
}

/// Intersect two constant-fact alists `(reg . int|'nz)`, preserving exact constants and joining distinct non-zero facts to `'nz`.
[[nodiscard]] AlVal xa_be_a64_peep_const_isect(auto c1, auto c2, auto acc) {
  if (al_is_null(c1) || al_is_null(c2)) {
    return acc;
  } else {
    const auto p = al_head(c1);
    const auto k = al_head(p);
    const auto v1 = al_tail(p);
    const auto v2 = xa_be_a64_peep_al_get(k, c2);
    if (al_is_null(v2)) {
      return xa_be_a64_peep_const_isect(al_tail(c1), c2, acc);
    } else if (al_equal(v1, v2)) {
      return xa_be_a64_peep_const_isect(al_tail(c1), c2, al_cons(p, acc));
    } else if ((al_eq(v1, al_sym("nz")) || (al_is_int(v1) && (!(v1 == int64_t{0})))) &&
      (al_eq(v2, al_sym("nz")) || (al_is_int(v2) && (!(v2 == int64_t{0}))))) {
      return xa_be_a64_peep_const_isect(al_tail(c1), c2, al_cons(al_cons(k, al_sym("nz")), acc));
    } else {
      return xa_be_a64_peep_const_isect(al_tail(c1), c2, acc);
    }
  }
}

/// Read-only key presence check for single-key alists (`const-m`, `tag-m`).
[[nodiscard]] AlVal xa_be_a64_peep_al_has_key_p(auto k, auto al) {
  if (al_is_null(al)) {
    return nullptr;
  } else if (al_head(al_head(al)) == k) {
    return true;
  } else {
    return xa_be_a64_peep_al_has_key_p(k, al_tail(al));
  }
}

/// Tail-recursive single-key filter for `const-m`/`tag-m`.
[[nodiscard]] AlVal xa_be_a64_peep_al_del_key_loop(auto k, auto al, auto acc) {
  if (al_is_null(al)) {
    return acc;
  } else {
    const auto p = al_head(al);
    if (al_head(p) == k) {
      return xa_be_a64_peep_al_del_key_loop(k, al_tail(al), acc);
    } else {
      return xa_be_a64_peep_al_del_key_loop(k, al_tail(al), al_cons(p, acc));
    }
  }
}

/// Remove key `k` from a single-key alist without allocating when `k` is absent.
[[nodiscard]] AlVal xa_be_a64_peep_al_del_key(auto k, auto al) {
  if (al_is_null(al) || (!(al_truthy(xa_be_a64_peep_al_has_key_p(k, al))))) {
    return al;
  } else {
    return xa_be_a64_peep_al_del_key_loop(k, al, nullptr);
  }
}

/// Kill GPR `d` from `(const-m . tag-m)` pair `kt`.
[[nodiscard]] AlVal xa_be_a64_peep_kt_kill(auto d, auto kt) {
  if ((d >= int64_t{31}) || (al_is_null(al_head(kt)) && al_is_null(al_tail(kt)))) {
    return kt;
  } else {
    return al_cons(xa_be_a64_peep_al_del_key(d, al_head(kt)), xa_be_a64_peep_al_del_key(d, al_tail(kt)));
  }
}

/// Kill `d` and optionally bind `(d . cval)` in `const-m` and `(d . tval)` in `tag-m`.
[[nodiscard]] AlVal xa_be_a64_peep_kt_set(auto d, auto cval, auto tval, auto kt) {
  if (d >= int64_t{31}) {
    return kt;
  } else {
    const auto c0 = xa_be_a64_peep_al_del_key(d, al_head(kt));
    const auto t0 = xa_be_a64_peep_al_del_key(d, al_tail(kt));
    const auto c1 = al_if(al_is_null(cval), [&]() { return c0; }, [&]() { return al_cons(al_cons(d, cval), c0); });
    const auto t1 = al_if(al_is_null(tval), [&]() { return t0; }, [&]() { return al_cons(al_cons(d, tval), t0); });
    return al_cons(c1, t1);
  }
}

/// Filter `tag-m` across a call (`bl`): callee-saved `x19..x25` preserve their low 3 tag bits even across copying GC.
[[nodiscard]] AlVal xa_be_a64_peep_tag_keep_cs(auto tm, auto acc) {
  if (al_is_null(tm)) {
    return acc;
  } else {
    const auto p = al_head(tm);
    const auto r = al_head(p);
    if ((r >= int64_t{19}) && (r <= int64_t{25})) {
      return xa_be_a64_peep_tag_keep_cs(al_tail(tm), al_cons(p, acc));
    } else {
      return xa_be_a64_peep_tag_keep_cs(al_tail(tm), acc);
    }
  }
}

/// Update `(const-m . tag-m)` across a `bl` call (clearing `const-m` and caller-saved `tag-m`, preserving callee-saved `tag-m`).
[[nodiscard]] AlVal xa_be_a64_peep_kt_bl(auto kt) {
  if (al_is_null(al_tail(kt))) {
    return al_cons(nullptr, nullptr);
  } else {
    return al_cons(nullptr, xa_be_a64_peep_tag_keep_cs(al_tail(kt), nullptr));
  }
}

/// Single-pass check returning bitmask of whether `x16` (bit 0) and/or `x17` (bit 1) are upward-exposed after any label in `xs`.
[[nodiscard]] AlVal xa_be_a64_peep_regs1617_ue_loop(auto xs, auto in16, auto in17, auto ue) {
  if (al_is_null(xs) || (ue == int64_t{3})) {
    return ue;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("lbl"))) {
      return xa_be_a64_peep_regs1617_ue_loop(
        al_tail(xs),
        ((ue & int64_t{1}) == int64_t{0}),
        ((ue & int64_t{2}) == int64_t{0}),
        ue
      );
    } else if ((!al_truthy(in16)) && (!al_truthy(in17))) {
      return xa_be_a64_peep_regs1617_ue_loop(al_tail(xs), nullptr, nullptr, ue);
    } else if (al_eq(op, al_sym("bl")) || al_eq(op, al_sym("ret")) || al_eq(op, al_sym("brk"))) {
      return xa_be_a64_peep_regs1617_ue_loop(al_tail(xs), nullptr, nullptr, ue);
    } else if (al_eq(op, al_sym("b")) ||
      al_eq(op, al_sym("b-far")) ||
      al_eq(op, al_sym("bcond")) ||
      al_eq(op, al_sym("bcond-far")) ||
      al_eq(op, al_sym("stp-pre")) ||
      al_eq(op, al_sym("ldp-post")) ||
      al_eq(op, al_sym("nop"))) {
      return xa_be_a64_peep_regs1617_ue_loop(al_tail(xs), in16, in17, ue);
    } else if (al_eq(op, al_sym("cbz")) ||
      al_eq(op, al_sym("cbnz")) ||
      al_eq(op, al_sym("cbz-far")) ||
      al_eq(op, al_sym("cbnz-far")) ||
      al_eq(op, al_sym("tbz")) ||
      al_eq(op, al_sym("tbnz")) ||
      al_eq(op, al_sym("tbz-far")) ||
      al_eq(op, al_sym("tbnz-far"))) {
      const auto r = al_head(al_tail(ins));
      const auto u16 = al_and(in16, [&]() -> AlVal { return al_equal(r, int64_t{16}); });
      const auto u17 = al_and(in17, [&]() -> AlVal { return al_equal(r, int64_t{17}); });
      const auto ue1 = (ue | ((al_truthy(u16) ? int64_t{1} : int64_t{0}) | (al_truthy(u17) ? int64_t{2} : int64_t{0})));
      return xa_be_a64_peep_regs1617_ue_loop(
        al_tail(xs),
        al_and(in16, [&]() -> AlVal { return (!al_truthy(u16)); }),
        al_and(in17, [&]() -> AlVal { return (!al_truthy(u17)); }),
        ue1
      );
    } else {
      const auto n16 = [&]() -> AlVal {
        if (!al_truthy(in16)) {
          return nullptr;
        } else if (al_truthy(xa_be_a64_peep_kills_gpr_p(ins, int64_t{16}))) {
          return nullptr;
        } else if (al_truthy(xa_be_a64_peep_not_reads_gpr_p(ins, int64_t{16}))) {
          return true;
        } else {
          return al_sym("ue");
        }
      }();
      const auto n17 = [&]() -> AlVal {
        if (!al_truthy(in17)) {
          return nullptr;
        } else if (al_truthy(xa_be_a64_peep_kills_gpr_p(ins, int64_t{17}))) {
          return nullptr;
        } else if (al_truthy(xa_be_a64_peep_not_reads_gpr_p(ins, int64_t{17}))) {
          return true;
        } else {
          return al_sym("ue");
        }
      }();
      const auto ue1 = (ue | ((al_eq(n16, al_sym("ue")) ? int64_t{1} : int64_t{0}) | (al_eq(n17, al_sym("ue")) ? int64_t{2} : int64_t{0})));
      return xa_be_a64_peep_regs1617_ue_loop(al_tail(xs), al_eq(n16, true), al_eq(n17, true), ue1);
    }
  }
}

/// Check whether GPR `reg` (`16` or `17`) is ever upward-exposed (read before written) after any label in `xs`.
[[nodiscard]] AlVal xa_be_a64_peep_reg_ue_p(auto xs, auto reg, auto in_blk) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("lbl"))) {
      return xa_be_a64_peep_reg_ue_p(al_tail(xs), reg, true);
    } else if (!al_truthy(in_blk)) {
      return xa_be_a64_peep_reg_ue_p(al_tail(xs), reg, nullptr);
    } else if (al_truthy(xa_be_a64_peep_kills_gpr_p(ins, reg)) ||
      al_eq(op, al_sym("bl")) ||
      al_eq(op, al_sym("ret")) ||
      al_eq(op, al_sym("brk"))) {
      return xa_be_a64_peep_reg_ue_p(al_tail(xs), reg, nullptr);
    } else if (al_eq(op, al_sym("b")) ||
      al_eq(op, al_sym("b-far")) ||
      al_eq(op, al_sym("bcond")) ||
      al_eq(op, al_sym("bcond-far")) ||
      al_eq(op, al_sym("stp-pre")) ||
      al_eq(op, al_sym("ldp-post")) ||
      al_eq(op, al_sym("nop"))) {
      return xa_be_a64_peep_reg_ue_p(al_tail(xs), reg, in_blk);
    } else if (al_eq(op, al_sym("cbz")) ||
      al_eq(op, al_sym("cbnz")) ||
      al_eq(op, al_sym("cbz-far")) ||
      al_eq(op, al_sym("cbnz-far")) ||
      al_eq(op, al_sym("tbz")) ||
      al_eq(op, al_sym("tbnz")) ||
      al_eq(op, al_sym("tbz-far")) ||
      al_eq(op, al_sym("tbnz-far"))) {
      if (al_equal(al_nth(int64_t{1}, ins), reg)) {
        return true;
      } else {
        return xa_be_a64_peep_reg_ue_p(al_tail(xs), reg, in_blk);
      }
    } else if (al_truthy(xa_be_a64_peep_not_reads_gpr_p(ins, reg))) {
      return xa_be_a64_peep_reg_ue_p(al_tail(xs), reg, in_blk);
    } else {
      return true;
    }
  }
}

/// Check whether `x16` is ever upward-exposed (read before written) after any label in `xs`.
[[nodiscard]] AlVal xa_be_a64_peep_x16_ue_p(auto xs, auto in_blk) {
  return xa_be_a64_peep_reg_ue_p(xs, int64_t{16}, in_blk);
}

/// Prove `x16` is dead in straight-line `tail` (assuming `x16-ok-p` proves `x16` is never upward-exposed at any label).
[[nodiscard]] AlVal xa_be_a64_peep_x16_dead_tail_p(auto xs, auto x16_ok_p, auto fuel) {
  if (!al_truthy(x16_ok_p)) {
    return nullptr;
  } else if (al_is_null(xs) || (fuel <= int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (al_truthy(xa_be_a64_peep_kills_gpr_p(ins, int64_t{16})) ||
      al_eq(op, al_sym("lbl")) ||
      al_eq(op, al_sym("b")) ||
      al_eq(op, al_sym("b-far")) ||
      al_eq(op, al_sym("bl")) ||
      al_eq(op, al_sym("ret")) ||
      al_eq(op, al_sym("brk"))) {
      return true;
    } else if (al_eq(op, al_sym("bcond")) ||
      al_eq(op, al_sym("bcond-far")) ||
      al_eq(op, al_sym("stp-pre")) ||
      al_eq(op, al_sym("ldp-post")) ||
      al_eq(op, al_sym("nop"))) {
      return xa_be_a64_peep_x16_dead_tail_p(al_tail(xs), x16_ok_p, al_fx_sub(fuel, int64_t{1}));
    } else if (al_eq(op, al_sym("cbz")) ||
      al_eq(op, al_sym("cbnz")) ||
      al_eq(op, al_sym("cbz-far")) ||
      al_eq(op, al_sym("cbnz-far")) ||
      al_eq(op, al_sym("tbz")) ||
      al_eq(op, al_sym("tbnz")) ||
      al_eq(op, al_sym("tbz-far")) ||
      al_eq(op, al_sym("tbnz-far"))) {
      if (al_equal(al_nth(int64_t{1}, ins), int64_t{16})) {
        return nullptr;
      } else {
        return xa_be_a64_peep_x16_dead_tail_p(al_tail(xs), x16_ok_p, al_fx_sub(fuel, int64_t{1}));
      }
    } else if (al_truthy(xa_be_a64_peep_not_reads_gpr_p(ins, int64_t{16}))) {
      return xa_be_a64_peep_x16_dead_tail_p(al_tail(xs), x16_ok_p, al_fx_sub(fuel, int64_t{1}));
    } else {
      return nullptr;
    }
  }
}

/// Statically evaluate `cmp c, imm` (`0 <= imm <= 4095`, signed fixnum `c`) under ARMv8 condition `cc`; returns `'t`, `'f`, or `'unk`.
[[nodiscard]] AlVal xa_be_a64_peep_eval_cmp_cc(auto cc, auto c, auto imm) {
  if (al_equal(cc, "eq") || al_equal(cc, "e")) {
    if (c == imm) {
      return true;
    } else {
      return al_sym("f");
    }
  } else if (al_equal(cc, "ne")) {
    if (!(c == imm)) {
      return true;
    } else {
      return al_sym("f");
    }
  } else if (al_equal(cc, "lt") || al_equal(cc, "l")) {
    if (c < imm) {
      return true;
    } else {
      return al_sym("f");
    }
  } else if (al_equal(cc, "ge")) {
    if (c >= imm) {
      return true;
    } else {
      return al_sym("f");
    }
  } else if (al_equal(cc, "le")) {
    if (c <= imm) {
      return true;
    } else {
      return al_sym("f");
    }
  } else if (al_equal(cc, "gt") || al_equal(cc, "g")) {
    if (c > imm) {
      return true;
    } else {
      return al_sym("f");
    }
  } else if (al_equal(cc, "cc") || al_equal(cc, "lo") || al_equal(cc, "b")) {
    if ((c >= int64_t{0}) && (c < imm)) {
      return true;
    } else {
      return al_sym("f");
    }
  } else if (al_equal(cc, "cs") || al_equal(cc, "hs") || al_equal(cc, "ae")) {
    if ((c < int64_t{0}) || (c >= imm)) {
      return true;
    } else {
      return al_sym("f");
    }
  } else if (al_equal(cc, "ls") || al_equal(cc, "be")) {
    if ((c >= int64_t{0}) && (c <= imm)) {
      return true;
    } else {
      return al_sym("f");
    }
  } else if (al_equal(cc, "hi") || al_equal(cc, "a")) {
    if ((c < int64_t{0}) || (c > imm)) {
      return true;
    } else {
      return al_sym("f");
    }
  } else {
    return al_sym("unk");
  }
}

/// Skip an optional `(b L_out)` before leading `(lbl L_out)` so un-inverted `b.le L_in; b L_out; L_out:` matches range fusion.
[[nodiscard]] AlVal xa_be_a64_peep_range_skip_b(auto tail, auto l_out) {
  if (al_is_pair(tail) &&
    al_eq(al_head(al_head(tail)), al_sym("b")) &&
    al_equal(al_nth(int64_t{1}, al_head(tail)), l_out) &&
    al_truthy(xa_be_a64_peep_leading_lbl_p(al_tail(tail), l_out))) {
    return al_tail(tail);
  } else {
    return tail;
  }
}

/// Emit folded range-check sequence `(sub-i 16 r lo1)?; cmp-i; bcond u-cc tgt` onto `tail`, omitting `sub-i` when `lo1 == 0`.
// local
[[nodiscard]] AlVal xa_be_a64_peep_emit_range(auto r, auto lo1, auto hi, auto u_cc, auto tgt, auto tail) {
  if (lo1 == int64_t{0}) {
    return al_cons(al_list(al_sym("cmp-i"), r, hi), al_cons(al_list(al_sym("bcond"), u_cc, tgt), tail));
  } else {
    return al_cons(al_list(al_sym("sub-i"), int64_t{16}, r, lo1), al_cons(al_list(al_sym("cmp-i"), int64_t{16}, al_fx_sub(hi, lo1)), al_cons(al_list(al_sym("bcond"), u_cc, tgt), tail)));
  }
}

/// Try signed range-check fusion on `(cmp-i r lo)` + `r1` with active `copy-m` substitution on the second compare
/// (handling `b.lt`/`b.le` and un-inverted `b.ge`/`b.gt`, closed `[lo1, hi]`, and half-open `[lo1, hi)`):
/// 1) `cmp r, lo; b.lt/le L_out; cmp r, hi; b.le L_in; [b L_out]; L_out:` -> `(sub x16, r, lo1); cmp ..., hi-lo1; b.ls L_in`
/// 2) `cmp r, lo; b.lt/le L_out; cmp r, hi; b.gt L_out`                   -> `(sub x16, r, lo1); cmp ..., hi-lo1; b.hi L_out`
/// 3) `cmp r, lo; b.lt/le L_out; cmp r, hi; b.lt L_in; [b L_out]; L_out:` -> `(sub x16, r, lo1); cmp ..., hi-lo1; b.cc L_in`
/// 4) `cmp r, lo; b.lt/le L_out; cmp r, hi; b.ge L_out`                   -> `(sub x16, r, lo1); cmp ..., hi-lo1; b.cs L_out`
/// Valid for all 64-bit signed `r` when `0 <= lo1 <= hi <= 4095` (`lo1 < hi` for half-open), NZCV flags (and `x16` if `lo1 > 0`) are dead.
[[nodiscard]] AlVal xa_be_a64_peep_fold_range_cm(auto r, auto lo, auto r1, auto ref_m, auto flag_m, auto x16_ok_p, auto copy_m) {
  if ((r < int64_t{0}) ||
    (r > int64_t{28}) ||
    (lo < int64_t{0}) ||
    (lo > int64_t{4095}) ||
    (!(al_is_pair(r1) && al_is_pair(al_tail(r1)) && al_is_pair(al_tail(al_tail(r1)))))) {
    return nullptr;
  } else {
    const auto b1 = al_head(r1);
    const auto s1 = [&]() -> AlVal {
      if (al_eq(al_head(b1), al_sym("bcond")) &&
        (al_equal(al_nth(int64_t{1}, b1), "lt") || al_equal(al_nth(int64_t{1}, b1), "l"))) {
        return al_list(lo, al_nth(int64_t{2}, b1), al_tail(r1));
      } else if (al_eq(al_head(b1), al_sym("bcond")) &&
        al_equal(al_nth(int64_t{1}, b1), "le") &&
        (lo < int64_t{4095})) {
        return al_list(al_fx_add(lo, int64_t{1}), al_nth(int64_t{2}, b1), al_tail(r1));
      } else if (al_eq(al_head(b1), al_sym("bcond")) &&
        (al_equal(al_nth(int64_t{1}, b1), "ge") ||
          al_equal(al_nth(int64_t{1}, b1), "gt") ||
          al_equal(al_nth(int64_t{1}, b1), "g")) &&
        al_eq(al_head(al_nth(int64_t{1}, r1)), al_sym("b")) &&
        al_eq(al_head(al_nth(int64_t{2}, r1)), al_sym("lbl")) &&
        al_equal(al_nth(int64_t{1}, al_nth(int64_t{2}, r1)), al_nth(int64_t{2}, b1)) &&
        (!al_is_null(ref_m)) &&
        al_equal(al_get(ref_m, al_nth(int64_t{2}, b1)), int64_t{1}) &&
        (al_equal(al_nth(int64_t{1}, b1), "ge") || (lo < int64_t{4095}))) {
        return al_list(
          al_if(al_equal(al_nth(int64_t{1}, b1), "ge"), [&]() { return lo; }, [&]() { return al_fx_add(lo, int64_t{1}); }),
          al_nth(int64_t{1}, al_nth(int64_t{1}, r1)),
          al_tail(al_tail(al_tail(r1)))
        );
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(s1) ||
      (!(al_is_pair(al_nth(int64_t{2}, s1)) && al_is_pair(al_tail(al_nth(int64_t{2}, s1)))))) {
      return nullptr;
    } else {
      const auto lo1 = al_nth(int64_t{0}, s1);
      const auto l_out = al_nth(int64_t{1}, s1);
      const auto after1 = al_nth(int64_t{2}, s1);
      const auto c2 = al_head(after1);
      const auto b2 = al_nth(int64_t{1}, after1);
      const auto tail0 = al_tail(al_tail(after1));
      if (((lo1 == int64_t{0}) || (al_truthy(x16_ok_p) && (!(r == int64_t{16})))) &&
        al_eq(al_head(c2), al_sym("cmp-i")) &&
        (xa_be_a64_peep_cp_reg(al_nth(int64_t{1}, c2), copy_m) == r) &&
        al_truthy([&]() -> AlVal {
          const auto hi = al_nth(int64_t{2}, c2);
          return ((hi >= lo1) && (hi <= int64_t{4095}));
        }()) &&
        al_eq(al_head(b2), al_sym("bcond"))) {
        const auto hi = al_nth(int64_t{2}, c2);
        const auto cc2 = al_nth(int64_t{1}, b2);
        const auto l_tgt = al_nth(int64_t{2}, b2);
        const auto tail1 = xa_be_a64_peep_range_skip_b(tail0, l_out);
        if (al_equal(cc2, "le") &&
          al_truthy(xa_be_a64_peep_leading_lbl_p(tail1, l_out)) &&
          al_truthy(xa_be_a64_peep_flags_dead_both_p(tail1, l_tgt, flag_m)) &&
          ((lo1 == int64_t{0}) ||
            al_truthy(xa_be_a64_peep_x16_dead_tail_p(tail1, x16_ok_p, int64_t{12})))) {
          return xa_be_a64_peep_emit_range(r, lo1, hi, "ls", l_tgt, tail1);
        } else if ((al_equal(cc2, "gt") || al_equal(cc2, "g")) &&
          al_equal(l_tgt, l_out) &&
          al_truthy(xa_be_a64_peep_flags_dead_both_p(tail0, l_out, flag_m)) &&
          ((lo1 == int64_t{0}) ||
            al_truthy(xa_be_a64_peep_x16_dead_tail_p(tail0, x16_ok_p, int64_t{12})))) {
          return xa_be_a64_peep_emit_range(r, lo1, hi, "hi", l_out, tail0);
        } else if ((hi > lo1) &&
          (al_equal(cc2, "lt") || al_equal(cc2, "l")) &&
          al_truthy(xa_be_a64_peep_leading_lbl_p(tail1, l_out)) &&
          al_truthy(xa_be_a64_peep_flags_dead_both_p(tail1, l_tgt, flag_m)) &&
          ((lo1 == int64_t{0}) ||
            al_truthy(xa_be_a64_peep_x16_dead_tail_p(tail1, x16_ok_p, int64_t{12})))) {
          return xa_be_a64_peep_emit_range(r, lo1, hi, "cc", l_tgt, tail1);
        } else if ((hi > lo1) &&
          al_equal(cc2, "ge") &&
          al_equal(l_tgt, l_out) &&
          al_truthy(xa_be_a64_peep_flags_dead_both_p(tail0, l_out, flag_m)) &&
          ((lo1 == int64_t{0}) ||
            al_truthy(xa_be_a64_peep_x16_dead_tail_p(tail0, x16_ok_p, int64_t{12})))) {
          return xa_be_a64_peep_emit_range(r, lo1, hi, "cs", l_out, tail0);
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }
  }
}

/// Fuse sign-bit check `tbnz r, #63, L_out` (or un-inverted `tbz r, #63, L_mid; b L_out; L_mid:`) followed by
/// `cmp r, #hi; b.gt/ge/le/lt` (`0 <= hi < 2^63`) into one unsigned `cmp r, #hi; b.hi/cs/ls/cc` without clobbering `x16`.
[[nodiscard]] AlVal xa_be_a64_peep_fold_tbnz63_range(auto ins, auto r1, auto ref_m, auto flag_m, auto copy_m) {
  const auto op = al_head(ins);
  if (!((al_eq(op, al_sym("tbnz")) || al_eq(op, al_sym("tbz"))) &&
    (al_nth(int64_t{2}, ins) == int64_t{63}) &&
    (al_nth(int64_t{1}, ins) < int64_t{31}) &&
    al_is_pair(r1) &&
    al_is_pair(al_tail(r1)))) {
    return nullptr;
  } else {
    const auto r = al_nth(int64_t{1}, ins);
    const auto s1 = [&]() -> AlVal {
      if (al_eq(op, al_sym("tbnz"))) {
        return al_cons(al_nth(int64_t{3}, ins), r1);
      } else if (al_is_pair(al_tail(al_tail(r1))) &&
        al_eq(al_head(al_head(r1)), al_sym("b")) &&
        al_eq(al_head(al_nth(int64_t{1}, r1)), al_sym("lbl")) &&
        al_equal(al_nth(int64_t{1}, al_nth(int64_t{1}, r1)), al_nth(int64_t{3}, ins)) &&
        (!al_is_null(ref_m)) &&
        al_equal(al_get(ref_m, al_nth(int64_t{3}, ins)), int64_t{1})) {
        return al_cons(al_nth(int64_t{1}, al_head(r1)), al_tail(al_tail(r1)));
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(s1) || (!(al_is_pair(al_tail(s1)) && al_is_pair(al_tail(al_tail(s1)))))) {
      return nullptr;
    } else {
      const auto l_out = al_head(s1);
      const auto after1 = al_tail(s1);
      const auto c2 = al_head(after1);
      const auto b2 = al_nth(int64_t{1}, after1);
      const auto tail0 = al_tail(al_tail(after1));
      const auto c2_ok = ((al_eq(al_head(c2), al_sym("cmp-i")) || al_eq(al_head(c2), al_sym("cmp-i12"))) &&
        (xa_be_a64_peep_cp_reg(al_nth(int64_t{1}, c2), copy_m) == r) &&
        (al_nth(int64_t{2}, c2) >= int64_t{0}) &&
        (al_nth(int64_t{2}, c2) <= int64_t{4095}) &&
        al_eq(al_head(b2), al_sym("bcond")));
      if (!al_truthy(c2_ok)) {
        return nullptr;
      } else {
        const auto c2_out = al_list(al_head(c2), r, al_nth(int64_t{2}, c2));
        const auto cc2 = al_nth(int64_t{1}, b2);
        const auto l_tgt = al_nth(int64_t{2}, b2);
        const auto tail1 = xa_be_a64_peep_range_skip_b(tail0, l_out);
        if ((al_equal(cc2, "gt") || al_equal(cc2, "g")) &&
          al_equal(l_tgt, l_out) &&
          al_truthy(xa_be_a64_peep_flags_dead_both_p(tail0, l_out, flag_m))) {
          return al_cons(c2_out, al_cons(al_list(al_sym("bcond"), "hi", l_out), tail0));
        } else if (al_equal(cc2, "ge") &&
          al_equal(l_tgt, l_out) &&
          al_truthy(xa_be_a64_peep_flags_dead_both_p(tail0, l_out, flag_m))) {
          return al_cons(c2_out, al_cons(al_list(al_sym("bcond"), "cs", l_out), tail0));
        } else if (al_equal(cc2, "le") &&
          al_truthy(xa_be_a64_peep_leading_lbl_p(tail1, l_out)) &&
          al_truthy(xa_be_a64_peep_flags_dead_both_p(tail1, l_tgt, flag_m))) {
          return al_cons(c2_out, al_cons(al_list(al_sym("bcond"), "ls", l_tgt), tail1));
        } else if ((al_equal(cc2, "lt") || al_equal(cc2, "l")) &&
          al_truthy(xa_be_a64_peep_leading_lbl_p(tail1, l_out)) &&
          al_truthy(xa_be_a64_peep_flags_dead_both_p(tail1, l_tgt, flag_m))) {
          return al_cons(c2_out, al_cons(al_list(al_sym("bcond"), "cc", l_tgt), tail1));
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Skip leading `(lbl ...)` entries in `xs` to locate the first real instruction of a label block.
// local
[[nodiscard]] AlVal xa_be_a64_peep_skip_lbls(auto xs) {
  if (al_is_pair(xs) && al_eq(al_head(al_head(xs)), al_sym("lbl"))) {
    return xa_be_a64_peep_skip_lbls(al_tail(xs));
  } else {
    return xs;
  }
}

/// Optional fallthrough target immediately after a conditional branch (either a leading local label or an unconditional `b`).
// local
[[nodiscard]] AlVal xa_be_a64_peep_br_fall_tgt(auto xs) {
  if (!al_is_pair(xs)) {
    return nullptr;
  } else if (al_eq(al_head(al_head(xs)), al_sym("lbl")) &&
    al_truthy(xa_be_a64_peep_local_lbl_p(al_nth(int64_t{1}, al_head(xs))))) {
    return al_nth(int64_t{1}, al_head(xs));
  } else if (al_eq(al_head(al_head(xs)), al_sym("b"))) {
    return al_nth(int64_t{1}, al_head(xs));
  } else {
    return nullptr;
  }
}

/// Build forward-only `cmpbr-m` mapping non-backedge local labels whose body begins with `cmp-i; bcond` or `cbz`/`cbnz`
/// to `(kind reg imm cc taken-tgt fall-tgt)` for static jump threading.
// local
[[nodiscard]] AlVal xa_be_a64_peep_build_cmpbr(auto xs, auto back_m, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    const auto ins = al_head(xs);
    const auto r1 = al_tail(xs);
    if (al_eq(al_head(ins), al_sym("lbl")) &&
      al_truthy(xa_be_a64_peep_local_lbl_p(al_nth(int64_t{1}, ins))) &&
      (!(al_has(back_m, al_nth(int64_t{1}, ins))))) {
      const auto lbl = al_nth(int64_t{1}, ins);
      const auto body = xa_be_a64_peep_skip_lbls(r1);
      const auto i1 = al_if(al_is_pair(body), [&]() { return al_head(body); }, [&]() { return nullptr; });
      const auto r2 = al_if(al_is_pair(body), [&]() { return al_tail(body); }, [&]() { return nullptr; });
      if (al_is_pair(i1) &&
        al_eq(al_head(i1), al_sym("cmp-i")) &&
        (al_nth(int64_t{1}, i1) < int64_t{31}) &&
        al_is_pair(r2) &&
        al_eq(al_head(al_head(r2)), al_sym("bcond"))) {
        const auto b1 = al_head(r2);
        return xa_be_a64_peep_build_cmpbr(
          r1,
          back_m,
          al_put(m, lbl, al_list(
            al_sym("cmp"),
            al_nth(int64_t{1}, i1),
            al_nth(int64_t{2}, i1),
            al_nth(int64_t{1}, b1),
            al_nth(int64_t{2}, b1),
            xa_be_a64_peep_br_fall_tgt(al_tail(r2))
          ))
        );
      } else if (al_is_pair(i1) &&
        (al_eq(al_head(i1), al_sym("cbz")) || al_eq(al_head(i1), al_sym("cbnz"))) &&
        (al_nth(int64_t{1}, i1) < int64_t{31})) {
        return xa_be_a64_peep_build_cmpbr(
          r1,
          back_m,
          al_put(m, lbl, al_list(
            al_head(i1),
            al_nth(int64_t{1}, i1),
            int64_t{0},
            "",
            al_nth(int64_t{2}, i1),
            xa_be_a64_peep_br_fall_tgt(r2)
          ))
        );
      } else {
        return xa_be_a64_peep_build_cmpbr(r1, back_m, m);
      }
    } else {
      return xa_be_a64_peep_build_cmpbr(r1, back_m, m);
    }
  }
}

/// Upgrade a 6-element `cfg` vector to an 8-element vector carrying `cmpbr-m` and `user-fn-p` (`xfn_*` entry) once at `peep-run-r6` entry.
/// Only `xfn_*` functions run strictly after `_start` and `xa_init_program` finish initializing `rt_val_t`/`rt_val_empty_str`/`xsym_*`/`xbig_*`.
// local
[[nodiscard]] AlVal xa_be_a64_peep_cfg_upgrade(auto xs, auto cfg) {
  const auto user_fn_p = al_and(
    al_is_pair(xs),
    [&]() -> AlVal {
      return al_and(
        al_eq(al_head(al_head(xs)), al_sym("lbl")),
        [&]() -> AlVal {
          return al_and(
            al_is_str(al_head(al_tail(al_head(xs)))),
            [&]() -> AlVal {
              return xa_be_a64_str_pfx_p(al_head(al_tail(al_head(xs))), "xfn_");
            }
          );
        }
      );
    }
  );
  return std::vector<AlVal>{
    al_at_c<0>(cfg),
    al_at_c<1>(cfg),
    al_at_c<2>(cfg),
    al_at_c<3>(cfg),
    al_at_c<4>(cfg),
    al_at_c<5>(cfg),
    xa_be_a64_peep_build_cmpbr(xs, al_at_c<3>(cfg), AlMap{}),
    user_fn_p,
  };
}

/// Try statically threading an unconditional `(b tgt)` through a forward `cmp-i; bcond` or `cbz`/`cbnz` label using `kt`.
// local
[[nodiscard]] AlVal xa_be_a64_peep_thread_cmpbr(auto tgt, auto kt, auto cmpbr_m, auto flag_m) {
  if (al_is_null(cmpbr_m) ||
    (!(al_has(cmpbr_m, tgt))) ||
    (al_is_null(al_head(kt)) && al_is_null(al_tail(kt)))) {
    return nullptr;
  } else {
    const auto ent = al_get(cmpbr_m, tgt);
    const auto kind = al_nth(int64_t{0}, ent);
    const auto r = al_nth(int64_t{1}, ent);
    const auto imm = al_nth(int64_t{2}, ent);
    const auto cc = al_nth(int64_t{3}, ent);
    const auto btgt = al_nth(int64_t{4}, ent);
    const auto fl = al_nth(int64_t{5}, ent);
    const auto cv = al_if(al_is_null(al_head(kt)), [&]() { return nullptr; }, [&]() { return xa_be_a64_peep_al_get(r, al_head(kt)); });
    const auto tv = al_if(al_is_null(al_tail(kt)), [&]() { return nullptr; }, [&]() { return xa_be_a64_peep_al_get(r, al_tail(kt)); });
    const auto stat = [&]() -> AlVal {
      if (al_eq(kind, al_sym("cmp"))) {
        if (al_is_int(cv)) {
          return xa_be_a64_peep_eval_cmp_cc(cc, cv, imm);
        } else if (al_eq(cv, al_sym("nz")) &&
          (imm == int64_t{0}) &&
          (al_equal(cc, "eq") || al_equal(cc, "e"))) {
          return al_sym("f");
        } else if (al_eq(cv, al_sym("nz")) && (imm == int64_t{0}) && al_equal(cc, "ne")) {
          return true;
        } else if ((!al_is_null(tv)) &&
          (!((imm & int64_t{7}) == tv)) &&
          (al_equal(cc, "eq") || al_equal(cc, "e"))) {
          return al_sym("f");
        } else if ((!al_is_null(tv)) && (!((imm & int64_t{7}) == tv)) && al_equal(cc, "ne")) {
          return true;
        } else {
          return al_sym("unk");
        }
      } else if (al_equal(cv, int64_t{0})) {
        if (al_eq(kind, al_sym("cbz"))) {
          return true;
        } else {
          return al_sym("f");
        }
      } else if ((!al_is_null(cv)) || ((!al_is_null(tv)) && (!(tv == int64_t{0})))) {
        if (al_eq(kind, al_sym("cbz"))) {
          return al_sym("f");
        } else {
          return true;
        }
      } else {
        return al_sym("unk");
      }
    }();
    if (al_eq(stat, true) &&
      (!(al_equal(btgt, tgt))) &&
      ((!(al_eq(kind, al_sym("cmp")))) ||
        (!al_truthy(xa_be_a64_peep_local_lbl_p(btgt))) ||
        al_has(flag_m, btgt))) {
      return btgt;
    } else if (al_eq(stat, al_sym("f")) &&
      (!al_is_null(fl)) &&
      (!(al_equal(fl, tgt))) &&
      ((!(al_eq(kind, al_sym("cmp")))) ||
        (!al_truthy(xa_be_a64_peep_local_lbl_p(fl))) ||
        al_has(flag_m, fl))) {
      return fl;
    } else {
      return nullptr;
    }
  }
}

/// Update `ref-m` (saturated at 2) in 8-element `cfg` when `(b old-tgt)` threads to `(b new-tgt)`.
/// Only an exact single-ref count (`1`) drops to 0; saturated counts (`>= 2`) stay saturated so live refs are never orphaned.
// local
[[nodiscard]] AlVal xa_be_a64_peep_cfg_retarget(auto cfg, auto old_tgt, auto new_tgt) {
  const auto rm0 = al_at_c<0>(cfg);
  const auto rc = al_get(rm0, old_tgt);
  const auto rm1 = al_if(al_equal(rc, int64_t{1}), [&]() { return al_del(rm0, old_tgt); }, [&]() { return rm0; });
  const auto rm2 = al_if(al_truthy(xa_be_a64_peep_local_lbl_p(new_tgt)), [&]() { return al_put(rm1, new_tgt, (al_has(rm1, new_tgt) ? int64_t{2} : int64_t{1})); }, [&]() { return rm1; });
  return std::vector<AlVal>{
    rm2,
    al_at_c<1>(cfg),
    al_at_c<2>(cfg),
    al_at_c<3>(cfg),
    al_at_c<4>(cfg),
    al_at_c<5>(cfg),
    al_at_c<6>(cfg),
    al_at_c<7>(cfg),
  };
}

/// Look up known low-3-bit tag `0..7` for GPR `r` (treating `xzr=31` as 0), or nil if unknown.
// local
[[nodiscard]] AlVal xa_be_a64_peep_reg_tag(auto r, auto kt) {
  if (r == int64_t{31}) {
    return int64_t{0};
  } else if (al_is_null(al_tail(kt))) {
    return nullptr;
  } else {
    return xa_be_a64_peep_al_get(r, al_tail(kt));
  }
}

/// Static tag `(0..7)` for startup-initialized immutable global value slots loaded by `adr-ldr-x`, or nil.
// local
[[nodiscard]] AlVal xa_be_a64_peep_const_lbl_tag(auto lbl) {
  if (!al_is_str(lbl)) {
    return nullptr;
  } else if (al_equal(lbl, "rt_val_t") || al_truthy(xa_be_a64_str_pfx_p(lbl, "xsym_"))) {
    return int64_t{3};
  } else if (al_equal(lbl, "rt_val_empty_str")) {
    return int64_t{2};
  } else if (al_truthy(xa_be_a64_str_pfx_p(lbl, "xbig_"))) {
    return int64_t{6};
  } else {
    return nullptr;
  }
}

/// Compute updated `kt` `(const-m . tag-m)` after a single-GPR-def op in `peep-run-r6`, propagating tag-0 and user-fn const-data tags.
// local
[[nodiscard]] AlVal xa_be_a64_peep_kt_for_op(auto op, auto ins, auto d, auto kt, auto user_fn_p) {
  if (!(d < int64_t{31})) {
    return kt;
  } else {
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("adr-ldr-x"))) {
      const auto tv = al_if(al_truthy(user_fn_p), [&]() { return xa_be_a64_peep_const_lbl_tag(al_nth(int64_t{2}, ins)); }, [&]() { return nullptr; });
      if (al_is_null(tv)) {
        return xa_be_a64_peep_kt_kill(d, kt);
      } else {
        return xa_be_a64_peep_kt_set(d, al_sym("nz"), tv, kt);
      }
    } else if (al_equal(xar_case_k, al_sym("adr-lbl-add"))) {
      const auto lbl = al_nth(int64_t{2}, ins);
      const auto off = al_nth(int64_t{3}, ins);
      if (al_truthy(xa_be_a64_peep_aligned8_lbl_p(lbl)) &&
        (off >= int64_t{0}) &&
        (off <= int64_t{7})) {
        return xa_be_a64_peep_kt_set(d, al_sym("nz"), off, kt);
      } else {
        return xa_be_a64_peep_kt_kill(d, kt);
      }
    } else if (al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("sub-i"))) {
      const auto rn = al_nth(int64_t{2}, ins);
      const auto ta = al_if(((rn < int64_t{31}) && (!al_is_null(al_tail(kt)))), [&]() { return xa_be_a64_peep_al_get(rn, al_tail(kt)); }, [&]() { return nullptr; });
      if (al_is_null(ta)) {
        return xa_be_a64_peep_kt_kill(d, kt);
      } else {
        return xa_be_a64_peep_kt_set(
          d,
          nullptr,
          (al_if(al_eq(op, al_sym("sub-i")), [&]() { return al_fx_sub(ta, al_nth(int64_t{3}, ins)); }, [&]() { return al_fx_add(ta, al_nth(int64_t{3}, ins)); }) & int64_t{7}),
          kt
        );
      }
    } else if (al_equal(xar_case_k, al_sym("add-r")) || al_equal(xar_case_k, al_sym("sub-r"))) {
      const auto ta = xa_be_a64_peep_reg_tag(al_nth(int64_t{2}, ins), kt);
      const auto tb = xa_be_a64_peep_reg_tag(al_nth(int64_t{3}, ins), kt);
      if ((!al_is_null(ta)) && (!al_is_null(tb))) {
        return xa_be_a64_peep_kt_set(
          d,
          nullptr,
          (al_if(al_eq(op, al_sym("sub-r")), [&]() { return al_fx_sub(ta, tb); }, [&]() { return al_fx_add(ta, tb); }) & int64_t{7}),
          kt
        );
      } else {
        return xa_be_a64_peep_kt_kill(d, kt);
      }
    } else if (al_equal(xar_case_k, al_sym("add-r-lsl")) || al_equal(xar_case_k, al_sym("sub-r-lsl"))) {
      const auto ta = xa_be_a64_peep_reg_tag(al_nth(int64_t{2}, ins), kt);
      const auto tb = xa_be_a64_peep_reg_tag(al_nth(int64_t{3}, ins), kt);
      const auto sh = al_nth(int64_t{4}, ins);
      if ((!al_is_null(ta)) && (sh >= int64_t{3})) {
        return xa_be_a64_peep_kt_set(d, nullptr, ta, kt);
      } else if ((!al_is_null(ta)) && (!al_is_null(tb)) && (sh >= int64_t{0}) && (sh < int64_t{3})) {
        return xa_be_a64_peep_kt_set(
          d,
          nullptr,
          (al_if(al_eq(op, al_sym("sub-r-lsl")), [&]() { return al_fx_sub(ta, al_shl(tb, sh)); }, [&]() { return al_fx_add(ta, al_shl(tb, sh)); }) & int64_t{7}),
          kt
        );
      } else {
        return xa_be_a64_peep_kt_kill(d, kt);
      }
    } else if (al_equal(xar_case_k, al_sym("mul"))) {
      const auto ta = xa_be_a64_peep_reg_tag(al_nth(int64_t{2}, ins), kt);
      const auto tb = xa_be_a64_peep_reg_tag(al_nth(int64_t{3}, ins), kt);
      if (al_equal(ta, int64_t{0}) || al_equal(tb, int64_t{0})) {
        return xa_be_a64_peep_kt_set(d, nullptr, int64_t{0}, kt);
      } else if ((!al_is_null(ta)) && (!al_is_null(tb))) {
        return xa_be_a64_peep_kt_set(d, nullptr, (al_fx_mul(ta, tb) & int64_t{7}), kt);
      } else {
        return xa_be_a64_peep_kt_kill(d, kt);
      }
    } else if (al_equal(xar_case_k, al_sym("madd")) || al_equal(xar_case_k, al_sym("msub"))) {
      const auto ta = xa_be_a64_peep_reg_tag(al_nth(int64_t{2}, ins), kt);
      const auto tb = xa_be_a64_peep_reg_tag(al_nth(int64_t{3}, ins), kt);
      const auto tc = xa_be_a64_peep_reg_tag(al_nth(int64_t{4}, ins), kt);
      const auto pt = [&]() -> AlVal {
        if (al_equal(ta, int64_t{0}) || al_equal(tb, int64_t{0})) {
          return int64_t{0};
        } else if ((!al_is_null(ta)) && (!al_is_null(tb))) {
          return (al_fx_mul(ta, tb) & int64_t{7});
        } else {
          return nullptr;
        }
      }();
      if ((!al_is_null(pt)) && (!al_is_null(tc))) {
        return xa_be_a64_peep_kt_set(
          d,
          nullptr,
          (al_if(al_eq(op, al_sym("msub")), [&]() { return al_fx_sub(tc, pt); }, [&]() { return al_fx_add(tc, pt); }) & int64_t{7}),
          kt
        );
      } else {
        return xa_be_a64_peep_kt_kill(d, kt);
      }
    } else if (al_equal(xar_case_k, al_sym("and-r"))) {
      const auto ta = xa_be_a64_peep_reg_tag(al_nth(int64_t{2}, ins), kt);
      const auto tb = xa_be_a64_peep_reg_tag(al_nth(int64_t{3}, ins), kt);
      if (al_equal(ta, int64_t{0}) || al_equal(tb, int64_t{0})) {
        return xa_be_a64_peep_kt_set(d, nullptr, int64_t{0}, kt);
      } else if ((!al_is_null(ta)) && (!al_is_null(tb))) {
        return xa_be_a64_peep_kt_set(d, nullptr, (ta & tb), kt);
      } else {
        return xa_be_a64_peep_kt_kill(d, kt);
      }
    } else if (al_equal(xar_case_k, al_sym("orr-r")) || al_equal(xar_case_k, al_sym("eor-r"))) {
      const auto ta = xa_be_a64_peep_reg_tag(al_nth(int64_t{2}, ins), kt);
      const auto tb = xa_be_a64_peep_reg_tag(al_nth(int64_t{3}, ins), kt);
      if ((!al_is_null(ta)) && (!al_is_null(tb))) {
        return xa_be_a64_peep_kt_set(
          d,
          nullptr,
          al_if(al_eq(op, al_sym("orr-r")), [&]() { return (ta | tb); }, [&]() { return (ta ^ tb); }),
          kt
        );
      } else {
        return xa_be_a64_peep_kt_kill(d, kt);
      }
    } else if (al_equal(xar_case_k, al_sym("neg-r"))) {
      const auto ta = xa_be_a64_peep_reg_tag(al_nth(int64_t{2}, ins), kt);
      if (!al_is_null(ta)) {
        return xa_be_a64_peep_kt_set(d, nullptr, (al_fx_sub(int64_t{0}, ta) & int64_t{7}), kt);
      } else {
        return xa_be_a64_peep_kt_kill(d, kt);
      }
    } else if (al_equal(xar_case_k, al_sym("csel"))) {
      const auto ta = xa_be_a64_peep_reg_tag(al_nth(int64_t{2}, ins), kt);
      const auto tb = xa_be_a64_peep_reg_tag(al_nth(int64_t{3}, ins), kt);
      if ((!al_is_null(ta)) && (!al_is_null(tb)) && (ta == tb)) {
        return xa_be_a64_peep_kt_set(d, nullptr, ta, kt);
      } else {
        return xa_be_a64_peep_kt_kill(d, kt);
      }
    } else {
      return xa_be_a64_peep_kt_kill(d, kt);
    }
  }
}

/// Derive `ext-m` sign/zero-extension fact produced by a general-group op in `peep-run-r6-g7`, or nil.
// local
[[nodiscard]] AlVal xa_be_a64_peep_ext_for_op(auto op, auto ins, auto ext_m) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("csel"))) {
    return xa_be_a64_peep_join_ext(
      xa_be_a64_peep_reg_ext(al_nth(int64_t{2}, ins), ext_m),
      xa_be_a64_peep_reg_ext(al_nth(int64_t{3}, ins), ext_m)
    );
  } else if (al_equal(xar_case_k, al_sym("csinc"))) {
    if (al_nth(int64_t{3}, ins) == int64_t{31}) {
      return xa_be_a64_peep_join_ext(
        xa_be_a64_peep_reg_ext(al_nth(int64_t{2}, ins), ext_m),
        al_cons(al_sym("zext"), int64_t{0})
      );
    } else {
      return nullptr;
    }
  } else if (al_equal(xar_case_k, al_sym("csinv"))) {
    if (al_nth(int64_t{3}, ins) == int64_t{31}) {
      return xa_be_a64_peep_join_ext(
        xa_be_a64_peep_reg_ext(al_nth(int64_t{2}, ins), ext_m),
        al_cons(al_sym("sext"), int64_t{0})
      );
    } else {
      return nullptr;
    }
  } else if (al_equal(xar_case_k, al_sym("and-r"))) {
    const auto ea = xa_be_a64_peep_reg_ext(al_nth(int64_t{2}, ins), ext_m);
    const auto eb = xa_be_a64_peep_reg_ext(al_nth(int64_t{3}, ins), ext_m);
    if (al_is_pair(ea) &&
      al_eq(al_head(ea), al_sym("zext")) &&
      al_is_pair(eb) &&
      al_eq(al_head(eb), al_sym("zext"))) {
      return al_cons(al_sym("zext"), al_if((al_tail(ea) <= al_tail(eb)), [&]() { return al_tail(ea); }, [&]() { return al_tail(eb); }));
    } else if (al_is_pair(ea) && al_eq(al_head(ea), al_sym("zext"))) {
      return ea;
    } else if (al_is_pair(eb) && al_eq(al_head(eb), al_sym("zext"))) {
      return eb;
    } else {
      return nullptr;
    }
  } else if (al_equal(xar_case_k, al_sym("orr-r")) || al_equal(xar_case_k, al_sym("eor-r"))) {
    const auto ea = xa_be_a64_peep_reg_ext(al_nth(int64_t{2}, ins), ext_m);
    const auto eb = xa_be_a64_peep_reg_ext(al_nth(int64_t{3}, ins), ext_m);
    if (al_is_pair(ea) &&
      al_eq(al_head(ea), al_sym("zext")) &&
      al_is_pair(eb) &&
      al_eq(al_head(eb), al_sym("zext"))) {
      return al_cons(al_sym("zext"), al_if((al_tail(ea) >= al_tail(eb)), [&]() { return al_tail(ea); }, [&]() { return al_tail(eb); }));
    } else {
      return nullptr;
    }
  } else if (al_equal(xar_case_k, al_sym("eor-bm"))) {
    if ((al_nth(int64_t{3}, ins) == int64_t{0}) &&
      (al_nth(int64_t{4}, ins) == int64_t{0}) &&
      al_equal(xa_be_a64_peep_reg_ext(al_nth(int64_t{2}, ins), ext_m), al_cons(al_sym("zext"), int64_t{0}))) {
      return al_cons(al_sym("zext"), int64_t{0});
    } else {
      return nullptr;
    }
  } else {
    return xa_be_a64_peep_op_ext(op);
  }
}

/// Decode `-2^w` (`1 <= w <= 62`) materialized into `x16` by `orr-bm` or `movn`; return `w` or `-1`.
// local
[[nodiscard]] AlVal xa_be_a64_peep_neg_pow2_w(auto ins) {
  const auto op = al_head(ins);
  if (al_eq(op, al_sym("orr-bm")) &&
    al_equal(al_nth(int64_t{1}, ins), int64_t{16}) &&
    al_equal(al_nth(int64_t{2}, ins), int64_t{31}) &&
    al_truthy([&]() -> AlVal {
      const auto immr = al_nth(int64_t{3}, ins);
      const auto imms = al_nth(int64_t{4}, ins);
      return ((immr >= int64_t{2}) && (immr <= int64_t{63}) && (imms == al_fx_sub(immr, int64_t{1})));
    }())) {
    return al_fx_sub(int64_t{64}, al_nth(int64_t{3}, ins));
  } else if (al_eq(op, al_sym("movn")) &&
    al_equal(al_nth(int64_t{1}, ins), int64_t{16}) &&
    al_equal(al_nth(int64_t{3}, ins), int64_t{0})) {
    return xa_be_a64_imm_pow2_k(al_fx_add(al_nth(int64_t{2}, ins), int64_t{1}));
  } else {
    return int64_t{-1};
  }
}

/// True when `ins` loads `+(2^w - 1)` into `x16` (`orr-bm` or `movz`).
// local
[[nodiscard]] AlVal xa_be_a64_peep_pos_mask_w_p(auto ins, auto w) {
  const auto op = al_head(ins);
  if (al_eq(op, al_sym("orr-bm")) &&
    al_equal(al_nth(int64_t{1}, ins), int64_t{16}) &&
    al_equal(al_nth(int64_t{2}, ins), int64_t{31}) &&
    al_equal(al_nth(int64_t{3}, ins), int64_t{0}) &&
    al_equal(al_nth(int64_t{4}, ins), al_fx_sub(w, int64_t{1}))) {
    return true;
  } else if (al_eq(op, al_sym("movz")) &&
    al_equal(al_nth(int64_t{1}, ins), int64_t{16}) &&
    al_equal(al_nth(int64_t{3}, ins), int64_t{0})) {
    return (xa_be_a64_imm_pow2_k(al_fx_add(al_nth(int64_t{2}, ins), int64_t{1})) == w);
  } else {
    return nullptr;
  }
}

/// Fuse signed bit-width range check `r < -2^w || r > 2^w - 1` (`1 <= w <= 62`, e.g. `i32` `w=31`, fixnum `w=60`)
/// from 6 insns / 2 branches into 3 insns / 1 branch: `(sbfm 16 r 0 w); (cmp-r r 16); (bcond "ne"|"eq" tgt)`.
[[nodiscard]] AlVal xa_be_a64_peep_fold_swidth_range(auto ins, auto r1, auto flag_m, auto x16_ok_p, auto copy_m) {
  const auto w = al_if(al_truthy(x16_ok_p), [&]() { return xa_be_a64_peep_neg_pow2_w(ins); }, [&]() { return int64_t{-1}; });
  if ((w < int64_t{1}) ||
    (!(al_is_pair(r1) &&
      al_is_pair(al_tail(r1)) &&
      al_is_pair(al_tail(al_tail(r1))) &&
      al_is_pair(al_tail(al_tail(al_tail(r1))))))) {
    return nullptr;
  } else {
    const auto cm1 = al_if(al_is_null(copy_m), [&]() { return nullptr; }, [&]() { return xa_be_a64_peep_al_del_copy(int64_t{16}, copy_m, nullptr); });
    const auto c1 = al_nth(int64_t{0}, r1);
    const auto b1 = al_nth(int64_t{1}, r1);
    const auto r0 = [&]() -> AlVal {
      if (al_eq(al_head(c1), al_sym("cmp-r")) &&
        al_equal(al_nth(int64_t{2}, c1), int64_t{16}) &&
        (al_nth(int64_t{1}, c1) < int64_t{29}) &&
        (!(al_nth(int64_t{1}, c1) == int64_t{16}))) {
        return xa_be_a64_peep_cp_reg(al_nth(int64_t{1}, c1), cm1);
      } else {
        return int64_t{-1};
      }
    }();
    const auto r = al_if(((r0 >= int64_t{0}) && (r0 < int64_t{29}) && (!(r0 == int64_t{16}))), [&]() { return r0; }, [&]() { return int64_t{-1}; });
    if ((r < int64_t{0}) ||
      (!(al_eq(al_head(b1), al_sym("bcond")))) ||
      (!(al_equal(al_nth(int64_t{1}, b1), "lt") || al_equal(al_nth(int64_t{1}, b1), "l")))) {
      return nullptr;
    } else {
      const auto l_out = al_nth(int64_t{2}, b1);
      const auto after1 = al_tail(al_tail(r1));
      const auto i3 = al_head(after1);
      const auto hi_pair = [&]() -> AlVal {
        if (al_is_pair(al_tail(after1)) &&
          al_is_pair(al_tail(al_tail(after1))) &&
          al_truthy(xa_be_a64_peep_pos_mask_w_p(i3, w)) &&
          al_eq(al_head(al_head(al_tail(after1))), al_sym("cmp-r")) &&
          al_equal(al_nth(int64_t{2}, al_head(al_tail(after1))), int64_t{16}) &&
          (xa_be_a64_peep_cp_reg(al_nth(int64_t{1}, al_head(al_tail(after1))), cm1) == r) &&
          al_eq(al_head(al_head(al_tail(al_tail(after1)))), al_sym("bcond"))) {
          return al_cons(al_head(al_tail(al_tail(after1))), al_tail(al_tail(al_tail(after1))));
        } else if ((w <= int64_t{12}) &&
          al_is_pair(al_tail(after1)) &&
          al_eq(al_head(i3), al_sym("cmp-i")) &&
          (xa_be_a64_peep_cp_reg(al_nth(int64_t{1}, i3), cm1) == r) &&
          (al_nth(int64_t{2}, i3) == al_fx_sub(al_shl(int64_t{1}, w), int64_t{1})) &&
          al_eq(al_head(al_head(al_tail(after1))), al_sym("bcond"))) {
          return al_cons(al_head(al_tail(after1)), al_tail(al_tail(after1)));
        } else {
          return nullptr;
        }
      }();
      if (al_is_null(hi_pair)) {
        return nullptr;
      } else {
        const auto b2 = al_head(hi_pair);
        const auto tail0 = al_tail(hi_pair);
        const auto cc2 = al_nth(int64_t{1}, b2);
        const auto l_tgt = al_nth(int64_t{2}, b2);
        const auto tail1 = xa_be_a64_peep_range_skip_b(tail0, l_out);
        if ((al_equal(cc2, "gt") || al_equal(cc2, "g")) &&
          al_equal(l_tgt, l_out) &&
          al_truthy(xa_be_a64_peep_flags_dead_both_p(tail0, l_out, flag_m)) &&
          al_truthy(xa_be_a64_peep_x16_dead_tail_p(tail0, x16_ok_p, int64_t{12}))) {
          return al_cons(al_list(al_sym("sbfm"), int64_t{16}, r, int64_t{0}, w), al_cons(al_list(al_sym("cmp-r"), r, int64_t{16}), al_cons(al_list(al_sym("bcond"), "ne", l_out), tail0)));
        } else if (al_equal(cc2, "le") &&
          al_truthy(xa_be_a64_peep_leading_lbl_p(tail1, l_out)) &&
          al_truthy(xa_be_a64_peep_flags_dead_both_p(tail1, l_tgt, flag_m)) &&
          al_truthy(xa_be_a64_peep_x16_dead_tail_p(tail1, x16_ok_p, int64_t{12}))) {
          return al_cons(al_list(al_sym("sbfm"), int64_t{16}, r, int64_t{0}, w), al_cons(al_list(al_sym("cmp-r"), r, int64_t{16}), al_cons(al_list(al_sym("bcond"), "eq", l_tgt), tail1)));
        } else if (al_equal(cc2, "le") &&
          al_is_pair(tail0) &&
          al_eq(al_head(al_head(tail0)), al_sym("b")) &&
          al_equal(al_head(al_tail(al_head(tail0))), l_out) &&
          al_truthy(xa_be_a64_peep_flags_dead_both_p(tail0, l_tgt, flag_m)) &&
          al_truthy(xa_be_a64_peep_x16_dead_tail_p(tail0, x16_ok_p, int64_t{12}))) {
          return al_cons(al_list(al_sym("sbfm"), int64_t{16}, r, int64_t{0}, w), al_cons(al_list(al_sym("cmp-r"), r, int64_t{16}), al_cons(al_list(al_sym("bcond"), "eq", l_tgt), tail0)));
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Return an NZCV 4-bit immediate (`N=8, Z=4, C=2, V=1`) that forces condition `cc` to evaluate TRUE, or nil if unsupported.
// local
[[nodiscard]] AlVal xa_be_a64_peep_cc_nzcv_true(auto cc) {
  if (al_equal(cc, "eq") ||
    al_equal(cc, "e") ||
    al_equal(cc, "le") ||
    al_equal(cc, "ls") ||
    al_equal(cc, "be")) {
    return int64_t{4};
  } else if (al_equal(cc, "ne") ||
    al_equal(cc, "ge") ||
    al_equal(cc, "gt") ||
    al_equal(cc, "g") ||
    al_equal(cc, "cc") ||
    al_equal(cc, "lo") ||
    al_equal(cc, "b") ||
    al_equal(cc, "pl")) {
    return int64_t{0};
  } else if (al_equal(cc, "lt") || al_equal(cc, "l") || al_equal(cc, "mi")) {
    return int64_t{8};
  } else if (al_equal(cc, "cs") ||
    al_equal(cc, "hs") ||
    al_equal(cc, "ae") ||
    al_equal(cc, "hi") ||
    al_equal(cc, "a")) {
    return int64_t{2};
  } else {
    return nullptr;
  }
}

/// Fuse two same-target branches `(bcond cc1 tgt) (cmp-i r2 imm5) (bcond cc2 tgt)` (`0 <= imm5 <= 31`) or
/// `(bcond cc1 tgt) (cbz/cbnz r2 tgt)` into one branchless `(ccmp-i r2 imm5 nzcv (inv cc1)) (bcond cc2 tgt)`.
[[nodiscard]] AlVal xa_be_a64_peep_fold_ccmp(auto ins, auto r1, auto flag_m, auto copy_m) {
  if ((!(al_eq(al_head(ins), al_sym("bcond")))) || al_is_null(flag_m) || (!al_is_pair(r1))) {
    return nullptr;
  } else {
    const auto cc1 = al_nth(int64_t{1}, ins);
    const auto tgt = al_nth(int64_t{2}, ins);
    const auto inv1 = al_if((xa_be_a64_cc_code(cc1) < int64_t{14}), [&]() { return xa_be_a64_invert_cc(cc1); }, [&]() { return nullptr; });
    const auto i1 = al_head(r1);
    const auto op1 = al_head(i1);
    if (al_is_null(inv1)) {
      return nullptr;
    } else if (al_eq(op1, al_sym("cmp-i")) &&
      (al_nth(int64_t{1}, i1) < int64_t{31}) &&
      (al_nth(int64_t{2}, i1) >= int64_t{0}) &&
      (al_nth(int64_t{2}, i1) <= int64_t{31}) &&
      al_is_pair(al_tail(r1)) &&
      al_eq(al_head(al_head(al_tail(r1))), al_sym("bcond")) &&
      al_equal(al_nth(int64_t{2}, al_head(al_tail(r1))), tgt)) {
      const auto b2 = al_head(al_tail(r1));
      const auto cc2 = al_nth(int64_t{1}, b2);
      const auto nzcv = xa_be_a64_peep_cc_nzcv_true(cc2);
      const auto tail = al_tail(al_tail(r1));
      const auto r2 = xa_be_a64_peep_cp_reg(al_nth(int64_t{1}, i1), copy_m);
      if ((!al_is_null(nzcv)) &&
        (r2 < int64_t{31}) &&
        al_truthy(xa_be_a64_peep_flags_dead_both_p(tail, tgt, flag_m))) {
        return al_cons(al_list(al_sym("ccmp-i"), r2, al_nth(int64_t{2}, i1), nzcv, inv1), al_cons(b2, tail));
      } else {
        return nullptr;
      }
    } else if ((al_eq(op1, al_sym("cbz")) || al_eq(op1, al_sym("cbnz"))) &&
      (al_nth(int64_t{1}, i1) < int64_t{31}) &&
      al_equal(al_nth(int64_t{2}, i1), tgt)) {
      const auto tail = al_tail(r1);
      const auto r2 = xa_be_a64_peep_cp_reg(al_nth(int64_t{1}, i1), copy_m);
      const auto is_z = al_eq(op1, al_sym("cbz"));
      if ((r2 < int64_t{31}) && al_truthy(xa_be_a64_peep_flags_dead_both_p(tail, tgt, flag_m))) {
        return al_cons(al_list(
          al_sym("ccmp-i"),
          r2,
          int64_t{0},
          (al_truthy(is_z) ? int64_t{4} : int64_t{0}),
          inv1
        ), al_cons(al_list(al_sym("bcond"), (al_truthy(is_z) ? "eq" : "ne"), tgt), tail));
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Collect labels referenced by non-branch forms (`adr-lbl`/`u64-lbl`/`addr`/etc.) that must not be deduplicated.
// local
[[nodiscard]] AlVal xa_be_a64_peep_trap_nonbr_refs(auto xs, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("u64-lbl")) || al_equal(xar_case_k, al_sym("addr"))) {
      return xa_be_a64_peep_trap_nonbr_refs(al_tail(xs), al_put(m, al_nth(int64_t{1}, ins), true));
    } else if (al_equal(xar_case_k, al_sym("bl"))) {
      return xa_be_a64_peep_trap_nonbr_refs(
        al_tail(xs),
        al_if(al_truthy(xa_be_a64_peep_local_lbl_p(al_nth(int64_t{1}, ins))), [&]() { return al_put(m, al_nth(int64_t{1}, ins), true); }, [&]() { return m; })
      );
    } else if (al_equal(xar_case_k, al_sym("adr-lbl")) || al_equal(xar_case_k, al_sym("adr-lbl-add")) || al_equal(xar_case_k, al_sym("adr-ldr-x")) || al_equal(xar_case_k, al_sym("adr-ldr-w")) || al_equal(xar_case_k, al_sym("adr-ldr-h")) || al_equal(xar_case_k, al_sym("adr-ldr-b")) || al_equal(xar_case_k, al_sym("adrp-lbl")) || al_equal(xar_case_k, al_sym("adrp-add-lbl")) || al_equal(xar_case_k, al_sym("adrp-ldr-lbl"))) {
      return xa_be_a64_peep_trap_nonbr_refs(al_tail(xs), al_put(m, al_nth(int64_t{2}, ins), true));
    } else if (al_equal(xar_case_k, al_sym("adr-str-x")) || al_equal(xar_case_k, al_sym("adr-str-w")) || al_equal(xar_case_k, al_sym("adr-str-h")) || al_equal(xar_case_k, al_sym("adr-str-b")) || al_equal(xar_case_k, al_sym("adrp-str-lbl"))) {
      return xa_be_a64_peep_trap_nonbr_refs(al_tail(xs), al_put(m, al_nth(int64_t{3}, ins), true));
    } else {
      return xa_be_a64_peep_trap_nonbr_refs(al_tail(xs), m);
    }
  }
}

/// True when `lbl` is a verified noreturn trap target safe inside a deduplicated cold `(brk ...)` stub.
// local
[[nodiscard]] AlVal xa_be_a64_peep_trap_bl_ok_p(auto lbl) {
  return al_and(
    al_is_str(lbl),
    [&]() -> AlVal {
      return al_and(
        (!(al_equal(lbl, "rt_err_i64_msg"))),
        [&]() -> AlVal {
          return al_or(
            xa_be_a64_peep_noreturn_trap_p(lbl),
            [&]() -> AlVal {
              return al_or(
                xa_be_a64_str_pfx_p(lbl, "rt_err_"),
                [&]() -> AlVal {
                  return (al_equal(lbl, "rt_b_error") ||
                    al_equal(lbl, "rt_fatal_str") ||
                    al_equal(lbl, "rt_fx_ovf") ||
                    al_equal(lbl, "rt_type_err") ||
                    al_equal(lbl, "rt_bad_ret") ||
                    al_equal(lbl, "rt_error") ||
                    al_equal(lbl, "rt_unwind_return"));
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Extract a short (`1..6` insns) branch-free noreturn trap body ending in `(brk ...)` starting at `xs`; returns `(body . after)` or nil.
// local
[[nodiscard]] AlVal xa_be_a64_peep_trap_take(auto xs, auto acc, auto n) {
  if (al_is_null(xs) || (n >= int64_t{6})) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("brk"))) {
      return al_cons(al_reverse(al_cons(ins, acc)), al_tail(xs));
    } else if (al_eq(op, al_sym("lbl")) ||
      al_eq(op, al_sym("b")) ||
      al_eq(op, al_sym("b-far")) ||
      al_eq(op, al_sym("bcond")) ||
      al_eq(op, al_sym("bcond-far")) ||
      al_eq(op, al_sym("cbz")) ||
      al_eq(op, al_sym("cbnz")) ||
      al_eq(op, al_sym("cbz-far")) ||
      al_eq(op, al_sym("cbnz-far")) ||
      al_eq(op, al_sym("tbz")) ||
      al_eq(op, al_sym("tbnz")) ||
      al_eq(op, al_sym("tbz-far")) ||
      al_eq(op, al_sym("tbnz-far")) ||
      al_eq(op, al_sym("ret")) ||
      al_eq(op, al_sym("br")) ||
      al_eq(op, al_sym("blr")) ||
      (al_eq(op, al_sym("bl")) &&
        (!(al_truthy(xa_be_a64_peep_trap_bl_ok_p(al_nth(int64_t{1}, ins))))))) {
      return nullptr;
    } else {
      return xa_be_a64_peep_trap_take(al_tail(xs), al_cons(ins, acc), al_fx_add(n, int64_t{1}));
    }
  }
}

/// Scan `xs` for identical unreachable-by-fallthrough local-labeled `(brk ...)` cold stubs, building `dup-m` (`L_dup -> L_first`).
// local
[[nodiscard]] AlVal xa_be_a64_peep_trap_scan(auto xs, auto dead_ft, auto nonbr_m, auto seen_m, auto dup_m) {
  if (al_is_null(xs)) {
    return dup_m;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    if (al_truthy(dead_ft) &&
      al_eq(op, al_sym("lbl")) &&
      al_truthy(xa_be_a64_peep_local_lbl_p(al_nth(int64_t{1}, ins))) &&
      (!(al_has(nonbr_m, al_nth(int64_t{1}, ins))))) {
      const auto tk = xa_be_a64_peep_trap_take(r1, nullptr, int64_t{0});
      if (al_is_null(tk)) {
        return xa_be_a64_peep_trap_scan(r1, nullptr, nonbr_m, seen_m, dup_m);
      } else {
        const auto l = al_nth(int64_t{1}, ins);
        const auto body = al_head(tk);
        const auto first = al_get(seen_m, body);
        if (al_is_null(first)) {
          return xa_be_a64_peep_trap_scan(al_tail(tk), true, nonbr_m, al_put(seen_m, body, l), dup_m);
        } else {
          return xa_be_a64_peep_trap_scan(al_tail(tk), true, nonbr_m, seen_m, al_put(dup_m, l, first));
        }
      }
    } else {
      const auto dft1 = (al_eq(op, al_sym("b")) ||
        al_eq(op, al_sym("b-far")) ||
        al_eq(op, al_sym("ret")) ||
        al_eq(op, al_sym("brk")));
      return xa_be_a64_peep_trap_scan(r1, dft1, nonbr_m, seen_m, dup_m);
    }
  }
}

/// Rewrite branch targets through `dup-m` and drop deduplicated unreachable `(lbl L_dup) ... (brk ...)` stubs.
// local
[[nodiscard]] AlVal xa_be_a64_peep_trap_rw(auto xs, auto dup_m, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    if (al_eq(op, al_sym("lbl")) && al_has(dup_m, al_nth(int64_t{1}, ins))) {
      const auto tk = xa_be_a64_peep_trap_take(r1, nullptr, int64_t{0});
      if (al_is_null(tk)) {
        return xa_be_a64_peep_trap_rw(r1, dup_m, al_cons(ins, acc));
      } else {
        return xa_be_a64_peep_trap_rw(al_tail(tk), dup_m, acc);
      }
    } else if (al_eq(op, al_sym("b")) || al_eq(op, al_sym("b-far"))) {
      const auto hit = al_get(dup_m, al_nth(int64_t{1}, ins));
      return xa_be_a64_peep_trap_rw(
        r1,
        dup_m,
        al_cons(al_if(al_is_null(hit), [&]() { return ins; }, [&]() { return al_list(op, hit); }), acc)
      );
    } else if (al_eq(op, al_sym("bcond")) ||
      al_eq(op, al_sym("bcond-far")) ||
      al_eq(op, al_sym("cbz")) ||
      al_eq(op, al_sym("cbz-far")) ||
      al_eq(op, al_sym("cbnz")) ||
      al_eq(op, al_sym("cbnz-far"))) {
      const auto hit = al_get(dup_m, al_nth(int64_t{2}, ins));
      return xa_be_a64_peep_trap_rw(
        r1,
        dup_m,
        al_cons(al_if(al_is_null(hit), [&]() { return ins; }, [&]() { return al_list(op, al_nth(int64_t{1}, ins), hit); }), acc)
      );
    } else if (al_eq(op, al_sym("tbz")) ||
      al_eq(op, al_sym("tbz-far")) ||
      al_eq(op, al_sym("tbnz")) ||
      al_eq(op, al_sym("tbnz-far"))) {
      const auto hit = al_get(dup_m, al_nth(int64_t{3}, ins));
      return xa_be_a64_peep_trap_rw(
        r1,
        dup_m,
        al_cons(al_if(al_is_null(hit), [&]() { return ins; }, [&]() { return al_list(op, al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), hit); }), acc)
      );
    } else {
      return xa_be_a64_peep_trap_rw(r1, dup_m, al_cons(ins, acc));
    }
  }
}

/// True when store `ins` writes any byte of the TC catch-record top `[x28 + 208, x28 + 216)`.
// local
[[nodiscard]] AlVal xa_be_a64_peep_ctop_store_p(auto ins) {
  const auto op = al_head(ins);
  const auto w = [&]() -> AlVal {
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("str-d")) || al_equal(xar_case_k, al_sym("stur-d"))) {
      return int64_t{8};
    } else if (al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("str-s")) || al_equal(xar_case_k, al_sym("stur-s"))) {
      return int64_t{4};
    } else if (al_equal(xar_case_k, al_sym("str-h")) || al_equal(xar_case_k, al_sym("stur-h"))) {
      return int64_t{2};
    } else if (al_equal(xar_case_k, al_sym("str-b")) || al_equal(xar_case_k, al_sym("stur-b"))) {
      return int64_t{1};
    } else if (al_equal(xar_case_k, al_sym("str-q")) || al_equal(xar_case_k, al_sym("stur-q")) || al_equal(xar_case_k, al_sym("stp-off")) || al_equal(xar_case_k, al_sym("stp-d-off"))) {
      return int64_t{16};
    } else if (al_equal(xar_case_k, al_sym("stp-q-off"))) {
      return int64_t{32};
    } else {
      return int64_t{0};
    }
  }();
  const auto pp = (al_eq(op, al_sym("stp-off")) ||
    al_eq(op, al_sym("stp-d-off")) ||
    al_eq(op, al_sym("stp-q-off")));
  const auto o = [&]() -> AlVal {
    if (w == int64_t{0}) {
      return int64_t{0};
    } else if (!al_truthy(pp)) {
      return al_nth(int64_t{3}, ins);
    } else if (al_eq(op, al_sym("stp-q-off"))) {
      return al_fx_mul(al_nth(int64_t{4}, ins), int64_t{16});
    } else {
      return al_fx_mul(al_nth(int64_t{4}, ins), int64_t{8});
    }
  }();
  return ((w > int64_t{0}) &&
    al_equal(al_if(al_truthy(pp), [&]() { return al_nth(int64_t{3}, ins); }, [&]() { return al_nth(int64_t{2}, ins); }), int64_t{28}) &&
    (o < int64_t{216}) &&
    (al_fx_add(o, w) > int64_t{208}));
}

/// True when `xs` writes the TC catch-record top `[x28 + 208]`, disabling trap deduplication across handler depths.
// local
[[nodiscard]] AlVal xa_be_a64_peep_has_catch_top_p(auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_truthy(xa_be_a64_peep_ctop_store_p(al_head(xs)))) {
    return true;
  } else {
    return xa_be_a64_peep_has_catch_top_p(al_tail(xs));
  }
}

/// Deduplicate identical local-labeled cold `(brk ...)` trap stubs inside a function (zero-alloc when <2 `brk`s or no dups).
[[nodiscard]] AlVal xa_be_a64_peep_dedup_traps(auto xs) {
  if ((xa_be_a64_ir_count_op_loop(xs, al_sym("brk"), int64_t{0}) < int64_t{2}) ||
    al_truthy(xa_be_a64_peep_has_catch_top_p(xs))) {
    return xs;
  } else {
    const auto nonbr_m = xa_be_a64_peep_trap_nonbr_refs(xs, AlMap{});
    const auto dup_m = xa_be_a64_peep_trap_scan(xs, nullptr, nonbr_m, AlMap{}, AlMap{});
    if (al_len(dup_m) == int64_t{0}) {
      return xs;
    } else {
      return xa_be_a64_peep_trap_rw(xs, dup_m, nullptr);
    }
  }
}

/// Public wrapper for signed range-check fusion with empty `copy-m`.
[[nodiscard]] AlVal xa_be_a64_peep_fold_range(auto r, auto lo, auto r1, auto ref_m, auto flag_m, auto x16_ok_p) {
  return xa_be_a64_peep_fold_range_cm(r, lo, r1, ref_m, flag_m, x16_ok_p, nullptr);
}

/// Record/intersect forward-only incoming edge state `(copy and slot ext const tag csig mvclr)` at local label `tgt`.
/// Strip `x16`/`x17` from every register-tracked map to preserve strict intra-block scratch register discipline.
[[nodiscard]] AlVal xa_be_a64_peep_record_edge(auto tgt, auto copy_m, auto and_m, auto slot_m, auto ext_m, auto kt, auto cmp_sig, auto mvclr_p, auto back_m, auto edge_m) {
  if ((!al_truthy(xa_be_a64_peep_local_lbl_p(tgt))) || al_has(back_m, tgt)) {
    return edge_m;
  } else {
    const auto cm0 = [&]() -> AlVal {
      if (al_is_null(copy_m)) {
        return nullptr;
      } else {
        return xa_be_a64_peep_al_del_copy(
          int64_t{17},
          xa_be_a64_peep_al_del_copy(int64_t{16}, copy_m, nullptr),
          nullptr
        );
      }
    }();
    const auto am0 = [&]() -> AlVal {
      if (al_is_null(and_m)) {
        return nullptr;
      } else {
        return xa_be_a64_peep_al_del_and(
          int64_t{17},
          xa_be_a64_peep_al_del_and(int64_t{16}, and_m, nullptr),
          nullptr
        );
      }
    }();
    const auto sm0 = [&]() -> AlVal {
      if (al_is_null(slot_m)) {
        return nullptr;
      } else {
        return xa_be_a64_peep_al_del_slot_reg(
          int64_t{17},
          xa_be_a64_peep_al_del_slot_reg(int64_t{16}, slot_m, nullptr),
          nullptr
        );
      }
    }();
    const auto em0 = [&]() -> AlVal {
      if (al_is_null(ext_m)) {
        return nullptr;
      } else {
        return xa_be_a64_peep_al_del_ext(
          int64_t{17},
          xa_be_a64_peep_al_del_ext(int64_t{16}, ext_m, nullptr),
          nullptr
        );
      }
    }();
    const auto kc0 = xa_be_a64_peep_al_del_key(
      int64_t{17},
      xa_be_a64_peep_al_del_key(int64_t{16}, al_head(kt))
    );
    const auto kt0 = xa_be_a64_peep_al_del_key(
      int64_t{17},
      xa_be_a64_peep_al_del_key(int64_t{16}, al_tail(kt))
    );
    const auto cs0 = xa_be_a64_peep_csig_kill(int64_t{17}, xa_be_a64_peep_csig_kill(int64_t{16}, cmp_sig));
    if (!(al_has(edge_m, tgt))) {
      return al_put(edge_m, tgt, al_list(cm0, am0, sm0, em0, kc0, kt0, cs0, mvclr_p));
    } else {
      const auto prev = al_get(edge_m, tgt);
      return al_put(edge_m, tgt, al_list(
        xa_be_a64_peep_al_isect(al_nth(int64_t{0}, prev), cm0, nullptr),
        xa_be_a64_peep_al_isect(al_nth(int64_t{1}, prev), am0, nullptr),
        xa_be_a64_peep_al_isect(al_nth(int64_t{2}, prev), sm0, nullptr),
        xa_be_a64_peep_al_isect(al_nth(int64_t{3}, prev), em0, nullptr),
        xa_be_a64_peep_const_isect(al_nth(int64_t{4}, prev), kc0, nullptr),
        xa_be_a64_peep_al_isect(al_nth(int64_t{5}, prev), kt0, nullptr),
        al_if(al_equal(al_nth(int64_t{6}, prev), cs0), [&]() { return cs0; }, [&]() { return nullptr; }),
        al_and(al_nth(int64_t{7}, prev), [&]() -> AlVal { return mvclr_p; })
      ));
    }
  }
}

/// Derive branch-sensitive `(taken-kt . fall-kt)` for `(bcond cc tgt)` using `cmp-sig` and `and-m`.
[[nodiscard]] AlVal xa_be_a64_peep_refine_bcond(auto cc, auto cmp_sig, auto and_m, auto kt) {
  if (al_is_null(cmp_sig)) {
    return al_cons(kt, kt);
  } else {
    const auto ci = al_nth(int64_t{0}, cmp_sig);
    const auto cop = al_head(ci);
    if (al_eq(cop, al_sym("cmp-i")) && (al_nth(int64_t{1}, ci) < int64_t{31})) {
      const auto r = al_nth(int64_t{1}, ci);
      const auto imm = al_nth(int64_t{2}, ci);
      const auto am_hit = al_if(((imm >= int64_t{0}) && (imm <= int64_t{7}) && (!al_is_null(and_m))), [&]() { return xa_be_a64_peep_al_get(r, and_m); }, [&]() { return nullptr; });
      const auto tag_base = [&]() -> AlVal {
        if (al_is_pair(am_hit) &&
          al_eq(al_nth(int64_t{1}, am_hit), al_sym("and-bm")) &&
          al_equal(al_nth(int64_t{2}, am_hit), int64_t{0}) &&
          al_equal(al_nth(int64_t{3}, am_hit), int64_t{2})) {
          return al_nth(int64_t{0}, am_hit);
        } else {
          return int64_t{-1};
        }
      }();
      const auto eq_kt0 = xa_be_a64_peep_kt_set(r, imm, (imm & int64_t{7}), kt);
      const auto eq_kt = [&]() -> AlVal {
        if (tag_base >= int64_t{0}) {
          return xa_be_a64_peep_kt_set(
            tag_base,
            xa_be_a64_peep_al_get(tag_base, al_head(eq_kt0)),
            imm,
            eq_kt0
          );
        } else {
          return eq_kt0;
        }
      }();
      const auto ne_kt = al_if(((imm == int64_t{0}) && al_is_null(xa_be_a64_peep_al_get(r, al_head(kt)))), [&]() { return xa_be_a64_peep_kt_set(r, al_sym("nz"), xa_be_a64_peep_al_get(r, al_tail(kt)), kt); }, [&]() { return kt; });
      if (al_equal(cc, "eq") || al_equal(cc, "e")) {
        return al_cons(eq_kt, ne_kt);
      } else if (al_equal(cc, "ne")) {
        return al_cons(ne_kt, eq_kt);
      } else {
        return al_cons(kt, kt);
      }
    } else if (al_eq(cop, al_sym("tst-bm")) &&
      (al_nth(int64_t{1}, ci) < int64_t{31}) &&
      al_equal(al_nth(int64_t{2}, ci), int64_t{0}) &&
      al_equal(al_nth(int64_t{3}, ci), int64_t{2})) {
      const auto r = al_nth(int64_t{1}, ci);
      const auto z_kt0 = xa_be_a64_peep_kt_set(r, xa_be_a64_peep_al_get(r, al_head(kt)), int64_t{0}, kt);
      const auto ohit = al_if(al_is_null(and_m), [&]() { return nullptr; }, [&]() { return xa_be_a64_peep_al_get(r, and_m); });
      const auto z_kt = [&]() -> AlVal {
        if (al_is_pair(ohit) && al_eq(al_nth(int64_t{1}, ohit), al_sym("orr-r"))) {
          const auto ra = al_nth(int64_t{0}, ohit);
          const auto rb = al_nth(int64_t{2}, ohit);
          const auto kt1 = xa_be_a64_peep_kt_set(ra, xa_be_a64_peep_al_get(ra, al_head(z_kt0)), int64_t{0}, z_kt0);
          return xa_be_a64_peep_kt_set(rb, xa_be_a64_peep_al_get(rb, al_head(kt1)), int64_t{0}, kt1);
        } else {
          return z_kt0;
        }
      }();
      if (al_equal(cc, "eq") || al_equal(cc, "e")) {
        return al_cons(z_kt, kt);
      } else if (al_equal(cc, "ne")) {
        return al_cons(kt, z_kt);
      } else {
        return al_cons(kt, kt);
      }
    } else {
      return al_cons(kt, kt);
    }
  }
}

/// Update `kt` after an `and-bm`/`and-bm0` instruction (propagating tag-extract constants, cleared low-3-bit tag0, or preserved low tags).
// local
[[nodiscard]] AlVal xa_be_a64_peep_kt_and_bm(auto op, auto d, auto rn, auto immr, auto imms, auto kt) {
  const auto rt = al_if(((rn < int64_t{31}) && (!al_is_null(al_tail(kt)))), [&]() { return xa_be_a64_peep_al_get(rn, al_tail(kt)); }, [&]() { return nullptr; });
  if (al_eq(op, al_sym("and-bm")) &&
    (immr == int64_t{0}) &&
    (imms == int64_t{2}) &&
    (!al_is_null(rt))) {
    return xa_be_a64_peep_kt_set(d, rt, rt, kt);
  } else if (al_eq(op, al_sym("and-bm")) &&
    (immr >= int64_t{1}) &&
    (immr <= int64_t{61}) &&
    (imms == al_fx_sub(immr, int64_t{1}))) {
    return xa_be_a64_peep_kt_set(d, nullptr, int64_t{0}, kt);
  } else if (al_eq(op, al_sym("and-bm")) &&
    (immr == int64_t{0}) &&
    (imms >= int64_t{2}) &&
    (!al_is_null(rt))) {
    return xa_be_a64_peep_kt_set(d, nullptr, rt, kt);
  } else {
    return xa_be_a64_peep_kt_kill(d, kt);
  }
}

/// Single-pass O(n) forward AArch64 peephole optimizer with forward-edge state intersection (`edge-m`),
/// branch-sensitive `const-m`/`tag-m` propagation, static branch folding, compare-branch jump threading,
/// signed range-check fusion, `[x28+224]` clear tracking, and `fpd-env` x29-derived alias tracking.
/// `cfg` is `(vec ref-m flag-m ret1-m back-m sv-m x16-ok-p [cmpbr-m])`.
[[nodiscard]] AlVal xa_be_a64_peep_run_r6(auto xs, auto cfg, auto safe_slot_min, auto fpd_env, auto fpd, auto copy_m, auto and_m, auto slot_m0, auto qslot_m0, auto ext_m, auto kt, auto cmp_sig, auto mvclr_p, auto edge_m, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_null(acc) && (al_len(cfg) == int64_t{6})) {
    return xa_be_a64_peep_run_r6(
      xs,
      xa_be_a64_peep_cfg_upgrade(xs, cfg),
      safe_slot_min,
      fpd_env,
      fpd,
      copy_m,
      and_m,
      slot_m0,
      qslot_m0,
      ext_m,
      kt,
      cmp_sig,
      mvclr_p,
      edge_m,
      acc
    );
  } else {
    const auto ins0 = al_head(xs);
    const auto ins = al_if(al_is_null(copy_m), [&]() { return ins0; }, [&]() { return xa_be_a64_peep_copy_prop_fpd(ins0, copy_m, fpd); });
    const auto r1 = al_tail(xs);
    const auto op = al_head(ins);
    const auto fpd_hit = al_and(
      (!(fpd == int64_t{0})),
      [&]() -> AlVal {
        return xa_be_a64_peep_fpd_store_hit_p(ins, fpd);
      }
    );
    const auto slot_m = al_if(al_truthy(fpd_hit), [&]() { return nullptr; }, [&]() { return slot_m0; });
    const auto qslot_m = al_if(al_truthy(fpd_hit), [&]() { return nullptr; }, [&]() { return qslot_m0; });
    const auto fpd1 = al_if(al_is_null(fpd_env), [&]() { return int64_t{0}; }, [&]() { return xa_be_a64_peep_fpd_step(ins, fpd, fpd_env, safe_slot_min); });
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("lbl"))) {
      const auto lbl = al_head(al_tail(ins));
      const auto ref_m = al_at_c<0>(cfg);
      const auto back_m = al_at_c<3>(cfg);
      const auto fall_p = (al_is_null(acc) ||
        (!(al_truthy([&]() -> AlVal {
          const auto xar_case_k_2 = al_head(al_head(acc));
          if (al_equal(xar_case_k_2, al_sym("b")) || al_equal(xar_case_k_2, al_sym("b-far")) || al_equal(xar_case_k_2, al_sym("ret")) || al_equal(xar_case_k_2, al_sym("brk")) || al_equal(xar_case_k_2, al_sym("br"))) {
            return true;
          } else {
            return nullptr;
          }
        }()))));
      const auto acc1 = xa_be_a64_peep_trim_acc_lbl(acc, lbl);
      if (al_truthy(xa_be_a64_peep_local_lbl_p(lbl)) && (!(al_has(ref_m, lbl)))) {
        return xa_be_a64_peep_run_r6(
          r1,
          cfg,
          safe_slot_min,
          fpd_env,
          fpd1,
          copy_m,
          and_m,
          slot_m,
          qslot_m,
          ext_m,
          kt,
          cmp_sig,
          mvclr_p,
          edge_m,
          acc1
        );
      } else if (al_truthy(xa_be_a64_peep_local_lbl_p(lbl)) &&
        (!(al_has(back_m, lbl))) &&
        al_has(edge_m, lbl)) {
        const auto ec = al_get(edge_m, lbl);
        const auto cm_in = al_if(al_truthy(fall_p), [&]() { return xa_be_a64_peep_al_isect(copy_m, al_nth(int64_t{0}, ec), nullptr); }, [&]() { return al_nth(int64_t{0}, ec); });
        const auto am_in = al_if(al_truthy(fall_p), [&]() { return xa_be_a64_peep_al_isect(and_m, al_nth(int64_t{1}, ec), nullptr); }, [&]() { return al_nth(int64_t{1}, ec); });
        const auto sm_in = al_if(al_truthy(fall_p), [&]() { return xa_be_a64_peep_al_isect(slot_m, al_nth(int64_t{2}, ec), nullptr); }, [&]() { return al_nth(int64_t{2}, ec); });
        const auto em_in = al_if(al_truthy(fall_p), [&]() { return xa_be_a64_peep_al_isect(ext_m, al_nth(int64_t{3}, ec), nullptr); }, [&]() { return al_nth(int64_t{3}, ec); });
        const auto kc_in = al_if(al_truthy(fall_p), [&]() { return xa_be_a64_peep_const_isect(al_head(kt), al_nth(int64_t{4}, ec), nullptr); }, [&]() { return al_nth(int64_t{4}, ec); });
        const auto kt_in = al_if(al_truthy(fall_p), [&]() { return xa_be_a64_peep_al_isect(al_tail(kt), al_nth(int64_t{5}, ec), nullptr); }, [&]() { return al_nth(int64_t{5}, ec); });
        const auto cs_in = [&]() -> AlVal {
          if (al_truthy(fall_p)) {
            if (al_equal(cmp_sig, al_nth(int64_t{6}, ec))) {
              return cmp_sig;
            } else {
              return nullptr;
            }
          } else {
            return al_nth(int64_t{6}, ec);
          }
        }();
        const auto mv_in = al_if(al_truthy(fall_p), [&]() { return al_and(mvclr_p, [&]() -> AlVal { return al_nth(int64_t{7}, ec); }); }, [&]() { return al_nth(int64_t{7}, ec); });
        return xa_be_a64_peep_run_r6(
          r1,
          cfg,
          safe_slot_min,
          fpd_env,
          fpd1,
          cm_in,
          am_in,
          sm_in,
          nullptr,
          em_in,
          al_cons(kc_in, kt_in),
          cs_in,
          mv_in,
          edge_m,
          al_cons(ins, acc1)
        );
      } else {
        return xa_be_a64_peep_run_r6(
          r1,
          cfg,
          safe_slot_min,
          fpd_env,
          fpd1,
          nullptr,
          nullptr,
          nullptr,
          nullptr,
          nullptr,
          al_cons(nullptr, nullptr),
          nullptr,
          nullptr,
          edge_m,
          al_cons(ins, acc1)
        );
      }
    } else if (al_equal(xar_case_k, al_sym("mov-rr"))) {
      const auto d = al_head(al_tail(ins));
      const auto s = al_nth(int64_t{2}, ins);
      const auto fmo = [&]() -> AlVal {
        if ((d < int64_t{31}) &&
          (s < int64_t{31}) &&
          (!(d == int64_t{29})) &&
          (!(d == s)) &&
          al_is_pair(r1)) {
          const auto f0 = xa_be_a64_peep_fold_mov_op(d, s, al_head(r1));
          if (!al_is_null(f0)) {
            return f0;
          } else {
            return xa_be_a64_peep_fold_mov_mem(d, s, al_head(r1), al_tail(r1));
          }
        } else {
          return nullptr;
        }
      }();
      const auto fmc = [&]() -> AlVal {
        if (al_is_null(fmo) &&
          (d < int64_t{31}) &&
          (s < int64_t{31}) &&
          (!(d == int64_t{29})) &&
          (!(d == s))) {
          return xa_be_a64_peep_fold_mov_cmp_br(d, s, r1, al_at_c<2>(cfg));
        } else {
          return nullptr;
        }
      }();
      if (al_equal(d, s)) {
        return xa_be_a64_peep_run_r6(
          r1,
          cfg,
          safe_slot_min,
          fpd_env,
          fpd1,
          copy_m,
          and_m,
          slot_m,
          qslot_m,
          ext_m,
          kt,
          cmp_sig,
          mvclr_p,
          edge_m,
          acc
        );
      } else if (!al_is_null(fmo)) {
        return xa_be_a64_peep_run_r6(
          al_cons(fmo, al_tail(r1)),
          cfg,
          safe_slot_min,
          fpd_env,
          fpd1,
          copy_m,
          and_m,
          slot_m,
          qslot_m,
          ext_m,
          kt,
          cmp_sig,
          mvclr_p,
          edge_m,
          acc
        );
      } else if (!al_is_null(fmc)) {
        return xa_be_a64_peep_run_r6(
          fmc,
          cfg,
          safe_slot_min,
          fpd_env,
          fpd1,
          copy_m,
          and_m,
          slot_m,
          qslot_m,
          ext_m,
          kt,
          cmp_sig,
          mvclr_p,
          edge_m,
          acc
        );
      } else if ((d < int64_t{31}) &&
        (!(d == int64_t{29})) &&
        al_is_pair(r1) &&
        al_truthy(xa_be_a64_peep_kills_gpr_p(al_head(r1), d))) {
        return xa_be_a64_peep_run_r6(
          r1,
          cfg,
          safe_slot_min,
          fpd_env,
          fpd1,
          copy_m,
          and_m,
          slot_m,
          qslot_m,
          ext_m,
          kt,
          cmp_sig,
          mvclr_p,
          edge_m,
          acc
        );
      } else if ((d < int64_t{31}) &&
        (s < int64_t{31}) &&
        (!al_is_null(copy_m)) &&
        al_truthy([&]() -> AlVal {
          const auto c1 = xa_be_a64_peep_al_get(d, copy_m);
          const auto c2 = xa_be_a64_peep_al_get(s, copy_m);
          return (((!al_is_null(c1)) && (c1 == s)) || ((!al_is_null(c2)) && (c2 == d)));
        }())) {
        return xa_be_a64_peep_run_r6(
          r1,
          cfg,
          safe_slot_min,
          fpd_env,
          fpd1,
          copy_m,
          and_m,
          slot_m,
          qslot_m,
          ext_m,
          kt,
          cmp_sig,
          mvclr_p,
          edge_m,
          acc
        );
      } else if ((d < int64_t{31}) && (s < int64_t{31})) {
        const auto cm1 = al_cons(al_cons(d, s), al_if(al_is_null(copy_m), [&]() { return nullptr; }, [&]() { return xa_be_a64_peep_al_del_copy(d, copy_m, nullptr); }));
        const auto am1 = al_if(al_is_null(and_m), [&]() { return nullptr; }, [&]() { return xa_be_a64_peep_al_del_and(d, and_m, nullptr); });
        const auto fp_ref = (s == int64_t{29});
        const auto sm1 = [&]() -> AlVal {
          if (al_truthy(fp_ref)) {
            return nullptr;
          } else if (al_is_null(slot_m)) {
            return nullptr;
          } else {
            return xa_be_a64_peep_al_del_slot_reg(d, slot_m, nullptr);
          }
        }();
        const auto qsm1 = al_if(al_truthy(fp_ref), [&]() { return nullptr; }, [&]() { return qslot_m; });
        const auto sext = al_if(al_is_null(ext_m), [&]() { return nullptr; }, [&]() { return xa_be_a64_peep_al_get(s, ext_m); });
        const auto em0 = al_if(al_is_null(ext_m), [&]() { return nullptr; }, [&]() { return xa_be_a64_peep_al_del_ext(d, ext_m, nullptr); });
        const auto em1 = al_if(al_is_null(sext), [&]() { return em0; }, [&]() { return al_cons(al_cons(d, sext), em0); });
        const auto sc = al_if(al_is_null(al_head(kt)), [&]() { return nullptr; }, [&]() { return xa_be_a64_peep_al_get(s, al_head(kt)); });
        const auto st = al_if(al_is_null(al_tail(kt)), [&]() { return nullptr; }, [&]() { return xa_be_a64_peep_al_get(s, al_tail(kt)); });
        const auto kt1 = xa_be_a64_peep_kt_set(d, sc, st, kt);
        const auto cs1 = xa_be_a64_peep_csig_kill(d, cmp_sig);
        return xa_be_a64_peep_run_r6(
          r1,
          cfg,
          safe_slot_min,
          fpd_env,
          fpd1,
          cm1,
          am1,
          sm1,
          qsm1,
          em1,
          kt1,
          cs1,
          mvclr_p,
          edge_m,
          al_cons(ins, acc)
        );
      } else {
        return xa_be_a64_peep_run_r6(
          r1,
          cfg,
          safe_slot_min,
          fpd_env,
          fpd1,
          nullptr,
          nullptr,
          nullptr,
          nullptr,
          nullptr,
          al_cons(nullptr, nullptr),
          nullptr,
          nullptr,
          edge_m,
          al_cons(ins, acc)
        );
      }
    } else if (al_equal(xar_case_k, al_sym("b"))) {
      const auto tgt = al_head(al_tail(ins));
      const auto back_m = al_at_c<3>(cfg);
      const auto th = xa_be_a64_peep_thread_cmpbr(tgt, kt, al_at_c<6>(cfg), al_at_c<1>(cfg));
      if (!al_is_null(th)) {
        return xa_be_a64_peep_run_r6(
          al_cons(al_list(al_sym("b"), th), r1),
          xa_be_a64_peep_cfg_retarget(cfg, tgt, th),
          safe_slot_min,
          fpd_env,
          fpd1,
          copy_m,
          and_m,
          slot_m,
          qslot_m,
          ext_m,
          kt,
          cmp_sig,
          mvclr_p,
          edge_m,
          acc
        );
      } else if (al_truthy(xa_be_a64_peep_leading_lbl_p(r1, tgt))) {
        return xa_be_a64_peep_run_r6(
          r1,
          cfg,
          safe_slot_min,
          fpd_env,
          fpd1,
          copy_m,
          and_m,
          slot_m,
          qslot_m,
          ext_m,
          kt,
          cmp_sig,
          mvclr_p,
          edge_m,
          acc
        );
      } else if (al_is_pair(acc) &&
        al_truthy([&]() -> AlVal {
          const auto op0 = al_head(al_head(acc));
          return al_and(
            (al_eq(op0, al_sym("bcond")) ||
              al_eq(op0, al_sym("cbz")) ||
              al_eq(op0, al_sym("cbnz")) ||
              al_eq(op0, al_sym("tbz")) ||
              al_eq(op0, al_sym("tbnz"))),
            [&]() -> AlVal {
              return xa_be_a64_peep_leading_lbl_p(r1, xa_be_a64_peep_br_tgt(al_head(acc)));
            }
          );
        }())) {
        const auto inv = xa_be_a64_peep_invert_br(al_head(acc), tgt);
        const auto em1 = xa_be_a64_peep_record_edge(
          tgt,
          copy_m,
          and_m,
          slot_m,
          ext_m,
          kt,
          cmp_sig,
          mvclr_p,
          back_m,
          edge_m
        );
        if (!al_is_null(inv)) {
          return xa_be_a64_peep_run_r6(
            r1,
            cfg,
            safe_slot_min,
            fpd_env,
            fpd1,
            nullptr,
            nullptr,
            nullptr,
            nullptr,
            nullptr,
            al_cons(nullptr, nullptr),
            nullptr,
            nullptr,
            em1,
            al_cons(inv, al_tail(acc))
          );
        } else {
          return xa_be_a64_peep_run_r6(
            r1,
            cfg,
            safe_slot_min,
            fpd_env,
            fpd1,
            nullptr,
            nullptr,
            nullptr,
            nullptr,
            nullptr,
            al_cons(nullptr, nullptr),
            nullptr,
            nullptr,
            em1,
            al_cons(ins, acc)
          );
        }
      } else {
        const auto em1 = xa_be_a64_peep_record_edge(
          tgt,
          copy_m,
          and_m,
          slot_m,
          ext_m,
          kt,
          cmp_sig,
          mvclr_p,
          back_m,
          edge_m
        );
        return xa_be_a64_peep_run_r6(
          r1,
          cfg,
          safe_slot_min,
          fpd_env,
          fpd1,
          nullptr,
          nullptr,
          nullptr,
          nullptr,
          nullptr,
          al_cons(nullptr, nullptr),
          nullptr,
          nullptr,
          em1,
          al_cons(ins, acc)
        );
      }
    } else {
      return xa_be_a64_peep_run_r6_g2(
        cfg,
        safe_slot_min,
        fpd_env,
        copy_m,
        and_m,
        ext_m,
        kt,
        cmp_sig,
        mvclr_p,
        edge_m,
        acc,
        ins,
        r1,
        op,
        slot_m,
        qslot_m,
        fpd1
      );
    }
  }
}

/// Dispatch group 2 of `xa-be-a64-peep-run-r6` covering the `bcond cbz cbnz tbz tbnz` arm, split out to
/// respect the function size cap; unmatched keys fall through to `xa-be-a64-peep-run-r6-g3`.
// local
[[nodiscard]] AlVal xa_be_a64_peep_run_r6_g2(auto cfg, auto safe_slot_min, auto fpd_env, auto copy_m, auto and_m, auto ext_m, auto kt, auto cmp_sig, auto mvclr_p, auto edge_m, auto acc, auto ins, auto r1, auto op, auto slot_m, auto qslot_m, auto fpd1) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbnz"))) {
    const auto tgt = xa_be_a64_peep_br_tgt(ins);
    const auto ref_m = al_at_c<0>(cfg);
    const auto flag_m = al_at_c<1>(cfg);
    const auto r1s = xa_be_a64_peep_skip_unref_lbls(r1, ref_m);
    const auto back_m = al_at_c<3>(cfg);
    const auto select_ex = xa_be_a64_peep_fold_select_ex(ins, r1, tgt, ref_m, back_m, flag_m, al_at_c<5>(cfg));
    const auto tbr = al_if(al_is_null(select_ex), [&]() { return xa_be_a64_peep_fold_tbnz63_range(ins, r1, ref_m, flag_m, copy_m); }, [&]() { return nullptr; });
    const auto ccmp = al_if((al_is_null(select_ex) && al_is_null(tbr) && al_eq(op, al_sym("bcond"))), [&]() { return xa_be_a64_peep_fold_ccmp(ins, r1, flag_m, copy_m); }, [&]() { return nullptr; });
    const auto td = al_if((al_is_null(select_ex) && al_is_null(tbr) && al_is_null(ccmp)), [&]() { return xa_be_a64_peep_fold_tail_diamond(ins, r1, tgt, ref_m, back_m); }, [&]() { return nullptr; });
    const auto stat = [&]() -> AlVal {
      if (al_eq(op, al_sym("cbz")) || al_eq(op, al_sym("cbnz"))) {
        const auto cv = al_if(al_is_null(al_head(kt)), [&]() { return nullptr; }, [&]() { return xa_be_a64_peep_al_get(al_nth(int64_t{1}, ins), al_head(kt)); });
        if (al_is_null(cv)) {
          return al_sym("unk");
        } else if (al_equal(cv, int64_t{0})) {
          if (al_eq(op, al_sym("cbz"))) {
            return true;
          } else {
            return al_sym("f");
          }
        } else {
          if (al_eq(op, al_sym("cbz"))) {
            return al_sym("f");
          } else {
            return true;
          }
        }
      } else if (al_eq(op, al_sym("tbz")) || al_eq(op, al_sym("tbnz"))) {
        const auto r = al_nth(int64_t{1}, ins);
        const auto bit = al_nth(int64_t{2}, ins);
        const auto cv = al_if(al_is_null(al_head(kt)), [&]() { return nullptr; }, [&]() { return xa_be_a64_peep_al_get(r, al_head(kt)); });
        const auto tv = al_if(((bit <= int64_t{2}) && (!al_is_null(al_tail(kt)))), [&]() { return xa_be_a64_peep_al_get(r, al_tail(kt)); }, [&]() { return nullptr; });
        if (al_is_int(cv) && ((bit <= int64_t{59}) || (bit == int64_t{63}))) {
          const auto set_p = ((bit == int64_t{63}) ? (cv < int64_t{0}) : (!((cv & al_shl(int64_t{1}, bit)) == int64_t{0})));
          if (al_eq(op, al_sym("tbnz"))) {
            if (al_truthy(set_p)) {
              return true;
            } else {
              return al_sym("f");
            }
          } else if (al_truthy(set_p)) {
            return al_sym("f");
          } else {
            return true;
          }
        } else if (!al_is_null(tv)) {
          const auto set_p = (!((tv & al_shl(int64_t{1}, bit)) == int64_t{0}));
          if (al_eq(op, al_sym("tbnz"))) {
            if (al_truthy(set_p)) {
              return true;
            } else {
              return al_sym("f");
            }
          } else if (al_truthy(set_p)) {
            return al_sym("f");
          } else {
            return true;
          }
        } else {
          return al_sym("unk");
        }
      } else if (al_eq(op, al_sym("bcond")) &&
        (!al_is_null(cmp_sig)) &&
        al_eq(al_head(al_nth(int64_t{0}, cmp_sig)), al_sym("cmp-i"))) {
        const auto ci = al_nth(int64_t{0}, cmp_sig);
        const auto r = al_nth(int64_t{1}, ci);
        const auto imm = al_nth(int64_t{2}, ci);
        const auto cc = al_nth(int64_t{1}, ins);
        const auto cv = al_if(al_is_null(al_head(kt)), [&]() { return nullptr; }, [&]() { return xa_be_a64_peep_al_get(r, al_head(kt)); });
        const auto tv = al_if(al_is_null(al_tail(kt)), [&]() { return nullptr; }, [&]() { return xa_be_a64_peep_al_get(r, al_tail(kt)); });
        if (al_is_int(cv)) {
          return xa_be_a64_peep_eval_cmp_cc(cc, cv, imm);
        } else if (al_eq(cv, al_sym("nz")) &&
          (imm == int64_t{0}) &&
          (al_equal(cc, "eq") || al_equal(cc, "e"))) {
          return al_sym("f");
        } else if (al_eq(cv, al_sym("nz")) && (imm == int64_t{0}) && al_equal(cc, "ne")) {
          return true;
        } else if ((!al_is_null(tv)) &&
          (!((imm & int64_t{7}) == tv)) &&
          (al_equal(cc, "eq") || al_equal(cc, "e"))) {
          return al_sym("f");
        } else if ((!al_is_null(tv)) && (!((imm & int64_t{7}) == tv)) && al_equal(cc, "ne")) {
          return true;
        } else {
          return al_sym("unk");
        }
      } else {
        return al_sym("unk");
      }
    }();
    if (al_eq(stat, al_sym("f"))) {
      return xa_be_a64_peep_run_r6(
        r1,
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        cmp_sig,
        mvclr_p,
        edge_m,
        acc
      );
    } else if (al_eq(stat, true)) {
      return xa_be_a64_peep_run_r6(
        al_cons(al_list(al_sym("b"), tgt), r1),
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        cmp_sig,
        mvclr_p,
        edge_m,
        acc
      );
    } else if (!al_is_null(select_ex)) {
      return xa_be_a64_peep_run_r6(
        xa_append_fast(al_head(select_ex), al_tail(select_ex)),
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        cmp_sig,
        mvclr_p,
        edge_m,
        acc
      );
    } else if (!al_is_null(tbr)) {
      return xa_be_a64_peep_run_r6(
        tbr,
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        cmp_sig,
        mvclr_p,
        edge_m,
        acc
      );
    } else if (!al_is_null(ccmp)) {
      return xa_be_a64_peep_run_r6(
        ccmp,
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        nullptr,
        mvclr_p,
        edge_m,
        acc
      );
    } else if (!al_is_null(td)) {
      return xa_be_a64_peep_run_r6(
        td,
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        cmp_sig,
        mvclr_p,
        edge_m,
        acc
      );
    } else if (al_truthy(xa_be_a64_peep_leading_lbl_p(r1, tgt))) {
      return xa_be_a64_peep_run_r6(
        r1,
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        cmp_sig,
        mvclr_p,
        edge_m,
        acc
      );
    } else if (al_is_pair(r1s) &&
      al_eq(al_head(al_head(r1s)), al_sym("b")) &&
      al_truthy(xa_be_a64_peep_leading_lbl_p(al_tail(r1s), tgt))) {
      const auto tgt2 = al_nth(int64_t{1}, al_head(r1s));
      const auto inv = xa_be_a64_peep_invert_br(ins, tgt2);
      if (!al_is_null(inv)) {
        if (al_truthy(xa_be_a64_peep_leading_lbl_p(al_tail(r1s), tgt2))) {
          return xa_be_a64_peep_run_r6(
            al_tail(r1s),
            cfg,
            safe_slot_min,
            fpd_env,
            fpd1,
            copy_m,
            and_m,
            slot_m,
            qslot_m,
            ext_m,
            kt,
            cmp_sig,
            mvclr_p,
            edge_m,
            acc
          );
        } else {
          return xa_be_a64_peep_run_r6(
            al_cons(inv, al_tail(r1s)),
            cfg,
            safe_slot_min,
            fpd_env,
            fpd1,
            copy_m,
            and_m,
            slot_m,
            qslot_m,
            ext_m,
            kt,
            cmp_sig,
            mvclr_p,
            edge_m,
            acc
          );
        }
      } else {
        const auto em1 = xa_be_a64_peep_record_edge(
          tgt,
          copy_m,
          and_m,
          slot_m,
          ext_m,
          kt,
          cmp_sig,
          mvclr_p,
          back_m,
          edge_m
        );
        return xa_be_a64_peep_run_r6(
          r1,
          cfg,
          safe_slot_min,
          fpd_env,
          fpd1,
          copy_m,
          and_m,
          slot_m,
          qslot_m,
          ext_m,
          kt,
          cmp_sig,
          mvclr_p,
          em1,
          al_cons(ins, acc)
        );
      }
    } else {
      const auto ref_pr = [&]() -> AlVal {
        if (al_eq(op, al_sym("cbz"))) {
          const auto r = al_nth(int64_t{1}, ins);
          return al_cons(xa_be_a64_peep_kt_set(r, int64_t{0}, int64_t{0}, kt), al_if(al_is_null(xa_be_a64_peep_al_get(r, al_head(kt))), [&]() { return xa_be_a64_peep_kt_set(r, al_sym("nz"), xa_be_a64_peep_al_get(r, al_tail(kt)), kt); }, [&]() { return kt; }));
        } else if (al_eq(op, al_sym("cbnz"))) {
          const auto r = al_nth(int64_t{1}, ins);
          return al_cons(al_if(al_is_null(xa_be_a64_peep_al_get(r, al_head(kt))), [&]() { return xa_be_a64_peep_kt_set(r, al_sym("nz"), xa_be_a64_peep_al_get(r, al_tail(kt)), kt); }, [&]() { return kt; }), xa_be_a64_peep_kt_set(r, int64_t{0}, int64_t{0}, kt));
        } else if (al_eq(op, al_sym("bcond"))) {
          return xa_be_a64_peep_refine_bcond(al_nth(int64_t{1}, ins), cmp_sig, and_m, kt);
        } else {
          return al_cons(kt, kt);
        }
      }();
      const auto em1 = xa_be_a64_peep_record_edge(
        tgt,
        copy_m,
        and_m,
        slot_m,
        ext_m,
        al_head(ref_pr),
        cmp_sig,
        mvclr_p,
        back_m,
        edge_m
      );
      return xa_be_a64_peep_run_r6(
        r1,
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        al_tail(ref_pr),
        cmp_sig,
        mvclr_p,
        em1,
        al_cons(ins, acc)
      );
    }
  } else {
    return xa_be_a64_peep_run_r6_g3(
      cfg,
      safe_slot_min,
      fpd_env,
      copy_m,
      and_m,
      ext_m,
      kt,
      cmp_sig,
      mvclr_p,
      edge_m,
      acc,
      ins,
      r1,
      op,
      slot_m,
      qslot_m,
      fpd1
    );
  }
}

/// Dispatch group 3 of `xa-be-a64-peep-run-r6` covering the `cmp-i` through `cmp-r tst-r cmp-r-lsl cmp-r-lsr cmp-r...` arms, split out to
/// respect the function size cap; unmatched keys fall through to `xa-be-a64-peep-run-r6-g4`.
// local
[[nodiscard]] AlVal xa_be_a64_peep_run_r6_g3(auto cfg, auto safe_slot_min, auto fpd_env, auto copy_m, auto and_m, auto ext_m, auto kt, auto cmp_sig, auto mvclr_p, auto edge_m, auto acc, auto ins, auto r1, auto op, auto slot_m, auto qslot_m, auto fpd1) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("cmp-i"))) {
    const auto r = al_head(al_tail(ins));
    const auto imm = al_nth(int64_t{2}, ins);
    const auto flag_m = al_at_c<1>(cfg);
    const auto next_bcond = (al_is_pair(r1) && al_eq(al_head(al_head(r1)), al_sym("bcond")));
    const auto st_br = [&]() -> AlVal {
      if (al_truthy(next_bcond) &&
        (r < int64_t{31}) &&
        ((!al_is_null(al_head(kt))) || (!al_is_null(al_tail(kt))))) {
        const auto cv = al_if(al_is_null(al_head(kt)), [&]() { return nullptr; }, [&]() { return xa_be_a64_peep_al_get(r, al_head(kt)); });
        const auto tv = al_if(al_is_null(al_tail(kt)), [&]() { return nullptr; }, [&]() { return xa_be_a64_peep_al_get(r, al_tail(kt)); });
        if ((!al_is_null(cv)) || (!al_is_null(tv))) {
          const auto cc1 = al_nth(int64_t{1}, al_head(r1));
          const auto raw = [&]() -> AlVal {
            if (al_is_int(cv)) {
              return xa_be_a64_peep_eval_cmp_cc(cc1, cv, imm);
            } else if (al_eq(cv, al_sym("nz")) &&
              (imm == int64_t{0}) &&
              (al_equal(cc1, "eq") || al_equal(cc1, "e"))) {
              return al_sym("f");
            } else if (al_eq(cv, al_sym("nz")) && (imm == int64_t{0}) && al_equal(cc1, "ne")) {
              return true;
            } else if ((!al_is_null(tv)) &&
              (!((imm & int64_t{7}) == tv)) &&
              (al_equal(cc1, "eq") || al_equal(cc1, "e"))) {
              return al_sym("f");
            } else if ((!al_is_null(tv)) && (!((imm & int64_t{7}) == tv)) && al_equal(cc1, "ne")) {
              return true;
            } else {
              return al_sym("unk");
            }
          }();
          if (al_eq(raw, al_sym("f")) &&
            al_truthy(xa_be_a64_peep_flags_dead_next_p(al_tail(r1), flag_m, int64_t{16}))) {
            return al_sym("f");
          } else if (al_eq(raw, true) &&
            al_truthy([&]() -> AlVal {
              const auto btgt = al_nth(int64_t{2}, al_head(r1));
              return ((!al_truthy(xa_be_a64_peep_local_lbl_p(btgt))) || al_has(flag_m, btgt));
            }())) {
            return true;
          } else {
            return al_sym("unk");
          }
        } else {
          return al_sym("unk");
        }
      } else {
        return al_sym("unk");
      }
    }();
    const auto rng = [&]() -> AlVal {
      if (al_truthy(next_bcond) && al_eq(st_br, al_sym("unk"))) {
        return xa_be_a64_peep_fold_range_cm(
          r,
          imm,
          r1,
          al_at_c<0>(cfg),
          flag_m,
          al_at_c<5>(cfg),
          copy_m
        );
      } else {
        return nullptr;
      }
    }();
    const auto c1b = al_if((al_truthy(next_bcond) && al_eq(st_br, al_sym("unk")) && al_is_null(rng)), [&]() { return xa_be_a64_peep_fold_cmp_1bit(r, imm, r1, flag_m, al_at_c<5>(cfg), copy_m); }, [&]() { return nullptr; });
    if (al_eq(st_br, al_sym("f"))) {
      return xa_be_a64_peep_run_r6(
        al_tail(r1),
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        cmp_sig,
        mvclr_p,
        edge_m,
        acc
      );
    } else if (al_eq(st_br, true)) {
      return xa_be_a64_peep_run_r6(
        al_cons(al_list(al_sym("b"), al_nth(int64_t{2}, al_head(r1))), al_tail(r1)),
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        cmp_sig,
        mvclr_p,
        edge_m,
        acc
      );
    } else if (!al_is_null(rng)) {
      return xa_be_a64_peep_run_r6(
        rng,
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        cmp_sig,
        mvclr_p,
        edge_m,
        acc
      );
    } else if (!al_is_null(c1b)) {
      return xa_be_a64_peep_run_r6(
        c1b,
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        cmp_sig,
        mvclr_p,
        edge_m,
        acc
      );
    } else if (al_equal(imm, int64_t{0}) &&
      (r < int64_t{29}) &&
      al_is_pair(r1) &&
      al_eq(al_head(al_head(r1)), al_sym("cset")) &&
      (al_nth(int64_t{1}, al_head(r1)) < int64_t{29}) &&
      (al_equal(al_nth(int64_t{2}, al_head(r1)), "ne") ||
        al_equal(al_nth(int64_t{2}, al_head(r1)), "eq") ||
        al_equal(al_nth(int64_t{2}, al_head(r1)), "e")) &&
      al_equal(xa_be_a64_peep_reg_ext(r, ext_m), al_cons(al_sym("zext"), int64_t{0})) &&
      al_truthy(xa_be_a64_peep_flags_dead_next_p(al_tail(r1), flag_m, int64_t{16}))) {
      const auto cd = al_nth(int64_t{1}, al_head(r1));
      const auto ccc = al_nth(int64_t{2}, al_head(r1));
      const auto rw = [&]() -> AlVal {
        if (al_equal(ccc, "ne")) {
          if (cd == r) {
            return al_tail(r1);
          } else {
            return al_cons(al_list(al_sym("mov-rr"), cd, r), al_tail(r1));
          }
        } else {
          return al_cons(al_list(al_sym("eor-bm"), cd, r, int64_t{0}, int64_t{0}), al_tail(r1));
        }
      }();
      return xa_be_a64_peep_run_r6(
        rw,
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        cmp_sig,
        mvclr_p,
        edge_m,
        acc
      );
    } else if (al_equal(imm, int64_t{0}) &&
      (r < int64_t{31}) &&
      al_is_pair(r1) &&
      al_eq(al_head(al_head(r1)), al_sym("bcond")) &&
      al_truthy([&]() -> AlVal {
        const auto cc1 = al_nth(int64_t{1}, al_head(r1));
        return (al_equal(cc1, "eq") ||
          al_equal(cc1, "e") ||
          al_equal(cc1, "ne") ||
          al_equal(cc1, "lt") ||
          al_equal(cc1, "l") ||
          al_equal(cc1, "ge") ||
          al_equal(cc1, "ls") ||
          al_equal(cc1, "be") ||
          al_equal(cc1, "hi") ||
          al_equal(cc1, "a") ||
          al_equal(cc1, "cc") ||
          al_equal(cc1, "lo") ||
          al_equal(cc1, "b") ||
          al_equal(cc1, "cs") ||
          al_equal(cc1, "hs") ||
          al_equal(cc1, "ae"));
      }())) {
      const auto cc1 = al_nth(int64_t{1}, al_head(r1));
      const auto tgt1 = al_nth(int64_t{2}, al_head(r1));
      if (al_equal(cc1, "cc") || al_equal(cc1, "lo") || al_equal(cc1, "b")) {
        if (al_truthy(xa_be_a64_peep_flags_dead_next_p(al_tail(r1), flag_m, int64_t{16}))) {
          return xa_be_a64_peep_run_r6(
            al_tail(r1),
            cfg,
            safe_slot_min,
            fpd_env,
            fpd1,
            copy_m,
            and_m,
            slot_m,
            qslot_m,
            ext_m,
            kt,
            cmp_sig,
            mvclr_p,
            edge_m,
            acc
          );
        } else {
          return xa_be_a64_peep_run_r6(
            r1,
            cfg,
            safe_slot_min,
            fpd_env,
            fpd1,
            copy_m,
            and_m,
            slot_m,
            qslot_m,
            ext_m,
            kt,
            al_list(ins, r, int64_t{-1}),
            mvclr_p,
            edge_m,
            al_cons(ins, acc)
          );
        }
      } else if (al_equal(cc1, "cs") || al_equal(cc1, "hs") || al_equal(cc1, "ae")) {
        if ((!al_truthy(xa_be_a64_peep_local_lbl_p(tgt1))) || al_has(flag_m, tgt1)) {
          return xa_be_a64_peep_run_r6(
            al_cons(al_list(al_sym("b"), tgt1), al_tail(r1)),
            cfg,
            safe_slot_min,
            fpd_env,
            fpd1,
            copy_m,
            and_m,
            slot_m,
            qslot_m,
            ext_m,
            kt,
            cmp_sig,
            mvclr_p,
            edge_m,
            acc
          );
        } else {
          return xa_be_a64_peep_run_r6(
            r1,
            cfg,
            safe_slot_min,
            fpd_env,
            fpd1,
            copy_m,
            and_m,
            slot_m,
            qslot_m,
            ext_m,
            kt,
            al_list(ins, r, int64_t{-1}),
            mvclr_p,
            edge_m,
            al_cons(ins, acc)
          );
        }
      } else if (al_truthy(xa_be_a64_peep_flags_dead_both_p(al_tail(r1), tgt1, flag_m))) {
        const auto br1 = [&]() -> AlVal {
          if (al_equal(cc1, "eq") || al_equal(cc1, "e") || al_equal(cc1, "ls") || al_equal(cc1, "be")) {
            return al_list(al_sym("cbz"), r, tgt1);
          } else if (al_equal(cc1, "ne") || al_equal(cc1, "hi") || al_equal(cc1, "a")) {
            return al_list(al_sym("cbnz"), r, tgt1);
          } else if (al_equal(cc1, "lt") || al_equal(cc1, "l")) {
            return al_list(al_sym("tbnz"), r, int64_t{63}, tgt1);
          } else {
            return al_list(al_sym("tbz"), r, int64_t{63}, tgt1);
          }
        }();
        return xa_be_a64_peep_run_r6(
          al_cons(br1, al_tail(r1)),
          cfg,
          safe_slot_min,
          fpd_env,
          fpd1,
          copy_m,
          and_m,
          slot_m,
          qslot_m,
          ext_m,
          kt,
          cmp_sig,
          mvclr_p,
          edge_m,
          acc
        );
      } else {
        return xa_be_a64_peep_run_r6(
          r1,
          cfg,
          safe_slot_min,
          fpd_env,
          fpd1,
          copy_m,
          and_m,
          slot_m,
          qslot_m,
          ext_m,
          kt,
          al_list(ins, r, int64_t{-1}),
          mvclr_p,
          edge_m,
          al_cons(ins, acc)
        );
      }
    } else if ((!al_is_null(cmp_sig)) && al_equal(al_nth(int64_t{0}, cmp_sig), ins)) {
      return xa_be_a64_peep_run_r6(
        r1,
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        cmp_sig,
        mvclr_p,
        edge_m,
        acc
      );
    } else {
      return xa_be_a64_peep_run_r6(
        r1,
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        al_list(ins, r, int64_t{-1}),
        mvclr_p,
        edge_m,
        al_cons(ins, acc)
      );
    }
  } else if (al_equal(xar_case_k, al_sym("tst-bm"))) {
    const auto r = al_head(al_tail(ins));
    const auto flag_m = al_at_c<1>(cfg);
    const auto tag_st = [&]() -> AlVal {
      if (al_equal(al_nth(int64_t{2}, ins), int64_t{0}) &&
        al_equal(al_nth(int64_t{3}, ins), int64_t{2}) &&
        (r < int64_t{31}) &&
        (!al_is_null(al_tail(kt))) &&
        al_is_pair(r1) &&
        al_eq(al_head(al_head(r1)), al_sym("bcond")) &&
        (al_equal(al_nth(int64_t{1}, al_head(r1)), "eq") ||
          al_equal(al_nth(int64_t{1}, al_head(r1)), "e") ||
          al_equal(al_nth(int64_t{1}, al_head(r1)), "ne"))) {
        const auto tv = xa_be_a64_peep_al_get(r, al_tail(kt));
        if (al_is_null(tv)) {
          return al_sym("unk");
        } else {
          const auto taken = (al_equal(al_nth(int64_t{1}, al_head(r1)), "ne") ? (!(tv == int64_t{0})) : (tv == int64_t{0}));
          const auto btgt = al_nth(int64_t{2}, al_head(r1));
          if (al_truthy(taken) &&
            ((!al_truthy(xa_be_a64_peep_local_lbl_p(btgt))) || al_has(flag_m, btgt))) {
            return true;
          } else if ((!al_truthy(taken)) &&
            al_truthy(xa_be_a64_peep_flags_dead_next_p(al_tail(r1), flag_m, int64_t{16}))) {
            return al_sym("f");
          } else {
            return al_sym("unk");
          }
        }
      } else {
        return al_sym("unk");
      }
    }();
    if (al_eq(tag_st, al_sym("f"))) {
      return xa_be_a64_peep_run_r6(
        al_tail(r1),
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        cmp_sig,
        mvclr_p,
        edge_m,
        acc
      );
    } else if (al_eq(tag_st, true)) {
      return xa_be_a64_peep_run_r6(
        al_cons(al_list(al_sym("b"), al_nth(int64_t{2}, al_head(r1))), al_tail(r1)),
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        cmp_sig,
        mvclr_p,
        edge_m,
        acc
      );
    } else if (al_equal(al_nth(int64_t{3}, ins), int64_t{0}) &&
      (r < int64_t{31}) &&
      al_is_pair(r1) &&
      al_eq(al_head(al_head(r1)), al_sym("bcond")) &&
      (al_equal(al_nth(int64_t{1}, al_head(r1)), "eq") ||
        al_equal(al_nth(int64_t{1}, al_head(r1)), "ne")) &&
      al_truthy(xa_be_a64_peep_flags_dead_both_p(al_tail(r1), al_nth(int64_t{2}, al_head(r1)), flag_m))) {
      const auto tb = al_list(
        (al_equal(al_nth(int64_t{1}, al_head(r1)), "eq") ? al_sym("tbz") : al_sym("tbnz")),
        r,
        (al_fx_sub(int64_t{64}, al_nth(int64_t{2}, ins)) & int64_t{63}),
        al_nth(int64_t{2}, al_head(r1))
      );
      return xa_be_a64_peep_run_r6(
        al_cons(tb, al_tail(r1)),
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        cmp_sig,
        mvclr_p,
        edge_m,
        acc
      );
    } else if ((!al_is_null(cmp_sig)) && al_equal(al_nth(int64_t{0}, cmp_sig), ins)) {
      return xa_be_a64_peep_run_r6(
        r1,
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        cmp_sig,
        mvclr_p,
        edge_m,
        acc
      );
    } else {
      return xa_be_a64_peep_run_r6(
        r1,
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        al_list(ins, r, int64_t{-1}),
        mvclr_p,
        edge_m,
        al_cons(ins, acc)
      );
    }
  } else if (al_equal(xar_case_k, al_sym("cmn-i")) || al_equal(xar_case_k, al_sym("cmp-i12")) || al_equal(xar_case_k, al_sym("cmn-i12")) || al_equal(xar_case_k, al_sym("tst-bm0"))) {
    if ((!al_is_null(cmp_sig)) && al_equal(al_nth(int64_t{0}, cmp_sig), ins)) {
      return xa_be_a64_peep_run_r6(
        r1,
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        cmp_sig,
        mvclr_p,
        edge_m,
        acc
      );
    } else {
      return xa_be_a64_peep_run_r6(
        r1,
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        al_list(ins, al_nth(int64_t{1}, ins), int64_t{-1}),
        mvclr_p,
        edge_m,
        al_cons(ins, acc)
      );
    }
  } else if (al_equal(xar_case_k, al_sym("cmp-r")) || al_equal(xar_case_k, al_sym("tst-r")) || al_equal(xar_case_k, al_sym("cmp-r-lsl")) || al_equal(xar_case_k, al_sym("cmp-r-lsr")) || al_equal(xar_case_k, al_sym("cmp-r-asr")) || al_equal(xar_case_k, al_sym("tst-r-lsl")) || al_equal(xar_case_k, al_sym("tst-r-lsr")) || al_equal(xar_case_k, al_sym("tst-r-asr"))) {
    if ((!al_is_null(cmp_sig)) && al_equal(al_nth(int64_t{0}, cmp_sig), ins)) {
      return xa_be_a64_peep_run_r6(
        r1,
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        cmp_sig,
        mvclr_p,
        edge_m,
        acc
      );
    } else {
      return xa_be_a64_peep_run_r6(
        r1,
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        al_list(ins, al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins)),
        mvclr_p,
        edge_m,
        al_cons(ins, acc)
      );
    }
  } else {
    return xa_be_a64_peep_run_r6_g4(
      cfg,
      safe_slot_min,
      fpd_env,
      copy_m,
      and_m,
      ext_m,
      kt,
      cmp_sig,
      mvclr_p,
      edge_m,
      acc,
      ins,
      r1,
      op,
      slot_m,
      qslot_m,
      fpd1
    );
  }
}

/// Dispatch group 4 of `xa-be-a64-peep-run-r6` covering the `add-i sub-i` through `ubfm sbfm` arms, split out to
/// respect the function size cap; unmatched keys fall through to `xa-be-a64-peep-run-r6-g5`.
// local
[[nodiscard]] AlVal xa_be_a64_peep_run_r6_g4(auto cfg, auto safe_slot_min, auto fpd_env, auto copy_m, auto and_m, auto ext_m, auto kt, auto cmp_sig, auto mvclr_p, auto edge_m, auto acc, auto ins, auto r1, auto op, auto slot_m, auto qslot_m, auto fpd1) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("sub-i"))) {
    const auto retgt = xa_be_a64_peep_try_retarget(ins, r1);
    if (al_equal(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins)) &&
      al_equal(al_nth(int64_t{3}, ins), int64_t{0})) {
      return xa_be_a64_peep_run_r6(
        r1,
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        cmp_sig,
        mvclr_p,
        edge_m,
        acc
      );
    } else if (!al_is_null(retgt)) {
      return xa_be_a64_peep_run_r6(
        al_cons(retgt, al_tail(r1)),
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        cmp_sig,
        mvclr_p,
        edge_m,
        acc
      );
    } else {
      const auto aa = al_if(al_is_pair(r1), [&]() { return xa_be_a64_peep_fold_add_add(ins, al_head(r1)); }, [&]() { return nullptr; });
      if (al_eq(aa, al_sym("nop"))) {
        return xa_be_a64_peep_run_r6(
          al_tail(r1),
          cfg,
          safe_slot_min,
          fpd_env,
          fpd1,
          copy_m,
          and_m,
          slot_m,
          qslot_m,
          ext_m,
          kt,
          cmp_sig,
          mvclr_p,
          edge_m,
          acc
        );
      } else if (!al_is_null(aa)) {
        return xa_be_a64_peep_run_r6(
          al_cons(aa, al_tail(r1)),
          cfg,
          safe_slot_min,
          fpd_env,
          fpd1,
          copy_m,
          and_m,
          slot_m,
          qslot_m,
          ext_m,
          kt,
          cmp_sig,
          mvclr_p,
          edge_m,
          acc
        );
      } else {
        const auto folded = al_if(al_is_pair(r1), [&]() { return xa_be_a64_peep_fold_add_load(ins, al_head(r1)); }, [&]() { return nullptr; });
        if (!al_is_null(folded)) {
          return xa_be_a64_peep_run_r6(
            al_cons(folded, al_tail(r1)),
            cfg,
            safe_slot_min,
            fpd_env,
            fpd1,
            copy_m,
            and_m,
            slot_m,
            qslot_m,
            ext_m,
            kt,
            cmp_sig,
            mvclr_p,
            edge_m,
            acc
          );
        } else {
          const auto d = al_nth(int64_t{1}, ins);
          const auto rn = al_nth(int64_t{2}, ins);
          const auto imm = al_nth(int64_t{3}, ins);
          const auto sig = al_if(((d < int64_t{31}) && (rn < int64_t{31}) && (!(d == rn)) && (!(rn == int64_t{29}))), [&]() { return al_list(rn, op, imm); }, [&]() { return nullptr; });
          const auto cur = al_if((al_list_empty(sig) || al_is_null(and_m)), [&]() { return nullptr; }, [&]() { return xa_be_a64_peep_al_get(d, and_m); });
          if ((!al_list_empty(sig)) && al_equal(cur, sig)) {
            return xa_be_a64_peep_run_r6(
              r1,
              cfg,
              safe_slot_min,
              fpd_env,
              fpd1,
              copy_m,
              and_m,
              slot_m,
              qslot_m,
              ext_m,
              kt,
              cmp_sig,
              mvclr_p,
              edge_m,
              acc
            );
          } else {
            const auto cm1 = al_if(((d < int64_t{31}) && (!al_is_null(copy_m))), [&]() { return xa_be_a64_peep_al_del_copy(d, copy_m, nullptr); }, [&]() { return copy_m; });
            const auto am0 = al_if(((d < int64_t{31}) && (!al_is_null(and_m))), [&]() { return xa_be_a64_peep_al_del_and(d, and_m, nullptr); }, [&]() { return and_m; });
            const auto am1 = al_if(al_list_empty(sig), [&]() { return am0; }, [&]() { return al_cons(al_cons(d, sig), am0); });
            const auto em1 = al_if(((d < int64_t{31}) && (!al_is_null(ext_m))), [&]() { return xa_be_a64_peep_al_del_ext(d, ext_m, nullptr); }, [&]() { return ext_m; });
            const auto fp_ref = al_equal(rn, int64_t{29});
            const auto sm1 = [&]() -> AlVal {
              if (al_truthy(fp_ref)) {
                return nullptr;
              } else if ((d < int64_t{31}) && (!al_is_null(slot_m))) {
                return xa_be_a64_peep_al_del_slot_reg(d, slot_m, nullptr);
              } else {
                return slot_m;
              }
            }();
            const auto qsm1 = al_if(al_truthy(fp_ref), [&]() { return nullptr; }, [&]() { return qslot_m; });
            const auto kt1 = xa_be_a64_peep_kt_for_op(op, ins, d, kt, al_at_c<7>(cfg));
            const auto cs1 = xa_be_a64_peep_csig_kill(d, cmp_sig);
            return xa_be_a64_peep_run_r6(
              r1,
              cfg,
              safe_slot_min,
              fpd_env,
              fpd1,
              cm1,
              am1,
              sm1,
              qsm1,
              em1,
              kt1,
              cs1,
              mvclr_p,
              edge_m,
              al_cons(ins, acc)
            );
          }
        }
      }
    }
  } else if (al_equal(xar_case_k, al_sym("ubfm")) || al_equal(xar_case_k, al_sym("sbfm"))) {
    const auto d = al_nth(int64_t{1}, ins);
    const auto rn = al_nth(int64_t{2}, ins);
    const auto immr = al_nth(int64_t{3}, ins);
    const auto imms = al_nth(int64_t{4}, ins);
    const auto is_lsl = (al_eq(op, al_sym("ubfm")) && (immr >= int64_t{1}) && (imms == al_fx_sub(immr, int64_t{1})));
    const auto lsl_k = al_if(al_truthy(is_lsl), [&]() { return al_fx_sub(int64_t{64}, immr); }, [&]() { return int64_t{0}; });
    const auto retgt = xa_be_a64_peep_try_retarget(ins, r1);
    const auto sh_alu = al_if((al_is_null(retgt) && al_is_pair(r1)), [&]() { return xa_be_a64_peep_fold_shift_alu_ex(ins, al_head(r1), al_tail(r1)); }, [&]() { return nullptr; });
    if (!al_is_null(retgt)) {
      return xa_be_a64_peep_run_r6(
        al_cons(retgt, al_tail(r1)),
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        cmp_sig,
        mvclr_p,
        edge_m,
        acc
      );
    } else if ((immr == int64_t{0}) &&
      (d < int64_t{31}) &&
      (rn < int64_t{31}) &&
      (!al_is_null(ext_m)) &&
      al_truthy(xa_be_a64_peep_ext_redundant_p(
        xa_be_a64_peep_al_get(rn, ext_m),
        al_eq(op, al_sym("sbfm")),
        imms
      ))) {
      if (d == rn) {
        return xa_be_a64_peep_run_r6(
          r1,
          cfg,
          safe_slot_min,
          fpd_env,
          fpd1,
          copy_m,
          and_m,
          slot_m,
          qslot_m,
          ext_m,
          kt,
          cmp_sig,
          mvclr_p,
          edge_m,
          acc
        );
      } else {
        return xa_be_a64_peep_run_r6(
          al_cons(al_list(al_sym("mov-rr"), d, rn), r1),
          cfg,
          safe_slot_min,
          fpd_env,
          fpd1,
          copy_m,
          and_m,
          slot_m,
          qslot_m,
          ext_m,
          kt,
          cmp_sig,
          mvclr_p,
          edge_m,
          acc
        );
      }
    } else if (al_truthy(is_lsl) &&
      (d < int64_t{31}) &&
      (rn < int64_t{31}) &&
      al_is_pair(r1) &&
      al_eq(al_head(al_head(r1)), al_sym("and-bm")) &&
      (al_nth(int64_t{1}, al_head(r1)) < int64_t{31}) &&
      al_equal(al_nth(int64_t{2}, al_head(r1)), d) &&
      (al_nth(int64_t{3}, al_head(r1)) >= int64_t{1}) &&
      (al_nth(int64_t{4}, al_head(r1)) == al_fx_sub(al_nth(int64_t{3}, al_head(r1)), int64_t{1})) &&
      (al_fx_sub(int64_t{64}, al_nth(int64_t{3}, al_head(r1))) <= lsl_k)) {
      const auto d2 = al_nth(int64_t{1}, al_head(r1));
      return xa_be_a64_peep_run_r6(
        al_if(al_equal(d2, d), [&]() { return al_cons(ins, al_tail(r1)); }, [&]() { return al_cons(ins, al_cons(al_list(al_sym("mov-rr"), d2, d), al_tail(r1))); }),
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        cmp_sig,
        mvclr_p,
        edge_m,
        acc
      );
    } else if (al_truthy(is_lsl) &&
      (d < int64_t{31}) &&
      (rn < int64_t{31}) &&
      al_is_pair(r1) &&
      al_eq(al_head(al_head(r1)), al_sym("and-bm")) &&
      al_equal(al_nth(int64_t{1}, al_head(r1)), d) &&
      al_equal(al_nth(int64_t{2}, al_head(r1)), d) &&
      al_truthy([&]() -> AlVal {
        const auto ir1 = al_nth(int64_t{3}, al_head(r1));
        const auto lo = al_if((ir1 == int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return al_fx_sub(int64_t{64}, ir1); });
        const auto hi = al_fx_add(lo, al_nth(int64_t{4}, al_head(r1)));
        return ((lo <= lsl_k) && (hi < int64_t{63}));
      }())) {
      const auto ir1 = al_nth(int64_t{3}, al_head(r1));
      const auto lo = al_if((ir1 == int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return al_fx_sub(int64_t{64}, ir1); });
      const auto hi = al_fx_add(lo, al_nth(int64_t{4}, al_head(r1)));
      const auto repl = al_if((hi < lsl_k), [&]() { return al_list(al_sym("movz"), d, int64_t{0}, int64_t{0}); }, [&]() { return al_list(al_sym("ubfm"), d, rn, immr, al_fx_sub(hi, lsl_k)); });
      return xa_be_a64_peep_run_r6(
        al_cons(repl, al_tail(r1)),
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        cmp_sig,
        mvclr_p,
        edge_m,
        acc
      );
    } else if (al_truthy(is_lsl) &&
      (d < int64_t{31}) &&
      (rn < int64_t{31}) &&
      al_is_pair(r1) &&
      (al_eq(al_head(al_head(r1)), al_sym("sbfm")) || al_eq(al_head(al_head(r1)), al_sym("ubfm"))) &&
      al_equal(al_nth(int64_t{1}, al_head(r1)), d) &&
      al_equal(al_nth(int64_t{2}, al_head(r1)), d) &&
      (al_nth(int64_t{3}, al_head(r1)) >= lsl_k) &&
      al_equal(al_nth(int64_t{4}, al_head(r1)), int64_t{63})) {
      return xa_be_a64_peep_run_r6(
        al_cons(al_list(
          al_head(al_head(r1)),
          d,
          rn,
          al_fx_sub(al_nth(int64_t{3}, al_head(r1)), lsl_k),
          al_fx_sub(int64_t{63}, lsl_k)
        ), al_tail(r1)),
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        cmp_sig,
        mvclr_p,
        edge_m,
        acc
      );
    } else if (al_eq(op, al_sym("sbfm")) &&
      (imms == int64_t{63}) &&
      (d < int64_t{31}) &&
      (rn < int64_t{31}) &&
      al_is_pair(r1) &&
      al_eq(al_head(al_head(r1)), al_sym("sbfm")) &&
      al_equal(al_nth(int64_t{1}, al_head(r1)), d) &&
      al_equal(al_nth(int64_t{2}, al_head(r1)), d) &&
      al_equal(al_nth(int64_t{3}, al_head(r1)), int64_t{0}) &&
      (al_fx_add(immr, al_nth(int64_t{4}, al_head(r1))) <= int64_t{63})) {
      return xa_be_a64_peep_run_r6(
        al_cons(al_list(al_sym("sbfm"), d, rn, immr, al_fx_add(immr, al_nth(int64_t{4}, al_head(r1)))), al_tail(r1)),
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        cmp_sig,
        mvclr_p,
        edge_m,
        acc
      );
    } else if ((al_eq(op, al_sym("ubfm")) || al_eq(op, al_sym("sbfm"))) &&
      (imms == int64_t{63}) &&
      (d < int64_t{31}) &&
      (rn < int64_t{31}) &&
      al_is_pair(r1) &&
      al_eq(al_head(al_head(r1)), al_sym("and-bm")) &&
      al_equal(al_nth(int64_t{1}, al_head(r1)), d) &&
      al_equal(al_nth(int64_t{2}, al_head(r1)), d) &&
      al_equal(al_nth(int64_t{3}, al_head(r1)), int64_t{0}) &&
      (al_fx_add(immr, al_nth(int64_t{4}, al_head(r1))) <= int64_t{63})) {
      return xa_be_a64_peep_run_r6(
        al_cons(al_list(al_sym("ubfm"), d, rn, immr, al_fx_add(immr, al_nth(int64_t{4}, al_head(r1)))), al_tail(r1)),
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        cmp_sig,
        mvclr_p,
        edge_m,
        acc
      );
    } else if (!al_is_null(sh_alu)) {
      return xa_be_a64_peep_run_r6(
        al_cons(sh_alu, al_tail(r1)),
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        cmp_sig,
        mvclr_p,
        edge_m,
        acc
      );
    } else {
      const auto cm1 = al_if(((d < int64_t{31}) && (!al_is_null(copy_m))), [&]() { return xa_be_a64_peep_al_del_copy(d, copy_m, nullptr); }, [&]() { return copy_m; });
      const auto am1 = al_if(((d < int64_t{31}) && (!al_is_null(and_m))), [&]() { return xa_be_a64_peep_al_del_and(d, and_m, nullptr); }, [&]() { return and_m; });
      const auto sm1 = al_if(((d < int64_t{31}) && (!al_is_null(slot_m))), [&]() { return xa_be_a64_peep_al_del_slot_reg(d, slot_m, nullptr); }, [&]() { return slot_m; });
      const auto em0 = al_if(((d < int64_t{31}) && (!al_is_null(ext_m))), [&]() { return xa_be_a64_peep_al_del_ext(d, ext_m, nullptr); }, [&]() { return ext_m; });
      const auto em1 = al_if(((d < int64_t{31}) && (imms >= immr)), [&]() { return al_cons(al_cons(d, al_cons((al_eq(op, al_sym("sbfm")) ? al_sym("sext") : al_sym("zext")), al_fx_sub(imms, immr))), em0); }, [&]() { return em0; });
      const auto kt1 = al_if((al_truthy(is_lsl) && (lsl_k >= int64_t{3})), [&]() { return xa_be_a64_peep_kt_set(d, nullptr, int64_t{0}, kt); }, [&]() { return xa_be_a64_peep_kt_kill(d, kt); });
      const auto cs1 = xa_be_a64_peep_csig_kill(d, cmp_sig);
      return xa_be_a64_peep_run_r6(
        r1,
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        cm1,
        am1,
        sm1,
        qslot_m,
        em1,
        kt1,
        cs1,
        mvclr_p,
        edge_m,
        al_cons(ins, acc)
      );
    }
  } else {
    return xa_be_a64_peep_run_r6_g5(
      cfg,
      safe_slot_min,
      fpd_env,
      copy_m,
      and_m,
      ext_m,
      kt,
      cmp_sig,
      mvclr_p,
      edge_m,
      acc,
      ins,
      r1,
      op,
      slot_m,
      qslot_m,
      fpd1
    );
  }
}

/// Dispatch group 5 of `xa-be-a64-peep-run-r6` covering the `and-bm and-bm0` through `cmp-sp cmp-r-asr63 ccmp-i fcmp-d fcmp-s` arms, split out to
/// respect the function size cap; unmatched keys fall through to `xa-be-a64-peep-run-r6-g6`.
// local
[[nodiscard]] AlVal xa_be_a64_peep_run_r6_g5(auto cfg, auto safe_slot_min, auto fpd_env, auto copy_m, auto and_m, auto ext_m, auto kt, auto cmp_sig, auto mvclr_p, auto edge_m, auto acc, auto ins, auto r1, auto op, auto slot_m, auto qslot_m, auto fpd1) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("and-bm")) || al_equal(xar_case_k, al_sym("and-bm0"))) {
    const auto d = al_nth(int64_t{1}, ins);
    const auto rn = al_nth(int64_t{2}, ins);
    const auto immr = al_nth(int64_t{3}, ins);
    const auto imms = al_nth(int64_t{4}, ins);
    const auto retgt = xa_be_a64_peep_try_retarget(ins, r1);
    if (!al_is_null(retgt)) {
      return xa_be_a64_peep_run_r6(
        al_cons(retgt, al_tail(r1)),
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        cmp_sig,
        mvclr_p,
        edge_m,
        acc
      );
    } else if (al_eq(op, al_sym("and-bm")) &&
      (immr == int64_t{0}) &&
      (d < int64_t{31}) &&
      (rn < int64_t{31}) &&
      (!al_is_null(ext_m)) &&
      al_truthy(xa_be_a64_peep_ext_redundant_p(xa_be_a64_peep_al_get(rn, ext_m), nullptr, imms))) {
      if (d == rn) {
        return xa_be_a64_peep_run_r6(
          r1,
          cfg,
          safe_slot_min,
          fpd_env,
          fpd1,
          copy_m,
          and_m,
          slot_m,
          qslot_m,
          ext_m,
          kt,
          cmp_sig,
          mvclr_p,
          edge_m,
          acc
        );
      } else {
        return xa_be_a64_peep_run_r6(
          al_cons(al_list(al_sym("mov-rr"), d, rn), r1),
          cfg,
          safe_slot_min,
          fpd_env,
          fpd1,
          copy_m,
          and_m,
          slot_m,
          qslot_m,
          ext_m,
          kt,
          cmp_sig,
          mvclr_p,
          edge_m,
          acc
        );
      }
    } else if (al_eq(op, al_sym("and-bm")) &&
      (immr == int64_t{61}) &&
      (imms == int64_t{60}) &&
      (d < int64_t{31}) &&
      (rn < int64_t{31}) &&
      al_equal(xa_be_a64_peep_reg_tag(rn, kt), int64_t{0})) {
      if (d == rn) {
        return xa_be_a64_peep_run_r6(
          r1,
          cfg,
          safe_slot_min,
          fpd_env,
          fpd1,
          copy_m,
          and_m,
          slot_m,
          qslot_m,
          ext_m,
          kt,
          cmp_sig,
          mvclr_p,
          edge_m,
          acc
        );
      } else {
        return xa_be_a64_peep_run_r6(
          al_cons(al_list(al_sym("mov-rr"), d, rn), r1),
          cfg,
          safe_slot_min,
          fpd_env,
          fpd1,
          copy_m,
          and_m,
          slot_m,
          qslot_m,
          ext_m,
          kt,
          cmp_sig,
          mvclr_p,
          edge_m,
          acc
        );
      }
    } else if ((d < int64_t{31}) && (rn < int64_t{31})) {
      const auto sig = al_list(rn, op, immr, imms);
      const auto cur = al_if(al_is_null(and_m), [&]() { return nullptr; }, [&]() { return xa_be_a64_peep_al_get(d, and_m); });
      if (al_equal(cur, sig)) {
        return xa_be_a64_peep_run_r6(
          r1,
          cfg,
          safe_slot_min,
          fpd_env,
          fpd1,
          copy_m,
          and_m,
          slot_m,
          qslot_m,
          ext_m,
          kt,
          cmp_sig,
          mvclr_p,
          edge_m,
          acc
        );
      } else {
        const auto cm1 = al_if(al_is_null(copy_m), [&]() { return nullptr; }, [&]() { return xa_be_a64_peep_al_del_copy(d, copy_m, nullptr); });
        const auto am0 = al_if(al_is_null(and_m), [&]() { return nullptr; }, [&]() { return xa_be_a64_peep_al_del_and(d, and_m, nullptr); });
        const auto am1 = al_if((d == rn), [&]() { return am0; }, [&]() { return al_cons(al_cons(d, sig), am0); });
        const auto sm1 = al_if(al_is_null(slot_m), [&]() { return nullptr; }, [&]() { return xa_be_a64_peep_al_del_slot_reg(d, slot_m, nullptr); });
        const auto em0 = al_if(al_is_null(ext_m), [&]() { return nullptr; }, [&]() { return xa_be_a64_peep_al_del_ext(d, ext_m, nullptr); });
        const auto em1 = al_if((al_eq(op, al_sym("and-bm")) && (immr == int64_t{0})), [&]() { return al_cons(al_cons(d, al_cons(al_sym("zext"), imms)), em0); }, [&]() { return em0; });
        const auto kt1 = xa_be_a64_peep_kt_and_bm(op, d, rn, immr, imms, kt);
        const auto cs1 = xa_be_a64_peep_csig_kill(d, cmp_sig);
        return xa_be_a64_peep_run_r6(
          r1,
          cfg,
          safe_slot_min,
          fpd_env,
          fpd1,
          cm1,
          am1,
          sm1,
          qslot_m,
          em1,
          kt1,
          cs1,
          mvclr_p,
          edge_m,
          al_cons(ins, acc)
        );
      }
    } else if (d < int64_t{31}) {
      const auto cm1 = al_if(al_is_null(copy_m), [&]() { return nullptr; }, [&]() { return xa_be_a64_peep_al_del_copy(d, copy_m, nullptr); });
      const auto am1 = al_if(al_is_null(and_m), [&]() { return nullptr; }, [&]() { return xa_be_a64_peep_al_del_and(d, and_m, nullptr); });
      const auto sm1 = al_if(al_is_null(slot_m), [&]() { return nullptr; }, [&]() { return xa_be_a64_peep_al_del_slot_reg(d, slot_m, nullptr); });
      const auto em0 = al_if(al_is_null(ext_m), [&]() { return nullptr; }, [&]() { return xa_be_a64_peep_al_del_ext(d, ext_m, nullptr); });
      const auto em1 = al_if((al_eq(op, al_sym("and-bm")) && (immr == int64_t{0})), [&]() { return al_cons(al_cons(d, al_cons(al_sym("zext"), imms)), em0); }, [&]() { return em0; });
      const auto kt1 = xa_be_a64_peep_kt_and_bm(op, d, rn, immr, imms, kt);
      const auto cs1 = xa_be_a64_peep_csig_kill(d, cmp_sig);
      return xa_be_a64_peep_run_r6(
        r1,
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        cm1,
        am1,
        sm1,
        qslot_m,
        em1,
        kt1,
        cs1,
        mvclr_p,
        edge_m,
        al_cons(ins, acc)
      );
    } else {
      return xa_be_a64_peep_run_r6(
        r1,
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        cmp_sig,
        mvclr_p,
        edge_m,
        al_cons(ins, acc)
      );
    }
  } else if (al_equal(xar_case_k, al_sym("mul"))) {
    const auto retgt = xa_be_a64_peep_try_retarget(ins, r1);
    const auto ma = al_if((al_is_null(retgt) && al_is_pair(r1)), [&]() { return xa_be_a64_peep_fold_mul_add_ex(ins, al_head(r1), al_tail(r1)); }, [&]() { return nullptr; });
    if (!al_is_null(retgt)) {
      return xa_be_a64_peep_run_r6(
        al_cons(retgt, al_tail(r1)),
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        cmp_sig,
        mvclr_p,
        edge_m,
        acc
      );
    } else if (!al_is_null(ma)) {
      return xa_be_a64_peep_run_r6(
        al_cons(ma, al_tail(r1)),
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        cmp_sig,
        mvclr_p,
        edge_m,
        acc
      );
    } else {
      const auto d = al_nth(int64_t{1}, ins);
      const auto cm1 = al_if(((d < int64_t{31}) && (!al_is_null(copy_m))), [&]() { return xa_be_a64_peep_al_del_copy(d, copy_m, nullptr); }, [&]() { return copy_m; });
      const auto am1 = al_if(((d < int64_t{31}) && (!al_is_null(and_m))), [&]() { return xa_be_a64_peep_al_del_and(d, and_m, nullptr); }, [&]() { return and_m; });
      const auto sm1 = al_if(((d < int64_t{31}) && (!al_is_null(slot_m))), [&]() { return xa_be_a64_peep_al_del_slot_reg(d, slot_m, nullptr); }, [&]() { return slot_m; });
      const auto em1 = al_if(((d < int64_t{31}) && (!al_is_null(ext_m))), [&]() { return xa_be_a64_peep_al_del_ext(d, ext_m, nullptr); }, [&]() { return ext_m; });
      const auto kt1 = xa_be_a64_peep_kt_for_op(op, ins, d, kt, al_at_c<7>(cfg));
      const auto cs1 = xa_be_a64_peep_csig_kill(d, cmp_sig);
      return xa_be_a64_peep_run_r6(
        r1,
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        cm1,
        am1,
        sm1,
        qslot_m,
        em1,
        kt1,
        cs1,
        mvclr_p,
        edge_m,
        al_cons(ins, acc)
      );
    }
  } else if (al_equal(xar_case_k, al_sym("ldur-x"))) {
    const auto retgt = xa_be_a64_peep_try_retarget(ins, r1);
    if (!al_is_null(retgt)) {
      return xa_be_a64_peep_run_r6(
        al_cons(retgt, al_tail(r1)),
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        cmp_sig,
        mvclr_p,
        edge_m,
        acc
      );
    } else {
      const auto rt = al_nth(int64_t{1}, ins);
      const auto rn = al_nth(int64_t{2}, ins);
      const auto off = al_nth(int64_t{3}, ins);
      if (al_equal(rn, int64_t{29}) &&
        (rt < int64_t{31}) &&
        (off < int64_t{0}) &&
        (off >= safe_slot_min)) {
        const auto cached = al_if(al_is_null(slot_m), [&]() { return nullptr; }, [&]() { return xa_be_a64_peep_al_get(off, slot_m); });
        if ((!al_is_null(cached)) && (cached == rt)) {
          return xa_be_a64_peep_run_r6(
            r1,
            cfg,
            safe_slot_min,
            fpd_env,
            fpd1,
            copy_m,
            and_m,
            slot_m,
            qslot_m,
            ext_m,
            kt,
            cmp_sig,
            mvclr_p,
            edge_m,
            acc
          );
        } else if (!al_is_null(cached)) {
          return xa_be_a64_peep_run_r6(
            al_cons(al_list(al_sym("mov-rr"), rt, cached), r1),
            cfg,
            safe_slot_min,
            fpd_env,
            fpd1,
            copy_m,
            and_m,
            slot_m,
            qslot_m,
            ext_m,
            kt,
            cmp_sig,
            mvclr_p,
            edge_m,
            acc
          );
        } else {
          const auto cm1 = al_if(al_is_null(copy_m), [&]() { return nullptr; }, [&]() { return xa_be_a64_peep_al_del_copy(rt, copy_m, nullptr); });
          const auto am1 = al_if(al_is_null(and_m), [&]() { return nullptr; }, [&]() { return xa_be_a64_peep_al_del_and(rt, and_m, nullptr); });
          const auto sm0 = [&]() -> AlVal {
            if (al_is_null(slot_m)) {
              return nullptr;
            } else {
              return xa_be_a64_peep_al_del_slot_reg(
                rt,
                xa_be_a64_peep_al_del_slot_off(off, slot_m, nullptr),
                nullptr
              );
            }
          }();
          const auto sm1 = al_if((rt == int64_t{29}), [&]() { return sm0; }, [&]() { return al_cons(al_cons(off, rt), sm0); });
          const auto em1 = al_if(al_is_null(ext_m), [&]() { return nullptr; }, [&]() { return xa_be_a64_peep_al_del_ext(rt, ext_m, nullptr); });
          const auto kt1 = xa_be_a64_peep_kt_kill(rt, kt);
          const auto cs1 = xa_be_a64_peep_csig_kill(rt, cmp_sig);
          return xa_be_a64_peep_run_r6(
            r1,
            cfg,
            safe_slot_min,
            fpd_env,
            fpd1,
            cm1,
            am1,
            sm1,
            qslot_m,
            em1,
            kt1,
            cs1,
            mvclr_p,
            edge_m,
            al_cons(ins, acc)
          );
        }
      } else {
        const auto cm1 = al_if(((rt < int64_t{31}) && (!al_is_null(copy_m))), [&]() { return xa_be_a64_peep_al_del_copy(rt, copy_m, nullptr); }, [&]() { return copy_m; });
        const auto am1 = al_if(((rt < int64_t{31}) && (!al_is_null(and_m))), [&]() { return xa_be_a64_peep_al_del_and(rt, and_m, nullptr); }, [&]() { return and_m; });
        const auto sm1 = al_if(((rt < int64_t{31}) && (!al_is_null(slot_m))), [&]() { return xa_be_a64_peep_al_del_slot_reg(rt, slot_m, nullptr); }, [&]() { return slot_m; });
        const auto em1 = al_if(((rt < int64_t{31}) && (!al_is_null(ext_m))), [&]() { return xa_be_a64_peep_al_del_ext(rt, ext_m, nullptr); }, [&]() { return ext_m; });
        const auto kt1 = xa_be_a64_peep_kt_kill(rt, kt);
        const auto cs1 = xa_be_a64_peep_csig_kill(rt, cmp_sig);
        return xa_be_a64_peep_run_r6(
          r1,
          cfg,
          safe_slot_min,
          fpd_env,
          fpd1,
          cm1,
          am1,
          sm1,
          qslot_m,
          em1,
          kt1,
          cs1,
          mvclr_p,
          edge_m,
          al_cons(ins, acc)
        );
      }
    }
  } else if (al_equal(xar_case_k, al_sym("stur-x"))) {
    const auto rt = al_nth(int64_t{1}, ins);
    const auto rn = al_nth(int64_t{2}, ins);
    const auto off = al_nth(int64_t{3}, ins);
    if (!(al_equal(rn, int64_t{29}))) {
      return xa_be_a64_peep_run_r6(
        r1,
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        cmp_sig,
        nullptr,
        edge_m,
        al_cons(ins, acc)
      );
    } else if ((off < int64_t{0}) && (off >= safe_slot_min)) {
      const auto cached = al_if(al_is_null(slot_m), [&]() { return nullptr; }, [&]() { return xa_be_a64_peep_al_get(off, slot_m); });
      if ((rt < int64_t{31}) && (!al_is_null(cached)) && (cached == rt)) {
        return xa_be_a64_peep_run_r6(
          r1,
          cfg,
          safe_slot_min,
          fpd_env,
          fpd1,
          copy_m,
          and_m,
          slot_m,
          qslot_m,
          ext_m,
          kt,
          cmp_sig,
          mvclr_p,
          edge_m,
          acc
        );
      } else {
        const auto sm0 = al_if(al_is_null(slot_m), [&]() { return nullptr; }, [&]() { return xa_be_a64_peep_al_del_slot_overlap(off, int64_t{8}, slot_m, nullptr); });
        const auto sm1 = al_if(((rt < int64_t{31}) && (!(rt == int64_t{29}))), [&]() { return al_cons(al_cons(off, rt), sm0); }, [&]() { return sm0; });
        return xa_be_a64_peep_run_r6(
          r1,
          cfg,
          safe_slot_min,
          fpd_env,
          fpd1,
          copy_m,
          and_m,
          sm1,
          nullptr,
          ext_m,
          kt,
          cmp_sig,
          mvclr_p,
          edge_m,
          al_cons(ins, acc)
        );
      }
    } else {
      return xa_be_a64_peep_run_r6(
        r1,
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        nullptr,
        nullptr,
        ext_m,
        kt,
        cmp_sig,
        mvclr_p,
        edge_m,
        al_cons(ins, acc)
      );
    }
  } else if (al_equal(xar_case_k, al_sym("ldur-q"))) {
    const auto rt = al_nth(int64_t{1}, ins);
    const auto rn = al_nth(int64_t{2}, ins);
    const auto off = al_nth(int64_t{3}, ins);
    if (al_equal(rn, int64_t{29}) && (off < int64_t{0}) && (off >= safe_slot_min)) {
      const auto cached = al_if(al_is_null(qslot_m), [&]() { return nullptr; }, [&]() { return xa_be_a64_peep_al_get(off, qslot_m); });
      if ((!al_is_null(cached)) && (cached == rt)) {
        return xa_be_a64_peep_run_r6(
          r1,
          cfg,
          safe_slot_min,
          fpd_env,
          fpd1,
          copy_m,
          and_m,
          slot_m,
          qslot_m,
          ext_m,
          kt,
          cmp_sig,
          mvclr_p,
          edge_m,
          acc
        );
      } else if (!al_is_null(cached)) {
        const auto qsm1 = xa_be_a64_peep_al_del_slot_reg(rt, qslot_m, nullptr);
        return xa_be_a64_peep_run_r6(
          r1,
          cfg,
          safe_slot_min,
          fpd_env,
          fpd1,
          copy_m,
          and_m,
          slot_m,
          qsm1,
          ext_m,
          kt,
          cmp_sig,
          mvclr_p,
          edge_m,
          al_cons(al_list(al_sym("v-mov"), rt, cached), acc)
        );
      } else {
        const auto qsm0 = [&]() -> AlVal {
          if (al_is_null(qslot_m)) {
            return nullptr;
          } else {
            return xa_be_a64_peep_al_del_slot_reg(
              rt,
              xa_be_a64_peep_al_del_slot_off(off, qslot_m, nullptr),
              nullptr
            );
          }
        }();
        const auto qsm1 = al_cons(al_cons(off, rt), qsm0);
        return xa_be_a64_peep_run_r6(
          r1,
          cfg,
          safe_slot_min,
          fpd_env,
          fpd1,
          copy_m,
          and_m,
          slot_m,
          qsm1,
          ext_m,
          kt,
          cmp_sig,
          mvclr_p,
          edge_m,
          al_cons(ins, acc)
        );
      }
    } else {
      const auto qsm1 = al_if(al_is_null(qslot_m), [&]() { return nullptr; }, [&]() { return xa_be_a64_peep_al_del_slot_reg(rt, qslot_m, nullptr); });
      return xa_be_a64_peep_run_r6(
        r1,
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qsm1,
        ext_m,
        kt,
        cmp_sig,
        mvclr_p,
        edge_m,
        al_cons(ins, acc)
      );
    }
  } else if (al_equal(xar_case_k, al_sym("stur-q"))) {
    const auto rt = al_nth(int64_t{1}, ins);
    const auto rn = al_nth(int64_t{2}, ins);
    const auto off = al_nth(int64_t{3}, ins);
    if (!(al_equal(rn, int64_t{29}))) {
      return xa_be_a64_peep_run_r6(
        r1,
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        cmp_sig,
        nullptr,
        edge_m,
        al_cons(ins, acc)
      );
    } else if ((off < int64_t{0}) && (off >= safe_slot_min)) {
      const auto cached = al_if(al_is_null(qslot_m), [&]() { return nullptr; }, [&]() { return xa_be_a64_peep_al_get(off, qslot_m); });
      if ((!al_is_null(cached)) && (cached == rt)) {
        return xa_be_a64_peep_run_r6(
          r1,
          cfg,
          safe_slot_min,
          fpd_env,
          fpd1,
          copy_m,
          and_m,
          slot_m,
          qslot_m,
          ext_m,
          kt,
          cmp_sig,
          mvclr_p,
          edge_m,
          acc
        );
      } else {
        const auto qsm0 = al_if(al_is_null(qslot_m), [&]() { return nullptr; }, [&]() { return xa_be_a64_peep_al_del_slot_overlap(off, int64_t{16}, qslot_m, nullptr); });
        const auto qsm1 = al_cons(al_cons(off, rt), qsm0);
        return xa_be_a64_peep_run_r6(
          r1,
          cfg,
          safe_slot_min,
          fpd_env,
          fpd1,
          copy_m,
          and_m,
          nullptr,
          qsm1,
          ext_m,
          kt,
          cmp_sig,
          mvclr_p,
          edge_m,
          al_cons(ins, acc)
        );
      }
    } else {
      return xa_be_a64_peep_run_r6(
        r1,
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        nullptr,
        nullptr,
        ext_m,
        kt,
        cmp_sig,
        mvclr_p,
        edge_m,
        al_cons(ins, acc)
      );
    }
  } else if (al_equal(xar_case_k, al_sym("cmp-sp")) || al_equal(xar_case_k, al_sym("cmp-r-asr63")) || al_equal(xar_case_k, al_sym("ccmp-i")) || al_equal(xar_case_k, al_sym("fcmp-d")) || al_equal(xar_case_k, al_sym("fcmp-s"))) {
    return xa_be_a64_peep_run_r6(
      r1,
      cfg,
      safe_slot_min,
      fpd_env,
      fpd1,
      copy_m,
      and_m,
      slot_m,
      qslot_m,
      ext_m,
      kt,
      nullptr,
      mvclr_p,
      edge_m,
      al_cons(ins, acc)
    );
  } else {
    return xa_be_a64_peep_run_r6_g6(
      cfg,
      safe_slot_min,
      fpd_env,
      copy_m,
      and_m,
      ext_m,
      kt,
      cmp_sig,
      mvclr_p,
      edge_m,
      acc,
      ins,
      r1,
      op,
      slot_m,
      qslot_m,
      fpd1
    );
  }
}

/// True when `(bl "rt_alloc_clo")` follows within `k` straight-line setup instructions (before any label, branch, or other call).
// local
[[nodiscard]] AlVal xa_be_a64_peep_near_alloc_clo_p(auto xs, auto k) {
  if (al_is_null(xs) || (k <= int64_t{0})) {
    return nullptr;
  } else if (al_equal(al_head(xs), sexp(al_sym("bl"), "rt_alloc_clo"))) {
    return true;
  } else if (al_truthy(al_member(al_head(al_head(xs)), sexp(
    al_sym("lbl"),
    al_sym("b"),
    al_sym("bcond"),
    al_sym("cbz"),
    al_sym("cbnz"),
    al_sym("tbz"),
    al_sym("tbnz"),
    al_sym("bl"),
    al_sym("blr"),
    al_sym("br"),
    al_sym("ret"),
    al_sym("brk")
  )))) {
    return nullptr;
  } else {
    return xa_be_a64_peep_near_alloc_clo_p(al_tail(xs), al_fx_sub(k, int64_t{1}));
  }
}

/// Dispatch group 6 of `xa-be-a64-peep-run-r6` covering the `bcond-far cbz-far cbnz-far tbz-far tb...` through `add-r add-r-lsl` arms, split out to
/// respect the function size cap; unmatched keys fall through to `xa-be-a64-peep-run-r6-g7`.
// local
[[nodiscard]] AlVal xa_be_a64_peep_run_r6_g6(auto cfg, auto safe_slot_min, auto fpd_env, auto copy_m, auto and_m, auto ext_m, auto kt, auto cmp_sig, auto mvclr_p, auto edge_m, auto acc, auto ins, auto r1, auto op, auto slot_m, auto qslot_m, auto fpd1) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz-far")) || al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz-far"))) {
    return xa_be_a64_peep_run_r6(
      r1,
      cfg,
      safe_slot_min,
      fpd_env,
      fpd1,
      copy_m,
      and_m,
      slot_m,
      qslot_m,
      ext_m,
      kt,
      cmp_sig,
      mvclr_p,
      edge_m,
      al_cons(ins, acc)
    );
  } else if (al_equal(xar_case_k, al_sym("ldr-d")) || al_equal(xar_case_k, al_sym("ldur-d")) || al_equal(xar_case_k, al_sym("ldr-s")) || al_equal(xar_case_k, al_sym("ldur-s")) || al_equal(xar_case_k, al_sym("ldr-q")) || al_equal(xar_case_k, al_sym("ldr-rd")) || al_equal(xar_case_k, al_sym("ldr-rs")) || al_equal(xar_case_k, al_sym("ldr-rq")) || al_equal(xar_case_k, al_sym("fadd-d")) || al_equal(xar_case_k, al_sym("fsub-d")) || al_equal(xar_case_k, al_sym("fmul-d")) || al_equal(xar_case_k, al_sym("fdiv-d")) || al_equal(xar_case_k, al_sym("fsqrt-d")) || al_equal(xar_case_k, al_sym("frintm-d")) || al_equal(xar_case_k, al_sym("frintp-d")) || al_equal(xar_case_k, al_sym("frintz-d")) || al_equal(xar_case_k, al_sym("fmadd-d")) || al_equal(xar_case_k, al_sym("fmsub-d")) || al_equal(xar_case_k, al_sym("fcsel-d")) || al_equal(xar_case_k, al_sym("fmov-dd")) || al_equal(xar_case_k, al_sym("fmov-dx")) || al_equal(xar_case_k, al_sym("scvtf-dx")) || al_equal(xar_case_k, al_sym("fadd-s")) || al_equal(xar_case_k, al_sym("fsub-s")) || al_equal(xar_case_k, al_sym("fmul-s")) || al_equal(xar_case_k, al_sym("fdiv-s")) || al_equal(xar_case_k, al_sym("fsqrt-s")) || al_equal(xar_case_k, al_sym("fmadd-s")) || al_equal(xar_case_k, al_sym("fmsub-s")) || al_equal(xar_case_k, al_sym("fcvt-ds")) || al_equal(xar_case_k, al_sym("fcvt-sd")) || al_equal(xar_case_k, al_sym("fmov-ss")) || al_equal(xar_case_k, al_sym("fmov-sx")) || al_equal(xar_case_k, al_sym("fcvt-sh")) || al_equal(xar_case_k, al_sym("fcvt-hs")) || al_equal(xar_case_k, al_sym("v-fcvtl-h")) || al_equal(xar_case_k, al_sym("v-fcvtl2-h")) || al_equal(xar_case_k, al_sym("v-fcvtn-h")) || al_equal(xar_case_k, al_sym("v-fcvtn2-h")) || al_equal(xar_case_k, al_sym("cnt-8b")) || al_equal(xar_case_k, al_sym("addv-8b")) || al_equal(xar_case_k, al_sym("v-mov")) || al_equal(xar_case_k, al_sym("v-fcvtl")) || al_equal(xar_case_k, al_sym("v-fcvtl2")) || al_equal(xar_case_k, al_sym("v-sxtl")) || al_equal(xar_case_k, al_sym("v-addp-d")) || al_equal(xar_case_k, al_sym("v-faddp-d")) || al_equal(xar_case_k, al_sym("v-dup-s")) || al_equal(xar_case_k, al_sym("v-dup-d")) || al_equal(xar_case_k, al_sym("v-movi0")) || al_equal(xar_case_k, al_sym("fmov-di")) || al_equal(xar_case_k, al_sym("v-rev32")) || al_equal(xar_case_k, al_sym("v-sha1c")) || al_equal(xar_case_k, al_sym("v-sha1p")) || al_equal(xar_case_k, al_sym("v-sha1m")) || al_equal(xar_case_k, al_sym("v-sha1su0")) || al_equal(xar_case_k, al_sym("v-sha1h")) || al_equal(xar_case_k, al_sym("v-sha1su1")) || al_equal(xar_case_k, al_sym("v-sha256h")) || al_equal(xar_case_k, al_sym("v-sha256h2")) || al_equal(xar_case_k, al_sym("v-sha256su0")) || al_equal(xar_case_k, al_sym("v-sha256su1")) || al_equal(xar_case_k, al_sym("v-smull-h8")) || al_equal(xar_case_k, al_sym("v-smull2-h8")) || al_equal(xar_case_k, al_sym("v-smull-s4")) || al_equal(xar_case_k, al_sym("v-smull2-s4")) || al_equal(xar_case_k, al_sym("v-addp-s4")) || al_equal(xar_case_k, al_sym("v-saddlp-s4")) || al_equal(xar_case_k, al_sym("v-sdot-s4"))) {
    const auto qsm1 = al_if(al_is_null(qslot_m), [&]() { return nullptr; }, [&]() { return xa_be_a64_peep_al_del_slot_reg(al_nth(int64_t{1}, ins), qslot_m, nullptr); });
    return xa_be_a64_peep_run_r6(
      r1,
      cfg,
      safe_slot_min,
      fpd_env,
      fpd1,
      copy_m,
      and_m,
      slot_m,
      qsm1,
      ext_m,
      kt,
      cmp_sig,
      mvclr_p,
      edge_m,
      al_cons(ins, acc)
    );
  } else if (al_equal(xar_case_k, al_sym("v-add")) || al_equal(xar_case_k, al_sym("v-sub")) || al_equal(xar_case_k, al_sym("v-mul")) || al_equal(xar_case_k, al_sym("v-mla")) || al_equal(xar_case_k, al_sym("v-smin")) || al_equal(xar_case_k, al_sym("v-smax")) || al_equal(xar_case_k, al_sym("v-cmeq")) || al_equal(xar_case_k, al_sym("v-cmgt")) || al_equal(xar_case_k, al_sym("v-fadd")) || al_equal(xar_case_k, al_sym("v-fsub")) || al_equal(xar_case_k, al_sym("v-fmul")) || al_equal(xar_case_k, al_sym("v-fdiv")) || al_equal(xar_case_k, al_sym("v-fsqrt")) || al_equal(xar_case_k, al_sym("v-fmla")) || al_equal(xar_case_k, al_sym("v-fmls")) || al_equal(xar_case_k, al_sym("v-fcmeq")) || al_equal(xar_case_k, al_sym("v-fcmgt")) || al_equal(xar_case_k, al_sym("v-orr")) || al_equal(xar_case_k, al_sym("v-and")) || al_equal(xar_case_k, al_sym("v-eor")) || al_equal(xar_case_k, al_sym("v-bsl")) || al_equal(xar_case_k, al_sym("v-ushr")) || al_equal(xar_case_k, al_sym("v-usra")) || al_equal(xar_case_k, al_sym("v-addv")) || al_equal(xar_case_k, al_sym("v-sminv")) || al_equal(xar_case_k, al_sym("v-smaxv")) || al_equal(xar_case_k, al_sym("v-dup-gpr")) || al_equal(xar_case_k, al_sym("v-dup-elt"))) {
    const auto vd = al_if((al_eq(op, al_sym("v-eor")) && al_is_int(al_nth(int64_t{1}, ins))), [&]() { return al_nth(int64_t{1}, ins); }, [&]() { return al_nth(int64_t{2}, ins); });
    const auto qsm1 = al_if(al_is_null(qslot_m), [&]() { return nullptr; }, [&]() { return xa_be_a64_peep_al_del_slot_reg(vd, qslot_m, nullptr); });
    return xa_be_a64_peep_run_r6(
      r1,
      cfg,
      safe_slot_min,
      fpd_env,
      fpd1,
      copy_m,
      and_m,
      slot_m,
      qsm1,
      ext_m,
      kt,
      cmp_sig,
      mvclr_p,
      edge_m,
      al_cons(ins, acc)
    );
  } else if (al_equal(xar_case_k, al_sym("ldp-d-off")) || al_equal(xar_case_k, al_sym("ldp-q-off"))) {
    const auto qsm0 = al_if(al_is_null(qslot_m), [&]() { return nullptr; }, [&]() { return xa_be_a64_peep_al_del_slot_reg(al_nth(int64_t{1}, ins), qslot_m, nullptr); });
    const auto qsm1 = al_if(al_is_null(qsm0), [&]() { return nullptr; }, [&]() { return xa_be_a64_peep_al_del_slot_reg(al_nth(int64_t{2}, ins), qsm0, nullptr); });
    return xa_be_a64_peep_run_r6(
      r1,
      cfg,
      safe_slot_min,
      fpd_env,
      fpd1,
      copy_m,
      and_m,
      slot_m,
      qsm1,
      ext_m,
      kt,
      cmp_sig,
      mvclr_p,
      edge_m,
      al_cons(ins, acc)
    );
  } else if (al_equal(xar_case_k, al_sym("ldp-off"))) {
    const auto r0 = al_nth(int64_t{1}, ins);
    const auto r2 = al_nth(int64_t{2}, ins);
    const auto cm0 = al_if(((r0 < int64_t{31}) && (!al_is_null(copy_m))), [&]() { return xa_be_a64_peep_al_del_copy(r0, copy_m, nullptr); }, [&]() { return copy_m; });
    const auto cm1 = al_if(((r2 < int64_t{31}) && (!al_is_null(cm0))), [&]() { return xa_be_a64_peep_al_del_copy(r2, cm0, nullptr); }, [&]() { return cm0; });
    const auto am0 = al_if(((r0 < int64_t{31}) && (!al_is_null(and_m))), [&]() { return xa_be_a64_peep_al_del_and(r0, and_m, nullptr); }, [&]() { return and_m; });
    const auto am1 = al_if(((r2 < int64_t{31}) && (!al_is_null(am0))), [&]() { return xa_be_a64_peep_al_del_and(r2, am0, nullptr); }, [&]() { return am0; });
    const auto sm0 = al_if(((r0 < int64_t{31}) && (!al_is_null(slot_m))), [&]() { return xa_be_a64_peep_al_del_slot_reg(r0, slot_m, nullptr); }, [&]() { return slot_m; });
    const auto sm1 = al_if(((r2 < int64_t{31}) && (!al_is_null(sm0))), [&]() { return xa_be_a64_peep_al_del_slot_reg(r2, sm0, nullptr); }, [&]() { return sm0; });
    const auto em0 = al_if(((r0 < int64_t{31}) && (!al_is_null(ext_m))), [&]() { return xa_be_a64_peep_al_del_ext(r0, ext_m, nullptr); }, [&]() { return ext_m; });
    const auto em1 = al_if(((r2 < int64_t{31}) && (!al_is_null(em0))), [&]() { return xa_be_a64_peep_al_del_ext(r2, em0, nullptr); }, [&]() { return em0; });
    const auto kt1 = xa_be_a64_peep_kt_kill(r2, xa_be_a64_peep_kt_kill(r0, kt));
    const auto cs1 = xa_be_a64_peep_csig_kill(r2, xa_be_a64_peep_csig_kill(r0, cmp_sig));
    return xa_be_a64_peep_run_r6(
      r1,
      cfg,
      safe_slot_min,
      fpd_env,
      fpd1,
      cm1,
      am1,
      sm1,
      qslot_m,
      em1,
      kt1,
      cs1,
      mvclr_p,
      edge_m,
      al_cons(ins, acc)
    );
  } else if (al_equal(xar_case_k, al_sym("adr-str-x"))) {
    const auto d = al_nth(int64_t{2}, ins);
    const auto cm1 = al_if(((d < int64_t{31}) && (!al_is_null(copy_m))), [&]() { return xa_be_a64_peep_al_del_copy(d, copy_m, nullptr); }, [&]() { return copy_m; });
    const auto sm1 = al_if(((d < int64_t{31}) && (!al_is_null(slot_m))), [&]() { return xa_be_a64_peep_al_del_slot_reg(d, slot_m, nullptr); }, [&]() { return slot_m; });
    const auto em1 = al_if(((d < int64_t{31}) && (!al_is_null(ext_m))), [&]() { return xa_be_a64_peep_al_del_ext(d, ext_m, nullptr); }, [&]() { return ext_m; });
    const auto kt1 = xa_be_a64_peep_kt_kill(d, kt);
    const auto cs1 = xa_be_a64_peep_csig_kill(d, cmp_sig);
    return xa_be_a64_peep_run_r6(
      r1,
      cfg,
      safe_slot_min,
      fpd_env,
      fpd1,
      cm1,
      nullptr,
      sm1,
      qslot_m,
      em1,
      kt1,
      cs1,
      nullptr,
      edge_m,
      al_cons(ins, acc)
    );
  } else if (al_equal(xar_case_k, al_sym("str-x"))) {
    const auto rt = al_nth(int64_t{1}, ins);
    const auto rn = al_nth(int64_t{2}, ins);
    const auto off = al_nth(int64_t{3}, ins);
    if (al_equal(rt, int64_t{31}) && al_equal(rn, int64_t{28}) && al_equal(off, int64_t{224})) {
      if (al_truthy(mvclr_p)) {
        return xa_be_a64_peep_run_r6(
          r1,
          cfg,
          safe_slot_min,
          fpd_env,
          fpd1,
          copy_m,
          and_m,
          slot_m,
          qslot_m,
          ext_m,
          kt,
          cmp_sig,
          true,
          edge_m,
          acc
        );
      } else {
        return xa_be_a64_peep_run_r6(
          r1,
          cfg,
          safe_slot_min,
          fpd_env,
          fpd1,
          copy_m,
          and_m,
          slot_m,
          qslot_m,
          ext_m,
          kt,
          cmp_sig,
          true,
          edge_m,
          al_cons(ins, acc)
        );
      }
    } else if (al_equal(rn, int64_t{29})) {
      return xa_be_a64_peep_run_r6(
        r1,
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        nullptr,
        nullptr,
        ext_m,
        kt,
        cmp_sig,
        mvclr_p,
        edge_m,
        al_cons(ins, acc)
      );
    } else {
      return xa_be_a64_peep_run_r6(
        r1,
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        cmp_sig,
        nullptr,
        edge_m,
        al_cons(ins, acc)
      );
    }
  } else if (al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("str-h")) || al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("str-b")) || al_equal(xar_case_k, al_sym("stur-b")) || al_equal(xar_case_k, al_sym("str-d")) || al_equal(xar_case_k, al_sym("stur-d")) || al_equal(xar_case_k, al_sym("str-s")) || al_equal(xar_case_k, al_sym("stur-s")) || al_equal(xar_case_k, al_sym("str-q"))) {
    if (!(al_equal(al_nth(int64_t{2}, ins), int64_t{29}))) {
      return xa_be_a64_peep_run_r6(
        r1,
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        cmp_sig,
        nullptr,
        edge_m,
        al_cons(ins, acc)
      );
    } else {
      return xa_be_a64_peep_run_r6(
        r1,
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        nullptr,
        nullptr,
        ext_m,
        kt,
        cmp_sig,
        mvclr_p,
        edge_m,
        al_cons(ins, acc)
      );
    }
  } else if (al_equal(xar_case_k, al_sym("str-rx")) || al_equal(xar_case_k, al_sym("str-rw")) || al_equal(xar_case_k, al_sym("str-rh")) || al_equal(xar_case_k, al_sym("str-rb")) || al_equal(xar_case_k, al_sym("str-rd")) || al_equal(xar_case_k, al_sym("str-rs")) || al_equal(xar_case_k, al_sym("str-rq"))) {
    if (al_equal(al_nth(int64_t{2}, ins), int64_t{29}) ||
      al_equal(al_nth(int64_t{3}, ins), int64_t{29})) {
      return xa_be_a64_peep_run_r6(
        r1,
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        nullptr,
        nullptr,
        ext_m,
        kt,
        cmp_sig,
        nullptr,
        edge_m,
        al_cons(ins, acc)
      );
    } else {
      return xa_be_a64_peep_run_r6(
        r1,
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        cmp_sig,
        nullptr,
        edge_m,
        al_cons(ins, acc)
      );
    }
  } else if (al_equal(xar_case_k, al_sym("stp-off")) || al_equal(xar_case_k, al_sym("stp-d-off")) || al_equal(xar_case_k, al_sym("stp-q-off"))) {
    if (!(al_equal(al_nth(int64_t{3}, ins), int64_t{29}))) {
      return xa_be_a64_peep_run_r6(
        r1,
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        cmp_sig,
        nullptr,
        edge_m,
        al_cons(ins, acc)
      );
    } else {
      return xa_be_a64_peep_run_r6(
        r1,
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        nullptr,
        nullptr,
        ext_m,
        kt,
        cmp_sig,
        mvclr_p,
        edge_m,
        al_cons(ins, acc)
      );
    }
  } else if (al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("movn"))) {
    const auto swr = al_if(al_eq(op, al_sym("movn")), [&]() { return xa_be_a64_peep_fold_swidth_range(ins, r1, al_at_c<1>(cfg), al_at_c<5>(cfg), copy_m); }, [&]() { return nullptr; });
    const auto retgt = al_if(al_is_null(swr), [&]() { return xa_be_a64_peep_try_retarget(ins, r1); }, [&]() { return nullptr; });
    if (!al_is_null(swr)) {
      return xa_be_a64_peep_run_r6(
        swr,
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        cmp_sig,
        mvclr_p,
        edge_m,
        acc
      );
    } else if (!al_is_null(retgt)) {
      return xa_be_a64_peep_run_r6(
        al_cons(retgt, al_tail(r1)),
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        cmp_sig,
        mvclr_p,
        edge_m,
        acc
      );
    } else {
      const auto d = al_nth(int64_t{1}, ins);
      const auto imm = al_nth(int64_t{2}, ins);
      const auto hw = al_nth(int64_t{3}, ins);
      const auto cval = [&]() -> AlVal {
        if (hw == int64_t{0}) {
          if (al_eq(op, al_sym("movz"))) {
            return imm;
          } else {
            return al_fx_sub(int64_t{-1}, imm);
          }
        } else {
          return nullptr;
        }
      }();
      const auto has_movk = (al_is_pair(r1) &&
        al_eq(al_head(al_head(r1)), al_sym("movk")) &&
        al_equal(al_nth(int64_t{1}, al_head(r1)), d));
      const auto cur_c = [&]() -> AlVal {
        if ((!al_truthy(has_movk)) &&
          (!al_is_null(cval)) &&
          (d < int64_t{31}) &&
          (!al_is_null(al_head(kt)))) {
          return xa_be_a64_peep_al_get(d, al_head(kt));
        } else {
          return nullptr;
        }
      }();
      const auto sig = al_if(((d < int64_t{31}) && (!(d == int64_t{29}))), [&]() { return al_list(int64_t{-1}, op, imm, hw); }, [&]() { return nullptr; });
      const auto cur = al_if((al_list_empty(sig) || al_is_null(and_m)), [&]() { return nullptr; }, [&]() { return xa_be_a64_peep_al_get(d, and_m); });
      if ((!(al_eq(op, al_sym("movz")) &&
          (d == int64_t{0}) &&
          al_is_pair(r1) &&
          al_equal(al_head(r1), sexp(al_sym("bl"), "rt_alloc")))) &&
        (!(al_eq(op, al_sym("movz")) &&
          ((d == int64_t{1}) || (d == int64_t{2})) &&
          al_truthy(xa_be_a64_peep_near_alloc_clo_p(r1, int64_t{4})))) &&
        (((!al_list_empty(sig)) && al_equal(cur, sig)) ||
          ((!al_truthy(has_movk)) && (!al_is_null(cval)) && al_is_int(cur_c) && (cur_c == cval)))) {
        return xa_be_a64_peep_run_r6(
          r1,
          cfg,
          safe_slot_min,
          fpd_env,
          fpd1,
          copy_m,
          and_m,
          slot_m,
          qslot_m,
          ext_m,
          kt,
          cmp_sig,
          mvclr_p,
          edge_m,
          acc
        );
      } else {
        const auto cm1 = al_if(((d < int64_t{31}) && (!al_is_null(copy_m))), [&]() { return xa_be_a64_peep_al_del_copy(d, copy_m, nullptr); }, [&]() { return copy_m; });
        const auto am0 = al_if(((d < int64_t{31}) && (!al_is_null(and_m))), [&]() { return xa_be_a64_peep_al_del_and(d, and_m, nullptr); }, [&]() { return and_m; });
        const auto am1 = al_if(al_list_empty(sig), [&]() { return am0; }, [&]() { return al_cons(al_cons(d, sig), am0); });
        const auto sm1 = al_if(((d < int64_t{31}) && (!al_is_null(slot_m))), [&]() { return xa_be_a64_peep_al_del_slot_reg(d, slot_m, nullptr); }, [&]() { return slot_m; });
        const auto em0 = al_if(((d < int64_t{31}) && (!al_is_null(ext_m))), [&]() { return xa_be_a64_peep_al_del_ext(d, ext_m, nullptr); }, [&]() { return ext_m; });
        const auto mext = [&]() -> AlVal {
          if (d < int64_t{31}) {
            if (al_eq(op, al_sym("movz"))) {
              return xa_be_a64_peep_movz_ext(imm, hw);
            } else {
              return xa_be_a64_peep_movn_ext(imm, hw);
            }
          } else {
            return nullptr;
          }
        }();
        const auto em1 = al_if(al_is_null(mext), [&]() { return em0; }, [&]() { return al_cons(al_cons(d, mext), em0); });
        const auto kt1 = al_if(((!al_truthy(has_movk)) && (!al_is_null(cval))), [&]() { return xa_be_a64_peep_kt_set(d, cval, (cval & int64_t{7}), kt); }, [&]() { return xa_be_a64_peep_kt_kill(d, kt); });
        const auto cs1 = xa_be_a64_peep_csig_kill(d, cmp_sig);
        return xa_be_a64_peep_run_r6(
          r1,
          cfg,
          safe_slot_min,
          fpd_env,
          fpd1,
          cm1,
          am1,
          sm1,
          qslot_m,
          em1,
          kt1,
          cs1,
          mvclr_p,
          edge_m,
          al_cons(ins, acc)
        );
      }
    }
  } else if (al_equal(xar_case_k, al_sym("add-r")) || al_equal(xar_case_k, al_sym("add-r-lsl"))) {
    const auto rx = al_if(al_is_pair(r1), [&]() { return xa_be_a64_peep_fold_addr_rx(ins, al_head(r1), al_tail(r1)); }, [&]() { return nullptr; });
    if (!al_is_null(rx)) {
      return xa_be_a64_peep_run_r6(
        al_cons(rx, al_tail(r1)),
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        cmp_sig,
        mvclr_p,
        edge_m,
        acc
      );
    } else {
      const auto retgt = xa_be_a64_peep_try_retarget(ins, r1);
      if (!al_is_null(retgt)) {
        return xa_be_a64_peep_run_r6(
          al_cons(retgt, al_tail(r1)),
          cfg,
          safe_slot_min,
          fpd_env,
          fpd1,
          copy_m,
          and_m,
          slot_m,
          qslot_m,
          ext_m,
          kt,
          cmp_sig,
          mvclr_p,
          edge_m,
          acc
        );
      } else {
        const auto d = al_nth(int64_t{1}, ins);
        const auto cm1 = al_if(((d < int64_t{31}) && (!al_is_null(copy_m))), [&]() { return xa_be_a64_peep_al_del_copy(d, copy_m, nullptr); }, [&]() { return copy_m; });
        const auto am1 = al_if(((d < int64_t{31}) && (!al_is_null(and_m))), [&]() { return xa_be_a64_peep_al_del_and(d, and_m, nullptr); }, [&]() { return and_m; });
        const auto fp_ref = (al_equal(al_nth(int64_t{2}, ins), int64_t{29}) ||
          al_equal(al_nth(int64_t{3}, ins), int64_t{29}));
        const auto sm1 = [&]() -> AlVal {
          if (al_truthy(fp_ref)) {
            return nullptr;
          } else if ((d < int64_t{31}) && (!al_is_null(slot_m))) {
            return xa_be_a64_peep_al_del_slot_reg(d, slot_m, nullptr);
          } else {
            return slot_m;
          }
        }();
        const auto qsm1 = al_if(al_truthy(fp_ref), [&]() { return nullptr; }, [&]() { return qslot_m; });
        const auto em1 = al_if(((d < int64_t{31}) && (!al_is_null(ext_m))), [&]() { return xa_be_a64_peep_al_del_ext(d, ext_m, nullptr); }, [&]() { return ext_m; });
        const auto kt1 = xa_be_a64_peep_kt_for_op(op, ins, d, kt, al_at_c<7>(cfg));
        const auto cs1 = xa_be_a64_peep_csig_kill(d, cmp_sig);
        return xa_be_a64_peep_run_r6(
          r1,
          cfg,
          safe_slot_min,
          fpd_env,
          fpd1,
          cm1,
          am1,
          sm1,
          qsm1,
          em1,
          kt1,
          cs1,
          mvclr_p,
          edge_m,
          al_cons(ins, acc)
        );
      }
    }
  } else {
    return xa_be_a64_peep_run_r6_g7(
      cfg,
      safe_slot_min,
      fpd_env,
      copy_m,
      and_m,
      ext_m,
      kt,
      cmp_sig,
      mvclr_p,
      edge_m,
      acc,
      ins,
      r1,
      op,
      slot_m,
      qslot_m,
      fpd1
    );
  }
}

/// Dispatch group 7 of `xa-be-a64-peep-run-r6` covering the `movk add-i12 sub-i12 adds-i subs-i ad...` through `bl` arms, split out to
/// respect the function size cap; it also holds the original fallback.
/// Find a GPR in `and-m` currently holding exact CSE signature `sig`, or -1.
// local
[[nodiscard]] AlVal xa_be_a64_peep_al_find_sig(auto sig, auto al) {
  if (al_is_null(al)) {
    return int64_t{-1};
  } else if (al_equal(al_tail(al_head(al)), sig)) {
    return al_head(al_head(al));
  } else {
    return xa_be_a64_peep_al_find_sig(sig, al_tail(al));
  }
}

/// Dispatch group 7 of `xa-be-a64-peep-run-r6` covering `adr-ldr-x` CSE and the single-GPR-def catch-all arm.
// local
[[nodiscard]] AlVal xa_be_a64_peep_run_r6_g7(auto cfg, auto safe_slot_min, auto fpd_env, auto copy_m, auto and_m, auto ext_m, auto kt, auto cmp_sig, auto mvclr_p, auto edge_m, auto acc, auto ins, auto r1, auto op, auto slot_m, auto qslot_m, auto fpd1) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("adr-ldr-x"))) {
    const auto d = al_nth(int64_t{1}, ins);
    const auto lbl = al_nth(int64_t{2}, ins);
    const auto ro_p = al_and(
      al_at_c<7>(cfg),
      [&]() -> AlVal {
        return al_and(
          (d < int64_t{31}),
          [&]() -> AlVal {
            return al_and(
              (!(d == int64_t{29})),
              [&]() -> AlVal {
                return xa_be_a64_peep_const_data_lbl_p(lbl);
              }
            );
          }
        );
      }
    );
    const auto sig = al_if(al_truthy(ro_p), [&]() { return al_list(int64_t{-1}, al_sym("adr-ldr-x"), lbl); }, [&]() { return nullptr; });
    const auto prev_r = al_if((al_truthy(ro_p) && (!al_is_null(and_m))), [&]() { return xa_be_a64_peep_al_find_sig(sig, and_m); }, [&]() { return int64_t{-1}; });
    const auto retgt = al_if((prev_r >= int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_be_a64_peep_try_retarget(ins, r1); });
    if ((prev_r >= int64_t{0}) && (prev_r == d)) {
      return xa_be_a64_peep_run_r6(
        r1,
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        cmp_sig,
        mvclr_p,
        edge_m,
        acc
      );
    } else if (prev_r >= int64_t{0}) {
      return xa_be_a64_peep_run_r6(
        al_cons(al_list(al_sym("mov-rr"), d, prev_r), r1),
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        cmp_sig,
        mvclr_p,
        edge_m,
        acc
      );
    } else if (!al_is_null(retgt)) {
      return xa_be_a64_peep_run_r6(
        al_cons(retgt, al_tail(r1)),
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        cmp_sig,
        mvclr_p,
        edge_m,
        acc
      );
    } else {
      const auto cm1 = al_if(((d < int64_t{31}) && (!al_is_null(copy_m))), [&]() { return xa_be_a64_peep_al_del_copy(d, copy_m, nullptr); }, [&]() { return copy_m; });
      const auto am0 = al_if(((d < int64_t{31}) && (!al_is_null(and_m))), [&]() { return xa_be_a64_peep_al_del_and(d, and_m, nullptr); }, [&]() { return and_m; });
      const auto am1 = al_if(al_truthy(ro_p), [&]() { return al_cons(al_cons(d, sig), am0); }, [&]() { return am0; });
      const auto sm1 = al_if(((d < int64_t{31}) && (!al_is_null(slot_m))), [&]() { return xa_be_a64_peep_al_del_slot_reg(d, slot_m, nullptr); }, [&]() { return slot_m; });
      const auto em1 = al_if(((d < int64_t{31}) && (!al_is_null(ext_m))), [&]() { return xa_be_a64_peep_al_del_ext(d, ext_m, nullptr); }, [&]() { return ext_m; });
      const auto kt1 = xa_be_a64_peep_kt_for_op(op, ins, d, kt, al_at_c<7>(cfg));
      const auto cs1 = xa_be_a64_peep_csig_kill(d, cmp_sig);
      return xa_be_a64_peep_run_r6(
        r1,
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        cm1,
        am1,
        sm1,
        qslot_m,
        em1,
        kt1,
        cs1,
        mvclr_p,
        edge_m,
        al_cons(ins, acc)
      );
    }
  } else if (al_equal(xar_case_k, al_sym("movk")) || al_equal(xar_case_k, al_sym("add-i12")) || al_equal(xar_case_k, al_sym("sub-i12")) || al_equal(xar_case_k, al_sym("adds-i")) || al_equal(xar_case_k, al_sym("subs-i")) || al_equal(xar_case_k, al_sym("adds-i12")) || al_equal(xar_case_k, al_sym("subs-i12")) || al_equal(xar_case_k, al_sym("sub-r")) || al_equal(xar_case_k, al_sym("adds-r")) || al_equal(xar_case_k, al_sym("subs-r")) || al_equal(xar_case_k, al_sym("add-r-lsr")) || al_equal(xar_case_k, al_sym("add-r-asr")) || al_equal(xar_case_k, al_sym("sub-r-lsl")) || al_equal(xar_case_k, al_sym("sub-r-lsr")) || al_equal(xar_case_k, al_sym("sub-r-asr")) || al_equal(xar_case_k, al_sym("and-r")) || al_equal(xar_case_k, al_sym("bic-r")) || al_equal(xar_case_k, al_sym("orr-r")) || al_equal(xar_case_k, al_sym("eor-r")) || al_equal(xar_case_k, al_sym("orn-r")) || al_equal(xar_case_k, al_sym("and-r-lsl")) || al_equal(xar_case_k, al_sym("and-r-lsr")) || al_equal(xar_case_k, al_sym("and-r-asr")) || al_equal(xar_case_k, al_sym("orr-r-lsl")) || al_equal(xar_case_k, al_sym("orr-r-lsr")) || al_equal(xar_case_k, al_sym("orr-r-asr")) || al_equal(xar_case_k, al_sym("eor-r-lsl")) || al_equal(xar_case_k, al_sym("eor-r-lsr")) || al_equal(xar_case_k, al_sym("eor-r-asr")) || al_equal(xar_case_k, al_sym("smulh")) || al_equal(xar_case_k, al_sym("umulh")) || al_equal(xar_case_k, al_sym("sdiv")) || al_equal(xar_case_k, al_sym("udiv")) || al_equal(xar_case_k, al_sym("udiv32")) || al_equal(xar_case_k, al_sym("madd")) || al_equal(xar_case_k, al_sym("msub")) || al_equal(xar_case_k, al_sym("orr-bm")) || al_equal(xar_case_k, al_sym("orr-bm0")) || al_equal(xar_case_k, al_sym("eor-bm")) || al_equal(xar_case_k, al_sym("eor-bm0")) || al_equal(xar_case_k, al_sym("lslv")) || al_equal(xar_case_k, al_sym("lsrv")) || al_equal(xar_case_k, al_sym("asrv")) || al_equal(xar_case_k, al_sym("rorv")) || al_equal(xar_case_k, al_sym("rorv32")) || al_equal(xar_case_k, al_sym("ror-i32")) || al_equal(xar_case_k, al_sym("ror-i64")) || al_equal(xar_case_k, al_sym("rbit")) || al_equal(xar_case_k, al_sym("clz")) || al_equal(xar_case_k, al_sym("rev")) || al_equal(xar_case_k, al_sym("rev32")) || al_equal(xar_case_k, al_sym("neg-r")) || al_equal(xar_case_k, al_sym("mvn-r")) || al_equal(xar_case_k, al_sym("cset")) || al_equal(xar_case_k, al_sym("csel")) || al_equal(xar_case_k, al_sym("csinc")) || al_equal(xar_case_k, al_sym("csinv")) || al_equal(xar_case_k, al_sym("csneg")) || al_equal(xar_case_k, al_sym("adr-lbl")) || al_equal(xar_case_k, al_sym("adr-lbl-add")) || al_equal(xar_case_k, al_sym("fmov-xd")) || al_equal(xar_case_k, al_sym("fmov-xs")) || al_equal(xar_case_k, al_sym("fcvtzs-xd")) || al_equal(xar_case_k, al_sym("v-umov-b")) || al_equal(xar_case_k, al_sym("v-umov-h")) || al_equal(xar_case_k, al_sym("v-umov-s")) || al_equal(xar_case_k, al_sym("v-umov-d")) || al_equal(xar_case_k, al_sym("v-smov-b")) || al_equal(xar_case_k, al_sym("v-smov-h")) || al_equal(xar_case_k, al_sym("v-smov-s")) || al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("ldr-w")) || al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("ldrsw-x")) || al_equal(xar_case_k, al_sym("ldursw-x")) || al_equal(xar_case_k, al_sym("ldr-h")) || al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("ldrsh-x")) || al_equal(xar_case_k, al_sym("ldursh-x")) || al_equal(xar_case_k, al_sym("ldr-b")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("ldrsb-x")) || al_equal(xar_case_k, al_sym("ldursb-x")) || al_equal(xar_case_k, al_sym("ldr-rx")) || al_equal(xar_case_k, al_sym("ldr-rw")) || al_equal(xar_case_k, al_sym("ldrsw-rx")) || al_equal(xar_case_k, al_sym("ldr-rh")) || al_equal(xar_case_k, al_sym("ldrsh-rx")) || al_equal(xar_case_k, al_sym("ldr-rb")) || al_equal(xar_case_k, al_sym("ldrsb-rx"))) {
    const auto swr = al_if(al_eq(op, al_sym("orr-bm")), [&]() { return xa_be_a64_peep_fold_swidth_range(ins, r1, al_at_c<1>(cfg), al_at_c<5>(cfg), copy_m); }, [&]() { return nullptr; });
    const auto csb = al_if((al_is_null(swr) && al_eq(op, al_sym("cset")) && al_is_pair(r1)), [&]() { return xa_be_a64_peep_fold_cset_bitop(ins, al_head(r1), al_tail(r1), ext_m); }, [&]() { return nullptr; });
    const auto cs_same = (al_is_null(swr) &&
      al_is_null(csb) &&
      al_eq(op, al_sym("csel")) &&
      al_equal(al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins)) &&
      (al_nth(int64_t{1}, ins) < int64_t{29}));
    const auto id_bin = (al_is_null(swr) &&
      al_is_null(csb) &&
      (!al_truthy(cs_same)) &&
      (al_eq(op, al_sym("orr-r")) ||
        al_eq(op, al_sym("and-r")) ||
        al_eq(op, al_sym("eor-r")) ||
        al_eq(op, al_sym("sub-r"))) &&
      al_equal(al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins)) &&
      (al_nth(int64_t{1}, ins) < int64_t{29}) &&
      (al_nth(int64_t{2}, ins) < int64_t{31}));
    const auto retgt = [&]() -> AlVal {
      if ((!al_is_null(swr)) ||
        (!al_is_null(csb)) ||
        al_truthy(cs_same) ||
        al_truthy(id_bin) ||
        al_eq(op, al_sym("movk"))) {
        return nullptr;
      } else {
        return xa_be_a64_peep_try_retarget(ins, r1);
      }
    }();
    if (!al_is_null(swr)) {
      return xa_be_a64_peep_run_r6(
        swr,
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        cmp_sig,
        mvclr_p,
        edge_m,
        acc
      );
    } else if (!al_is_null(csb)) {
      return xa_be_a64_peep_run_r6(
        al_cons(csb, al_tail(r1)),
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        cmp_sig,
        mvclr_p,
        edge_m,
        acc
      );
    } else if (al_truthy(cs_same)) {
      const auto d = al_nth(int64_t{1}, ins);
      const auto s = al_nth(int64_t{2}, ins);
      return xa_be_a64_peep_run_r6(
        [&]() -> AlVal {
          if (s == int64_t{31}) {
            return al_cons(al_list(al_sym("movz"), d, int64_t{0}, int64_t{0}), r1);
          } else if (d == s) {
            return r1;
          } else {
            return al_cons(al_list(al_sym("mov-rr"), d, s), r1);
          }
        }(),
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        cmp_sig,
        mvclr_p,
        edge_m,
        acc
      );
    } else if (al_truthy(id_bin)) {
      const auto d = al_nth(int64_t{1}, ins);
      const auto s = al_nth(int64_t{2}, ins);
      return xa_be_a64_peep_run_r6(
        [&]() -> AlVal {
          if (al_eq(op, al_sym("eor-r")) || al_eq(op, al_sym("sub-r"))) {
            return al_cons(al_list(al_sym("movz"), d, int64_t{0}, int64_t{0}), r1);
          } else if (d == s) {
            return r1;
          } else {
            return al_cons(al_list(al_sym("mov-rr"), d, s), r1);
          }
        }(),
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        cmp_sig,
        mvclr_p,
        edge_m,
        acc
      );
    } else if (!al_is_null(retgt)) {
      return xa_be_a64_peep_run_r6(
        al_cons(retgt, al_tail(r1)),
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        qslot_m,
        ext_m,
        kt,
        cmp_sig,
        mvclr_p,
        edge_m,
        acc
      );
    } else {
      const auto d = al_nth(int64_t{1}, ins);
      const auto cm1 = al_if(((d < int64_t{31}) && (!al_is_null(copy_m))), [&]() { return xa_be_a64_peep_al_del_copy(d, copy_m, nullptr); }, [&]() { return copy_m; });
      const auto am0 = al_if(((d < int64_t{31}) && (!al_is_null(and_m))), [&]() { return xa_be_a64_peep_al_del_and(d, and_m, nullptr); }, [&]() { return and_m; });
      const auto am1 = [&]() -> AlVal {
        if (al_eq(op, al_sym("orr-r")) &&
          (d < int64_t{31}) &&
          (!(d == int64_t{29})) &&
          (al_nth(int64_t{2}, ins) < int64_t{31}) &&
          (al_nth(int64_t{3}, ins) < int64_t{31}) &&
          (!(al_nth(int64_t{2}, ins) == d)) &&
          (!(al_nth(int64_t{3}, ins) == d))) {
          return al_cons(al_cons(d, al_list(al_nth(int64_t{2}, ins), al_sym("orr-r"), al_nth(int64_t{3}, ins))), am0);
        } else {
          return am0;
        }
      }();
      const auto fp_ref = al_or(
        al_and(
          [&]() -> AlVal {
            const auto xar_case_k_2 = op;
            if (al_equal(xar_case_k_2, al_sym("add-i12")) || al_equal(xar_case_k_2, al_sym("sub-i12")) || al_equal(xar_case_k_2, al_sym("adds-i")) || al_equal(xar_case_k_2, al_sym("subs-i")) || al_equal(xar_case_k_2, al_sym("adds-i12")) || al_equal(xar_case_k_2, al_sym("subs-i12")) || al_equal(xar_case_k_2, al_sym("sub-r")) || al_equal(xar_case_k_2, al_sym("adds-r")) || al_equal(xar_case_k_2, al_sym("subs-r")) || al_equal(xar_case_k_2, al_sym("add-r-lsr")) || al_equal(xar_case_k_2, al_sym("add-r-asr")) || al_equal(xar_case_k_2, al_sym("sub-r-lsl")) || al_equal(xar_case_k_2, al_sym("sub-r-lsr")) || al_equal(xar_case_k_2, al_sym("sub-r-asr"))) {
              return true;
            } else {
              return nullptr;
            }
          }(),
          [&]() -> AlVal {
            return al_equal(al_nth(int64_t{2}, ins), int64_t{29});
          }
        ),
        [&]() -> AlVal {
          return al_and(
            [&]() -> AlVal {
              const auto xar_case_k_2 = op;
              if (al_equal(xar_case_k_2, al_sym("adds-r")) || al_equal(xar_case_k_2, al_sym("subs-r")) || al_equal(xar_case_k_2, al_sym("add-r-lsr")) || al_equal(xar_case_k_2, al_sym("add-r-asr")) || al_equal(xar_case_k_2, al_sym("sub-r-lsl")) || al_equal(xar_case_k_2, al_sym("sub-r-lsr")) || al_equal(xar_case_k_2, al_sym("sub-r-asr"))) {
                return true;
              } else {
                return nullptr;
              }
            }(),
            [&]() -> AlVal {
              return al_equal(al_nth(int64_t{3}, ins), int64_t{29});
            }
          );
        }
      );
      const auto sm1 = [&]() -> AlVal {
        if (al_truthy(fp_ref)) {
          return nullptr;
        } else if ((d < int64_t{31}) && (!al_is_null(slot_m))) {
          return xa_be_a64_peep_al_del_slot_reg(d, slot_m, nullptr);
        } else {
          return slot_m;
        }
      }();
      const auto qsm1 = al_if(al_truthy(fp_ref), [&]() { return nullptr; }, [&]() { return qslot_m; });
      const auto em0 = al_if(((d < int64_t{31}) && (!al_is_null(ext_m))), [&]() { return xa_be_a64_peep_al_del_ext(d, ext_m, nullptr); }, [&]() { return ext_m; });
      const auto oext = al_if((d < int64_t{31}), [&]() { return xa_be_a64_peep_ext_for_op(op, ins, ext_m); }, [&]() { return nullptr; });
      const auto em1 = al_if(al_is_null(oext), [&]() { return em0; }, [&]() { return al_cons(al_cons(d, oext), em0); });
      const auto kt1 = xa_be_a64_peep_kt_for_op(op, ins, d, kt, al_at_c<7>(cfg));
      const auto cs1 = al_if(al_truthy(xa_be_a64_peep_flag_sink_p(op)), [&]() { return nullptr; }, [&]() { return xa_be_a64_peep_csig_kill(d, cmp_sig); });
      return xa_be_a64_peep_run_r6(
        r1,
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        cm1,
        am1,
        sm1,
        qsm1,
        em1,
        kt1,
        cs1,
        mvclr_p,
        edge_m,
        al_cons(ins, acc)
      );
    }
  } else if (al_equal(xar_case_k, al_sym("bl"))) {
    const auto tgt = al_head(al_tail(ins));
    const auto sv_m = al_at_c<4>(cfg);
    const auto mv1 = al_or(
      xa_be_a64_peep_rt_sv_p(tgt),
      [&]() -> AlVal {
        return ((!al_is_null(sv_m)) && (!(al_eq(sv_m, true))) && al_has(sv_m, tgt));
      }
    );
    return xa_be_a64_peep_run_r6(
      r1,
      cfg,
      safe_slot_min,
      fpd_env,
      fpd1,
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      xa_be_a64_peep_kt_bl(kt),
      nullptr,
      mv1,
      edge_m,
      al_cons(ins, acc)
    );
  } else if (al_equal(xar_case_k, al_sym("fadd-d")) || al_equal(xar_case_k, al_sym("fsub-d")) || al_equal(xar_case_k, al_sym("fmul-d")) || al_equal(xar_case_k, al_sym("fdiv-d")) || al_equal(xar_case_k, al_sym("fsqrt-d")) || al_equal(xar_case_k, al_sym("frintm-d")) || al_equal(xar_case_k, al_sym("frintp-d")) || al_equal(xar_case_k, al_sym("frintz-d")) || al_equal(xar_case_k, al_sym("fmadd-d")) || al_equal(xar_case_k, al_sym("fmsub-d")) || al_equal(xar_case_k, al_sym("fmov-dd")) || al_equal(xar_case_k, al_sym("fadd-s")) || al_equal(xar_case_k, al_sym("fsub-s")) || al_equal(xar_case_k, al_sym("fmul-s")) || al_equal(xar_case_k, al_sym("fdiv-s")) || al_equal(xar_case_k, al_sym("fsqrt-s")) || al_equal(xar_case_k, al_sym("fmadd-s")) || al_equal(xar_case_k, al_sym("fmsub-s")) || al_equal(xar_case_k, al_sym("fmov-ss")) || al_equal(xar_case_k, al_sym("fcvt-ds")) || al_equal(xar_case_k, al_sym("fcvt-sd"))) {
    if (al_eq(op, al_sym("fmov-dd")) && al_equal(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins))) {
      return xa_be_a64_peep_run_r6(
        r1,
        cfg,
        safe_slot_min,
        fpd_env,
        fpd1,
        copy_m,
        and_m,
        slot_m,
        nullptr,
        ext_m,
        kt,
        cmp_sig,
        mvclr_p,
        edge_m,
        acc
      );
    } else {
      const auto fret = xa_be_a64_peep_try_fp_retarget(ins, r1);
      if (!al_is_null(fret)) {
        return xa_be_a64_peep_run_r6(
          al_cons(fret, al_tail(r1)),
          cfg,
          safe_slot_min,
          fpd_env,
          fpd1,
          copy_m,
          and_m,
          slot_m,
          nullptr,
          ext_m,
          kt,
          cmp_sig,
          mvclr_p,
          edge_m,
          acc
        );
      } else {
        return xa_be_a64_peep_run_r6(
          r1,
          cfg,
          safe_slot_min,
          fpd_env,
          fpd1,
          copy_m,
          and_m,
          slot_m,
          nullptr,
          ext_m,
          kt,
          cmp_sig,
          mvclr_p,
          edge_m,
          al_cons(ins, acc)
        );
      }
    }
  } else {
    return xa_be_a64_peep_run_r6(
      r1,
      cfg,
      safe_slot_min,
      fpd_env,
      fpd1,
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      al_cons(nullptr, nullptr),
      nullptr,
      nullptr,
      edge_m,
      al_cons(ins, acc)
    );
  }
}

/// Single-pass O(n) local peephole optimizer core wrapper delegating to `xa-be-a64-peep-run-r6`.
[[nodiscard]] AlVal xa_be_a64_peep_run_loop(auto xs, auto ref_m, auto flag_m, auto ret1_m, auto safe_slot_min, auto has_jtbl_p, auto fpd_env, auto fpd, auto copy_m, auto and_m, auto slot_m0, auto qslot_m0, auto ext_m, auto cmp_sig, auto mvclr_p, auto acc) {
  return xa_be_a64_peep_run_r6(
    xs,
    std::vector<AlVal>{
      ref_m,
      flag_m,
      ret1_m,
      AlMap{},
      al_if(al_eq(has_jtbl_p, true), [&]() { return nullptr; }, [&]() { return has_jtbl_p; }),
      (!(al_truthy(xa_be_a64_peep_x16_ue_p(xs, nullptr)))),
    },
    safe_slot_min,
    fpd_env,
    fpd,
    copy_m,
    and_m,
    slot_m0,
    qslot_m0,
    ext_m,
    al_cons(nullptr, nullptr),
    cmp_sig,
    mvclr_p,
    AlMap{},
    acc
  );
}

/// Single-pass O(n) local peephole optimizer over lowered AArch64 IR tracking copies, CSE, frame slots, Q-slots, extensions, and NZCV cmp-sig.
/// With slot forwarding on (`safe-slot-min < 0`) a pre-scan fixes which registers may hold x29-derived addresses at each label.
[[nodiscard]] AlVal xa_be_a64_peep_run(auto xs, auto info, auto safe_slot_min, [[maybe_unused]] auto has_jtbl_p, auto copy_m, auto and_m, auto slot_m, auto qslot_m, auto ext_m, auto cmp_sig, auto acc) {
  return xa_be_a64_peep_run_r6(
    xs,
    std::vector<AlVal>{
      al_nth(int64_t{0}, info),
      al_nth(int64_t{1}, info),
      al_nth(int64_t{2}, info),
      AlMap{},
      nullptr,
      (!(al_truthy(xa_be_a64_peep_x16_ue_p(xs, nullptr)))),
    },
    safe_slot_min,
    xa_be_a64_peep_fpd_env(xs, safe_slot_min),
    int64_t{0},
    copy_m,
    and_m,
    slot_m,
    qslot_m,
    ext_m,
    al_cons(nullptr, nullptr),
    cmp_sig,
    nullptr,
    AlMap{},
    acc
  );
}

/// Convert GPR index `0..28` to its 29-bit fixnum liveness bitmask (returns 0 for `x29`/`x30`/`x31`).
[[nodiscard]] int64_t xa_be_a64_peep_gbit(int64_t r) {
  if ((r >= int64_t{0}) && (r <= int64_t{28})) {
    return al_shl(int64_t{1}, r);
  } else {
    return int64_t{0};
  }
}

/// Check whether string `s` begins with ASCII prefix `pfx` without allocating substrings.
[[nodiscard]] AlVal xa_be_a64_str_pfx_loop(auto s, auto pfx, auto i, auto n) {
  if (i >= n) {
    return true;
  } else if (al_at(s, i) == al_at(pfx, i)) {
    return xa_be_a64_str_pfx_loop(s, pfx, al_fx_add(i, int64_t{1}), n);
  } else {
    return nullptr;
  }
}

/// Fast zero-alloc string prefix check used to identify 8-byte-aligned static data symbols.
[[nodiscard]] AlVal xa_be_a64_str_pfx_p(auto s, auto pfx) {
  const auto np = al_len(pfx);
  return al_and(
    (al_len(s) >= np),
    [&]() -> AlVal {
      return xa_be_a64_str_pfx_loop(s, pfx, int64_t{0}, np);
    }
  );
}

/// Identify static `.data` labels guaranteed 8-byte aligned so `adr-lbl + ldr/str/add` can fuse safely.
/// Uses exact names for `rt_*` globals (never prefix-matching code labels like `rt_gc_run` or `rt_cli_file_arg`).
[[nodiscard]] AlVal xa_be_a64_peep_aligned8_lbl_p(auto lbl) {
  if (!al_is_str(lbl)) {
    return nullptr;
  } else {
    const auto n = al_len(lbl);
    if (n < int64_t{3}) {
      return nullptr;
    } else {
      const auto xar_case_k = al_at_c<0>(lbl);
      if (al_is_int(xar_case_k)) {
        switch (al_int(xar_case_k)) {
          case int64_t{120}:
          {
            const auto xar_case_k_2 = al_at_c<1>(lbl);
            if (al_is_int(xar_case_k_2)) {
              switch (al_int(xar_case_k_2)) {
                case int64_t{115}:
                {
                  return al_or(
                    xa_be_a64_str_pfx_p(lbl, "xsym_"),
                    [&]() -> AlVal {
                      return xa_be_a64_str_pfx_p(lbl, "xstr_");
                    }
                  );
                }
                case int64_t{98}:
                {
                  return al_or(
                    xa_be_a64_str_pfx_p(lbl, "xbig_"),
                    [&]() -> AlVal {
                      return xa_be_a64_str_pfx_p(lbl, "xba_d");
                    }
                  );
                }
                case int64_t{113}:
                {
                  return xa_be_a64_str_pfx_p(lbl, "xq_");
                }
                case int64_t{112}:
                {
                  return xa_be_a64_str_pfx_p(lbl, "xpc_");
                }
                case int64_t{99}:
                {
                  return xa_be_a64_str_pfx_p(lbl, "xclo_");
                }
                case int64_t{97}:
                {
                  return (al_equal(lbl, "xa_bss_base") ||
                    al_equal(lbl, "xa_exports_table") ||
                    al_equal(lbl, "xa_prof_table"));
                }
                default: break;
              }
            }
            return nullptr;
          }
          case int64_t{114}:
          {
            if ((n < int64_t{8}) ||
              (!(al_at_c<1>(lbl) == int64_t{116})) ||
              (!(al_at_c<2>(lbl) == int64_t{95}))) {
              return nullptr;
            } else {
              const auto xar_case_k_2 = al_at_c<3>(lbl);
              if (al_is_int(xar_case_k_2)) {
                switch (al_int(xar_case_k_2)) {
                  case int64_t{97}:
                  {
                    const auto xar_case_k_3 = n;
                    if (al_is_int(xar_case_k_3)) {
                      switch (al_int(xar_case_k_3)) {
                        case int64_t{13}:
                        {
                          return al_equal(lbl, "rt_actor_lock");
                        }
                        case int64_t{16}:
                        {
                          return al_equal(lbl, "rt_actor_buckets");
                        }
                        case int64_t{18}:
                        {
                          return al_equal(lbl, "rt_arena_epoch_gen");
                        }
                        default: break;
                      }
                    }
                    return nullptr;
                  }
                  case int64_t{99}:
                  {
                    const auto xar_case_k_3 = n;
                    if (al_is_int(xar_case_k_3)) {
                      switch (al_int(xar_case_k_3)) {
                        case int64_t{11}:
                        {
                          return (al_equal(lbl, "rt_cli_argc") ||
                            al_equal(lbl, "rt_cli_argv") ||
                            al_equal(lbl, "rt_cli_envp"));
                        }
                        case int64_t{12}:
                        {
                          return al_equal(lbl, "rt_conn_pend");
                        }
                        case int64_t{13}:
                        {
                          return al_equal(lbl, "rt_cpend_next");
                        }
                        case int64_t{15}:
                        {
                          return al_equal(lbl, "rt_const_frozen");
                        }
                        case int64_t{16}:
                        {
                          return al_equal(lbl, "rt_cli_call_args");
                        }
                        default: break;
                      }
                    }
                    return nullptr;
                  }
                  case int64_t{100}:
                  {
                    return ((n == int64_t{16}) &&
                      (al_equal(lbl, "rt_dead_thr_head") || al_equal(lbl, "rt_dead_thr_lock")));
                  }
                  case int64_t{101}:
                  {
                    return (((n == int64_t{18}) && al_equal(lbl, "rt_ext_bytes_state")) ||
                      ((n == int64_t{20}) && al_equal(lbl, "rt_ext_bytes_reg_ptr")) ||
                      ((n == int64_t{24}) && al_equal(lbl, "rt_ext_bytes_default_reg")));
                  }
                  case int64_t{102}:
                  {
                    return (((n == int64_t{17}) && al_equal(lbl, "rt_ffi_state_root")) ||
                      ((n == int64_t{22}) && al_equal(lbl, "rt_ffi_handle_next_gen")));
                  }
                  case int64_t{104}:
                  {
                    const auto xar_case_k_3 = n;
                    if (al_is_int(xar_case_k_3)) {
                      switch (al_int(xar_case_k_3)) {
                        case int64_t{10}:
                        {
                          return al_equal(lbl, "rt_hs_next");
                        }
                        case int64_t{11}:
                        {
                          return al_equal(lbl, "rt_hs_slots");
                        }
                        case int64_t{12}:
                        {
                          return (al_equal(lbl, "rt_hash_seed") || al_equal(lbl, "rt_has_sse42"));
                        }
                        case int64_t{13}:
                        {
                          return al_equal(lbl, "rt_has_sha_ni");
                        }
                        case int64_t{15}:
                        {
                          return al_equal(lbl, "rt_has_avx2_fma");
                        }
                        default: break;
                      }
                    }
                    return nullptr;
                  }
                  case int64_t{106}:
                  {
                    return ((n == int64_t{13}) && al_equal(lbl, "rt_jit_symtab"));
                  }
                  case int64_t{108}:
                  {
                    const auto xar_case_k_3 = n;
                    if (al_is_int(xar_case_k_3)) {
                      switch (al_int(xar_case_k_3)) {
                        case int64_t{12}:
                        {
                          return al_equal(lbl, "rt_listen_fd");
                        }
                        case int64_t{14}:
                        {
                          return al_equal(lbl, "rt_listen_port");
                        }
                        default: break;
                      }
                    }
                    return nullptr;
                  }
                  case int64_t{109}:
                  {
                    const auto xar_case_k_3 = n;
                    if (al_is_int(xar_case_k_3)) {
                      switch (al_int(xar_case_k_3)) {
                        case int64_t{11}:
                        {
                          return al_equal(lbl, "rt_mmap_tab");
                        }
                        case int64_t{14}:
                        {
                          return al_equal(lbl, "rt_mon_fl_lock");
                        }
                        case int64_t{15}:
                        {
                          return (al_equal(lbl, "rt_mon_freelist") || al_equal(lbl, "rt_msg_slab_cnt"));
                        }
                        case int64_t{16}:
                        {
                          return (al_equal(lbl, "rt_msg_slab_head") ||
                            al_equal(lbl, "rt_msg_slab_lock") ||
                            al_equal(lbl, "rt_mut_bytes_gen"));
                        }
                        case int64_t{17}:
                        {
                          return (al_equal(lbl, "rt_main_stk_limit") || al_equal(lbl, "rt_media_hw_flags"));
                        }
                        case int64_t{19}:
                        {
                          return al_equal(lbl, "rt_multicore_active");
                        }
                        default: break;
                      }
                    }
                    return nullptr;
                  }
                  case int64_t{110}:
                  {
                    const auto xar_case_k_3 = n;
                    if (al_is_int(xar_case_k_3)) {
                      switch (al_int(xar_case_k_3)) {
                        case int64_t{10}:
                        {
                          return al_equal(lbl, "rt_node_id");
                        }
                        case int64_t{14}:
                        {
                          return al_equal(lbl, "rt_nur_rsv_end");
                        }
                        case int64_t{15}:
                        {
                          return al_equal(lbl, "rt_nur_rsv_base");
                        }
                        case int64_t{16}:
                        {
                          return al_equal(lbl, "rt_next_local_id");
                        }
                        default: break;
                      }
                    }
                    return nullptr;
                  }
                  case int64_t{111}:
                  {
                    return ((n == int64_t{15}) && al_equal(lbl, "rt_opt_sbworker"));
                  }
                  case int64_t{112}:
                  {
                    const auto xar_case_k_3 = n;
                    if (al_is_int(xar_case_k_3)) {
                      switch (al_int(xar_case_k_3)) {
                        case int64_t{11}:
                        {
                          return (al_equal(lbl, "rt_perm_end") ||
                            al_equal(lbl, "rt_perm_ptr") ||
                            al_equal(lbl, "rt_proc_tab"));
                        }
                        case int64_t{12}:
                        {
                          return (al_equal(lbl, "rt_peer_lock") ||
                            al_equal(lbl, "rt_perm_lock") ||
                            al_equal(lbl, "rt_pool_lock") ||
                            al_equal(lbl, "rt_proc_lock"));
                        }
                        case int64_t{14}:
                        {
                          return (al_equal(lbl, "rt_pool_inited") ||
                            al_equal(lbl, "rt_pool_l0_gen") ||
                            al_equal(lbl, "rt_pool_l0_job") ||
                            al_equal(lbl, "rt_pool_l1_job"));
                        }
                        case int64_t{15}:
                        {
                          return (al_equal(lbl, "rt_peer_buckets") ||
                            al_equal(lbl, "rt_pool_l0_done") ||
                            al_equal(lbl, "rt_pool_l0_lock") ||
                            al_equal(lbl, "rt_pool_l1_done") ||
                            al_equal(lbl, "rt_pool_l1_lock"));
                        }
                        case int64_t{16}:
                        {
                          return (al_equal(lbl, "rt_pool_fut_head") ||
                            al_equal(lbl, "rt_pool_fut_lock") ||
                            al_equal(lbl, "rt_pool_fut_ring") ||
                            al_equal(lbl, "rt_pool_fut_tail") ||
                            al_equal(lbl, "rt_pool_nworkers") ||
                            al_equal(lbl, "rt_pool_wake_seq"));
                        }
                        case int64_t{18}:
                        {
                          return (al_equal(lbl, "rt_pool_l0_scratch") ||
                            al_equal(lbl, "rt_pool_l1_helpers") ||
                            al_equal(lbl, "rt_proc_generation"));
                        }
                        case int64_t{21}:
                        {
                          return (al_equal(lbl, "rt_pool_l0_inline_job") || al_equal(lbl, "rt_pool_l1_inline_job"));
                        }
                        default: break;
                      }
                    }
                    return nullptr;
                  }
                  case int64_t{114}:
                  {
                    const auto xar_case_k_3 = n;
                    if (al_is_int(xar_case_k_3)) {
                      switch (al_int(xar_case_k_3)) {
                        case int64_t{14}:
                        {
                          return al_equal(lbl, "rt_remote_pend");
                        }
                        case int64_t{18}:
                        {
                          return al_equal(lbl, "rt_rl_stdin_poison");
                        }
                        default: break;
                      }
                    }
                    return nullptr;
                  }
                  case int64_t{115}:
                  {
                    const auto xar_case_k_3 = n;
                    if (al_is_int(xar_case_k_3)) {
                      switch (al_int(xar_case_k_3)) {
                        case int64_t{10}:
                        {
                          return al_equal(lbl, "rt_shm_tab");
                        }
                        case int64_t{11}:
                        {
                          return al_equal(lbl, "rt_sym_lock");
                        }
                        case int64_t{12}:
                        {
                          return (al_equal(lbl, "rt_semi_size") ||
                            al_equal(lbl, "rt_slab_pool") ||
                            al_equal(lbl, "rt_str_empty"));
                        }
                        case int64_t{14}:
                        {
                          return al_equal(lbl, "rt_sym_buckets");
                        }
                        case int64_t{17}:
                        {
                          return al_equal(lbl, "rt_shm_generation");
                        }
                        case int64_t{19}:
                        {
                          return al_equal(lbl, "rt_static_roots_end");
                        }
                        case int64_t{21}:
                        {
                          return al_equal(lbl, "rt_static_roots_start");
                        }
                        default: break;
                      }
                    }
                    return nullptr;
                  }
                  case int64_t{116}:
                  {
                    return ((n == int64_t{15}) && al_equal(lbl, "rt_tcp_conn_cnt"));
                  }
                  case int64_t{117}:
                  {
                    const auto xar_case_k_3 = n;
                    if (al_is_int(xar_case_k_3)) {
                      switch (al_int(xar_case_k_3)) {
                        case int64_t{12}:
                        {
                          return al_equal(lbl, "rt_uring_tab");
                        }
                        case int64_t{13}:
                        {
                          return al_equal(lbl, "rt_ux_fd_lock");
                        }
                        case int64_t{14}:
                        {
                          return al_equal(lbl, "rt_unix_fd_tab");
                        }
                        case int64_t{16}:
                        {
                          return al_equal(lbl, "rt_user_cli_list");
                        }
                        case int64_t{19}:
                        {
                          return al_equal(lbl, "rt_ux_fd_generation");
                        }
                        default: break;
                      }
                    }
                    return nullptr;
                  }
                  case int64_t{118}:
                  {
                    const auto xar_case_k_3 = n;
                    if (al_is_int(xar_case_k_3)) {
                      switch (al_int(xar_case_k_3)) {
                        case int64_t{8}:
                        {
                          return al_equal(lbl, "rt_val_t");
                        }
                        case int64_t{16}:
                        {
                          return al_equal(lbl, "rt_val_empty_str");
                        }
                        default: break;
                      }
                    }
                    return nullptr;
                  }
                  case int64_t{119}:
                  {
                    return ((n == int64_t{13}) && al_equal(lbl, "rt_weak_swept"));
                  }
                  case int64_t{120}:
                  {
                    const auto xar_case_k_3 = n;
                    if (al_is_int(xar_case_k_3)) {
                      switch (al_int(xar_case_k_3)) {
                        case int64_t{13}:
                        {
                          return al_equal(lbl, "rt_xf_blk_cnt");
                        }
                        case int64_t{14}:
                        {
                          return (al_equal(lbl, "rt_xf_blk_head") || al_equal(lbl, "rt_xf_blk_lock"));
                        }
                        default: break;
                      }
                    }
                    return nullptr;
                  }
                  default: break;
                }
              }
              return nullptr;
            }
          }
          default: break;
        }
      }
      return nullptr;
    }
  }
}

/// Identify known noreturn runtime error labels (reads at most `x0`, never returns to caller).
[[nodiscard]] AlVal xa_be_a64_peep_noreturn_trap_p(auto lbl) {
  return (al_is_str(lbl) &&
    (al_len(lbl) >= int64_t{9}) &&
    (al_at_c<0>(lbl) == int64_t{114}) &&
    (al_at_c<1>(lbl) == int64_t{116}) &&
    (al_equal(lbl, "rt_sb_stack_err") ||
      al_equal(lbl, "rt_sandbox_fuel_err") ||
      al_equal(lbl, "rt_err_type") ||
      al_equal(lbl, "rt_err_pair") ||
      al_equal(lbl, "rt_err_not_num") ||
      al_equal(lbl, "rt_err_i64_val") ||
      al_equal(lbl, "rt_prim_oob") ||
      al_equal(lbl, "rt_div_zero") ||
      al_equal(lbl, "rt_err_arity") ||
      al_equal(lbl, "rt_err_i64raw_ovf") ||
      al_equal(lbl, "rt_sb_cap_err") ||
      al_equal(lbl, "rt_gc_oom") ||
      al_equal(lbl, "rt_err_catch_depth")));
}

/// Return exact GPR argument bitmask (`0`, `1`, `3`, or `7`) for fixed-arity runtime helpers, or `-1` if unknown.
// local
[[nodiscard]] AlVal xa_be_a64_peep_rt_arity_mask(auto lbl) {
  if (!(al_is_str(lbl) &&
    (al_len(lbl) >= int64_t{7}) &&
    (al_at_c<0>(lbl) == int64_t{114}) &&
    (al_at_c<1>(lbl) == int64_t{116}) &&
    (al_at_c<2>(lbl) == int64_t{95}))) {
    return int64_t{-1};
  } else if (al_equal(lbl, "rt_f64_box")) {
    return int64_t{0};
  } else if (al_equal(lbl, "rt_alloc") ||
    al_equal(lbl, "rt_w1d_vec_writable") ||
    al_equal(lbl, "rt_w1d_in_nursery") ||
    al_equal(lbl, "rt_f64_unbox") ||
    al_equal(lbl, "rt_f64_from_i64_u") ||
    al_equal(lbl, "rt_b_string_length") ||
    al_equal(lbl, "rt_b_vec_len") ||
    al_equal(lbl, "rt_b_i64_vec_len") ||
    al_equal(lbl, "rt_b_f64_vec_len") ||
    al_equal(lbl, "rt_b_f32_vec_len") ||
    al_equal(lbl, "rt_b_i32_vec_len") ||
    al_equal(lbl, "rt_b_u8_vec_len")) {
    return int64_t{1};
  } else if (al_equal(lbl, "rt_rem_slot") ||
    al_equal(lbl, "rt_add2") ||
    al_equal(lbl, "rt_sub2") ||
    al_equal(lbl, "rt_mul2") ||
    al_equal(lbl, "rt_div2") ||
    al_equal(lbl, "rt_mod2") ||
    al_equal(lbl, "rt_equal_bool") ||
    al_equal(lbl, "rt_b_char_code_at") ||
    al_equal(lbl, "rt_str_append2") ||
    al_equal(lbl, "rt_b_string_ref") ||
    al_equal(lbl, "rt_b_vec_ref") ||
    al_equal(lbl, "rt_b_i64_vec_ref") ||
    al_equal(lbl, "rt_b_f64_vec_ref") ||
    al_equal(lbl, "rt_b_f32_vec_ref") ||
    al_equal(lbl, "rt_b_i32_vec_ref") ||
    al_equal(lbl, "rt_b_u8_vec_ref")) {
    return int64_t{3};
  } else if (al_equal(lbl, "rt_b_vec_set") ||
    al_equal(lbl, "rt_b_i64_vec_set") ||
    al_equal(lbl, "rt_fbip_i64_vec_set") ||
    al_equal(lbl, "rt_b_f64_vec_set") ||
    al_equal(lbl, "rt_fbip_f64_vec_set") ||
    al_equal(lbl, "rt_b_f32_vec_set") ||
    al_equal(lbl, "rt_fbip_f32_vec_set") ||
    al_equal(lbl, "rt_b_i32_vec_set") ||
    al_equal(lbl, "rt_fbip_i32_vec_set") ||
    al_equal(lbl, "rt_b_u8_vec_set") ||
    al_equal(lbl, "rt_fbip_u8_vec_set")) {
    return int64_t{7};
  } else {
    return int64_t{-1};
  }
}

/// Compute the 29-bit GPR use mask of `(bl lbl)`, honoring noreturn traps, `rt_tail_guard_chk` (`x0, x11`), exact
/// per-callee argument masks in `call-use-m`, and fixed-arity runtime helpers while always preserving GC roots.
[[nodiscard]] AlVal xa_be_a64_peep_bl_use(auto lbl, auto bl_use, auto trap_live, auto call_use_m) {
  if (al_truthy(xa_be_a64_peep_noreturn_trap_p(lbl))) {
    return trap_live;
  } else if ((!al_is_null(call_use_m)) && al_has(call_use_m, lbl)) {
    const auto v = al_get(call_use_m, lbl);
    return ((bl_use & int64_t{536346624}) | al_if(al_is_pair(v), [&]() { return al_head(v); }, [&]() { return v; }));
  } else if (al_equal(lbl, "rt_tail_guard_chk")) {
    return (trap_live | int64_t{2048});
  } else {
    const auto rm = xa_be_a64_peep_rt_arity_mask(lbl);
    if (rm >= int64_t{0}) {
      return ((bl_use & int64_t{536346624}) | rm);
    } else {
      return bl_use;
    }
  }
}

/// Return packed 58-bit fixnum `(use-mask | (def-mask << 29))` for one AArch64 IR instruction (zero allocation).
[[nodiscard]] AlVal xa_be_a64_peep_live_ud(auto ins, auto bl_use, auto trap_live, auto call_use_m) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("lbl")) || al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far")) || al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("dmb-oshld")) || al_equal(xar_case_k, al_sym("dmb-osh")) || al_equal(xar_case_k, al_sym("dmb-ishld")) || al_equal(xar_case_k, al_sym("dmb-ish")) || al_equal(xar_case_k, al_sym("dsb-ish")) || al_equal(xar_case_k, al_sym("dsb-ishst")) || al_equal(xar_case_k, al_sym("dsb-sy")) || al_equal(xar_case_k, al_sym("isb")) || al_equal(xar_case_k, al_sym("wfi")) || al_equal(xar_case_k, al_sym("yield")) || al_equal(xar_case_k, al_sym("clrex")) || al_equal(xar_case_k, al_sym("nop")) || al_equal(xar_case_k, al_sym("align8")) || al_equal(xar_case_k, al_sym("align16")) || al_equal(xar_case_k, al_sym("align32")) || al_equal(xar_case_k, al_sym("brk")) || al_equal(xar_case_k, al_sym("fadd-d")) || al_equal(xar_case_k, al_sym("fsub-d")) || al_equal(xar_case_k, al_sym("fmul-d")) || al_equal(xar_case_k, al_sym("fdiv-d")) || al_equal(xar_case_k, al_sym("fsqrt-d")) || al_equal(xar_case_k, al_sym("frintm-d")) || al_equal(xar_case_k, al_sym("frintp-d")) || al_equal(xar_case_k, al_sym("frintz-d")) || al_equal(xar_case_k, al_sym("fmadd-d")) || al_equal(xar_case_k, al_sym("fmsub-d")) || al_equal(xar_case_k, al_sym("fcmp-d")) || al_equal(xar_case_k, al_sym("fcsel-d")) || al_equal(xar_case_k, al_sym("fmov-dd")) || al_equal(xar_case_k, al_sym("fadd-s")) || al_equal(xar_case_k, al_sym("fsub-s")) || al_equal(xar_case_k, al_sym("fmul-s")) || al_equal(xar_case_k, al_sym("fdiv-s")) || al_equal(xar_case_k, al_sym("fsqrt-s")) || al_equal(xar_case_k, al_sym("fmadd-s")) || al_equal(xar_case_k, al_sym("fmsub-s")) || al_equal(xar_case_k, al_sym("fcmp-s")) || al_equal(xar_case_k, al_sym("fmov-ss")) || al_equal(xar_case_k, al_sym("fcvt-ds")) || al_equal(xar_case_k, al_sym("fcvt-sd")) || al_equal(xar_case_k, al_sym("fcvt-sh")) || al_equal(xar_case_k, al_sym("fcvt-hs")) || al_equal(xar_case_k, al_sym("v-fcvtl-h")) || al_equal(xar_case_k, al_sym("v-fcvtl2-h")) || al_equal(xar_case_k, al_sym("v-fcvtn-h")) || al_equal(xar_case_k, al_sym("v-fcvtn2-h")) || al_equal(xar_case_k, al_sym("cnt-8b")) || al_equal(xar_case_k, al_sym("addv-8b")) || al_equal(xar_case_k, al_sym("v-mov")) || al_equal(xar_case_k, al_sym("v-fcvtl")) || al_equal(xar_case_k, al_sym("v-fcvtl2")) || al_equal(xar_case_k, al_sym("v-sxtl")) || al_equal(xar_case_k, al_sym("v-addp-d")) || al_equal(xar_case_k, al_sym("v-faddp-d")) || al_equal(xar_case_k, al_sym("v-dup-s")) || al_equal(xar_case_k, al_sym("v-dup-d")) || al_equal(xar_case_k, al_sym("v-movi0")) || al_equal(xar_case_k, al_sym("fmov-di")) || al_equal(xar_case_k, al_sym("v-add")) || al_equal(xar_case_k, al_sym("v-sub")) || al_equal(xar_case_k, al_sym("v-mul")) || al_equal(xar_case_k, al_sym("v-mla")) || al_equal(xar_case_k, al_sym("v-smin")) || al_equal(xar_case_k, al_sym("v-smax")) || al_equal(xar_case_k, al_sym("v-cmeq")) || al_equal(xar_case_k, al_sym("v-cmgt")) || al_equal(xar_case_k, al_sym("v-fadd")) || al_equal(xar_case_k, al_sym("v-fsub")) || al_equal(xar_case_k, al_sym("v-fmul")) || al_equal(xar_case_k, al_sym("v-fdiv")) || al_equal(xar_case_k, al_sym("v-fsqrt")) || al_equal(xar_case_k, al_sym("v-fmla")) || al_equal(xar_case_k, al_sym("v-fmls")) || al_equal(xar_case_k, al_sym("v-fcmeq")) || al_equal(xar_case_k, al_sym("v-fcmgt")) || al_equal(xar_case_k, al_sym("v-orr")) || al_equal(xar_case_k, al_sym("v-and")) || al_equal(xar_case_k, al_sym("v-eor")) || al_equal(xar_case_k, al_sym("v-bsl")) || al_equal(xar_case_k, al_sym("v-rev32")) || al_equal(xar_case_k, al_sym("v-sha1c")) || al_equal(xar_case_k, al_sym("v-sha1p")) || al_equal(xar_case_k, al_sym("v-sha1m")) || al_equal(xar_case_k, al_sym("v-sha1su0")) || al_equal(xar_case_k, al_sym("v-sha1h")) || al_equal(xar_case_k, al_sym("v-sha1su1")) || al_equal(xar_case_k, al_sym("v-sha256h")) || al_equal(xar_case_k, al_sym("v-sha256h2")) || al_equal(xar_case_k, al_sym("v-sha256su0")) || al_equal(xar_case_k, al_sym("v-sha256su1")) || al_equal(xar_case_k, al_sym("v-smull-h8")) || al_equal(xar_case_k, al_sym("v-smull2-h8")) || al_equal(xar_case_k, al_sym("v-smull-s4")) || al_equal(xar_case_k, al_sym("v-smull2-s4")) || al_equal(xar_case_k, al_sym("v-addp-s4")) || al_equal(xar_case_k, al_sym("v-saddlp-s4")) || al_equal(xar_case_k, al_sym("v-sdot-s4")) || al_equal(xar_case_k, al_sym("v-ushr")) || al_equal(xar_case_k, al_sym("v-usra")) || al_equal(xar_case_k, al_sym("v-addv")) || al_equal(xar_case_k, al_sym("v-sminv")) || al_equal(xar_case_k, al_sym("v-smaxv")) || al_equal(xar_case_k, al_sym("v-dup-elt"))) {
    return int64_t{0};
  } else if (al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("movn")) || al_equal(xar_case_k, al_sym("adr-lbl")) || al_equal(xar_case_k, al_sym("adr-lbl-add")) || al_equal(xar_case_k, al_sym("adr-ldr-x")) || al_equal(xar_case_k, al_sym("cset")) || al_equal(xar_case_k, al_sym("mrs-cntvct")) || al_equal(xar_case_k, al_sym("mrs-tpidr")) || al_equal(xar_case_k, al_sym("mrs-ctr-el0")) || al_equal(xar_case_k, al_sym("mrs-sysreg")) || al_equal(xar_case_k, al_sym("fmov-xd")) || al_equal(xar_case_k, al_sym("fmov-xs")) || al_equal(xar_case_k, al_sym("fcvtzs-xd")) || al_equal(xar_case_k, al_sym("v-umov-b")) || al_equal(xar_case_k, al_sym("v-umov-h")) || al_equal(xar_case_k, al_sym("v-umov-s")) || al_equal(xar_case_k, al_sym("v-umov-d")) || al_equal(xar_case_k, al_sym("v-smov-b")) || al_equal(xar_case_k, al_sym("v-smov-h")) || al_equal(xar_case_k, al_sym("v-smov-s"))) {
    return al_shl(xa_be_a64_peep_gbit(al_head(al_tail(ins))), int64_t{29});
  } else if (al_equal(xar_case_k, al_sym("movk"))) {
    return xa_be_a64_peep_gbit(al_head(al_tail(ins)));
  } else if (al_equal(xar_case_k, al_sym("mov-rr")) || al_equal(xar_case_k, al_sym("mvn-r")) || al_equal(xar_case_k, al_sym("neg-r")) || al_equal(xar_case_k, al_sym("clz")) || al_equal(xar_case_k, al_sym("rbit")) || al_equal(xar_case_k, al_sym("rev")) || al_equal(xar_case_k, al_sym("rev32")) || al_equal(xar_case_k, al_sym("ror-i32")) || al_equal(xar_case_k, al_sym("ror-i64")) || al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("add-i12")) || al_equal(xar_case_k, al_sym("sub-i12")) || al_equal(xar_case_k, al_sym("adds-i")) || al_equal(xar_case_k, al_sym("subs-i")) || al_equal(xar_case_k, al_sym("adds-i12")) || al_equal(xar_case_k, al_sym("subs-i12")) || al_equal(xar_case_k, al_sym("and-bm")) || al_equal(xar_case_k, al_sym("and-bm0")) || al_equal(xar_case_k, al_sym("orr-bm")) || al_equal(xar_case_k, al_sym("orr-bm0")) || al_equal(xar_case_k, al_sym("eor-bm")) || al_equal(xar_case_k, al_sym("eor-bm0")) || al_equal(xar_case_k, al_sym("ubfm")) || al_equal(xar_case_k, al_sym("sbfm")) || al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("ldr-w")) || al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("ldrsw-x")) || al_equal(xar_case_k, al_sym("ldursw-x")) || al_equal(xar_case_k, al_sym("ldr-h")) || al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("ldrsh-x")) || al_equal(xar_case_k, al_sym("ldursh-x")) || al_equal(xar_case_k, al_sym("ldr-b")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("ldrsb-x")) || al_equal(xar_case_k, al_sym("ldursb-x")) || al_equal(xar_case_k, al_sym("ldar-x")) || al_equal(xar_case_k, al_sym("ldar-w")) || al_equal(xar_case_k, al_sym("ldar-h")) || al_equal(xar_case_k, al_sym("ldar-b")) || al_equal(xar_case_k, al_sym("ldaxr-x")) || al_equal(xar_case_k, al_sym("ldaxr-w")) || al_equal(xar_case_k, al_sym("ldaxr-h")) || al_equal(xar_case_k, al_sym("ldaxr-b"))) {
    return (xa_be_a64_peep_gbit(al_nth(int64_t{2}, ins)) | al_shl(xa_be_a64_peep_gbit(al_head(al_tail(ins))), int64_t{29}));
  } else if (al_equal(xar_case_k, al_sym("add-r")) || al_equal(xar_case_k, al_sym("sub-r")) || al_equal(xar_case_k, al_sym("adds-r")) || al_equal(xar_case_k, al_sym("subs-r")) || al_equal(xar_case_k, al_sym("add-ext")) || al_equal(xar_case_k, al_sym("sub-ext")) || al_equal(xar_case_k, al_sym("add-r-lsl")) || al_equal(xar_case_k, al_sym("add-r-lsr")) || al_equal(xar_case_k, al_sym("add-r-asr")) || al_equal(xar_case_k, al_sym("sub-r-lsl")) || al_equal(xar_case_k, al_sym("sub-r-lsr")) || al_equal(xar_case_k, al_sym("sub-r-asr")) || al_equal(xar_case_k, al_sym("and-r")) || al_equal(xar_case_k, al_sym("bic-r")) || al_equal(xar_case_k, al_sym("orr-r")) || al_equal(xar_case_k, al_sym("eor-r")) || al_equal(xar_case_k, al_sym("orn-r")) || al_equal(xar_case_k, al_sym("and-r-lsl")) || al_equal(xar_case_k, al_sym("and-r-lsr")) || al_equal(xar_case_k, al_sym("and-r-asr")) || al_equal(xar_case_k, al_sym("orr-r-lsl")) || al_equal(xar_case_k, al_sym("orr-r-lsr")) || al_equal(xar_case_k, al_sym("orr-r-asr")) || al_equal(xar_case_k, al_sym("eor-r-lsl")) || al_equal(xar_case_k, al_sym("eor-r-lsr")) || al_equal(xar_case_k, al_sym("eor-r-asr")) || al_equal(xar_case_k, al_sym("mul")) || al_equal(xar_case_k, al_sym("smulh")) || al_equal(xar_case_k, al_sym("umulh")) || al_equal(xar_case_k, al_sym("sdiv")) || al_equal(xar_case_k, al_sym("udiv")) || al_equal(xar_case_k, al_sym("udiv32")) || al_equal(xar_case_k, al_sym("lslv")) || al_equal(xar_case_k, al_sym("lsrv")) || al_equal(xar_case_k, al_sym("asrv")) || al_equal(xar_case_k, al_sym("rorv")) || al_equal(xar_case_k, al_sym("rorv32")) || al_equal(xar_case_k, al_sym("csel")) || al_equal(xar_case_k, al_sym("csinc")) || al_equal(xar_case_k, al_sym("csinv")) || al_equal(xar_case_k, al_sym("csneg")) || al_equal(xar_case_k, al_sym("ldr-rx")) || al_equal(xar_case_k, al_sym("ldr-rw")) || al_equal(xar_case_k, al_sym("ldrsw-rx")) || al_equal(xar_case_k, al_sym("ldr-rh")) || al_equal(xar_case_k, al_sym("ldrsh-rx")) || al_equal(xar_case_k, al_sym("ldr-rb")) || al_equal(xar_case_k, al_sym("ldrsb-rx")) || al_equal(xar_case_k, al_sym("stlxr-x")) || al_equal(xar_case_k, al_sym("stlxr-w")) || al_equal(xar_case_k, al_sym("stlxr-h")) || al_equal(xar_case_k, al_sym("stlxr-b"))) {
    return ((xa_be_a64_peep_gbit(al_nth(int64_t{2}, ins)) | xa_be_a64_peep_gbit(al_nth(int64_t{3}, ins))) | al_shl(xa_be_a64_peep_gbit(al_head(al_tail(ins))), int64_t{29}));
  } else if (al_equal(xar_case_k, al_sym("casal-x")) || al_equal(xar_case_k, al_sym("casal-w")) || al_equal(xar_case_k, al_sym("casal-h")) || al_equal(xar_case_k, al_sym("casal-b"))) {
    return ((xa_be_a64_peep_gbit(al_head(al_tail(ins))) | (xa_be_a64_peep_gbit(al_nth(int64_t{2}, ins)) | xa_be_a64_peep_gbit(al_nth(int64_t{3}, ins)))) | al_shl(xa_be_a64_peep_gbit(al_head(al_tail(ins))), int64_t{29}));
  } else if (al_equal(xar_case_k, al_sym("ldaddal-x")) || al_equal(xar_case_k, al_sym("ldaddal-w")) || al_equal(xar_case_k, al_sym("ldaddal-h")) || al_equal(xar_case_k, al_sym("ldaddal-b")) || al_equal(xar_case_k, al_sym("swpal-x")) || al_equal(xar_case_k, al_sym("swpal-w")) || al_equal(xar_case_k, al_sym("swpal-h")) || al_equal(xar_case_k, al_sym("swpal-b")) || al_equal(xar_case_k, al_sym("ldsetal-x")) || al_equal(xar_case_k, al_sym("ldsetal-w")) || al_equal(xar_case_k, al_sym("ldclral-x")) || al_equal(xar_case_k, al_sym("ldclral-w"))) {
    return ((xa_be_a64_peep_gbit(al_head(al_tail(ins))) | xa_be_a64_peep_gbit(al_nth(int64_t{3}, ins))) | al_shl(xa_be_a64_peep_gbit(al_nth(int64_t{2}, ins)), int64_t{29}));
  } else if (al_equal(xar_case_k, al_sym("madd")) || al_equal(xar_case_k, al_sym("msub"))) {
    return ((xa_be_a64_peep_gbit(al_nth(int64_t{2}, ins)) | (xa_be_a64_peep_gbit(al_nth(int64_t{3}, ins)) | xa_be_a64_peep_gbit(al_nth(int64_t{4}, ins)))) | al_shl(xa_be_a64_peep_gbit(al_head(al_tail(ins))), int64_t{29}));
  } else if (al_equal(xar_case_k, al_sym("cmp-i")) || al_equal(xar_case_k, al_sym("cmn-i")) || al_equal(xar_case_k, al_sym("cmp-i12")) || al_equal(xar_case_k, al_sym("cmn-i12")) || al_equal(xar_case_k, al_sym("ccmp-i")) || al_equal(xar_case_k, al_sym("tst-bm")) || al_equal(xar_case_k, al_sym("tst-bm0")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz-far")) || al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz-far")) || al_equal(xar_case_k, al_sym("dc-cvau")) || al_equal(xar_case_k, al_sym("dc-cvac")) || al_equal(xar_case_k, al_sym("dc-civac")) || al_equal(xar_case_k, al_sym("dc-ivac")) || al_equal(xar_case_k, al_sym("ic-ivau")) || al_equal(xar_case_k, al_sym("msr-tpidr")) || al_equal(xar_case_k, al_sym("msr-sysreg")) || al_equal(xar_case_k, al_sym("br"))) {
    return xa_be_a64_peep_gbit(al_head(al_tail(ins)));
  } else if (al_equal(xar_case_k, al_sym("cmp-r")) || al_equal(xar_case_k, al_sym("cmp-r-asr63")) || al_equal(xar_case_k, al_sym("cmp-r-lsl")) || al_equal(xar_case_k, al_sym("cmp-r-lsr")) || al_equal(xar_case_k, al_sym("cmp-r-asr")) || al_equal(xar_case_k, al_sym("tst-r")) || al_equal(xar_case_k, al_sym("tst-r-lsl")) || al_equal(xar_case_k, al_sym("tst-r-lsr")) || al_equal(xar_case_k, al_sym("tst-r-asr")) || al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("str-h")) || al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("str-b")) || al_equal(xar_case_k, al_sym("stur-b")) || al_equal(xar_case_k, al_sym("stlr-x")) || al_equal(xar_case_k, al_sym("stlr-w")) || al_equal(xar_case_k, al_sym("stlr-h")) || al_equal(xar_case_k, al_sym("stlr-b"))) {
    return (xa_be_a64_peep_gbit(al_head(al_tail(ins))) | xa_be_a64_peep_gbit(al_nth(int64_t{2}, ins)));
  } else if (al_equal(xar_case_k, al_sym("cmp-sp")) || al_equal(xar_case_k, al_sym("fmov-dx")) || al_equal(xar_case_k, al_sym("fmov-sx")) || al_equal(xar_case_k, al_sym("scvtf-dx")) || al_equal(xar_case_k, al_sym("ldr-d")) || al_equal(xar_case_k, al_sym("ldur-d")) || al_equal(xar_case_k, al_sym("ldr-s")) || al_equal(xar_case_k, al_sym("ldur-s")) || al_equal(xar_case_k, al_sym("ldr-q")) || al_equal(xar_case_k, al_sym("ldur-q")) || al_equal(xar_case_k, al_sym("str-d")) || al_equal(xar_case_k, al_sym("stur-d")) || al_equal(xar_case_k, al_sym("str-s")) || al_equal(xar_case_k, al_sym("stur-s")) || al_equal(xar_case_k, al_sym("str-q")) || al_equal(xar_case_k, al_sym("stur-q"))) {
    return xa_be_a64_peep_gbit(al_nth(int64_t{2}, ins));
  } else if (al_equal(xar_case_k, al_sym("ldr-rd")) || al_equal(xar_case_k, al_sym("ldr-rs")) || al_equal(xar_case_k, al_sym("ldr-rq")) || al_equal(xar_case_k, al_sym("str-rd")) || al_equal(xar_case_k, al_sym("str-rs")) || al_equal(xar_case_k, al_sym("str-rq"))) {
    return (xa_be_a64_peep_gbit(al_nth(int64_t{2}, ins)) | xa_be_a64_peep_gbit(al_nth(int64_t{3}, ins)));
  } else if (al_equal(xar_case_k, al_sym("str-rx")) || al_equal(xar_case_k, al_sym("str-rw")) || al_equal(xar_case_k, al_sym("str-rh")) || al_equal(xar_case_k, al_sym("str-rb"))) {
    return (xa_be_a64_peep_gbit(al_head(al_tail(ins))) | (xa_be_a64_peep_gbit(al_nth(int64_t{2}, ins)) | xa_be_a64_peep_gbit(al_nth(int64_t{3}, ins))));
  } else if (al_equal(xar_case_k, al_sym("adr-str-x"))) {
    return (xa_be_a64_peep_gbit(al_head(al_tail(ins))) | al_shl(xa_be_a64_peep_gbit(al_nth(int64_t{2}, ins)), int64_t{29}));
  } else if (al_equal(xar_case_k, al_sym("ldp-off"))) {
    return (xa_be_a64_peep_gbit(al_nth(int64_t{3}, ins)) | al_shl((xa_be_a64_peep_gbit(al_head(al_tail(ins))) | xa_be_a64_peep_gbit(al_nth(int64_t{2}, ins))), int64_t{29}));
  } else if (al_equal(xar_case_k, al_sym("ldp-post"))) {
    return (xa_be_a64_peep_gbit(al_nth(int64_t{3}, ins)) | al_shl((xa_be_a64_peep_gbit(al_head(al_tail(ins))) | (xa_be_a64_peep_gbit(al_nth(int64_t{2}, ins)) | xa_be_a64_peep_gbit(al_nth(int64_t{3}, ins)))), int64_t{29}));
  } else if (al_equal(xar_case_k, al_sym("stp-off"))) {
    return (xa_be_a64_peep_gbit(al_head(al_tail(ins))) | (xa_be_a64_peep_gbit(al_nth(int64_t{2}, ins)) | xa_be_a64_peep_gbit(al_nth(int64_t{3}, ins))));
  } else if (al_equal(xar_case_k, al_sym("stp-pre"))) {
    return ((xa_be_a64_peep_gbit(al_head(al_tail(ins))) | (xa_be_a64_peep_gbit(al_nth(int64_t{2}, ins)) | xa_be_a64_peep_gbit(al_nth(int64_t{3}, ins)))) | al_shl(xa_be_a64_peep_gbit(al_nth(int64_t{3}, ins)), int64_t{29}));
  } else if (al_equal(xar_case_k, al_sym("stp-d-off")) || al_equal(xar_case_k, al_sym("ldp-d-off")) || al_equal(xar_case_k, al_sym("stp-q-off")) || al_equal(xar_case_k, al_sym("ldp-q-off")) || al_equal(xar_case_k, al_sym("v-dup-gpr"))) {
    return xa_be_a64_peep_gbit(al_nth(int64_t{3}, ins));
  } else if (al_equal(xar_case_k, al_sym("bl"))) {
    const auto lbl = al_head(al_tail(ins));
    const auto v = al_if(((!al_is_null(call_use_m)) && al_has(call_use_m, lbl)), [&]() { return al_get(call_use_m, lbl); }, [&]() { return nullptr; });
    const auto dmask = al_if(al_is_pair(v), [&]() { return al_shl(al_tail(v), int64_t{29}); }, [&]() { return int64_t{140736951484416LL}; });
    return (xa_be_a64_peep_bl_use(lbl, bl_use, trap_live, call_use_m) | dmask);
  } else if (al_equal(xar_case_k, al_sym("blr"))) {
    return ((bl_use | xa_be_a64_peep_gbit(al_head(al_tail(ins)))) | int64_t{140736951484416LL});
  } else if (al_equal(xar_case_k, al_sym("svc"))) {
    return int64_t{536871231};
  } else {
    return int64_t{536870911};
  }
}

/// Check whether `ins` is a pure single-GPR-defining instruction safe to delete when its destination `0..25` is dead.
[[nodiscard]] AlVal xa_be_a64_peep_pure_dce_p(auto ins) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("mov-rr")) || al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("movn")) || al_equal(xar_case_k, al_sym("movk")) || al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("add-i12")) || al_equal(xar_case_k, al_sym("sub-i12")) || al_equal(xar_case_k, al_sym("add-r")) || al_equal(xar_case_k, al_sym("sub-r")) || al_equal(xar_case_k, al_sym("add-r-lsl")) || al_equal(xar_case_k, al_sym("add-r-lsr")) || al_equal(xar_case_k, al_sym("add-r-asr")) || al_equal(xar_case_k, al_sym("sub-r-lsl")) || al_equal(xar_case_k, al_sym("sub-r-lsr")) || al_equal(xar_case_k, al_sym("sub-r-asr")) || al_equal(xar_case_k, al_sym("and-r")) || al_equal(xar_case_k, al_sym("bic-r")) || al_equal(xar_case_k, al_sym("orr-r")) || al_equal(xar_case_k, al_sym("eor-r")) || al_equal(xar_case_k, al_sym("orn-r")) || al_equal(xar_case_k, al_sym("and-r-lsl")) || al_equal(xar_case_k, al_sym("and-r-lsr")) || al_equal(xar_case_k, al_sym("and-r-asr")) || al_equal(xar_case_k, al_sym("orr-r-lsl")) || al_equal(xar_case_k, al_sym("orr-r-lsr")) || al_equal(xar_case_k, al_sym("orr-r-asr")) || al_equal(xar_case_k, al_sym("eor-r-lsl")) || al_equal(xar_case_k, al_sym("eor-r-lsr")) || al_equal(xar_case_k, al_sym("eor-r-asr")) || al_equal(xar_case_k, al_sym("and-bm")) || al_equal(xar_case_k, al_sym("and-bm0")) || al_equal(xar_case_k, al_sym("orr-bm")) || al_equal(xar_case_k, al_sym("orr-bm0")) || al_equal(xar_case_k, al_sym("eor-bm")) || al_equal(xar_case_k, al_sym("eor-bm0")) || al_equal(xar_case_k, al_sym("mul")) || al_equal(xar_case_k, al_sym("smulh")) || al_equal(xar_case_k, al_sym("umulh")) || al_equal(xar_case_k, al_sym("madd")) || al_equal(xar_case_k, al_sym("msub")) || al_equal(xar_case_k, al_sym("lslv")) || al_equal(xar_case_k, al_sym("lsrv")) || al_equal(xar_case_k, al_sym("asrv")) || al_equal(xar_case_k, al_sym("rorv")) || al_equal(xar_case_k, al_sym("rorv32")) || al_equal(xar_case_k, al_sym("ror-i32")) || al_equal(xar_case_k, al_sym("ror-i64")) || al_equal(xar_case_k, al_sym("ubfm")) || al_equal(xar_case_k, al_sym("sbfm")) || al_equal(xar_case_k, al_sym("rbit")) || al_equal(xar_case_k, al_sym("clz")) || al_equal(xar_case_k, al_sym("rev")) || al_equal(xar_case_k, al_sym("rev32")) || al_equal(xar_case_k, al_sym("neg-r")) || al_equal(xar_case_k, al_sym("mvn-r")) || al_equal(xar_case_k, al_sym("cset")) || al_equal(xar_case_k, al_sym("csel")) || al_equal(xar_case_k, al_sym("csinc")) || al_equal(xar_case_k, al_sym("csinv")) || al_equal(xar_case_k, al_sym("csneg")) || al_equal(xar_case_k, al_sym("adr-lbl")) || al_equal(xar_case_k, al_sym("adr-lbl-add")) || al_equal(xar_case_k, al_sym("fmov-xd")) || al_equal(xar_case_k, al_sym("fmov-xs")) || al_equal(xar_case_k, al_sym("fcvtzs-xd")) || al_equal(xar_case_k, al_sym("v-umov-b")) || al_equal(xar_case_k, al_sym("v-umov-h")) || al_equal(xar_case_k, al_sym("v-umov-s")) || al_equal(xar_case_k, al_sym("v-umov-d")) || al_equal(xar_case_k, al_sym("v-smov-b")) || al_equal(xar_case_k, al_sym("v-smov-h")) || al_equal(xar_case_k, al_sym("v-smov-s"))) {
    const auto d = al_nth(int64_t{1}, ins);
    return ((d >= int64_t{0}) && (d <= int64_t{25}));
  } else {
    return nullptr;
  }
}

/// Check whether `ins` can be retargeted to a new destination GPR `0..25` by replacing `(nth 1 ins)` (never `x26..x28`).
[[nodiscard]] AlVal xa_be_a64_peep_retargetable_p(auto ins) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("mov-rr")) || al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("movn")) || al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("add-i12")) || al_equal(xar_case_k, al_sym("sub-i12")) || al_equal(xar_case_k, al_sym("adds-i")) || al_equal(xar_case_k, al_sym("subs-i")) || al_equal(xar_case_k, al_sym("adds-i12")) || al_equal(xar_case_k, al_sym("subs-i12")) || al_equal(xar_case_k, al_sym("add-r")) || al_equal(xar_case_k, al_sym("sub-r")) || al_equal(xar_case_k, al_sym("adds-r")) || al_equal(xar_case_k, al_sym("subs-r")) || al_equal(xar_case_k, al_sym("add-r-lsl")) || al_equal(xar_case_k, al_sym("add-r-lsr")) || al_equal(xar_case_k, al_sym("add-r-asr")) || al_equal(xar_case_k, al_sym("sub-r-lsl")) || al_equal(xar_case_k, al_sym("sub-r-lsr")) || al_equal(xar_case_k, al_sym("sub-r-asr")) || al_equal(xar_case_k, al_sym("and-r")) || al_equal(xar_case_k, al_sym("bic-r")) || al_equal(xar_case_k, al_sym("orr-r")) || al_equal(xar_case_k, al_sym("eor-r")) || al_equal(xar_case_k, al_sym("orn-r")) || al_equal(xar_case_k, al_sym("and-r-lsl")) || al_equal(xar_case_k, al_sym("and-r-lsr")) || al_equal(xar_case_k, al_sym("and-r-asr")) || al_equal(xar_case_k, al_sym("orr-r-lsl")) || al_equal(xar_case_k, al_sym("orr-r-lsr")) || al_equal(xar_case_k, al_sym("orr-r-asr")) || al_equal(xar_case_k, al_sym("eor-r-lsl")) || al_equal(xar_case_k, al_sym("eor-r-lsr")) || al_equal(xar_case_k, al_sym("eor-r-asr")) || al_equal(xar_case_k, al_sym("and-bm")) || al_equal(xar_case_k, al_sym("and-bm0")) || al_equal(xar_case_k, al_sym("orr-bm")) || al_equal(xar_case_k, al_sym("orr-bm0")) || al_equal(xar_case_k, al_sym("eor-bm")) || al_equal(xar_case_k, al_sym("eor-bm0")) || al_equal(xar_case_k, al_sym("mul")) || al_equal(xar_case_k, al_sym("smulh")) || al_equal(xar_case_k, al_sym("umulh")) || al_equal(xar_case_k, al_sym("sdiv")) || al_equal(xar_case_k, al_sym("udiv")) || al_equal(xar_case_k, al_sym("udiv32")) || al_equal(xar_case_k, al_sym("madd")) || al_equal(xar_case_k, al_sym("msub")) || al_equal(xar_case_k, al_sym("lslv")) || al_equal(xar_case_k, al_sym("lsrv")) || al_equal(xar_case_k, al_sym("asrv")) || al_equal(xar_case_k, al_sym("rorv")) || al_equal(xar_case_k, al_sym("rorv32")) || al_equal(xar_case_k, al_sym("ror-i32")) || al_equal(xar_case_k, al_sym("ror-i64")) || al_equal(xar_case_k, al_sym("ubfm")) || al_equal(xar_case_k, al_sym("sbfm")) || al_equal(xar_case_k, al_sym("rbit")) || al_equal(xar_case_k, al_sym("clz")) || al_equal(xar_case_k, al_sym("rev")) || al_equal(xar_case_k, al_sym("rev32")) || al_equal(xar_case_k, al_sym("neg-r")) || al_equal(xar_case_k, al_sym("mvn-r")) || al_equal(xar_case_k, al_sym("cset")) || al_equal(xar_case_k, al_sym("csel")) || al_equal(xar_case_k, al_sym("csinc")) || al_equal(xar_case_k, al_sym("csinv")) || al_equal(xar_case_k, al_sym("csneg")) || al_equal(xar_case_k, al_sym("adr-lbl")) || al_equal(xar_case_k, al_sym("adr-lbl-add")) || al_equal(xar_case_k, al_sym("adr-ldr-x")) || al_equal(xar_case_k, al_sym("fmov-xd")) || al_equal(xar_case_k, al_sym("fmov-xs")) || al_equal(xar_case_k, al_sym("fcvtzs-xd")) || al_equal(xar_case_k, al_sym("v-umov-b")) || al_equal(xar_case_k, al_sym("v-umov-h")) || al_equal(xar_case_k, al_sym("v-umov-s")) || al_equal(xar_case_k, al_sym("v-umov-d")) || al_equal(xar_case_k, al_sym("v-smov-b")) || al_equal(xar_case_k, al_sym("v-smov-h")) || al_equal(xar_case_k, al_sym("v-smov-s")) || al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("ldr-w")) || al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("ldrsw-x")) || al_equal(xar_case_k, al_sym("ldursw-x")) || al_equal(xar_case_k, al_sym("ldr-h")) || al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("ldrsh-x")) || al_equal(xar_case_k, al_sym("ldursh-x")) || al_equal(xar_case_k, al_sym("ldr-b")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("ldrsb-x")) || al_equal(xar_case_k, al_sym("ldursb-x")) || al_equal(xar_case_k, al_sym("ldr-rx")) || al_equal(xar_case_k, al_sym("ldr-rw")) || al_equal(xar_case_k, al_sym("ldrsw-rx")) || al_equal(xar_case_k, al_sym("ldr-rh")) || al_equal(xar_case_k, al_sym("ldrsh-rx")) || al_equal(xar_case_k, al_sym("ldr-rb")) || al_equal(xar_case_k, al_sym("ldrsb-rx"))) {
    const auto d = al_nth(int64_t{1}, ins);
    return ((d >= int64_t{0}) &&
      (d <= int64_t{25}) &&
      (!(al_truthy(xa_be_a64_in_list_p(
          op,
          sexp(al_sym("ldr-x"), al_sym("ldr-w"), al_sym("ldrsw-x"), al_sym("ldr-b"))
        )) &&
        al_equal(al_nth(int64_t{2}, ins), int64_t{29}) &&
        al_is_int(al_nth(int64_t{3}, ins)) &&
        (al_nth(int64_t{3}, ins) >= int64_t{16}))));
  } else {
    return nullptr;
  }
}

/// Partition `ir` into basic blocks `(bid rev-insns buse bdef succ-lbls exit-live fallthrough-p)`,
/// computing `buse`/`bdef` incrementally in one pass and tracking local `adr-lbl` (catch handlers) without a pre-scan.
/// When `raw-mv-p` is true, `(ret)` always preserves `x0..x7` (`536346879`) even if `(str-x 31 28 224)` ran earlier.
[[nodiscard]] AlVal xa_be_a64_peep_split_blks_ex(auto xs, auto bid, auto cur_rev, auto cur_nonlbl, auto seen_clr, auto buse, auto bdef, auto bl_use, auto trap_live, auto call_use_m, auto raw_mv_p, auto has_ladr, auto lbl_m, auto acc) {
  if (al_is_null(xs)) {
    const auto acc1 = al_if(al_is_null(cur_rev), [&]() { return acc; }, [&]() { return al_cons(al_list(bid, cur_rev, buse, bdef, nullptr, int64_t{536870911}, nullptr), acc); });
    return al_list(acc1, lbl_m, has_ladr);
  } else {
    const auto ins = al_head(xs);
    const auto r1 = al_tail(xs);
    const auto op = al_head(ins);
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("lbl"))) {
      const auto l = al_nth(int64_t{1}, ins);
      if (al_truthy(cur_nonlbl)) {
        const auto nbid = al_fx_add(bid, int64_t{1});
        return xa_be_a64_peep_split_blks_ex(
          r1,
          nbid,
          al_list(ins),
          nullptr,
          nullptr,
          int64_t{0},
          int64_t{0},
          bl_use,
          trap_live,
          call_use_m,
          raw_mv_p,
          has_ladr,
          al_put(lbl_m, l, nbid),
          al_cons(al_list(bid, cur_rev, buse, bdef, nullptr, int64_t{0}, true), acc)
        );
      } else {
        return xa_be_a64_peep_split_blks_ex(
          r1,
          bid,
          al_cons(ins, cur_rev),
          nullptr,
          seen_clr,
          buse,
          bdef,
          bl_use,
          trap_live,
          call_use_m,
          raw_mv_p,
          has_ladr,
          al_put(lbl_m, l, bid),
          acc
        );
      }
    } else if (al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far"))) {
      return xa_be_a64_peep_split_blks_ex(
        r1,
        al_fx_add(bid, int64_t{1}),
        nullptr,
        nullptr,
        nullptr,
        int64_t{0},
        int64_t{0},
        bl_use,
        trap_live,
        call_use_m,
        raw_mv_p,
        has_ladr,
        lbl_m,
        al_cons(al_list(
          bid,
          al_cons(ins, cur_rev),
          buse,
          bdef,
          al_list(al_nth(int64_t{1}, ins)),
          int64_t{0},
          nullptr
        ), acc)
      );
    } else if (al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("cbnz-far")) || al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("tbnz-far"))) {
      const auto ud = xa_be_a64_peep_live_ud(ins, bl_use, trap_live, call_use_m);
      const auto buse1 = (buse | ((ud & int64_t{536870911}) & (int64_t{536870911} ^ bdef)));
      const auto tgt = [&]() -> AlVal {
        if (al_eq(op, al_sym("tbz")) ||
          al_eq(op, al_sym("tbz-far")) ||
          al_eq(op, al_sym("tbnz")) ||
          al_eq(op, al_sym("tbnz-far"))) {
          return al_nth(int64_t{3}, ins);
        } else {
          return al_nth(int64_t{2}, ins);
        }
      }();
      return xa_be_a64_peep_split_blks_ex(
        r1,
        al_fx_add(bid, int64_t{1}),
        nullptr,
        nullptr,
        nullptr,
        int64_t{0},
        int64_t{0},
        bl_use,
        trap_live,
        call_use_m,
        raw_mv_p,
        has_ladr,
        lbl_m,
        al_cons(al_list(bid, al_cons(ins, cur_rev), buse1, bdef, al_list(tgt), int64_t{0}, true), acc)
      );
    } else if (al_equal(xar_case_k, al_sym("ret"))) {
      const auto ex = ((al_truthy(seen_clr) && (!al_truthy(raw_mv_p))) ? int64_t{536346625} : int64_t{536346879});
      return xa_be_a64_peep_split_blks_ex(
        r1,
        al_fx_add(bid, int64_t{1}),
        nullptr,
        nullptr,
        nullptr,
        int64_t{0},
        int64_t{0},
        bl_use,
        trap_live,
        call_use_m,
        raw_mv_p,
        has_ladr,
        lbl_m,
        al_cons(al_list(bid, al_cons(ins, cur_rev), buse, bdef, nullptr, ex, nullptr), acc)
      );
    } else if (al_equal(xar_case_k, al_sym("brk"))) {
      return xa_be_a64_peep_split_blks_ex(
        r1,
        al_fx_add(bid, int64_t{1}),
        nullptr,
        nullptr,
        nullptr,
        int64_t{0},
        int64_t{0},
        bl_use,
        trap_live,
        call_use_m,
        raw_mv_p,
        has_ladr,
        lbl_m,
        al_cons(al_list(bid, al_cons(ins, cur_rev), buse, bdef, nullptr, int64_t{0}, nullptr), acc)
      );
    } else if (al_equal(xar_case_k, al_sym("br"))) {
      const auto u = xa_be_a64_peep_gbit(al_nth(int64_t{1}, ins));
      const auto buse1 = (buse | (u & (int64_t{536870911} ^ bdef)));
      return xa_be_a64_peep_split_blks_ex(
        r1,
        al_fx_add(bid, int64_t{1}),
        nullptr,
        nullptr,
        nullptr,
        int64_t{0},
        int64_t{0},
        bl_use,
        trap_live,
        call_use_m,
        raw_mv_p,
        has_ladr,
        lbl_m,
        al_cons(al_list(bid, al_cons(ins, cur_rev), buse1, bdef, nullptr, int64_t{536870911}, nullptr), acc)
      );
    } else {
      const auto ud = xa_be_a64_peep_live_ud(ins, bl_use, trap_live, call_use_m);
      const auto u = (ud & int64_t{536870911});
      const auto d = al_shr(ud, int64_t{29});
      const auto buse1 = (buse | (u & (int64_t{536870911} ^ bdef)));
      const auto bdef1 = (bdef | d);
      const auto ladr1 = al_or(
        has_ladr,
        [&]() -> AlVal {
          return al_or(
            al_and(
              al_eq(op, al_sym("adr-lbl")),
              [&]() -> AlVal {
                return xa_be_a64_peep_local_lbl_p(al_nth(int64_t{2}, ins));
              }
            ),
            [&]() -> AlVal {
              return al_and(
                (al_eq(op, al_sym("bl")) || al_eq(op, al_sym("u64-lbl")) || al_eq(op, al_sym("addr"))),
                [&]() -> AlVal {
                  return xa_be_a64_peep_local_lbl_p(al_head(al_tail(ins)));
                }
              );
            }
          );
        }
      );
      const auto sc1 = [&]() -> AlVal {
        if ((al_eq(op, al_sym("str-x")) || al_eq(op, al_sym("stur-x"))) &&
          al_equal(al_nth(int64_t{2}, ins), int64_t{28}) &&
          al_equal(al_nth(int64_t{3}, ins), int64_t{224})) {
          return al_equal(al_nth(int64_t{1}, ins), int64_t{31});
        } else if (al_eq(op, al_sym("stp-off")) &&
          al_equal(al_nth(int64_t{3}, ins), int64_t{28}) &&
          (al_equal(al_nth(int64_t{4}, ins), int64_t{27}) ||
            al_equal(al_nth(int64_t{4}, ins), int64_t{28}))) {
          return nullptr;
        } else if (al_eq(op, al_sym("bl")) || al_eq(op, al_sym("blr"))) {
          return nullptr;
        } else {
          return seen_clr;
        }
      }();
      return xa_be_a64_peep_split_blks_ex(
        r1,
        bid,
        al_cons(ins, cur_rev),
        true,
        sc1,
        buse1,
        bdef1,
        bl_use,
        trap_live,
        call_use_m,
        raw_mv_p,
        ladr1,
        lbl_m,
        acc
      );
    }
  }
}

/// Legacy single-ABI wrapper for `xa-be-a64-peep-split-blks-ex` (`raw-mv-p = nil`).
[[nodiscard]] AlVal xa_be_a64_peep_split_blks(auto xs, auto bid, auto cur_rev, auto cur_nonlbl, auto seen_clr, auto buse, auto bdef, auto bl_use, auto trap_live, auto call_use_m, auto has_ladr, auto lbl_m, auto acc) {
  return xa_be_a64_peep_split_blks_ex(
    xs,
    bid,
    cur_rev,
    cur_nonlbl,
    seen_clr,
    buse,
    bdef,
    bl_use,
    trap_live,
    call_use_m,
    nullptr,
    has_ladr,
    lbl_m,
    acc
  );
}

/// True when `op` is a narrow load (`i8`/`i16`/`i32`, zero- or sign-extending) whose value fits in `[-2^31, 2^32 - 1]`,
/// so `(val << 3)` never overflows signed 64-bit arithmetic and preserves all NZCV/sign-bit outcomes under `>> 3`.
[[nodiscard]] AlVal xa_be_a64_post_narrow_ld_p(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("ldr-b")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("ldr-rb")) || al_equal(xar_case_k, al_sym("ldr-h")) || al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("ldr-rh")) || al_equal(xar_case_k, al_sym("ldr-w")) || al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("ldr-rw")) || al_equal(xar_case_k, al_sym("ldrsb-x")) || al_equal(xar_case_k, al_sym("ldursb-x")) || al_equal(xar_case_k, al_sym("ldrsb-rx")) || al_equal(xar_case_k, al_sym("ldrsh-x")) || al_equal(xar_case_k, al_sym("ldursh-x")) || al_equal(xar_case_k, al_sym("ldrsh-rx")) || al_equal(xar_case_k, al_sym("ldrsw-x")) || al_equal(xar_case_k, al_sym("ldursw-x")) || al_equal(xar_case_k, al_sym("ldrsw-rx"))) {
    return true;
  } else {
    return nullptr;
  }
}

/// Look up 29-bit live-in mask for branch target `tgt` (treating noreturn traps with `trap-live` and unknown labels conservatively).
// local
[[nodiscard]] AlVal xa_be_a64_post_tgt_lin(auto tgt, auto lbl_m, auto lin, auto trap_live) {
  const auto tbid = al_get(lbl_m, tgt);
  if (!al_is_null(tbid)) {
    if (al_is_map(lin)) {
      const auto v = al_get(lin, tbid);
      if (al_is_null(v)) {
        return int64_t{0};
      } else {
        return v;
      }
    } else if ((tbid >= int64_t{0}) && (tbid < al_len(lin))) {
      const auto v = al_vec_ref(lin, tbid);
      if (v < int64_t{0}) {
        return int64_t{0};
      } else {
        return v;
      }
    } else {
      return int64_t{0};
    }
  } else if (al_truthy(xa_be_a64_peep_noreturn_trap_p(tgt))) {
    return trap_live;
  } else {
    return int64_t{536870911};
  }
}

/// Rewrite one basic block's trailing `cset; cbz/cbnz` or `and-bm(1-bit); cbz/cbnz` when the temp reg is dead in `lout`.
// local
[[nodiscard]] AlVal xa_be_a64_post_rw_blk_tail(auto rev_ins, auto lout) {
  if (!(al_is_pair(rev_ins) && al_is_pair(al_tail(rev_ins)))) {
    return al_cons(nullptr, rev_ins);
  } else {
    const auto br = al_head(rev_ins);
    const auto bop = al_head(br);
    const auto prev = al_head(al_tail(rev_ins));
    const auto pop = al_head(prev);
    if (!(al_eq(bop, al_sym("cbz")) || al_eq(bop, al_sym("cbnz")))) {
      return al_cons(nullptr, rev_ins);
    } else {
      const auto r = al_nth(int64_t{1}, br);
      const auto tgt = al_nth(int64_t{2}, br);
      const auto dead_p = ((r >= int64_t{0}) && (r <= int64_t{28}) && ((lout & xa_be_a64_peep_gbit(r)) == int64_t{0}));
      if (al_truthy(dead_p) &&
        al_eq(pop, al_sym("cset")) &&
        al_equal(al_nth(int64_t{1}, prev), r) &&
        (xa_be_a64_cc_code(al_nth(int64_t{2}, prev)) < int64_t{14})) {
        const auto cc = al_if(al_eq(bop, al_sym("cbz")), [&]() { return xa_be_a64_invert_cc(al_nth(int64_t{2}, prev)); }, [&]() { return al_nth(int64_t{2}, prev); });
        return al_cons(true, al_cons(al_list(al_sym("bcond"), cc, tgt), al_tail(al_tail(rev_ins))));
      } else if (al_truthy(dead_p) &&
        al_eq(pop, al_sym("and-bm")) &&
        al_equal(al_nth(int64_t{1}, prev), r) &&
        al_equal(al_nth(int64_t{4}, prev), int64_t{0}) &&
        (al_nth(int64_t{2}, prev) < int64_t{31})) {
        const auto bit = (al_fx_sub(int64_t{64}, al_nth(int64_t{3}, prev)) & int64_t{63});
        return al_cons(true, al_cons(al_list(
          (al_eq(bop, al_sym("cbz")) ? al_sym("tbz") : al_sym("tbnz")),
          al_nth(int64_t{2}, prev),
          bit,
          tgt
        ), al_tail(al_tail(rev_ins))));
      } else {
        return al_cons(nullptr, rev_ins);
      }
    }
  }
}

/// Validate and unscale one block's forward instruction list for `r` (replacing `8*k` compares/cmn/masks/bit-tests with `k`).
/// Returns `(status . new-fwd)` where `status` is `'done` (r killed/dead), `'cont` (need fallthrough), or `'fail`.
// local
[[nodiscard]] AlVal xa_be_a64_post_unscale_insns(auto xs, auto r, auto rbit, auto lout, auto lbl_m, auto lin, auto trap_live, auto acc) {
  if (al_is_null(xs)) {
    return al_cons((((lout & rbit) == int64_t{0}) ? al_sym("done") : al_sym("cont")), al_reverse(acc));
  } else {
    const auto ins = al_head(xs);
    const auto rest = al_tail(xs);
    const auto op = al_head(ins);
    if ((al_eq(op, al_sym("cmp-i")) || al_eq(op, al_sym("cmn-i"))) &&
      al_equal(al_nth(int64_t{1}, ins), r) &&
      ((al_nth(int64_t{2}, ins) & int64_t{7}) == int64_t{0})) {
      return xa_be_a64_post_unscale_insns(
        rest,
        r,
        rbit,
        lout,
        lbl_m,
        lin,
        trap_live,
        al_cons(al_list(op, r, al_shr(al_nth(int64_t{2}, ins), int64_t{3})), acc)
      );
    } else if (al_eq(op, al_sym("and-bm")) &&
      al_equal(al_nth(int64_t{1}, ins), r) &&
      al_equal(al_nth(int64_t{2}, ins), r) &&
      (al_nth(int64_t{3}, ins) >= int64_t{2}) &&
      (al_nth(int64_t{3}, ins) <= int64_t{61}) &&
      (al_nth(int64_t{4}, ins) < al_fx_sub(al_nth(int64_t{3}, ins), int64_t{1}))) {
      const auto nr = al_if((al_nth(int64_t{3}, ins) == int64_t{61}), [&]() { return int64_t{0}; }, [&]() { return al_fx_add(al_nth(int64_t{3}, ins), int64_t{3}); });
      return xa_be_a64_post_unscale_insns(
        rest,
        r,
        rbit,
        lout,
        lbl_m,
        lin,
        trap_live,
        al_cons(al_list(al_sym("and-bm"), r, r, nr, al_nth(int64_t{4}, ins)), acc)
      );
    } else if (al_eq(op, al_sym("tst-bm")) &&
      al_equal(al_nth(int64_t{1}, ins), r) &&
      (al_nth(int64_t{2}, ins) >= int64_t{2}) &&
      (al_nth(int64_t{2}, ins) <= int64_t{61}) &&
      (al_nth(int64_t{3}, ins) < al_fx_sub(al_nth(int64_t{2}, ins), int64_t{1}))) {
      const auto nr = al_if((al_nth(int64_t{2}, ins) == int64_t{61}), [&]() { return int64_t{0}; }, [&]() { return al_fx_add(al_nth(int64_t{2}, ins), int64_t{3}); });
      return xa_be_a64_post_unscale_insns(
        rest,
        r,
        rbit,
        lout,
        lbl_m,
        lin,
        trap_live,
        al_cons(al_list(al_sym("tst-bm"), r, nr, al_nth(int64_t{3}, ins)), acc)
      );
    } else if (al_eq(op, al_sym("sub-i")) &&
      al_equal(al_nth(int64_t{1}, ins), int64_t{16}) &&
      al_equal(al_nth(int64_t{2}, ins), r) &&
      (!(r == int64_t{16})) &&
      ((al_nth(int64_t{3}, ins) & int64_t{7}) == int64_t{0}) &&
      al_is_pair(rest) &&
      al_eq(al_head(al_head(rest)), al_sym("cmp-i")) &&
      al_equal(al_nth(int64_t{1}, al_head(rest)), int64_t{16}) &&
      ((al_nth(int64_t{2}, al_head(rest)) & int64_t{7}) == int64_t{0}) &&
      al_is_pair(al_tail(rest)) &&
      al_eq(al_head(al_head(al_tail(rest))), al_sym("bcond")) &&
      al_is_null(al_tail(al_tail(rest))) &&
      ((lout & int64_t{65536}) == int64_t{0}) &&
      ((xa_be_a64_post_tgt_lin(
        al_nth(int64_t{2}, al_head(al_tail(rest))),
        lbl_m,
        lin,
        trap_live
      ) & rbit) == int64_t{0})) {
      const auto c2 = al_head(rest);
      const auto b2 = al_head(al_tail(rest));
      return xa_be_a64_post_unscale_insns(
        nullptr,
        r,
        rbit,
        lout,
        lbl_m,
        lin,
        trap_live,
        al_cons(b2, al_cons(al_list(al_sym("cmp-i"), int64_t{16}, al_shr(al_nth(int64_t{2}, c2), int64_t{3})), al_cons(al_list(al_sym("sub-i"), int64_t{16}, r, al_shr(al_nth(int64_t{3}, ins), int64_t{3})), acc)))
      );
    } else if (al_eq(op, al_sym("orr-bm")) &&
      al_equal(al_nth(int64_t{1}, ins), int64_t{16}) &&
      al_equal(al_nth(int64_t{2}, ins), r) &&
      (!(r == int64_t{16})) &&
      (al_nth(int64_t{3}, ins) >= int64_t{2}) &&
      (al_nth(int64_t{3}, ins) <= int64_t{61}) &&
      (al_nth(int64_t{4}, ins) < al_fx_sub(al_nth(int64_t{3}, ins), int64_t{1})) &&
      al_is_pair(rest) &&
      al_eq(al_head(al_head(rest)), al_sym("cmp-i")) &&
      al_equal(al_nth(int64_t{1}, al_head(rest)), int64_t{16}) &&
      ((al_nth(int64_t{2}, al_head(rest)) & int64_t{7}) == int64_t{0}) &&
      al_is_pair(al_tail(rest)) &&
      al_eq(al_head(al_head(al_tail(rest))), al_sym("bcond")) &&
      al_is_null(al_tail(al_tail(rest))) &&
      ((lout & int64_t{65536}) == int64_t{0}) &&
      ((xa_be_a64_post_tgt_lin(
        al_nth(int64_t{2}, al_head(al_tail(rest))),
        lbl_m,
        lin,
        trap_live
      ) & rbit) == int64_t{0})) {
      const auto nr = al_if((al_nth(int64_t{3}, ins) == int64_t{61}), [&]() { return int64_t{0}; }, [&]() { return al_fx_add(al_nth(int64_t{3}, ins), int64_t{3}); });
      const auto c2 = al_head(rest);
      const auto b2 = al_head(al_tail(rest));
      return xa_be_a64_post_unscale_insns(
        nullptr,
        r,
        rbit,
        lout,
        lbl_m,
        lin,
        trap_live,
        al_cons(b2, al_cons(al_list(al_sym("cmp-i"), int64_t{16}, al_shr(al_nth(int64_t{2}, c2), int64_t{3})), al_cons(al_list(al_sym("orr-bm"), int64_t{16}, r, nr, al_nth(int64_t{4}, ins)), acc)))
      );
    } else if ((al_eq(op, al_sym("cbz")) || al_eq(op, al_sym("cbnz"))) &&
      al_equal(al_nth(int64_t{1}, ins), r)) {
      if ((xa_be_a64_post_tgt_lin(al_nth(int64_t{2}, ins), lbl_m, lin, trap_live) & rbit) == int64_t{0}) {
        return xa_be_a64_post_unscale_insns(
          rest,
          r,
          rbit,
          lout,
          lbl_m,
          lin,
          trap_live,
          al_cons(ins, acc)
        );
      } else {
        return al_cons(al_sym("fail"), nullptr);
      }
    } else if ((al_eq(op, al_sym("tbz")) || al_eq(op, al_sym("tbnz"))) &&
      al_equal(al_nth(int64_t{1}, ins), r) &&
      (al_nth(int64_t{2}, ins) >= int64_t{3})) {
      if ((xa_be_a64_post_tgt_lin(al_nth(int64_t{3}, ins), lbl_m, lin, trap_live) & rbit) == int64_t{0}) {
        return xa_be_a64_post_unscale_insns(
          rest,
          r,
          rbit,
          lout,
          lbl_m,
          lin,
          trap_live,
          al_cons(al_list(op, r, al_fx_sub(al_nth(int64_t{2}, ins), int64_t{3}), al_nth(int64_t{3}, ins)), acc)
        );
      } else {
        return al_cons(al_sym("fail"), nullptr);
      }
    } else if (al_truthy(xa_be_a64_peep_kills_gpr_p(ins, r))) {
      return al_cons(al_sym("done"), xa_append_fast(al_reverse(acc), xs));
    } else if ((al_eq(op, al_sym("bcond")) ||
        al_eq(op, al_sym("cbz")) ||
        al_eq(op, al_sym("cbnz")) ||
        al_eq(op, al_sym("tbz")) ||
        al_eq(op, al_sym("tbnz"))) &&
      al_truthy([&]() -> AlVal {
        const auto tgt = xa_be_a64_peep_br_tgt(ins);
        return (((xa_be_a64_post_tgt_lin(tgt, lbl_m, lin, trap_live) & rbit) == int64_t{0}) &&
          (al_eq(op, al_sym("bcond")) || (!(al_equal(al_nth(int64_t{1}, ins), r)))));
      }())) {
      return xa_be_a64_post_unscale_insns(
        rest,
        r,
        rbit,
        lout,
        lbl_m,
        lin,
        trap_live,
        al_cons(ins, acc)
      );
    } else if (al_truthy(xa_be_a64_peep_not_reads_gpr_p(ins, r))) {
      return xa_be_a64_post_unscale_insns(
        rest,
        r,
        rbit,
        lout,
        lbl_m,
        lin,
        trap_live,
        al_cons(ins, acc)
      );
    } else {
      return al_cons(al_sym("fail"), nullptr);
    }
  }
}

/// True when block `fwd` has no referenced or non-local label at entry (pure fallthrough from predecessor).
// local
[[nodiscard]] AlVal xa_be_a64_post_pure_ft_p(auto fwd, auto ref_m) {
  if (al_is_null(fwd)) {
    return true;
  } else if (al_eq(al_head(al_head(fwd)), al_sym("lbl"))) {
    const auto l = al_nth(int64_t{1}, al_head(fwd));
    return al_and(
      xa_be_a64_peep_local_lbl_p(l),
      [&]() -> AlVal {
        return al_and(
          (!(al_has(ref_m, l))),
          [&]() -> AlVal {
            return xa_be_a64_post_pure_ft_p(al_tail(fwd), ref_m);
          }
        );
      }
    );
  } else {
    return true;
  }
}

/// Extend unscaled narrow-load compare validation across up to `fuel` pure-fallthrough successor blocks.
// local
[[nodiscard]] AlVal xa_be_a64_post_unscale_chain(auto rem, auto r, auto rbit, auto lbl_m, auto lin, auto ref_m, auto trap_live, auto fuel, auto out_blks) {
  if (al_is_null(rem) || (fuel <= int64_t{0})) {
    return nullptr;
  } else {
    const auto blk = al_head(rem);
    const auto bid = al_nth(int64_t{0}, blk);
    const auto fwd = al_reverse(al_nth(int64_t{1}, blk));
    const auto lout = xa_be_a64_peep_blk_live_out(
      al_nth(int64_t{4}, blk),
      al_nth(int64_t{5}, blk),
      al_nth(int64_t{6}, blk),
      al_fx_add(bid, int64_t{1}),
      lbl_m,
      lin,
      trap_live,
      nullptr
    );
    if (!(al_truthy(xa_be_a64_post_pure_ft_p(fwd, ref_m)))) {
      return nullptr;
    } else {
      const auto res = xa_be_a64_post_unscale_insns(fwd, r, rbit, lout, lbl_m, lin, trap_live, nullptr);
      if (al_eq(al_head(res), al_sym("done"))) {
        return al_cons(al_reverse(al_cons(al_tail(res), out_blks)), al_tail(rem));
      } else if (al_eq(al_head(res), al_sym("cont")) && al_truthy(al_nth(int64_t{6}, blk))) {
        return xa_be_a64_post_unscale_chain(
          al_tail(rem),
          r,
          rbit,
          lbl_m,
          lin,
          ref_m,
          trap_live,
          al_fx_sub(fuel, int64_t{1}),
          al_cons(al_tail(res), out_blks)
        );
      } else {
        return nullptr;
      }
    }
  }
}

/// Find `(narrow-load r ...); (ubfm r r 61 60)` inside `fwd`, returning `(pref-rev r . tail)` or nil.
// local
[[nodiscard]] AlVal xa_be_a64_post_find_zld_lsl3(auto fwd, auto pref_rev) {
  if (al_is_null(fwd) || al_is_null(al_tail(fwd))) {
    return nullptr;
  } else {
    const auto i0 = al_head(fwd);
    const auto i1 = al_head(al_tail(fwd));
    if (al_truthy(xa_be_a64_post_narrow_ld_p(al_head(i0))) &&
      al_eq(al_head(i1), al_sym("ubfm")) &&
      al_truthy([&]() -> AlVal {
        const auto r = al_nth(int64_t{1}, i0);
        return ((r >= int64_t{0}) &&
          (r <= int64_t{28}) &&
          al_equal(al_nth(int64_t{1}, i1), r) &&
          al_equal(al_nth(int64_t{2}, i1), r) &&
          al_equal(al_nth(int64_t{3}, i1), int64_t{61}) &&
          al_equal(al_nth(int64_t{4}, i1), int64_t{60}));
      }())) {
      return al_cons(al_cons(i0, pref_rev), al_cons(al_nth(int64_t{1}, i0), al_tail(al_tail(fwd))));
    } else {
      return xa_be_a64_post_find_zld_lsl3(al_tail(fwd), al_cons(i0, pref_rev));
    }
  }
}

/// Flatten a list of forward instruction lists onto `acc` (reversed).
// local
[[nodiscard]] AlVal xa_be_a64_post_flat_blks(auto lists, auto acc) {
  if (al_is_null(lists)) {
    return acc;
  } else {
    return xa_be_a64_post_flat_blks(al_tail(lists), xa_rev_prepend(al_head(lists), acc));
  }
}

/// Walk forward basic blocks, applying exact-liveness `cset + and-r/orr-r`, `cset/and-bit + cbz`,
/// `cset + tst-r + bcond -> ccmp-i`, and narrow-load `lsl #3` compare/mask unscaling.
// local
[[nodiscard]] AlVal xa_be_a64_post_live_walk(auto blks, auto lbl_m, auto lin, auto ref_m, auto flag_m, auto b1_m, auto tc_m, auto trap_live, auto acc, auto chg) {
  if (al_is_null(blks)) {
    return al_cons(chg, al_reverse(acc));
  } else {
    const auto blk = al_head(blks);
    const auto bid = al_nth(int64_t{0}, blk);
    const auto lout = xa_be_a64_peep_blk_live_out(
      al_nth(int64_t{4}, blk),
      al_nth(int64_t{5}, blk),
      al_nth(int64_t{6}, blk),
      al_fx_add(bid, int64_t{1}),
      lbl_m,
      lin,
      trap_live,
      nullptr
    );
    const auto b1_in = [&]() -> AlVal {
      if (al_is_null(b1_m)) {
        return int64_t{0};
      } else {
        const auto v = al_get(b1_m, bid);
        if (al_is_null(v)) {
          return int64_t{0};
        } else {
          return v;
        }
      }
    }();
    const auto next_fwd = al_if((al_truthy(al_nth(int64_t{6}, blk)) && al_is_pair(al_tail(blks))), [&]() { return al_reverse(al_nth(int64_t{1}, al_head(al_tail(blks)))); }, [&]() { return nullptr; });
    const auto tr = xa_be_a64_post_rw_blk_tail_ex(
      al_nth(int64_t{1}, blk),
      lout,
      b1_in,
      next_fwd,
      flag_m,
      tc_m
    );
    const auto chg1 = al_or(chg, [&]() -> AlVal { return al_head(tr); });
    const auto fwd = al_reverse(al_tail(tr));
    const auto zf = xa_be_a64_post_find_zld_lsl3(fwd, nullptr);
    if (al_is_null(zf)) {
      return xa_be_a64_post_live_walk(
        al_tail(blks),
        lbl_m,
        lin,
        ref_m,
        flag_m,
        b1_m,
        tc_m,
        trap_live,
        xa_rev_prepend(fwd, acc),
        chg1
      );
    } else {
      const auto pref_rev = al_head(zf);
      const auto r = al_head(al_tail(zf));
      const auto tail = al_tail(al_tail(zf));
      const auto rbit = xa_be_a64_peep_gbit(r);
      const auto r0 = xa_be_a64_post_unscale_insns(tail, r, rbit, lout, lbl_m, lin, trap_live, nullptr);
      if (al_eq(al_head(r0), al_sym("done"))) {
        const auto nfwd = xa_append_fast(al_reverse(pref_rev), al_tail(r0));
        return xa_be_a64_post_live_walk(
          al_tail(blks),
          lbl_m,
          lin,
          ref_m,
          flag_m,
          b1_m,
          tc_m,
          trap_live,
          xa_rev_prepend(nfwd, acc),
          true
        );
      } else if (al_eq(al_head(r0), al_sym("cont")) && al_truthy(al_nth(int64_t{6}, blk))) {
        const auto ch = xa_be_a64_post_unscale_chain(
          al_tail(blks),
          r,
          rbit,
          lbl_m,
          lin,
          ref_m,
          trap_live,
          int64_t{16},
          nullptr
        );
        if (al_is_null(ch)) {
          return xa_be_a64_post_live_walk(
            al_tail(blks),
            lbl_m,
            lin,
            ref_m,
            flag_m,
            b1_m,
            tc_m,
            trap_live,
            xa_rev_prepend(fwd, acc),
            chg1
          );
        } else {
          const auto nfwd0 = xa_append_fast(al_reverse(pref_rev), al_tail(r0));
          const auto acc1 = xa_be_a64_post_flat_blks(al_head(ch), xa_rev_prepend(nfwd0, acc));
          return xa_be_a64_post_live_walk(
            al_tail(ch),
            lbl_m,
            lin,
            ref_m,
            flag_m,
            b1_m,
            tc_m,
            trap_live,
            acc1,
            true
          );
        }
      } else {
        return xa_be_a64_post_live_walk(
          al_tail(blks),
          lbl_m,
          lin,
          ref_m,
          flag_m,
          b1_m,
          tc_m,
          trap_live,
          xa_rev_prepend(fwd, acc),
          chg1
        );
      }
    }
  }
}

/// True when `op` is a reg-indexed load/store whose base register is operand 2 (`(op rt base idx ...)`).
// local
[[nodiscard]] AlVal xa_be_a64_post_idx_mem_p(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("ldr-rb")) || al_equal(xar_case_k, al_sym("ldrsb-rx")) || al_equal(xar_case_k, al_sym("ldr-rh")) || al_equal(xar_case_k, al_sym("ldrsh-rx")) || al_equal(xar_case_k, al_sym("ldr-rw")) || al_equal(xar_case_k, al_sym("ldrsw-rx")) || al_equal(xar_case_k, al_sym("ldr-rx")) || al_equal(xar_case_k, al_sym("str-rb")) || al_equal(xar_case_k, al_sym("str-rh")) || al_equal(xar_case_k, al_sym("str-rw")) || al_equal(xar_case_k, al_sym("str-rx")) || al_equal(xar_case_k, al_sym("ldr-rd")) || al_equal(xar_case_k, al_sym("ldr-rs")) || al_equal(xar_case_k, al_sym("ldr-rq")) || al_equal(xar_case_k, al_sym("str-rd")) || al_equal(xar_case_k, al_sym("str-rs")) || al_equal(xar_case_k, al_sym("str-rq"))) {
    return true;
  } else {
    return nullptr;
  }
}

/// True when `(add-i 16 base disp)` + `i1` is an atomic `x16` base-displacement indexed load/store pair.
// local
[[nodiscard]] AlVal xa_be_a64_post_add16_pair_p(auto i0, auto i1) {
  return al_and(
    al_eq(al_head(i0), al_sym("add-i")),
    [&]() -> AlVal {
      return al_and(
        al_equal(al_nth(int64_t{1}, i0), int64_t{16}),
        [&]() -> AlVal {
          return al_and(
            [&]() -> AlVal {
              const auto b = al_nth(int64_t{2}, i0);
              const auto disp = al_nth(int64_t{3}, i0);
              return ((b >= int64_t{0}) &&
                (b <= int64_t{28}) &&
                (!(b == int64_t{16})) &&
                (disp >= int64_t{1}) &&
                (disp <= int64_t{4095}));
            }(),
            [&]() -> AlVal {
              return al_and(
                xa_be_a64_post_idx_mem_p(al_head(i1)),
                [&]() -> AlVal {
                  return (al_equal(al_nth(int64_t{2}, i1), int64_t{16}) &&
                    (!(al_equal(al_nth(int64_t{3}, i1), int64_t{16}))) &&
                    ((!(al_truthy([&]() -> AlVal {
                        const auto xar_case_k = al_head(i1);
                        if (al_equal(xar_case_k, al_sym("str-rb")) || al_equal(xar_case_k, al_sym("str-rh")) || al_equal(xar_case_k, al_sym("str-rw")) || al_equal(xar_case_k, al_sym("str-rx"))) {
                          return true;
                        } else {
                          return nullptr;
                        }
                      }()))) ||
                      (!(al_equal(al_nth(int64_t{1}, i1), int64_t{16})))));
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Return the first local label at the start of a block's forward instructions `fwd`, or nil.
// local
[[nodiscard]] AlVal xa_be_a64_post_blk_entry_lbl(auto fwd) {
  if (al_is_pair(fwd) &&
    al_eq(al_head(al_head(fwd)), al_sym("lbl")) &&
    al_truthy(xa_be_a64_peep_local_lbl_p(al_nth(int64_t{1}, al_head(fwd))))) {
    return al_nth(int64_t{1}, al_head(fwd));
  } else {
    return nullptr;
  }
}

/// Find the largest block id `>= bid-h` in `bvec[i..n)` that branches to `lh`, or -1.
// local
[[nodiscard]] AlVal xa_be_a64_post_find_max_back(auto bvec, auto i, auto n, auto lh, auto best) {
  if (i >= n) {
    return best;
  } else {
    const auto succs = al_nth(int64_t{4}, al_vec_ref(bvec, i));
    const auto nb = al_if((al_is_pair(succs) && al_equal(al_head(succs), lh)), [&]() { return i; }, [&]() { return best; });
    return xa_be_a64_post_find_max_back(bvec, al_fx_add(i, int64_t{1}), n, lh, nb);
  }
}

/// True when no block outside `[lo .. hi]` has a branch targeting block `target-bid`.
// local
[[nodiscard]] AlVal xa_be_a64_post_only_in_range_p(auto bvec, auto i, auto n, auto lo, auto hi, auto target_bid, auto lbl_m) {
  if (i >= n) {
    return true;
  } else if ((i >= lo) && (i <= hi)) {
    return xa_be_a64_post_only_in_range_p(
      bvec,
      al_fx_add(i, int64_t{1}),
      n,
      lo,
      hi,
      target_bid,
      lbl_m
    );
  } else {
    const auto succs = al_nth(int64_t{4}, al_vec_ref(bvec, i));
    const auto sl = al_if(al_is_pair(succs), [&]() { return al_head(succs); }, [&]() { return nullptr; });
    const auto tb = al_if(al_is_null(sl), [&]() { return nullptr; }, [&]() { return al_get(lbl_m, sl); });
    if ((!al_is_null(tb)) && (tb == target_bid)) {
      return nullptr;
    } else {
      return xa_be_a64_post_only_in_range_p(
        bvec,
        al_fx_add(i, int64_t{1}),
        n,
        lo,
        hi,
        target_bid,
        lbl_m
      );
    }
  }
}

/// Collect out-of-line cold loop-wrap blocks `k > hi` (no fallthrough entry, only entered from `[lo .. hi]`, e.g. negative-index
/// checks) jumping back into `[lo .. hi]`; returns `(ok . cold-bids)` or `(nil . nil)` if any true external entry exists.
// local
[[nodiscard]] AlVal xa_be_a64_post_check_ext_entries(auto bvec, auto i, auto n, auto lo, auto hi, auto lbl_m, auto cold_acc) {
  if (i >= n) {
    return al_cons(true, cold_acc);
  } else if ((i >= lo) && (i <= hi)) {
    return xa_be_a64_post_check_ext_entries(
      bvec,
      al_fx_add(i, int64_t{1}),
      n,
      lo,
      hi,
      lbl_m,
      cold_acc
    );
  } else {
    const auto succs = al_nth(int64_t{4}, al_vec_ref(bvec, i));
    const auto sl = al_if(al_is_pair(succs), [&]() { return al_head(succs); }, [&]() { return nullptr; });
    const auto tb = al_if(al_is_null(sl), [&]() { return nullptr; }, [&]() { return al_get(lbl_m, sl); });
    if ((!al_is_null(tb)) && (tb >= lo) && (tb <= hi)) {
      if ((i > hi) &&
        (!(al_truthy(al_nth(int64_t{6}, al_vec_ref(bvec, al_fx_sub(i, int64_t{1})))))) &&
        al_truthy(xa_be_a64_post_only_in_range_p(bvec, int64_t{0}, n, lo, hi, i, lbl_m))) {
        return xa_be_a64_post_check_ext_entries(
          bvec,
          al_fx_add(i, int64_t{1}),
          n,
          lo,
          hi,
          lbl_m,
          al_cons(i, cold_acc)
        );
      } else {
        return al_cons(nullptr, nullptr);
      }
    } else {
      return xa_be_a64_post_check_ext_entries(
        bvec,
        al_fx_add(i, int64_t{1}),
        n,
        lo,
        hi,
        lbl_m,
        cold_acc
      );
    }
  }
}

/// Merge call-freedom and touch/write/exit-live masks of out-of-line cold wrap blocks `cold-bids` into loop summary `sum`.
// local
[[nodiscard]] AlVal xa_be_a64_post_merge_cold_wrap(auto bvec, auto cold_bids, auto lo, auto hi, auto lbl_m, auto lin, auto trap_live, auto touch, auto write, auto ex_live) {
  if (al_is_null(cold_bids)) {
    return al_list(true, touch, write, ex_live);
  } else {
    const auto bid = al_head(cold_bids);
    const auto blk = al_vec_ref(bvec, bid);
    const auto im = xa_be_a64_post_loop_ins_masks(al_nth(int64_t{1}, blk), touch, write);
    if (!(al_truthy(al_nth(int64_t{0}, im)))) {
      return al_list(nullptr, int64_t{0}, int64_t{0}, int64_t{0});
    } else {
      const auto el1 = [&]() -> AlVal {
        if (al_truthy(al_nth(int64_t{6}, blk))) {
          return (ex_live | [&]() -> AlVal {
            const auto nb = al_fx_add(bid, int64_t{1});
            if (al_is_map(lin)) {
              const auto v = al_get(lin, nb);
              if (al_is_null(v)) {
                return int64_t{0};
              } else {
                return v;
              }
            } else if ((nb >= int64_t{0}) && (nb < al_len(lin))) {
              const auto v = al_vec_ref(lin, nb);
              if (v < int64_t{0}) {
                return int64_t{0};
              } else {
                return v;
              }
            } else {
              return int64_t{0};
            }
          }());
        } else {
          return ex_live;
        }
      }();
      return xa_be_a64_post_merge_cold_wrap(
        bvec,
        al_tail(cold_bids),
        lo,
        hi,
        lbl_m,
        lin,
        trap_live,
        al_nth(int64_t{1}, im),
        al_nth(int64_t{2}, im),
        (el1 | al_nth(int64_t{5}, blk))
      );
    }
  }
}

/// Scan instructions of one loop block for call-freedom and accumulate `(ok touch write)` masks.
// local
[[nodiscard]] AlVal xa_be_a64_post_loop_ins_masks(auto insns, auto touch, auto write) {
  if (al_is_null(insns)) {
    return al_list(true, touch, write);
  } else {
    const auto ins = al_head(insns);
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("bl")) ||
      al_eq(op, al_sym("blr")) ||
      al_eq(op, al_sym("br")) ||
      al_eq(op, al_sym("svc")) ||
      al_eq(op, al_sym("b-far"))) {
      return al_list(nullptr, int64_t{0}, int64_t{0});
    } else {
      const auto ud = xa_be_a64_peep_live_ud(ins, int64_t{477630463}, int64_t{477626369}, nullptr);
      const auto u = (ud & int64_t{536870911});
      const auto d = (al_shr(ud, int64_t{29}) & int64_t{536870911});
      return xa_be_a64_post_loop_ins_masks(al_tail(insns), (touch | (u | d)), (write | d));
    }
  }
}

/// Scan loop blocks `[i .. hi]` for call-freedom, reg touch/write masks, and exit live-in mask.
// local
[[nodiscard]] AlVal xa_be_a64_post_loop_summary(auto bvec, auto i, auto hi, auto lo, auto lbl_m, auto lin, auto trap_live, auto touch, auto write, auto ex_live) {
  if (i > hi) {
    return al_list(true, touch, write, ex_live);
  } else {
    const auto blk = al_vec_ref(bvec, i);
    const auto im = xa_be_a64_post_loop_ins_masks(al_nth(int64_t{1}, blk), touch, write);
    if (!(al_truthy(al_nth(int64_t{0}, im)))) {
      return al_list(nullptr, int64_t{0}, int64_t{0}, int64_t{0});
    } else {
      const auto succs = al_nth(int64_t{4}, blk);
      const auto sl = al_if(al_is_pair(succs), [&]() { return al_head(succs); }, [&]() { return nullptr; });
      const auto tb = al_if(al_is_null(sl), [&]() { return nullptr; }, [&]() { return al_get(lbl_m, sl); });
      const auto el1 = [&]() -> AlVal {
        if (al_is_null(sl)) {
          return ex_live;
        } else if ((!al_is_null(tb)) && (tb >= lo) && (tb <= hi)) {
          return ex_live;
        } else {
          return (ex_live | xa_be_a64_post_tgt_lin(sl, lbl_m, lin, trap_live));
        }
      }();
      const auto el2 = [&]() -> AlVal {
        if ((i == hi) && al_truthy(al_nth(int64_t{6}, blk))) {
          return (el1 | [&]() -> AlVal {
            const auto nb = al_fx_add(hi, int64_t{1});
            if (al_is_map(lin)) {
              const auto v = al_get(lin, nb);
              if (al_is_null(v)) {
                return int64_t{0};
              } else {
                return v;
              }
            } else if ((nb >= int64_t{0}) && (nb < al_len(lin))) {
              const auto v = al_vec_ref(lin, nb);
              if (v < int64_t{0}) {
                return int64_t{0};
              } else {
                return v;
              }
            } else {
              return int64_t{0};
            }
          }());
        } else {
          return (el1 | al_nth(int64_t{5}, blk));
        }
      }();
      return xa_be_a64_post_loop_summary(
        bvec,
        al_fx_add(i, int64_t{1}),
        hi,
        lo,
        lbl_m,
        lin,
        trap_live,
        al_nth(int64_t{1}, im),
        al_nth(int64_t{2}, im),
        el2
      );
    }
  }
}

/// Build list of free caller-saved scratch registers in `{15..8}` absent from `busy`.
// local
[[nodiscard]] AlVal xa_be_a64_post_free_regs(auto r, auto busy, auto acc) {
  if (r > int64_t{15}) {
    return acc;
  } else {
    return xa_be_a64_post_free_regs(
      al_fx_add(r, int64_t{1}),
      busy,
      al_if(((busy & al_shl(int64_t{1}, r)) == int64_t{0}), [&]() { return al_cons(r, acc); }, [&]() { return acc; })
    );
  }
}

/// Prove `x16` is dead across the remainder of a basic block `tail` given exact block live-out `lout`.
[[nodiscard]] AlVal xa_be_a64_post_x16_dead_blk_p(auto tail, auto lout) {
  if (al_is_null(tail)) {
    return ((lout & int64_t{65536}) == int64_t{0});
  } else {
    const auto ins = al_head(tail);
    const auto op = al_head(ins);
    if (al_truthy(xa_be_a64_peep_kills_gpr_p(ins, int64_t{16}))) {
      return true;
    } else if (al_eq(op, al_sym("b")) ||
      al_eq(op, al_sym("bcond")) ||
      al_eq(op, al_sym("ret")) ||
      al_eq(op, al_sym("brk"))) {
      return xa_be_a64_post_x16_dead_blk_p(al_tail(tail), lout);
    } else if (al_eq(op, al_sym("cbz")) ||
      al_eq(op, al_sym("cbnz")) ||
      al_eq(op, al_sym("tbz")) ||
      al_eq(op, al_sym("tbnz"))) {
      if (al_equal(al_nth(int64_t{1}, ins), int64_t{16})) {
        return nullptr;
      } else {
        return xa_be_a64_post_x16_dead_blk_p(al_tail(tail), lout);
      }
    } else if (al_truthy(xa_be_a64_peep_not_reads_gpr_p(ins, int64_t{16}))) {
      return xa_be_a64_post_x16_dead_blk_p(al_tail(tail), lout);
    } else {
      return nullptr;
    }
  }
}

/// Collect loop-invariant `(base . disp)` pairs inside `fwd` eligible for hoisting into `free-rs`.
// local
[[nodiscard]] AlVal xa_be_a64_post_collect_a16(auto fwd, auto lout, auto lwrite, auto free_rs, auto pm, auto hoists) {
  if (al_is_null(fwd) || al_is_null(al_tail(fwd)) || al_is_null(free_rs)) {
    return al_list(pm, hoists, free_rs);
  } else {
    const auto i0 = al_head(fwd);
    const auto i1 = al_head(al_tail(fwd));
    const auto tail = al_tail(al_tail(fwd));
    if (al_truthy(xa_be_a64_post_add16_pair_p(i0, i1)) &&
      al_truthy([&]() -> AlVal {
        const auto b = al_nth(int64_t{2}, i0);
        return ((lwrite & al_shl(int64_t{1}, b)) == int64_t{0});
      }()) &&
      al_truthy(xa_be_a64_post_x16_dead_blk_p(tail, lout))) {
      const auto key = al_cons(al_nth(int64_t{2}, i0), al_nth(int64_t{3}, i0));
      if (al_has(pm, key)) {
        return xa_be_a64_post_collect_a16(tail, lout, lwrite, free_rs, pm, hoists);
      } else {
        const auto rf = al_head(free_rs);
        return xa_be_a64_post_collect_a16(
          tail,
          lout,
          lwrite,
          al_tail(free_rs),
          al_put(pm, key, rf),
          al_cons(al_list(al_sym("add-i"), rf, al_nth(int64_t{2}, i0), al_nth(int64_t{3}, i0)), hoists)
        );
      }
    } else {
      return xa_be_a64_post_collect_a16(al_tail(fwd), lout, lwrite, free_rs, pm, hoists);
    }
  }
}

/// Collect hoistable `(base . disp)` pairs across loop blocks `[i .. hi]`.
// local
[[nodiscard]] AlVal xa_be_a64_post_collect_loop_a16(auto bvec, auto i, auto hi, auto lbl_m, auto lin, auto trap_live, auto lwrite, auto free_rs, auto pm, auto hoists) {
  if ((i > hi) || al_is_null(free_rs)) {
    return al_cons(pm, al_reverse(hoists));
  } else {
    const auto blk = al_vec_ref(bvec, i);
    const auto lout = xa_be_a64_peep_blk_live_out(
      al_nth(int64_t{4}, blk),
      al_nth(int64_t{5}, blk),
      al_nth(int64_t{6}, blk),
      al_fx_add(i, int64_t{1}),
      lbl_m,
      lin,
      trap_live,
      nullptr
    );
    const auto r = xa_be_a64_post_collect_a16(
      al_reverse(al_nth(int64_t{1}, blk)),
      lout,
      lwrite,
      free_rs,
      pm,
      hoists
    );
    return xa_be_a64_post_collect_loop_a16(
      bvec,
      al_fx_add(i, int64_t{1}),
      hi,
      lbl_m,
      lin,
      trap_live,
      lwrite,
      al_nth(int64_t{2}, r),
      al_nth(int64_t{0}, r),
      al_nth(int64_t{1}, r)
    );
  }
}

/// Rewrite hoisted `(add-i 16 base disp); (op rt 16 idx ...)` pairs in `fwd` to `(op rt rf idx ...)`,
/// verifying `x16` is dead after each individual rewritten site so live `x16` consumers are never broken.
// local
[[nodiscard]] AlVal xa_be_a64_post_rw_a16(auto fwd, auto lout, auto pm, auto acc) {
  if (al_is_null(fwd)) {
    return al_reverse(acc);
  } else if (al_is_null(al_tail(fwd))) {
    return al_reverse(al_cons(al_head(fwd), acc));
  } else {
    const auto i0 = al_head(fwd);
    const auto i1 = al_head(al_tail(fwd));
    const auto tail = al_tail(al_tail(fwd));
    if (al_truthy(xa_be_a64_post_add16_pair_p(i0, i1)) &&
      al_truthy(xa_be_a64_post_x16_dead_blk_p(tail, lout))) {
      const auto rf = al_get(pm, al_cons(al_nth(int64_t{2}, i0), al_nth(int64_t{3}, i0)));
      if (al_is_null(rf)) {
        return xa_be_a64_post_rw_a16(al_tail(fwd), lout, pm, al_cons(i0, acc));
      } else {
        const auto ni1 = al_cons(al_head(i1), al_cons(al_nth(int64_t{1}, i1), al_cons(rf, al_tail(al_tail(al_tail(i1))))));
        return xa_be_a64_post_rw_a16(tail, lout, pm, al_cons(ni1, acc));
      }
    } else {
      return xa_be_a64_post_rw_a16(al_tail(fwd), lout, pm, al_cons(i0, acc));
    }
  }
}

/// Emit rewritten loop blocks `[i .. hi]` onto reversed `acc`, passing each block's exact `lout` for per-site `x16` safety.
// local
[[nodiscard]] AlVal xa_be_a64_post_emit_hoisted_loop(auto bvec, auto i, auto hi, auto lbl_m, auto lin, auto trap_live, auto pm, auto acc) {
  if (i > hi) {
    return acc;
  } else {
    const auto blk = al_vec_ref(bvec, i);
    const auto lout = xa_be_a64_peep_blk_live_out(
      al_nth(int64_t{4}, blk),
      al_nth(int64_t{5}, blk),
      al_nth(int64_t{6}, blk),
      al_fx_add(i, int64_t{1}),
      lbl_m,
      lin,
      trap_live,
      nullptr
    );
    const auto nfwd = xa_be_a64_post_rw_a16(al_reverse(al_nth(int64_t{1}, blk)), lout, pm, nullptr);
    return xa_be_a64_post_emit_hoisted_loop(
      bvec,
      al_fx_add(i, int64_t{1}),
      hi,
      lbl_m,
      lin,
      trap_live,
      pm,
      xa_rev_prepend(nfwd, acc)
    );
  }
}

/// Walk block vector `bvec[i..n)`, hoisting loop-invariant `(add-i 16 base disp)` out of call-free single-entry loops
/// into dead caller-saved registers `x8..x15` right before the loop header label (0 privileged AIR ops, 100% GC-safe).
// local
[[nodiscard]] AlVal xa_be_a64_post_hoist_loop_walk(auto bvec, auto i, auto n, auto lbl_m, auto lin, auto trap_live, auto acc, auto chg) {
  if (i >= n) {
    return al_cons(chg, al_reverse(acc));
  } else {
    const auto blk = al_vec_ref(bvec, i);
    const auto fwd = al_reverse(al_nth(int64_t{1}, blk));
    const auto lh = [&]() -> AlVal {
      if ((i > int64_t{0}) &&
        al_truthy(al_nth(int64_t{6}, al_vec_ref(bvec, al_fx_sub(i, int64_t{1}))))) {
        return xa_be_a64_post_blk_entry_lbl(fwd);
      } else {
        return nullptr;
      }
    }();
    const auto hi = al_if(al_is_null(lh), [&]() { return int64_t{-1}; }, [&]() { return xa_be_a64_post_find_max_back(bvec, i, n, lh, int64_t{-1}); });
    const auto ext = al_if((hi < i), [&]() { return al_cons(nullptr, nullptr); }, [&]() { return xa_be_a64_post_check_ext_entries(bvec, int64_t{0}, n, i, hi, lbl_m, nullptr); });
    if (!al_truthy(al_head(ext))) {
      return xa_be_a64_post_hoist_loop_walk(
        bvec,
        al_fx_add(i, int64_t{1}),
        n,
        lbl_m,
        lin,
        trap_live,
        xa_rev_prepend(fwd, acc),
        chg
      );
    } else {
      const auto sum0 = xa_be_a64_post_loop_summary(
        bvec,
        i,
        hi,
        i,
        lbl_m,
        lin,
        trap_live,
        int64_t{0},
        int64_t{0},
        int64_t{0}
      );
      const auto sum = [&]() -> AlVal {
        if (al_truthy(al_nth(int64_t{0}, sum0))) {
          return xa_be_a64_post_merge_cold_wrap(
            bvec,
            al_tail(ext),
            i,
            hi,
            lbl_m,
            lin,
            trap_live,
            al_nth(int64_t{1}, sum0),
            al_nth(int64_t{2}, sum0),
            al_nth(int64_t{3}, sum0)
          );
        } else {
          return sum0;
        }
      }();
      const auto free_rs = [&]() -> AlVal {
        if (al_truthy(al_nth(int64_t{0}, sum))) {
          return xa_be_a64_post_free_regs(
            int64_t{8},
            (al_nth(int64_t{1}, sum) | al_nth(int64_t{3}, sum)),
            nullptr
          );
        } else {
          return nullptr;
        }
      }();
      if (al_is_null(free_rs)) {
        return xa_be_a64_post_hoist_loop_walk(
          bvec,
          al_fx_add(i, int64_t{1}),
          n,
          lbl_m,
          lin,
          trap_live,
          xa_rev_prepend(fwd, acc),
          chg
        );
      } else {
        const auto hc = xa_be_a64_post_collect_loop_a16(
          bvec,
          i,
          hi,
          lbl_m,
          lin,
          trap_live,
          al_nth(int64_t{2}, sum),
          free_rs,
          AlMap{},
          nullptr
        );
        const auto pm = al_head(hc);
        const auto hoists = al_tail(hc);
        if (al_is_null(hoists)) {
          return xa_be_a64_post_hoist_loop_walk(
            bvec,
            al_fx_add(i, int64_t{1}),
            n,
            lbl_m,
            lin,
            trap_live,
            xa_rev_prepend(fwd, acc),
            chg
          );
        } else {
          const auto acc1 = xa_be_a64_post_emit_hoisted_loop(
            bvec,
            i,
            hi,
            lbl_m,
            lin,
            trap_live,
            pm,
            xa_rev_prepend(hoists, acc)
          );
          return xa_be_a64_post_hoist_loop_walk(
            bvec,
            al_fx_add(hi, int64_t{1}),
            n,
            lbl_m,
            lin,
            trap_live,
            acc1,
            true
          );
        }
      }
    }
  }
}

/// True when `xs` contains an indirect branch (`br`) or any non-local label after function entry (e.g. jump-table targets `xjtb_*`).
// local
[[nodiscard]] AlVal xa_be_a64_post_unsafe_cfg_p(auto xs, auto first_p) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("br"))) {
      return true;
    } else if (al_eq(op, al_sym("lbl")) &&
      (!al_truthy(first_p)) &&
      (!(al_truthy(xa_be_a64_peep_local_lbl_p(al_nth(int64_t{1}, ins)))))) {
      return true;
    } else {
      return xa_be_a64_post_unsafe_cfg_p(al_tail(xs), nullptr);
    }
  }
}

/// True when `xs` holds a `cbz`/`cbnz` on `r` within `fuel` steps of a preceding `cset r` or 1-bit `and-bm r`.
// local
[[nodiscard]] AlVal xa_be_a64_post_near_cbz_p(auto xs, auto r, auto fuel) {
  if (al_is_null(xs) || (fuel <= int64_t{0})) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto op = al_head(al_head(xs));
    return ((al_eq(op, al_sym("cbz")) || al_eq(op, al_sym("cbnz"))) &&
      al_equal(al_nth(int64_t{1}, al_head(xs)), r));
  }())) {
    return true;
  } else if (al_eq(al_head(al_head(xs)), al_sym("lbl"))) {
    return nullptr;
  } else {
    return xa_be_a64_post_near_cbz_p(al_tail(xs), r, al_fx_sub(fuel, int64_t{1}));
  }
}

/// Zero-alloc prescan for liveness-dependent post-RA rewrites (`cset`/`and-bm(1-bit)` before `cbz`/`cbnz`/`tst-r`/`and-r`/`orr-r`,
/// narrow-ld + `lsl #3`, or `add-i 16` + indexed mem).
[[nodiscard]] AlVal xa_be_a64_peep_has_post_live_p(auto xs) {
  if (al_is_null(xs) || al_is_null(al_tail(xs))) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto i0 = al_head(xs);
    const auto i1 = al_head(al_tail(xs));
    return al_or(
      al_and(
        (al_eq(al_head(i0), al_sym("cset")) ||
          (al_eq(al_head(i0), al_sym("and-bm")) && al_equal(al_nth(int64_t{4}, i0), int64_t{0}))),
        [&]() -> AlVal {
          return al_or(
            (al_eq(al_head(i0), al_sym("cset")) &&
              (al_eq(al_head(i1), al_sym("tst-r")) ||
                al_eq(al_head(i1), al_sym("and-r")) ||
                al_eq(al_head(i1), al_sym("orr-r")))),
            [&]() -> AlVal {
              return xa_be_a64_post_near_cbz_p(al_tail(xs), al_nth(int64_t{1}, i0), int64_t{5});
            }
          );
        }
      ),
      [&]() -> AlVal {
        return al_or(
          al_and(
            xa_be_a64_post_narrow_ld_p(al_head(i0)),
            [&]() -> AlVal {
              return (al_eq(al_head(i1), al_sym("ubfm")) &&
                al_equal(al_nth(int64_t{1}, i0), al_nth(int64_t{1}, i1)) &&
                al_equal(al_nth(int64_t{1}, i1), al_nth(int64_t{2}, i1)) &&
                al_equal(al_nth(int64_t{3}, i1), int64_t{61}) &&
                al_equal(al_nth(int64_t{4}, i1), int64_t{60}));
            }
          ),
          [&]() -> AlVal {
            return al_or(
              al_and(
                (al_eq(al_head(i0), al_sym("ubfm")) || al_eq(al_head(i0), al_sym("sbfm"))),
                [&]() -> AlVal {
                  return [&]() -> AlVal {
                    const auto xar_case_k = al_head(i1);
                    if (al_equal(xar_case_k, al_sym("add-r")) || al_equal(xar_case_k, al_sym("sub-r")) || al_equal(xar_case_k, al_sym("and-r")) || al_equal(xar_case_k, al_sym("orr-r")) || al_equal(xar_case_k, al_sym("eor-r")) || al_equal(xar_case_k, al_sym("cmp-r")) || al_equal(xar_case_k, al_sym("tst-r"))) {
                      return true;
                    } else {
                      return nullptr;
                    }
                  }();
                }
              ),
              [&]() -> AlVal {
                return xa_be_a64_post_add16_pair_p(i0, i1);
              }
            );
          }
        );
      }
    );
  }())) {
    return true;
  } else {
    return xa_be_a64_peep_has_post_live_p(al_tail(xs));
  }
}

/// True when `xs` contains at least one `(cset ...)` followed by `and-r`, `orr-r`, or `tst-r` (gate for cross-block `b1` solve).
// local
[[nodiscard]] AlVal xa_be_a64_post_has_cset_b1_p(auto xs) {
  if (al_is_null(xs) || al_is_null(al_tail(xs))) {
    return nullptr;
  } else if (al_eq(al_head(al_head(xs)), al_sym("cset")) &&
    al_truthy([&]() -> AlVal {
      const auto op1 = al_head(al_head(al_tail(xs)));
      return (al_eq(op1, al_sym("and-r")) || al_eq(op1, al_sym("orr-r")) || al_eq(op1, al_sym("tst-r")));
    }())) {
    return true;
  } else {
    return xa_be_a64_post_has_cset_b1_p(al_tail(xs));
  }
}

/// Walk block vector `bvec[i..n)`, sharing `(add-i 16 idx 11)` across multi-array indexed vector ops per block.
// local
[[nodiscard]] AlVal xa_be_a64_post_share_idx11_walk(auto bvec, auto i, auto n, auto lbl_m, auto lin, auto trap_live, auto acc, auto chg) {
  if (i >= n) {
    return al_cons(chg, al_reverse(acc));
  } else {
    const auto blk = al_vec_ref(bvec, i);
    const auto lout = xa_be_a64_peep_blk_live_out(
      al_nth(int64_t{4}, blk),
      al_nth(int64_t{5}, blk),
      al_nth(int64_t{6}, blk),
      al_fx_add(i, int64_t{1}),
      lbl_m,
      lin,
      trap_live,
      nullptr
    );
    const auto r = xa_be_a64_post_share_idx11_blk(
      al_reverse(al_nth(int64_t{1}, blk)),
      lout,
      nullptr,
      nullptr
    );
    return xa_be_a64_post_share_idx11_walk(
      bvec,
      al_fx_add(i, int64_t{1}),
      n,
      lbl_m,
      lin,
      trap_live,
      xa_rev_prepend(al_tail(r), acc),
      al_or(chg, [&]() -> AlVal { return al_head(r); })
    );
  }
}

/// True when `xs` holds at least one `(add-i 16 _ 11)` instruction (fast zero-alloc gate for multi-array idx11 sharing).
// local
[[nodiscard]] AlVal xa_be_a64_post_has_add11_p(auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_eq(al_head(al_head(xs)), al_sym("add-i")) &&
    al_equal(al_nth(int64_t{1}, al_head(xs)), int64_t{16}) &&
    al_equal(al_nth(int64_t{3}, al_head(xs)), int64_t{11})) {
    return true;
  } else {
    return xa_be_a64_post_has_add11_p(al_tail(xs));
  }
}

/// Collect external `xfn_*` tail-call targets in `xs` into a conservative `call-use-m` (`x0..x11` live; `x12..x15` never AArch64 ABI args).
// local
[[nodiscard]] AlVal xa_be_a64_post_tc_use_map(auto xs, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("b")) &&
      al_is_str(al_nth(int64_t{1}, ins)) &&
      al_truthy(xa_be_a64_str_pfx_p(al_nth(int64_t{1}, ins), "xfn_"))) {
      return xa_be_a64_post_tc_use_map(
        al_tail(xs),
        al_put(m, al_nth(int64_t{1}, ins), int64_t{4095})
      );
    } else {
      return xa_be_a64_post_tc_use_map(al_tail(xs), m);
    }
  }
}

/// Run GC-root-safe backward-liveness post-RA pass (skips functions with local `adr-lbl`, `br`, or non-entry non-local labels such as `xjtb_*`):
/// applies `cset`/`and-bit` fusion, `cset + tst-r -> ccmp-i`, narrow-load `lsl #3` unscaling, call-free loop `(add-i 16 base disp)` hoisting,
/// and multi-array `(add-i 16 idx 11)` intra-block sharing.
[[nodiscard]] AlVal xa_be_a64_peep_post_live_ex(auto ir, auto ref_m, auto flag_m) {
  if (al_truthy(xa_be_a64_post_unsafe_cfg_p(ir, true))) {
    return ir;
  } else {
    const auto tc_m0 = xa_be_a64_post_tc_use_map(ir, AlMap{});
    const auto tc_m = al_if((al_len(tc_m0) > int64_t{0}), [&]() { return tc_m0; }, [&]() { return nullptr; });
    const auto sp = xa_be_a64_peep_split_blks_ex(
      ir,
      int64_t{0},
      nullptr,
      nullptr,
      nullptr,
      int64_t{0},
      int64_t{0},
      int64_t{477630463},
      int64_t{477626369},
      tc_m,
      true,
      nullptr,
      AlMap{},
      nullptr
    );
    const auto rev_blks = al_nth(int64_t{0}, sp);
    const auto lbl_m = al_nth(int64_t{1}, sp);
    const auto has_ladr = al_nth(int64_t{2}, sp);
    if (al_truthy(has_ladr)) {
      return ir;
    } else {
      const auto lin = xa_be_a64_peep_live_solve(
        rev_blks,
        lbl_m,
        AlMap{},
        int64_t{477626369},
        tc_m,
        int64_t{32}
      );
      const auto fwd_blks = al_reverse(rev_blks);
      const auto bv0 = xa_air_list_to_vec(fwd_blks);
      const auto b1_m = [&]() -> AlVal {
        if (al_truthy(xa_be_a64_post_has_cset_b1_p(ir))) {
          return xa_be_a64_post_b1_solve(
            bv0,
            lbl_m,
            al_put(AlMap{}, int64_t{0}, int64_t{0}),
            int64_t{32}
          );
        } else {
          return nullptr;
        }
      }();
      const auto res = xa_be_a64_post_live_walk(
        fwd_blks,
        lbl_m,
        lin,
        ref_m,
        flag_m,
        b1_m,
        tc_m,
        int64_t{477626369},
        nullptr,
        nullptr
      );
      const auto ir1 = al_if(al_truthy(al_head(res)), [&]() { return al_tail(res); }, [&]() { return ir; });
      const auto bvec = [&]() -> AlVal {
        if (al_truthy(al_head(res))) {
          const auto sp2 = xa_be_a64_peep_split_blks_ex(
            ir1,
            int64_t{0},
            nullptr,
            nullptr,
            nullptr,
            int64_t{0},
            int64_t{0},
            int64_t{477630463},
            int64_t{477626369},
            tc_m,
            true,
            nullptr,
            AlMap{},
            nullptr
          );
          if (al_truthy(al_nth(int64_t{2}, sp2))) {
            return nullptr;
          } else {
            return al_list(
              xa_air_list_to_vec(al_reverse(al_nth(int64_t{0}, sp2))),
              al_nth(int64_t{1}, sp2),
              xa_be_a64_peep_live_solve(
                al_nth(int64_t{0}, sp2),
                al_nth(int64_t{1}, sp2),
                AlMap{},
                int64_t{477626369},
                tc_m,
                int64_t{32}
              )
            );
          }
        } else {
          return al_list(bv0, lbl_m, lin);
        }
      }();
      if (al_is_null(bvec)) {
        return ir1;
      } else {
        const auto hr = xa_be_a64_post_hoist_loop_walk(
          al_nth(int64_t{0}, bvec),
          int64_t{0},
          al_len(al_nth(int64_t{0}, bvec)),
          al_nth(int64_t{1}, bvec),
          al_nth(int64_t{2}, bvec),
          int64_t{477626369},
          nullptr,
          nullptr
        );
        const auto ir2 = al_if(al_truthy(al_head(hr)), [&]() { return al_tail(hr); }, [&]() { return ir1; });
        if (!al_truthy(xa_be_a64_post_has_add11_p(ir2))) {
          return ir2;
        } else {
          const auto bv2 = [&]() -> AlVal {
            if (al_truthy(al_head(hr))) {
              const auto sp3 = xa_be_a64_peep_split_blks_ex(
                ir2,
                int64_t{0},
                nullptr,
                nullptr,
                nullptr,
                int64_t{0},
                int64_t{0},
                int64_t{477630463},
                int64_t{477626369},
                tc_m,
                true,
                nullptr,
                AlMap{},
                nullptr
              );
              if (al_truthy(al_nth(int64_t{2}, sp3))) {
                return nullptr;
              } else {
                return al_list(
                  xa_air_list_to_vec(al_reverse(al_nth(int64_t{0}, sp3))),
                  al_nth(int64_t{1}, sp3),
                  xa_be_a64_peep_live_solve(
                    al_nth(int64_t{0}, sp3),
                    al_nth(int64_t{1}, sp3),
                    AlMap{},
                    int64_t{477626369},
                    tc_m,
                    int64_t{32}
                  )
                );
              }
            } else {
              return bvec;
            }
          }();
          if (al_is_null(bv2)) {
            return ir2;
          } else {
            const auto sr = xa_be_a64_post_share_idx11_walk(
              al_nth(int64_t{0}, bv2),
              int64_t{0},
              al_len(al_nth(int64_t{0}, bv2)),
              al_nth(int64_t{1}, bv2),
              al_nth(int64_t{2}, bv2),
              int64_t{477626369},
              nullptr,
              nullptr
            );
            if (al_truthy(al_head(sr))) {
              return al_tail(sr);
            } else {
              return ir2;
            }
          }
        }
      }
    }
  }
}

/// Backward-compatible wrapper around `xa-be-a64-peep-post-live-ex` with empty `flag-m`.
[[nodiscard]] AlVal xa_be_a64_peep_post_live(auto ir, auto ref_m) {
  return xa_be_a64_peep_post_live_ex(ir, ref_m, nullptr);
}

/// Save the 15 reentrant TC slots into `[x9 + (st-off - 288)]` for the shared `__xa_a64_tramp_tc_save` helper.
// local
[[nodiscard]] AlVal xa_be_a64_tramp_save_tc_x9(auto specs, auto acc) {
  if (al_is_null(specs)) {
    return al_cons(sexp(al_sym("ret")), acc);
  } else {
    const auto sp = al_head(specs);
    const auto tc_off = al_nth(int64_t{0}, sp);
    const auto rel = al_fx_sub(al_nth(int64_t{1}, sp), int64_t{288});
    const auto reset_val = al_nth(int64_t{2}, sp);
    const auto a1 = xa_be_a64_emit_load_off_onto(
      al_sym("x"),
      int64_t{16},
      int64_t{28},
      tc_off,
      int64_t{17},
      acc
    );
    const auto a2 = xa_be_a64_emit_store_off_onto(
      al_sym("x"),
      int64_t{16},
      int64_t{9},
      rel,
      int64_t{17},
      a1
    );
    const auto a3 = [&]() -> AlVal {
      if (al_is_null(reset_val)) {
        return a2;
      } else {
        return xa_be_a64_emit_store_off_onto(
          al_sym("x"),
          int64_t{16},
          int64_t{28},
          tc_off,
          int64_t{17},
          xa_be_a64_emit_imm64_onto(int64_t{16}, reset_val, a2)
        );
      }
    }();
    return xa_be_a64_tramp_save_tc_x9(al_tail(specs), a3);
  }
}

/// Restore the 15 reentrant TC slots from `[x9 + (st-off - 288)]` for the shared `__xa_a64_tramp_tc_rest` helper.
// local
[[nodiscard]] AlVal xa_be_a64_tramp_rest_tc_x9(auto specs, auto acc) {
  if (al_is_null(specs)) {
    return al_cons(sexp(al_sym("ret")), acc);
  } else {
    const auto sp = al_head(specs);
    const auto tc_off = al_nth(int64_t{0}, sp);
    const auto rel = al_fx_sub(al_nth(int64_t{1}, sp), int64_t{288});
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_load_off_onto(
      al_sym("x"),
      int64_t{16},
      int64_t{9},
      rel,
      int64_t{17},
      _x_th_1
    );
    [[maybe_unused]] const auto _x_th_3 = xa_be_a64_emit_store_off_onto(
      al_sym("x"),
      int64_t{16},
      int64_t{28},
      tc_off,
      int64_t{17},
      _x_th_2
    );
    return xa_be_a64_tramp_rest_tc_x9(al_tail(specs), _x_th_3);
  }
}

/// Emit once-per-object shared AArch64 export-c TC save/restore helpers (`x9 = sp + base + 288`).
[[nodiscard]] AlVal xa_be_a64_tramp_shared_helpers() {
  const auto specs = xa_be_a64_tramp_tc_specs();
  [[maybe_unused]] const auto _x_th_1 = xa_be_a64_tramp_save_tc_x9(specs, sexp(sexp(al_sym("lbl"), "__xa_a64_tramp_tc_save")));
  [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("lbl"), "__xa_a64_tramp_tc_rest"), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_be_a64_tramp_rest_tc_x9(specs, _x_th_2);
  return al_reverse(_x_th_3);
}

/// Emit inline or outlined AArch64 15-slot TC save onto `acc`.
[[nodiscard]] AlVal xa_be_a64_tramp_save_tc_opt(auto tc_specs, auto base, auto out_p, auto acc) {
  if (al_truthy(out_p)) {
    return al_cons(sexp(al_sym("bl"), "__xa_a64_tramp_tc_save"), xa_be_a64_emit_add_off_onto(
      int64_t{9},
      int64_t{31},
      al_fx_add(base, int64_t{288}),
      int64_t{17},
      acc
    ));
  } else {
    return xa_be_a64_tramp_save_tc_loop(tc_specs, base, acc);
  }
}

/// Emit inline or outlined AArch64 15-slot TC restore onto `acc`.
[[nodiscard]] AlVal xa_be_a64_tramp_rest_tc_opt(auto tc_specs, auto base, auto out_p, auto acc) {
  if (al_truthy(out_p)) {
    return al_cons(sexp(al_sym("bl"), "__xa_a64_tramp_tc_rest"), xa_be_a64_emit_add_off_onto(
      int64_t{9},
      int64_t{31},
      al_fx_add(base, int64_t{288}),
      int64_t{17},
      acc
    ));
  } else {
    return xa_be_a64_tramp_restore_tc_loop(tc_specs, base, acc);
  }
}

