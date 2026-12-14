// [Alien pure view (cpp) | 186 fns, 0 structs | 0 effectful]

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
template <typename T> inline double al_f64(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (std::is_arithmetic_v<D> && !std::is_same_v<D, bool>) return static_cast<double>(x);
  else if constexpr (std::is_same_v<D, AlVal>) return static_cast<double>(x);
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() ? al_f64(*x) : 0.0;
  else { (void)x; return 0.0; }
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
inline std::vector<int64_t> al_i64_vec_make(int64_t n, int64_t v) { return std::vector<int64_t>(static_cast<std::size_t>(n > 0 ? n : 0), v); }
template <typename C, typename I, typename V> inline C al_vec_set(C c, const I& idx, const V& v) {
  if constexpr (requires { c.size(); c[std::size_t{0}]; typename C::value_type; }) {
    using E = typename C::value_type;
    const int64_t k = al_int(idx);
    if (k >= 0 && k < static_cast<int64_t>(c.size())) {
      if constexpr (std::is_integral_v<E> && !std::is_same_v<E, bool>) c[static_cast<std::size_t>(k)] = static_cast<E>(al_int(v));
      else if constexpr (std::is_floating_point_v<E>) c[static_cast<std::size_t>(k)] = static_cast<E>(al_f64(v));
      else c[static_cast<std::size_t>(k)] = static_cast<E>(v);
    }
  } else { (void)idx; (void)v; }
  return c;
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
template <typename M, typename K> inline auto al_del(const M& m, const K& k) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {
    DM r = m; r.erase(static_cast<typename DM::key_type>(k)); return r;
  } else if constexpr (std::is_same_v<DM, AlVal>) {
    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_del(*mp, k);
    return AlMap{};
  } else { (void)m; (void)k; return AlMap{}; }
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
inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {
  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;
  const auto pos = s.find(pat, static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}

[[nodiscard]] AlVal xa_be_x64_ddb_bfs(auto blks, auto nb, auto l2b, auto work, AlMap reach);
[[nodiscard]] AlVal xa_be_x64_ddb_bfs_ins(auto rev_ins, auto ft_p, auto ft_id, auto blks, auto nb, auto l2b, auto work, AlMap reach);
[[nodiscard]] AlVal xa_be_x64_dss_map_succs(auto lbls, auto lbl_m, auto acc);
[[nodiscard]] AlVal xa_be_x64_dss_any_dead_p(auto xs, auto gc_floor, auto safe_slot_min, auto used_m);
[[nodiscard]] AlVal xa_be_x64_list_longer_p(auto xs, auto n);
[[nodiscard]] AlVal xa_be_x64_ret_body(auto xs, auto k, auto acc);
[[nodiscard]] AlVal xa_be_x64_fcs_match_saves(auto xs, auto seen, auto saves, auto acc);
[[nodiscard]] AlVal xa_be_x64_fcs_find_cs(auto ks, auto cs_m, auto orig);
[[nodiscard]] AlVal xa_be_x64_fcs_prune_dup(auto ks, auto dup_m, auto wmask, auto acc);
[[nodiscard]] AlVal xa_be_x64_pp_const_ret_p(auto r, auto xs, int64_t fuel, auto single_ret_p);
[[nodiscard]] AlVal xa_be_x64_pp_first_ow_p(auto a, auto xs, int64_t fuel);
[[nodiscard]] AlVal xa_be_x64_lv_mark_bad_loop(auto cur, auto hi, auto bad_m);
[[nodiscard]] AlVal xa_be_x64_lv_ls_filter(auto ks, auto bad_m, auto acc);
[[nodiscard]] AlVal xa_be_x64_lr_gpr_p(auto r);

/// Extract a 1..4-instruction straight-line stub body followed by `(7 tgt)`, returning `(cons body tgt)` or nil.
[[nodiscard]] AlVal xa_be_x64_stub_body(auto xs, auto k, auto acc) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((op == int64_t{7}) && (k > int64_t{0})) {
      return al_cons(al_reverse(acc), al_nth(int64_t{1}, ins));
    } else if ((k >= int64_t{4}) ||
      (op == int64_t{0}) ||
      (op == int64_t{5}) ||
      (op == int64_t{6}) ||
      (op == int64_t{7}) ||
      (op == int64_t{8}) ||
      (op == int64_t{9}) ||
      (op == int64_t{21}) ||
      (op == int64_t{51}) ||
      (op == int64_t{191}) ||
      (op == int64_t{267}) ||
      (op == int64_t{59}) ||
      (op == int64_t{60}) ||
      (op == int64_t{75}) ||
      (op == int64_t{186})) {
      return nullptr;
    } else {
      return xa_be_x64_stub_body(al_tail(xs), al_fx_add(k, int64_t{1}), al_cons(ins, acc));
    }
  }
}

/// Find possible hoistable stubs before allocating the full reference and fallthrough tables.
/// A stub must follow a terminator, cannot alias the next label, and ends in a local direct jump.
// local
[[nodiscard]] AlVal xa_be_x64_stub_candidates(auto xs, auto prev_term, auto keep_lbl, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto rest = al_tail(xs);
    const auto op = al_head(ins);
    const auto xar_case_k = op;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{0}:
        {
          const auto l = al_head(al_tail(ins));
          const auto sb = [&]() -> AlVal {
            if (al_truthy(prev_term) &&
              al_truthy(xa_be_x64_peep_local_lbl_p(l)) &&
              (!(al_equal(l, keep_lbl)))) {
              return xa_be_x64_stub_body(rest, int64_t{0}, nullptr);
            } else {
              return nullptr;
            }
          }();
          const auto dst = al_if(al_truthy(sb), [&]() { return al_tail(sb); }, [&]() { return nullptr; });
          return xa_be_x64_stub_candidates(
            rest,
            nullptr,
            keep_lbl,
            [&]() -> AlVal {
              if (al_truthy(sb) &&
                al_truthy(xa_be_x64_peep_local_lbl_p(dst)) &&
                (!(al_equal(l, dst))) &&
                (!(al_equal(dst, keep_lbl)))) {
                return al_cons(al_cons(l, sb), acc);
              } else {
                return acc;
              }
            }()
          );
        }
        case int64_t{7}:
        case int64_t{8}:
        case int64_t{21}:
        case int64_t{60}:
        {
          return xa_be_x64_stub_candidates(rest, true, keep_lbl, acc);
        }
        default: break;
      }
    }
    return xa_be_x64_stub_candidates(rest, nullptr, keep_lbl, acc);
  }
}

/// Select stubs with one destination predecessor and neither fallthrough nor address-taken aliases.
/// Process them in source order so conflicting candidates keep the original winner.
// local
[[nodiscard]] AlVal xa_be_x64_stub_collect(auto cands, auto ref_cnt, auto fall_m, auto bad_m, auto drop_m, auto redir_m, auto splice_m, auto used_m) {
  if (al_is_null(cands)) {
    return al_list(drop_m, redir_m, splice_m);
  } else {
    const auto entry = al_head(cands);
    const auto ls = al_head(entry);
    const auto sb = al_tail(entry);
    const auto lt = al_tail(sb);
    const auto sc = al_get(ref_cnt, ls);
    if ((!al_is_null(sc)) &&
      (sc >= int64_t{1}) &&
      al_equal(al_get(ref_cnt, lt), int64_t{1}) &&
      (!(al_has(fall_m, ls))) &&
      (!(al_has(bad_m, ls))) &&
      (!(al_has(used_m, ls))) &&
      (!(al_has(fall_m, lt))) &&
      (!(al_has(bad_m, lt))) &&
      (!(al_has(used_m, lt)))) {
      return xa_be_x64_stub_collect(
        al_tail(cands),
        ref_cnt,
        fall_m,
        bad_m,
        al_put(drop_m, ls, true),
        al_put(redir_m, ls, lt),
        al_put(splice_m, lt, al_head(sb)),
        al_put(al_put(used_m, ls, true), lt, true)
      );
    } else {
      return xa_be_x64_stub_collect(
        al_tail(cands),
        ref_cnt,
        fall_m,
        bad_m,
        drop_m,
        redir_m,
        splice_m,
        used_m
      );
    }
  }
}

/// Skip a dropped stub's instructions up through its terminating `(7 tgt)`.
[[nodiscard]] AlVal xa_be_x64_stub_skip(auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_head(al_head(xs)) == int64_t{7}) {
    return al_tail(xs);
  } else {
    return xa_be_x64_stub_skip(al_tail(xs));
  }
}

/// Apply single-predecessor stub hoisting: drop hoisted stubs, redirect branches to `L_tgt`, and splice body at `L_tgt`.
[[nodiscard]] AlVal xa_be_x64_stub_rewrite(auto xs, auto drop_m, auto redir_m, auto splice_m, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((op == int64_t{0}) && al_has(drop_m, al_nth(int64_t{1}, ins))) {
      return xa_be_x64_stub_rewrite(xa_be_x64_stub_skip(al_tail(xs)), drop_m, redir_m, splice_m, acc);
    } else if ((op == int64_t{0}) && al_has(splice_m, al_nth(int64_t{1}, ins))) {
      return xa_be_x64_stub_rewrite(
        al_tail(xs),
        drop_m,
        redir_m,
        splice_m,
        xa_rev_prepend(al_get(splice_m, al_nth(int64_t{1}, ins)), al_cons(ins, acc))
      );
    } else if (((op == int64_t{5}) || (op == int64_t{6})) && al_has(redir_m, al_nth(int64_t{2}, ins))) {
      return xa_be_x64_stub_rewrite(
        al_tail(xs),
        drop_m,
        redir_m,
        splice_m,
        al_cons(al_list(op, al_nth(int64_t{1}, ins), al_get(redir_m, al_nth(int64_t{2}, ins))), acc)
      );
    } else if (((op == int64_t{7}) || (op == int64_t{8})) && al_has(redir_m, al_nth(int64_t{1}, ins))) {
      return xa_be_x64_stub_rewrite(
        al_tail(xs),
        drop_m,
        redir_m,
        splice_m,
        al_cons(al_list(op, al_get(redir_m, al_nth(int64_t{1}, ins))), acc)
      );
    } else {
      return xa_be_x64_stub_rewrite(al_tail(xs), drop_m, redir_m, splice_m, al_cons(ins, acc));
    }
  }
}

/// Collect branch/address references and the only label shapes that may need CFG cleanup.
/// Keep candidate trampolines until all RIP-relative references are known, including forward ones.
// local
[[nodiscard]] AlVal xa_be_x64_ddb_index(auto xs, auto after_term, auto all_m, auto addr_m, auto dead, auto tramps) {
  if (al_is_null(xs)) {
    return al_list(all_m, addr_m, dead, tramps);
  } else {
    const auto ins = al_head(xs);
    const auto rest = al_tail(xs);
    const auto op = al_head(ins);
    const auto xar_case_k = op;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{0}:
        {
          const auto l = al_nth(int64_t{1}, ins);
          if (al_truthy(xa_be_x64_peep_local_lbl_p(l))) {
            const auto next = al_if(al_is_null(rest), [&]() { return nullptr; }, [&]() { return al_head(rest); });
            const auto dst = al_if((al_is_pair(next) && (al_head(next) == int64_t{7})), [&]() { return al_nth(int64_t{1}, next); }, [&]() { return nullptr; });
            return xa_be_x64_ddb_index(
              rest,
              after_term,
              all_m,
              addr_m,
              al_if((al_truthy(after_term) && (!(al_has(all_m, l)))), [&]() { return al_cons(l, dead); }, [&]() { return dead; }),
              al_if(((!al_is_null(dst)) && al_truthy(xa_be_x64_peep_local_lbl_p(dst)) && (!(al_equal(l, dst)))), [&]() { return al_put(tramps, l, dst); }, [&]() { return tramps; })
            );
          } else {
            return xa_be_x64_ddb_index(rest, nullptr, all_m, addr_m, dead, tramps);
          }
        }
        case int64_t{5}:
        case int64_t{6}:
        case int64_t{7}:
        case int64_t{8}:
        case int64_t{15}:
        case int64_t{16}:
        case int64_t{17}:
        case int64_t{47}:
        {
          const auto l = al_if(((op == int64_t{5}) || (op == int64_t{6}) || (op == int64_t{15}) || (op == int64_t{16})), [&]() { return al_nth(int64_t{2}, ins); }, [&]() { return al_nth(int64_t{1}, ins); });
          const auto loc_p = xa_be_x64_peep_local_lbl_p(l);
          const auto all1 = al_if((al_truthy(loc_p) && (!(al_has(all_m, l)))), [&]() { return al_put(all_m, l, true); }, [&]() { return all_m; });
          const auto addr1 = [&]() -> AlVal {
            if (al_truthy(loc_p) &&
              ((op == int64_t{15}) || (op == int64_t{16}) || (op == int64_t{17}) || (op == int64_t{47})) &&
              (!(al_has(addr_m, l)))) {
              return al_put(addr_m, l, true);
            } else {
              return addr_m;
            }
          }();
          const auto dead1 = [&]() -> AlVal {
            if (al_truthy(after_term) &&
              (al_is_null(dead) || (!(al_eq(al_head(dead), al_sym("unlabeled-dead")))))) {
              return al_cons(al_sym("unlabeled-dead"), dead);
            } else {
              return dead;
            }
          }();
          return xa_be_x64_ddb_index(
            rest,
            ((op == int64_t{7}) || (op == int64_t{8})),
            all1,
            addr1,
            dead1,
            tramps
          );
        }
        case int64_t{21}:
        case int64_t{60}:
        case int64_t{75}:
        {
          return xa_be_x64_ddb_index(
            rest,
            true,
            all_m,
            addr_m,
            [&]() -> AlVal {
              if (al_truthy(after_term) &&
                (al_is_null(dead) || (!(al_eq(al_head(dead), al_sym("unlabeled-dead")))))) {
                return al_cons(al_sym("unlabeled-dead"), dead);
              } else {
                return dead;
              }
            }(),
            tramps
          );
        }
        case int64_t{51}:
        case int64_t{191}:
        case int64_t{267}:
        {
          return xa_be_x64_ddb_index(rest, after_term, all_m, addr_m, dead, tramps);
        }
        default: break;
      }
    }
    return xa_be_x64_ddb_index(
      rest,
      nullptr,
      all_m,
      addr_m,
      [&]() -> AlVal {
        if (al_truthy(after_term) &&
          (al_is_null(dead) || (!(al_eq(al_head(dead), al_sym("unlabeled-dead")))))) {
          return al_cons(al_sym("unlabeled-dead"), dead);
        } else {
          return dead;
        }
      }(),
      tramps
    );
  }
}

/// xa-be-x64-ddb-index with each referenced fixnum label of `lo..hi` marked in slot `l - lo` of `sb` (filled in place)
/// instead of `all-m`, which keeps every other referenced label; returns `(list all-m addr-m dead tramps sb)`.
// local
// !unique: sb: !i64-vec
[[nodiscard]] AlVal xa_be_x64_ddb_index_bs(auto xs, auto after_term, auto all_m, std::vector<int64_t> sb, int64_t lo, int64_t hi, auto addr_m, auto dead, auto tramps) {
  if (al_is_null(xs)) {
    return al_list(all_m, addr_m, dead, tramps, sb);
  } else {
    const auto ins = al_head(xs);
    const auto rest = al_tail(xs);
    const auto op = al_head(ins);
    const auto xar_case_k = op;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{0}:
        {
          const auto l = al_nth(int64_t{1}, ins);
          if (al_truthy(xa_be_x64_peep_local_lbl_p(l))) {
            const auto next = al_if(al_is_null(rest), [&]() { return nullptr; }, [&]() { return al_head(rest); });
            const auto dst = al_if((al_is_pair(next) && (al_head(next) == int64_t{7})), [&]() { return al_nth(int64_t{1}, next); }, [&]() { return nullptr; });
            const auto dead1 = [&]() -> AlVal {
              if (al_truthy(after_term) &&
                (!(al_truthy(((al_is_int(l) && (l >= lo) && (l <= hi)) ? (al_vec_ref(sb, al_fx_sub(l, lo)) == int64_t{1}) : al_has(all_m, l)))))) {
                return al_cons(l, dead);
              } else {
                return dead;
              }
            }();
            return xa_be_x64_ddb_index_bs(
              rest,
              after_term,
              all_m,
              sb,
              lo,
              hi,
              addr_m,
              dead1,
              al_if(((!al_is_null(dst)) && al_truthy(xa_be_x64_peep_local_lbl_p(dst)) && (!(al_equal(l, dst)))), [&]() { return al_put(tramps, l, dst); }, [&]() { return tramps; })
            );
          } else {
            return xa_be_x64_ddb_index_bs(rest, nullptr, all_m, sb, lo, hi, addr_m, dead, tramps);
          }
        }
        case int64_t{5}:
        case int64_t{6}:
        case int64_t{7}:
        case int64_t{8}:
        case int64_t{15}:
        case int64_t{16}:
        case int64_t{17}:
        case int64_t{47}:
        {
          const auto l = al_if(((op == int64_t{5}) || (op == int64_t{6}) || (op == int64_t{15}) || (op == int64_t{16})), [&]() { return al_nth(int64_t{2}, ins); }, [&]() { return al_nth(int64_t{1}, ins); });
          const auto term_p = ((op == int64_t{7}) || (op == int64_t{8}));
          const auto dead1 = [&]() -> AlVal {
            if (al_truthy(after_term) &&
              (al_is_null(dead) || (!(al_eq(al_head(dead), al_sym("unlabeled-dead")))))) {
              return al_cons(al_sym("unlabeled-dead"), dead);
            } else {
              return dead;
            }
          }();
          const auto addr_m1 = [&]() -> AlVal {
            if ((op == int64_t{15}) || (op == int64_t{16}) || (op == int64_t{17}) || (op == int64_t{47})) {
              if (al_truthy(xa_be_x64_peep_local_lbl_p(l)) && (!(al_has(addr_m, l)))) {
                return al_put(addr_m, l, true);
              } else {
                return addr_m;
              }
            } else {
              return addr_m;
            }
          }();
          if (al_is_int(l) && (l >= lo) && (l <= hi)) {
            return xa_be_x64_ddb_index_bs(
              rest,
              term_p,
              all_m,
              al_vec_set(sb, al_fx_sub(l, lo), int64_t{1}),
              lo,
              hi,
              addr_m1,
              dead1,
              tramps
            );
          } else {
            return xa_be_x64_ddb_index_bs(
              rest,
              term_p,
              al_if((al_truthy(xa_be_x64_peep_local_lbl_p(l)) && (!(al_has(all_m, l)))), [&]() { return al_put(all_m, l, true); }, [&]() { return all_m; }),
              sb,
              lo,
              hi,
              addr_m1,
              dead1,
              tramps
            );
          }
        }
        case int64_t{21}:
        case int64_t{60}:
        case int64_t{75}:
        {
          return xa_be_x64_ddb_index_bs(
            rest,
            true,
            all_m,
            sb,
            lo,
            hi,
            addr_m,
            [&]() -> AlVal {
              if (al_truthy(after_term) &&
                (al_is_null(dead) || (!(al_eq(al_head(dead), al_sym("unlabeled-dead")))))) {
                return al_cons(al_sym("unlabeled-dead"), dead);
              } else {
                return dead;
              }
            }(),
            tramps
          );
        }
        case int64_t{51}:
        case int64_t{191}:
        case int64_t{267}:
        {
          return xa_be_x64_ddb_index_bs(rest, after_term, all_m, sb, lo, hi, addr_m, dead, tramps);
        }
        default: break;
      }
    }
    return xa_be_x64_ddb_index_bs(
      rest,
      nullptr,
      all_m,
      sb,
      lo,
      hi,
      addr_m,
      [&]() -> AlVal {
        if (al_truthy(after_term) &&
          (al_is_null(dead) || (!(al_eq(al_head(dead), al_sym("unlabeled-dead")))))) {
          return al_cons(al_sym("unlabeled-dead"), dead);
        } else {
          return dead;
        }
      }(),
      tramps
    );
  }
}

/// Marks the fixnum labels of `ks` within `lo..hi` in `sb` (the jump-table seed labels of xa-be-x64-ddb-index-bs).
// local
// !unique: sb: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> xa_be_x64_ddb_seed_bits(auto ks, std::vector<int64_t> sb, int64_t lo, int64_t hi) {
  if (al_is_null(ks)) {
    return sb;
  } else if (al_truthy([&]() -> AlVal {
    const auto k = al_head(ks);
    return (al_is_int(k) && (k >= lo) && (k <= hi));
  }())) {
    return xa_be_x64_ddb_seed_bits(
      al_tail(ks),
      al_vec_set(sb, al_fx_sub(al_head(ks), lo), int64_t{1}),
      lo,
      hi
    );
  } else {
    return xa_be_x64_ddb_seed_bits(al_tail(ks), sb, lo, hi);
  }
}

/// Check none of `candidates` occur in the referenced set of xa-be-x64-ddb-index-bs (`sb` for `lo..hi`, else `refs`).
[[nodiscard]] AlVal xa_be_x64_ddb_unreferenced_bs_p(auto candidates, auto refs, auto sb, auto lo, auto hi) {
  if (al_is_null(candidates)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto c = al_head(candidates);
    return (!(al_truthy(((al_is_int(c) && (c >= lo) && (c <= hi)) ? (al_vec_ref(sb, al_fx_sub(c, lo)) == int64_t{1}) : al_has(refs, c)))));
  }())) {
    return true;
  } else {
    return xa_be_x64_ddb_unreferenced_bs_p(al_tail(candidates), refs, sb, lo, hi);
  }
}

/// True if any label in `lbls` is non-local or present in `root-m` (jump-table target or address-taken handler).
[[nodiscard]] AlVal xa_be_x64_ddb_root_lbls_p(auto lbls, auto root_m) {
  if (al_is_null(lbls)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto l = al_nth(int64_t{1}, al_head(lbls));
    return ((!al_truthy(xa_be_x64_peep_local_lbl_p(l))) || al_has(root_m, l));
  }())) {
    return true;
  } else {
    return xa_be_x64_ddb_root_lbls_p(al_tail(lbls), root_m);
  }
}

/// Seed BFS worklist and reachable `!map` with entry block 0 plus all non-local/data-ref/address-taken root blocks,
/// then run `xa-be-x64-ddb-bfs` directly to keep `reach` uniquely owned (`!map`).
// !unique: reach: !map
[[nodiscard]] AlVal xa_be_x64_ddb_seed(auto blks, auto i, auto nb, auto root_m, auto l2b, auto work, AlMap reach) {
  if (i >= nb) {
    return xa_be_x64_ddb_bfs(blks, nb, l2b, work, reach);
  } else if ((i == int64_t{0}) ||
    al_truthy(xa_be_x64_ddb_root_lbls_p(al_at_c<1>(al_vec_ref(blks, i)), root_m))) {
    return xa_be_x64_ddb_seed(
      blks,
      al_fx_add(i, int64_t{1}),
      nb,
      root_m,
      l2b,
      al_cons(i, work),
      al_put(reach, i, true)
    );
  } else {
    return xa_be_x64_ddb_seed(blks, al_fx_add(i, int64_t{1}), nb, root_m, l2b, work, reach);
  }
}

/// Iterative BFS over local CFG edges computing the exact `!map` of reachable block ids.
// !unique: reach: !map
[[nodiscard]] AlVal xa_be_x64_ddb_bfs(auto blks, auto nb, auto l2b, auto work, AlMap reach) {
  if (al_is_null(work)) {
    return reach;
  } else {
    const auto bid = al_head(work);
    const auto b = al_vec_ref(blks, bid);
    return xa_be_x64_ddb_bfs_ins(
      al_at_c<2>(b),
      al_at_c<3>(b),
      al_fx_add(bid, int64_t{1}),
      blks,
      nb,
      l2b,
      al_tail(work),
      reach
    );
  }
}

/// Walks one block's reversed instructions pushing unseen local branch/jump targets onto BFS `work` and `!map` `reach`.
// local
// !unique: reach: !map
[[nodiscard]] AlVal xa_be_x64_ddb_bfs_ins(auto rev_ins, auto ft_p, auto ft_id, auto blks, auto nb, auto l2b, auto work, AlMap reach) {
  if (al_is_null(rev_ins)) {
    if (al_truthy(ft_p) && (ft_id < nb) && (!(al_has(reach, ft_id)))) {
      return xa_be_x64_ddb_bfs(blks, nb, l2b, al_cons(ft_id, work), al_put(reach, ft_id, true));
    } else {
      return xa_be_x64_ddb_bfs(blks, nb, l2b, work, reach);
    }
  } else {
    const auto ins = al_head(rev_ins);
    const auto op = al_head(ins);
    const auto tgt = [&]() -> AlVal {
      if ((op == int64_t{5}) || (op == int64_t{6})) {
        return al_nth(int64_t{2}, ins);
      } else if ((op == int64_t{7}) || (op == int64_t{8})) {
        return al_nth(int64_t{1}, ins);
      } else {
        return nullptr;
      }
    }();
    const auto tbid = al_if(al_is_null(tgt), [&]() { return nullptr; }, [&]() { return al_get(l2b, tgt); });
    if ((!al_is_null(tbid)) && (!(al_has(reach, tbid)))) {
      return xa_be_x64_ddb_bfs_ins(
        al_tail(rev_ins),
        ft_p,
        ft_id,
        blks,
        nb,
        l2b,
        al_cons(tbid, work),
        al_put(reach, tbid, true)
      );
    } else {
      return xa_be_x64_ddb_bfs_ins(al_tail(rev_ins), ft_p, ft_id, blks, nb, l2b, work, reach);
    }
  }
}

/// Emit reachable blocks back into a flat x86-64 IR list, keeping any bare `(51)` alignment directive
/// that `lv-split` separated immediately before a reachable block header.
[[nodiscard]] AlVal xa_be_x64_ddb_emit(auto blks, auto i, auto nb, auto reach, auto acc) {
  if (i >= nb) {
    return al_reverse(acc);
  } else if (al_has(reach, i)) {
    const auto b = al_vec_ref(blks, i);
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = xa_rev_prepend(al_at_c<1>(b), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_rev_prepend(al_reverse(al_at_c<2>(b)), _x_th_2);
    return xa_be_x64_ddb_emit(blks, al_fx_add(i, int64_t{1}), nb, reach, _x_th_3);
  } else if ((al_fx_add(i, int64_t{1}) < nb) &&
    al_has(reach, al_fx_add(i, int64_t{1})) &&
    al_truthy([&]() -> AlVal {
      const auto b = al_vec_ref(blks, i);
      return (al_is_null(al_at_c<1>(b)) &&
        (al_equal(al_at_c<2>(b), sexp(sexp(int64_t{51}))) ||
          al_equal(al_at_c<2>(b), sexp(sexp(int64_t{191}))) ||
          al_equal(al_at_c<2>(b), sexp(sexp(int64_t{267})))));
    }())) {
    return xa_be_x64_ddb_emit(
      blks,
      al_fx_add(i, int64_t{1}),
      nb,
      reach,
      al_cons(al_head(al_at_c<2>(al_vec_ref(blks, i))), acc)
    );
  } else {
    return xa_be_x64_ddb_emit(blks, al_fx_add(i, int64_t{1}), nb, reach, acc);
  }
}

/// Exclude address-taken trampoline labels and caller-supplied roots from threading.
// local
[[nodiscard]] AlVal xa_be_x64_ddb_prune_tramps(auto labels, auto root_m, auto tramps) {
  if (al_is_null(labels)) {
    return tramps;
  } else {
    const auto l = al_head(labels);
    return xa_be_x64_ddb_prune_tramps(
      al_tail(labels),
      root_m,
      al_if(al_has(root_m, l), [&]() { return al_del(tramps, l); }, [&]() { return tramps; })
    );
  }
}

/// Resolve local trampoline chain `L -> tramp-m[L] -> ...` with bounded fuel (safe on cycles).
[[nodiscard]] AlVal xa_be_x64_ddb_resolve(auto lbl, auto tramp_m, auto fuel) {
  if ((fuel <= int64_t{0}) || (!(al_has(tramp_m, lbl)))) {
    return lbl;
  } else {
    const auto nxt = al_get(tramp_m, lbl);
    if (al_equal(nxt, lbl)) {
      return lbl;
    } else {
      return xa_be_x64_ddb_resolve(nxt, tramp_m, al_fx_sub(fuel, int64_t{1}));
    }
  }
}

/// Rewrite `(5/6 cc L)` and `(7/8 L)` through `tramp-m`, returning `(cons rewritten-ir changed-p)`.
[[nodiscard]] AlVal xa_be_x64_ddb_apply_tramps(auto xs, auto tramp_m, auto chg, auto acc) {
  if (al_is_null(xs)) {
    return al_cons(al_reverse(acc), chg);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (((op == int64_t{5}) || (op == int64_t{6})) && al_has(tramp_m, al_nth(int64_t{2}, ins))) {
      const auto nt = xa_be_x64_ddb_resolve(al_nth(int64_t{2}, ins), tramp_m, int64_t{8});
      if (al_equal(nt, al_nth(int64_t{2}, ins))) {
        return xa_be_x64_ddb_apply_tramps(al_tail(xs), tramp_m, chg, al_cons(ins, acc));
      } else {
        return xa_be_x64_ddb_apply_tramps(
          al_tail(xs),
          tramp_m,
          true,
          al_cons(al_list(op, al_nth(int64_t{1}, ins), nt), acc)
        );
      }
    } else if (((op == int64_t{7}) || (op == int64_t{8})) && al_has(tramp_m, al_nth(int64_t{1}, ins))) {
      const auto nt = xa_be_x64_ddb_resolve(al_nth(int64_t{1}, ins), tramp_m, int64_t{8});
      if (al_equal(nt, al_nth(int64_t{1}, ins))) {
        return xa_be_x64_ddb_apply_tramps(al_tail(xs), tramp_m, chg, al_cons(ins, acc));
      } else {
        return xa_be_x64_ddb_apply_tramps(al_tail(xs), tramp_m, true, al_cons(al_list(op, nt), acc));
      }
    } else {
      return xa_be_x64_ddb_apply_tramps(al_tail(xs), tramp_m, chg, al_cons(ins, acc));
    }
  }
}

/// Thread empty local trampolines and remove unreachable local basic blocks (such as 0-indegree trampolines or dead
/// exits left after branch folding, jump threading, shrink-wrapping, or external-tailcall rewrites) so ACR CFG
/// verification sees no orphan roots and `xa-peephole-o2` leaves no dead trampoline blocks behind.
[[nodiscard]] AlVal xa_be_x64_drop_dead_blks(auto ir, auto ref0) {
  if (al_is_null(ir)) {
    return ir;
  } else {
    const auto r0 = al_if(al_is_null(ref0), [&]() { return AlMap{}; }, [&]() { return ref0; });
    const auto rg = xa_be_x64_peep_def_lbl_span(ir, int64_t{0}, int64_t{0}, nullptr);
    const auto bs_p = ((!al_is_null(rg)) && (al_fx_sub(al_tail(rg), al_head(rg)) <= int64_t{65535}));
    const auto lo = al_if(al_truthy(bs_p), [&]() { return al_head(rg); }, [&]() { return int64_t{0}; });
    const auto hi = al_if(al_truthy(bs_p), [&]() { return al_tail(rg); }, [&]() { return int64_t{-1}; });
    const auto idx = [&]() -> AlVal {
      if (al_truthy(bs_p)) {
        return xa_be_x64_ddb_index_bs(
          ir,
          nullptr,
          r0,
          xa_be_x64_ddb_seed_bits(
            al_if((al_len(r0) == int64_t{0}), [&]() { return nullptr; }, [&]() { return al_map_keys(r0); }),
            al_i64_vec_make(al_fx_add(al_fx_sub(hi, lo), int64_t{1}), int64_t{0}),
            lo,
            hi
          ),
          lo,
          hi,
          r0,
          nullptr,
          AlMap{}
        );
      } else {
        return xa_be_x64_ddb_index(ir, nullptr, r0, r0, nullptr, AlMap{});
      }
    }();
    const auto tm0 = al_nth(int64_t{3}, idx);
    const auto tm = al_if((al_len(tm0) == int64_t{0}), [&]() { return tm0; }, [&]() { return xa_be_x64_ddb_prune_tramps(al_map_keys(tm0), al_nth(int64_t{1}, idx), tm0); });
    const auto tr = al_if((al_len(tm) == int64_t{0}), [&]() { return al_cons(ir, nullptr); }, [&]() { return xa_be_x64_ddb_apply_tramps(ir, tm, nullptr, nullptr); });
    const auto ir1 = al_head(tr);
    if (!(al_truthy(al_tail(tr)) ||
      al_truthy([&]() -> AlVal {
        if (al_truthy(bs_p)) {
          return xa_be_x64_ddb_unreferenced_bs_p(
            al_nth(int64_t{2}, idx),
            al_nth(int64_t{0}, idx),
            al_nth(int64_t{4}, idx),
            lo,
            hi
          );
        } else {
          return xa_air_r2u_has_ext_p(al_nth(int64_t{2}, idx), al_nth(int64_t{0}, idx));
        }
      }()))) {
      return ir1;
    } else {
      const auto sp = xa_be_x64_lv_split(
        ir1,
        nullptr,
        nullptr,
        int64_t{0},
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        AlMap{}
      );
      const auto blks_raw = al_nth(int64_t{0}, sp);
      const auto l2b = al_nth(int64_t{1}, sp);
      if (al_is_null(blks_raw)) {
        return ir1;
      } else {
        const auto blks = xa_air_list_to_vec(blks_raw);
        const auto nb = al_len(blks);
        const auto reach = xa_be_x64_ddb_seed(blks, int64_t{0}, nb, al_nth(int64_t{1}, idx), l2b, nullptr, {});
        if (al_len(reach) == nb) {
          return ir1;
        } else {
          return xa_be_x64_ddb_emit(blks, int64_t{0}, nb, reach, nullptr);
        }
      }
    }
  }
}

/// Hoist single-predecessor cold edge stubs into their unique target blocks and collapse exposed fallthrough branches.
[[nodiscard]] AlVal xa_be_x64_post_lv_br_clean(auto ir, auto ref0, auto cold_first, [[maybe_unused]] auto counted_p) {
  const auto keep_lbl = al_if((al_is_pair(cold_first) && (al_head(cold_first) == int64_t{0})), [&]() { return al_nth(int64_t{1}, cold_first); }, [&]() { return nullptr; });
  const auto bc1 = xa_be_x64_br_clean(ir);
  const auto ir1 = al_head(bc1);
  const auto cands = al_if(al_truthy(al_tail(bc1)), [&]() { return xa_be_x64_stub_candidates(ir1, nullptr, keep_lbl, nullptr); }, [&]() { return nullptr; });
  const auto ir2 = [&]() -> AlVal {
    if (al_is_null(cands)) {
      return ir1;
    } else {
      const auto sc = xa_be_x64_stub_scan(ir1, nullptr, AlMap{}, AlMap{}, ref0);
      const auto col = xa_be_x64_stub_collect(
        cands,
        al_nth(int64_t{0}, sc),
        al_nth(int64_t{1}, sc),
        al_nth(int64_t{2}, sc),
        AlMap{},
        AlMap{},
        AlMap{},
        AlMap{}
      );
      if (al_len(al_nth(int64_t{0}, col)) == int64_t{0}) {
        return ir1;
      } else {
        return al_head(xa_be_x64_br_clean(
          xa_be_x64_stub_rewrite(
            ir1,
            al_nth(int64_t{0}, col),
            al_nth(int64_t{1}, col),
            al_nth(int64_t{2}, col),
            nullptr
          )
        ));
      }
    }
  }();
  return xa_be_x64_drop_dead_blks(
    ir2,
    al_if(al_is_null(keep_lbl), [&]() { return ref0; }, [&]() { return al_put(al_if(al_is_null(ref0), [&]() { return AlMap{}; }, [&]() { return ref0; }), keep_lbl, true); })
  );
}

/// Mark an 8-byte aligned range `[off .. off + n - 8]` in `used-m` for dead stack-slot store analysis.
[[nodiscard]] AlVal xa_be_x64_dss_mark_span(auto off, auto n, auto used_m) {
  if (n <= int64_t{0}) {
    return used_m;
  } else {
    return xa_be_x64_dss_mark_span(
      al_fx_add(off, int64_t{8}),
      al_fx_sub(n, int64_t{8}),
      al_if(al_has(used_m, off), [&]() { return used_m; }, [&]() { return al_put(used_m, off, true); })
    );
  }
}

/// Mark the `[rbp - 8q]` save slot of one no-heap-regs header field `q` (`2..6`, `0` = none) in `used-m`.
// local
[[nodiscard]] AlVal xa_be_x64_dss_nhr_q(auto q, auto used_m) {
  if ((q >= int64_t{2}) && (q <= int64_t{6})) {
    return al_put(used_m, al_fx_sub(int64_t{0}, al_shl(q, int64_t{3})), true);
  } else {
    return used_m;
  }
}

/// Mark the `r12`/`r13` save slots a `push-i` no-heap-regs header `0x5A5A5A00 | (q12 << 4) | q13` declares: on an error
/// trap rt_restore_heap_regs reloads `r12`/`r13` from them, so their saves stay live after the epilogue reload is folded.
// local
[[nodiscard]] AlVal xa_be_x64_dss_nhr_mark(auto h, auto used_m) {
  if (al_is_int(h) && ((h & int64_t{-256}) == int64_t{1515870720})) {
    return xa_be_x64_dss_nhr_q(
      (h & int64_t{15}),
      xa_be_x64_dss_nhr_q((al_shr(h, int64_t{4}) & int64_t{15}), used_m)
    );
  } else {
    return used_m;
  }
}

/// Scan IR for all read/address-taken `[rbp + off]` slots (including the no-heap-regs header save slots, see
/// xa-be-x64-dss-nhr-mark); returns `'bail` if an unaligned negative-rbp access or an `lea` targeting the raw/tmp region
/// `[safe-slot-min, gc-floor)` escapes.
[[nodiscard]] AlVal xa_be_x64_dss_scan_ex(auto xs, auto gc_floor, auto safe_slot_min, auto used_m) {
  if (al_is_null(xs)) {
    return used_m;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto xar_case_k = op;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{20}:
        {
          return xa_be_x64_dss_scan_ex(
            al_tail(xs),
            gc_floor,
            safe_slot_min,
            xa_be_x64_dss_nhr_mark(al_nth(int64_t{1}, ins), used_m)
          );
        }
        case int64_t{2}:
        case int64_t{38}:
        case int64_t{135}:
        case int64_t{143}:
        case int64_t{245}:
        case int64_t{261}:
        {
          if (al_nth(int64_t{2}, ins) == int64_t{5}) {
            const auto off = al_nth(int64_t{3}, ins);
            if (off < int64_t{0}) {
              if (!((off & int64_t{7}) == int64_t{0})) {
                return al_sym("bail");
              } else {
                return xa_be_x64_dss_scan_ex(
                  al_tail(xs),
                  gc_floor,
                  safe_slot_min,
                  al_if(al_has(used_m, off), [&]() { return used_m; }, [&]() { return al_put(used_m, off, true); })
                );
              }
            } else {
              return xa_be_x64_dss_scan_ex(al_tail(xs), gc_floor, safe_slot_min, used_m);
            }
          } else {
            return xa_be_x64_dss_scan_ex(al_tail(xs), gc_floor, safe_slot_min, used_m);
          }
        }
        case int64_t{95}:
        case int64_t{114}:
        {
          if ((al_nth(int64_t{2}, ins) == int64_t{5}) && (al_nth(int64_t{3}, ins) < int64_t{0})) {
            if (!((al_nth(int64_t{3}, ins) & int64_t{7}) == int64_t{0})) {
              return al_sym("bail");
            } else {
              return xa_be_x64_dss_scan_ex(
                al_tail(xs),
                gc_floor,
                safe_slot_min,
                al_put(used_m, al_nth(int64_t{3}, ins), true)
              );
            }
          } else {
            return xa_be_x64_dss_scan_ex(al_tail(xs), gc_floor, safe_slot_min, used_m);
          }
        }
        case int64_t{81}:
        case int64_t{97}:
        case int64_t{111}:
        case int64_t{126}:
        case int64_t{134}:
        case int64_t{171}:
        {
          if ((al_nth(int64_t{2}, ins) == int64_t{5}) && (al_nth(int64_t{3}, ins) < int64_t{0})) {
            if (!((al_nth(int64_t{3}, ins) & int64_t{7}) == int64_t{0})) {
              return al_sym("bail");
            } else {
              return xa_be_x64_dss_scan_ex(
                al_tail(xs),
                gc_floor,
                safe_slot_min,
                xa_be_x64_dss_mark_span(al_nth(int64_t{3}, ins), int64_t{16}, used_m)
              );
            }
          } else {
            return xa_be_x64_dss_scan_ex(al_tail(xs), gc_floor, safe_slot_min, used_m);
          }
        }
        case int64_t{106}:
        case int64_t{121}:
        case int64_t{127}:
        {
          if ((al_nth(int64_t{2}, ins) == int64_t{5}) && (al_nth(int64_t{3}, ins) < int64_t{0})) {
            if (!((al_nth(int64_t{3}, ins) & int64_t{7}) == int64_t{0})) {
              return al_sym("bail");
            } else {
              return xa_be_x64_dss_scan_ex(
                al_tail(xs),
                gc_floor,
                safe_slot_min,
                xa_be_x64_dss_mark_span(al_nth(int64_t{3}, ins), int64_t{32}, used_m)
              );
            }
          } else {
            return xa_be_x64_dss_scan_ex(al_tail(xs), gc_floor, safe_slot_min, used_m);
          }
        }
        case int64_t{98}:
        case int64_t{151}:
        {
          if ((al_nth(int64_t{1}, ins) == int64_t{5}) && (al_nth(int64_t{2}, ins) < int64_t{0})) {
            if (!((al_nth(int64_t{2}, ins) & int64_t{7}) == int64_t{0})) {
              return al_sym("bail");
            } else {
              return xa_be_x64_dss_scan_ex(
                al_tail(xs),
                gc_floor,
                safe_slot_min,
                xa_be_x64_dss_mark_span(al_nth(int64_t{2}, ins), int64_t{16}, used_m)
              );
            }
          } else {
            return xa_be_x64_dss_scan_ex(al_tail(xs), gc_floor, safe_slot_min, used_m);
          }
        }
        case int64_t{107}:
        case int64_t{122}:
        case int64_t{128}:
        {
          if ((al_nth(int64_t{1}, ins) == int64_t{5}) && (al_nth(int64_t{2}, ins) < int64_t{0})) {
            if (!((al_nth(int64_t{2}, ins) & int64_t{7}) == int64_t{0})) {
              return al_sym("bail");
            } else {
              return xa_be_x64_dss_scan_ex(
                al_tail(xs),
                gc_floor,
                safe_slot_min,
                xa_be_x64_dss_mark_span(al_nth(int64_t{2}, ins), int64_t{32}, used_m)
              );
            }
          } else {
            return xa_be_x64_dss_scan_ex(al_tail(xs), gc_floor, safe_slot_min, used_m);
          }
        }
        case int64_t{39}:
        case int64_t{136}:
        case int64_t{144}:
        case int64_t{96}:
        case int64_t{115}:
        {
          if ((al_nth(int64_t{1}, ins) == int64_t{5}) && (al_nth(int64_t{2}, ins) < int64_t{0})) {
            if (!((al_nth(int64_t{2}, ins) & int64_t{7}) == int64_t{0})) {
              return al_sym("bail");
            } else {
              return xa_be_x64_dss_scan_ex(
                al_tail(xs),
                gc_floor,
                safe_slot_min,
                al_put(used_m, al_nth(int64_t{2}, ins), true)
              );
            }
          } else {
            return xa_be_x64_dss_scan_ex(al_tail(xs), gc_floor, safe_slot_min, used_m);
          }
        }
        case int64_t{14}:
        {
          if ((al_nth(int64_t{2}, ins) == int64_t{5}) &&
            (al_nth(int64_t{3}, ins) < gc_floor) &&
            (al_nth(int64_t{3}, ins) >= safe_slot_min)) {
            return al_sym("bail");
          } else {
            return xa_be_x64_dss_scan_ex(al_tail(xs), gc_floor, safe_slot_min, used_m);
          }
        }
        case int64_t{148}:
        {
          if ((al_nth(int64_t{2}, ins) == int64_t{5}) || (al_nth(int64_t{3}, ins) == int64_t{5})) {
            return al_sym("bail");
          } else {
            return xa_be_x64_dss_scan_ex(al_tail(xs), gc_floor, safe_slot_min, used_m);
          }
        }
        case int64_t{40}:
        case int64_t{42}:
        case int64_t{44}:
        case int64_t{187}:
        case int64_t{196}:
        case int64_t{197}:
        case int64_t{120}:
        case int64_t{246}:
        case int64_t{247}:
        {
          if (al_nth(int64_t{2}, ins) == int64_t{5}) {
            return al_sym("bail");
          } else {
            return xa_be_x64_dss_scan_ex(al_tail(xs), gc_floor, safe_slot_min, used_m);
          }
        }
        case int64_t{41}:
        case int64_t{43}:
        case int64_t{45}:
        case int64_t{188}:
        case int64_t{190}:
        case int64_t{248}:
        case int64_t{72}:
        case int64_t{73}:
        case int64_t{74}:
        {
          if (al_nth(int64_t{1}, ins) == int64_t{5}) {
            return al_sym("bail");
          } else {
            return xa_be_x64_dss_scan_ex(al_tail(xs), gc_floor, safe_slot_min, used_m);
          }
        }
        case int64_t{210}:
        {
          if ((al_nth(int64_t{2}, ins) == int64_t{5}) || (al_nth(int64_t{3}, ins) == int64_t{5})) {
            return al_sym("bail");
          } else {
            return xa_be_x64_dss_scan_ex(al_tail(xs), gc_floor, safe_slot_min, used_m);
          }
        }
        case int64_t{211}:
        {
          if ((al_nth(int64_t{1}, ins) == int64_t{5}) || (al_nth(int64_t{2}, ins) == int64_t{5})) {
            return al_sym("bail");
          } else {
            return xa_be_x64_dss_scan_ex(al_tail(xs), gc_floor, safe_slot_min, used_m);
          }
        }
        default: break;
      }
    }
    return xa_be_x64_dss_scan_ex(al_tail(xs), gc_floor, safe_slot_min, used_m);
  }
}

/// Drop stores `(3 5 off r)` / `(142 5 off imm)` to raw/tmp slots strictly below `gc-floor` that are never read.
[[nodiscard]] AlVal xa_be_x64_dss_filter(auto xs, auto gc_floor, auto safe_slot_min, auto used_m, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (((op == int64_t{3}) || (op == int64_t{142})) &&
      (al_nth(int64_t{1}, ins) == int64_t{5}) &&
      al_truthy([&]() -> AlVal {
        const auto off = al_nth(int64_t{2}, ins);
        return ((off < gc_floor) && (off >= safe_slot_min) && (!(al_has(used_m, off))));
      }())) {
      return xa_be_x64_dss_filter(al_tail(xs), gc_floor, safe_slot_min, used_m, acc);
    } else {
      return xa_be_x64_dss_filter(al_tail(xs), gc_floor, safe_slot_min, used_m, al_cons(ins, acc));
    }
  }
}

/// Collect `nhr` `r12`/`r13` pinned save slots from op `20` (`push-i 0x5A5A5A..`) so intra-block DSE never drops them.
// local
[[nodiscard]] AlVal xa_be_x64_dss_pin_scan(auto xs, auto pin_m) {
  if (al_is_null(xs)) {
    return pin_m;
  } else {
    const auto ins = al_head(xs);
    return xa_be_x64_dss_pin_scan(
      al_tail(xs),
      al_if((al_head(ins) == int64_t{20}), [&]() { return xa_be_x64_dss_nhr_mark(al_nth(int64_t{1}, ins), pin_m); }, [&]() { return pin_m; })
    );
  }
}

/// Remove slots in `[off .. off + n - 8]` from `dead-m` (an intervening load of any slot in the span keeps earlier stores live).
// local
[[nodiscard]] AlVal xa_be_x64_dss_del_span(auto off, auto n, auto dead_m) {
  if (n <= int64_t{0}) {
    return dead_m;
  } else {
    return xa_be_x64_dss_del_span(
      al_fx_add(off, int64_t{8}),
      al_fx_sub(n, int64_t{8}),
      al_if(al_has(dead_m, off), [&]() { return al_del(dead_m, off); }, [&]() { return dead_m; })
    );
  }
}

/// Backward straight-line intra-block DSE over safe non-GC spill slots `[safe-slot-min, gc-floor)` (caller already
/// verified via `xa-be-x64-dss-scan-ex` != `'bail` that no `rbp` address escapes or unaligned negative-rbp access exists).
/// Resets `dead-m` at every control-flow/call/trap/div boundary and excludes `pin-m` (`nhr` trap-reload slots).
// local
[[nodiscard]] AlVal xa_be_x64_dss_intra_rev(auto rxs, auto gc_floor, auto safe_slot_min, auto pin_m, auto dead_m, auto acc, auto chg) {
  if (al_is_null(rxs)) {
    return al_cons(acc, chg);
  } else {
    const auto ins = al_head(rxs);
    const auto op = al_head(ins);
    const auto rest = al_tail(rxs);
    const auto xar_case_k = op;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{3}:
        case int64_t{142}:
        {
          if (al_nth(int64_t{1}, ins) == int64_t{5}) {
            const auto off = al_nth(int64_t{2}, ins);
            if ((off < gc_floor) && (off >= safe_slot_min) && (!(al_has(pin_m, off)))) {
              if (al_has(dead_m, off)) {
                return xa_be_x64_dss_intra_rev(rest, gc_floor, safe_slot_min, pin_m, dead_m, acc, true);
              } else {
                return xa_be_x64_dss_intra_rev(
                  rest,
                  gc_floor,
                  safe_slot_min,
                  pin_m,
                  al_put(dead_m, off, true),
                  al_cons(ins, acc),
                  chg
                );
              }
            } else {
              return xa_be_x64_dss_intra_rev(
                rest,
                gc_floor,
                safe_slot_min,
                pin_m,
                dead_m,
                al_cons(ins, acc),
                chg
              );
            }
          } else {
            return xa_be_x64_dss_intra_rev(
              rest,
              gc_floor,
              safe_slot_min,
              pin_m,
              dead_m,
              al_cons(ins, acc),
              chg
            );
          }
        }
        case int64_t{2}:
        case int64_t{38}:
        case int64_t{135}:
        case int64_t{143}:
        case int64_t{245}:
        case int64_t{261}:
        case int64_t{95}:
        case int64_t{114}:
        {
          const auto d1 = al_if(((al_nth(int64_t{2}, ins) == int64_t{5}) && al_has(dead_m, al_nth(int64_t{3}, ins))), [&]() { return al_del(dead_m, al_nth(int64_t{3}, ins)); }, [&]() { return dead_m; });
          return xa_be_x64_dss_intra_rev(
            rest,
            gc_floor,
            safe_slot_min,
            pin_m,
            d1,
            al_cons(ins, acc),
            chg
          );
        }
        case int64_t{81}:
        case int64_t{97}:
        case int64_t{111}:
        case int64_t{126}:
        case int64_t{134}:
        case int64_t{171}:
        {
          const auto d1 = al_if((al_nth(int64_t{2}, ins) == int64_t{5}), [&]() { return xa_be_x64_dss_del_span(al_nth(int64_t{3}, ins), int64_t{16}, dead_m); }, [&]() { return dead_m; });
          return xa_be_x64_dss_intra_rev(
            rest,
            gc_floor,
            safe_slot_min,
            pin_m,
            d1,
            al_cons(ins, acc),
            chg
          );
        }
        case int64_t{106}:
        case int64_t{121}:
        case int64_t{127}:
        {
          const auto d1 = al_if((al_nth(int64_t{2}, ins) == int64_t{5}), [&]() { return xa_be_x64_dss_del_span(al_nth(int64_t{3}, ins), int64_t{32}, dead_m); }, [&]() { return dead_m; });
          return xa_be_x64_dss_intra_rev(
            rest,
            gc_floor,
            safe_slot_min,
            pin_m,
            d1,
            al_cons(ins, acc),
            chg
          );
        }
        case int64_t{98}:
        case int64_t{151}:
        {
          const auto d1 = al_if((al_nth(int64_t{1}, ins) == int64_t{5}), [&]() { return xa_be_x64_dss_del_span(al_nth(int64_t{2}, ins), int64_t{16}, dead_m); }, [&]() { return dead_m; });
          return xa_be_x64_dss_intra_rev(
            rest,
            gc_floor,
            safe_slot_min,
            pin_m,
            d1,
            al_cons(ins, acc),
            chg
          );
        }
        case int64_t{107}:
        case int64_t{122}:
        case int64_t{128}:
        {
          const auto d1 = al_if((al_nth(int64_t{1}, ins) == int64_t{5}), [&]() { return xa_be_x64_dss_del_span(al_nth(int64_t{2}, ins), int64_t{32}, dead_m); }, [&]() { return dead_m; });
          return xa_be_x64_dss_intra_rev(
            rest,
            gc_floor,
            safe_slot_min,
            pin_m,
            d1,
            al_cons(ins, acc),
            chg
          );
        }
        case int64_t{39}:
        case int64_t{136}:
        case int64_t{144}:
        case int64_t{96}:
        case int64_t{115}:
        {
          const auto d1 = al_if(((al_nth(int64_t{1}, ins) == int64_t{5}) && al_has(dead_m, al_nth(int64_t{2}, ins))), [&]() { return al_del(dead_m, al_nth(int64_t{2}, ins)); }, [&]() { return dead_m; });
          return xa_be_x64_dss_intra_rev(
            rest,
            gc_floor,
            safe_slot_min,
            pin_m,
            d1,
            al_cons(ins, acc),
            chg
          );
        }
        case int64_t{0}:
        case int64_t{5}:
        case int64_t{6}:
        case int64_t{7}:
        case int64_t{8}:
        case int64_t{9}:
        case int64_t{15}:
        case int64_t{20}:
        case int64_t{21}:
        case int64_t{51}:
        case int64_t{53}:
        case int64_t{54}:
        case int64_t{55}:
        case int64_t{59}:
        case int64_t{60}:
        case int64_t{63}:
        case int64_t{64}:
        case int64_t{65}:
        case int64_t{66}:
        case int64_t{67}:
        case int64_t{68}:
        case int64_t{71}:
        case int64_t{72}:
        case int64_t{73}:
        case int64_t{74}:
        case int64_t{75}:
        case int64_t{186}:
        case int64_t{191}:
        case int64_t{267}:
        case int64_t{238}:
        case int64_t{243}:
        case int64_t{244}:
        {
          return xa_be_x64_dss_intra_rev(
            rest,
            gc_floor,
            safe_slot_min,
            pin_m,
            al_if((al_len(dead_m) == int64_t{0}), [&]() { return dead_m; }, [&]() { return AlMap{}; }),
            al_cons(ins, acc),
            chg
          );
        }
        default: break;
      }
    }
    return xa_be_x64_dss_intra_rev(
      rest,
      gc_floor,
      safe_slot_min,
      pin_m,
      dead_m,
      al_cons(ins, acc),
      chg
    );
  }
}

/// Assigns bit indices `0..k-1` (`k <= 58`, strictly within signed 61-bit fixnum) to all safe, non-pinned, read spill slots.
// local
[[nodiscard]] AlVal xa_be_x64_dss_slot_bits(auto ks, auto gc_floor, auto safe_slot_min, auto pin_m, auto idx, auto m) {
  if (al_is_null(ks)) {
    return al_cons(idx, m);
  } else if (idx >= int64_t{58}) {
    return al_cons(int64_t{-1}, m);
  } else {
    const auto off = al_head(ks);
    if ((off < gc_floor) && (off >= safe_slot_min) && (!(al_has(pin_m, off)))) {
      return xa_be_x64_dss_slot_bits(
        al_tail(ks),
        gc_floor,
        safe_slot_min,
        pin_m,
        al_fx_add(idx, int64_t{1}),
        al_put(m, off, idx)
      );
    } else {
      return xa_be_x64_dss_slot_bits(al_tail(ks), gc_floor, safe_slot_min, pin_m, idx, m);
    }
  }
}

/// Bitmask of tracked slots in `sm` overlapping `[off .. off + n - 8]`.
// local
[[nodiscard]] int64_t xa_be_x64_dss_span_mask(auto off, auto n, auto sm, int64_t acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    const auto b = al_get(sm, off);
    return xa_be_x64_dss_span_mask(
      al_fx_add(off, int64_t{8}),
      al_fx_sub(n, int64_t{8}),
      sm,
      al_if(al_is_null(b), [&]() { return acc; }, [&]() { return (acc | al_shl(int64_t{1}, b)); })
    );
  }
}

/// Bitmask of tracked spill slots READ by instruction `ins` (0 for non-rbp/non-read ops, -1 for `op 60` indirect jmp).
// local
[[nodiscard]] int64_t xa_be_x64_dss_ins_read_mask(auto ins, auto sm) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{2}:
      case int64_t{38}:
      case int64_t{135}:
      case int64_t{143}:
      case int64_t{245}:
      case int64_t{261}:
      case int64_t{95}:
      case int64_t{114}:
      {
        if (al_nth(int64_t{2}, ins) == int64_t{5}) {
          const auto b = al_get(sm, al_nth(int64_t{3}, ins));
          if (al_is_null(b)) {
            return int64_t{0};
          } else {
            return al_shl(int64_t{1}, b);
          }
        } else {
          return int64_t{0};
        }
      }
      case int64_t{81}:
      case int64_t{97}:
      case int64_t{111}:
      case int64_t{126}:
      case int64_t{134}:
      case int64_t{171}:
      {
        if (al_nth(int64_t{2}, ins) == int64_t{5}) {
          return xa_be_x64_dss_span_mask(al_nth(int64_t{3}, ins), int64_t{16}, sm, int64_t{0});
        } else {
          return int64_t{0};
        }
      }
      case int64_t{106}:
      case int64_t{121}:
      case int64_t{127}:
      {
        if (al_nth(int64_t{2}, ins) == int64_t{5}) {
          return xa_be_x64_dss_span_mask(al_nth(int64_t{3}, ins), int64_t{32}, sm, int64_t{0});
        } else {
          return int64_t{0};
        }
      }
      case int64_t{98}:
      case int64_t{151}:
      {
        if (al_nth(int64_t{1}, ins) == int64_t{5}) {
          return xa_be_x64_dss_span_mask(al_nth(int64_t{2}, ins), int64_t{16}, sm, int64_t{0});
        } else {
          return int64_t{0};
        }
      }
      case int64_t{107}:
      case int64_t{122}:
      case int64_t{128}:
      {
        if (al_nth(int64_t{1}, ins) == int64_t{5}) {
          return xa_be_x64_dss_span_mask(al_nth(int64_t{2}, ins), int64_t{32}, sm, int64_t{0});
        } else {
          return int64_t{0};
        }
      }
      case int64_t{39}:
      case int64_t{136}:
      case int64_t{144}:
      case int64_t{96}:
      case int64_t{115}:
      {
        if (al_nth(int64_t{1}, ins) == int64_t{5}) {
          const auto b = al_get(sm, al_nth(int64_t{2}, ins));
          if (al_is_null(b)) {
            return int64_t{0};
          } else {
            return al_shl(int64_t{1}, b);
          }
        } else {
          return int64_t{0};
        }
      }
      case int64_t{60}:
      {
        return int64_t{-1};
      }
      default: break;
    }
  }
  return int64_t{0};
}

/// Tracked spill-slot bit WRITTEN (killed) by `(3|142 5 off ...)`, or -1.
// local
[[nodiscard]] int64_t xa_be_x64_dss_ins_kill_bit(auto ins, auto sm) {
  const auto op = al_head(ins);
  if (((op == int64_t{3}) || (op == int64_t{142})) && (al_nth(int64_t{1}, ins) == int64_t{5})) {
    const auto b = al_get(sm, al_nth(int64_t{2}, ins));
    if (al_is_null(b)) {
      return int64_t{-1};
    } else {
      return b;
    }
  } else {
    return int64_t{-1};
  }
}

/// Split flat MIR `xs` into basic blocks `(vec rev-insts succ-lbls fall-p)` and map `lbl -> bid`.
// local
[[nodiscard]] AlVal xa_be_x64_dss_split(auto xs, int64_t bid, auto cur_rev, auto lbl_m, auto blks) {
  if (al_is_null(xs)) {
    const auto blks1 = al_if(al_is_null(cur_rev), [&]() { return blks; }, [&]() { return al_cons(std::vector<AlVal>{cur_rev, nullptr, nullptr}, blks); });
    return al_cons(xa_air_list_to_vec(al_reverse(blks1)), lbl_m);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    if (op == int64_t{0}) {
      const auto blks1 = al_if(al_is_null(cur_rev), [&]() { return blks; }, [&]() { return al_cons(std::vector<AlVal>{cur_rev, nullptr, true}, blks); });
      const auto nbid = al_if(al_is_null(cur_rev), [&]() { return bid; }, [&]() { return al_fx_add(bid, int64_t{1}); });
      return xa_be_x64_dss_split(
        r1,
        nbid,
        al_list(ins),
        al_put(lbl_m, al_nth(int64_t{1}, ins), nbid),
        blks1
      );
    } else if ((op == int64_t{5}) || (op == int64_t{6})) {
      return xa_be_x64_dss_split(
        r1,
        al_fx_add(bid, int64_t{1}),
        nullptr,
        lbl_m,
        al_cons(std::vector<AlVal>{al_cons(ins, cur_rev), al_list(al_nth(int64_t{2}, ins)), true}, blks)
      );
    } else if ((op == int64_t{7}) || (op == int64_t{8})) {
      return xa_be_x64_dss_split(
        r1,
        al_fx_add(bid, int64_t{1}),
        nullptr,
        lbl_m,
        al_cons(std::vector<AlVal>{al_cons(ins, cur_rev), al_list(al_nth(int64_t{1}, ins)), nullptr}, blks)
      );
    } else if ((op == int64_t{21}) || (op == int64_t{60})) {
      return xa_be_x64_dss_split(
        r1,
        al_fx_add(bid, int64_t{1}),
        nullptr,
        lbl_m,
        al_cons(std::vector<AlVal>{al_cons(ins, cur_rev), nullptr, nullptr}, blks)
      );
    } else {
      return xa_be_x64_dss_split(r1, bid, al_cons(ins, cur_rev), lbl_m, blks);
    }
  }
}

/// Summarize reversed block instructions into `(cons use-mask kill-mask)` (`all-m` on indirect jmp `op 60`).
// local
[[nodiscard]] AlVal xa_be_x64_dss_blk_uk(auto rins, auto sm, int64_t all_m, int64_t u, int64_t k) {
  if (al_is_null(rins)) {
    return al_cons(u, k);
  } else {
    const auto ins = al_head(rins);
    const auto rm = xa_be_x64_dss_ins_read_mask(ins, sm);
    const auto kb = xa_be_x64_dss_ins_kill_bit(ins, sm);
    if (rm < int64_t{0}) {
      return xa_be_x64_dss_blk_uk(al_tail(rins), sm, all_m, all_m, int64_t{0});
    } else if (kb >= int64_t{0}) {
      const auto bm = al_shl(int64_t{1}, kb);
      return xa_be_x64_dss_blk_uk(al_tail(rins), sm, all_m, (u & (all_m ^ bm)), (k | bm));
    } else if (!(rm == int64_t{0})) {
      return xa_be_x64_dss_blk_uk(al_tail(rins), sm, all_m, (u | rm), (k & (all_m ^ rm)));
    } else {
      return xa_be_x64_dss_blk_uk(al_tail(rins), sm, all_m, u, k);
    }
  }
}

/// Compute block summary vector `#(use kill succ-bids)` for every block `0..nb-1`.
// local
[[nodiscard]] AlVal xa_be_x64_dss_prep(std::vector<AlVal> blks, int64_t b, int64_t nb, auto lbl_m, auto sm, int64_t all_m, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto bk = al_vec_ref(blks, b);
    const auto uk = xa_be_x64_dss_blk_uk(al_at_c<0>(bk), sm, all_m, int64_t{0}, int64_t{0});
    const auto sb0 = al_if((al_truthy(al_at_c<2>(bk)) && (al_fx_add(b, int64_t{1}) < nb)), [&]() { return al_list(al_fx_add(b, int64_t{1})); }, [&]() { return nullptr; });
    const auto sbs = xa_be_x64_dss_map_succs(al_at_c<1>(bk), lbl_m, sb0);
    return xa_be_x64_dss_prep(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      lbl_m,
      sm,
      all_m,
      al_cons(std::vector<AlVal>{al_head(uk), al_tail(uk), sbs}, acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_dss_map_succs(auto lbls, auto lbl_m, auto acc) {
  if (al_is_null(lbls)) {
    return acc;
  } else {
    const auto id = al_get(lbl_m, al_head(lbls));
    return xa_be_x64_dss_map_succs(
      al_tail(lbls),
      lbl_m,
      al_if(al_is_null(id), [&]() { return acc; }, [&]() { return al_cons(id, acc); })
    );
  }
}

/// Union live-in masks of successor block ids `sbs`.
// local
[[nodiscard]] int64_t xa_be_x64_dss_succ_live(auto sbs, auto lin, int64_t acc) {
  if (al_is_null(sbs)) {
    return acc;
  } else {
    return xa_be_x64_dss_succ_live(al_tail(sbs), lin, (acc | al_vec_ref(lin, al_head(sbs))));
  }
}

/// One backward liveness sweep over `nb-1..0`; returns `(cons lin chg)`.
// local
[[nodiscard]] AlVal xa_be_x64_dss_fp_sweep(std::vector<AlVal> sum, int64_t b, int64_t all_m, auto lin, auto chg) {
  if (b < int64_t{0}) {
    return al_cons(lin, chg);
  } else {
    const auto sb = al_vec_ref(sum, b);
    const auto lo = xa_be_x64_dss_succ_live(al_at_c<2>(sb), lin, int64_t{0});
    const auto nv = (al_at_c<0>(sb) | (lo & (all_m ^ al_at_c<1>(sb))));
    const auto ov = al_vec_ref(lin, b);
    if (nv == ov) {
      return xa_be_x64_dss_fp_sweep(sum, al_fx_sub(b, int64_t{1}), all_m, lin, chg);
    } else {
      return xa_be_x64_dss_fp_sweep(
        sum,
        al_fx_sub(b, int64_t{1}),
        all_m,
        al_vec_set(lin, b, nv),
        true
      );
    }
  }
}

/// Fail closed (`nil`) if backward liveness has not converged within `rounds` iterations.
// local
[[nodiscard]] AlVal xa_be_x64_dss_fp(std::vector<AlVal> sum, int64_t nb, int64_t all_m, int64_t rounds, auto lin) {
  if (rounds <= int64_t{0}) {
    return nullptr;
  } else {
    const auto r = xa_be_x64_dss_fp_sweep(sum, al_fx_sub(nb, int64_t{1}), all_m, lin, nullptr);
    if (al_truthy(al_tail(r))) {
      return xa_be_x64_dss_fp(sum, nb, all_m, al_fx_sub(rounds, int64_t{1}), al_head(r));
    } else {
      return al_head(r);
    }
  }
}

/// Filter one block backward using exact `live` bitmask; returns `(cons fwd-insts chg)`.
// local
[[nodiscard]] AlVal xa_be_x64_dss_filt_blk(auto rins, auto sm, int64_t all_m, int64_t live, auto acc, auto chg) {
  if (al_is_null(rins)) {
    return al_cons(acc, chg);
  } else {
    const auto ins = al_head(rins);
    const auto rm = xa_be_x64_dss_ins_read_mask(ins, sm);
    const auto kb = xa_be_x64_dss_ins_kill_bit(ins, sm);
    if (rm < int64_t{0}) {
      return xa_be_x64_dss_filt_blk(al_tail(rins), sm, all_m, all_m, al_cons(ins, acc), chg);
    } else if (kb >= int64_t{0}) {
      const auto bm = al_shl(int64_t{1}, kb);
      if ((live & bm) == int64_t{0}) {
        return xa_be_x64_dss_filt_blk(al_tail(rins), sm, all_m, live, acc, true);
      } else {
        return xa_be_x64_dss_filt_blk(
          al_tail(rins),
          sm,
          all_m,
          (live & (all_m ^ bm)),
          al_cons(ins, acc),
          chg
        );
      }
    } else if (!(rm == int64_t{0})) {
      return xa_be_x64_dss_filt_blk(al_tail(rins), sm, all_m, (live | rm), al_cons(ins, acc), chg);
    } else {
      return xa_be_x64_dss_filt_blk(al_tail(rins), sm, all_m, live, al_cons(ins, acc), chg);
    }
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_dss_rebuild(std::vector<AlVal> blks, std::vector<AlVal> sum, int64_t b, auto sm, int64_t all_m, auto lin, auto acc, auto chg) {
  if (b < int64_t{0}) {
    return al_cons(acc, chg);
  } else {
    const auto lo = xa_be_x64_dss_succ_live(al_at_c<2>(al_vec_ref(sum, b)), lin, int64_t{0});
    const auto r = xa_be_x64_dss_filt_blk(al_at_c<0>(al_vec_ref(blks, b)), sm, all_m, lo, acc, chg);
    return xa_be_x64_dss_rebuild(
      blks,
      sum,
      al_fx_sub(b, int64_t{1}),
      sm,
      all_m,
      lin,
      al_head(r),
      al_tail(r)
    );
  }
}

/// True when any string operand of `args` is a local label defined in `lbl-m`.
// local
[[nodiscard]] AlVal xa_be_x64_dss_args_ref_lbl_p(auto args, auto lbl_m) {
  if (al_is_null(args)) {
    return nullptr;
  } else if (al_is_str(al_head(args)) && al_has(lbl_m, al_head(args))) {
    return true;
  } else {
    return xa_be_x64_dss_args_ref_lbl_p(al_tail(args), lbl_m);
  }
}

/// True when any non-label/non-branch instruction in `xs` references a local label in `lbl-m`
/// (e.g. `h.catch.enter` taking a handler label via `op 15` or local continuations; indirect jump tables use `op 60`)
/// or updates the catch stack (`op 71` `mov gs:[208], r`).
// local
[[nodiscard]] AlVal xa_be_x64_dss_has_addr_lbl_p(auto xs, auto lbl_m) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((op == int64_t{0}) ||
      (op == int64_t{5}) ||
      (op == int64_t{6}) ||
      (op == int64_t{7}) ||
      (op == int64_t{8})) {
      return xa_be_x64_dss_has_addr_lbl_p(al_tail(xs), lbl_m);
    } else if (((op == int64_t{71}) && (al_nth(int64_t{1}, ins) == int64_t{208})) ||
      (((op == int64_t{15}) || (op == int64_t{16})) && al_has(lbl_m, al_nth(int64_t{2}, ins))) ||
      (((op == int64_t{17}) || (op == int64_t{47})) &&
        (al_has(lbl_m, al_nth(int64_t{1}, ins)) || al_has(lbl_m, al_nth(int64_t{2}, ins)))) ||
      al_truthy(xa_be_x64_dss_args_ref_lbl_p(al_tail(ins), lbl_m))) {
      return true;
    } else {
      return xa_be_x64_dss_has_addr_lbl_p(al_tail(xs), lbl_m);
    }
  }
}

/// Run cross-block backward spill-slot DSE when <= 58 tracked slots exist and no local label has its address taken
/// (failing closed to intra-block DSE on catch handlers / jump tables / non-convergent CFGs).
// local
[[nodiscard]] AlVal xa_be_x64_dss_cfg(auto ir, auto gc_floor, auto safe_slot_min, auto used_m, auto pin_m) {
  const auto sb = xa_be_x64_dss_slot_bits(
    al_map_keys(used_m),
    gc_floor,
    safe_slot_min,
    pin_m,
    int64_t{0},
    AlMap{}
  );
  const auto k = al_head(sb);
  const auto sm = al_tail(sb);
  if (k <= int64_t{0}) {
    const auto r = xa_be_x64_dss_intra_rev(
      al_reverse(ir),
      gc_floor,
      safe_slot_min,
      pin_m,
      AlMap{},
      nullptr,
      nullptr
    );
    if (al_truthy(al_tail(r))) {
      return al_head(r);
    } else {
      return ir;
    }
  } else {
    const auto all_m = al_fx_sub(al_shl(int64_t{1}, k), int64_t{1});
    const auto sp = xa_be_x64_dss_split(ir, int64_t{0}, nullptr, AlMap{}, nullptr);
    const auto blks = al_head(sp);
    const auto lbl_m = al_tail(sp);
    const auto nb = al_len(blks);
    if (al_truthy(xa_be_x64_dss_has_addr_lbl_p(ir, lbl_m))) {
      const auto r = xa_be_x64_dss_intra_rev(
        al_reverse(ir),
        gc_floor,
        safe_slot_min,
        pin_m,
        AlMap{},
        nullptr,
        nullptr
      );
      if (al_truthy(al_tail(r))) {
        return al_head(r);
      } else {
        return ir;
      }
    } else {
      const auto sum = xa_be_x64_dss_prep(blks, int64_t{0}, nb, lbl_m, sm, all_m, nullptr);
      const auto lin = xa_be_x64_dss_fp(sum, nb, all_m, int64_t{32}, al_i64_vec_make(nb, int64_t{0}));
      if (al_is_null(lin)) {
        const auto r = xa_be_x64_dss_intra_rev(
          al_reverse(ir),
          gc_floor,
          safe_slot_min,
          pin_m,
          AlMap{},
          nullptr,
          nullptr
        );
        if (al_truthy(al_tail(r))) {
          return al_head(r);
        } else {
          return ir;
        }
      } else {
        const auto res = xa_be_x64_dss_rebuild(
          blks,
          sum,
          al_fx_sub(nb, int64_t{1}),
          sm,
          all_m,
          lin,
          nullptr,
          nullptr
        );
        if (al_truthy(al_tail(res))) {
          return al_head(res);
        } else {
          return ir;
        }
      }
    }
  }
}

/// Eliminate dead stores to non-GC raw/scratch stack slots (`off < gc-floor`, `off >= safe-slot-min`):
/// globally unread slots + cross-block backward liveness DSE (fallback: intra-block when > 58 spill slots or catch/addr label).
[[nodiscard]] AlVal xa_be_x64_dead_slot_stores(auto ir, auto fr, auto safe_slot_min, auto has_fp_get_p) {
  const auto gc_floor = al_if(al_truthy(xa_be_x64_fr_counted_p(fr)), [&]() { return al_fx_sub(int64_t{-8}, al_fx_mul(int64_t{8}, xa_be_x64_fr_n_tot(fr))); }, [&]() { return al_fx_sub(int64_t{-8}, al_fx_mul(int64_t{8}, xa_list_len(xa_be_x64_fr_saved_raw_offs(fr)))); });
  if (al_truthy(has_fp_get_p) ||
    al_truthy(xa_be_x64_fr_frameless_p(fr)) ||
    (safe_slot_min >= gc_floor) ||
    (al_fx_sub(int64_t{0}, xa_be_x64_fr_tot_bytes(fr)) >= gc_floor)) {
    return ir;
  } else {
    const auto used_m = xa_be_x64_dss_scan_ex(ir, gc_floor, safe_slot_min, AlMap{});
    if (al_eq(used_m, al_sym("bail"))) {
      return ir;
    } else {
      const auto ir1 = al_if(al_truthy(xa_be_x64_dss_any_dead_p(ir, gc_floor, safe_slot_min, used_m)), [&]() { return xa_be_x64_dss_filter(ir, gc_floor, safe_slot_min, used_m, nullptr); }, [&]() { return ir; });
      const auto pin_m = xa_be_x64_dss_pin_scan(ir1, AlMap{});
      return xa_be_x64_dss_cfg(ir1, gc_floor, safe_slot_min, used_m, pin_m);
    }
  }
}

/// True when some store of `xs` is one `xa-be-x64-dss-filter` drops (so a function without any keeps its list).
[[nodiscard]] AlVal xa_be_x64_dss_any_dead_p(auto xs, auto gc_floor, auto safe_slot_min, auto used_m) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    return al_and(
      ((op == int64_t{3}) || (op == int64_t{142})),
      [&]() -> AlVal {
        return al_and(
          (al_nth(int64_t{1}, ins) == int64_t{5}),
          [&]() -> AlVal {
            return [&]() -> AlVal {
              const auto off = al_nth(int64_t{2}, ins);
              return ((off < gc_floor) && (off >= safe_slot_min) && (!(al_has(used_m, off))));
            }();
          }
        );
      }
    );
  }())) {
    return true;
  } else {
    return xa_be_x64_dss_any_dead_p(al_tail(xs), gc_floor, safe_slot_min, used_m);
  }
}

/// Drop every key `off` of `sm` whose 8-byte slot `[off, off+8)` overlaps `[d, d+w)`.
// local
[[nodiscard]] AlVal xa_be_x64_nts_kill_ov(auto ks, auto d, auto w, auto sm) {
  if (al_is_null(ks)) {
    return sm;
  } else {
    const auto off = al_head(ks);
    return xa_be_x64_nts_kill_ov(
      al_tail(ks),
      d,
      w,
      al_if(((d < al_fx_add(off, int64_t{8})) && (off < al_fx_add(d, w))), [&]() { return al_del(sm, off); }, [&]() { return sm; })
    );
  }
}

/// Prove which dedicated scratch slots in `safe-m` are never upward-exposed in any block, never aliased by an `rbp`
/// escape `< gc-floor`, and never touched by narrow/FP/vector `rbp` ops. Returns the surviving slot map.
// local
[[nodiscard]] AlVal xa_be_x64_nts_scan(auto xs, auto gc_floor, auto safe_m, auto wr_m) {
  if (al_is_null(xs) || (al_len(safe_m) == int64_t{0})) {
    return safe_m;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    const auto xar_case_k = op;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{0}:
        case int64_t{7}:
        case int64_t{8}:
        case int64_t{21}:
        case int64_t{60}:
        case int64_t{75}:
        {
          return xa_be_x64_nts_scan(r1, gc_floor, safe_m, AlMap{});
        }
        case int64_t{1}:
        {
          if (((al_nth(int64_t{2}, ins) == int64_t{5}) && (!(al_nth(int64_t{1}, ins) == int64_t{4}))) ||
            ((al_nth(int64_t{2}, ins) == int64_t{4}) && (!(al_nth(int64_t{1}, ins) == int64_t{5})))) {
            return AlMap{};
          } else {
            return xa_be_x64_nts_scan(r1, gc_floor, safe_m, wr_m);
          }
        }
        case int64_t{3}:
        case int64_t{142}:
        {
          if (al_nth(int64_t{1}, ins) == int64_t{5}) {
            const auto d = al_nth(int64_t{2}, ins);
            if (((d & int64_t{7}) == int64_t{0}) && al_has(safe_m, d)) {
              return xa_be_x64_nts_scan(r1, gc_floor, safe_m, al_put(wr_m, d, true));
            } else {
              return xa_be_x64_nts_scan(
                r1,
                gc_floor,
                xa_be_x64_nts_kill_ov(al_map_keys(safe_m), d, int64_t{8}, safe_m),
                wr_m
              );
            }
          } else {
            return xa_be_x64_nts_scan(r1, gc_floor, safe_m, wr_m);
          }
        }
        case int64_t{2}:
        {
          if (al_nth(int64_t{2}, ins) == int64_t{5}) {
            const auto d = al_nth(int64_t{3}, ins);
            if (!((d & int64_t{7}) == int64_t{0})) {
              return xa_be_x64_nts_scan(
                r1,
                gc_floor,
                xa_be_x64_nts_kill_ov(al_map_keys(safe_m), d, int64_t{8}, safe_m),
                wr_m
              );
            } else if (al_has(safe_m, d) && (!(al_has(wr_m, d)))) {
              return xa_be_x64_nts_scan(r1, gc_floor, al_del(safe_m, d), wr_m);
            } else {
              return xa_be_x64_nts_scan(r1, gc_floor, safe_m, wr_m);
            }
          } else {
            return xa_be_x64_nts_scan(r1, gc_floor, safe_m, wr_m);
          }
        }
        case int64_t{38}:
        case int64_t{95}:
        case int64_t{114}:
        case int64_t{135}:
        case int64_t{143}:
        case int64_t{245}:
        case int64_t{261}:
        {
          if (al_nth(int64_t{2}, ins) == int64_t{5}) {
            return xa_be_x64_nts_scan(
              r1,
              gc_floor,
              xa_be_x64_nts_kill_ov(al_map_keys(safe_m), al_nth(int64_t{3}, ins), int64_t{8}, safe_m),
              wr_m
            );
          } else {
            return xa_be_x64_nts_scan(r1, gc_floor, safe_m, wr_m);
          }
        }
        case int64_t{39}:
        case int64_t{96}:
        case int64_t{115}:
        case int64_t{136}:
        case int64_t{144}:
        {
          if (al_nth(int64_t{1}, ins) == int64_t{5}) {
            return xa_be_x64_nts_scan(
              r1,
              gc_floor,
              xa_be_x64_nts_kill_ov(al_map_keys(safe_m), al_nth(int64_t{2}, ins), int64_t{8}, safe_m),
              wr_m
            );
          } else {
            return xa_be_x64_nts_scan(r1, gc_floor, safe_m, wr_m);
          }
        }
        case int64_t{81}:
        case int64_t{97}:
        case int64_t{111}:
        case int64_t{126}:
        case int64_t{134}:
        case int64_t{171}:
        {
          if (al_nth(int64_t{2}, ins) == int64_t{5}) {
            return xa_be_x64_nts_scan(
              r1,
              gc_floor,
              xa_be_x64_nts_kill_ov(al_map_keys(safe_m), al_nth(int64_t{3}, ins), int64_t{16}, safe_m),
              wr_m
            );
          } else {
            return xa_be_x64_nts_scan(r1, gc_floor, safe_m, wr_m);
          }
        }
        case int64_t{98}:
        case int64_t{151}:
        {
          if (al_nth(int64_t{1}, ins) == int64_t{5}) {
            return xa_be_x64_nts_scan(
              r1,
              gc_floor,
              xa_be_x64_nts_kill_ov(al_map_keys(safe_m), al_nth(int64_t{2}, ins), int64_t{16}, safe_m),
              wr_m
            );
          } else {
            return xa_be_x64_nts_scan(r1, gc_floor, safe_m, wr_m);
          }
        }
        case int64_t{106}:
        case int64_t{121}:
        case int64_t{127}:
        {
          if (al_nth(int64_t{2}, ins) == int64_t{5}) {
            return xa_be_x64_nts_scan(
              r1,
              gc_floor,
              xa_be_x64_nts_kill_ov(al_map_keys(safe_m), al_nth(int64_t{3}, ins), int64_t{32}, safe_m),
              wr_m
            );
          } else {
            return xa_be_x64_nts_scan(r1, gc_floor, safe_m, wr_m);
          }
        }
        case int64_t{107}:
        case int64_t{122}:
        case int64_t{128}:
        {
          if (al_nth(int64_t{1}, ins) == int64_t{5}) {
            return xa_be_x64_nts_scan(
              r1,
              gc_floor,
              xa_be_x64_nts_kill_ov(al_map_keys(safe_m), al_nth(int64_t{2}, ins), int64_t{32}, safe_m),
              wr_m
            );
          } else {
            return xa_be_x64_nts_scan(r1, gc_floor, safe_m, wr_m);
          }
        }
        case int64_t{14}:
        {
          if ((al_nth(int64_t{2}, ins) == int64_t{4}) ||
            ((al_nth(int64_t{2}, ins) == int64_t{5}) &&
              ((!(al_is_int(al_nth(int64_t{3}, ins)))) || (al_nth(int64_t{3}, ins) < gc_floor)))) {
            return AlMap{};
          } else {
            return xa_be_x64_nts_scan(r1, gc_floor, safe_m, wr_m);
          }
        }
        case int64_t{148}:
        {
          if ((al_nth(int64_t{2}, ins) == int64_t{5}) ||
            (al_nth(int64_t{3}, ins) == int64_t{5}) ||
            (al_nth(int64_t{2}, ins) == int64_t{4})) {
            return AlMap{};
          } else {
            return xa_be_x64_nts_scan(r1, gc_floor, safe_m, wr_m);
          }
        }
        case int64_t{40}:
        case int64_t{42}:
        case int64_t{44}:
        case int64_t{120}:
        case int64_t{187}:
        case int64_t{196}:
        case int64_t{197}:
        case int64_t{210}:
        case int64_t{246}:
        case int64_t{247}:
        {
          if ((al_nth(int64_t{2}, ins) == int64_t{5}) || (al_nth(int64_t{3}, ins) == int64_t{5})) {
            return AlMap{};
          } else {
            return xa_be_x64_nts_scan(r1, gc_floor, safe_m, wr_m);
          }
        }
        case int64_t{41}:
        case int64_t{43}:
        case int64_t{45}:
        case int64_t{72}:
        case int64_t{73}:
        case int64_t{74}:
        case int64_t{188}:
        case int64_t{190}:
        case int64_t{211}:
        case int64_t{248}:
        {
          if ((al_nth(int64_t{1}, ins) == int64_t{5}) || (al_nth(int64_t{2}, ins) == int64_t{5})) {
            return AlMap{};
          } else {
            return xa_be_x64_nts_scan(r1, gc_floor, safe_m, wr_m);
          }
        }
        default: break;
      }
    }
    return xa_be_x64_nts_scan(r1, gc_floor, safe_m, wr_m);
  }
}

/// True when `ins` is a straight-line op inside a no-op `(3 5 off r) ... (2 r 5 off)` bracket that neither writes `r`
/// nor reads/writes `[rbp+off]` nor transfers control.
// local
[[nodiscard]] AlVal xa_be_x64_nts_mid_ok_p(auto ins, auto off, auto r) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{10}:
      case int64_t{13}:
      case int64_t{22}:
      case int64_t{28}:
      case int64_t{263}:
      case int64_t{50}:
      case int64_t{51}:
      case int64_t{79}:
      case int64_t{94}:
      case int64_t{95}:
      case int64_t{114}:
      case int64_t{152}:
      case int64_t{168}:
      case int64_t{191}:
      case int64_t{267}:
      {
        return true;
      }
      case int64_t{96}:
      case int64_t{115}:
      {
        return (!(al_nth(int64_t{1}, ins) == int64_t{5}));
      }
      case int64_t{1}:
      case int64_t{4}:
      case int64_t{11}:
      case int64_t{12}:
      case int64_t{14}:
      case int64_t{15}:
      case int64_t{16}:
      case int64_t{23}:
      case int64_t{24}:
      case int64_t{25}:
      case int64_t{26}:
      case int64_t{27}:
      case int64_t{31}:
      case int64_t{32}:
      case int64_t{33}:
      case int64_t{34}:
      case int64_t{35}:
      case int64_t{36}:
      case int64_t{37}:
      case int64_t{38}:
      case int64_t{40}:
      case int64_t{42}:
      case int64_t{44}:
      case int64_t{56}:
      case int64_t{61}:
      case int64_t{62}:
      case int64_t{69}:
      case int64_t{70}:
      case int64_t{77}:
      case int64_t{78}:
      case int64_t{120}:
      case int64_t{135}:
      case int64_t{137}:
      case int64_t{138}:
      case int64_t{139}:
      case int64_t{141}:
      case int64_t{143}:
      case int64_t{148}:
      case int64_t{163}:
      case int64_t{183}:
      case int64_t{187}:
      case int64_t{189}:
      case int64_t{207}:
      case int64_t{245}:
      case int64_t{246}:
      case int64_t{247}:
      case int64_t{261}:
      case int64_t{266}:
      {
        const auto d = al_nth(int64_t{1}, ins);
        return ((!(d == r)) && (!(d == int64_t{5})));
      }
      case int64_t{2}:
      {
        const auto d = al_nth(int64_t{1}, ins);
        return ((!(d == r)) &&
          (!(d == int64_t{5})) &&
          ((!(al_nth(int64_t{2}, ins) == int64_t{5})) || (!(al_nth(int64_t{3}, ins) == off))));
      }
      case int64_t{76}:
      case int64_t{140}:
      case int64_t{145}:
      {
        const auto d = al_nth(int64_t{2}, ins);
        return ((!(d == r)) && (!(d == int64_t{5})));
      }
      default: break;
    }
  }
  return nullptr;
}

/// True when `[rbp+off]` (already proven non-live-in to every block) has no read before overwrite/block-end in `xs`.
// local
[[nodiscard]] AlVal xa_be_x64_nts_after_dead_p(auto off, auto xs, auto fuel) {
  if (al_is_null(xs)) {
    return true;
  } else if (fuel <= int64_t{0}) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((op == int64_t{0}) ||
      (op == int64_t{7}) ||
      (op == int64_t{8}) ||
      (op == int64_t{21}) ||
      (op == int64_t{60}) ||
      (op == int64_t{75})) {
      return true;
    } else if (((op == int64_t{3}) || (op == int64_t{142})) &&
      (al_nth(int64_t{1}, ins) == int64_t{5}) &&
      (al_nth(int64_t{2}, ins) == off)) {
      return true;
    } else if ((op == int64_t{2}) &&
      (al_nth(int64_t{2}, ins) == int64_t{5}) &&
      (al_nth(int64_t{3}, ins) == off)) {
      return nullptr;
    } else {
      return xa_be_x64_nts_after_dead_p(off, al_tail(xs), al_fx_sub(fuel, int64_t{1}));
    }
  }
}

/// Match `(3 5 off r); M[0..16]; (2 r 5 off)` where `M` never writes `r` and `off` is dead after the reload.
// local
[[nodiscard]] AlVal xa_be_x64_nts_match(auto xs, auto off, auto r, auto rem, auto rev_mid) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto ins = al_head(xs);
    return ((al_head(ins) == int64_t{2}) &&
      (al_nth(int64_t{1}, ins) == r) &&
      (al_nth(int64_t{2}, ins) == int64_t{5}) &&
      (al_nth(int64_t{3}, ins) == off));
  }())) {
    if (al_truthy(xa_be_x64_nts_after_dead_p(off, al_tail(xs), int64_t{64}))) {
      return al_cons(al_reverse(rev_mid), al_tail(xs));
    } else {
      return nullptr;
    }
  } else if ((rem <= int64_t{0}) || (!(al_truthy(xa_be_x64_nts_mid_ok_p(al_head(xs), off, r))))) {
    return nullptr;
  } else {
    return xa_be_x64_nts_match(
      al_tail(xs),
      off,
      r,
      al_fx_sub(rem, int64_t{1}),
      al_cons(al_head(xs), rev_mid)
    );
  }
}

/// Bitmask of GPRs written by `ins` (used to detect whether `r` was already defined earlier in the function).
// local
[[nodiscard]] AlVal xa_be_x64_nts_def_bit(auto ins) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{1}:
      case int64_t{2}:
      case int64_t{4}:
      case int64_t{11}:
      case int64_t{12}:
      case int64_t{14}:
      case int64_t{15}:
      case int64_t{16}:
      case int64_t{19}:
      case int64_t{23}:
      case int64_t{24}:
      case int64_t{25}:
      case int64_t{26}:
      case int64_t{27}:
      case int64_t{29}:
      case int64_t{30}:
      case int64_t{31}:
      case int64_t{32}:
      case int64_t{33}:
      case int64_t{34}:
      case int64_t{35}:
      case int64_t{36}:
      case int64_t{37}:
      case int64_t{38}:
      case int64_t{40}:
      case int64_t{42}:
      case int64_t{44}:
      case int64_t{56}:
      case int64_t{57}:
      case int64_t{58}:
      case int64_t{61}:
      case int64_t{62}:
      case int64_t{67}:
      case int64_t{69}:
      case int64_t{70}:
      case int64_t{77}:
      case int64_t{78}:
      case int64_t{80}:
      case int64_t{84}:
      case int64_t{93}:
      case int64_t{120}:
      case int64_t{132}:
      case int64_t{135}:
      case int64_t{137}:
      case int64_t{138}:
      case int64_t{139}:
      case int64_t{141}:
      case int64_t{143}:
      case int64_t{148}:
      case int64_t{163}:
      case int64_t{183}:
      case int64_t{187}:
      case int64_t{189}:
      case int64_t{207}:
      case int64_t{245}:
      case int64_t{246}:
      case int64_t{247}:
      case int64_t{261}:
      case int64_t{266}:
      case int64_t{271}:
      case int64_t{272}:
      {
        const auto d = al_nth(int64_t{1}, ins);
        if (al_is_int(d) && (d >= int64_t{0}) && (d <= int64_t{15})) {
          return al_shl(int64_t{1}, d);
        } else {
          return int64_t{0};
        }
      }
      case int64_t{76}:
      case int64_t{140}:
      case int64_t{145}:
      {
        const auto d = al_nth(int64_t{2}, ins);
        if (al_is_int(d) && (d >= int64_t{0}) && (d <= int64_t{15})) {
          return al_shl(int64_t{1}, d);
        } else {
          return int64_t{0};
        }
      }
      case int64_t{9}:
      case int64_t{59}:
      {
        return int64_t{1};
      }
      default: break;
    }
  }
  return int64_t{0};
}

/// Rewrite `xs`, dropping every matched no-op temp-save/restore bracket over `safe-m` for a register `r` not yet
/// defined earlier in the function (preventing fake live-on-entry reads of uninitialized caller-saved GPRs).
// local
[[nodiscard]] AlVal xa_be_x64_nts_rw(auto xs, auto safe_m, auto def_m, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    if ((al_head(ins) == int64_t{3}) &&
      (al_nth(int64_t{1}, ins) == int64_t{5}) &&
      al_has(safe_m, al_nth(int64_t{2}, ins)) &&
      (!(al_nth(int64_t{3}, ins) == int64_t{4})) &&
      (!(al_nth(int64_t{3}, ins) == int64_t{5})) &&
      ((def_m & al_shl(int64_t{1}, al_nth(int64_t{3}, ins))) == int64_t{0})) {
      const auto hit = xa_be_x64_nts_match(
        al_tail(xs),
        al_nth(int64_t{2}, ins),
        al_nth(int64_t{3}, ins),
        int64_t{16},
        nullptr
      );
      if (al_is_null(hit)) {
        return xa_be_x64_nts_rw(al_tail(xs), safe_m, def_m, al_cons(ins, acc));
      } else {
        return xa_be_x64_nts_rw(al_tail(hit), safe_m, def_m, xa_rev_prepend(al_head(hit), acc));
      }
    } else {
      return xa_be_x64_nts_rw(
        al_tail(xs),
        safe_m,
        (def_m | xa_be_x64_nts_def_bit(ins)),
        al_cons(ins, acc)
      );
    }
  }
}

/// Record aligned scratch slot `off` in `m` when it lies strictly below `gc-floor` and at or above `safe-slot-min`.
// local
[[nodiscard]] AlVal xa_be_x64_nts_add_slot(auto m, auto off, auto gc_floor, auto safe_slot_min) {
  if (al_is_int(off) &&
    (off < gc_floor) &&
    (off >= safe_slot_min) &&
    ((off & int64_t{7}) == int64_t{0})) {
    return al_put(m, off, true);
  } else {
    return m;
  }
}

/// Eliminate post-liveness no-op scratch-slot save/restore brackets `(3 5 tmp r); M; (2 r 5 tmp)` whose body `M`
/// never modifies `r` (e.g. after peephole forwarding + liveness DCE deleted all scratch writes to `r`), so dead
/// uninitialized caller-saved GPRs are never falsely kept live-on-entry.
[[nodiscard]] AlVal xa_be_x64_drop_noop_tmpsave(auto ir, auto fr, auto safe_slot_min, auto has_fp_get_p) {
  const auto gc_floor = al_if(al_truthy(xa_be_x64_fr_counted_p(fr)), [&]() { return al_fx_sub(int64_t{-8}, al_fx_mul(int64_t{8}, xa_be_x64_fr_n_tot(fr))); }, [&]() { return int64_t{-8}; });
  if (al_is_null(ir) ||
    al_truthy(has_fp_get_p) ||
    al_truthy(xa_be_x64_fr_frameless_p(fr)) ||
    (safe_slot_min >= gc_floor) ||
    (al_fx_sub(int64_t{0}, xa_be_x64_fr_tot_bytes(fr)) >= gc_floor)) {
    return ir;
  } else {
    const auto m0 = xa_be_x64_nts_add_slot(AlMap{}, xa_be_x64_fr_tmp0(fr), gc_floor, safe_slot_min);
    const auto m1 = xa_be_x64_nts_add_slot(m0, xa_be_x64_fr_tmp1(fr), gc_floor, safe_slot_min);
    const auto m2 = xa_be_x64_nts_add_slot(m1, xa_be_x64_fr_tmp2(fr), gc_floor, safe_slot_min);
    const auto m3 = xa_be_x64_nts_add_slot(m2, xa_be_x64_fr_tmp3(fr), gc_floor, safe_slot_min);
    if (al_len(m3) == int64_t{0}) {
      return ir;
    } else {
      const auto safe_m = xa_be_x64_nts_scan(ir, gc_floor, m3, AlMap{});
      if (al_len(safe_m) == int64_t{0}) {
        return ir;
      } else {
        return xa_be_x64_nts_rw(ir, safe_m, int64_t{0}, nullptr);
      }
    }
  }
}

/// Drop every lea fact `(d . (s . disp))` of alist `lm` that defines or reads register `r`.
[[nodiscard]] AlVal xa_be_x64_lcse_kill(auto lm, auto r, auto acc) {
  if (al_is_null(lm)) {
    return acc;
  } else if ((al_head(al_head(lm)) == r) || (al_head(al_tail(al_head(lm))) == r)) {
    return xa_be_x64_lcse_kill(al_tail(lm), r, acc);
  } else {
    return xa_be_x64_lcse_kill(al_tail(lm), r, al_cons(al_head(lm), acc));
  }
}

/// One pre-scan for the post-forward passes: returns `(list has-align16 lea-cse-worth jmp-targets)`, where
/// lea-cse-worth is true once `n` register-based `lea d, [s + disp]` (d != s, the only shape `xa-be-x64-lea-cse`
/// drops) have been seen and jmp-targets maps every label an unconditional `(7 L)` targets.
[[nodiscard]] AlVal xa_be_x64_ll_prescan(auto xs, auto n, auto a16, auto jm) {
  if (al_is_null(xs)) {
    return al_list(a16, (n <= int64_t{0}), jm);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (op == int64_t{7}) {
      return xa_be_x64_ll_prescan(al_tail(xs), n, a16, al_put(jm, al_nth(int64_t{1}, ins), true));
    } else if ((op == int64_t{51}) || (op == int64_t{191}) || (op == int64_t{267})) {
      return xa_be_x64_ll_prescan(al_tail(xs), n, true, jm);
    } else if ((op == int64_t{14}) &&
      (!(al_nth(int64_t{1}, ins) == al_nth(int64_t{2}, ins))) &&
      (!(al_nth(int64_t{2}, ins) == int64_t{4})) &&
      (!(al_nth(int64_t{2}, ins) == int64_t{5}))) {
      return xa_be_x64_ll_prescan(al_tail(xs), al_fx_sub(n, int64_t{1}), a16, jm);
    } else {
      return xa_be_x64_ll_prescan(al_tail(xs), n, a16, jm);
    }
  }
}

/// Forward redundant-`lea` elimination over the peepholed IR: `lea d, [s + disp]` is dropped when d already holds
/// exactly s + disp (the same lea executed earlier on every path, with neither d nor s written since). Facts survive
/// fallthrough-only labels and the fallthrough of a jcc, and are dropped at referenced labels, unconditional
/// transfers, calls and any instruction whose GPR writes are not known exactly.
[[nodiscard]] AlVal xa_be_x64_lea_cse(auto xs, auto ref, auto lm, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    if ((op == int64_t{1}) || (op == int64_t{2}) || (op == int64_t{4})) {
      return xa_be_x64_lea_cse(
        r1,
        ref,
        al_if(al_is_null(lm), [&]() { return lm; }, [&]() { return xa_be_x64_lcse_kill(lm, al_nth(int64_t{1}, ins), nullptr); }),
        al_cons(ins, acc)
      );
    } else if (op == int64_t{3}) {
      return xa_be_x64_lea_cse(r1, ref, lm, al_cons(ins, acc));
    } else if (op == int64_t{0}) {
      return xa_be_x64_lea_cse(
        r1,
        ref,
        [&]() -> AlVal {
          if (al_has(ref, al_nth(int64_t{1}, ins)) ||
            (!(al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, ins)))))) {
            return nullptr;
          } else {
            return lm;
          }
        }(),
        al_cons(ins, acc)
      );
    } else if (al_truthy([&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_is_int(xar_case_k)) {
        switch (al_int(xar_case_k)) {
          case int64_t{5}:
          case int64_t{6}:
          case int64_t{10}:
          case int64_t{13}:
          case int64_t{22}:
          case int64_t{28}:
          case int64_t{263}:
          case int64_t{51}:
          case int64_t{191}:
          case int64_t{267}:
          case int64_t{91}:
          {
            return true;
          }
          default: break;
        }
      }
      return nullptr;
    }())) {
      return xa_be_x64_lea_cse(r1, ref, lm, al_cons(ins, acc));
    } else if (op == int64_t{14}) {
      const auto d = al_nth(int64_t{1}, ins);
      const auto b = al_nth(int64_t{2}, ins);
      const auto disp = al_nth(int64_t{3}, ins);
      if ((!(d == b)) &&
        (!(b == int64_t{4})) &&
        (!(b == int64_t{5})) &&
        al_truthy([&]() -> AlVal {
          const auto h = xa_air_ra_alist_get_int(d, lm);
          return (al_is_pair(h) && (al_head(h) == b) && al_equal(al_tail(h), disp));
        }())) {
        return xa_be_x64_lea_cse(r1, ref, lm, acc);
      } else if ((d == b) ||
        (b == int64_t{4}) ||
        (b == int64_t{5}) ||
        (d == int64_t{4}) ||
        (d == int64_t{5})) {
        return xa_be_x64_lea_cse(r1, ref, xa_be_x64_lcse_kill(lm, d, nullptr), al_cons(ins, acc));
      } else {
        return xa_be_x64_lea_cse(
          r1,
          ref,
          al_cons(al_cons(d, al_cons(b, disp)), xa_be_x64_lcse_kill(lm, d, nullptr)),
          al_cons(ins, acc)
        );
      }
    } else if (al_truthy([&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_is_int(xar_case_k)) {
        switch (al_int(xar_case_k)) {
          case int64_t{39}:
          case int64_t{41}:
          case int64_t{43}:
          case int64_t{45}:
          case int64_t{188}:
          case int64_t{190}:
          case int64_t{248}:
          case int64_t{71}:
          case int64_t{96}:
          case int64_t{98}:
          case int64_t{107}:
          case int64_t{115}:
          case int64_t{122}:
          case int64_t{128}:
          case int64_t{136}:
          case int64_t{142}:
          case int64_t{144}:
          case int64_t{150}:
          case int64_t{151}:
          {
            return true;
          }
          default: break;
        }
      }
      return nullptr;
    }())) {
      return xa_be_x64_lea_cse(r1, ref, lm, al_cons(ins, acc));
    } else if (al_truthy(xa_be_x64_peep_single_gpr_def_p(op)) || (op == int64_t{163})) {
      return xa_be_x64_lea_cse(
        r1,
        ref,
        al_if(al_is_null(lm), [&]() { return lm; }, [&]() { return xa_be_x64_lcse_kill(lm, al_nth(int64_t{1}, ins), nullptr); }),
        al_cons(ins, acc)
      );
    } else if ((op == int64_t{76}) || (op == int64_t{140}) || (op == int64_t{145})) {
      return xa_be_x64_lea_cse(
        r1,
        ref,
        al_if(al_is_null(lm), [&]() { return lm; }, [&]() { return xa_be_x64_lcse_kill(lm, al_nth(int64_t{2}, ins), nullptr); }),
        al_cons(ins, acc)
      );
    } else if (al_truthy([&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_is_int(xar_case_k)) {
        switch (al_int(xar_case_k)) {
          case int64_t{79}:
          case int64_t{81}:
          case int64_t{82}:
          case int64_t{83}:
          case int64_t{85}:
          case int64_t{86}:
          case int64_t{87}:
          case int64_t{88}:
          case int64_t{89}:
          case int64_t{90}:
          case int64_t{92}:
          case int64_t{94}:
          case int64_t{95}:
          case int64_t{97}:
          case int64_t{99}:
          case int64_t{100}:
          case int64_t{101}:
          case int64_t{102}:
          case int64_t{105}:
          case int64_t{106}:
          case int64_t{108}:
          case int64_t{109}:
          case int64_t{110}:
          case int64_t{111}:
          case int64_t{112}:
          case int64_t{113}:
          case int64_t{114}:
          case int64_t{116}:
          case int64_t{117}:
          case int64_t{118}:
          case int64_t{119}:
          case int64_t{121}:
          case int64_t{123}:
          case int64_t{124}:
          case int64_t{125}:
          case int64_t{126}:
          case int64_t{127}:
          case int64_t{129}:
          case int64_t{130}:
          case int64_t{131}:
          case int64_t{133}:
          case int64_t{134}:
          case int64_t{152}:
          case int64_t{153}:
          case int64_t{154}:
          case int64_t{155}:
          case int64_t{156}:
          case int64_t{157}:
          case int64_t{158}:
          case int64_t{159}:
          case int64_t{160}:
          case int64_t{161}:
          case int64_t{162}:
          case int64_t{164}:
          case int64_t{165}:
          case int64_t{166}:
          case int64_t{167}:
          case int64_t{168}:
          case int64_t{169}:
          case int64_t{170}:
          case int64_t{171}:
          case int64_t{172}:
          case int64_t{173}:
          case int64_t{174}:
          case int64_t{175}:
          case int64_t{176}:
          case int64_t{179}:
          case int64_t{180}:
          case int64_t{181}:
          case int64_t{184}:
          case int64_t{185}:
          case int64_t{192}:
          case int64_t{193}:
          case int64_t{194}:
          case int64_t{195}:
          case int64_t{196}:
          case int64_t{197}:
          case int64_t{198}:
          case int64_t{199}:
          case int64_t{200}:
          case int64_t{201}:
          case int64_t{202}:
          case int64_t{203}:
          case int64_t{204}:
          case int64_t{205}:
          case int64_t{206}:
          case int64_t{208}:
          case int64_t{209}:
          case int64_t{210}:
          case int64_t{211}:
          case int64_t{212}:
          case int64_t{213}:
          case int64_t{214}:
          case int64_t{215}:
          case int64_t{216}:
          case int64_t{217}:
          case int64_t{218}:
          case int64_t{219}:
          case int64_t{220}:
          case int64_t{221}:
          case int64_t{222}:
          case int64_t{223}:
          case int64_t{224}:
          case int64_t{225}:
          case int64_t{226}:
          case int64_t{262}:
          case int64_t{264}:
          case int64_t{265}:
          case int64_t{268}:
          case int64_t{269}:
          case int64_t{270}:
          {
            return true;
          }
          default: break;
        }
      }
      return nullptr;
    }())) {
      return xa_be_x64_lea_cse(r1, ref, lm, al_cons(ins, acc));
    } else {
      return xa_be_x64_lea_cse(r1, ref, nullptr, al_cons(ins, acc));
    }
  }
}

/// True for the condition codes `xa-be-x64-invert-cc` accepts (integer and overflow/sign flags; never parity).
[[nodiscard]] AlVal xa_be_x64_invertible_cc_p(auto cc) {
  return (al_is_str(cc) &&
    (al_equal(cc, "e") ||
      al_equal(cc, "ne") ||
      al_equal(cc, "l") ||
      al_equal(cc, "ge") ||
      al_equal(cc, "le") ||
      al_equal(cc, "g") ||
      al_equal(cc, "b") ||
      al_equal(cc, "ae") ||
      al_equal(cc, "be") ||
      al_equal(cc, "a") ||
      al_equal(cc, "o") ||
      al_equal(cc, "no") ||
      al_equal(cc, "s") ||
      al_equal(cc, "ns")));
}

/// True for straight-line ops a moved or duplicated loop test or return block may contain: anything but a label,
/// branch, call, return, pause, syscall, data or alignment directive.
[[nodiscard]] AlVal xa_be_x64_rot_plain_op_p(auto op) {
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{0}:
      case int64_t{5}:
      case int64_t{6}:
      case int64_t{7}:
      case int64_t{8}:
      case int64_t{9}:
      case int64_t{21}:
      case int64_t{46}:
      case int64_t{47}:
      case int64_t{48}:
      case int64_t{49}:
      case int64_t{50}:
      case int64_t{51}:
      case int64_t{191}:
      case int64_t{267}:
      case int64_t{53}:
      case int64_t{59}:
      case int64_t{60}:
      case int64_t{75}:
      case int64_t{186}:
      {
        return nullptr;
      }
      default: break;
    }
  }
  return true;
}

/// Parse a loop-header test right after its label: 1..12 straight-line instructions, one `(5 cc E)` exit with an
/// invertible integer cc to a local label, then the body's local label `(0 B1)`. Returns
/// `(list rev-code cc E B1 rest)` (rest follows the `(0 B1)`), or nil.
[[nodiscard]] AlVal xa_be_x64_rot_hdr(auto xs, auto k, auto acc) {
  if (al_is_null(xs) || (k > int64_t{12})) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((op == int64_t{5}) &&
      (k > int64_t{0}) &&
      al_truthy(xa_be_x64_invertible_cc_p(al_nth(int64_t{1}, ins))) &&
      al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{2}, ins))) &&
      al_is_pair(al_tail(xs)) &&
      (al_head(al_head(al_tail(xs))) == int64_t{0}) &&
      al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, al_head(al_tail(xs))))) &&
      (!(al_equal(al_nth(int64_t{1}, al_head(al_tail(xs))), al_nth(int64_t{2}, ins))))) {
      return al_list(
        acc,
        al_nth(int64_t{1}, ins),
        al_nth(int64_t{2}, ins),
        al_nth(int64_t{1}, al_head(al_tail(xs))),
        al_tail(al_tail(xs))
      );
    } else if (al_truthy(xa_be_x64_rot_plain_op_p(op))) {
      return xa_be_x64_rot_hdr(al_tail(xs), al_fx_add(k, int64_t{1}), al_cons(ins, acc));
    } else {
      return nullptr;
    }
  }
}

/// Scan the hot remainder `xs` (stopping at `cold-first`) for the LAST unconditional back edge `(7 h)`, counting
/// calls before it. Returns `(list idx calls-before)` for that jump, or nil when there is none.
[[nodiscard]] AlVal xa_be_x64_rot_last_back(auto xs, auto h, auto cold_first, auto i, auto calls, auto best) {
  if (al_is_null(xs) ||
    (al_is_pair(cold_first) &&
      al_eq(al_head(al_head(xs)), al_head(cold_first)) &&
      al_equal(al_head(xs), cold_first))) {
    return best;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((op == int64_t{7}) && al_equal(al_nth(int64_t{1}, ins), h)) {
      return xa_be_x64_rot_last_back(
        al_tail(xs),
        h,
        cold_first,
        al_fx_add(i, int64_t{1}),
        calls,
        al_list(i, calls)
      );
    } else if ((op == int64_t{9}) || (op == int64_t{59})) {
      return xa_be_x64_rot_last_back(
        al_tail(xs),
        h,
        cold_first,
        al_fx_add(i, int64_t{1}),
        al_fx_add(calls, int64_t{1}),
        best
      );
    } else {
      return xa_be_x64_rot_last_back(
        al_tail(xs),
        h,
        cold_first,
        al_fx_add(i, int64_t{1}),
        calls,
        best
      );
    }
  }
}

/// True when the last emitted instruction `(car acc)` can fall through into what follows it.
[[nodiscard]] AlVal xa_be_x64_rot_falls_p(auto acc) {
  if (al_is_null(acc)) {
    return true;
  } else {
    const auto op = al_head(al_head(acc));
    return (!((op == int64_t{7}) || (op == int64_t{8}) || (op == int64_t{21}) || (op == int64_t{60})));
  }
}

/// Turn the reversed loop body `rev` into forward order, replacing every other latch `(7 h)` by the inverted test copy
/// `test; j!cc B1; jmp E` (`rtest` is the reversed test code), so no iteration pays a jump to the bottom test plus the
/// jump back.
[[nodiscard]] AlVal xa_be_x64_rot_latches(auto rev, auto h, auto rtest, auto inv_cc, auto b1, auto e_lbl, auto acc) {
  if (al_is_null(rev)) {
    return acc;
  } else if ((al_head(al_head(rev)) == int64_t{7}) && al_equal(al_nth(int64_t{1}, al_head(rev)), h)) {
    return xa_be_x64_rot_latches(
      al_tail(rev),
      h,
      rtest,
      inv_cc,
      b1,
      e_lbl,
      xa_rev_prepend(
        rtest,
        al_cons(al_list(int64_t{5}, inv_cc, b1), al_cons(al_list(int64_t{7}, e_lbl), acc))
      )
    );
  } else {
    return xa_be_x64_rot_latches(
      al_tail(rev),
      h,
      rtest,
      inv_cc,
      b1,
      e_lbl,
      al_cons(al_head(rev), acc)
    );
  }
}

/// Rotate aligned loops of the forward-peepholed IR (before liveness) so their exit test sits at the bottom:
///   [P] (51) H: test; jcc E; B1: body; jmp H          ->  [P] [jmp H] (51) B1: body; H: test; j!cc B1; jmp E
/// Every CFG edge is kept (H's exit and fallthrough edges become the inverted jcc and the explicit jmp E; the old
/// fallthrough into H becomes jmp H), so the back-edge jmp disappears from every iteration and the 16-byte padding
/// now follows an unconditional jump instead of executing on loop entry. Other latches `jmp H` inside the body get
/// their own copy of a test of at most 6 instructions (`test; j!cc B1; jmp E`). Loops whose body (up to the last back
/// edge) contains a call are not rotated and lose their alignment padding, which only costs NOPs there. Only the hot
/// region (before `cold-first`) is searched for back edges. Returns `(cons ir referenced-label-map)`.
[[nodiscard]] AlVal xa_be_x64_rotate_loops(auto xs, auto ref, auto cold_first, auto acc) {
  if (al_is_null(xs)) {
    return al_cons(al_reverse(acc), ref);
  } else if ((al_head(al_head(xs)) == int64_t{51}) &&
    al_is_pair(al_tail(xs)) &&
    (al_head(al_head(al_tail(xs))) == int64_t{0}) &&
    al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, al_head(al_tail(xs)))))) {
    const auto h = al_nth(int64_t{1}, al_head(al_tail(xs)));
    const auto hdr = xa_be_x64_rot_hdr(al_tail(al_tail(xs)), int64_t{0}, nullptr);
    const auto scan_from = al_if(al_is_null(hdr), [&]() { return al_tail(al_tail(xs)); }, [&]() { return al_nth(int64_t{4}, hdr); });
    const auto lb = xa_be_x64_rot_last_back(scan_from, h, cold_first, int64_t{0}, int64_t{0}, nullptr);
    if ((!al_is_null(lb)) && (al_nth(int64_t{1}, lb) > int64_t{0})) {
      return xa_be_x64_rotate_loops(al_tail(xs), ref, cold_first, acc);
    } else if (al_is_null(hdr) || al_is_null(lb)) {
      return xa_be_x64_rotate_loops(al_tail(xs), ref, cold_first, al_cons(al_head(xs), acc));
    } else {
      const auto cc = al_nth(int64_t{1}, hdr);
      const auto e_lbl = al_nth(int64_t{2}, hdr);
      const auto b1 = al_nth(int64_t{3}, hdr);
      const auto sp = xa_air_l_cw_take(al_nth(int64_t{4}, hdr), al_nth(int64_t{0}, lb), nullptr);
      const auto tail = al_tail(al_tail(sp));
      const auto acc1 = al_if(al_truthy(xa_be_x64_rot_falls_p(acc)), [&]() { return al_cons(al_list(int64_t{7}, h), acc); }, [&]() { return acc; });
      const auto acc2 = al_cons(al_list(int64_t{0}, b1), al_cons(al_list(int64_t{51}), acc1));
      const auto inv = xa_be_x64_invert_cc(cc);
      const auto body = al_if(al_truthy(xa_be_x64_list_longer_p(al_nth(int64_t{0}, hdr), int64_t{6})), [&]() { return al_reverse(al_head(sp)); }, [&]() { return xa_be_x64_rot_latches(al_head(sp), h, al_nth(int64_t{0}, hdr), inv, b1, e_lbl, nullptr); });
      const auto moved = al_cons(al_list(int64_t{0}, h), xa_rev_prepend(
        al_nth(int64_t{0}, hdr),
        al_cons(al_list(int64_t{5}, inv, b1), al_cons(al_list(int64_t{7}, e_lbl), tail))
      ));
      return xa_be_x64_rotate_loops(
        xa_append_fast(body, moved),
        al_put(ref, b1, true),
        cold_first,
        acc2
      );
    }
  } else {
    return xa_be_x64_rotate_loops(al_tail(xs), ref, cold_first, al_cons(al_head(xs), acc));
  }
}

/// True when list `xs` has more than `n` elements (stops after n + 1).
[[nodiscard]] AlVal xa_be_x64_list_longer_p(auto xs, auto n) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (n <= int64_t{0}) {
    return true;
  } else {
    return xa_be_x64_list_longer_p(al_tail(xs), al_fx_sub(n, int64_t{1}));
  }
}

/// True when inverted loop body starting at `xs` reaches back-edge `(7 h)` within `k` ops without calls or indirect jumps.
// local
[[nodiscard]] AlVal xa_be_x64_tight_b1_p(auto xs, auto h, auto k) {
  if (al_is_null(xs) || (k <= int64_t{0})) {
    return nullptr;
  } else if ((al_head(al_head(xs)) == int64_t{7}) && al_equal(al_nth(int64_t{1}, al_head(xs)), h)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto op = al_head(al_head(xs));
    return ((op == int64_t{9}) || (op == int64_t{59}) || (op == int64_t{60}));
  }())) {
    return nullptr;
  } else {
    return xa_be_x64_tight_b1_p(al_tail(xs), h, al_fx_sub(k, int64_t{1}));
  }
}

/// Replace each hot back-edge `jmp H` to a collected unaligned loop header by a copy of H's test that branches back
/// into the body: `H-test; j!cc B1; jmp E` (loop inversion by duplication), aligning tight `B1` bodies to 16 bytes.
[[nodiscard]] AlVal xa_be_x64_dup_back_edges(auto xs, auto hdrs, auto seen, auto cold_first, auto in_cold, auto acc, auto ref) {
  if (al_is_null(xs)) {
    return al_cons(al_reverse(acc), ref);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto cold1 = al_or(
      in_cold,
      [&]() -> AlVal {
        return (al_is_pair(cold_first) &&
          al_eq(al_head(ins), al_head(cold_first)) &&
          al_equal(ins, cold_first));
      }
    );
    if (al_truthy(cold1)) {
      return al_cons(xa_rev_prepend(acc, xs), ref);
    } else if ((op == int64_t{0}) && al_has(hdrs, al_nth(int64_t{1}, ins))) {
      const auto lbl = al_nth(int64_t{1}, ins);
      const auto b1 = al_nth(int64_t{3}, al_get(hdrs, lbl));
      const auto pa = al_if(al_is_pair(acc), [&]() { return al_head(al_head(acc)); }, [&]() { return int64_t{-1}; });
      const auto ak = [&]() -> AlVal {
        if (pa == int64_t{267}) {
          return al_sym("b1-64");
        } else if (pa == int64_t{191}) {
          return al_sym("b1-32");
        } else {
          return al_sym("b1");
        }
      }();
      const auto s0 = al_put(seen, lbl, true);
      const auto s1 = al_if((al_has(s0, al_sym("no-align")) || al_eq(al_get(s0, b1), true)), [&]() { return s0; }, [&]() { return al_put(s0, b1, al_cons(ak, lbl)); });
      return xa_be_x64_dup_back_edges(
        al_tail(xs),
        hdrs,
        s1,
        cold_first,
        cold1,
        al_cons(ins, al_if(((pa == int64_t{191}) || (pa == int64_t{267})), [&]() { return al_tail(acc); }, [&]() { return acc; })),
        ref
      );
    } else if ((op == int64_t{0}) &&
      al_is_pair(al_get(seen, al_nth(int64_t{1}, ins))) &&
      al_truthy([&]() -> AlVal {
        const auto k = al_head(al_get(seen, al_nth(int64_t{1}, ins)));
        return (al_eq(k, al_sym("b1")) || al_eq(k, al_sym("b1-32")) || al_eq(k, al_sym("b1-64")));
      }()) &&
      (!(al_is_pair(acc) &&
        ((al_head(al_head(acc)) == int64_t{51}) ||
          (al_head(al_head(acc)) == int64_t{191}) ||
          (al_head(al_head(acc)) == int64_t{267})))) &&
      al_truthy(xa_be_x64_tight_b1_p(
        al_tail(xs),
        al_tail(al_get(seen, al_nth(int64_t{1}, ins))),
        int64_t{64}
      ))) {
      const auto k = al_head(al_get(seen, al_nth(int64_t{1}, ins)));
      return xa_be_x64_dup_back_edges(
        al_tail(xs),
        hdrs,
        seen,
        cold_first,
        cold1,
        al_cons(ins, al_cons([&]() -> AlVal {
          if (al_eq(k, al_sym("b1-64"))) {
            return sexp(int64_t{267});
          } else if (al_eq(k, al_sym("b1-32"))) {
            return sexp(int64_t{191});
          } else {
            return sexp(int64_t{51});
          }
        }(), acc)),
        ref
      );
    } else if ((op == int64_t{7}) &&
      (!al_truthy(cold1)) &&
      al_eq(al_get(seen, al_nth(int64_t{1}, ins)), true)) {
      const auto h = al_get(hdrs, al_nth(int64_t{1}, ins));
      const auto b1 = al_nth(int64_t{3}, h);
      const auto acc1 = al_cons(al_list(int64_t{7}, al_nth(int64_t{2}, h)), al_cons(al_list(int64_t{5}, xa_be_x64_invert_cc(al_nth(int64_t{1}, h)), b1), xa_append_fast(al_nth(int64_t{0}, h), acc)));
      return xa_be_x64_dup_back_edges(
        al_tail(xs),
        hdrs,
        seen,
        cold_first,
        cold1,
        acc1,
        al_put(ref, b1, true)
      );
    } else {
      return xa_be_x64_dup_back_edges(
        al_tail(xs),
        hdrs,
        seen,
        cold_first,
        cold1,
        al_cons(ins, acc),
        ref
      );
    }
  }
}

/// One walk collecting both halves of the layout pass's label survey: `label -> (list rev-code cc E B1)` for unaligned
/// loop-header candidates (a local label some `jmp` targets, per `jm`, whose block is a 1..6 instruction straight-line
/// test, one invertible `jcc E`, then the body label B1) and `label -> code` for every local label whose block is a
/// small return block (a local label followed by at most 4 straight-line instructions and `ret`, the `ret`
/// included). Headers stop at `cold-first` (rotation never moves cold code); return
/// blocks span the whole list and are collected for all local labels, not only the jmp-targeted ones, because header
/// duplication grows the jump-target set with the header exits and must not pay a second traversal to see them.
/// Back-edge duplication only rewrites `jmp H` edges, which `xa-be-x64-ret-body` already refuses, so no return block
/// it collected here changes and none appears. Returns `(hdrs . rets)`.
// local
[[nodiscard]] AlVal xa_be_x64_hdr_ret_scan(auto xs, auto cold_first, int64_t prev_op, auto in_cold, auto jm, auto hdrs, auto rets) {
  if (al_is_null(xs)) {
    return al_cons(hdrs, rets);
  } else {
    const auto ins = al_head(xs);
    const auto cold1 = al_or(
      in_cold,
      [&]() -> AlVal {
        return (al_is_pair(cold_first) &&
          al_eq(al_head(ins), al_head(cold_first)) &&
          al_equal(ins, cold_first));
      }
    );
    if ((al_head(ins) == int64_t{0}) &&
      al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, ins)))) {
      const auto lbl = al_nth(int64_t{1}, ins);
      const auto tgt_p = al_has(jm, lbl);
      const auto hdr = al_if((al_truthy(cold1) || (prev_op == int64_t{51}) || (!al_truthy(tgt_p))), [&]() { return nullptr; }, [&]() { return xa_be_x64_rot_hdr(al_tail(xs), int64_t{0}, nullptr); });
      const auto body = xa_be_x64_ret_body(al_tail(xs), int64_t{0}, nullptr);
      return xa_be_x64_hdr_ret_scan(
        al_tail(xs),
        cold_first,
        int64_t{0},
        cold1,
        jm,
        [&]() -> AlVal {
          if ((!al_is_null(hdr)) &&
            (!(al_truthy(xa_be_x64_list_longer_p(al_nth(int64_t{0}, hdr), int64_t{6}))))) {
            return al_put(hdrs, lbl, al_list(
              al_nth(int64_t{0}, hdr),
              al_nth(int64_t{1}, hdr),
              al_nth(int64_t{2}, hdr),
              al_nth(int64_t{3}, hdr)
            ));
          } else {
            return hdrs;
          }
        }(),
        al_if(al_is_null(body), [&]() { return rets; }, [&]() { return al_put(rets, lbl, body); })
      );
    } else {
      return xa_be_x64_hdr_ret_scan(al_tail(xs), cold_first, al_head(ins), cold1, jm, hdrs, rets);
    }
  }
}

/// Keep only the surveyed return blocks whose label some `jmp` targets (per `jm`): the set xa-be-x64-dup-ret-jumps
/// may copy, so no edge is lost by duplicating a block that only ends a function path.
// local
[[nodiscard]] AlVal xa_be_x64_rets_for_tgts(auto ks, auto rets, auto jm, auto m) {
  if (al_is_null(ks)) {
    return m;
  } else {
    const auto k = al_head(ks);
    return xa_be_x64_rets_for_tgts(
      al_tail(ks),
      rets,
      jm,
      al_if(al_has(jm, k), [&]() { return al_put(m, k, al_get(rets, k)); }, [&]() { return m; })
    );
  }
}

/// Return the forward code of a return block body (up to and including `ret`, at most 4 plain instructions), or nil.
[[nodiscard]] AlVal xa_be_x64_ret_body(auto xs, auto k, auto acc) {
  if (al_is_null(xs) || (k > int64_t{4})) {
    return nullptr;
  } else if (al_head(al_head(xs)) == int64_t{21}) {
    return al_reverse(al_cons(al_head(xs), acc));
  } else if (al_truthy(xa_be_x64_rot_plain_op_p(al_head(al_head(xs))))) {
    return xa_be_x64_ret_body(al_tail(xs), al_fx_add(k, int64_t{1}), al_cons(al_head(xs), acc));
  } else {
    return nullptr;
  }
}

/// Replace hot `jmp L` to a small return block by a copy of that block (saving the jump on every such exit).
[[nodiscard]] AlVal xa_be_x64_dup_ret_jumps(auto xs, auto rets, auto cold_first, auto in_cold, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto cold1 = al_or(
      in_cold,
      [&]() -> AlVal {
        return (al_is_pair(cold_first) &&
          al_eq(al_head(ins), al_head(cold_first)) &&
          al_equal(ins, cold_first));
      }
    );
    if (al_truthy(cold1)) {
      return xa_rev_prepend(acc, xs);
    } else if ((al_head(ins) == int64_t{7}) && al_has(rets, al_nth(int64_t{1}, ins))) {
      return xa_be_x64_dup_ret_jumps(
        al_tail(xs),
        rets,
        cold_first,
        cold1,
        xa_rev_prepend(al_get(rets, al_nth(int64_t{1}, ins)), acc)
      );
    } else {
      return xa_be_x64_dup_ret_jumps(al_tail(xs), rets, cold_first, cold1, al_cons(ins, acc));
    }
  }
}

/// Collect local jump/address references for liveness label stripping. Global labels are never stripped.
[[nodiscard]] AlVal xa_be_x64_collect_ref_lbls(auto xs, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto xar_case_k = op;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{5}:
        case int64_t{6}:
        case int64_t{15}:
        case int64_t{16}:
        case int64_t{180}:
        {
          const auto lbl = al_nth(int64_t{2}, ins);
          return xa_be_x64_collect_ref_lbls(
            al_tail(xs),
            al_if(al_truthy(xa_be_x64_peep_local_lbl_p(lbl)), [&]() { return al_put(m, lbl, true); }, [&]() { return m; })
          );
        }
        case int64_t{7}:
        case int64_t{8}:
        case int64_t{17}:
        case int64_t{47}:
        {
          const auto lbl = al_head(al_tail(ins));
          return xa_be_x64_collect_ref_lbls(
            al_tail(xs),
            al_if(al_truthy(xa_be_x64_peep_local_lbl_p(lbl)), [&]() { return al_put(m, lbl, true); }, [&]() { return m; })
          );
        }
        default: break;
      }
    }
    return xa_be_x64_collect_ref_lbls(al_tail(xs), m);
  }
}

/// Collect the labels targeted by an unconditional `(7 L)` into map `m`.
[[nodiscard]] AlVal xa_be_x64_jmp_tgts(auto xs, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else if (al_head(al_head(xs)) == int64_t{7}) {
    return xa_be_x64_jmp_tgts(al_tail(xs), al_put(m, al_nth(int64_t{1}, al_head(xs)), true));
  } else {
    return xa_be_x64_jmp_tgts(al_tail(xs), m);
  }
}

/// Add the exit label E of every collected header (`label -> (list rev-code cc E B1)`) to map `m`.
[[nodiscard]] AlVal xa_be_x64_hdr_exits(auto ks, auto hdrs, auto m) {
  if (al_is_null(ks)) {
    return m;
  } else {
    return xa_be_x64_hdr_exits(
      al_tail(ks),
      hdrs,
      al_put(m, al_nth(int64_t{2}, al_get(hdrs, al_head(ks))), true)
    );
  }
}

/// Loop layout and exit cleanup between the forward passes and liveness: rotate aligned loops, invert small unaligned
/// loops by duplicating their test at each back edge, then copy small return blocks over the jumps that reach them.
/// `jm0` maps the `jmp` targets of `xs`. Returns `(cons ir referenced-label-map)`; the IR is the input list itself
/// (`eq`) when nothing applied.
[[nodiscard]] AlVal xa_be_x64_loop_layout(auto xs, auto ref, auto cold_first, auto has51_p, auto jm0) {
  const auto rot = al_if(al_truthy(has51_p), [&]() { return xa_be_x64_rotate_loops(xs, ref, cold_first, nullptr); }, [&]() { return al_cons(xs, ref); });
  const auto jm = al_if(al_truthy(has51_p), [&]() { return xa_be_x64_jmp_tgts(al_head(rot), AlMap{}); }, [&]() { return jm0; });
  const auto hr = [&]() -> AlVal {
    if (al_len(jm) == int64_t{0}) {
      return al_cons(jm, jm);
    } else {
      return xa_be_x64_hdr_ret_scan(
        al_head(rot),
        cold_first,
        int64_t{0},
        nullptr,
        jm,
        AlMap{},
        AlMap{}
      );
    }
  }();
  const auto hdrs = al_head(hr);
  const auto rets0 = al_tail(hr);
  const auto no_hdr = (al_len(hdrs) == int64_t{0});
  const auto dup = [&]() -> AlVal {
    if (al_truthy(no_hdr)) {
      return rot;
    } else {
      return xa_be_x64_dup_back_edges(
        al_head(rot),
        hdrs,
        [&]() -> AlVal {
          if ((!al_truthy(has51_p)) ||
            (al_is_pair(xs) &&
              (al_head(al_head(xs)) == int64_t{0}) &&
              al_is_str(al_nth(int64_t{1}, al_head(xs))) &&
              al_string_eq_at(al_nth(int64_t{1}, al_head(xs)), int64_t{0}, "rt_"))) {
            return al_put(AlMap{}, al_sym("no-align"), true);
          } else {
            return AlMap{};
          }
        }(),
        cold_first,
        nullptr,
        nullptr,
        al_tail(rot)
      );
    }
  }();
  const auto jm2 = al_if(al_truthy(no_hdr), [&]() { return jm; }, [&]() { return xa_be_x64_hdr_exits(al_map_keys(hdrs), hdrs, jm); });
  const auto rets = al_if((al_len(jm2) == int64_t{0}), [&]() { return jm2; }, [&]() { return xa_be_x64_rets_for_tgts(al_map_keys(rets0), rets0, jm2, AlMap{}); });
  if (al_len(rets) == int64_t{0}) {
    return dup;
  } else {
    return al_cons(xa_be_x64_dup_ret_jumps(al_head(dup), rets, cold_first, nullptr, nullptr), al_tail(dup));
  }
}

/// Bitmask of callee-saved GPRs (`rbx=3, r12..r15`) written by `ins`, or `61448` (all five) for unlisted ops.
/// Returning direct calls (op 9) preserve `saved-cs` in uncounted frames (`r12`/`r13` only enter `saved-cs` in NHR).
// local
[[nodiscard]] AlVal xa_be_x64_fcs_write_cs_mask(auto ins) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{0}:
      case int64_t{3}:
      case int64_t{5}:
      case int64_t{6}:
      case int64_t{7}:
      case int64_t{8}:
      case int64_t{9}:
      case int64_t{10}:
      case int64_t{13}:
      case int64_t{17}:
      case int64_t{18}:
      case int64_t{20}:
      case int64_t{21}:
      case int64_t{22}:
      case int64_t{28}:
      case int64_t{263}:
      case int64_t{39}:
      case int64_t{41}:
      case int64_t{43}:
      case int64_t{45}:
      case int64_t{50}:
      case int64_t{51}:
      case int64_t{52}:
      case int64_t{63}:
      case int64_t{64}:
      case int64_t{65}:
      case int64_t{66}:
      case int64_t{238}:
      case int64_t{71}:
      case int64_t{75}:
      case int64_t{79}:
      case int64_t{81}:
      case int64_t{82}:
      case int64_t{83}:
      case int64_t{85}:
      case int64_t{86}:
      case int64_t{87}:
      case int64_t{88}:
      case int64_t{89}:
      case int64_t{90}:
      case int64_t{91}:
      case int64_t{92}:
      case int64_t{94}:
      case int64_t{95}:
      case int64_t{96}:
      case int64_t{97}:
      case int64_t{98}:
      case int64_t{99}:
      case int64_t{100}:
      case int64_t{101}:
      case int64_t{102}:
      case int64_t{105}:
      case int64_t{106}:
      case int64_t{107}:
      case int64_t{108}:
      case int64_t{109}:
      case int64_t{110}:
      case int64_t{111}:
      case int64_t{112}:
      case int64_t{113}:
      case int64_t{114}:
      case int64_t{115}:
      case int64_t{116}:
      case int64_t{117}:
      case int64_t{118}:
      case int64_t{119}:
      case int64_t{121}:
      case int64_t{122}:
      case int64_t{123}:
      case int64_t{124}:
      case int64_t{125}:
      case int64_t{126}:
      case int64_t{127}:
      case int64_t{128}:
      case int64_t{129}:
      case int64_t{130}:
      case int64_t{131}:
      case int64_t{133}:
      case int64_t{134}:
      case int64_t{136}:
      case int64_t{142}:
      case int64_t{144}:
      case int64_t{150}:
      case int64_t{151}:
      case int64_t{152}:
      case int64_t{153}:
      case int64_t{154}:
      case int64_t{155}:
      case int64_t{156}:
      case int64_t{157}:
      case int64_t{158}:
      case int64_t{159}:
      case int64_t{160}:
      case int64_t{161}:
      case int64_t{162}:
      case int64_t{164}:
      case int64_t{165}:
      case int64_t{166}:
      case int64_t{167}:
      case int64_t{168}:
      case int64_t{169}:
      case int64_t{170}:
      case int64_t{171}:
      case int64_t{172}:
      case int64_t{173}:
      case int64_t{174}:
      case int64_t{175}:
      case int64_t{176}:
      case int64_t{178}:
      case int64_t{179}:
      case int64_t{180}:
      case int64_t{181}:
      case int64_t{184}:
      case int64_t{185}:
      case int64_t{186}:
      case int64_t{188}:
      case int64_t{190}:
      case int64_t{191}:
      case int64_t{267}:
      case int64_t{192}:
      case int64_t{248}:
      case int64_t{193}:
      case int64_t{194}:
      case int64_t{195}:
      case int64_t{196}:
      case int64_t{197}:
      case int64_t{198}:
      case int64_t{199}:
      case int64_t{200}:
      case int64_t{201}:
      case int64_t{202}:
      case int64_t{203}:
      case int64_t{204}:
      case int64_t{205}:
      case int64_t{206}:
      case int64_t{208}:
      case int64_t{209}:
      case int64_t{210}:
      case int64_t{211}:
      case int64_t{212}:
      case int64_t{213}:
      case int64_t{214}:
      case int64_t{215}:
      case int64_t{216}:
      case int64_t{217}:
      case int64_t{218}:
      case int64_t{219}:
      case int64_t{220}:
      case int64_t{221}:
      case int64_t{222}:
      case int64_t{223}:
      case int64_t{224}:
      case int64_t{225}:
      case int64_t{226}:
      case int64_t{262}:
      case int64_t{264}:
      case int64_t{265}:
      case int64_t{268}:
      case int64_t{269}:
      case int64_t{270}:
      {
        return int64_t{0};
      }
      case int64_t{1}:
      case int64_t{2}:
      case int64_t{4}:
      case int64_t{11}:
      case int64_t{12}:
      case int64_t{14}:
      case int64_t{15}:
      case int64_t{16}:
      case int64_t{19}:
      case int64_t{23}:
      case int64_t{24}:
      case int64_t{25}:
      case int64_t{26}:
      case int64_t{27}:
      case int64_t{29}:
      case int64_t{30}:
      case int64_t{31}:
      case int64_t{32}:
      case int64_t{33}:
      case int64_t{34}:
      case int64_t{35}:
      case int64_t{36}:
      case int64_t{37}:
      case int64_t{38}:
      case int64_t{40}:
      case int64_t{42}:
      case int64_t{44}:
      case int64_t{56}:
      case int64_t{57}:
      case int64_t{58}:
      case int64_t{61}:
      case int64_t{62}:
      case int64_t{67}:
      case int64_t{69}:
      case int64_t{70}:
      case int64_t{77}:
      case int64_t{78}:
      case int64_t{80}:
      case int64_t{84}:
      case int64_t{93}:
      case int64_t{120}:
      case int64_t{132}:
      case int64_t{135}:
      case int64_t{137}:
      case int64_t{138}:
      case int64_t{207}:
      case int64_t{139}:
      case int64_t{141}:
      case int64_t{143}:
      case int64_t{148}:
      case int64_t{163}:
      case int64_t{177}:
      case int64_t{183}:
      case int64_t{187}:
      case int64_t{189}:
      case int64_t{245}:
      case int64_t{246}:
      case int64_t{247}:
      case int64_t{261}:
      case int64_t{266}:
      case int64_t{271}:
      case int64_t{272}:
      {
        const auto r = al_nth(int64_t{1}, ins);
        if ((r == int64_t{3}) ||
          (r == int64_t{12}) ||
          (r == int64_t{13}) ||
          (r == int64_t{14}) ||
          (r == int64_t{15})) {
          return al_shl(int64_t{1}, r);
        } else {
          return int64_t{0};
        }
      }
      case int64_t{76}:
      case int64_t{140}:
      case int64_t{145}:
      {
        const auto r = al_nth(int64_t{2}, ins);
        if ((r == int64_t{3}) ||
          (r == int64_t{12}) ||
          (r == int64_t{13}) ||
          (r == int64_t{14}) ||
          (r == int64_t{15})) {
          return al_shl(int64_t{1}, r);
        } else {
          return int64_t{0};
        }
      }
      case int64_t{72}:
      case int64_t{73}:
      case int64_t{74}:
      {
        const auto r = al_nth(int64_t{3}, ins);
        if ((r == int64_t{3}) ||
          (r == int64_t{12}) ||
          (r == int64_t{13}) ||
          (r == int64_t{14}) ||
          (r == int64_t{15})) {
          return al_shl(int64_t{1}, r);
        } else {
          return int64_t{0};
        }
      }
      default: break;
    }
  }
  return int64_t{61448};
}

/// Skip leading entry labels and match canonical uncounted prologue; returns `(list rev-prefix saves tail)` or nil.
[[nodiscard]] AlVal xa_be_x64_fcs_split_pro(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_head(al_head(xs)) == int64_t{0}) {
    return xa_be_x64_fcs_split_pro(al_tail(xs), al_cons(al_head(xs), acc));
  } else if (al_equal(al_head(xs), sexp(int64_t{18}, int64_t{5})) &&
    al_is_pair(al_tail(xs)) &&
    al_equal(al_head(al_tail(xs)), sexp(int64_t{1}, int64_t{5}, int64_t{4})) &&
    al_is_pair(al_tail(al_tail(xs))) &&
    al_is_pair(al_head(al_tail(al_tail(xs)))) &&
    (al_head(al_head(al_tail(al_tail(xs)))) == int64_t{20})) {
    const auto a1 = al_cons(al_head(al_tail(al_tail(xs))), al_cons(al_head(al_tail(xs)), al_cons(al_head(xs), acc)));
    const auto r0 = al_tail(al_tail(al_tail(xs)));
    const auto has_sub = (al_is_pair(r0) &&
      al_is_pair(al_head(r0)) &&
      (al_head(al_head(r0)) == int64_t{12}) &&
      (al_nth(int64_t{1}, al_head(r0)) == int64_t{4}));
    const auto a2 = al_if(al_truthy(has_sub), [&]() { return al_cons(al_head(r0), a1); }, [&]() { return a1; });
    const auto r1 = al_if(al_truthy(has_sub), [&]() { return al_tail(r0); }, [&]() { return r0; });
    return xa_be_x64_fcs_match_saves(r1, AlMap{}, nullptr, a2);
  } else {
    return nullptr;
  }
}

/// Match consecutive callee-saved prologue stores `(3 5 off cs)` into `(list rev-prefix saves tail)`.
// local
[[nodiscard]] AlVal xa_be_x64_fcs_match_saves(auto xs, auto seen, auto saves, auto acc) {
  if (al_is_pair(xs) &&
    al_is_pair(al_head(xs)) &&
    (al_head(al_head(xs)) == int64_t{3}) &&
    (al_nth(int64_t{1}, al_head(xs)) == int64_t{5}) &&
    (al_nth(int64_t{2}, al_head(xs)) < int64_t{-8}) &&
    al_truthy([&]() -> AlVal {
      const auto r = al_nth(int64_t{3}, al_head(xs));
      return (((r == int64_t{3}) ||
          (r == int64_t{12}) ||
          (r == int64_t{13}) ||
          (r == int64_t{14}) ||
          (r == int64_t{15})) &&
        (!(al_has(seen, r))));
    }())) {
    const auto off = al_nth(int64_t{2}, al_head(xs));
    const auto r = al_nth(int64_t{3}, al_head(xs));
    return xa_be_x64_fcs_match_saves(
      al_tail(xs),
      al_put(seen, r, true),
      al_cons(al_cons(off, r), saves),
      al_cons(al_head(xs), acc)
    );
  } else if (al_is_null(saves)) {
    return nullptr;
  } else {
    return al_list(acc, al_reverse(saves), xs);
  }
}

/// Walk consecutive entry `(3 5 off src)` spills, `(1 dst src)` moves, and unreferenced entry labels recording origins
/// and chronological `cs-ord` (so duplicate coalescing always keeps the earliest-defined callee-saved register).
// local
[[nodiscard]] AlVal xa_be_x64_fcs_scan_entry(auto xs, auto ref_lbls, auto saved_cs, auto saved_offs, auto safe_min, auto val_m, auto slot_m, auto cs_m, auto cs_ord, auto acc) {
  if (al_is_null(xs)) {
    return al_list(acc, slot_m, cs_m, xs, al_reverse(cs_ord));
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((op == int64_t{0}) && (!(al_has(ref_lbls, al_nth(int64_t{1}, ins))))) {
      return xa_be_x64_fcs_scan_entry(
        al_tail(xs),
        ref_lbls,
        saved_cs,
        saved_offs,
        safe_min,
        val_m,
        slot_m,
        cs_m,
        cs_ord,
        al_cons(ins, acc)
      );
    } else if ((op == int64_t{3}) &&
      (al_nth(int64_t{1}, ins) == int64_t{5}) &&
      (al_nth(int64_t{2}, ins) < int64_t{-8}) &&
      (al_nth(int64_t{2}, ins) >= safe_min) &&
      (!(al_has(saved_offs, al_nth(int64_t{2}, ins)))) &&
      (!(al_nth(int64_t{3}, ins) == int64_t{4})) &&
      (!(al_nth(int64_t{3}, ins) == int64_t{5}))) {
      const auto off = al_nth(int64_t{2}, ins);
      const auto src = al_nth(int64_t{3}, ins);
      const auto orig = al_if(al_has(val_m, src), [&]() { return al_get(val_m, src); }, [&]() { return src; });
      const auto sm1 = al_put(slot_m, off, al_if(al_has(slot_m, off), [&]() { return int64_t{-1}; }, [&]() { return orig; }));
      return xa_be_x64_fcs_scan_entry(
        al_tail(xs),
        ref_lbls,
        saved_cs,
        saved_offs,
        safe_min,
        val_m,
        sm1,
        cs_m,
        cs_ord,
        al_cons(ins, acc)
      );
    } else if ((op == int64_t{1}) &&
      (!(al_nth(int64_t{1}, ins) == int64_t{4})) &&
      (!(al_nth(int64_t{1}, ins) == int64_t{5})) &&
      (!(al_nth(int64_t{2}, ins) == int64_t{4})) &&
      (!(al_nth(int64_t{2}, ins) == int64_t{5}))) {
      const auto dst = al_nth(int64_t{1}, ins);
      const auto src = al_nth(int64_t{2}, ins);
      const auto orig = al_if(al_has(val_m, src), [&]() { return al_get(val_m, src); }, [&]() { return src; });
      const auto vm1 = al_put(val_m, dst, orig);
      const auto is_cs = al_has(saved_cs, dst);
      const auto cm1 = al_if(al_truthy(is_cs), [&]() { return al_put(cs_m, dst, al_if(al_has(cs_m, dst), [&]() { return int64_t{-1}; }, [&]() { return orig; })); }, [&]() { return cs_m; });
      const auto co1 = al_if((al_truthy(is_cs) && (!(al_has(cs_m, dst)))), [&]() { return al_cons(dst, cs_ord); }, [&]() { return cs_ord; });
      return xa_be_x64_fcs_scan_entry(
        al_tail(xs),
        ref_lbls,
        saved_cs,
        saved_offs,
        safe_min,
        vm1,
        slot_m,
        cm1,
        co1,
        al_cons(ins, acc)
      );
    } else {
      return al_list(acc, slot_m, cs_m, xs, al_reverse(cs_ord));
    }
  }
}

/// Build initial `off -> cs` candidate map from entry spills and callee-saved moves sharing an entry origin.
// local
[[nodiscard]] AlVal xa_be_x64_fcs_build_cands(auto offs, auto slot_m, auto cs_ks, auto cs_m, auto acc) {
  if (al_is_null(offs)) {
    return acc;
  } else {
    const auto off = al_head(offs);
    const auto orig = al_get(slot_m, off);
    const auto hit = al_if((orig < int64_t{0}), [&]() { return int64_t{-1}; }, [&]() { return xa_be_x64_fcs_find_cs(cs_ks, cs_m, orig); });
    return xa_be_x64_fcs_build_cands(
      al_tail(offs),
      slot_m,
      cs_ks,
      cs_m,
      al_if((hit >= int64_t{0}), [&]() { return al_put(acc, off, hit); }, [&]() { return acc; })
    );
  }
}

/// Find a callee-saved register in `cs-ks` whose entry origin equals `orig`, or -1.
// local
[[nodiscard]] AlVal xa_be_x64_fcs_find_cs(auto ks, auto cs_m, auto orig) {
  if (al_is_null(ks)) {
    return int64_t{-1};
  } else if (al_get(cs_m, al_head(ks)) == orig) {
    return al_head(ks);
  } else {
    return xa_be_x64_fcs_find_cs(al_tail(ks), cs_m, orig);
  }
}

/// Match an epilogue restore suffix (0..6 restores matching `save-m` followed by `mov rsp,rbp; pop rbp; ret`).
// local
[[nodiscard]] AlVal xa_be_x64_fcs_epi_tail(auto xs, auto save_m, auto n) {
  if (n > int64_t{6}) {
    return nullptr;
  } else if (al_is_pair(xs) &&
    al_equal(al_head(xs), sexp(int64_t{1}, int64_t{4}, int64_t{5})) &&
    al_is_pair(al_tail(xs)) &&
    al_equal(al_head(al_tail(xs)), sexp(int64_t{19}, int64_t{5})) &&
    al_is_pair(al_tail(al_tail(xs))) &&
    al_equal(al_head(al_tail(al_tail(xs))), sexp(int64_t{21}))) {
    return al_tail(al_tail(al_tail(xs)));
  } else if (al_is_pair(xs) &&
    (al_head(al_head(xs)) == int64_t{2}) &&
    (al_nth(int64_t{2}, al_head(xs)) == int64_t{5}) &&
    al_truthy([&]() -> AlVal {
      const auto r = al_nth(int64_t{1}, al_head(xs));
      const auto off = al_nth(int64_t{3}, al_head(xs));
      return (al_has(save_m, r) && (al_get(save_m, r) == off));
    }())) {
    return xa_be_x64_fcs_epi_tail(al_tail(xs), save_m, al_fx_add(n, int64_t{1}));
  } else {
    return nullptr;
  }
}

/// Drop every `off -> cs` entry in `cands` whose slot overlaps `[d, d+sz)` or whose register bit is in `wmask`.
// local
[[nodiscard]] AlVal xa_be_x64_fcs_prune(auto ks, auto cands, auto d, auto sz, auto wmask, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto off = al_head(ks);
    const auto cs = al_get(cands, off);
    const auto slot_hit = ((!al_is_null(d)) && (al_fx_add(d, sz) > off) && (d < al_fx_add(off, int64_t{8})));
    const auto reg_hit = (!((wmask & al_shl(int64_t{1}, cs)) == int64_t{0}));
    return xa_be_x64_fcs_prune(
      al_tail(ks),
      cands,
      d,
      sz,
      wmask,
      al_if((al_truthy(slot_hit) || al_truthy(reg_hit)), [&]() { return acc; }, [&]() { return al_put(acc, off, cs); })
    );
  }
}

/// Validate `cands` over the entire post-entry body, dropping any candidate whose slot or callee-saved reg is written.
// local
[[nodiscard]] AlVal xa_be_x64_fcs_validate(auto xs, auto cands, auto save_m) {
  if (al_is_null(xs) || (al_len(cands) == int64_t{0})) {
    return cands;
  } else if (!(al_is_null(xa_be_x64_fcs_epi_tail(xs, save_m, int64_t{0})))) {
    return xa_be_x64_fcs_validate(xa_be_x64_fcs_epi_tail(xs, save_m, int64_t{0}), cands, save_m);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((op == int64_t{14}) && (al_nth(int64_t{2}, ins) == int64_t{5})) {
      return AlMap{};
    } else if ((op == int64_t{148}) &&
      ((al_nth(int64_t{2}, ins) == int64_t{5}) || (al_nth(int64_t{3}, ins) == int64_t{5}))) {
      return AlMap{};
    } else if (((op == int64_t{41}) ||
        (op == int64_t{43}) ||
        (op == int64_t{45}) ||
        (op == int64_t{188}) ||
        (op == int64_t{190}) ||
        (op == int64_t{211}) ||
        (op == int64_t{248})) &&
      ((al_nth(int64_t{1}, ins) == int64_t{5}) || (al_nth(int64_t{2}, ins) == int64_t{5}))) {
      return AlMap{};
    } else {
      const auto st_bp = al_and(
        [&]() -> AlVal {
          const auto xar_case_k = op;
          if (al_is_int(xar_case_k)) {
            switch (al_int(xar_case_k)) {
              case int64_t{3}:
              case int64_t{39}:
              case int64_t{136}:
              case int64_t{144}:
              case int64_t{142}:
              case int64_t{72}:
              case int64_t{73}:
              case int64_t{74}:
              case int64_t{96}:
              case int64_t{98}:
              case int64_t{115}:
              case int64_t{151}:
              case int64_t{107}:
              case int64_t{122}:
              case int64_t{128}:
              {
                return true;
              }
              default: break;
            }
          }
          return nullptr;
        }(),
        [&]() -> AlVal {
          return (al_nth(int64_t{1}, ins) == int64_t{5});
        }
      );
      const auto d = al_if(al_truthy(st_bp), [&]() { return al_nth(int64_t{2}, ins); }, [&]() { return nullptr; });
      const auto sz = [&]() -> AlVal {
        if (!al_truthy(st_bp)) {
          return int64_t{0};
        } else if ((op == int64_t{107}) || (op == int64_t{122}) || (op == int64_t{128})) {
          return int64_t{32};
        } else if ((op == int64_t{98}) || (op == int64_t{151})) {
          return int64_t{16};
        } else {
          return int64_t{8};
        }
      }();
      const auto wm = xa_be_x64_fcs_write_cs_mask(ins);
      const auto c1 = al_if((al_truthy(st_bp) || (!(wm == int64_t{0}))), [&]() { return xa_be_x64_fcs_prune(al_map_keys(cands), cands, d, sz, wm, AlMap{}); }, [&]() { return cands; });
      return xa_be_x64_fcs_validate(al_tail(xs), c1, save_m);
    }
  }
}

/// Rewrite `(2 dst 5 off)` reloads in `xs` to `(1 dst cs)` for each proven invariant `off -> cs` in `cands`.
// local
[[nodiscard]] AlVal xa_be_x64_fcs_rewrite(auto xs, auto cands, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    if ((al_head(ins) == int64_t{2}) &&
      (al_nth(int64_t{2}, ins) == int64_t{5}) &&
      al_has(cands, al_nth(int64_t{3}, ins))) {
      return xa_be_x64_fcs_rewrite(
        al_tail(xs),
        cands,
        al_cons(al_list(int64_t{1}, al_nth(int64_t{1}, ins), al_get(cands, al_nth(int64_t{3}, ins))), acc)
      );
    } else {
      return xa_be_x64_fcs_rewrite(al_tail(xs), cands, al_cons(ins, acc));
    }
  }
}

/// Build maps `saved-cs` (`cs -> off`) and `saved-offs` (`off -> t`) from prologue `saves`.
[[nodiscard]] AlVal xa_be_x64_fcs_save_maps(auto saves, auto csm, auto offm) {
  if (al_is_null(saves)) {
    return al_cons(csm, offm);
  } else {
    return xa_be_x64_fcs_save_maps(
      al_tail(saves),
      al_put(csm, al_tail(al_head(saves)), al_head(al_head(saves))),
      al_put(offm, al_head(al_head(saves)), true)
    );
  }
}

/// Build `cs1 -> cs2` duplicate map for pairs of invariant entry callee-saved registers sharing the same origin.
// local
[[nodiscard]] AlVal xa_be_x64_fcs_build_dup_cs(auto ks, auto cs_m, auto seen, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto cs = al_head(ks);
    const auto orig = al_get(cs_m, cs);
    if (orig < int64_t{0}) {
      return xa_be_x64_fcs_build_dup_cs(al_tail(ks), cs_m, seen, acc);
    } else if (al_has(seen, orig)) {
      return xa_be_x64_fcs_build_dup_cs(al_tail(ks), cs_m, seen, al_put(acc, cs, al_get(seen, orig)));
    } else {
      return xa_be_x64_fcs_build_dup_cs(al_tail(ks), cs_m, al_put(seen, orig, cs), acc);
    }
  }
}

/// Substitute every register occurrence of key `cs1` -> `cs2` in `dup-m` across straight-line/body instruction `ins`.
// local
[[nodiscard]] AlVal xa_be_x64_fcs_subst_reg(auto r, auto dup_m) {
  if (al_is_int(r) && al_has(dup_m, r)) {
    return al_get(dup_m, r);
  } else {
    return r;
  }
}

/// Substitute register operands of `ins` using `dup-m` (returns `(cons ok new-ins)`; `ok=nil` on unmodeled op).
/// Passthrough ops (`0 5 6 7 8 9 20 21 50 51 52 75 150 186 191`) have zero callee-saved GPR operands per xa_ir_asm_enc;
/// `18` (`push r`) and `19` (`pop r`) intentionally bail out via `else`.
// local
[[nodiscard]] AlVal xa_be_x64_fcs_subst_ins(auto ins, auto dup_m) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{0}:
      case int64_t{5}:
      case int64_t{6}:
      case int64_t{7}:
      case int64_t{8}:
      case int64_t{9}:
      case int64_t{20}:
      case int64_t{21}:
      case int64_t{50}:
      case int64_t{51}:
      case int64_t{52}:
      case int64_t{75}:
      case int64_t{150}:
      case int64_t{186}:
      case int64_t{191}:
      case int64_t{267}:
      {
        return al_cons(true, ins);
      }
      case int64_t{1}:
      case int64_t{22}:
      case int64_t{23}:
      case int64_t{24}:
      case int64_t{25}:
      case int64_t{26}:
      case int64_t{27}:
      case int64_t{28}:
      case int64_t{263}:
      case int64_t{29}:
      case int64_t{30}:
      case int64_t{37}:
      case int64_t{56}:
      case int64_t{69}:
      case int64_t{78}:
      case int64_t{139}:
      case int64_t{189}:
      case int64_t{163}:
      {
        return al_cons(true, al_list(
          op,
          xa_be_x64_fcs_subst_reg(al_nth(int64_t{1}, ins), dup_m),
          xa_be_x64_fcs_subst_reg(al_nth(int64_t{2}, ins), dup_m)
        ));
      }
      case int64_t{2}:
      case int64_t{14}:
      case int64_t{38}:
      case int64_t{135}:
      case int64_t{143}:
      case int64_t{245}:
      case int64_t{261}:
      {
        return al_cons(true, al_list(
          op,
          xa_be_x64_fcs_subst_reg(al_nth(int64_t{1}, ins), dup_m),
          xa_be_x64_fcs_subst_reg(al_nth(int64_t{2}, ins), dup_m),
          al_nth(int64_t{3}, ins)
        ));
      }
      case int64_t{3}:
      case int64_t{39}:
      case int64_t{136}:
      case int64_t{144}:
      case int64_t{72}:
      case int64_t{73}:
      case int64_t{74}:
      {
        return al_cons(true, al_list(
          op,
          xa_be_x64_fcs_subst_reg(al_nth(int64_t{1}, ins), dup_m),
          al_nth(int64_t{2}, ins),
          xa_be_x64_fcs_subst_reg(al_nth(int64_t{3}, ins), dup_m)
        ));
      }
      case int64_t{4}:
      case int64_t{10}:
      case int64_t{11}:
      case int64_t{12}:
      case int64_t{13}:
      case int64_t{31}:
      case int64_t{32}:
      case int64_t{33}:
      case int64_t{34}:
      case int64_t{35}:
      case int64_t{36}:
      case int64_t{137}:
      case int64_t{183}:
      case int64_t{266}:
      {
        return al_cons(true, al_list(
          op,
          xa_be_x64_fcs_subst_reg(al_nth(int64_t{1}, ins), dup_m),
          al_nth(int64_t{2}, ins)
        ));
      }
      case int64_t{57}:
      case int64_t{58}:
      case int64_t{61}:
      case int64_t{62}:
      case int64_t{63}:
      case int64_t{64}:
      case int64_t{65}:
      case int64_t{66}:
      case int64_t{238}:
      case int64_t{67}:
      case int64_t{138}:
      case int64_t{207}:
      case int64_t{141}:
      {
        return al_cons(true, al_list(op, xa_be_x64_fcs_subst_reg(al_nth(int64_t{1}, ins), dup_m)));
      }
      case int64_t{142}:
      {
        return al_cons(true, al_list(
          op,
          xa_be_x64_fcs_subst_reg(al_nth(int64_t{1}, ins), dup_m),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins)
        ));
      }
      case int64_t{15}:
      case int64_t{16}:
      case int64_t{70}:
      {
        return al_cons(true, al_list(
          op,
          xa_be_x64_fcs_subst_reg(al_nth(int64_t{1}, ins), dup_m),
          al_nth(int64_t{2}, ins)
        ));
      }
      case int64_t{17}:
      case int64_t{71}:
      {
        return al_cons(true, al_list(
          op,
          al_nth(int64_t{1}, ins),
          xa_be_x64_fcs_subst_reg(al_nth(int64_t{2}, ins), dup_m)
        ));
      }
      case int64_t{40}:
      case int64_t{42}:
      case int64_t{44}:
      case int64_t{120}:
      case int64_t{187}:
      case int64_t{41}:
      case int64_t{43}:
      case int64_t{45}:
      case int64_t{188}:
      case int64_t{246}:
      case int64_t{247}:
      case int64_t{248}:
      {
        const auto a1 = xa_be_x64_fcs_subst_reg(al_nth(int64_t{1}, ins), dup_m);
        const auto a2 = xa_be_x64_fcs_subst_reg(al_nth(int64_t{2}, ins), dup_m);
        const auto a3 = xa_be_x64_fcs_subst_reg(al_nth(int64_t{3}, ins), dup_m);
        return al_cons(true, al_if(al_is_pair(al_tail(al_tail(al_tail(al_tail(ins))))), [&]() { return al_list(op, a1, a2, a3, al_nth(int64_t{4}, ins)); }, [&]() { return al_list(op, a1, a2, a3); }));
      }
      case int64_t{148}:
      case int64_t{190}:
      {
        return al_cons(true, al_list(
          op,
          xa_be_x64_fcs_subst_reg(al_nth(int64_t{1}, ins), dup_m),
          xa_be_x64_fcs_subst_reg(al_nth(int64_t{2}, ins), dup_m),
          xa_be_x64_fcs_subst_reg(al_nth(int64_t{3}, ins), dup_m),
          al_nth(int64_t{4}, ins),
          al_nth(int64_t{5}, ins)
        ));
      }
      case int64_t{76}:
      case int64_t{145}:
      {
        return al_cons(true, al_list(
          op,
          al_nth(int64_t{1}, ins),
          xa_be_x64_fcs_subst_reg(al_nth(int64_t{2}, ins), dup_m),
          xa_be_x64_fcs_subst_reg(al_nth(int64_t{3}, ins), dup_m)
        ));
      }
      case int64_t{77}:
      {
        return al_cons(true, al_list(
          op,
          xa_be_x64_fcs_subst_reg(al_nth(int64_t{1}, ins), dup_m),
          xa_be_x64_fcs_subst_reg(al_nth(int64_t{2}, ins), dup_m),
          al_nth(int64_t{3}, ins)
        ));
      }
      case int64_t{140}:
      {
        return al_cons(true, al_list(
          op,
          al_nth(int64_t{1}, ins),
          xa_be_x64_fcs_subst_reg(al_nth(int64_t{2}, ins), dup_m)
        ));
      }
      default: break;
    }
  }
  return al_cons(nullptr, ins);
}

/// Prune any `cs1 -> cs2` pair from `dup-m` where either `cs1` or `cs2` is written in `xs` (outside epilogues).
// local
[[nodiscard]] AlVal xa_be_x64_fcs_val_dup(auto xs, auto dup_m, auto save_m) {
  if (al_is_null(xs) || (al_len(dup_m) == int64_t{0})) {
    return dup_m;
  } else if (!(al_is_null(xa_be_x64_fcs_epi_tail(xs, save_m, int64_t{0})))) {
    return xa_be_x64_fcs_val_dup(xa_be_x64_fcs_epi_tail(xs, save_m, int64_t{0}), dup_m, save_m);
  } else {
    const auto ins = al_head(xs);
    const auto wm = xa_be_x64_fcs_write_cs_mask(ins);
    const auto d1 = al_if((wm == int64_t{0}), [&]() { return dup_m; }, [&]() { return xa_be_x64_fcs_prune_dup(al_map_keys(dup_m), dup_m, wm, AlMap{}); });
    return xa_be_x64_fcs_val_dup(al_tail(xs), d1, save_m);
  }
}

/// Filter `dup-m` dropping any `cs1 -> cs2` where either `cs1` or `cs2` appears in `wmask`.
// local
[[nodiscard]] AlVal xa_be_x64_fcs_prune_dup(auto ks, auto dup_m, auto wmask, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto c1 = al_head(ks);
    const auto c2 = al_get(dup_m, c1);
    return xa_be_x64_fcs_prune_dup(
      al_tail(ks),
      dup_m,
      wmask,
      [&]() -> AlVal {
        if (((wmask & al_shl(int64_t{1}, c1)) == int64_t{0}) &&
          ((wmask & al_shl(int64_t{1}, c2)) == int64_t{0})) {
          return al_put(acc, c1, c2);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Rewrite body `xs` substituting `dup-m` (leaving epilogues intact); returns rewritten list or nil on unmodeled op.
// local
[[nodiscard]] AlVal xa_be_x64_fcs_rewrite_dup(auto xs, auto dup_m, auto save_m, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (!(al_is_null(xa_be_x64_fcs_epi_tail(xs, save_m, int64_t{0})))) {
    const auto et = xa_be_x64_fcs_epi_tail(xs, save_m, int64_t{0});
    return xa_be_x64_fcs_rewrite_dup(et, dup_m, save_m, xa_gcd_new_data(xs, et, acc));
  } else {
    const auto sr = xa_be_x64_fcs_subst_ins(al_head(xs), dup_m);
    if (al_is_null(al_head(sr))) {
      return nullptr;
    } else {
      return xa_be_x64_fcs_rewrite_dup(al_tail(xs), dup_m, save_m, al_cons(al_tail(sr), acc));
    }
  }
}

/// Drop entry `(1 cs1 src)` moves in reversed post-prologue `rev-ent` for eliminated duplicate regs in `dup-m`,
/// and substitute `cs1 -> cs2` in any remaining entry move/spill reading `cs1`.
// local
[[nodiscard]] AlVal xa_be_x64_fcs_drop_dup_entry(auto rev_ent, auto dup_m, auto acc) {
  if (al_is_null(rev_ent)) {
    return acc;
  } else {
    const auto ins = al_head(rev_ent);
    const auto op = al_head(ins);
    if ((op == int64_t{1}) && al_has(dup_m, al_nth(int64_t{1}, ins))) {
      return xa_be_x64_fcs_drop_dup_entry(al_tail(rev_ent), dup_m, acc);
    } else if (op == int64_t{1}) {
      return xa_be_x64_fcs_drop_dup_entry(
        al_tail(rev_ent),
        dup_m,
        al_cons(al_list(
          int64_t{1},
          al_nth(int64_t{1}, ins),
          xa_be_x64_fcs_subst_reg(al_nth(int64_t{2}, ins), dup_m)
        ), acc)
      );
    } else if (op == int64_t{3}) {
      return xa_be_x64_fcs_drop_dup_entry(
        al_tail(rev_ent),
        dup_m,
        al_cons(al_list(
          int64_t{3},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          xa_be_x64_fcs_subst_reg(al_nth(int64_t{3}, ins), dup_m)
        ), acc)
      );
    } else {
      return xa_be_x64_fcs_drop_dup_entry(al_tail(rev_ent), dup_m, al_cons(ins, acc));
    }
  }
}

/// Forward function-invariant entry spill slots `[rbp+off]` to callee-saved registers holding the same entry value,
/// and coalesce duplicate invariant entry callee-saved registers (`cs1 -> cs2`) so `trim-framed-cs` can drop `cs1`.
/// Runs only on uncounted framed functions (`counted-p == nil` strictly implies `n-tot == 0`, zero GC-rooted slots per
/// `xa-be-x64-build-frame-opts`) without `l.fp.get`, before forward peephole copy propagation.
[[nodiscard]] AlVal xa_be_x64_fwd_const_slots(auto ir_list, auto ref_lbls, auto fr, auto safe_slot_min, auto has_fp_get_p) {
  if (al_is_null(ir_list) ||
    al_truthy(has_fp_get_p) ||
    al_truthy(xa_be_x64_fr_counted_p(fr)) ||
    (!(xa_be_x64_fr_n_tot(fr) == int64_t{0})) ||
    al_truthy(xa_be_x64_fr_frameless_p(fr))) {
    return ir_list;
  } else {
    const auto sp = xa_be_x64_fcs_split_pro(ir_list, nullptr);
    if (al_is_null(sp)) {
      return ir_list;
    } else {
      const auto sms = xa_be_x64_fcs_save_maps(al_nth(int64_t{1}, sp), AlMap{}, AlMap{});
      const auto er = xa_be_x64_fcs_scan_entry(
        al_nth(int64_t{2}, sp),
        ref_lbls,
        al_head(sms),
        al_tail(sms),
        safe_slot_min,
        AlMap{},
        AlMap{},
        AlMap{},
        nullptr,
        nullptr
      );
      const auto cs_ord = al_nth(int64_t{4}, er);
      const auto c0 = xa_be_x64_fcs_build_cands(
        al_map_keys(al_nth(int64_t{1}, er)),
        al_nth(int64_t{1}, er),
        cs_ord,
        al_nth(int64_t{2}, er),
        AlMap{}
      );
      const auto c1 = al_if((al_len(c0) == int64_t{0}), [&]() { return c0; }, [&]() { return xa_be_x64_fcs_validate(al_nth(int64_t{3}, er), c0, al_head(sms)); });
      const auto b1 = al_if((al_len(c1) == int64_t{0}), [&]() { return al_nth(int64_t{3}, er); }, [&]() { return xa_be_x64_fcs_rewrite(al_nth(int64_t{3}, er), c1, nullptr); });
      const auto d0 = xa_be_x64_fcs_build_dup_cs(cs_ord, al_nth(int64_t{2}, er), AlMap{}, AlMap{});
      const auto d1 = al_if((al_len(d0) == int64_t{0}), [&]() { return d0; }, [&]() { return xa_be_x64_fcs_val_dup(b1, d0, al_head(sms)); });
      const auto b2 = al_if((al_len(d1) == int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_be_x64_fcs_rewrite_dup(b1, d1, al_head(sms), nullptr); });
      if (!al_is_null(b2)) {
        return xa_rev_prepend(
          al_nth(int64_t{0}, sp),
          xa_append_fast(xa_be_x64_fcs_drop_dup_entry(al_nth(int64_t{0}, er), d1, nullptr), b2)
        );
      } else if (al_len(c1) > int64_t{0}) {
        return xa_rev_prepend(al_nth(int64_t{0}, sp), xa_rev_prepend(al_nth(int64_t{0}, er), b1));
      } else {
        return ir_list;
      }
    }
  }
}

/// True when `(0 lbl)` is followed within `fuel` call-free instructions by a backward branch to `lbl` (tight inner loop).
[[nodiscard]] AlVal xa_be_x64_pp_tight_loop_p(auto lbl, auto xs, int64_t fuel) {
  if (al_is_null(xs) || (fuel <= int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (((op == int64_t{5}) || (op == int64_t{6})) && al_equal(al_nth(int64_t{2}, ins), lbl)) {
      return true;
    } else if (((op == int64_t{7}) || (op == int64_t{8})) && al_equal(al_nth(int64_t{1}, ins), lbl)) {
      return true;
    } else if ((op == int64_t{9}) || (op == int64_t{21}) || (op == int64_t{59}) || (op == int64_t{60})) {
      return nullptr;
    } else {
      return xa_be_x64_pp_tight_loop_p(lbl, al_tail(xs), al_fx_sub(fuel, int64_t{1}));
    }
  }
}

/// Bit contribution of a GPR read of `r` for CRF `cs -> r11` analysis: bit 0 = reads `cs`, bit 3 = reads `r11`.
// local
[[nodiscard]] AlVal xa_be_x64_crf_rd(auto r, auto cs) {
  if (r == cs) {
    return int64_t{1};
  } else if (r == int64_t{11}) {
    return int64_t{8};
  } else {
    return int64_t{0};
  }
}

/// Bit contribution of an unconditional 64-bit write of `r` (write + kill): bits 1..2 for `cs`, bits 4..5 for `r11`.
// local
[[nodiscard]] AlVal xa_be_x64_crf_wk(auto r, auto cs) {
  if (r == cs) {
    return int64_t{6};
  } else if (r == int64_t{11}) {
    return int64_t{48};
  } else {
    return int64_t{0};
  }
}

/// Bit contribution of a partial or conditional write of `r` (write, no kill): bit 1 for `cs`, bit 4 for `r11`.
// local
[[nodiscard]] AlVal xa_be_x64_crf_wr(auto r, auto cs) {
  if (r == cs) {
    return int64_t{2};
  } else if (r == int64_t{11}) {
    return int64_t{16};
  } else {
    return int64_t{0};
  }
}

/// Classify `ins` with respect to `(cs, r11)` for CRF demotion: bits 0..2 = read/write/kill `cs`,
/// bits 3..5 = read/write/kill `r11`, bit 6 = returning call, or `-1` on any unmodeled or disallowed op.
// local
[[nodiscard]] AlVal xa_be_x64_crf_rw11(auto ins, auto cs, auto save_off) {
  const auto op = al_head(ins);
  if ((op == int64_t{3}) &&
    (al_nth(int64_t{1}, ins) == int64_t{5}) &&
    (al_nth(int64_t{2}, ins) == save_off) &&
    (al_nth(int64_t{3}, ins) == cs)) {
    return int64_t{0};
  } else if ((op == int64_t{2}) &&
    (al_nth(int64_t{1}, ins) == cs) &&
    (al_nth(int64_t{2}, ins) == int64_t{5}) &&
    (al_nth(int64_t{3}, ins) == save_off)) {
    return int64_t{0};
  } else if (al_equal(ins, sexp(int64_t{18}, int64_t{5})) ||
    al_equal(ins, sexp(int64_t{19}, int64_t{5})) ||
    (op == int64_t{20})) {
    return int64_t{0};
  } else {
    const auto xar_case_k = op;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{0}:
        case int64_t{5}:
        case int64_t{6}:
        case int64_t{7}:
        case int64_t{8}:
        case int64_t{21}:
        case int64_t{50}:
        case int64_t{51}:
        case int64_t{52}:
        case int64_t{75}:
        case int64_t{186}:
        case int64_t{191}:
        case int64_t{267}:
        {
          return int64_t{0};
        }
        case int64_t{9}:
        {
          const auto tgt = al_nth(int64_t{1}, ins);
          if (al_truthy(xa_be_x64_noreturn_rt_p(tgt))) {
            return int64_t{0};
          } else if (al_equal(tgt, "rt_tail_guard") || al_equal(tgt, "rt_tail_guard_chk")) {
            return int64_t{-1};
          } else {
            return int64_t{112};
          }
        }
        case int64_t{27}:
        case int64_t{163}:
        {
          const auto d = al_nth(int64_t{1}, ins);
          const auto s = al_nth(int64_t{2}, ins);
          if (d == s) {
            return xa_be_x64_crf_wk(d, cs);
          } else {
            return (xa_be_x64_crf_wk(d, cs) | (xa_be_x64_crf_rd(d, cs) | xa_be_x64_crf_rd(s, cs)));
          }
        }
        case int64_t{4}:
        case int64_t{15}:
        case int64_t{16}:
        {
          return xa_be_x64_crf_wk(al_nth(int64_t{1}, ins), cs);
        }
        case int64_t{1}:
        case int64_t{2}:
        case int64_t{14}:
        case int64_t{38}:
        case int64_t{56}:
        case int64_t{69}:
        case int64_t{77}:
        case int64_t{135}:
        case int64_t{143}:
        case int64_t{245}:
        case int64_t{261}:
        case int64_t{189}:
        {
          return (xa_be_x64_crf_wk(al_nth(int64_t{1}, ins), cs) | xa_be_x64_crf_rd(al_nth(int64_t{2}, ins), cs));
        }
        case int64_t{78}:
        case int64_t{139}:
        {
          return (xa_be_x64_crf_wr(al_nth(int64_t{1}, ins), cs) | (xa_be_x64_crf_rd(al_nth(int64_t{1}, ins), cs) | xa_be_x64_crf_rd(al_nth(int64_t{2}, ins), cs)));
        }
        case int64_t{40}:
        case int64_t{42}:
        case int64_t{44}:
        case int64_t{120}:
        case int64_t{148}:
        case int64_t{187}:
        case int64_t{246}:
        case int64_t{247}:
        {
          return (xa_be_x64_crf_wk(al_nth(int64_t{1}, ins), cs) | (xa_be_x64_crf_rd(al_nth(int64_t{2}, ins), cs) | xa_be_x64_crf_rd(al_nth(int64_t{3}, ins), cs)));
        }
        case int64_t{23}:
        case int64_t{24}:
        case int64_t{25}:
        case int64_t{26}:
        case int64_t{29}:
        case int64_t{30}:
        case int64_t{37}:
        {
          return (xa_be_x64_crf_wk(al_nth(int64_t{1}, ins), cs) | (xa_be_x64_crf_rd(al_nth(int64_t{1}, ins), cs) | xa_be_x64_crf_rd(al_nth(int64_t{2}, ins), cs)));
        }
        case int64_t{11}:
        case int64_t{12}:
        case int64_t{31}:
        case int64_t{32}:
        case int64_t{33}:
        case int64_t{34}:
        case int64_t{35}:
        case int64_t{36}:
        case int64_t{57}:
        case int64_t{58}:
        case int64_t{61}:
        case int64_t{62}:
        case int64_t{67}:
        case int64_t{137}:
        case int64_t{138}:
        case int64_t{207}:
        case int64_t{141}:
        case int64_t{183}:
        case int64_t{266}:
        {
          return (xa_be_x64_crf_wk(al_nth(int64_t{1}, ins), cs) | xa_be_x64_crf_rd(al_nth(int64_t{1}, ins), cs));
        }
        case int64_t{10}:
        case int64_t{13}:
        case int64_t{63}:
        case int64_t{64}:
        case int64_t{65}:
        case int64_t{66}:
        case int64_t{238}:
        case int64_t{142}:
        {
          return xa_be_x64_crf_rd(al_nth(int64_t{1}, ins), cs);
        }
        case int64_t{22}:
        case int64_t{28}:
        case int64_t{263}:
        {
          return (xa_be_x64_crf_rd(al_nth(int64_t{1}, ins), cs) | xa_be_x64_crf_rd(al_nth(int64_t{2}, ins), cs));
        }
        case int64_t{3}:
        case int64_t{39}:
        case int64_t{136}:
        case int64_t{144}:
        case int64_t{74}:
        {
          return (xa_be_x64_crf_rd(al_nth(int64_t{1}, ins), cs) | xa_be_x64_crf_rd(al_nth(int64_t{3}, ins), cs));
        }
        case int64_t{41}:
        case int64_t{43}:
        case int64_t{45}:
        case int64_t{188}:
        case int64_t{190}:
        case int64_t{248}:
        {
          return (xa_be_x64_crf_rd(al_nth(int64_t{1}, ins), cs) | (xa_be_x64_crf_rd(al_nth(int64_t{2}, ins), cs) | xa_be_x64_crf_rd(al_nth(int64_t{3}, ins), cs)));
        }
        case int64_t{17}:
        {
          if (al_nth(int64_t{2}, ins) == cs) {
            return int64_t{-1};
          } else {
            return xa_be_x64_crf_rd(al_nth(int64_t{2}, ins), cs);
          }
        }
        case int64_t{72}:
        case int64_t{73}:
        {
          return (xa_be_x64_crf_rd(al_nth(int64_t{1}, ins), cs) | (xa_be_x64_crf_rd(al_nth(int64_t{3}, ins), cs) | xa_be_x64_crf_wk(al_nth(int64_t{3}, ins), cs)));
        }
        case int64_t{76}:
        {
          return (xa_be_x64_crf_wr(al_nth(int64_t{2}, ins), cs) | (xa_be_x64_crf_rd(al_nth(int64_t{2}, ins), cs) | xa_be_x64_crf_rd(al_nth(int64_t{3}, ins), cs)));
        }
        case int64_t{140}:
        {
          return (xa_be_x64_crf_wr(al_nth(int64_t{2}, ins), cs) | xa_be_x64_crf_rd(al_nth(int64_t{2}, ins), cs));
        }
        case int64_t{145}:
        {
          return (xa_be_x64_crf_wk(al_nth(int64_t{2}, ins), cs) | xa_be_x64_crf_rd(al_nth(int64_t{3}, ins), cs));
        }
        default: break;
      }
    }
    return int64_t{-1};
  }
}

/// Build `lbl -> index` map for instruction vector `v`; returns nil if any label is duplicated.
// local
[[nodiscard]] AlVal xa_be_x64_crf_lbl_idx(auto v, auto i, auto n, auto lbl_m) {
  if (i >= n) {
    return lbl_m;
  } else {
    const auto ins = al_vec_ref(v, i);
    if (al_head(ins) == int64_t{0}) {
      const auto lbl = al_nth(int64_t{1}, ins);
      if (al_has(lbl_m, lbl)) {
        return nullptr;
      } else {
        return xa_be_x64_crf_lbl_idx(v, al_fx_add(i, int64_t{1}), n, al_put(lbl_m, lbl, i));
      }
    } else {
      return xa_be_x64_crf_lbl_idx(v, al_fx_add(i, int64_t{1}), n, lbl_m);
    }
  }
}

/// Populate per-instruction `(cs, r11)` rw masks in `rw`; returns nil on any unmodeled op or same-ins `cs`+`r11` touch.
// local
// !unique: rw: !i64-vec
[[nodiscard]] AlVal xa_be_x64_crf_fill_rw(auto v, auto i, auto n, auto cs, auto save_off, std::vector<int64_t> rw) {
  if (i >= n) {
    return rw;
  } else {
    const auto m = xa_be_x64_crf_rw11(al_vec_ref(v, i), cs, save_off);
    if ((m < int64_t{0}) ||
      ((!((m & int64_t{7}) == int64_t{0})) && (!((m & int64_t{56}) == int64_t{0})))) {
      return nullptr;
    } else {
      return xa_be_x64_crf_fill_rw(
        v,
        al_fx_add(i, int64_t{1}),
        n,
        cs,
        save_off,
        al_vec_set(rw, i, m)
      );
    }
  }
}

/// Compute 2-bit live-out mask `(bit0=cs, bit1=r11)` after instruction `i` in `v`, or `-1` on invalid control flow.
// local
[[nodiscard]] AlVal xa_be_x64_crf_live_out(auto v, auto i, auto n, auto lbl_m, auto live_in) {
  const auto ins = al_vec_ref(v, i);
  const auto op = al_head(ins);
  const auto next = al_fx_add(i, int64_t{1});
  if (op == int64_t{21}) {
    return int64_t{0};
  } else if ((op == int64_t{9}) && al_truthy(xa_be_x64_noreturn_rt_p(al_nth(int64_t{1}, ins)))) {
    return int64_t{0};
  } else if ((op == int64_t{7}) || (op == int64_t{8})) {
    const auto tgt = al_nth(int64_t{1}, ins);
    if (al_has(lbl_m, tgt)) {
      return al_vec_ref(live_in, al_get(lbl_m, tgt));
    } else if (al_truthy(xa_be_x64_noreturn_rt_p(tgt))) {
      return int64_t{0};
    } else {
      return int64_t{-1};
    }
  } else if ((op == int64_t{5}) || (op == int64_t{6})) {
    const auto tgt = al_nth(int64_t{2}, ins);
    const auto t_in = [&]() -> AlVal {
      if (al_has(lbl_m, tgt)) {
        return al_vec_ref(live_in, al_get(lbl_m, tgt));
      } else if (al_truthy(xa_be_x64_noreturn_rt_p(tgt))) {
        return int64_t{0};
      } else {
        return int64_t{-1};
      }
    }();
    if ((t_in < int64_t{0}) || (next >= n)) {
      return int64_t{-1};
    } else {
      return (al_vec_ref(live_in, next) | t_in);
    }
  } else if (next < n) {
    return al_vec_ref(live_in, next);
  } else if (op == int64_t{75}) {
    return int64_t{0};
  } else {
    return int64_t{-1};
  }
}

/// Backward fixed-point liveness sweep for `(cs, r11)` across `v[n-1..0]`; returns converged `live-in` or nil.
// local
// !unique: live_in: !i64-vec
[[nodiscard]] AlVal xa_be_x64_crf_lv_sweep(auto v, auto i, auto n, auto lbl_m, auto rw, std::vector<int64_t> live_in, auto iter, auto chg) {
  if (i < int64_t{0}) {
    if (!al_truthy(chg)) {
      return live_in;
    } else if (iter >= al_fx_add(n, int64_t{4})) {
      return nullptr;
    } else {
      return xa_be_x64_crf_lv_sweep(
        v,
        al_fx_sub(n, int64_t{1}),
        n,
        lbl_m,
        rw,
        live_in,
        al_fx_add(iter, int64_t{1}),
        nullptr
      );
    }
  } else {
    const auto ins = al_vec_ref(v, i);
    const auto op = al_head(ins);
    const auto next = al_fx_add(i, int64_t{1});
    const auto out = [&]() -> AlVal {
      if (op == int64_t{21}) {
        return int64_t{0};
      } else if ((op == int64_t{9}) && al_truthy(xa_be_x64_noreturn_rt_p(al_nth(int64_t{1}, ins)))) {
        return int64_t{0};
      } else if ((op == int64_t{7}) || (op == int64_t{8})) {
        const auto tgt = al_nth(int64_t{1}, ins);
        if (al_has(lbl_m, tgt)) {
          return al_vec_ref(live_in, al_get(lbl_m, tgt));
        } else if (al_truthy(xa_be_x64_noreturn_rt_p(tgt))) {
          return int64_t{0};
        } else {
          return int64_t{-1};
        }
      } else if ((op == int64_t{5}) || (op == int64_t{6})) {
        const auto tgt = al_nth(int64_t{2}, ins);
        const auto t_in = [&]() -> AlVal {
          if (al_has(lbl_m, tgt)) {
            return al_vec_ref(live_in, al_get(lbl_m, tgt));
          } else if (al_truthy(xa_be_x64_noreturn_rt_p(tgt))) {
            return int64_t{0};
          } else {
            return int64_t{-1};
          }
        }();
        if ((t_in < int64_t{0}) || (next >= n)) {
          return int64_t{-1};
        } else {
          return (al_vec_ref(live_in, next) | t_in);
        }
      } else if (next < n) {
        return al_vec_ref(live_in, next);
      } else if (op == int64_t{75}) {
        return int64_t{0};
      } else {
        return int64_t{-1};
      }
    }();
    if (out < int64_t{0}) {
      return nullptr;
    } else {
      const auto m = al_vec_ref(rw, i);
      const auto rd = (((!((m & int64_t{1}) == int64_t{0})) ? int64_t{1} : int64_t{0}) | ((!((m & int64_t{8}) == int64_t{0})) ? int64_t{2} : int64_t{0}));
      const auto kl = (((!((m & int64_t{4}) == int64_t{0})) ? int64_t{1} : int64_t{0}) | ((!((m & int64_t{32}) == int64_t{0})) ? int64_t{2} : int64_t{0}));
      const auto nin = ((out & (kl ^ int64_t{3})) | rd);
      const auto old = al_vec_ref(live_in, i);
      if (nin == old) {
        return xa_be_x64_crf_lv_sweep(v, al_fx_sub(i, int64_t{1}), n, lbl_m, rw, live_in, iter, chg);
      } else {
        return xa_be_x64_crf_lv_sweep(
          v,
          al_fx_sub(i, int64_t{1}),
          n,
          lbl_m,
          rw,
          al_vec_set(live_in, i, nin),
          iter,
          true
        );
      }
    }
  }
}

/// Verify zero interference between `cs` and `r11` (and zero returning calls with `cs` live-out) across `v[i..n)`.
// local
[[nodiscard]] AlVal xa_be_x64_crf_no_conflict_p(auto v, auto i, auto n, auto lbl_m, auto rw, auto live_in) {
  if (i >= n) {
    return true;
  } else {
    const auto in = al_vec_ref(live_in, i);
    const auto out = xa_be_x64_crf_live_out(v, i, n, lbl_m, live_in);
    const auto m = al_vec_ref(rw, i);
    if ((out < int64_t{0}) ||
      (in == int64_t{3}) ||
      (out == int64_t{3}) ||
      ((!((m & int64_t{2}) == int64_t{0})) && (!((out & int64_t{2}) == int64_t{0}))) ||
      ((!((m & int64_t{16}) == int64_t{0})) && (!((out & int64_t{1}) == int64_t{0}))) ||
      ((!((m & int64_t{64}) == int64_t{0})) && (!((out & int64_t{1}) == int64_t{0})))) {
      return nullptr;
    } else {
      return xa_be_x64_crf_no_conflict_p(v, al_fx_add(i, int64_t{1}), n, lbl_m, rw, live_in);
    }
  }
}

/// Rewrite every body occurrence of `cs` to `r11` (11), keeping prologue save `(3 5 save-off cs)`, epilogue restore
/// `(2 cs 5 save-off)`, and frame push/pop `(18 5)` / `(19 5)` intact for `xa-be-x64-crf-rewrite`.
// local
[[nodiscard]] AlVal xa_be_x64_crf_subst_all(auto xs, auto cs, auto save_off, auto dup_m, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (((op == int64_t{3}) &&
        (al_nth(int64_t{1}, ins) == int64_t{5}) &&
        (al_nth(int64_t{2}, ins) == save_off) &&
        (al_nth(int64_t{3}, ins) == cs)) ||
      ((op == int64_t{2}) &&
        (al_nth(int64_t{1}, ins) == cs) &&
        (al_nth(int64_t{2}, ins) == int64_t{5}) &&
        (al_nth(int64_t{3}, ins) == save_off)) ||
      al_equal(ins, sexp(int64_t{18}, int64_t{5})) ||
      al_equal(ins, sexp(int64_t{19}, int64_t{5}))) {
      return xa_be_x64_crf_subst_all(al_tail(xs), cs, save_off, dup_m, al_cons(ins, acc));
    } else {
      const auto sr = xa_be_x64_fcs_subst_ins(ins, dup_m);
      if (al_truthy(al_head(sr))) {
        return xa_be_x64_crf_subst_all(al_tail(xs), cs, save_off, dup_m, al_cons(al_tail(sr), acc));
      } else {
        return nullptr;
      }
    }
  }
}

/// True when RFLAGS is dead (overwritten before any flag-reading op) in straight-line `xs` (up to `fuel` ops).
[[nodiscard]] AlVal xa_be_x64_pp_flags_dead_p(auto xs, int64_t fuel) {
  if (al_is_null(xs) || (fuel <= int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((op == int64_t{9}) ||
      (op == int64_t{21}) ||
      (op == int64_t{10}) ||
      (op == int64_t{11}) ||
      (op == int64_t{12}) ||
      (op == int64_t{13}) ||
      (op == int64_t{22}) ||
      (op == int64_t{23}) ||
      (op == int64_t{24}) ||
      (op == int64_t{25}) ||
      (op == int64_t{26}) ||
      (op == int64_t{27}) ||
      (op == int64_t{28}) ||
      (op == int64_t{31}) ||
      (op == int64_t{32}) ||
      (op == int64_t{33}) ||
      (op == int64_t{163}) ||
      (op == int64_t{266})) {
      return true;
    } else if ((op == int64_t{5}) ||
      (op == int64_t{6}) ||
      (op == int64_t{7}) ||
      (op == int64_t{8}) ||
      (op == int64_t{76}) ||
      (op == int64_t{140}) ||
      (op == int64_t{29}) ||
      (op == int64_t{30}) ||
      (op == int64_t{263})) {
      return nullptr;
    } else if ((op == int64_t{0}) ||
      (op == int64_t{1}) ||
      (op == int64_t{2}) ||
      (op == int64_t{3}) ||
      (op == int64_t{4}) ||
      (op == int64_t{14}) ||
      (op == int64_t{38}) ||
      (op == int64_t{39}) ||
      (op == int64_t{40}) ||
      (op == int64_t{41}) ||
      (op == int64_t{42}) ||
      (op == int64_t{43}) ||
      (op == int64_t{44}) ||
      (op == int64_t{45}) ||
      (op == int64_t{51}) ||
      (op == int64_t{186}) ||
      (op == int64_t{191}) ||
      (op == int64_t{267}) ||
      (op == int64_t{135}) ||
      (op == int64_t{136}) ||
      (op == int64_t{137}) ||
      (op == int64_t{142}) ||
      (op == int64_t{143}) ||
      (op == int64_t{144}) ||
      (op == int64_t{148}) ||
      (op == int64_t{183}) ||
      (op == int64_t{187}) ||
      (op == int64_t{188}) ||
      (op == int64_t{245}) ||
      (op == int64_t{246}) ||
      (op == int64_t{247}) ||
      (op == int64_t{248}) ||
      (op == int64_t{261})) {
      return xa_be_x64_pp_flags_dead_p(al_tail(xs), al_fx_sub(fuel, int64_t{1}));
    } else {
      return nullptr;
    }
  }
}

/// Scan a framed `no-tc`+`noguard` body collecting callee-saved regs referenced outside exact save/restore slots.
// local
[[nodiscard]] AlVal xa_be_x64_framed_used_cs(auto xs, auto save_m, auto used) {
  if (al_is_null(xs)) {
    return used;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((op == int64_t{2}) &&
      (al_nth(int64_t{2}, ins) == int64_t{5}) &&
      al_has(save_m, al_nth(int64_t{1}, ins)) &&
      (al_get(save_m, al_nth(int64_t{1}, ins)) == al_nth(int64_t{3}, ins))) {
      return xa_be_x64_framed_used_cs(al_tail(xs), save_m, used);
    } else if (al_equal(ins, sexp(int64_t{1}, int64_t{4}, int64_t{5})) ||
      al_equal(ins, sexp(int64_t{19}, int64_t{5})) ||
      al_equal(ins, sexp(int64_t{18}, int64_t{5}))) {
      return xa_be_x64_framed_used_cs(al_tail(xs), save_m, used);
    } else {
      return xa_be_x64_framed_used_cs(al_tail(xs), save_m, (used | xa_be_x64_crf_ins_cs_mask(ins)));
    }
  }
}

/// Rewrite a callee-saved reg `cs` to `r11` (11) across `xs` when exact CFG liveness proves `cs` is never live on
/// entry, never live across a returning call, and never interferes with `r11`. Returns rewritten `xs` or nil.
// local
[[nodiscard]] AlVal xa_be_x64_crf_demote_one(auto xs, auto cs, auto save_off, [[maybe_unused]] auto _lt_m, [[maybe_unused]] auto _acc) {
  const auto v = xa_air_list_to_vec(xs);
  const auto n = al_len(v);
  const auto lbl_m = al_if((n <= int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_be_x64_crf_lbl_idx(v, int64_t{0}, n, AlMap{}); });
  const auto rw = al_if(al_is_null(lbl_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_crf_fill_rw(v, int64_t{0}, n, cs, save_off, al_i64_vec_make(n, int64_t{0})); });
  const auto live_in = [&]() -> AlVal {
    if (al_is_null(rw)) {
      return nullptr;
    } else {
      return xa_be_x64_crf_lv_sweep(
        v,
        al_fx_sub(n, int64_t{1}),
        n,
        lbl_m,
        rw,
        al_i64_vec_make(n, int64_t{0}),
        int64_t{0},
        nullptr
      );
    }
  }();
  if ((!al_is_null(live_in)) &&
    (al_at_c<0>(live_in) == int64_t{0}) &&
    al_truthy(xa_be_x64_crf_no_conflict_p(v, int64_t{0}, n, lbl_m, rw, live_in))) {
    return xa_be_x64_crf_subst_all(xs, cs, save_off, al_put(AlMap{}, cs, int64_t{11}), nullptr);
  } else {
    return nullptr;
  }
}

/// Try to demote each callee-saved reg in `kept` to `r11` (eliminating `push`/`pop`); returns `(cons new-ir new-kept)`.
[[nodiscard]] AlVal xa_be_x64_crf_demote_loop(auto ir, auto kept, auto lt_m, auto acc_kept) {
  if (al_is_null(kept)) {
    return al_cons(ir, al_reverse(acc_kept));
  } else {
    const auto sv = al_head(kept);
    const auto dem = xa_be_x64_crf_demote_one(ir, al_tail(sv), al_head(sv), lt_m, nullptr);
    if (al_is_null(dem)) {
      return xa_be_x64_crf_demote_loop(ir, al_tail(kept), lt_m, al_cons(sv, acc_kept));
    } else {
      return xa_be_x64_crf_demote_loop(dem, al_tail(kept), lt_m, acc_kept);
    }
  }
}

/// Drop unused callee-saved saves/restores from a framed `no-tc`+`noguard` function and update its `(20 hdr)` tag.
// local
[[nodiscard]] AlVal xa_be_x64_framed_strip_cs(auto xs, auto drop_m, auto new_hdr, auto done_pro, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((!al_truthy(done_pro)) && (op == int64_t{20})) {
      return xa_be_x64_framed_strip_cs(
        al_tail(xs),
        drop_m,
        new_hdr,
        true,
        al_cons(al_list(int64_t{20}, new_hdr), acc)
      );
    } else if ((op == int64_t{3}) &&
      (al_nth(int64_t{1}, ins) == int64_t{5}) &&
      al_has(drop_m, al_nth(int64_t{3}, ins)) &&
      (al_get(drop_m, al_nth(int64_t{3}, ins)) == al_nth(int64_t{2}, ins))) {
      return xa_be_x64_framed_strip_cs(al_tail(xs), drop_m, new_hdr, done_pro, acc);
    } else if ((op == int64_t{2}) &&
      (al_nth(int64_t{2}, ins) == int64_t{5}) &&
      al_has(drop_m, al_nth(int64_t{1}, ins)) &&
      (al_get(drop_m, al_nth(int64_t{1}, ins)) == al_nth(int64_t{3}, ins))) {
      return xa_be_x64_framed_strip_cs(al_tail(xs), drop_m, new_hdr, done_pro, acc);
    } else {
      return xa_be_x64_framed_strip_cs(al_tail(xs), drop_m, new_hdr, done_pro, al_cons(ins, acc));
    }
  }
}

/// Build `cs -> off` map for unused saves (absent from `used-cs`) and `kept` `(reg-name . off)` pairs for hdr tag.
/// Names all 5 callee-saved GPRs (`rbx`, `r12`..`r15`) and returns nil if any kept register or `r12`/`r13` slot is unsupported.
// local
[[nodiscard]] AlVal xa_be_x64_framed_split_cs(auto saves, auto used_cs, auto drop_m, auto kept) {
  if (al_is_null(saves)) {
    return al_cons(drop_m, al_reverse(kept));
  } else {
    const auto sv = al_head(saves);
    const auto off = al_head(sv);
    const auto r = al_tail(sv);
    if ((used_cs & al_shl(int64_t{1}, r)) == int64_t{0}) {
      return xa_be_x64_framed_split_cs(al_tail(saves), used_cs, al_put(drop_m, r, off), kept);
    } else {
      const auto rn = [&]() -> AlVal {
        if (r == int64_t{3}) {
          return "rbx";
        } else if (r == int64_t{12}) {
          return "r12";
        } else if (r == int64_t{13}) {
          return "r13";
        } else if (r == int64_t{14}) {
          return "r14";
        } else if (r == int64_t{15}) {
          return "r15";
        } else {
          return nullptr;
        }
      }();
      const auto q = al_shr(al_fx_sub(int64_t{0}, off), int64_t{3});
      if (al_is_null(rn) ||
        (((r == int64_t{12}) || (r == int64_t{13})) &&
          ((!((off & int64_t{7}) == int64_t{0})) || (q < int64_t{2}) || (q > int64_t{6})))) {
        return nullptr;
      } else {
        return xa_be_x64_framed_split_cs(
          al_tail(saves),
          used_cs,
          drop_m,
          al_cons(al_cons(rn, off), kept)
        );
      }
    }
  }
}

/// Trim unused callee-saved saves/restores in a framed `no-tc`+`noguard` function (when `crf` could not fire).
[[nodiscard]] AlVal xa_be_x64_trim_framed_cs(auto ir) {
  const auto sp = xa_be_x64_fcs_split_pro(ir, nullptr);
  if (al_is_null(sp)) {
    return ir;
  } else {
    const auto saves = al_nth(int64_t{1}, sp);
    const auto sm = al_head(xa_be_x64_fcs_save_maps(saves, AlMap{}, AlMap{}));
    const auto used = xa_be_x64_framed_used_cs(al_nth(int64_t{2}, sp), sm, int64_t{0});
    const auto sd = xa_be_x64_framed_split_cs(saves, used, AlMap{}, nullptr);
    if (al_is_null(sd) || (al_len(al_head(sd)) == int64_t{0})) {
      return ir;
    } else {
      return xa_be_x64_framed_strip_cs(
        ir,
        al_head(sd),
        xa_be_x64_nhr_hdr_tag(al_tail(sd)),
        nullptr,
        nullptr
      );
    }
  }
}

/// True when GPR `r` (non-callee-saved caller reg) is dead at label `lbl`: the target returns a constant
/// (`mov r0, imm` / `xor r0, r0`) after optional callee-saved pops (`19`), `add rsp` (`11 4`), or rbp epilogue.
[[nodiscard]] AlVal xa_be_x64_pp_dead_at_lbl_p(auto r, auto lbl, auto lt_m, auto single_ret_p) {
  const auto tail = al_get(lt_m, lbl);
  if (al_is_null(tail) ||
    (r == int64_t{3}) ||
    (r == int64_t{4}) ||
    (r == int64_t{5}) ||
    (r == int64_t{12}) ||
    (r == int64_t{13}) ||
    (r == int64_t{14}) ||
    (r == int64_t{15})) {
    return nullptr;
  } else {
    return xa_be_x64_pp_const_ret_p(r, tail, int64_t{12}, single_ret_p);
  }
}

/// True when GPR `r` is a caller-saved scratch register never used as a SysV argument (only rax=0, r10=10, r11=11).
// local
[[nodiscard]] AlVal xa_be_x64_pp_non_arg_p(auto r) {
  return ((r == int64_t{0}) || (r == int64_t{10}) || (r == int64_t{11}));
}

/// Walk up to `fuel` instructions at a target checking that `r` is never read before `ret` or an overwrite of `r`.
[[nodiscard]] AlVal xa_be_x64_pp_const_ret_p(auto r, auto xs, int64_t fuel, auto single_ret_p) {
  if (al_is_null(xs) || (fuel <= int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (op == int64_t{21}) {
      if (al_truthy(single_ret_p)) {
        return (!(r == int64_t{0}));
      } else {
        return ((r == int64_t{10}) || (r == int64_t{11}));
      }
    } else if (((op == int64_t{7}) || (op == int64_t{9})) &&
      al_truthy(xa_be_x64_noreturn_rt_p(al_nth(int64_t{1}, ins)))) {
      return xa_be_x64_pp_non_arg_p(r);
    } else if ((op == int64_t{4}) && (al_head(al_tail(ins)) == r)) {
      return true;
    } else if (((op == int64_t{27}) || (op == int64_t{163})) &&
      (al_head(al_tail(ins)) == r) &&
      (al_nth(int64_t{2}, ins) == r)) {
      return true;
    } else if ((op == int64_t{4}) ||
      (((op == int64_t{27}) || (op == int64_t{163})) &&
        (al_head(al_tail(ins)) == al_nth(int64_t{2}, ins)))) {
      return xa_be_x64_pp_const_ret_p(r, al_tail(xs), al_fx_sub(fuel, int64_t{1}), single_ret_p);
    } else if ((op == int64_t{2}) &&
      (al_nth(int64_t{2}, ins) == int64_t{5}) &&
      (!(al_head(al_tail(ins)) == r))) {
      return xa_be_x64_pp_const_ret_p(r, al_tail(xs), al_fx_sub(fuel, int64_t{1}), single_ret_p);
    } else if ((op == int64_t{33}) && (!(al_head(al_tail(ins)) == r))) {
      return xa_be_x64_pp_const_ret_p(r, al_tail(xs), al_fx_sub(fuel, int64_t{1}), single_ret_p);
    } else if ((op == int64_t{190}) &&
      (!(al_nth(int64_t{1}, ins) == r)) &&
      (!(al_nth(int64_t{2}, ins) == r)) &&
      (!(al_nth(int64_t{3}, ins) == r))) {
      return xa_be_x64_pp_const_ret_p(r, al_tail(xs), al_fx_sub(fuel, int64_t{1}), single_ret_p);
    } else if (al_equal(ins, sexp(int64_t{1}, int64_t{4}, int64_t{5})) ||
      (op == int64_t{19}) ||
      ((op == int64_t{11}) && (al_head(al_tail(ins)) == int64_t{4}))) {
      return xa_be_x64_pp_const_ret_p(r, al_tail(xs), al_fx_sub(fuel, int64_t{1}), single_ret_p);
    } else {
      return nullptr;
    }
  }
}

/// True when the first non-label instruction at label `lbl` in `lt-m` immediately overwrites GPR `a` without reading it.
[[nodiscard]] AlVal xa_be_x64_pp_lbl_overwrites_p(auto a, auto lbl, auto lt_m) {
  return xa_be_x64_pp_first_ow_p(a, al_get(lt_m, lbl), int64_t{4});
}

/// Walk up to `fuel` leading labels/NOPs checking if the first real instruction overwrites `a` without reading `a`.
/// Single-base `[base+disp]` ops (`2, 14, 135`) check `base=(nth 2)`; indexed ops (`40, 42, 44, 120, 148, 187`) check both `base` and `idx`.
// local
[[nodiscard]] AlVal xa_be_x64_pp_first_ow_p(auto a, auto xs, int64_t fuel) {
  if (al_is_null(xs) || (fuel <= int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((op == int64_t{0}) || (op == int64_t{51}) || (op == int64_t{191}) || (op == int64_t{267})) {
      return xa_be_x64_pp_first_ow_p(a, al_tail(xs), al_fx_sub(fuel, int64_t{1}));
    } else if ((op == int64_t{4}) && (al_head(al_tail(ins)) == a)) {
      return true;
    } else if (((op == int64_t{27}) || (op == int64_t{163})) &&
      (al_head(al_tail(ins)) == a) &&
      (al_nth(int64_t{2}, ins) == a)) {
      return true;
    } else if (((op == int64_t{1}) ||
        (op == int64_t{2}) ||
        (op == int64_t{14}) ||
        (op == int64_t{38}) ||
        (op == int64_t{135}) ||
        (op == int64_t{143}) ||
        (op == int64_t{245}) ||
        (op == int64_t{261})) &&
      (al_head(al_tail(ins)) == a) &&
      (!(al_nth(int64_t{2}, ins) == a))) {
      return true;
    } else if (((op == int64_t{40}) ||
        (op == int64_t{42}) ||
        (op == int64_t{44}) ||
        (op == int64_t{120}) ||
        (op == int64_t{148}) ||
        (op == int64_t{187}) ||
        (op == int64_t{246}) ||
        (op == int64_t{247})) &&
      (al_head(al_tail(ins)) == a) &&
      (!(al_nth(int64_t{2}, ins) == a)) &&
      (!(al_nth(int64_t{3}, ins) == a))) {
      return true;
    } else {
      return nullptr;
    }
  }
}

/// Tail-recursive worklist proving GPR `a` is overwritten before any read along every `(xs . fuel)` branch path.
/// At `ret` (21) `r10`/`r11` are always dead; volatile non-return GPRs (`rcx,rdx,r8,r9`) are dead only when `single-ret-p` is true.
// local
[[nodiscard]] AlVal xa_be_x64_pp_ow_work(auto a, auto work, auto lt_m, auto single_ret_p) {
  if (al_is_null(work)) {
    return true;
  } else {
    const auto item = al_head(work);
    const auto xs = al_head(item);
    const auto fuel = al_tail(item);
    const auto rest_w = al_tail(work);
    if (al_is_null(xs) || (fuel <= int64_t{0})) {
      return nullptr;
    } else {
      const auto ins = al_head(xs);
      const auto op = al_head(ins);
      if ((op == int64_t{0}) ||
        (op == int64_t{51}) ||
        (op == int64_t{191}) ||
        (op == int64_t{267}) ||
        (op == int64_t{186})) {
        return xa_be_x64_pp_ow_work(
          a,
          al_cons(al_cons(al_tail(xs), al_fx_sub(fuel, int64_t{1})), rest_w),
          lt_m,
          single_ret_p
        );
      } else if (op == int64_t{21}) {
        if ((a == int64_t{10}) ||
          (a == int64_t{11}) ||
          (al_truthy(single_ret_p) &&
            ((a == int64_t{1}) || (a == int64_t{2}) || (a == int64_t{8}) || (a == int64_t{9})))) {
          return xa_be_x64_pp_ow_work(a, rest_w, lt_m, single_ret_p);
        } else {
          return nullptr;
        }
      } else if (((op == int64_t{7}) || (op == int64_t{9})) &&
        al_truthy(xa_be_x64_noreturn_rt_p(al_nth(int64_t{1}, ins)))) {
        if (al_truthy(xa_be_x64_pp_non_arg_p(a))) {
          return xa_be_x64_pp_ow_work(a, rest_w, lt_m, single_ret_p);
        } else {
          return nullptr;
        }
      } else if (((op == int64_t{7}) || (op == int64_t{8})) && al_has(lt_m, al_nth(int64_t{1}, ins))) {
        return xa_be_x64_pp_ow_work(
          a,
          al_cons(al_cons(al_get(lt_m, al_nth(int64_t{1}, ins)), al_fx_sub(fuel, int64_t{1})), rest_w),
          lt_m,
          single_ret_p
        );
      } else if ((((op == int64_t{1}) ||
            (op == int64_t{2}) ||
            (op == int64_t{14}) ||
            (op == int64_t{38}) ||
            (op == int64_t{135}) ||
            (op == int64_t{143}) ||
            (op == int64_t{245}) ||
            (op == int64_t{261})) &&
          (al_head(al_tail(ins)) == a) &&
          (!(al_nth(int64_t{2}, ins) == a))) ||
        (((op == int64_t{40}) ||
            (op == int64_t{42}) ||
            (op == int64_t{44}) ||
            (op == int64_t{120}) ||
            (op == int64_t{148}) ||
            (op == int64_t{187}) ||
            (op == int64_t{246}) ||
            (op == int64_t{247})) &&
          (al_head(al_tail(ins)) == a) &&
          (!(al_nth(int64_t{2}, ins) == a)) &&
          (!(al_nth(int64_t{3}, ins) == a))) ||
        ((op == int64_t{4}) && (al_head(al_tail(ins)) == a)) ||
        (((op == int64_t{27}) || (op == int64_t{163})) &&
          (al_head(al_tail(ins)) == a) &&
          (al_nth(int64_t{2}, ins) == a))) {
        return xa_be_x64_pp_ow_work(a, rest_w, lt_m, single_ret_p);
      } else if ((((op == int64_t{1}) ||
            (op == int64_t{2}) ||
            (op == int64_t{14}) ||
            (op == int64_t{38}) ||
            (op == int64_t{135}) ||
            (op == int64_t{143}) ||
            (op == int64_t{245}) ||
            (op == int64_t{261})) &&
          (!(al_head(al_tail(ins)) == a)) &&
          (!(al_nth(int64_t{2}, ins) == a))) ||
        (((op == int64_t{40}) ||
            (op == int64_t{42}) ||
            (op == int64_t{44}) ||
            (op == int64_t{120}) ||
            (op == int64_t{148}) ||
            (op == int64_t{187}) ||
            (op == int64_t{246}) ||
            (op == int64_t{247})) &&
          (!(al_head(al_tail(ins)) == a)) &&
          (!(al_nth(int64_t{2}, ins) == a)) &&
          (!(al_nth(int64_t{3}, ins) == a))) ||
        (((op == int64_t{4}) ||
            (op == int64_t{10}) ||
            (op == int64_t{11}) ||
            (op == int64_t{12}) ||
            (op == int64_t{13}) ||
            (op == int64_t{31}) ||
            (op == int64_t{32}) ||
            (op == int64_t{33}) ||
            (op == int64_t{34}) ||
            (op == int64_t{35}) ||
            (op == int64_t{36}) ||
            (op == int64_t{61}) ||
            (op == int64_t{62}) ||
            (op == int64_t{137}) ||
            (op == int64_t{138}) ||
            (op == int64_t{207}) ||
            (op == int64_t{266}) ||
            (op == int64_t{141}) ||
            (op == int64_t{142}) ||
            (op == int64_t{183})) &&
          (!(al_head(al_tail(ins)) == a))) ||
        ((op == int64_t{140}) && (!(al_nth(int64_t{2}, ins) == a))) ||
        (((op == int64_t{22}) ||
            (op == int64_t{25}) ||
            (op == int64_t{26}) ||
            (op == int64_t{27}) ||
            (op == int64_t{23}) ||
            (op == int64_t{24}) ||
            (op == int64_t{28}) ||
            (op == int64_t{163}) ||
            (op == int64_t{263})) &&
          (!(al_head(al_tail(ins)) == a)) &&
          (!(al_nth(int64_t{2}, ins) == a))) ||
        (((op == int64_t{3}) || (op == int64_t{39}) || (op == int64_t{136}) || (op == int64_t{144})) &&
          (!(al_head(al_tail(ins)) == a)) &&
          (!(al_nth(int64_t{3}, ins) == a))) ||
        (((op == int64_t{188}) || (op == int64_t{190}) || (op == int64_t{248})) &&
          (!(al_nth(int64_t{1}, ins) == a)) &&
          (!(al_nth(int64_t{2}, ins) == a)) &&
          (!(al_nth(int64_t{3}, ins) == a))) ||
        ((op == int64_t{77}) &&
          (!(al_head(al_tail(ins)) == a)) &&
          (!(al_nth(int64_t{2}, ins) == a)))) {
        return xa_be_x64_pp_ow_work(
          a,
          al_cons(al_cons(al_tail(xs), al_fx_sub(fuel, int64_t{1})), rest_w),
          lt_m,
          single_ret_p
        );
      } else if ((op == int64_t{5}) || (op == int64_t{6})) {
        const auto tgt = al_nth(int64_t{2}, ins);
        if (al_truthy(xa_be_x64_pp_dead_at_lbl_p(a, tgt, lt_m, single_ret_p)) ||
          al_truthy(xa_be_x64_pp_lbl_overwrites_p(a, tgt, lt_m))) {
          return xa_be_x64_pp_ow_work(
            a,
            al_cons(al_cons(al_tail(xs), al_fx_sub(fuel, int64_t{1})), rest_w),
            lt_m,
            single_ret_p
          );
        } else if ((fuel > int64_t{12}) && al_has(lt_m, tgt)) {
          return xa_be_x64_pp_ow_work(
            a,
            al_cons(al_cons(al_tail(xs), al_fx_sub(fuel, int64_t{1})), al_cons(al_cons(al_get(lt_m, tgt), al_fx_sub(fuel, int64_t{12})), rest_w)),
            lt_m,
            single_ret_p
          );
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }
  }
}

/// True when `xs` overwrites GPR `a` without reading it (conservative: only `r10`/`r11` dead at `ret`).
[[nodiscard]] AlVal xa_be_x64_pp_overwrites_soon_p(auto a, auto xs, auto lt_m, int64_t fuel) {
  return xa_be_x64_pp_ow_work(a, al_list(al_cons(xs, fuel)), lt_m, nullptr);
}

/// Single-return-aware variant: treats volatile non-return GPRs (`rcx,rdx,r8,r9`) as dead at `ret` only when `single-ret-p` is true.
[[nodiscard]] AlVal xa_be_x64_pp_overwrites_soon_sr_p(auto a, auto xs, auto lt_m, int64_t fuel, auto single_ret_p) {
  return xa_be_x64_pp_ow_work(a, al_list(al_cons(xs, fuel)), lt_m, single_ret_p);
}

/// True when `r` is dead at branch target `lbl` (either returning a constant or overwritten before any read).
[[nodiscard]] AlVal xa_be_x64_pp_dead_at_tgt_p(auto r, auto lbl, auto lt_m, auto single_ret_p) {
  return al_or(
    xa_be_x64_pp_dead_at_lbl_p(r, lbl, lt_m, single_ret_p),
    [&]() -> AlVal {
      return al_or(
        xa_be_x64_pp_lbl_overwrites_p(r, lbl, lt_m),
        [&]() -> AlVal {
          return xa_be_x64_pp_overwrites_soon_sr_p(r, al_get(lt_m, lbl), lt_m, int64_t{36}, single_ret_p);
        }
      );
    }
  );
}

/// Scan reversed cmod data list `xs` (up to `lim` items) for an immutable 16B constant pool entry matching `(lo, hi)`
/// whose label carries prefix `pfx` (`"xbx_dfk_"` or `"xbx_vb16_"`), returning the existing label or nil.
// local
[[nodiscard]] AlVal xa_be_x64_find_fp_pool_lbl(auto xs, auto lo, auto hi, auto pfx, auto lim) {
  if (al_is_null(xs) || (lim <= int64_t{0})) {
    return nullptr;
  } else {
    const auto d0 = al_head(xs);
    const auto r1 = al_tail(xs);
    if (al_is_pair(d0) &&
      al_eq(al_head(d0), int64_t{46}) &&
      al_equal(al_head(al_tail(d0)), hi) &&
      al_is_pair(r1) &&
      al_is_pair(al_head(r1)) &&
      al_eq(al_head(al_head(r1)), int64_t{46}) &&
      al_equal(al_head(al_tail(al_head(r1))), lo)) {
      const auto r2 = al_tail(r1);
      if (al_is_pair(r2) &&
        al_is_pair(al_head(r2)) &&
        al_eq(al_head(al_head(r2)), int64_t{0}) &&
        al_is_str(al_head(al_tail(al_head(r2)))) &&
        al_truthy([&]() -> AlVal {
          const auto p = al_string_find(al_head(al_tail(al_head(r2))), pfx, int64_t{0});
          return (al_is_int(p) && (p >= int64_t{0}));
        }()) &&
        al_is_pair(al_tail(r2)) &&
        al_equal(al_head(al_tail(r2)), sexp(int64_t{50}))) {
        return al_head(al_tail(al_head(r2)));
      } else {
        return xa_be_x64_find_fp_pool_lbl(r1, lo, hi, pfx, al_fx_sub(lim, int64_t{1}));
      }
    } else {
      return xa_be_x64_find_fp_pool_lbl(r1, lo, hi, pfx, al_fx_sub(lim, int64_t{1}));
    }
  }
}

/// Load a deduplicated 16-byte static data constant `(lo, hi)` into `xreg` via RIP-relative `movdqu` (op 180),
/// reusing any matching `pfx` pool slot already emitted in `cmod`.
[[nodiscard]] AlVal xa_be_x64_emit_pool_v16_load(auto lo, auto hi, auto pfx, auto xreg, auto st) {
  const auto hit = xa_be_x64_find_fp_pool_lbl(
    xa_cmod_xcmdata(al_nth(int64_t{2}, st)),
    lo,
    hi,
    pfx,
    int64_t{512}
  );
  if (!al_is_null(hit)) {
    return xa_be_x64_emit(al_list(int64_t{180}, xreg, hit), st);
  } else {
    const auto lp = xa_be_x64_new_data_lbl(pfx, st);
    const auto lbl = al_head(lp);
    const auto st1 = al_tail(lp);
    const auto cm1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = al_nth(int64_t{2}, st1);
      [[maybe_unused]] const auto _x_th_2 = xa_cmod_emit_data(al_list(int64_t{50}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_cmod_emit_data(al_list(int64_t{0}, lbl), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_cmod_emit_data(al_list(int64_t{46}, lo), _x_th_3);
      return xa_cmod_emit_data(al_list(int64_t{46}, hi), _x_th_4);
    }();
    return xa_be_x64_emit(
      al_list(int64_t{180}, xreg, lbl),
      al_list(al_nth(int64_t{0}, st1), al_nth(int64_t{1}, st1), cm1)
    );
  }
}

/// Materialize 64-bit IEEE-754 bits into `xreg`: `pxor` for +0.0 (never -0.0), else deduplicated RIP-relative `movdqu`.
[[nodiscard]] AlVal xa_be_x64_emit_f64_bits_xmm(auto bits, auto xreg, auto st) {
  if (al_equal(bits, int64_t{0})) {
    return xa_be_x64_emit(al_list(int64_t{168}, xreg, xreg), st);
  } else {
    return xa_be_x64_emit_pool_v16_load(bits, int64_t{0}, "xbx_dfk_", xreg, st);
  }
}

/// Load an AIR operand into `xreg`, pooling `imm-f` constants via `xa-be-x64-emit-f64-bits-xmm` and narrowing to f32
/// via `cvtsd2ss` when `ety` is `"f32"` (skipping `cvtsd2ss` for +0.0).
[[nodiscard]] AlVal xa_be_x64_load_op_xmm_pooled(auto op, auto ety, auto xreg, auto loc_map, auto vmap, auto fr, auto data_map, auto st) {
  if (al_eq(xa_air_v_op_tag(op), al_sym("imm-f"))) {
    const auto bits = xa_be_a64_imm_f_bits(xa_air_v_op_arg1(op));
    if (al_equal(bits, int64_t{0})) {
      return xa_be_x64_emit(al_list(int64_t{168}, xreg, xreg), st);
    } else {
      const auto st1 = xa_be_x64_emit_pool_v16_load(bits, int64_t{0}, "xbx_dfk_", xreg, st);
      if (al_equal(ety, "f32")) {
        return xa_be_x64_emit(al_list(int64_t{117}, xreg, xreg), st1);
      } else {
        return st1;
      }
    }
  } else {
    const auto st1 = xa_be_x64_load_op_xmm(op, xreg, loc_map, vmap, fr, data_map, st);
    if (al_equal(ety, "f32") && (!(al_eq(xa_air_v_op_tag(op), al_sym("var"))))) {
      return xa_be_x64_emit(al_list(int64_t{117}, xreg, xreg), st1);
    } else {
      return st1;
    }
  }
}

/// True when `ins` is a non-rbp SIB indexed load whose base or index register equals `r`.
// local
[[nodiscard]] AlVal xa_be_x64_dcl_sib_load_p(auto ins, auto r) {
  return al_and(
    al_is_pair(ins),
    [&]() -> AlVal {
      return al_and(
        [&]() -> AlVal {
          const auto xar_case_k = al_head(ins);
          if (al_is_int(xar_case_k)) {
            switch (al_int(xar_case_k)) {
              case int64_t{40}:
              case int64_t{42}:
              case int64_t{44}:
              case int64_t{120}:
              case int64_t{187}:
              case int64_t{246}:
              case int64_t{247}:
              {
                return true;
              }
              default: break;
            }
          }
          return nullptr;
        }(),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto b = al_nth(int64_t{2}, ins);
            const auto ix = al_nth(int64_t{3}, ins);
            return ((!(b == int64_t{5})) && (!(ix == int64_t{5})) && ((b == r) || (ix == r)));
          }();
        }
      );
    }
  );
}

/// True when `tgt` is safe as the inverted `(5 !cc tgt)` target from a cold stub's `(5/6 cc L); (7 tgt)`:
/// either a local label or a non-tail-guard `rt_*` runtime trap (never an external `xfn_*` function or `rt_tail_guard*`).
// local
[[nodiscard]] AlVal xa_be_x64_dcl_err_tgt_ok_p(auto tgt) {
  return al_or(
    xa_be_x64_peep_local_lbl_p(tgt),
    [&]() -> AlVal {
      return (al_is_str(tgt) &&
        (al_len(tgt) >= int64_t{4}) &&
        al_string_eq_at(tgt, int64_t{0}, "rt_") &&
        (!(al_equal(tgt, "rt_tail_guard"))) &&
        (!(al_equal(tgt, "rt_tail_guard_chk"))));
    }
  );
}

/// Scan IR to collect `(1 r s); (0 L); <sib-load(r)>` candidates where every jump to `L` is a backward `(7 L)` or
/// invertible `(5/6 cc L); (7 L_err)` (from an out-of-line cold stub placed after `L`, preserving `cold-first`).
// local
[[nodiscard]] AlVal xa_be_x64_dcl_scan(auto xs, auto cold_first, auto seen_m, auto bad_m, auto cjmp_m, auto cand_m) {
  if (al_is_null(xs)) {
    return std::vector<AlVal>{bad_m, cjmp_m, cand_m};
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    if ((op == int64_t{60}) || (op == int64_t{46})) {
      return nullptr;
    } else if (op == int64_t{0}) {
      return xa_be_x64_dcl_scan(
        r1,
        cold_first,
        al_put(seen_m, al_head(al_tail(ins)), true),
        bad_m,
        cjmp_m,
        cand_m
      );
    } else if (op == int64_t{7}) {
      const auto tgt = al_head(al_tail(ins));
      if (al_truthy(xa_be_x64_peep_local_lbl_p(tgt)) && al_has(seen_m, tgt)) {
        return xa_be_x64_dcl_scan(
          r1,
          cold_first,
          seen_m,
          bad_m,
          al_put(cjmp_m, tgt, al_fx_add(al_if(al_has(cjmp_m, tgt), [&]() { return al_get(cjmp_m, tgt); }, [&]() { return int64_t{0}; }), int64_t{1})),
          cand_m
        );
      } else {
        return xa_be_x64_dcl_scan(r1, cold_first, seen_m, al_put(bad_m, tgt, true), cjmp_m, cand_m);
      }
    } else if ((op == int64_t{5}) || (op == int64_t{6})) {
      const auto tgt = al_nth(int64_t{2}, ins);
      if (al_truthy(xa_be_x64_peep_local_lbl_p(tgt)) &&
        al_has(seen_m, tgt) &&
        al_truthy(xa_be_x64_invertible_cc_p(al_nth(int64_t{1}, ins))) &&
        al_is_pair(r1) &&
        (al_head(al_head(r1)) == int64_t{7}) &&
        al_truthy(xa_be_x64_dcl_err_tgt_ok_p(al_head(al_tail(al_head(r1)))))) {
        return xa_be_x64_dcl_scan(
          al_tail(r1),
          cold_first,
          seen_m,
          al_put(bad_m, al_head(al_tail(al_head(r1))), true),
          al_put(cjmp_m, tgt, al_fx_add(al_if(al_has(cjmp_m, tgt), [&]() { return al_get(cjmp_m, tgt); }, [&]() { return int64_t{0}; }), int64_t{1})),
          cand_m
        );
      } else {
        return xa_be_x64_dcl_scan(r1, cold_first, seen_m, al_put(bad_m, tgt, true), cjmp_m, cand_m);
      }
    } else if ((op == int64_t{15}) || (op == int64_t{16})) {
      return xa_be_x64_dcl_scan(
        r1,
        cold_first,
        seen_m,
        al_put(bad_m, al_nth(int64_t{2}, ins), true),
        cjmp_m,
        cand_m
      );
    } else if ((op == int64_t{8}) || (op == int64_t{9}) || (op == int64_t{17}) || (op == int64_t{47})) {
      return xa_be_x64_dcl_scan(
        r1,
        cold_first,
        seen_m,
        al_put(bad_m, al_head(al_tail(ins)), true),
        cjmp_m,
        cand_m
      );
    } else if ((op == int64_t{1}) &&
      al_is_pair(r1) &&
      (al_head(al_head(r1)) == int64_t{0}) &&
      al_is_pair(al_tail(r1))) {
      const auto r = al_nth(int64_t{1}, ins);
      const auto s = al_nth(int64_t{2}, ins);
      const auto lbl = al_head(al_tail(al_head(r1)));
      const auto ld = al_head(al_tail(r1));
      if ((!(r == s)) &&
        (!(r == int64_t{4})) &&
        (!(r == int64_t{5})) &&
        (!(s == int64_t{4})) &&
        (!(s == int64_t{5})) &&
        al_truthy(xa_be_x64_peep_local_lbl_p(lbl)) &&
        (!(al_equal(al_head(r1), cold_first))) &&
        (!(al_equal(lbl, cold_first))) &&
        al_truthy(xa_be_x64_dcl_sib_load_p(ld, r))) {
        return xa_be_x64_dcl_scan(
          r1,
          cold_first,
          seen_m,
          al_if(al_has(cand_m, lbl), [&]() { return al_put(bad_m, lbl, true); }, [&]() { return bad_m; }),
          cjmp_m,
          al_put(cand_m, lbl, ld)
        );
      } else {
        return xa_be_x64_dcl_scan(r1, cold_first, seen_m, bad_m, cjmp_m, cand_m);
      }
    } else {
      return xa_be_x64_dcl_scan(r1, cold_first, seen_m, bad_m, cjmp_m, cand_m);
    }
  }
}

/// Build `lbl -> (ld . fresh-lbl)` map using module-unique `.Ldcl_<lbl>` names for 1..2 backward stub returns.
// local
[[nodiscard]] AlVal xa_be_x64_dcl_keep(auto ks, auto bad_m, auto cjmp_m, auto cand_m, auto keep_m) {
  if (al_is_null(ks)) {
    return keep_m;
  } else {
    const auto lbl = al_head(ks);
    const auto cnt = al_if(al_has(cjmp_m, lbl), [&]() { return al_get(cjmp_m, lbl); }, [&]() { return int64_t{0}; });
    if ((!(al_has(bad_m, lbl))) && (cnt >= int64_t{1}) && (cnt <= int64_t{2})) {
      return xa_be_x64_dcl_keep(
        al_tail(ks),
        bad_m,
        cjmp_m,
        cand_m,
        al_put(keep_m, lbl, al_cons(al_get(cand_m, lbl), al_cat(".Ldcl_", al_str(lbl))))
      );
    } else {
      return xa_be_x64_dcl_keep(al_tail(ks), bad_m, cjmp_m, cand_m, keep_m);
    }
  }
}

/// Rewrite `(0 L); ld` to `ld; (0 L_new)`, `(7 L)` to `ld; (7 L_new)`, and `(5/6 cc L); (7 L_err)` to
/// `(5 !cc L_err); ld; (7 L_new)`, widening short branches (6 -> 5, 8 -> 7) so added bytes stay within rel32 range.
// local
[[nodiscard]] AlVal xa_be_x64_dcl_rw(auto xs, auto keep_m, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    if ((op == int64_t{0}) &&
      al_has(keep_m, al_head(al_tail(ins))) &&
      al_is_pair(r1) &&
      al_equal(al_head(r1), al_head(al_get(keep_m, al_head(al_tail(ins)))))) {
      const auto ent = al_get(keep_m, al_head(al_tail(ins)));
      return xa_be_x64_dcl_rw(
        al_tail(r1),
        keep_m,
        al_cons(al_list(int64_t{0}, al_tail(ent)), al_cons(al_head(ent), acc))
      );
    } else if ((op == int64_t{7}) && al_has(keep_m, al_head(al_tail(ins)))) {
      const auto ent = al_get(keep_m, al_head(al_tail(ins)));
      return xa_be_x64_dcl_rw(
        r1,
        keep_m,
        al_cons(al_list(int64_t{7}, al_tail(ent)), al_cons(al_head(ent), acc))
      );
    } else if (((op == int64_t{5}) || (op == int64_t{6})) &&
      al_has(keep_m, al_nth(int64_t{2}, ins)) &&
      al_is_pair(r1) &&
      (al_head(al_head(r1)) == int64_t{7})) {
      const auto ent = al_get(keep_m, al_nth(int64_t{2}, ins));
      const auto inv = al_list(
        int64_t{5},
        xa_be_x64_invert_cc(al_nth(int64_t{1}, ins)),
        al_head(al_tail(al_head(r1)))
      );
      return xa_be_x64_dcl_rw(
        al_tail(r1),
        keep_m,
        al_cons(al_list(int64_t{7}, al_tail(ent)), al_cons(al_head(ent), al_cons(inv, acc)))
      );
    } else if (op == int64_t{6}) {
      return xa_be_x64_dcl_rw(
        r1,
        keep_m,
        al_cons(al_list(int64_t{5}, al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins)), acc)
      );
    } else if (op == int64_t{8}) {
      return xa_be_x64_dcl_rw(r1, keep_m, al_cons(al_list(int64_t{7}, al_head(al_tail(ins))), acc));
    } else {
      return xa_be_x64_dcl_rw(r1, keep_m, al_cons(ins, acc));
    }
  }
}

/// Update `ref-m` by replacing each duplicated cold-join label with its fresh post-load label.
// local
[[nodiscard]] AlVal xa_be_x64_dcl_refs(auto ks, auto keep_m, auto ref_m) {
  if (al_is_null(ks) || (!al_is_map(ref_m))) {
    return ref_m;
  } else {
    const auto lbl = al_head(ks);
    return xa_be_x64_dcl_refs(
      al_tail(ks),
      keep_m,
      al_put(al_del(ref_m, lbl), al_tail(al_get(keep_m, lbl)), true)
    );
  }
}

/// Duplicate a single hot-path SIB load into 1..2 cold stub return edges so hot `(1 r s); (0 L); ld(r)` fuses to `ld(s)`.
/// Returns `(new-ir . new-ref-m)`.
[[nodiscard]] AlVal xa_be_x64_lv_dup_cold_load(auto ir_list, auto ref_m, auto cold_first) {
  if (al_is_null(ir_list) || al_is_null(ref_m)) {
    return al_cons(ir_list, ref_m);
  } else {
    const auto sc = xa_be_x64_dcl_scan(ir_list, cold_first, AlMap{}, AlMap{}, AlMap{}, AlMap{});
    if (al_is_null(sc) || (al_len(al_at_c<2>(sc)) == int64_t{0})) {
      return al_cons(ir_list, ref_m);
    } else {
      const auto km = xa_be_x64_dcl_keep(
        al_map_keys(al_at_c<2>(sc)),
        al_at_c<0>(sc),
        al_at_c<1>(sc),
        al_at_c<2>(sc),
        AlMap{}
      );
      if (al_len(km) == int64_t{0}) {
        return al_cons(ir_list, ref_m);
      } else {
        return al_cons(xa_be_x64_dcl_rw(ir_list, km, nullptr), xa_be_x64_dcl_refs(al_map_keys(km), km, ref_m));
      }
    }
  }
}

/// Return `(gc-lo . init-bad-m)` from the function prologue (`push rbp; mov rbp, rsp; push N`), seeding `init-bad-m`
/// with NHR `r12`/`r13` save slots for `0x5A5A5A__` headers, or nil (fail-closed) when no canonical prologue is found.
// local
[[nodiscard]] AlVal xa_be_x64_lv_pro_gc_lo(auto xs, auto lim) {
  if (al_is_null(xs) || (lim <= int64_t{0})) {
    return nullptr;
  } else if (al_equal(al_head(xs), sexp(int64_t{18}, int64_t{5})) &&
    al_is_pair(al_tail(xs)) &&
    al_equal(al_head(al_tail(xs)), sexp(int64_t{1}, int64_t{5}, int64_t{4})) &&
    al_is_pair(al_tail(al_tail(xs))) &&
    (al_head(al_nth(int64_t{2}, xs)) == int64_t{20}) &&
    al_is_int(al_head(al_tail(al_nth(int64_t{2}, xs))))) {
    const auto n = al_head(al_tail(al_nth(int64_t{2}, xs)));
    if ((n >= int64_t{1515870720}) && (n <= int64_t{1515870975})) {
      return al_cons(int64_t{-8}, xa_be_x64_dss_nhr_mark(n, AlMap{}));
    } else if ((n >= int64_t{0}) && (n <= int64_t{100000})) {
      return al_cons(al_fx_sub(int64_t{-8}, al_fx_mul(int64_t{8}, n)), AlMap{});
    } else {
      return nullptr;
    }
  } else {
    return xa_be_x64_lv_pro_gc_lo(al_tail(xs), al_fx_sub(lim, int64_t{1}));
  }
}

/// Mark every 8-byte aligned offset overlapping `[off, off + w - 1]` in `bad-m`.
// local
[[nodiscard]] AlVal xa_be_x64_lv_mark_bad_span(auto off, auto w, auto bad_m) {
  const auto lo = (off & int64_t{-8});
  const auto hi = (al_fx_add(off, al_fx_sub(w, int64_t{1})) & int64_t{-8});
  return xa_be_x64_lv_mark_bad_loop(lo, hi, bad_m);
}

/// Tail-recursive range-fill helper for `xa-be-x64-lv-mark-bad-span`.
// local
[[nodiscard]] AlVal xa_be_x64_lv_mark_bad_loop(auto cur, auto hi, auto bad_m) {
  if (cur > hi) {
    return bad_m;
  } else {
    return xa_be_x64_lv_mark_bad_loop(al_fx_add(cur, int64_t{8}), hi, al_put(bad_m, cur, true));
  }
}

/// Prescan `xs` for strictly block-local 1-to-1 store->single-load raw stack slots (`off < gc-lo`, `off >= safe-min`).
/// Fails closed (returns nil) if `rbp` escapes into `[safe-min, gc-lo)` via `lea`, the frame header is written, or an
/// unknown op touches `rbp`. Same-block aligned 8-byte `movsd` (`96`/`95`) scratch uses on `tmp0..tmp3` stay block-local
/// without poisoning GPR emergency-scratch elimination on that slot.
// local
[[nodiscard]] AlVal xa_be_x64_lv_ls_scan(auto xs, auto gc_lo, auto safe_min, auto defd_m, auto read_m, auto bad_m) {
  if (al_is_null(xs)) {
    return xa_be_x64_lv_ls_filter(al_map_keys(read_m), bad_m, AlMap{});
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    if ((op == int64_t{0}) ||
      (op == int64_t{5}) ||
      (op == int64_t{6}) ||
      (op == int64_t{7}) ||
      (op == int64_t{8}) ||
      (op == int64_t{9}) ||
      (op == int64_t{21}) ||
      (op == int64_t{59}) ||
      (op == int64_t{60})) {
      return xa_be_x64_lv_ls_scan(r1, gc_lo, safe_min, AlMap{}, read_m, bad_m);
    } else if ((op == int64_t{3}) && (al_nth(int64_t{1}, ins) == int64_t{5})) {
      const auto off = al_nth(int64_t{2}, ins);
      if ((off <= int64_t{-1}) && (off >= int64_t{-15})) {
        return nullptr;
      } else if ((off < gc_lo) &&
        (off >= safe_min) &&
        ((off & int64_t{7}) == int64_t{0}) &&
        (!(al_has(bad_m, off)))) {
        return xa_be_x64_lv_ls_scan(
          r1,
          gc_lo,
          safe_min,
          al_put(defd_m, off, al_sym("gpr")),
          read_m,
          bad_m
        );
      } else {
        return xa_be_x64_lv_ls_scan(
          r1,
          gc_lo,
          safe_min,
          defd_m,
          read_m,
          xa_be_x64_lv_mark_bad_span(off, int64_t{8}, bad_m)
        );
      }
    } else if ((op == int64_t{2}) && (al_nth(int64_t{2}, ins) == int64_t{5})) {
      const auto off = al_nth(int64_t{3}, ins);
      if ((off < gc_lo) &&
        (off >= safe_min) &&
        ((off & int64_t{7}) == int64_t{0}) &&
        al_eq(al_get(defd_m, off), al_sym("gpr")) &&
        (!(al_has(bad_m, off)))) {
        return xa_be_x64_lv_ls_scan(
          r1,
          gc_lo,
          safe_min,
          al_del(defd_m, off),
          al_put(read_m, off, true),
          bad_m
        );
      } else {
        return xa_be_x64_lv_ls_scan(
          r1,
          gc_lo,
          safe_min,
          al_del(defd_m, off),
          read_m,
          xa_be_x64_lv_mark_bad_span(off, int64_t{8}, bad_m)
        );
      }
    } else if ((op == int64_t{96}) && (al_nth(int64_t{1}, ins) == int64_t{5})) {
      const auto off = al_nth(int64_t{2}, ins);
      if ((off <= int64_t{-1}) && (off >= int64_t{-15})) {
        return nullptr;
      } else if ((off < gc_lo) &&
        (off >= safe_min) &&
        ((off & int64_t{7}) == int64_t{0}) &&
        (!(al_has(bad_m, off)))) {
        return xa_be_x64_lv_ls_scan(
          r1,
          gc_lo,
          safe_min,
          al_put(defd_m, off, al_sym("xmm")),
          read_m,
          bad_m
        );
      } else {
        return xa_be_x64_lv_ls_scan(
          r1,
          gc_lo,
          safe_min,
          defd_m,
          read_m,
          xa_be_x64_lv_mark_bad_span(off, int64_t{8}, bad_m)
        );
      }
    } else if ((op == int64_t{95}) && (al_nth(int64_t{2}, ins) == int64_t{5})) {
      const auto off = al_nth(int64_t{3}, ins);
      if ((off < gc_lo) &&
        (off >= safe_min) &&
        ((off & int64_t{7}) == int64_t{0}) &&
        al_eq(al_get(defd_m, off), al_sym("xmm")) &&
        (!(al_has(bad_m, off)))) {
        return xa_be_x64_lv_ls_scan(r1, gc_lo, safe_min, al_del(defd_m, off), read_m, bad_m);
      } else {
        return xa_be_x64_lv_ls_scan(
          r1,
          gc_lo,
          safe_min,
          al_del(defd_m, off),
          read_m,
          xa_be_x64_lv_mark_bad_span(off, int64_t{8}, bad_m)
        );
      }
    } else if ((op == int64_t{14}) && (al_nth(int64_t{2}, ins) == int64_t{5})) {
      const auto off = al_nth(int64_t{3}, ins);
      if ((off >= gc_lo) || (off < safe_min)) {
        return xa_be_x64_lv_ls_scan(r1, gc_lo, safe_min, defd_m, read_m, bad_m);
      } else {
        return nullptr;
      }
    } else if ((op == int64_t{148}) &&
      ((al_nth(int64_t{2}, ins) == int64_t{5}) || (al_nth(int64_t{3}, ins) == int64_t{5}))) {
      return nullptr;
    } else if (al_equal(ins, sexp(int64_t{18}, int64_t{5})) ||
      al_equal(ins, sexp(int64_t{19}, int64_t{5})) ||
      al_equal(ins, sexp(int64_t{1}, int64_t{5}, int64_t{4})) ||
      al_equal(ins, sexp(int64_t{1}, int64_t{4}, int64_t{5}))) {
      return xa_be_x64_lv_ls_scan(r1, gc_lo, safe_min, defd_m, read_m, bad_m);
    } else if (((op == int64_t{38}) ||
        (op == int64_t{135}) ||
        (op == int64_t{143}) ||
        (op == int64_t{245}) ||
        (op == int64_t{261})) &&
      (al_nth(int64_t{2}, ins) == int64_t{5})) {
      return xa_be_x64_lv_ls_scan(
        r1,
        gc_lo,
        safe_min,
        defd_m,
        read_m,
        xa_be_x64_lv_mark_bad_span(al_nth(int64_t{3}, ins), int64_t{8}, bad_m)
      );
    } else if (((op == int64_t{39}) ||
        (op == int64_t{136}) ||
        (op == int64_t{142}) ||
        (op == int64_t{144})) &&
      (al_nth(int64_t{1}, ins) == int64_t{5})) {
      const auto off = al_nth(int64_t{2}, ins);
      if ((off <= int64_t{-1}) && (off >= int64_t{-15})) {
        return nullptr;
      } else {
        return xa_be_x64_lv_ls_scan(
          r1,
          gc_lo,
          safe_min,
          defd_m,
          read_m,
          xa_be_x64_lv_mark_bad_span(off, int64_t{8}, bad_m)
        );
      }
    } else if (((op == int64_t{81}) ||
        (op == int64_t{97}) ||
        (op == int64_t{106}) ||
        (op == int64_t{111}) ||
        (op == int64_t{114}) ||
        (op == int64_t{121}) ||
        (op == int64_t{126}) ||
        (op == int64_t{127}) ||
        (op == int64_t{134}) ||
        (op == int64_t{171})) &&
      (al_nth(int64_t{2}, ins) == int64_t{5})) {
      return xa_be_x64_lv_ls_scan(
        r1,
        gc_lo,
        safe_min,
        defd_m,
        read_m,
        xa_be_x64_lv_mark_bad_span(al_nth(int64_t{3}, ins), int64_t{32}, bad_m)
      );
    } else if (((op == int64_t{98}) ||
        (op == int64_t{107}) ||
        (op == int64_t{115}) ||
        (op == int64_t{122}) ||
        (op == int64_t{128}) ||
        (op == int64_t{151})) &&
      (al_nth(int64_t{1}, ins) == int64_t{5})) {
      const auto off = al_nth(int64_t{2}, ins);
      if ((off <= int64_t{-1}) && (off >= int64_t{-39})) {
        return nullptr;
      } else {
        return xa_be_x64_lv_ls_scan(
          r1,
          gc_lo,
          safe_min,
          defd_m,
          read_m,
          xa_be_x64_lv_mark_bad_span(off, int64_t{32}, bad_m)
        );
      }
    } else if (((op == int64_t{40}) ||
        (op == int64_t{42}) ||
        (op == int64_t{44}) ||
        (op == int64_t{120}) ||
        (op == int64_t{187}) ||
        (op == int64_t{246}) ||
        (op == int64_t{247}) ||
        (op == int64_t{196}) ||
        (op == int64_t{197}) ||
        (op == int64_t{210})) &&
      ((al_nth(int64_t{2}, ins) == int64_t{5}) || (al_nth(int64_t{3}, ins) == int64_t{5}))) {
      return nullptr;
    } else if (((op == int64_t{41}) ||
        (op == int64_t{43}) ||
        (op == int64_t{45}) ||
        (op == int64_t{188}) ||
        (op == int64_t{190}) ||
        (op == int64_t{211}) ||
        (op == int64_t{248})) &&
      ((al_nth(int64_t{1}, ins) == int64_t{5}) || (al_nth(int64_t{2}, ins) == int64_t{5}))) {
      return nullptr;
    } else if ((!((xa_be_x64_lv_step(ins, int64_t{0}, nullptr, nullptr, nullptr, int64_t{0}) & int64_t{32}) == int64_t{0})) ||
      ((xa_be_x64_lv_step(ins, int64_t{131071}, nullptr, nullptr, nullptr, int64_t{65535}) & int64_t{32}) == int64_t{0})) {
      return nullptr;
    } else {
      return xa_be_x64_lv_ls_scan(r1, gc_lo, safe_min, defd_m, read_m, bad_m);
    }
  }
}

/// True when block-local raw slot `off` is never read in the remaining block suffix `xs` before overwrite or segment end.
[[nodiscard]] AlVal xa_be_x64_lv_local_slot_dead_p(auto xs, auto off) {
  if (al_is_null(xs)) {
    return true;
  } else {
    const auto x = al_head(xs);
    const auto op = al_head(x);
    if (((op == int64_t{2}) || (op == int64_t{95})) &&
      (al_nth(int64_t{2}, x) == int64_t{5}) &&
      (al_nth(int64_t{3}, x) == off)) {
      return nullptr;
    } else if (((op == int64_t{3}) || (op == int64_t{96})) &&
      (al_nth(int64_t{1}, x) == int64_t{5}) &&
      (al_nth(int64_t{2}, x) == off)) {
      return true;
    } else if ((op == int64_t{0}) ||
      (op == int64_t{5}) ||
      (op == int64_t{6}) ||
      (op == int64_t{7}) ||
      (op == int64_t{8}) ||
      (op == int64_t{9}) ||
      (op == int64_t{21}) ||
      (op == int64_t{59}) ||
      (op == int64_t{60})) {
      return true;
    } else {
      return xa_be_x64_lv_local_slot_dead_p(al_tail(xs), off);
    }
  }
}

/// Keep only offsets in `ks` absent from `bad-m` (returning nil when none qualify).
// local
[[nodiscard]] AlVal xa_be_x64_lv_ls_filter(auto ks, auto bad_m, auto acc) {
  if (al_is_null(ks)) {
    if (al_len(acc) == int64_t{0}) {
      return nullptr;
    } else {
      return acc;
    }
  } else {
    return xa_be_x64_lv_ls_filter(
      al_tail(ks),
      bad_m,
      al_if(al_has(bad_m, al_head(ks)), [&]() { return acc; }, [&]() { return al_put(acc, al_head(ks), true); })
    );
  }
}

/// Compute the map of strictly block-local 1-to-1 raw scratch slots for `ir-list`, or nil when none exist.
[[nodiscard]] AlVal xa_be_x64_lv_local_slots(auto ir_list, auto safe_slot_min) {
  if (al_is_null(safe_slot_min) || (safe_slot_min >= int64_t{0}) || al_is_null(ir_list)) {
    return nullptr;
  } else {
    const auto pro = xa_be_x64_lv_pro_gc_lo(ir_list, int64_t{16});
    if (al_is_null(pro) || (al_head(pro) >= int64_t{0})) {
      return nullptr;
    } else {
      return xa_be_x64_lv_ls_scan(
        ir_list,
        al_head(pro),
        safe_slot_min,
        AlMap{},
        AlMap{},
        al_tail(pro)
      );
    }
  }
}

/// True when `r` is one of the 8 SysV caller-saved scratch GPRs (`rax, rcx, rdx, rsi, rdi, r8, r9, r10`).
[[nodiscard]] AlVal xa_be_x64_lv_caller_gpr_p(auto r) {
  return ((r == int64_t{0}) ||
    (r == int64_t{1}) ||
    (r == int64_t{2}) ||
    (r == int64_t{6}) ||
    (r == int64_t{7}) ||
    (r == int64_t{8}) ||
    (r == int64_t{9}) ||
    (r == int64_t{10}));
}

/// True when `ins` unconditionally overwrites `r` without reading `r`'s prior value.
// local
[[nodiscard]] AlVal xa_be_x64_lv_ovw_no_read_p(auto ins, auto r) {
  const auto xar_case_k = al_head(ins);
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{4}:
      case int64_t{16}:
      {
        return (al_nth(int64_t{1}, ins) == r);
      }
      case int64_t{1}:
      case int64_t{2}:
      case int64_t{14}:
      case int64_t{38}:
      case int64_t{56}:
      case int64_t{135}:
      case int64_t{143}:
      case int64_t{189}:
      case int64_t{245}:
      case int64_t{261}:
      {
        return ((al_nth(int64_t{1}, ins) == r) && (!(al_nth(int64_t{2}, ins) == r)));
      }
      case int64_t{40}:
      case int64_t{42}:
      case int64_t{44}:
      case int64_t{120}:
      case int64_t{148}:
      case int64_t{187}:
      case int64_t{246}:
      case int64_t{247}:
      {
        return ((al_nth(int64_t{1}, ins) == r) &&
          (!(al_nth(int64_t{2}, ins) == r)) &&
          (!(al_nth(int64_t{3}, ins) == r)));
      }
      case int64_t{77}:
      {
        return ((al_nth(int64_t{1}, ins) == r) && (!(al_nth(int64_t{2}, ins) == r)));
      }
      case int64_t{145}:
      {
        return ((al_nth(int64_t{2}, ins) == r) && (!(al_nth(int64_t{3}, ins) == r)));
      }
      case int64_t{163}:
      {
        return ((al_nth(int64_t{1}, ins) == r) && (al_nth(int64_t{2}, ins) == r));
      }
      default: break;
    }
  }
  return nullptr;
}

/// Return the GPR read/write bitmask of an explicit-operand instruction safe for emergency-scratch register renaming
/// away from `[rbp+off]`, or -1 if disallowed. Excludes `op 15` (`lea rip`) to preserve MIR label-escape invariants.
// local
[[nodiscard]] AlVal xa_be_x64_lv_emg_rw_mask(auto ins, auto off) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{1}:
      case int64_t{22}:
      case int64_t{23}:
      case int64_t{24}:
      case int64_t{25}:
      case int64_t{26}:
      case int64_t{27}:
      case int64_t{28}:
      case int64_t{263}:
      case int64_t{37}:
      case int64_t{56}:
      case int64_t{77}:
      case int64_t{163}:
      case int64_t{189}:
      {
        return (al_shl(int64_t{1}, al_nth(int64_t{1}, ins)) | al_shl(int64_t{1}, al_nth(int64_t{2}, ins)));
      }
      case int64_t{4}:
      case int64_t{10}:
      case int64_t{11}:
      case int64_t{12}:
      case int64_t{16}:
      case int64_t{31}:
      case int64_t{32}:
      case int64_t{33}:
      case int64_t{34}:
      case int64_t{35}:
      case int64_t{36}:
      case int64_t{61}:
      case int64_t{62}:
      case int64_t{141}:
      {
        return al_shl(int64_t{1}, al_nth(int64_t{1}, ins));
      }
      case int64_t{140}:
      {
        return al_shl(int64_t{1}, al_nth(int64_t{2}, ins));
      }
      case int64_t{145}:
      {
        return (al_shl(int64_t{1}, al_nth(int64_t{2}, ins)) | al_shl(int64_t{1}, al_nth(int64_t{3}, ins)));
      }
      case int64_t{2}:
      case int64_t{38}:
      case int64_t{135}:
      case int64_t{143}:
      case int64_t{245}:
      case int64_t{261}:
      {
        if ((al_nth(int64_t{2}, ins) == int64_t{5}) &&
          (al_nth(int64_t{3}, ins) <= al_fx_add(off, int64_t{7})) &&
          (al_nth(int64_t{3}, ins) >= al_fx_sub(off, int64_t{7}))) {
          return int64_t{-1};
        } else {
          return (al_shl(int64_t{1}, al_nth(int64_t{1}, ins)) | al_shl(int64_t{1}, al_nth(int64_t{2}, ins)));
        }
      }
      case int64_t{14}:
      {
        if (al_nth(int64_t{2}, ins) == int64_t{5}) {
          return int64_t{-1};
        } else {
          return (al_shl(int64_t{1}, al_nth(int64_t{1}, ins)) | al_shl(int64_t{1}, al_nth(int64_t{2}, ins)));
        }
      }
      case int64_t{3}:
      case int64_t{39}:
      case int64_t{136}:
      case int64_t{144}:
      {
        if ((al_nth(int64_t{1}, ins) == int64_t{5}) &&
          (al_nth(int64_t{2}, ins) <= al_fx_add(off, int64_t{7})) &&
          (al_nth(int64_t{2}, ins) >= al_fx_sub(off, int64_t{7}))) {
          return int64_t{-1};
        } else {
          return (al_shl(int64_t{1}, al_nth(int64_t{1}, ins)) | al_shl(int64_t{1}, al_nth(int64_t{3}, ins)));
        }
      }
      case int64_t{142}:
      {
        if ((al_nth(int64_t{1}, ins) == int64_t{5}) &&
          (al_nth(int64_t{2}, ins) <= al_fx_add(off, int64_t{7})) &&
          (al_nth(int64_t{2}, ins) >= al_fx_sub(off, int64_t{7}))) {
          return int64_t{-1};
        } else {
          return al_shl(int64_t{1}, al_nth(int64_t{1}, ins));
        }
      }
      case int64_t{40}:
      case int64_t{42}:
      case int64_t{44}:
      case int64_t{120}:
      case int64_t{148}:
      case int64_t{187}:
      case int64_t{246}:
      case int64_t{247}:
      {
        if ((al_nth(int64_t{2}, ins) == int64_t{5}) || (al_nth(int64_t{3}, ins) == int64_t{5})) {
          return int64_t{-1};
        } else {
          return (al_shl(int64_t{1}, al_nth(int64_t{1}, ins)) | (al_shl(int64_t{1}, al_nth(int64_t{2}, ins)) | al_shl(int64_t{1}, al_nth(int64_t{3}, ins))));
        }
      }
      case int64_t{41}:
      case int64_t{43}:
      case int64_t{45}:
      case int64_t{188}:
      case int64_t{248}:
      {
        if ((al_nth(int64_t{1}, ins) == int64_t{5}) || (al_nth(int64_t{2}, ins) == int64_t{5})) {
          return int64_t{-1};
        } else {
          return (al_shl(int64_t{1}, al_nth(int64_t{1}, ins)) | (al_shl(int64_t{1}, al_nth(int64_t{2}, ins)) | al_shl(int64_t{1}, al_nth(int64_t{3}, ins))));
        }
      }
      default: break;
    }
  }
  return int64_t{-1};
}

/// Substitute GPR `r` with caller-saved GPR `f` in an instruction approved by `xa-be-x64-lv-emg-rw-mask`.
// local
[[nodiscard]] AlVal xa_be_x64_lv_emg_sub_ins(auto ins, auto r, auto f) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{4}:
      case int64_t{10}:
      case int64_t{11}:
      case int64_t{12}:
      case int64_t{15}:
      case int64_t{16}:
      case int64_t{31}:
      case int64_t{32}:
      case int64_t{33}:
      case int64_t{34}:
      case int64_t{35}:
      case int64_t{36}:
      case int64_t{61}:
      case int64_t{62}:
      case int64_t{141}:
      {
        if (al_nth(int64_t{1}, ins) == r) {
          return al_cons(op, al_cons(f, al_tail(al_tail(ins))));
        } else {
          return ins;
        }
      }
      case int64_t{140}:
      {
        if (al_nth(int64_t{2}, ins) == r) {
          return al_list(int64_t{140}, al_nth(int64_t{1}, ins), f);
        } else {
          return ins;
        }
      }
      case int64_t{1}:
      case int64_t{22}:
      case int64_t{23}:
      case int64_t{24}:
      case int64_t{25}:
      case int64_t{26}:
      case int64_t{27}:
      case int64_t{28}:
      case int64_t{263}:
      case int64_t{37}:
      case int64_t{56}:
      case int64_t{163}:
      case int64_t{189}:
      {
        const auto a = al_nth(int64_t{1}, ins);
        const auto b = al_nth(int64_t{2}, ins);
        if ((a == r) || (b == r)) {
          return al_list(
            op,
            al_if((a == r), [&]() { return f; }, [&]() { return a; }),
            al_if((b == r), [&]() { return f; }, [&]() { return b; })
          );
        } else {
          return ins;
        }
      }
      case int64_t{2}:
      case int64_t{14}:
      case int64_t{38}:
      case int64_t{77}:
      case int64_t{135}:
      case int64_t{143}:
      case int64_t{245}:
      case int64_t{261}:
      {
        const auto a = al_nth(int64_t{1}, ins);
        const auto b = al_nth(int64_t{2}, ins);
        if ((a == r) || (b == r)) {
          return al_list(
            op,
            al_if((a == r), [&]() { return f; }, [&]() { return a; }),
            al_if((b == r), [&]() { return f; }, [&]() { return b; }),
            al_nth(int64_t{3}, ins)
          );
        } else {
          return ins;
        }
      }
      case int64_t{3}:
      case int64_t{39}:
      case int64_t{136}:
      case int64_t{144}:
      {
        const auto a = al_nth(int64_t{1}, ins);
        const auto c = al_nth(int64_t{3}, ins);
        if ((a == r) || (c == r)) {
          return al_list(
            op,
            al_if((a == r), [&]() { return f; }, [&]() { return a; }),
            al_nth(int64_t{2}, ins),
            al_if((c == r), [&]() { return f; }, [&]() { return c; })
          );
        } else {
          return ins;
        }
      }
      case int64_t{142}:
      {
        if (al_nth(int64_t{1}, ins) == r) {
          return al_list(int64_t{142}, f, al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins));
        } else {
          return ins;
        }
      }
      case int64_t{145}:
      {
        const auto a = al_nth(int64_t{2}, ins);
        const auto b = al_nth(int64_t{3}, ins);
        if ((a == r) || (b == r)) {
          return al_list(
            int64_t{145},
            al_nth(int64_t{1}, ins),
            al_if((a == r), [&]() { return f; }, [&]() { return a; }),
            al_if((b == r), [&]() { return f; }, [&]() { return b; })
          );
        } else {
          return ins;
        }
      }
      case int64_t{40}:
      case int64_t{41}:
      case int64_t{42}:
      case int64_t{43}:
      case int64_t{44}:
      case int64_t{45}:
      case int64_t{120}:
      case int64_t{187}:
      case int64_t{188}:
      case int64_t{246}:
      case int64_t{247}:
      case int64_t{248}:
      {
        const auto a = al_nth(int64_t{1}, ins);
        const auto b = al_nth(int64_t{2}, ins);
        const auto c = al_nth(int64_t{3}, ins);
        if ((a == r) || (b == r) || (c == r)) {
          const auto na = al_if((a == r), [&]() { return f; }, [&]() { return a; });
          const auto nb = al_if((b == r), [&]() { return f; }, [&]() { return b; });
          const auto nc = al_if((c == r), [&]() { return f; }, [&]() { return c; });
          const auto t4 = al_tail(al_tail(al_tail(al_tail(ins))));
          if (al_is_pair(t4)) {
            return al_list(op, na, nb, nc, al_head(t4));
          } else {
            return al_list(op, na, nb, nc);
          }
        } else {
          return ins;
        }
      }
      case int64_t{148}:
      {
        const auto a = al_nth(int64_t{1}, ins);
        const auto b = al_nth(int64_t{2}, ins);
        const auto c = al_nth(int64_t{3}, ins);
        if ((a == r) || (b == r) || (c == r)) {
          return al_list(
            int64_t{148},
            al_if((a == r), [&]() { return f; }, [&]() { return a; }),
            al_if((b == r), [&]() { return f; }, [&]() { return b; }),
            al_if((c == r), [&]() { return f; }, [&]() { return c; }),
            al_nth(int64_t{4}, ins),
            al_nth(int64_t{5}, ins)
          );
        } else {
          return ins;
        }
      }
      default: break;
    }
  }
  return ins;
}

/// Map `xa-be-x64-lv-emg-sub-ins` across forward list `xs`, building reversed `acc`.
// local
[[nodiscard]] AlVal xa_be_x64_lv_emg_sub_list(auto xs, auto r, auto f, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_be_x64_lv_emg_sub_list(
      al_tail(xs),
      r,
      f,
      al_cons(xa_be_x64_lv_emg_sub_ins(al_head(xs), r, f), acc)
    );
  }
}

/// Union of `xa-be-x64-lv-emg-rw-mask` over `xs`.
// local
[[nodiscard]] AlVal xa_be_x64_lv_emg_rw_all(auto xs, auto off, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_be_x64_lv_emg_rw_all(
      al_tail(xs),
      off,
      (acc | xa_be_x64_lv_emg_rw_mask(al_head(xs), off))
    );
  }
}

/// Scan up to `steps` straight-line instructions after `(3 5 off r)` for its matching reload `(2 r 5 off)`.
/// Returns `(list mid-fwd l-reload tail-o tail-l rw-all)` or nil.
// local
[[nodiscard]] AlVal xa_be_x64_lv_emg_find(auto xs, auto ls, auto off, auto r, auto steps, auto rw_acc, auto mid_rev) {
  if (al_is_null(xs) || (steps <= int64_t{0})) {
    return nullptr;
  } else {
    const auto x = al_head(xs);
    const auto lx = al_head(ls);
    if ((al_head(x) == int64_t{2}) &&
      (al_nth(int64_t{1}, x) == r) &&
      (al_nth(int64_t{2}, x) == int64_t{5}) &&
      (al_nth(int64_t{3}, x) == off)) {
      if (al_is_null(mid_rev)) {
        return nullptr;
      } else {
        return al_list(al_reverse(mid_rev), lx, al_tail(xs), al_tail(ls), rw_acc);
      }
    } else {
      const auto rw = xa_be_x64_lv_emg_rw_mask(x, off);
      if (rw < int64_t{0}) {
        return nullptr;
      } else {
        return xa_be_x64_lv_emg_find(
          al_tail(xs),
          al_tail(ls),
          off,
          r,
          al_fx_sub(steps, int64_t{1}),
          (rw_acc | rw),
          al_cons(x, mid_rev)
        );
      }
    }
  }
}

/// Eliminate a block-local emergency scratch save/restore `(3 5 off r) <mid> (2 r 5 off)` using a dead caller-saved GPR.
/// Returns `(list nlive new-out new-lives)` or nil.
[[nodiscard]] AlVal xa_be_x64_lv_elim_emg_sc(auto ins, auto out, auto out_lives, auto local_slot_m, auto lbl_to_bid, auto live_in_m, auto call_arity_m, auto ret_mask) {
  const auto off = al_nth(int64_t{2}, ins);
  const auto r = al_nth(int64_t{3}, ins);
  if (al_is_null(local_slot_m) ||
    (!(al_nth(int64_t{1}, ins) == int64_t{5})) ||
    (!al_truthy(xa_be_x64_lv_caller_gpr_p(r))) ||
    (!(al_has(local_slot_m, off)))) {
    return nullptr;
  } else {
    const auto hit = xa_be_x64_lv_emg_find(out, out_lives, off, r, int64_t{8}, int64_t{0}, nullptr);
    if (al_is_null(hit)) {
      return nullptr;
    } else {
      const auto mid = al_nth(int64_t{0}, hit);
      const auto l_rel = al_nth(int64_t{1}, hit);
      const auto tail_o = al_nth(int64_t{2}, hit);
      const auto tail_l = al_nth(int64_t{3}, hit);
      const auto rw_all = al_nth(int64_t{4}, hit);
      const auto m0 = al_head(mid);
      const auto m_tail = al_tail(mid);
      const auto busy_gen = ((l_rel | rw_all) | al_shl(int64_t{1}, r));
      const auto rew_rev = [&]() -> AlVal {
        if ((al_head(m0) == int64_t{1}) &&
          (al_nth(int64_t{1}, m0) == r) &&
          (!(al_nth(int64_t{2}, m0) == r)) &&
          al_truthy(xa_be_x64_lv_caller_gpr_p(al_nth(int64_t{2}, m0))) &&
          (((l_rel | xa_be_x64_lv_emg_rw_all(m_tail, off, int64_t{0})) & al_shl(int64_t{1}, al_nth(int64_t{2}, m0))) == int64_t{0})) {
          return xa_be_x64_lv_emg_sub_list(m_tail, r, al_nth(int64_t{2}, m0), nullptr);
        } else if ((al_head(m0) == int64_t{1}) &&
          (al_nth(int64_t{1}, m0) == r) &&
          (al_nth(int64_t{2}, m0) == int64_t{11}) &&
          al_is_pair(m_tail) &&
          al_truthy([&]() -> AlVal {
            const auto m1 = al_head(m_tail);
            return al_and(
              [&]() -> AlVal {
                const auto xar_case_k = al_head(m1);
                if (al_is_int(xar_case_k)) {
                  switch (al_int(xar_case_k)) {
                    case int64_t{23}:
                    case int64_t{25}:
                    case int64_t{26}:
                    case int64_t{27}:
                    case int64_t{37}:
                    {
                      return true;
                    }
                    default: break;
                  }
                }
                return nullptr;
              }(),
              [&]() -> AlVal {
                return al_and(
                  (al_nth(int64_t{1}, m1) == r),
                  [&]() -> AlVal {
                    return al_and(
                      (!(al_nth(int64_t{2}, m1) == r)),
                      [&]() -> AlVal {
                        return al_and(
                          (!(al_nth(int64_t{2}, m1) == int64_t{11})),
                          [&]() -> AlVal {
                            return al_and(
                              xa_be_x64_lv_caller_gpr_p(al_nth(int64_t{2}, m1)),
                              [&]() -> AlVal {
                                return (((l_rel | xa_be_x64_lv_emg_rw_all(al_tail(m_tail), off, int64_t{0})) & al_shl(int64_t{1}, al_nth(int64_t{2}, m1))) == int64_t{0});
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
          const auto m1 = al_head(m_tail);
          const auto s = al_nth(int64_t{2}, m1);
          return xa_be_x64_lv_emg_sub_list(
            al_tail(m_tail),
            r,
            s,
            al_list(al_list(al_head(m1), s, int64_t{11}))
          );
        } else if (al_truthy(xa_be_x64_lv_ovw_no_read_p(m0, r))) {
          const auto f = xa_be_x64_lv_pick_free_sc(
            int64_t{-1},
            busy_gen,
            sexp(
              int64_t{10},
              int64_t{1},
              int64_t{2},
              int64_t{6},
              int64_t{7},
              int64_t{8},
              int64_t{9},
              int64_t{0}
            )
          );
          if (f < int64_t{0}) {
            return nullptr;
          } else {
            return xa_be_x64_lv_emg_sub_list(mid, r, f, nullptr);
          }
        } else {
          return nullptr;
        }
      }();
      if (al_is_null(rew_rev)) {
        return nullptr;
      } else {
        return xa_be_x64_lv_prepend_rewritten(
          rew_rev,
          l_rel,
          tail_o,
          tail_l,
          lbl_to_bid,
          live_in_m,
          call_arity_m,
          ret_mask
        );
      }
    }
  }
}

/// Fold `(4 s imm32)` + `(22/23/24/25/26/27 dst s)` into immediate ALU/cmp, or `(4 s imm32)` + `(3 5 off s)`
/// into `(142 5 off imm32)` (`movq $imm32, off(%rbp)`) when `s` is dead in `l0`.
[[nodiscard]] AlVal xa_be_x64_lv_fold_imm_alu(auto ins, auto rem, auto o0, auto l0, auto out, auto out_lives, auto lbl_to_bid, auto live_in_m, auto call_arity_m, auto ret_mask) {
  const auto s = al_nth(int64_t{1}, ins);
  const auto imm = al_nth(int64_t{2}, ins);
  const auto o0_op = al_head(o0);
  const auto nop = [&]() -> AlVal {
    const auto xar_case_k = o0_op;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{22}:
        {
          return int64_t{10};
        }
        case int64_t{23}:
        {
          return int64_t{11};
        }
        case int64_t{24}:
        {
          return int64_t{12};
        }
        case int64_t{25}:
        {
          return int64_t{32};
        }
        case int64_t{26}:
        {
          return int64_t{31};
        }
        case int64_t{27}:
        {
          return int64_t{33};
        }
        default: break;
      }
    }
    return int64_t{0};
  }();
  if ((nop > int64_t{0}) &&
    al_is_int(imm) &&
    al_truthy(xa_be_x64_i32_fits(imm)) &&
    (!(s == int64_t{4})) &&
    (!(s == int64_t{5})) &&
    (al_nth(int64_t{2}, o0) == s) &&
    (!(al_nth(int64_t{1}, o0) == s)) &&
    (!(al_nth(int64_t{1}, o0) == int64_t{4})) &&
    (!(al_nth(int64_t{1}, o0) == int64_t{5})) &&
    ((l0 & al_shl(int64_t{1}, s)) == int64_t{0})) {
    const auto nins = al_list(nop, al_nth(int64_t{1}, o0), imm);
    const auto nlive = xa_be_x64_lv_step(nins, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
    return al_list(rem, nlive, al_cons(nins, al_tail(out)), al_cons(l0, al_tail(out_lives)));
  } else if ((o0_op == int64_t{3}) &&
    (al_nth(int64_t{1}, o0) == int64_t{5}) &&
    (al_nth(int64_t{3}, o0) == s) &&
    al_is_int(imm) &&
    al_truthy(xa_be_x64_i32_fits(imm)) &&
    (!(s == int64_t{4})) &&
    (!(s == int64_t{5})) &&
    ((l0 & al_shl(int64_t{1}, s)) == int64_t{0})) {
    const auto nins = al_list(int64_t{142}, int64_t{5}, al_nth(int64_t{2}, o0), imm);
    const auto nlive = xa_be_x64_lv_step(nins, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
    return al_list(rem, nlive, al_cons(nins, al_tail(out)), al_cons(l0, al_tail(out_lives)));
  } else {
    return nullptr;
  }
}

/// True when `o0` is a narrow store whose value register is `dst` (not base/idx) and width `<= w`.
// local
[[nodiscard]] AlVal xa_be_x64_lv_sext_store_sub(auto w, auto dst, auto src, auto o0) {
  const auto xop = al_head(o0);
  if (((xop == int64_t{39}) ||
      ((xop == int64_t{144}) && (w >= int64_t{16})) ||
      ((xop == int64_t{136}) && (w >= int64_t{32}))) &&
    (al_nth(int64_t{3}, o0) == dst) &&
    (!(al_nth(int64_t{1}, o0) == dst))) {
    return al_list(xop, al_nth(int64_t{1}, o0), al_nth(int64_t{2}, o0), src);
  } else if (((xop == int64_t{41}) ||
      (((xop == int64_t{43}) || (xop == int64_t{248})) && (w >= int64_t{32}))) &&
    (al_nth(int64_t{3}, o0) == dst) &&
    (!(al_nth(int64_t{1}, o0) == dst)) &&
    (!(al_nth(int64_t{2}, o0) == dst))) {
    const auto t4 = al_tail(al_tail(al_tail(al_tail(o0))));
    if (al_is_pair(t4)) {
      return al_list(xop, al_nth(int64_t{1}, o0), al_nth(int64_t{2}, o0), src, al_head(t4));
    } else {
      return al_list(xop, al_nth(int64_t{1}, o0), al_nth(int64_t{2}, o0), src);
    }
  } else {
    return nullptr;
  }
}

/// Drop `(145 w dst src)` (`movsx`, including `dst == src`) right before a narrow store consuming `dst` when `dst` dies.
[[nodiscard]] AlVal xa_be_x64_lv_fold_sext_store(auto ins, auto rem, auto o0, auto l0, auto out, auto out_lives, auto lbl_to_bid, auto live_in_m, auto call_arity_m, auto ret_mask) {
  const auto w = al_nth(int64_t{1}, ins);
  const auto dst = al_nth(int64_t{2}, ins);
  const auto src = al_nth(int64_t{3}, ins);
  if (((w == int64_t{8}) || (w == int64_t{16}) || (w == int64_t{32})) &&
    (!(dst == int64_t{4})) &&
    (!(dst == int64_t{5})) &&
    (!(src == int64_t{4})) &&
    (!(src == int64_t{5})) &&
    ((l0 & al_shl(int64_t{1}, dst)) == int64_t{0})) {
    const auto nins = xa_be_x64_lv_sext_store_sub(w, dst, src, o0);
    if (al_is_null(nins)) {
      return nullptr;
    } else {
      const auto nlive = xa_be_x64_lv_step(nins, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
      return al_list(rem, nlive, al_cons(nins, al_tail(out)), al_cons(l0, al_tail(out_lives)));
    }
  } else {
    return nullptr;
  }
}

/// Unscale tagged-shift roundtrips right after a 32-bit or narrower load (`movslq`/`movl`/`movzbl`/`movzwl`):
/// `(shl r 3; add/sub r 8*K; sar r 3)` -> `(add/sub r K)`, `(shl r 3; lea d [r+8*K]; sar d 3)` -> `(lea d [r+K])`,
/// and `(mov s r; shl s 3; lea d [s+8*K]; sar d 3)` -> `(mov s r; shl s 3; lea d [r+K])`.
[[nodiscard]] AlVal xa_be_x64_lv_unscale_narrow(auto ins, auto rem, auto out, auto out_lives, auto lbl_to_bid, auto live_in_m, auto call_arity_m, auto ret_mask) {
  const auto r = al_nth(int64_t{1}, ins);
  if ((r == int64_t{4}) ||
    (r == int64_t{5}) ||
    al_is_null(al_tail(out)) ||
    al_is_null(al_tail(al_tail(out)))) {
    return nullptr;
  } else {
    const auto o0 = al_nth(int64_t{0}, out);
    const auto o1 = al_nth(int64_t{1}, out);
    const auto o2 = al_nth(int64_t{2}, out);
    const auto l1 = al_nth(int64_t{1}, out_lives);
    const auto l2 = al_nth(int64_t{2}, out_lives);
    if ((al_head(o0) == int64_t{34}) &&
      (al_nth(int64_t{1}, o0) == r) &&
      al_equal(al_nth(int64_t{2}, o0), int64_t{3}) &&
      ((al_head(o1) == int64_t{11}) || (al_head(o1) == int64_t{12})) &&
      (al_nth(int64_t{1}, o1) == r) &&
      al_is_int(al_nth(int64_t{2}, o1)) &&
      ((al_nth(int64_t{2}, o1) & int64_t{7}) == int64_t{0}) &&
      (al_head(o2) == int64_t{36}) &&
      (al_nth(int64_t{1}, o2) == r) &&
      al_equal(al_nth(int64_t{2}, o2), int64_t{3}) &&
      ((l2 & int64_t{65536}) == int64_t{0})) {
      const auto k = al_shr(al_nth(int64_t{2}, o1), int64_t{3});
      const auto rev = al_if((k == int64_t{0}), [&]() { return al_list(ins); }, [&]() { return al_list(al_list(al_head(o1), r, k), ins); });
      const auto res = xa_be_x64_lv_prepend_rewritten(
        rev,
        l2,
        al_tail(al_tail(al_tail(out))),
        al_tail(al_tail(al_tail(out_lives))),
        lbl_to_bid,
        live_in_m,
        call_arity_m,
        ret_mask
      );
      return al_list(rem, al_nth(int64_t{0}, res), al_nth(int64_t{1}, res), al_nth(int64_t{2}, res));
    } else if ((al_head(o0) == int64_t{34}) &&
      (al_nth(int64_t{1}, o0) == r) &&
      al_equal(al_nth(int64_t{2}, o0), int64_t{3}) &&
      (al_head(o1) == int64_t{14}) &&
      (al_nth(int64_t{2}, o1) == r) &&
      (!(al_nth(int64_t{1}, o1) == int64_t{4})) &&
      (!(al_nth(int64_t{1}, o1) == int64_t{5})) &&
      al_is_int(al_nth(int64_t{3}, o1)) &&
      ((al_nth(int64_t{3}, o1) & int64_t{7}) == int64_t{0}) &&
      ((al_nth(int64_t{1}, o1) == r) || ((l1 & al_shl(int64_t{1}, r)) == int64_t{0})) &&
      (al_head(o2) == int64_t{36}) &&
      (al_nth(int64_t{1}, o2) == al_nth(int64_t{1}, o1)) &&
      al_equal(al_nth(int64_t{2}, o2), int64_t{3}) &&
      ((l2 & int64_t{65536}) == int64_t{0})) {
      const auto d = al_nth(int64_t{1}, o1);
      const auto k = al_shr(al_nth(int64_t{3}, o1), int64_t{3});
      const auto nlea = [&]() -> AlVal {
        if (k == int64_t{0}) {
          if (d == r) {
            return nullptr;
          } else {
            return al_list(int64_t{1}, d, r);
          }
        } else {
          return al_list(int64_t{14}, d, r, k);
        }
      }();
      const auto rev = al_if(al_list_empty(nlea), [&]() { return al_list(ins); }, [&]() { return al_list(nlea, ins); });
      const auto res = xa_be_x64_lv_prepend_rewritten(
        rev,
        l2,
        al_tail(al_tail(al_tail(out))),
        al_tail(al_tail(al_tail(out_lives))),
        lbl_to_bid,
        live_in_m,
        call_arity_m,
        ret_mask
      );
      return al_list(rem, al_nth(int64_t{0}, res), al_nth(int64_t{1}, res), al_nth(int64_t{2}, res));
    } else if (al_is_pair(al_tail(al_tail(al_tail(out)))) &&
      (al_head(o0) == int64_t{1}) &&
      (al_nth(int64_t{2}, o0) == r) &&
      (!(al_nth(int64_t{1}, o0) == r)) &&
      al_truthy([&]() -> AlVal {
        const auto s = al_nth(int64_t{1}, o0);
        const auto o3 = al_nth(int64_t{3}, out);
        const auto l3 = al_nth(int64_t{3}, out_lives);
        return ((al_head(o1) == int64_t{34}) &&
          (al_nth(int64_t{1}, o1) == s) &&
          al_equal(al_nth(int64_t{2}, o1), int64_t{3}) &&
          (al_head(o2) == int64_t{14}) &&
          (al_nth(int64_t{2}, o2) == s) &&
          (!(al_nth(int64_t{1}, o2) == s)) &&
          (!(al_nth(int64_t{1}, o2) == r)) &&
          (!(al_nth(int64_t{1}, o2) == int64_t{4})) &&
          (!(al_nth(int64_t{1}, o2) == int64_t{5})) &&
          al_is_int(al_nth(int64_t{3}, o2)) &&
          ((al_nth(int64_t{3}, o2) & int64_t{7}) == int64_t{0}) &&
          (al_head(o3) == int64_t{36}) &&
          (al_nth(int64_t{1}, o3) == al_nth(int64_t{1}, o2)) &&
          al_equal(al_nth(int64_t{2}, o3), int64_t{3}) &&
          ((l3 & int64_t{65536}) == int64_t{0}));
      }())) {
      const auto d = al_nth(int64_t{1}, o2);
      const auto k = al_shr(al_nth(int64_t{3}, o2), int64_t{3});
      const auto l3 = al_nth(int64_t{3}, out_lives);
      const auto nlea = al_if((k == int64_t{0}), [&]() { return al_list(int64_t{1}, d, r); }, [&]() { return al_list(int64_t{14}, d, r, k); });
      const auto rev = al_list(nlea, o1, o0, ins);
      const auto res = xa_be_x64_lv_prepend_rewritten(
        rev,
        l3,
        al_tail(al_tail(al_tail(al_tail(out)))),
        al_tail(al_tail(al_tail(al_tail(out_lives)))),
        lbl_to_bid,
        live_in_m,
        call_arity_m,
        ret_mask
      );
      return al_list(rem, al_nth(int64_t{0}, res), al_nth(int64_t{1}, res), al_nth(int64_t{2}, res));
    } else {
      return nullptr;
    }
  }
}

/// True when straight-line op `x` reads no hardware flags and touches no register in `r1-bit` (safe between `shl` pair).
// local
[[nodiscard]] AlVal xa_be_x64_lv_shl_mid_ok_p(auto x, auto r1_bit) {
  const auto op = al_head(x);
  return al_and(
    [&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_is_int(xar_case_k)) {
        switch (al_int(xar_case_k)) {
          case int64_t{1}:
          case int64_t{2}:
          case int64_t{4}:
          case int64_t{11}:
          case int64_t{12}:
          case int64_t{14}:
          case int64_t{15}:
          case int64_t{16}:
          case int64_t{23}:
          case int64_t{24}:
          case int64_t{25}:
          case int64_t{26}:
          case int64_t{27}:
          case int64_t{31}:
          case int64_t{32}:
          case int64_t{33}:
          case int64_t{34}:
          case int64_t{35}:
          case int64_t{36}:
          case int64_t{37}:
          case int64_t{38}:
          case int64_t{40}:
          case int64_t{42}:
          case int64_t{44}:
          case int64_t{56}:
          case int64_t{120}:
          case int64_t{135}:
          case int64_t{143}:
          case int64_t{145}:
          case int64_t{148}:
          case int64_t{163}:
          case int64_t{187}:
          case int64_t{189}:
          case int64_t{245}:
          case int64_t{246}:
          case int64_t{247}:
          case int64_t{261}:
          {
            return true;
          }
          default: break;
        }
      }
      return nullptr;
    }(),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto rw = xa_be_x64_lv_emg_rw_mask(x, int64_t{1});
        return ((rw >= int64_t{0}) && ((rw & r1_bit) == int64_t{0}));
      }();
    }
  );
}

/// Scan up to `steps` non-flag-reading ops past `(34 r1 k)` for `(34 r2 k); (25/26/27 d s)` combining `r1` and `r2`.
// local
[[nodiscard]] AlVal xa_be_x64_lv_shl_dist_scan(auto r1, auto k, auto r1_bit, auto xs, auto ls, auto steps, auto mid_rev) {
  if (al_is_null(xs) || al_is_null(al_tail(xs))) {
    return nullptr;
  } else {
    const auto x = al_head(xs);
    const auto x1 = al_head(al_tail(xs));
    const auto l1 = al_head(al_tail(ls));
    if ((al_head(x) == int64_t{34}) &&
      al_equal(al_nth(int64_t{2}, x), k) &&
      (!(al_nth(int64_t{1}, x) == r1)) &&
      (!(al_nth(int64_t{1}, x) == int64_t{4})) &&
      (!(al_nth(int64_t{1}, x) == int64_t{5})) &&
      al_truthy([&]() -> AlVal {
        const auto xar_case_k = al_head(x1);
        if (al_is_int(xar_case_k)) {
          switch (al_int(xar_case_k)) {
            case int64_t{25}:
            case int64_t{26}:
            case int64_t{27}:
            {
              return true;
            }
            default: break;
          }
        }
        return nullptr;
      }()) &&
      al_truthy([&]() -> AlVal {
        const auto r2 = al_nth(int64_t{1}, x);
        const auto d = al_nth(int64_t{1}, x1);
        const auto s = al_nth(int64_t{2}, x1);
        return ((((d == r1) && (s == r2)) || ((d == r2) && (s == r1))) &&
          ((l1 & int64_t{65536}) == int64_t{0}) &&
          ((l1 & al_shl(int64_t{1}, s)) == int64_t{0}));
      }())) {
      return al_list(
        al_cons(al_list(int64_t{34}, al_nth(int64_t{1}, x1), k), al_cons(x1, mid_rev)),
        l1,
        al_tail(al_tail(xs)),
        al_tail(al_tail(ls))
      );
    } else if (steps <= int64_t{0}) {
      return nullptr;
    } else if (al_truthy(xa_be_x64_lv_shl_mid_ok_p(x, r1_bit))) {
      return xa_be_x64_lv_shl_dist_scan(
        r1,
        k,
        r1_bit,
        al_tail(xs),
        al_tail(ls),
        al_fx_sub(steps, int64_t{1}),
        al_cons(x, mid_rev)
      );
    } else {
      return nullptr;
    }
  }
}

/// Distribute `(shl r1 k) ... (shl r2 k); (or/and/xor d s)` into `... (or/and/xor d s); (shl d k)` when `s` and flags die,
/// cascading once on the newly produced `(shl d k)` so 4-way bit-packed trees collapse to a single trailing shift.
[[nodiscard]] AlVal xa_be_x64_lv_fold_shl_dist(auto ins, auto rem, auto out, auto out_lives, auto lbl_to_bid, auto live_in_m, auto call_arity_m, auto ret_mask) {
  const auto r1 = al_nth(int64_t{1}, ins);
  const auto k = al_nth(int64_t{2}, ins);
  if ((!al_is_int(k)) ||
    (k < int64_t{1}) ||
    (k > int64_t{63}) ||
    (r1 == int64_t{4}) ||
    (r1 == int64_t{5})) {
    return nullptr;
  } else {
    const auto hit = xa_be_x64_lv_shl_dist_scan(
      r1,
      k,
      al_shl(int64_t{1}, r1),
      out,
      out_lives,
      int64_t{12},
      nullptr
    );
    if (al_is_null(hit)) {
      return nullptr;
    } else {
      const auto rev0 = al_nth(int64_t{0}, hit);
      const auto d1 = al_nth(int64_t{1}, al_head(rev0));
      const auto hit2 = xa_be_x64_lv_shl_dist_scan(
        d1,
        k,
        al_shl(int64_t{1}, d1),
        al_nth(int64_t{2}, hit),
        al_nth(int64_t{3}, hit),
        int64_t{12},
        nullptr
      );
      const auto res = [&]() -> AlVal {
        if (al_is_null(hit2)) {
          return xa_be_x64_lv_prepend_rewritten(
            rev0,
            al_nth(int64_t{1}, hit),
            al_nth(int64_t{2}, hit),
            al_nth(int64_t{3}, hit),
            lbl_to_bid,
            live_in_m,
            call_arity_m,
            ret_mask
          );
        } else {
          return xa_be_x64_lv_prepend_rewritten(
            xa_append_fast(al_nth(int64_t{0}, hit2), al_tail(rev0)),
            al_nth(int64_t{1}, hit2),
            al_nth(int64_t{2}, hit2),
            al_nth(int64_t{3}, hit2),
            lbl_to_bid,
            live_in_m,
            call_arity_m,
            ret_mask
          );
        }
      }();
      return al_list(rem, al_nth(int64_t{0}, res), al_nth(int64_t{1}, res), al_nth(int64_t{2}, res));
    }
  }
}

/// Rewrite `mov r, s; <rmw r, ...>; <store(r)>` to operate in-place on dead `s`, eliminating the scratch copy.
[[nodiscard]] AlVal xa_be_x64_lv_fold_mov_rmw_st(auto r, auto s, auto rem, auto o0, auto out, auto out_lives, auto lbl_to_bid, auto live_in_m, auto call_arity_m, auto ret_mask) {
  if (al_is_null(al_tail(out)) ||
    (r == s) ||
    (r == int64_t{4}) ||
    (r == int64_t{5}) ||
    (s == int64_t{4}) ||
    (s == int64_t{5})) {
    return nullptr;
  } else {
    const auto o0_op = al_head(o0);
    const auto o1 = al_nth(int64_t{1}, out);
    const auto l1 = al_nth(int64_t{1}, out_lives);
    const auto rmw_ok = al_and(
      [&]() -> AlVal {
        const auto xar_case_k = o0_op;
        if (al_is_int(xar_case_k)) {
          switch (al_int(xar_case_k)) {
            case int64_t{11}:
            case int64_t{12}:
            case int64_t{23}:
            case int64_t{24}:
            case int64_t{25}:
            case int64_t{26}:
            case int64_t{27}:
            case int64_t{31}:
            case int64_t{32}:
            case int64_t{33}:
            case int64_t{34}:
            case int64_t{35}:
            case int64_t{36}:
            case int64_t{37}:
            {
              return true;
            }
            default: break;
          }
        }
        return nullptr;
      }(),
      [&]() -> AlVal {
        return ((al_nth(int64_t{1}, o0) == r) &&
          ((!(al_truthy([&]() -> AlVal {
              const auto xar_case_k = o0_op;
              if (al_is_int(xar_case_k)) {
                switch (al_int(xar_case_k)) {
                  case int64_t{23}:
                  case int64_t{24}:
                  case int64_t{25}:
                  case int64_t{26}:
                  case int64_t{27}:
                  case int64_t{37}:
                  {
                    return true;
                  }
                  default: break;
                }
              }
              return nullptr;
            }()))) ||
            ((!(al_nth(int64_t{2}, o0) == s)) && (!(al_nth(int64_t{2}, o0) == r)))));
      }
    );
    const auto st_rw = [&]() -> AlVal {
      if (al_truthy(rmw_ok)) {
        const auto op1 = al_head(o1);
        if (al_truthy([&]() -> AlVal {
            const auto xar_case_k = op1;
            if (al_is_int(xar_case_k)) {
              switch (al_int(xar_case_k)) {
                case int64_t{3}:
                case int64_t{39}:
                case int64_t{136}:
                case int64_t{144}:
                {
                  return true;
                }
                default: break;
              }
            }
            return nullptr;
          }()) &&
          (al_nth(int64_t{3}, o1) == r) &&
          (!(al_nth(int64_t{1}, o1) == r)) &&
          (!(al_nth(int64_t{1}, o1) == s))) {
          return al_list(op1, al_nth(int64_t{1}, o1), al_nth(int64_t{2}, o1), s);
        } else if (al_truthy([&]() -> AlVal {
            const auto xar_case_k = op1;
            if (al_is_int(xar_case_k)) {
              switch (al_int(xar_case_k)) {
                case int64_t{41}:
                case int64_t{43}:
                case int64_t{45}:
                case int64_t{188}:
                case int64_t{248}:
                {
                  return true;
                }
                default: break;
              }
            }
            return nullptr;
          }()) &&
          (al_nth(int64_t{3}, o1) == r) &&
          (!(al_nth(int64_t{1}, o1) == r)) &&
          (!(al_nth(int64_t{2}, o1) == r)) &&
          (!(al_nth(int64_t{1}, o1) == s)) &&
          (!(al_nth(int64_t{2}, o1) == s))) {
          const auto t4 = al_tail(al_tail(al_tail(al_tail(o1))));
          if (al_is_pair(t4)) {
            return al_list(op1, al_nth(int64_t{1}, o1), al_nth(int64_t{2}, o1), s, al_head(t4));
          } else {
            return al_list(op1, al_nth(int64_t{1}, o1), al_nth(int64_t{2}, o1), s);
          }
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }();
    if ((!al_is_null(st_rw)) &&
      ((l1 & al_shl(int64_t{1}, r)) == int64_t{0}) &&
      ((l1 & al_shl(int64_t{1}, s)) == int64_t{0})) {
      const auto no0 = al_cons(o0_op, al_cons(s, al_tail(al_tail(o0))));
      const auto res = xa_be_x64_lv_prepend_rewritten(
        al_list(st_rw, no0),
        l1,
        al_tail(al_tail(out)),
        al_tail(al_tail(out_lives)),
        lbl_to_bid,
        live_in_m,
        call_arity_m,
        ret_mask
      );
      return al_list(rem, al_nth(int64_t{0}, res), al_nth(int64_t{1}, res), al_nth(int64_t{2}, res));
    } else {
      return nullptr;
    }
  }
}

/// Extra `setcc; movzx` folds: drop redundant `and r, 1` / `mov d, r; and d, 1`, and fuse spilled `mov [rbp+off], r; test r, r; jcc`.
[[nodiscard]] AlVal xa_be_x64_lv_rw_setcc_extra(auto ins, auto rem, auto o0, auto out, auto out_lives, auto lbl_to_bid, auto live_in_m, auto call_arity_m, auto ret_mask) {
  const auto r = al_nth(int64_t{2}, ins);
  if (al_is_pair(al_tail(out)) &&
    al_truthy([&]() -> AlVal {
      const auto o1 = al_nth(int64_t{1}, out);
      const auto l1 = al_nth(int64_t{1}, out_lives);
      return ((al_head(o1) == int64_t{31}) &&
        (al_nth(int64_t{1}, o1) == r) &&
        al_equal(al_nth(int64_t{2}, o1), int64_t{1}) &&
        ((l1 & int64_t{65536}) == int64_t{0}));
    }())) {
    const auto l1 = al_nth(int64_t{1}, out_lives);
    const auto lzx = xa_be_x64_lv_step(o0, l1, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
    const auto nlive = ((l1 & (int64_t{131071} ^ al_shl(int64_t{1}, r))) | int64_t{65536});
    return al_list(
      rem,
      nlive,
      al_cons(ins, al_cons(o0, al_tail(al_tail(out)))),
      al_cons(lzx, al_cons(l1, al_tail(al_tail(out_lives))))
    );
  } else if (al_is_pair(al_tail(out)) &&
    al_is_pair(al_tail(al_tail(out))) &&
    al_truthy([&]() -> AlVal {
      const auto o1 = al_nth(int64_t{1}, out);
      const auto o2 = al_nth(int64_t{2}, out);
      const auto l2 = al_nth(int64_t{2}, out_lives);
      return ((al_head(o1) == int64_t{1}) &&
        (al_nth(int64_t{2}, o1) == r) &&
        (al_head(o2) == int64_t{31}) &&
        (al_nth(int64_t{1}, o2) == al_nth(int64_t{1}, o1)) &&
        al_equal(al_nth(int64_t{2}, o2), int64_t{1}) &&
        ((l2 & int64_t{65536}) == int64_t{0}));
    }())) {
    const auto o1 = al_nth(int64_t{1}, out);
    const auto l2 = al_nth(int64_t{2}, out_lives);
    const auto lmv = xa_be_x64_lv_step(o1, l2, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
    const auto lzx = xa_be_x64_lv_step(o0, lmv, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
    const auto nlive = ((lmv & (int64_t{131071} ^ al_shl(int64_t{1}, r))) | int64_t{65536});
    return al_list(
      rem,
      nlive,
      al_cons(ins, al_cons(o0, al_cons(o1, al_tail(al_tail(al_tail(out)))))),
      al_cons(lzx, al_cons(lmv, al_cons(l2, al_tail(al_tail(al_tail(out_lives))))))
    );
  } else if (al_is_pair(al_tail(out)) &&
    al_is_pair(al_tail(al_tail(out))) &&
    al_is_pair(al_tail(al_tail(al_tail(out)))) &&
    al_truthy([&]() -> AlVal {
      const auto o1 = al_nth(int64_t{1}, out);
      const auto o2 = al_nth(int64_t{2}, out);
      const auto o3 = al_nth(int64_t{3}, out);
      const auto l3 = al_nth(int64_t{3}, out_lives);
      return al_and(
        (al_head(o1) == int64_t{3}),
        [&]() -> AlVal {
          return al_and(
            (al_nth(int64_t{1}, o1) == int64_t{5}),
            [&]() -> AlVal {
              return al_and(
                (al_nth(int64_t{3}, o1) == r),
                [&]() -> AlVal {
                  return al_and(
                    (((al_head(o2) == int64_t{28}) &&
                        (al_nth(int64_t{1}, o2) == r) &&
                        (al_nth(int64_t{2}, o2) == r)) ||
                      ((al_head(o2) == int64_t{10}) &&
                        (al_nth(int64_t{1}, o2) == r) &&
                        al_equal(al_nth(int64_t{2}, o2), int64_t{0}))),
                    [&]() -> AlVal {
                      return al_and(
                        ((al_head(o3) == int64_t{5}) || (al_head(o3) == int64_t{6})),
                        [&]() -> AlVal {
                          return al_and(
                            (al_equal(al_nth(int64_t{1}, o3), "e") || al_equal(al_nth(int64_t{1}, o3), "ne")),
                            [&]() -> AlVal {
                              return al_and(
                                al_or(
                                  al_equal(al_nth(int64_t{1}, o3), "ne"),
                                  [&]() -> AlVal {
                                    return xa_be_x64_invertible_cc_p(al_nth(int64_t{1}, ins));
                                  }
                                ),
                                [&]() -> AlVal {
                                  return al_and(
                                    ((l3 & int64_t{65536}) == int64_t{0}),
                                    [&]() -> AlVal {
                                      return xa_be_x64_lv_tgt_fl_dead_p(al_nth(int64_t{2}, o3), lbl_to_bid, live_in_m);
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
    }())) {
    const auto o1 = al_nth(int64_t{1}, out);
    const auto o3 = al_nth(int64_t{3}, out);
    const auto l3 = al_nth(int64_t{3}, out_lives);
    const auto eff_cc = al_if(al_equal(al_nth(int64_t{1}, o3), "e"), [&]() { return xa_be_x64_invert_cc(al_nth(int64_t{1}, ins)); }, [&]() { return al_nth(int64_t{1}, ins); });
    const auto njcc = al_list(al_head(o3), eff_cc, al_nth(int64_t{2}, o3));
    const auto lj = xa_be_x64_lv_step(njcc, l3, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
    const auto lst = xa_be_x64_lv_step(o1, lj, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
    const auto lzx = xa_be_x64_lv_step(o0, lst, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
    const auto nlive = ((lst & (int64_t{131071} ^ al_shl(int64_t{1}, r))) | int64_t{65536});
    return al_list(
      rem,
      nlive,
      al_cons(ins, al_cons(o0, al_cons(o1, al_cons(njcc, al_tail(al_tail(al_tail(al_tail(out)))))))),
      al_cons(lzx, al_cons(lst, al_cons(lj, al_cons(l3, al_tail(al_tail(al_tail(al_tail(out_lives))))))))
    );
  } else {
    return nullptr;
  }
}

/// Scan up to `steps` straight-line ops after `(3 5 off src)` for its matching block-local load `(2 dst 5 off)`.
// local
[[nodiscard]] AlVal xa_be_x64_lv_pls_find(auto xs, auto ls, auto off, auto steps, auto rw_acc, auto mid_rev) {
  if (al_is_null(xs) || (steps <= int64_t{0})) {
    return nullptr;
  } else {
    const auto x = al_head(xs);
    const auto lx = al_head(ls);
    if ((al_head(x) == int64_t{2}) &&
      (al_nth(int64_t{2}, x) == int64_t{5}) &&
      (al_nth(int64_t{3}, x) == off) &&
      (!(al_nth(int64_t{1}, x) == int64_t{4})) &&
      (!(al_nth(int64_t{1}, x) == int64_t{5}))) {
      return al_list(al_nth(int64_t{1}, x), mid_rev, lx, al_tail(xs), al_tail(ls), rw_acc);
    } else {
      const auto rw = xa_be_x64_lv_emg_rw_mask(x, off);
      if (rw < int64_t{0}) {
        return nullptr;
      } else {
        return xa_be_x64_lv_pls_find(
          al_tail(xs),
          al_tail(ls),
          off,
          al_fx_sub(steps, int64_t{1}),
          (rw_acc | rw),
          al_cons(x, mid_rev)
        );
      }
    }
  }
}

/// Promote a strictly block-local 1-to-1 raw stack slot `(3 5 off src) <0..16 ops> (2 dst 5 off)` into a free
/// caller-saved GPR (or directly reuse untouched `src`/`dst`), deleting both stack store and stack load.
// local
[[nodiscard]] AlVal xa_be_x64_lv_prom_local_slot(auto ins, auto out, auto out_lives, auto local_slot_m, auto lbl_to_bid, auto live_in_m, auto call_arity_m, auto ret_mask) {
  const auto off = al_nth(int64_t{2}, ins);
  const auto src = al_nth(int64_t{3}, ins);
  if (al_is_null(local_slot_m) ||
    (!(al_nth(int64_t{1}, ins) == int64_t{5})) ||
    (src == int64_t{4}) ||
    (src == int64_t{5}) ||
    (!(al_has(local_slot_m, off)))) {
    return nullptr;
  } else {
    const auto hit = xa_be_x64_lv_pls_find(out, out_lives, off, int64_t{16}, int64_t{0}, nullptr);
    if (al_is_null(hit)) {
      return nullptr;
    } else {
      const auto dst = al_nth(int64_t{0}, hit);
      const auto mid_rev = al_nth(int64_t{1}, hit);
      const auto l_ld = al_nth(int64_t{2}, hit);
      const auto tail_o = al_nth(int64_t{3}, hit);
      const auto tail_l = al_nth(int64_t{4}, hit);
      const auto rw_all = al_nth(int64_t{5}, hit);
      const auto f = [&]() -> AlVal {
        if ((!(src == int64_t{11})) && ((rw_all & al_shl(int64_t{1}, src)) == int64_t{0})) {
          return src;
        } else if (al_truthy(xa_be_x64_lv_caller_gpr_p(dst)) &&
          ((rw_all & al_shl(int64_t{1}, dst)) == int64_t{0})) {
          return dst;
        } else {
          return xa_be_x64_lv_pick_free_sc(
            int64_t{-1},
            (l_ld | rw_all),
            sexp(
              int64_t{10},
              int64_t{8},
              int64_t{9},
              int64_t{7},
              int64_t{6},
              int64_t{2},
              int64_t{1},
              int64_t{0}
            )
          );
        }
      }();
      if (f < int64_t{0}) {
        return nullptr;
      } else {
        const auto w0 = al_if((dst == f), [&]() { return mid_rev; }, [&]() { return al_cons(al_list(int64_t{1}, dst, f), mid_rev); });
        const auto w1 = al_if((f == src), [&]() { return w0; }, [&]() { return xa_append_fast(w0, al_list(al_list(int64_t{1}, f, src))); });
        return xa_be_x64_lv_prepend_rewritten(
          w1,
          l_ld,
          tail_o,
          tail_l,
          lbl_to_bid,
          live_in_m,
          call_arity_m,
          ret_mask
        );
      }
    }
  }
}

/// Scan IR for forward `(140 cc r); (141 r); [(3 5 off r);] (5/6 jcc L_tgt)` where `L_tgt` is a forward no-fallthrough
/// single-predecessor block (`pos[L_tgt] > pos[jcc]`, `jcnt == 1`), regardless of `cold-first`.
// local
[[nodiscard]] AlVal xa_be_x64_ssc_scan(auto xs, auto idx, auto prev_nf, auto pos_m, auto nf_m, auto jcnt_m, auto bad_m, auto cand_m) {
  if (al_is_null(xs)) {
    return std::vector<AlVal>{pos_m, nf_m, jcnt_m, bad_m, cand_m};
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    if ((op == int64_t{60}) || (op == int64_t{46})) {
      return nullptr;
    } else if (op == int64_t{0}) {
      const auto lbl = al_head(al_tail(ins));
      return xa_be_x64_ssc_scan(
        r1,
        al_fx_add(idx, int64_t{1}),
        nullptr,
        al_put(pos_m, lbl, idx),
        al_if(al_truthy(prev_nf), [&]() { return al_put(nf_m, lbl, true); }, [&]() { return nf_m; }),
        jcnt_m,
        bad_m,
        cand_m
      );
    } else if ((op == int64_t{5}) || (op == int64_t{6})) {
      const auto tgt = al_nth(int64_t{2}, ins);
      return xa_be_x64_ssc_scan(
        r1,
        al_fx_add(idx, int64_t{1}),
        nullptr,
        pos_m,
        nf_m,
        al_put(jcnt_m, tgt, al_fx_add(al_if(al_has(jcnt_m, tgt), [&]() { return al_get(jcnt_m, tgt); }, [&]() { return int64_t{0}; }), int64_t{1})),
        bad_m,
        cand_m
      );
    } else if (op == int64_t{7}) {
      const auto tgt = al_head(al_tail(ins));
      return xa_be_x64_ssc_scan(
        r1,
        al_fx_add(idx, int64_t{1}),
        true,
        pos_m,
        nf_m,
        al_put(jcnt_m, tgt, al_fx_add(al_if(al_has(jcnt_m, tgt), [&]() { return al_get(jcnt_m, tgt); }, [&]() { return int64_t{0}; }), int64_t{1})),
        bad_m,
        cand_m
      );
    } else if ((op == int64_t{8}) || (op == int64_t{9}) || (op == int64_t{17}) || (op == int64_t{47})) {
      return xa_be_x64_ssc_scan(
        r1,
        al_fx_add(idx, int64_t{1}),
        (op == int64_t{8}),
        pos_m,
        nf_m,
        jcnt_m,
        al_put(bad_m, al_head(al_tail(ins)), true),
        cand_m
      );
    } else if ((op == int64_t{15}) || (op == int64_t{16})) {
      return xa_be_x64_ssc_scan(
        r1,
        al_fx_add(idx, int64_t{1}),
        nullptr,
        pos_m,
        nf_m,
        jcnt_m,
        al_put(bad_m, al_nth(int64_t{2}, ins), true),
        cand_m
      );
    } else if ((op == int64_t{140}) &&
      al_is_pair(r1) &&
      (al_head(al_head(r1)) == int64_t{141}) &&
      (al_nth(int64_t{1}, al_head(r1)) == al_nth(int64_t{2}, ins)) &&
      (!(al_nth(int64_t{2}, ins) == int64_t{4})) &&
      (!(al_nth(int64_t{2}, ins) == int64_t{5})) &&
      al_is_pair(al_tail(r1))) {
      const auto cc = al_nth(int64_t{1}, ins);
      const auto r = al_nth(int64_t{2}, ins);
      const auto r2 = al_tail(r1);
      const auto x2 = al_head(r2);
      const auto sp_p = ((al_head(x2) == int64_t{3}) &&
        (al_nth(int64_t{1}, x2) == int64_t{5}) &&
        (al_nth(int64_t{3}, x2) == r) &&
        al_is_pair(al_tail(r2)));
      const auto jins = al_if(al_truthy(sp_p), [&]() { return al_head(al_tail(r2)); }, [&]() { return x2; });
      const auto jop = al_head(jins);
      if (((jop == int64_t{5}) || (jop == int64_t{6})) &&
        al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{2}, jins))) &&
        (al_equal(al_nth(int64_t{1}, jins), cc) ||
          (al_truthy(xa_be_x64_invertible_cc_p(cc)) &&
            al_equal(al_nth(int64_t{1}, jins), xa_be_x64_invert_cc(cc))))) {
        const auto tgt = al_nth(int64_t{2}, jins);
        const auto tk = (al_equal(al_nth(int64_t{1}, jins), cc) ? int64_t{1} : int64_t{0});
        const auto ft = al_fx_sub(int64_t{1}, tk);
        const auto ent = al_list(
          r,
          ft,
          tk,
          al_if(al_truthy(sp_p), [&]() { return al_nth(int64_t{2}, x2); }, [&]() { return nullptr; }),
          nullptr,
          idx
        );
        return xa_be_x64_ssc_scan(
          r1,
          al_fx_add(idx, int64_t{1}),
          nullptr,
          pos_m,
          nf_m,
          jcnt_m,
          bad_m,
          al_put(cand_m, tgt, ent)
        );
      } else {
        return xa_be_x64_ssc_scan(
          r1,
          al_fx_add(idx, int64_t{1}),
          nullptr,
          pos_m,
          nf_m,
          jcnt_m,
          bad_m,
          cand_m
        );
      }
    } else {
      return xa_be_x64_ssc_scan(
        r1,
        al_fx_add(idx, int64_t{1}),
        (op == int64_t{21}),
        pos_m,
        nf_m,
        jcnt_m,
        bad_m,
        cand_m
      );
    }
  }
}

/// Keep only forward targets (`pos[lbl] > jcc-idx`) with `jcnt == 1`, no fallthrough, and not in `bad-m`.
// local
[[nodiscard]] AlVal xa_be_x64_ssc_keep(auto ks, auto pos_m, auto nf_m, auto jcnt_m, auto bad_m, auto cand_m, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto lbl = al_head(ks);
    const auto ent = al_get(cand_m, lbl);
    return xa_be_x64_ssc_keep(
      al_tail(ks),
      pos_m,
      nf_m,
      jcnt_m,
      bad_m,
      cand_m,
      [&]() -> AlVal {
        if (al_has(nf_m, lbl) &&
          al_has(pos_m, lbl) &&
          (al_get(pos_m, lbl) > al_nth(int64_t{5}, ent)) &&
          al_equal(al_get(jcnt_m, lbl), int64_t{1}) &&
          (!(al_has(bad_m, lbl)))) {
          return al_put(acc, lbl, ent);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Fail-closed forward check proving GPR `r` is dead along `xs` (using precomputed `live-in-m` at branch/label boundaries).
// local
[[nodiscard]] AlVal xa_be_x64_ssc_dead_after(auto xs, auto r, auto rbit, auto lbl_to_bid, auto live_in_m, auto lim) {
  if (al_is_null(xs) || (lim <= int64_t{0})) {
    return nullptr;
  } else {
    const auto x = al_head(xs);
    const auto op = al_head(x);
    if (op == int64_t{0}) {
      const auto tin = xa_be_x64_lv_tgt_in(al_head(al_tail(x)), lbl_to_bid, live_in_m);
      if (tin >= int64_t{0}) {
        return ((tin & rbit) == int64_t{0});
      } else {
        return xa_be_x64_ssc_dead_after(
          al_tail(xs),
          r,
          rbit,
          lbl_to_bid,
          live_in_m,
          al_fx_sub(lim, int64_t{1})
        );
      }
    } else if ((op == int64_t{5}) || (op == int64_t{6})) {
      const auto tin = xa_be_x64_lv_tgt_in(al_nth(int64_t{2}, x), lbl_to_bid, live_in_m);
      if ((tin >= int64_t{0}) && ((tin & rbit) == int64_t{0})) {
        return xa_be_x64_ssc_dead_after(
          al_tail(xs),
          r,
          rbit,
          lbl_to_bid,
          live_in_m,
          al_fx_sub(lim, int64_t{1})
        );
      } else {
        return nullptr;
      }
    } else if (op == int64_t{7}) {
      const auto tin = xa_be_x64_lv_tgt_in(al_head(al_tail(x)), lbl_to_bid, live_in_m);
      return ((tin >= int64_t{0}) && ((tin & rbit) == int64_t{0}));
    } else if (al_truthy(xa_be_x64_lv_ovw_no_read_p(x, r))) {
      return true;
    } else if ((op == int64_t{9}) &&
      (r == int64_t{11}) &&
      (!(al_equal(al_nth(int64_t{1}, x), "rt_tail_guard"))) &&
      (!(al_equal(al_nth(int64_t{1}, x), "rt_tail_guard_chk")))) {
      return true;
    } else {
      const auto rw = xa_be_x64_lv_emg_rw_mask(x, int64_t{1});
      if ((rw >= int64_t{0}) && ((rw & rbit) == int64_t{0})) {
        return xa_be_x64_ssc_dead_after(
          al_tail(xs),
          r,
          rbit,
          lbl_to_bid,
          live_in_m,
          al_fx_sub(lim, int64_t{1})
        );
      } else {
        return nullptr;
      }
    }
  }
}

/// Rewrite `setcc; movzx; [store;] jcc L_tgt` -> `jcc L_tgt; mov r, ft; [store]` (or `movq $ft, [rbp+off]` when
/// `r` is proved dead) and prepend `mov r, tk; [store]` (or `movq $tk, [rbp+off]`) at `L_tgt`, widening short
/// branches (6 -> 5, 8 -> 7) across the rewritten function so added bytes stay within rel32 range.
// local
[[nodiscard]] AlVal xa_be_x64_ssc_rw(auto xs, auto keep_m, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    if (op == int64_t{6}) {
      return xa_be_x64_ssc_rw(
        r1,
        keep_m,
        al_cons(al_list(int64_t{5}, al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins)), acc)
      );
    } else if (op == int64_t{8}) {
      return xa_be_x64_ssc_rw(r1, keep_m, al_cons(al_list(int64_t{7}, al_head(al_tail(ins))), acc));
    } else if ((op == int64_t{0}) && al_has(keep_m, al_head(al_tail(ins)))) {
      const auto ent = al_get(keep_m, al_head(al_tail(ins)));
      const auto r = al_nth(int64_t{0}, ent);
      const auto tk = al_nth(int64_t{2}, ent);
      const auto off = al_nth(int64_t{3}, ent);
      const auto dead_r = al_nth(int64_t{4}, ent);
      if ((!al_is_null(off)) && al_truthy(dead_r)) {
        return xa_be_x64_ssc_rw(
          r1,
          keep_m,
          al_cons(al_list(int64_t{142}, int64_t{5}, off, tk), al_cons(ins, acc))
        );
      } else if (!al_is_null(off)) {
        return xa_be_x64_ssc_rw(
          r1,
          keep_m,
          al_cons(al_list(int64_t{3}, int64_t{5}, off, r), al_cons(al_list(int64_t{4}, r, tk), al_cons(ins, acc)))
        );
      } else {
        return xa_be_x64_ssc_rw(r1, keep_m, al_cons(al_list(int64_t{4}, r, tk), al_cons(ins, acc)));
      }
    } else if ((op == int64_t{140}) &&
      al_is_pair(r1) &&
      (al_head(al_head(r1)) == int64_t{141}) &&
      (al_nth(int64_t{1}, al_head(r1)) == al_nth(int64_t{2}, ins)) &&
      al_is_pair(al_tail(r1))) {
      const auto r = al_nth(int64_t{2}, ins);
      const auto r2 = al_tail(r1);
      const auto x2 = al_head(r2);
      const auto sp_p = ((al_head(x2) == int64_t{3}) &&
        (al_nth(int64_t{1}, x2) == int64_t{5}) &&
        (al_nth(int64_t{3}, x2) == r) &&
        al_is_pair(al_tail(r2)));
      const auto jins0 = al_if(al_truthy(sp_p), [&]() { return al_head(al_tail(r2)); }, [&]() { return x2; });
      const auto jins = al_if((al_head(jins0) == int64_t{6}), [&]() { return al_list(int64_t{5}, al_nth(int64_t{1}, jins0), al_nth(int64_t{2}, jins0)); }, [&]() { return jins0; });
      const auto after = al_if(al_truthy(sp_p), [&]() { return al_tail(al_tail(r2)); }, [&]() { return al_tail(r2); });
      const auto ent = al_if(((al_head(jins0) == int64_t{5}) || (al_head(jins0) == int64_t{6})), [&]() { return al_get(keep_m, al_nth(int64_t{2}, jins0)); }, [&]() { return nullptr; });
      if ((!al_is_null(ent)) &&
        (al_nth(int64_t{0}, ent) == r) &&
        al_equal(al_nth(int64_t{3}, ent), al_if(al_truthy(sp_p), [&]() { return al_nth(int64_t{2}, x2); }, [&]() { return nullptr; }))) {
        const auto ft = al_nth(int64_t{1}, ent);
        const auto off = al_nth(int64_t{3}, ent);
        const auto dead_r = al_nth(int64_t{4}, ent);
        if ((!al_is_null(off)) && al_truthy(dead_r)) {
          return xa_be_x64_ssc_rw(
            after,
            keep_m,
            al_cons(al_list(int64_t{142}, int64_t{5}, off, ft), al_cons(jins, acc))
          );
        } else if (!al_is_null(off)) {
          return xa_be_x64_ssc_rw(
            after,
            keep_m,
            al_cons(al_list(int64_t{3}, int64_t{5}, off, r), al_cons(al_list(int64_t{4}, r, ft), al_cons(jins, acc)))
          );
        } else {
          return xa_be_x64_ssc_rw(after, keep_m, al_cons(al_list(int64_t{4}, r, ft), al_cons(jins, acc)));
        }
      } else {
        return xa_be_x64_ssc_rw(r1, keep_m, al_cons(ins, acc));
      }
    } else {
      return xa_be_x64_ssc_rw(r1, keep_m, al_cons(ins, acc));
    }
  }
}

/// Annotate each spilled `keep-m` entry with whether `r` is proved dead after `jcc` on both fallthrough and `L_tgt`.
// local
[[nodiscard]] AlVal xa_be_x64_ssc_annotate(auto xs, auto km, auto lbl_to_bid, auto live_in_m) {
  if (al_is_null(xs)) {
    return km;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    if ((op == int64_t{140}) &&
      al_is_pair(r1) &&
      (al_head(al_head(r1)) == int64_t{141}) &&
      (al_nth(int64_t{1}, al_head(r1)) == al_nth(int64_t{2}, ins)) &&
      al_is_pair(al_tail(r1))) {
      const auto r = al_nth(int64_t{2}, ins);
      const auto r2 = al_tail(r1);
      const auto x2 = al_head(r2);
      const auto sp_p = ((al_head(x2) == int64_t{3}) &&
        (al_nth(int64_t{1}, x2) == int64_t{5}) &&
        (al_nth(int64_t{3}, x2) == r) &&
        al_is_pair(al_tail(r2)));
      const auto jins = al_if(al_truthy(sp_p), [&]() { return al_head(al_tail(r2)); }, [&]() { return x2; });
      const auto after = al_if(al_truthy(sp_p), [&]() { return al_tail(al_tail(r2)); }, [&]() { return al_tail(r2); });
      const auto tgt = al_if(((al_head(jins) == int64_t{5}) || (al_head(jins) == int64_t{6})), [&]() { return al_nth(int64_t{2}, jins); }, [&]() { return nullptr; });
      const auto ent = al_if(al_is_null(tgt), [&]() { return nullptr; }, [&]() { return al_get(km, tgt); });
      if (al_truthy(sp_p) &&
        (!al_is_null(ent)) &&
        (al_nth(int64_t{0}, ent) == r) &&
        al_equal(al_nth(int64_t{3}, ent), al_nth(int64_t{2}, x2))) {
        const auto rbit = al_shl(int64_t{1}, r);
        const auto tin = xa_be_x64_lv_tgt_in(tgt, lbl_to_bid, live_in_m);
        const auto dr = al_and(
          (tin >= int64_t{0}),
          [&]() -> AlVal {
            return al_and(
              ((tin & rbit) == int64_t{0}),
              [&]() -> AlVal {
                return xa_be_x64_ssc_dead_after(after, r, rbit, lbl_to_bid, live_in_m, int64_t{24});
              }
            );
          }
        );
        return xa_be_x64_ssc_annotate(
          after,
          al_put(km, tgt, al_list(
            al_nth(int64_t{0}, ent),
            al_nth(int64_t{1}, ent),
            al_nth(int64_t{2}, ent),
            al_nth(int64_t{3}, ent),
            dr,
            al_nth(int64_t{5}, ent)
          )),
          lbl_to_bid,
          live_in_m
        );
      } else {
        return xa_be_x64_ssc_annotate(r1, km, lbl_to_bid, live_in_m);
      }
    } else {
      return xa_be_x64_ssc_annotate(r1, km, lbl_to_bid, live_in_m);
    }
  }
}

/// Sink `setcc; movzx; [mov [rbp+off], r;] jcc L_tgt` into `jcc L_tgt; mov r, 0/1` (or `movq $0/1, [rbp+off]`
/// when `r` is proved dead) + target counterpart, enabling `cmp + jcc` macro-fusion on the hot path.
[[nodiscard]] AlVal xa_be_x64_lv_sink_setcc_cold(auto ir_list, [[maybe_unused]] auto cold_first, auto lbl_to_bid, auto live_in_m) {
  if (al_is_null(ir_list)) {
    return ir_list;
  } else {
    const auto sc = xa_be_x64_ssc_scan(
      ir_list,
      int64_t{0},
      nullptr,
      AlMap{},
      AlMap{},
      AlMap{},
      AlMap{},
      AlMap{}
    );
    if (al_is_null(sc) || (al_len(al_at_c<4>(sc)) == int64_t{0})) {
      return ir_list;
    } else {
      const auto km0 = xa_be_x64_ssc_keep(
        al_map_keys(al_at_c<4>(sc)),
        al_at_c<0>(sc),
        al_at_c<1>(sc),
        al_at_c<2>(sc),
        al_at_c<3>(sc),
        al_at_c<4>(sc),
        AlMap{}
      );
      if (al_len(km0) == int64_t{0}) {
        return ir_list;
      } else {
        return xa_be_x64_ssc_rw(
          ir_list,
          al_if((al_is_null(lbl_to_bid) || al_is_null(live_in_m)), [&]() { return km0; }, [&]() { return xa_be_x64_ssc_annotate(ir_list, km0, lbl_to_bid, live_in_m); }),
          nullptr
        );
      }
    }
  }
}

/// Scan up to `steps` non-flag-reading ops past a zeroed reg `r` (`mov r, 0` / `xor r, r`) for `(28 r r); (5 "e"/"ne" L)`
/// when `r` is unmodified in between and flags die after the branch. Returns `(list rev-mid post-live tail-out tail-lives)`.
// local
[[nodiscard]] AlVal xa_be_x64_lv_ztest_ok_p(auto x, auto r_bit) {
  return al_and(
    [&]() -> AlVal {
      const auto xar_case_k = al_head(x);
      if (al_is_int(xar_case_k)) {
        switch (al_int(xar_case_k)) {
          case int64_t{1}:
          case int64_t{2}:
          case int64_t{3}:
          case int64_t{4}:
          case int64_t{11}:
          case int64_t{12}:
          case int64_t{14}:
          case int64_t{27}:
          case int64_t{34}:
          case int64_t{35}:
          case int64_t{36}:
          {
            return true;
          }
          default: break;
        }
      }
      return nullptr;
    }(),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto rw = xa_be_x64_lv_emg_rw_mask(x, int64_t{1});
        return ((rw >= int64_t{0}) && ((rw & r_bit) == int64_t{0}));
      }();
    }
  );
}

// local
[[nodiscard]] AlVal xa_be_x64_lv_ztest_scan(auto r, auto r_bit, auto xs, auto ls, int64_t steps, auto mid_rev, auto lbl_to_bid, auto live_in_m) {
  if (al_is_null(xs) || al_is_null(al_tail(xs))) {
    return nullptr;
  } else {
    const auto x = al_head(xs);
    const auto x1 = al_head(al_tail(xs));
    const auto l1 = al_head(al_tail(ls));
    if ((al_head(x) == int64_t{28}) &&
      (al_nth(int64_t{1}, x) == r) &&
      (al_nth(int64_t{2}, x) == r) &&
      ((al_head(x1) == int64_t{5}) || (al_head(x1) == int64_t{6})) &&
      (al_equal(al_nth(int64_t{1}, x1), "ne") ||
        (al_equal(al_nth(int64_t{1}, x1), "e") &&
          al_truthy(xa_be_x64_lv_tgt_fl_dead_p(al_nth(int64_t{2}, x1), lbl_to_bid, live_in_m)))) &&
      ((l1 & int64_t{65536}) == int64_t{0})) {
      return al_list(
        al_if(al_equal(al_nth(int64_t{1}, x1), "ne"), [&]() { return mid_rev; }, [&]() { return al_cons(al_list(int64_t{7}, al_nth(int64_t{2}, x1)), mid_rev); }),
        l1,
        al_tail(al_tail(xs)),
        al_tail(al_tail(ls))
      );
    } else if (steps <= int64_t{0}) {
      return nullptr;
    } else if (al_truthy(xa_be_x64_lv_ztest_ok_p(x, r_bit))) {
      return xa_be_x64_lv_ztest_scan(
        r,
        r_bit,
        al_tail(xs),
        al_tail(ls),
        al_fx_sub(steps, int64_t{1}),
        al_cons(x, mid_rev),
        lbl_to_bid,
        live_in_m
      );
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_lv_fold_zero_test(auto ins, auto rem, auto out, auto out_lives, auto lbl_to_bid, auto live_in_m, auto call_arity_m, auto ret_mask) {
  const auto r = al_nth(int64_t{1}, ins);
  if ((r == int64_t{4}) || (r == int64_t{5})) {
    return nullptr;
  } else {
    const auto hit = xa_be_x64_lv_ztest_scan(
      r,
      al_shl(int64_t{1}, r),
      out,
      out_lives,
      int64_t{6},
      nullptr,
      lbl_to_bid,
      live_in_m
    );
    if (al_is_null(hit)) {
      return nullptr;
    } else {
      const auto res = xa_be_x64_lv_prepend_rewritten(
        al_nth(int64_t{0}, hit),
        al_nth(int64_t{1}, hit),
        al_nth(int64_t{2}, hit),
        al_nth(int64_t{3}, hit),
        lbl_to_bid,
        live_in_m,
        call_arity_m,
        ret_mask
      );
      const auto nlive = al_nth(int64_t{0}, res);
      const auto nout = al_nth(int64_t{1}, res);
      const auto nlives = al_nth(int64_t{2}, res);
      const auto r_live = (!((nlive & al_shl(int64_t{1}, r)) == int64_t{0}));
      const auto drop_ok = ((!al_truthy(r_live)) &&
        ((al_head(ins) == int64_t{4}) || ((nlive & int64_t{65536}) == int64_t{0})));
      if (!al_truthy(drop_ok)) {
        const auto nl2 = xa_be_x64_lv_step(ins, nlive, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
        return al_list(rem, nl2, al_cons(ins, nout), al_cons(nlive, nlives));
      } else {
        return al_list(rem, nlive, nout, nlives);
      }
    }
  }
}

/// Dispatch extra per-opcode backward liveness folds (emergency-scratch elimination, block-local raw slot promotion,
/// imm ALU/store, zero-reg test-branch fold, narrow unscaling, distributive `shl`, and dead `movsx` before narrow store).
[[nodiscard]] AlVal xa_be_x64_lv_rw_extra(auto ins, auto op, auto rem, auto o0, [[maybe_unused]] auto o0_op, auto l0, auto out, auto out_lives, auto lbl_to_bid, auto live_in_m, auto call_arity_m, auto ret_mask, auto local_slot_m) {
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{3}:
      {
        const auto e = xa_be_x64_lv_elim_emg_sc(
          ins,
          out,
          out_lives,
          local_slot_m,
          lbl_to_bid,
          live_in_m,
          call_arity_m,
          ret_mask
        );
        if (!al_is_null(e)) {
          return al_list(rem, al_nth(int64_t{0}, e), al_nth(int64_t{1}, e), al_nth(int64_t{2}, e));
        } else {
          const auto p = xa_be_x64_lv_prom_local_slot(
            ins,
            out,
            out_lives,
            local_slot_m,
            lbl_to_bid,
            live_in_m,
            call_arity_m,
            ret_mask
          );
          if (al_is_null(p)) {
            return nullptr;
          } else {
            return al_list(rem, al_nth(int64_t{0}, p), al_nth(int64_t{1}, p), al_nth(int64_t{2}, p));
          }
        }
      }
      case int64_t{1}:
      {
        return xa_be_x64_lv_fold_bt_mask(
          ins,
          rem,
          out,
          out_lives,
          lbl_to_bid,
          live_in_m,
          call_arity_m,
          ret_mask
        );
      }
      case int64_t{4}:
      {
        const auto zt = [&]() -> AlVal {
          if (al_equal(al_nth(int64_t{2}, ins), int64_t{0})) {
            return xa_be_x64_lv_fold_zero_test(
              ins,
              rem,
              out,
              out_lives,
              lbl_to_bid,
              live_in_m,
              call_arity_m,
              ret_mask
            );
          } else {
            return nullptr;
          }
        }();
        if (!al_is_null(zt)) {
          return zt;
        } else {
          const auto cb = xa_be_x64_lv_fold_cmov_bool(
            ins,
            rem,
            out,
            out_lives,
            lbl_to_bid,
            live_in_m,
            call_arity_m,
            ret_mask
          );
          if (!al_is_null(cb)) {
            return cb;
          } else {
            return xa_be_x64_lv_fold_imm_alu(
              ins,
              rem,
              o0,
              l0,
              out,
              out_lives,
              lbl_to_bid,
              live_in_m,
              call_arity_m,
              ret_mask
            );
          }
        }
      }
      case int64_t{27}:
      case int64_t{163}:
      {
        if (al_nth(int64_t{1}, ins) == al_nth(int64_t{2}, ins)) {
          return xa_be_x64_lv_fold_zero_test(
            ins,
            rem,
            out,
            out_lives,
            lbl_to_bid,
            live_in_m,
            call_arity_m,
            ret_mask
          );
        } else {
          return nullptr;
        }
      }
      case int64_t{38}:
      case int64_t{40}:
      case int64_t{42}:
      case int64_t{120}:
      case int64_t{135}:
      case int64_t{245}:
      case int64_t{246}:
      case int64_t{247}:
      case int64_t{261}:
      {
        return xa_be_x64_lv_unscale_narrow(
          ins,
          rem,
          out,
          out_lives,
          lbl_to_bid,
          live_in_m,
          call_arity_m,
          ret_mask
        );
      }
      case int64_t{34}:
      {
        return xa_be_x64_lv_fold_shl_dist(
          ins,
          rem,
          out,
          out_lives,
          lbl_to_bid,
          live_in_m,
          call_arity_m,
          ret_mask
        );
      }
      case int64_t{145}:
      {
        return xa_be_x64_lv_fold_sext_store(
          ins,
          rem,
          o0,
          l0,
          out,
          out_lives,
          lbl_to_bid,
          live_in_m,
          call_arity_m,
          ret_mask
        );
      }
      default: break;
    }
  }
  return nullptr;
}

/// Scan function `xs` once: returns nil if indirect `jmp-r` (60) exists, else `(cons t slot-ok-p)` where `slot-ok-p`
/// proves every frame access is an aligned 8-byte `(2/3/142)` slot access with zero `rbp`/`rsp` escapes.
[[nodiscard]] AlVal xa_be_x64_lr_fn_ok(auto xs, auto gc_lo, auto safe_min, auto slot_ok) {
  if (al_is_null(xs)) {
    return al_cons(true, slot_ok);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    if (op == int64_t{60}) {
      return nullptr;
    } else if (!al_truthy(slot_ok)) {
      return xa_be_x64_lr_fn_ok(r1, gc_lo, safe_min, nullptr);
    } else if (((op == int64_t{2}) || (op == int64_t{3}) || (op == int64_t{142})) &&
      (al_if((op == int64_t{2}), [&]() { return al_nth(int64_t{2}, ins); }, [&]() { return al_nth(int64_t{1}, ins); }) == int64_t{5}) &&
      ((op == int64_t{142}) ||
        al_truthy(xa_be_x64_lr_gpr_p(al_if((op == int64_t{2}), [&]() { return al_nth(int64_t{1}, ins); }, [&]() { return al_nth(int64_t{3}, ins); }))))) {
      const auto off = al_if((op == int64_t{2}), [&]() { return al_nth(int64_t{3}, ins); }, [&]() { return al_nth(int64_t{2}, ins); });
      return xa_be_x64_lr_fn_ok(
        r1,
        gc_lo,
        safe_min,
        (((off & int64_t{7}) == int64_t{0}) && ((off >= gc_lo) || (off >= safe_min)))
      );
    } else if (al_truthy([&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_is_int(xar_case_k)) {
        switch (al_int(xar_case_k)) {
          case int64_t{0}:
          case int64_t{5}:
          case int64_t{6}:
          case int64_t{7}:
          case int64_t{8}:
          case int64_t{9}:
          case int64_t{20}:
          case int64_t{21}:
          case int64_t{46}:
          case int64_t{47}:
          case int64_t{48}:
          case int64_t{49}:
          case int64_t{50}:
          case int64_t{51}:
          case int64_t{52}:
          case int64_t{53}:
          case int64_t{68}:
          case int64_t{75}:
          case int64_t{82}:
          case int64_t{83}:
          case int64_t{85}:
          case int64_t{86}:
          case int64_t{87}:
          case int64_t{88}:
          case int64_t{89}:
          case int64_t{90}:
          case int64_t{91}:
          case int64_t{94}:
          case int64_t{99}:
          case int64_t{100}:
          case int64_t{101}:
          case int64_t{102}:
          case int64_t{103}:
          case int64_t{104}:
          case int64_t{105}:
          case int64_t{108}:
          case int64_t{109}:
          case int64_t{110}:
          case int64_t{112}:
          case int64_t{113}:
          case int64_t{116}:
          case int64_t{117}:
          case int64_t{118}:
          case int64_t{119}:
          case int64_t{123}:
          case int64_t{124}:
          case int64_t{125}:
          case int64_t{129}:
          case int64_t{130}:
          case int64_t{131}:
          case int64_t{133}:
          case int64_t{150}:
          case int64_t{152}:
          case int64_t{153}:
          case int64_t{154}:
          case int64_t{155}:
          case int64_t{156}:
          case int64_t{157}:
          case int64_t{158}:
          case int64_t{159}:
          case int64_t{160}:
          case int64_t{161}:
          case int64_t{162}:
          case int64_t{164}:
          case int64_t{165}:
          case int64_t{166}:
          case int64_t{167}:
          case int64_t{168}:
          case int64_t{169}:
          case int64_t{170}:
          case int64_t{172}:
          case int64_t{173}:
          case int64_t{174}:
          case int64_t{175}:
          case int64_t{176}:
          case int64_t{179}:
          case int64_t{180}:
          case int64_t{181}:
          case int64_t{184}:
          case int64_t{185}:
          case int64_t{186}:
          case int64_t{191}:
          case int64_t{192}:
          case int64_t{193}:
          case int64_t{194}:
          case int64_t{195}:
          case int64_t{198}:
          case int64_t{199}:
          case int64_t{200}:
          case int64_t{201}:
          case int64_t{202}:
          case int64_t{203}:
          case int64_t{204}:
          case int64_t{205}:
          case int64_t{206}:
          case int64_t{208}:
          case int64_t{209}:
          case int64_t{212}:
          case int64_t{213}:
          case int64_t{214}:
          case int64_t{215}:
          case int64_t{216}:
          case int64_t{217}:
          case int64_t{218}:
          case int64_t{219}:
          case int64_t{220}:
          case int64_t{221}:
          case int64_t{222}:
          case int64_t{223}:
          case int64_t{224}:
          case int64_t{225}:
          case int64_t{226}:
          case int64_t{227}:
          case int64_t{228}:
          case int64_t{229}:
          case int64_t{230}:
          case int64_t{231}:
          case int64_t{232}:
          case int64_t{233}:
          case int64_t{234}:
          case int64_t{237}:
          case int64_t{239}:
          case int64_t{240}:
          case int64_t{241}:
          case int64_t{242}:
          case int64_t{249}:
          case int64_t{250}:
          case int64_t{251}:
          case int64_t{252}:
          case int64_t{253}:
          case int64_t{254}:
          case int64_t{255}:
          case int64_t{256}:
          case int64_t{257}:
          case int64_t{258}:
          case int64_t{262}:
          case int64_t{264}:
          case int64_t{265}:
          case int64_t{267}:
          case int64_t{268}:
          case int64_t{269}:
          case int64_t{270}:
          {
            return nullptr;
          }
          case int64_t{54}:
          case int64_t{55}:
          case int64_t{243}:
          case int64_t{244}:
          {
            return true;
          }
          case int64_t{1}:
          {
            return ((!(al_equal(ins, sexp(int64_t{1}, int64_t{5}, int64_t{4})))) &&
              (!(al_equal(ins, sexp(int64_t{1}, int64_t{4}, int64_t{5})))) &&
              (!(al_truthy(xa_be_x64_lr_gpr_p(al_nth(int64_t{1}, ins))) &&
                al_truthy(xa_be_x64_lr_gpr_p(al_nth(int64_t{2}, ins))))));
          }
          case int64_t{14}:
          {
            return (!((al_truthy(xa_be_x64_lr_gpr_p(al_nth(int64_t{1}, ins))) &&
                al_truthy(xa_be_x64_lr_gpr_p(al_nth(int64_t{2}, ins)))) ||
              ((al_equal(ins, sexp(int64_t{14}, int64_t{11}, int64_t{4}, int64_t{8})) ||
                  al_equal(ins, sexp(int64_t{14}, int64_t{11}, int64_t{5}, int64_t{16}))) &&
                al_is_pair(r1) &&
                al_equal(al_head(r1), sexp(int64_t{71}, int64_t{224}, int64_t{11}))) ||
              (al_equal(ins, sexp(int64_t{14}, int64_t{9}, int64_t{5}, int64_t{16})) &&
                al_is_pair(r1) &&
                al_equal(al_head(r1), sexp(int64_t{71}, int64_t{224}, int64_t{9}))) ||
              (al_truthy(xa_be_x64_lr_gpr_p(al_nth(int64_t{1}, ins))) &&
                (al_nth(int64_t{2}, ins) == int64_t{5}) &&
                (al_nth(int64_t{3}, ins) >= gc_lo) &&
                al_is_pair(r1) &&
                ((al_head(al_head(r1)) == int64_t{9}) ||
                  (al_equal(al_head(r1), sexp(int64_t{163}, int64_t{11}, int64_t{11})) &&
                    al_is_pair(al_tail(r1)) &&
                    al_equal(al_head(al_tail(r1)), sexp(int64_t{71}, int64_t{224}, int64_t{11})) &&
                    al_is_pair(al_tail(al_tail(r1))) &&
                    (al_head(al_nth(int64_t{2}, r1)) == int64_t{9}))))));
          }
          case int64_t{18}:
          {
            return ((al_nth(int64_t{1}, ins) == int64_t{4}) ||
              ((al_nth(int64_t{1}, ins) == int64_t{5}) &&
                (!(al_is_pair(r1) && al_equal(al_head(r1), sexp(int64_t{1}, int64_t{5}, int64_t{4}))))));
          }
          case int64_t{11}:
          case int64_t{12}:
          {
            return (al_nth(int64_t{1}, ins) == int64_t{5});
          }
          case int64_t{19}:
          {
            return (al_nth(int64_t{1}, ins) == int64_t{4});
          }
          case int64_t{22}:
          {
            return ((!(al_equal(ins, sexp(int64_t{22}, int64_t{4}, int64_t{11})))) &&
              (!(al_equal(ins, sexp(int64_t{22}, int64_t{9}, int64_t{4})))) &&
              (!(al_truthy(xa_be_x64_lr_gpr_p(al_nth(int64_t{1}, ins))) &&
                al_truthy(xa_be_x64_lr_gpr_p(al_nth(int64_t{2}, ins))))));
          }
          case int64_t{4}:
          case int64_t{10}:
          case int64_t{13}:
          case int64_t{15}:
          case int64_t{16}:
          case int64_t{31}:
          case int64_t{32}:
          case int64_t{33}:
          case int64_t{34}:
          case int64_t{35}:
          case int64_t{36}:
          case int64_t{57}:
          case int64_t{58}:
          case int64_t{59}:
          case int64_t{61}:
          case int64_t{62}:
          case int64_t{63}:
          case int64_t{64}:
          case int64_t{65}:
          case int64_t{66}:
          case int64_t{67}:
          case int64_t{70}:
          case int64_t{80}:
          case int64_t{84}:
          case int64_t{93}:
          case int64_t{96}:
          case int64_t{98}:
          case int64_t{107}:
          case int64_t{115}:
          case int64_t{122}:
          case int64_t{128}:
          case int64_t{132}:
          case int64_t{137}:
          case int64_t{138}:
          case int64_t{141}:
          case int64_t{142}:
          case int64_t{151}:
          case int64_t{177}:
          case int64_t{178}:
          case int64_t{183}:
          case int64_t{207}:
          case int64_t{235}:
          case int64_t{236}:
          case int64_t{238}:
          case int64_t{260}:
          case int64_t{266}:
          case int64_t{271}:
          case int64_t{272}:
          {
            return (!(al_truthy(xa_be_x64_lr_gpr_p(al_nth(int64_t{1}, ins)))));
          }
          case int64_t{17}:
          case int64_t{71}:
          case int64_t{79}:
          case int64_t{81}:
          case int64_t{92}:
          case int64_t{95}:
          case int64_t{97}:
          case int64_t{106}:
          case int64_t{111}:
          case int64_t{114}:
          case int64_t{121}:
          case int64_t{126}:
          case int64_t{127}:
          case int64_t{134}:
          case int64_t{140}:
          case int64_t{171}:
          case int64_t{259}:
          {
            return (!(al_truthy(xa_be_x64_lr_gpr_p(al_nth(int64_t{2}, ins)))));
          }
          case int64_t{2}:
          case int64_t{23}:
          case int64_t{24}:
          case int64_t{25}:
          case int64_t{26}:
          case int64_t{27}:
          case int64_t{28}:
          case int64_t{29}:
          case int64_t{30}:
          case int64_t{37}:
          case int64_t{38}:
          case int64_t{56}:
          case int64_t{69}:
          case int64_t{77}:
          case int64_t{78}:
          case int64_t{135}:
          case int64_t{139}:
          case int64_t{143}:
          case int64_t{163}:
          case int64_t{189}:
          case int64_t{211}:
          case int64_t{245}:
          case int64_t{261}:
          {
            return (!(al_truthy(xa_be_x64_lr_gpr_p(al_nth(int64_t{1}, ins))) &&
              al_truthy(xa_be_x64_lr_gpr_p(al_nth(int64_t{2}, ins)))));
          }
          case int64_t{3}:
          case int64_t{39}:
          case int64_t{72}:
          case int64_t{73}:
          case int64_t{74}:
          case int64_t{136}:
          case int64_t{144}:
          {
            return (!(al_truthy(xa_be_x64_lr_gpr_p(al_nth(int64_t{1}, ins))) &&
              al_truthy(xa_be_x64_lr_gpr_p(al_nth(int64_t{3}, ins)))));
          }
          case int64_t{76}:
          case int64_t{145}:
          case int64_t{196}:
          case int64_t{197}:
          case int64_t{210}:
          {
            return (!(al_truthy(xa_be_x64_lr_gpr_p(al_nth(int64_t{2}, ins))) &&
              al_truthy(xa_be_x64_lr_gpr_p(al_nth(int64_t{3}, ins)))));
          }
          case int64_t{40}:
          case int64_t{41}:
          case int64_t{42}:
          case int64_t{43}:
          case int64_t{44}:
          case int64_t{45}:
          case int64_t{120}:
          case int64_t{148}:
          case int64_t{187}:
          case int64_t{188}:
          case int64_t{190}:
          case int64_t{246}:
          case int64_t{247}:
          case int64_t{248}:
          {
            return (!(al_truthy(xa_be_x64_lr_gpr_p(al_nth(int64_t{1}, ins))) &&
              al_truthy(xa_be_x64_lr_gpr_p(al_nth(int64_t{2}, ins))) &&
              al_truthy(xa_be_x64_lr_gpr_p(al_nth(int64_t{3}, ins)))));
          }
          default: break;
        }
      }
      return true;
    }())) {
      return xa_be_x64_lr_fn_ok(r1, gc_lo, safe_min, nullptr);
    } else {
      return xa_be_x64_lr_fn_ok(r1, gc_lo, safe_min, slot_ok);
    }
  }
}

/// True when raw frame slot `[rbp+off]` is never loaded (`op 2`) outside single-block loop `(0 lh)..(5/6 "l" lh)`.
[[nodiscard]] AlVal xa_be_x64_st_slot_out_ok(auto xs, auto lh, auto off, int64_t st) {
  if (al_is_null(xs)) {
    return (st == int64_t{2});
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((op == int64_t{0}) && al_equal(al_nth(int64_t{1}, ins), lh)) {
      if (st == int64_t{0}) {
        return xa_be_x64_st_slot_out_ok(al_tail(xs), lh, off, int64_t{1});
      } else {
        return nullptr;
      }
    } else if ((st == int64_t{1}) &&
      ((op == int64_t{5}) || (op == int64_t{6})) &&
      al_equal(al_nth(int64_t{1}, ins), "l") &&
      al_equal(al_nth(int64_t{2}, ins), lh)) {
      return xa_be_x64_st_slot_out_ok(al_tail(xs), lh, off, int64_t{2});
    } else if ((!(st == int64_t{1})) &&
      (op == int64_t{2}) &&
      (al_nth(int64_t{2}, ins) == int64_t{5}) &&
      (al_nth(int64_t{3}, ins) == off)) {
      return nullptr;
    } else {
      return xa_be_x64_st_slot_out_ok(al_tail(xs), lh, off, st);
    }
  }
}

/// True when GPR `r` is neither `rsp` (4) nor `rbp` (5).
// local
[[nodiscard]] AlVal xa_be_x64_lr_gpr_p(auto r) {
  return ((!(r == int64_t{4})) && (!(r == int64_t{5})));
}

/// Classify one straight-line loop-header prefix instruction into `(list rmask wmask wflags rslot wslot sink-ok)`, or nil.
// local
[[nodiscard]] AlVal xa_be_x64_lr_ins_info(auto ins, auto gc_lo, auto safe_min, auto init_bad, auto slot_ok) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{1}:
      case int64_t{14}:
      {
        const auto d = al_nth(int64_t{1}, ins);
        const auto s = al_nth(int64_t{2}, ins);
        if (al_truthy(xa_be_x64_lr_gpr_p(d)) && al_truthy(xa_be_x64_lr_gpr_p(s))) {
          return al_list(al_shl(int64_t{1}, s), al_shl(int64_t{1}, d), nullptr, nullptr, nullptr, true);
        } else {
          return nullptr;
        }
      }
      case int64_t{4}:
      {
        const auto d = al_nth(int64_t{1}, ins);
        if (al_truthy(xa_be_x64_lr_gpr_p(d))) {
          return al_list(int64_t{0}, al_shl(int64_t{1}, d), nullptr, nullptr, nullptr, true);
        } else {
          return nullptr;
        }
      }
      case int64_t{163}:
      {
        const auto d = al_nth(int64_t{1}, ins);
        if ((d == al_nth(int64_t{2}, ins)) && al_truthy(xa_be_x64_lr_gpr_p(d))) {
          return al_list(int64_t{0}, al_shl(int64_t{1}, d), true, nullptr, nullptr, true);
        } else {
          return nullptr;
        }
      }
      case int64_t{10}:
      case int64_t{13}:
      {
        const auto r = al_nth(int64_t{1}, ins);
        if (al_truthy(xa_be_x64_lr_gpr_p(r))) {
          return al_list(al_shl(int64_t{1}, r), int64_t{0}, true, nullptr, nullptr, nullptr);
        } else {
          return nullptr;
        }
      }
      case int64_t{22}:
      case int64_t{28}:
      case int64_t{263}:
      {
        const auto a = al_nth(int64_t{1}, ins);
        const auto b = al_nth(int64_t{2}, ins);
        if (al_truthy(xa_be_x64_lr_gpr_p(a)) && al_truthy(xa_be_x64_lr_gpr_p(b))) {
          return al_list(
            (al_shl(int64_t{1}, a) | al_shl(int64_t{1}, b)),
            int64_t{0},
            true,
            nullptr,
            nullptr,
            nullptr
          );
        } else {
          return nullptr;
        }
      }
      case int64_t{11}:
      case int64_t{12}:
      case int64_t{31}:
      case int64_t{32}:
      case int64_t{33}:
      case int64_t{61}:
      case int64_t{62}:
      case int64_t{266}:
      {
        const auto d = al_nth(int64_t{1}, ins);
        if (al_truthy(xa_be_x64_lr_gpr_p(d))) {
          return al_list(
            al_shl(int64_t{1}, d),
            al_shl(int64_t{1}, d),
            (!(op == int64_t{62})),
            nullptr,
            nullptr,
            true
          );
        } else {
          return nullptr;
        }
      }
      case int64_t{34}:
      case int64_t{35}:
      case int64_t{36}:
      case int64_t{183}:
      {
        const auto d = al_nth(int64_t{1}, ins);
        const auto k = al_nth(int64_t{2}, ins);
        if (al_truthy(xa_be_x64_lr_gpr_p(d)) && al_is_int(k)) {
          return al_list(
            al_shl(int64_t{1}, d),
            al_shl(int64_t{1}, d),
            (!((k & int64_t{63}) == int64_t{0})),
            nullptr,
            nullptr,
            true
          );
        } else {
          return nullptr;
        }
      }
      case int64_t{23}:
      case int64_t{24}:
      case int64_t{25}:
      case int64_t{26}:
      case int64_t{27}:
      case int64_t{37}:
      {
        const auto d = al_nth(int64_t{1}, ins);
        const auto s = al_nth(int64_t{2}, ins);
        if (al_truthy(xa_be_x64_lr_gpr_p(d)) && al_truthy(xa_be_x64_lr_gpr_p(s))) {
          return al_list(
            al_if(((op == int64_t{27}) && (d == s)), [&]() { return int64_t{0}; }, [&]() { return (al_shl(int64_t{1}, d) | al_shl(int64_t{1}, s)); }),
            al_shl(int64_t{1}, d),
            true,
            nullptr,
            nullptr,
            true
          );
        } else {
          return nullptr;
        }
      }
      case int64_t{77}:
      {
        const auto d = al_nth(int64_t{1}, ins);
        const auto s = al_nth(int64_t{2}, ins);
        if (al_truthy(xa_be_x64_lr_gpr_p(d)) && al_truthy(xa_be_x64_lr_gpr_p(s))) {
          return al_list(al_shl(int64_t{1}, s), al_shl(int64_t{1}, d), true, nullptr, nullptr, true);
        } else {
          return nullptr;
        }
      }
      case int64_t{148}:
      {
        const auto d = al_nth(int64_t{1}, ins);
        const auto b = al_nth(int64_t{2}, ins);
        const auto x = al_nth(int64_t{3}, ins);
        if (al_truthy(xa_be_x64_lr_gpr_p(d)) &&
          al_truthy(xa_be_x64_lr_gpr_p(b)) &&
          al_truthy(xa_be_x64_lr_gpr_p(x))) {
          return al_list(
            (al_shl(int64_t{1}, b) | al_shl(int64_t{1}, x)),
            al_shl(int64_t{1}, d),
            nullptr,
            nullptr,
            nullptr,
            true
          );
        } else {
          return nullptr;
        }
      }
      case int64_t{2}:
      {
        const auto d = al_nth(int64_t{1}, ins);
        const auto off = al_nth(int64_t{3}, ins);
        if (al_truthy(slot_ok) &&
          (al_nth(int64_t{2}, ins) == int64_t{5}) &&
          al_truthy(xa_be_x64_lr_gpr_p(d)) &&
          (off < int64_t{-8}) &&
          (off >= safe_min) &&
          ((off & int64_t{7}) == int64_t{0})) {
          return al_list(int64_t{0}, al_shl(int64_t{1}, d), nullptr, off, nullptr, true);
        } else {
          return nullptr;
        }
      }
      case int64_t{3}:
      {
        const auto off = al_nth(int64_t{2}, ins);
        const auto s = al_nth(int64_t{3}, ins);
        if (al_truthy(slot_ok) &&
          (al_nth(int64_t{1}, ins) == int64_t{5}) &&
          al_truthy(xa_be_x64_lr_gpr_p(s)) &&
          (off < gc_lo) &&
          (off >= safe_min) &&
          ((off & int64_t{7}) == int64_t{0}) &&
          (!(al_has(init_bad, off)))) {
          return al_list(al_shl(int64_t{1}, s), int64_t{0}, nullptr, nullptr, off, true);
        } else {
          return nullptr;
        }
      }
      default: break;
    }
  }
  return nullptr;
}

/// Parse top-tested loop prefix up to `(5/6 cc L_exit)` (1..16 allowed prefix ops); returns `(list p-rev jcc rest)` or nil.
// local
[[nodiscard]] AlVal xa_be_x64_lr_parse_hdr(auto xs, auto lh, auto k, auto gc_lo, auto safe_min, auto init_bad, auto slot_ok, auto p_rev) {
  if (al_is_null(xs) || (k > int64_t{16})) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (((op == int64_t{5}) || (op == int64_t{6})) &&
      (k > int64_t{0}) &&
      al_truthy(xa_be_x64_invertible_cc_p(al_nth(int64_t{1}, ins))) &&
      al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{2}, ins))) &&
      (!(al_equal(al_nth(int64_t{2}, ins), lh)))) {
      return al_list(p_rev, ins, al_tail(xs));
    } else if (!(al_is_null(xa_be_x64_lr_ins_info(ins, gc_lo, safe_min, init_bad, slot_ok)))) {
      return xa_be_x64_lr_parse_hdr(
        al_tail(xs),
        lh,
        al_fx_add(k, int64_t{1}),
        gc_lo,
        safe_min,
        init_bad,
        slot_ok,
        al_cons(ins, p_rev)
      );
    } else {
      return nullptr;
    }
  }
}

/// Collect a call-free single-block loop body up to `(7/8 lh)` (1..160 ops), tracking frame slots read-before-write.
// local
[[nodiscard]] AlVal xa_be_x64_lr_scan_body(auto xs, auto lh, auto n, auto cold_first, auto wslots, auto rslots, auto acc) {
  if (al_is_null(xs) || (n > int64_t{160})) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (al_is_pair(cold_first) && al_equal(ins, cold_first)) {
      return nullptr;
    } else if (((op == int64_t{7}) || (op == int64_t{8})) &&
      al_equal(al_nth(int64_t{1}, ins), lh) &&
      (n > int64_t{0})) {
      return al_list(acc, rslots, al_tail(xs));
    } else if (al_truthy([&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_is_int(xar_case_k)) {
        switch (al_int(xar_case_k)) {
          case int64_t{0}:
          case int64_t{5}:
          case int64_t{6}:
          case int64_t{7}:
          case int64_t{8}:
          case int64_t{9}:
          case int64_t{21}:
          case int64_t{53}:
          case int64_t{59}:
          case int64_t{60}:
          case int64_t{75}:
          {
            return true;
          }
          default: break;
        }
      }
      return nullptr;
    }())) {
      return nullptr;
    } else if (((op == int64_t{3}) || (op == int64_t{142})) && (al_nth(int64_t{1}, ins) == int64_t{5})) {
      return xa_be_x64_lr_scan_body(
        al_tail(xs),
        lh,
        al_fx_add(n, int64_t{1}),
        cold_first,
        al_put(wslots, al_nth(int64_t{2}, ins), true),
        rslots,
        al_cons(ins, acc)
      );
    } else if ((op == int64_t{2}) && (al_nth(int64_t{2}, ins) == int64_t{5})) {
      const auto off = al_nth(int64_t{3}, ins);
      return xa_be_x64_lr_scan_body(
        al_tail(xs),
        lh,
        al_fx_add(n, int64_t{1}),
        cold_first,
        wslots,
        al_if(al_has(wslots, off), [&]() { return rslots; }, [&]() { return al_put(rslots, off, true); }),
        al_cons(ins, acc)
      );
    } else {
      return xa_be_x64_lr_scan_body(
        al_tail(xs),
        lh,
        al_fx_add(n, int64_t{1}),
        cold_first,
        wslots,
        rslots,
        al_cons(ins, acc)
      );
    }
  }
}

/// Compute exact 17-bit liveness at entry of reversed body `b-rev` starting from `live-out`.
// local
[[nodiscard]] AlVal xa_be_x64_lr_body_live(auto b_rev, auto live, auto lbl_to_bid, auto live_in_m, auto call_arity_m, auto ret_mask) {
  if (al_is_null(b_rev)) {
    return live;
  } else {
    return xa_be_x64_lr_body_live(
      al_tail(b_rev),
      xa_be_x64_lv_step(al_head(b_rev), live, lbl_to_bid, live_in_m, call_arity_m, ret_mask),
      lbl_to_bid,
      live_in_m,
      call_arity_m,
      ret_mask
    );
  }
}

/// Backward slice of reversed header prefix `p-rev` into `(cons p-loop-fwd p-exit-fwd)` given `(need-m, need-sl)`.
// local
[[nodiscard]] AlVal xa_be_x64_lr_slice(auto p_rev, auto gc_lo, auto safe_min, auto init_bad, auto slot_ok, auto need_m, auto need_sl, auto k_acc, auto e_acc) {
  if (al_is_null(p_rev)) {
    return al_cons(k_acc, e_acc);
  } else {
    const auto ins = al_head(p_rev);
    const auto inf = xa_be_x64_lr_ins_info(ins, gc_lo, safe_min, init_bad, slot_ok);
    const auto rm = al_nth(int64_t{0}, inf);
    const auto wm = al_nth(int64_t{1}, inf);
    const auto wf = al_nth(int64_t{2}, inf);
    const auto rs = al_nth(int64_t{3}, inf);
    const auto ws = al_nth(int64_t{4}, inf);
    if ((!(al_truthy(al_nth(int64_t{5}, inf)))) ||
      (!((wm & need_m) == int64_t{0})) ||
      (al_truthy(wf) && (!((need_m & int64_t{65536}) == int64_t{0}))) ||
      ((!al_is_null(ws)) && al_has(need_sl, ws))) {
      return xa_be_x64_lr_slice(
        al_tail(p_rev),
        gc_lo,
        safe_min,
        init_bad,
        slot_ok,
        ((need_m & (int64_t{131071} ^ (wm | (al_truthy(wf) ? int64_t{65536} : int64_t{0})))) | rm),
        [&]() -> AlVal {
          const auto ns0 = al_if(al_is_null(ws), [&]() { return need_sl; }, [&]() { return al_del(need_sl, ws); });
          if (al_is_null(rs)) {
            return ns0;
          } else {
            return al_put(ns0, rs, true);
          }
        }(),
        al_cons(ins, k_acc),
        e_acc
      );
    } else {
      return xa_be_x64_lr_slice(
        al_tail(p_rev),
        gc_lo,
        safe_min,
        init_bad,
        slot_ok,
        need_m,
        need_sl,
        k_acc,
        al_cons(ins, e_acc)
      );
    }
  }
}

/// Fetch symbolic GPR value `r` from `reg-m` (defaulting to `(r <id>)`).
// local
[[nodiscard]] AlVal xa_be_x64_lr_rg(auto reg_m, auto r) {
  if (al_has(reg_m, r)) {
    return al_get(reg_m, r);
  } else {
    return al_list(al_sym("r"), r);
  }
}

/// Fetch symbolic frame-slot value `off` from `slot-m` (defaulting to `(s <off>)`).
// local
[[nodiscard]] AlVal xa_be_x64_lr_sg(auto slot_m, auto off) {
  if (al_has(slot_m, off)) {
    return al_get(slot_m, off);
  } else {
    return al_list(al_sym("s"), off);
  }
}

/// Symbolically execute allowed prefix ops `xs` into `(list reg-m slot-m fl wslots)` for translation validation.
// local
[[nodiscard]] AlVal xa_be_x64_lr_sym_run(auto xs, auto reg_m, auto slot_m, auto fl, auto wsl) {
  if (al_is_null(xs)) {
    return al_list(reg_m, slot_m, fl, wsl);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto xar_case_k = op;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{1}:
        {
          return xa_be_x64_lr_sym_run(
            al_tail(xs),
            al_put(reg_m, al_nth(int64_t{1}, ins), xa_be_x64_lr_rg(reg_m, al_nth(int64_t{2}, ins))),
            slot_m,
            fl,
            wsl
          );
        }
        case int64_t{4}:
        {
          return xa_be_x64_lr_sym_run(
            al_tail(xs),
            al_put(reg_m, al_nth(int64_t{1}, ins), al_list(al_sym("k"), al_nth(int64_t{2}, ins))),
            slot_m,
            fl,
            wsl
          );
        }
        case int64_t{163}:
        {
          return xa_be_x64_lr_sym_run(
            al_tail(xs),
            al_put(reg_m, al_nth(int64_t{1}, ins), sexp(al_sym("k"), int64_t{0})),
            slot_m,
            sexp(al_sym("z")),
            wsl
          );
        }
        case int64_t{14}:
        {
          return xa_be_x64_lr_sym_run(
            al_tail(xs),
            al_put(reg_m, al_nth(int64_t{1}, ins), al_list(
              int64_t{14},
              xa_be_x64_lr_rg(reg_m, al_nth(int64_t{2}, ins)),
              al_nth(int64_t{3}, ins)
            )),
            slot_m,
            fl,
            wsl
          );
        }
        case int64_t{10}:
        case int64_t{13}:
        {
          return xa_be_x64_lr_sym_run(
            al_tail(xs),
            reg_m,
            slot_m,
            al_list(op, xa_be_x64_lr_rg(reg_m, al_nth(int64_t{1}, ins)), al_nth(int64_t{2}, ins)),
            wsl
          );
        }
        case int64_t{22}:
        case int64_t{28}:
        case int64_t{263}:
        {
          return xa_be_x64_lr_sym_run(
            al_tail(xs),
            reg_m,
            slot_m,
            al_list(
              op,
              xa_be_x64_lr_rg(reg_m, al_nth(int64_t{1}, ins)),
              xa_be_x64_lr_rg(reg_m, al_nth(int64_t{2}, ins))
            ),
            wsl
          );
        }
        case int64_t{11}:
        case int64_t{12}:
        case int64_t{31}:
        case int64_t{32}:
        case int64_t{33}:
        case int64_t{34}:
        case int64_t{35}:
        case int64_t{36}:
        case int64_t{183}:
        case int64_t{266}:
        {
          const auto v = al_list(op, xa_be_x64_lr_rg(reg_m, al_nth(int64_t{1}, ins)), al_nth(int64_t{2}, ins));
          return xa_be_x64_lr_sym_run(
            al_tail(xs),
            al_put(reg_m, al_nth(int64_t{1}, ins), v),
            slot_m,
            [&]() -> AlVal {
              if (((op == int64_t{34}) || (op == int64_t{35}) || (op == int64_t{36}) || (op == int64_t{183})) &&
                ((al_nth(int64_t{2}, ins) & int64_t{63}) == int64_t{0})) {
                return fl;
              } else if (op == int64_t{183}) {
                return al_list(al_sym("f"), fl, v);
              } else {
                return v;
              }
            }(),
            wsl
          );
        }
        case int64_t{61}:
        case int64_t{62}:
        {
          const auto v = al_list(op, xa_be_x64_lr_rg(reg_m, al_nth(int64_t{1}, ins)));
          return xa_be_x64_lr_sym_run(
            al_tail(xs),
            al_put(reg_m, al_nth(int64_t{1}, ins), v),
            slot_m,
            al_if((op == int64_t{61}), [&]() { return v; }, [&]() { return fl; }),
            wsl
          );
        }
        case int64_t{23}:
        case int64_t{24}:
        case int64_t{25}:
        case int64_t{26}:
        case int64_t{27}:
        case int64_t{37}:
        {
          const auto d = al_nth(int64_t{1}, ins);
          const auto s = al_nth(int64_t{2}, ins);
          const auto v = al_if(((op == int64_t{27}) && (d == s)), [&]() { return sexp(al_sym("k"), int64_t{0}); }, [&]() { return al_list(op, xa_be_x64_lr_rg(reg_m, d), xa_be_x64_lr_rg(reg_m, s)); });
          return xa_be_x64_lr_sym_run(al_tail(xs), al_put(reg_m, d, v), slot_m, v, wsl);
        }
        case int64_t{77}:
        {
          const auto v = al_list(
            int64_t{77},
            xa_be_x64_lr_rg(reg_m, al_nth(int64_t{2}, ins)),
            al_nth(int64_t{3}, ins)
          );
          return xa_be_x64_lr_sym_run(
            al_tail(xs),
            al_put(reg_m, al_nth(int64_t{1}, ins), v),
            slot_m,
            v,
            wsl
          );
        }
        case int64_t{148}:
        {
          return xa_be_x64_lr_sym_run(
            al_tail(xs),
            al_put(reg_m, al_nth(int64_t{1}, ins), al_list(
              int64_t{148},
              xa_be_x64_lr_rg(reg_m, al_nth(int64_t{2}, ins)),
              xa_be_x64_lr_rg(reg_m, al_nth(int64_t{3}, ins)),
              al_nth(int64_t{4}, ins),
              al_nth(int64_t{5}, ins)
            )),
            slot_m,
            fl,
            wsl
          );
        }
        case int64_t{2}:
        {
          return xa_be_x64_lr_sym_run(
            al_tail(xs),
            al_put(reg_m, al_nth(int64_t{1}, ins), xa_be_x64_lr_sg(slot_m, al_nth(int64_t{3}, ins))),
            slot_m,
            fl,
            wsl
          );
        }
        case int64_t{3}:
        {
          const auto off = al_nth(int64_t{2}, ins);
          return xa_be_x64_lr_sym_run(
            al_tail(xs),
            reg_m,
            al_put(slot_m, off, xa_be_x64_lr_rg(reg_m, al_nth(int64_t{3}, ins))),
            fl,
            al_put(wsl, off, true)
          );
        }
        default: break;
      }
    }
    return nullptr;
  }
}

/// Verify every GPR bit set in `mask` agrees between symbolic register maps `m1` and `m2`.
// local
[[nodiscard]] AlVal xa_be_x64_lr_regs_eq_p(auto r, auto mask, auto m1, auto m2) {
  if (r >= int64_t{16}) {
    return true;
  } else if (((mask & al_shl(int64_t{1}, r)) == int64_t{0}) ||
    al_equal(xa_be_x64_lr_rg(m1, r), xa_be_x64_lr_rg(m2, r))) {
    return xa_be_x64_lr_regs_eq_p(al_fx_add(r, int64_t{1}), mask, m1, m2);
  } else {
    return nullptr;
  }
}

/// Verify every frame offset in `offs` agrees between symbolic slot maps `s1` and `s2`.
// local
[[nodiscard]] AlVal xa_be_x64_lr_slots_eq_p(auto offs, auto s1, auto s2) {
  if (al_is_null(offs)) {
    return true;
  } else if (al_equal(xa_be_x64_lr_sg(s1, al_head(offs)), xa_be_x64_lr_sg(s2, al_head(offs)))) {
    return xa_be_x64_lr_slots_eq_p(al_tail(offs), s1, s2);
  } else {
    return nullptr;
  }
}

/// Translation-validate both body path (`P == P_loop`) and exit path (`P == P_loop ++ P_exit`).
// local
[[nodiscard]] AlVal xa_be_x64_lr_valid_p(auto p_fwd, auto p_loop, auto p_exit, auto live_b, auto rslots_b, auto live_exit) {
  const auto s_orig = xa_be_x64_lr_sym_run(p_fwd, AlMap{}, AlMap{}, al_sym("init-fl"), AlMap{});
  const auto s_loop = al_if(al_is_null(s_orig), [&]() { return nullptr; }, [&]() { return xa_be_x64_lr_sym_run(p_loop, AlMap{}, AlMap{}, al_sym("init-fl"), AlMap{}); });
  const auto s_exit = [&]() -> AlVal {
    if (al_is_null(s_loop)) {
      return nullptr;
    } else {
      return xa_be_x64_lr_sym_run(
        p_exit,
        al_nth(int64_t{0}, s_loop),
        al_nth(int64_t{1}, s_loop),
        al_nth(int64_t{2}, s_loop),
        al_nth(int64_t{3}, s_loop)
      );
    }
  }();
  return al_and(
    (!al_is_null(s_exit)),
    [&]() -> AlVal {
      return al_and(
        (!(al_eq(al_nth(int64_t{2}, s_orig), al_sym("init-fl")))),
        [&]() -> AlVal {
          return al_and(
            al_equal(al_nth(int64_t{2}, s_orig), al_nth(int64_t{2}, s_loop)),
            [&]() -> AlVal {
              return al_and(
                xa_be_x64_lr_regs_eq_p(
                  int64_t{0},
                  (live_b & int64_t{65535}),
                  al_nth(int64_t{0}, s_orig),
                  al_nth(int64_t{0}, s_loop)
                ),
                [&]() -> AlVal {
                  return al_and(
                    xa_be_x64_lr_slots_eq_p(
                      al_map_keys(rslots_b),
                      al_nth(int64_t{1}, s_orig),
                      al_nth(int64_t{1}, s_loop)
                    ),
                    [&]() -> AlVal {
                      return al_and(
                        xa_be_x64_lr_regs_eq_p(
                          int64_t{0},
                          (live_exit & int64_t{65535}),
                          al_nth(int64_t{0}, s_orig),
                          al_nth(int64_t{0}, s_exit)
                        ),
                        [&]() -> AlVal {
                          return xa_be_x64_lr_slots_eq_p(
                            al_map_keys(al_nth(int64_t{3}, s_orig)),
                            al_nth(int64_t{1}, s_orig),
                            al_nth(int64_t{1}, s_exit)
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

/// Widen short branches `(6 -> 5, 8 -> 7)` across `xs` when loop inversion adds instructions.
// local
[[nodiscard]] AlVal xa_be_x64_lr_widen(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    return xa_be_x64_lr_widen(
      al_tail(xs),
      al_cons([&]() -> AlVal {
        if (op == int64_t{6}) {
          return al_list(int64_t{5}, al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins));
        } else if (op == int64_t{8}) {
          return al_list(int64_t{7}, al_nth(int64_t{1}, ins));
        } else {
          return ins;
        }
      }(), acc)
    );
  }
}

/// Add every frame slot the header prefix loads to the body-path slot demand (the next iteration reads it again).
// local
[[nodiscard]] AlVal xa_be_x64_lr_hdr_rsl(auto p, auto m) {
  if (al_is_null(p)) {
    return m;
  } else if (al_head(al_head(p)) == int64_t{2}) {
    return xa_be_x64_lr_hdr_rsl(al_tail(p), al_put(m, al_nth(int64_t{3}, al_head(p)), true));
  } else {
    return xa_be_x64_lr_hdr_rsl(al_tail(p), m);
  }
}

/// Walk hot IR before `cold-first` inverting top-tested single-block loops with exit-only prefix sinking.
// local
[[nodiscard]] AlVal xa_be_x64_lr_walk(auto xs, auto cold_first, auto gc_lo, auto safe_min, auto init_bad, auto slot_ok, auto lbl_to_bid, auto live_in_m, auto call_arity_m, auto ret_mask, auto chg, auto acc) {
  if (al_is_null(xs)) {
    if (al_truthy(chg)) {
      return xa_be_x64_lr_widen(al_reverse(acc), nullptr);
    } else {
      return nullptr;
    }
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (al_is_pair(cold_first) && al_equal(ins, cold_first)) {
      if (al_truthy(chg)) {
        return xa_be_x64_lr_widen(xa_rev_prepend(acc, xs), nullptr);
      } else {
        return nullptr;
      }
    } else if ((op == int64_t{0}) && al_is_int(al_nth(int64_t{1}, ins))) {
      const auto lh = al_nth(int64_t{1}, ins);
      const auto hdr = xa_be_x64_lr_parse_hdr(
        al_tail(xs),
        lh,
        int64_t{0},
        gc_lo,
        safe_min,
        init_bad,
        slot_ok,
        nullptr
      );
      const auto bscan = [&]() -> AlVal {
        if (al_is_null(hdr)) {
          return nullptr;
        } else {
          return xa_be_x64_lr_scan_body(
            al_nth(int64_t{2}, hdr),
            lh,
            int64_t{0},
            cold_first,
            AlMap{},
            AlMap{},
            nullptr
          );
        }
      }();
      const auto h_in = al_if(al_is_null(bscan), [&]() { return int64_t{-1}; }, [&]() { return xa_be_x64_lv_tgt_in(lh, lbl_to_bid, live_in_m); });
      const auto e_lbl = al_if(al_is_null(bscan), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{2}, al_nth(int64_t{1}, hdr)); });
      const auto e_in = al_if(al_is_null(bscan), [&]() { return int64_t{-1}; }, [&]() { return xa_be_x64_lv_tgt_in(e_lbl, lbl_to_bid, live_in_m); });
      if (al_is_null(bscan) ||
        (h_in < int64_t{0}) ||
        (e_in < int64_t{0}) ||
        (!((e_in & int64_t{65536}) == int64_t{0}))) {
        return xa_be_x64_lr_walk(
          al_tail(xs),
          cold_first,
          gc_lo,
          safe_min,
          init_bad,
          slot_ok,
          lbl_to_bid,
          live_in_m,
          call_arity_m,
          ret_mask,
          chg,
          al_cons(ins, acc)
        );
      } else {
        const auto b_rev = al_nth(int64_t{0}, bscan);
        const auto rslots_b = xa_be_x64_lr_hdr_rsl(al_nth(int64_t{0}, hdr), al_nth(int64_t{1}, bscan));
        const auto after = al_nth(int64_t{2}, bscan);
        const auto live_b = xa_be_x64_lr_body_live(b_rev, h_in, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
        const auto sl = [&]() -> AlVal {
          if (!((live_b & int64_t{65536}) == int64_t{0})) {
            return nullptr;
          } else {
            return xa_be_x64_lr_slice(
              al_nth(int64_t{0}, hdr),
              gc_lo,
              safe_min,
              init_bad,
              slot_ok,
              ((live_b & int64_t{65535}) | int64_t{65536}),
              rslots_b,
              nullptr,
              nullptr
            );
          }
        }();
        const auto p_loop = al_if(al_is_null(sl), [&]() { return nullptr; }, [&]() { return al_head(sl); });
        const auto p_exit = al_if(al_is_null(sl), [&]() { return nullptr; }, [&]() { return al_tail(sl); });
        const auto blbl = al_cat(".Llrb_", al_str(lh));
        const auto xlbl = al_cat(".Llrx_", al_str(lh));
        if (!((!al_is_null(p_loop)) &&
          (!(al_truthy(xa_be_x64_list_longer_p(p_loop, int64_t{6})))) &&
          (!(al_has(lbl_to_bid, blbl))) &&
          (!(al_has(lbl_to_bid, xlbl))) &&
          al_truthy(xa_be_x64_lr_valid_p(
            al_reverse(al_nth(int64_t{0}, hdr)),
            p_loop,
            p_exit,
            live_b,
            rslots_b,
            e_in
          )))) {
          return xa_be_x64_lr_walk(
            al_tail(xs),
            cold_first,
            gc_lo,
            safe_min,
            init_bad,
            slot_ok,
            lbl_to_bid,
            live_in_m,
            call_arity_m,
            ret_mask,
            chg,
            al_cons(ins, acc)
          );
        } else {
          const auto cc = al_nth(int64_t{1}, al_nth(int64_t{1}, hdr));
          const auto inv = xa_be_x64_invert_cc(cc);
          const auto has_ex = al_is_pair(p_exit);
          const auto a1 = al_cons(al_list(
            int64_t{5},
            cc,
            al_if(al_truthy(has_ex), [&]() { return xlbl; }, [&]() { return e_lbl; })
          ), xa_rev_prepend(p_loop, al_cons(ins, acc)));
          const auto a2 = al_if(al_truthy(xa_be_x64_list_longer_p(b_rev, int64_t{64})), [&]() { return a1; }, [&]() { return al_cons(sexp(int64_t{51}), a1); });
          const auto a3 = al_cons(al_list(int64_t{5}, inv, blbl), xa_rev_prepend(p_loop, xa_append_fast(b_rev, al_cons(al_list(int64_t{0}, blbl), a2))));
          const auto a4 = al_cons(al_list(int64_t{7}, e_lbl), al_if(al_truthy(has_ex), [&]() { return xa_rev_prepend(p_exit, al_cons(al_list(int64_t{0}, xlbl), a3)); }, [&]() { return a3; }));
          return xa_be_x64_lr_walk(
            after,
            cold_first,
            gc_lo,
            safe_min,
            init_bad,
            slot_ok,
            lbl_to_bid,
            live_in_m,
            call_arity_m,
            ret_mask,
            true,
            a4
          );
        }
      }
    } else {
      return xa_be_x64_lr_walk(
        al_tail(xs),
        cold_first,
        gc_lo,
        safe_min,
        init_bad,
        slot_ok,
        lbl_to_bid,
        live_in_m,
        call_arity_m,
        ret_mask,
        chg,
        al_cons(ins, acc)
      );
    }
  }
}

/// Sink exit-only instructions out of top-tested single-block loop headers and invert into bottom-tested loops
/// with exact symbolic translation validation over both loop-body and exit paths.
[[nodiscard]] AlVal xa_be_x64_lv_sink_rot_loops(auto ir_list, auto cold_first, auto safe_slot_min, auto lbl_to_bid, auto live_in_m, auto call_arity_m, auto ret_mask) {
  if (al_is_null(ir_list) || al_is_null(lbl_to_bid) || al_is_null(live_in_m)) {
    return ir_list;
  } else {
    const auto pro = al_if(((!al_is_null(safe_slot_min)) && (safe_slot_min < int64_t{0})), [&]() { return xa_be_x64_lv_pro_gc_lo(ir_list, int64_t{16}); }, [&]() { return nullptr; });
    const auto gc_lo = al_if((al_is_pair(pro) && (al_head(pro) < int64_t{0})), [&]() { return al_head(pro); }, [&]() { return nullptr; });
    const auto fn_ok = xa_be_x64_lr_fn_ok(
      ir_list,
      gc_lo,
      al_if(al_is_null(safe_slot_min), [&]() { return int64_t{0}; }, [&]() { return safe_slot_min; }),
      (!al_is_null(gc_lo))
    );
    if (al_is_null(fn_ok)) {
      return ir_list;
    } else {
      const auto rw = xa_be_x64_lr_walk(
        ir_list,
        cold_first,
        al_if(al_is_null(gc_lo), [&]() { return int64_t{0}; }, [&]() { return gc_lo; }),
        al_if(al_is_null(safe_slot_min), [&]() { return int64_t{0}; }, [&]() { return safe_slot_min; }),
        al_if(al_is_null(gc_lo), [&]() { return AlMap{}; }, [&]() { return al_tail(pro); }),
        al_tail(fn_ok),
        lbl_to_bid,
        live_in_m,
        call_arity_m,
        ret_mask,
        nullptr,
        nullptr
      );
      if (al_is_null(rw)) {
        return ir_list;
      } else {
        return rw;
      }
    }
  }
}

