// [Alien pure view (cpp) | 107 fns, 8 structs | 0 effectful]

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
template <typename R, typename T> inline R al_narrow(T&& x) {
  using D = std::decay_t<T>;
  if constexpr (std::is_same_v<D, R>) return static_cast<T&&>(x);
  else if constexpr (std::is_same_v<D, std::nullptr_t>) { (void)x; return R{}; }
  else if constexpr (requires { typename R::value_type; std::declval<const R&>().has_value(); *std::declval<const R&>(); }) {
    if constexpr (requires { x.is_null(); }) return x.is_null() ? R{} : R(al_narrow<typename R::value_type>(static_cast<T&&>(x)));
    else if constexpr (requires { x.has_value(); *x; }) return x.has_value() ? R(al_narrow<typename R::value_type>(*x)) : R{};
    else return R(al_narrow<typename R::value_type>(static_cast<T&&>(x)));
  } else if constexpr (requires { x.template try_as<R>(); }) {
    if (const auto* p = x.template try_as<R>()) return *p;
    if constexpr (requires { R(static_cast<T&&>(x)); }) return R(static_cast<T&&>(x));
    else return R{};
  } else if constexpr (requires { R(static_cast<T&&>(x)); }) return R(static_cast<T&&>(x));
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() ? al_narrow<R>(*x) : R{};
  else if constexpr (!std::is_pointer_v<D> && requires { static_cast<bool>(x); *x; }) return static_cast<bool>(x) ? al_narrow<R>(*x) : R{};
  else if constexpr (!std::is_same_v<R, std::string> && !std::is_same_v<D, std::string> &&
                     requires { typename R::value_type; std::declval<R&>().push_back(std::declval<typename R::value_type>()); } &&
                     requires { x.begin(); x.end(); x.size(); }) {
    R out;
    if constexpr (requires { out.reserve(x.size()); }) out.reserve(x.size());
    for (const auto& e : x) out.push_back(al_narrow<typename R::value_type>(e));
    return out;
  } else { (void)x; return R{}; }
}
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
template <typename A, typename B> inline auto al_div(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_floating_point_v<DA> && std::is_floating_point_v<DB>) {
    return static_cast<double>(a) / static_cast<double>(b);
  } else if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    const int64_t x = static_cast<int64_t>(a), y = static_cast<int64_t>(b);
    if (y == 0) throw std::runtime_error("division by zero");
    if (x == (-9223372036854775807LL - 1) && y == -1) return static_cast<int64_t>(-9223372036854775807LL - 1);
    const int64_t q = x / y, r = x % y;
    return (r != 0 && ((x < 0) != (y < 0))) ? (q - 1) : q;
  } else { (void)a; (void)b; return AlVal{}; }
}
template <typename A, typename B> inline auto al_fx_div(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(al_div(a, b)));
  } else { return al_div(a, b); }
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
inline AlVal al_quasiquote(AlVal x) { return x; }
inline AlVal al_unquote(AlVal x) { return x; }
inline AlVal al_unquote_splice(AlVal x) { return x; }
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}

namespace acr_crdt {

// export: gcounter, pncounter, lwwregister, orset, mventry, mvregister, crdtval, crdtgcounter, crdtpncounter, crdtlww, crdtorset, crdtmvreg, gcounter-new, gcounter-inc, gcounter-value, gcounter-merge, gcounter-encode, gcounter-decode, pncounter-new, pncounter-inc, pncounter-dec, pncounter-value, pncounter-merge, pncounter-encode, pncounter-decode, lww-new, lww-set, lww-get, lww-ts, lww-replica, lww-merge, lww-encode, lww-decode, orset-new, orset-add, orset-remove, orset-contains, orset-elements, orset-merge, orset-encode, orset-decode, mvreg-new, mvreg-set, mvreg-get, mvreg-merge, mvreg-encode, mvreg-decode, crdt-tag-rank, crdt-same-variant, crdt-merge, crdt-encode, crdt-decode, crdt-fx-cap, crdt-mv-max-entries

/// Grow-only counter mapping replica id to its non-negative local count.
struct GCounter {
  std::unordered_map<std::string, int64_t> counts;
};

[[nodiscard]] inline GCounter make_gcounter(std::unordered_map<std::string, int64_t> counts) {
  return GCounter{std::move(counts)};
}

/// Positive-negative counter represented as a pair of grow-only counters.
struct PNCounter {
  GCounter pos;
  GCounter neg;
};

[[nodiscard]] inline PNCounter make_pncounter(GCounter pos, GCounter neg) {
  return PNCounter{std::move(pos), std::move(neg)};
}

/// Last-write-wins register carrying a string value, timestamp, and replica id.
struct LWWRegister {
  std::string val;
  int64_t ts;
  std::string replica;
};

[[nodiscard]] inline LWWRegister make_lwwregister(std::string val, int64_t ts, std::string replica) {
  return LWWRegister{std::move(val), std::move(ts), std::move(replica)};
}

/// Observed-remove add-wins set: per-element dot sets, tombstoned dots, and per-replica dot clocks.
struct ORSet {
  std::unordered_map<std::string, std::unordered_map<std::string, bool>> adds;
  std::unordered_map<std::string, bool> tombstones;
  std::unordered_map<std::string, int64_t> clocks;
};

[[nodiscard]] inline ORSet make_orset(std::unordered_map<std::string, std::unordered_map<std::string, bool>> adds, std::unordered_map<std::string, bool> tombstones, std::unordered_map<std::string, int64_t> clocks) {
  return ORSet{std::move(adds), std::move(tombstones), std::move(clocks)};
}

/// Single causally-tagged value entry inside a multi-value register.
struct MVEntry {
  std::unordered_map<std::string, int64_t> vc;
  std::string val;
};

[[nodiscard]] inline MVEntry make_mventry(std::unordered_map<std::string, int64_t> vc, std::string val) {
  return MVEntry{std::move(vc), std::move(val)};
}

/// Multi-value register holding all mutually concurrent (vector-clock, value) entries.
struct MVRegister {
  std::vector<MVEntry> entries;
};

[[nodiscard]] inline MVRegister make_mvregister(std::vector<MVEntry> entries) {
  return MVRegister{std::move(entries)};
}

/// Tagged CRDT envelope for uniform wire transport and SWIM anti-entropy gossip.
struct CrdtGCounter {
  GCounter gc;
};

struct CrdtPNCounter {
  PNCounter pn;
};

struct CrdtLWW {
  LWWRegister reg;
};

struct CrdtORSet {
  ORSet os;
};

struct CrdtMVReg {
  MVRegister mv;
};

using CrdtVal = std::variant<CrdtGCounter, CrdtPNCounter, CrdtLWW, CrdtORSet, CrdtMVReg>;

/// Precomputed canonical key and positive vector-clock summary for one MVEntry during normalization.
struct MVPrep {
  std::string key;
  MVEntry entry;
  std::unordered_map<std::string, int64_t> vc;
  std::vector<std::pair<std::string, int64_t>> pairs;
  int64_t cnt;
  int64_t sum;
  std::string pk;
  int64_t pv;
};

[[nodiscard]] inline MVPrep make_mvprep(std::string key, MVEntry entry, std::unordered_map<std::string, int64_t> vc, std::vector<std::pair<std::string, int64_t>> pairs, int64_t cnt, int64_t sum, std::string pk, int64_t pv) {
  return MVPrep{std::move(key), std::move(entry), std::move(vc), std::move(pairs), std::move(cnt), std::move(sum), std::move(pk), std::move(pv)};
}

/// Compare two strings bytewise starting at index i; returns t iff a < b.
// local
[[nodiscard]] bool str_lt_at(std::string a, std::string b, int64_t i, int64_t la, int64_t lb) {
  if ((i == la) && (i == lb)) {
    return false;
  } else if (i == la) {
    return true;
  } else if (i == lb) {
    return false;
  } else {
    const auto ba = al_at(a, i);
    const auto bb = al_at(b, i);
    if (ba < bb) {
      return true;
    } else if (ba > bb) {
      return false;
    } else {
      return str_lt_at(a, b, al_fx_add(i, int64_t{1}), la, lb);
    }
  }
}

/// Strict lexicographic bytewise less-than on strings.
// local
[[nodiscard]] bool str_lt(std::string a, std::string b) {
  return str_lt_at(a, b, int64_t{0}, al_len(a), al_len(b));
}

/// Return the maximum of two fixnums.
// local
[[nodiscard]] int64_t fx_max(int64_t a, int64_t b) {
  if (a > b) {
    return a;
  } else {
    return b;
  }
}

/// Largest non-negative 61-bit fixnum: every counter, clock, seq and wire integer is bounded by it.
[[nodiscard]] int64_t crdt_fx_cap() {
  return int64_t{1152921504606846975LL};
}

/// Maximum number of concurrent MV-Register entries admitted from the wire (bounds quadratic merge work).
[[nodiscard]] int64_t crdt_mv_max_entries() {
  return int64_t{1024};
}

/// Maximum total vector-clock components across all entries of one wire MV-Register (bounds O(N^2 * K) DoS).
// local
[[nodiscard]] int64_t crdt_mv_max_vc_entries() {
  return int64_t{65536};
}

/// Saturating addition of two non-negative fixnums, clamped at crdt-fx-cap instead of wrapping negative.
// local
[[nodiscard]] int64_t sat_add(int64_t a, int64_t b) {
  if (b > al_fx_sub(crdt_fx_cap(), a)) {
    return crdt_fx_cap();
  } else {
    return al_fx_add(a, b);
  }
}

/// Reverse-append a list of strings onto a tail list.
// local
[[nodiscard]] std::vector<std::string> rev_append_str(std::vector<std::string> xs, std::vector<std::string> tail) {
  if (al_list_empty(xs)) {
    return tail;
  } else {
    return rev_append_str(al_tail(xs), al_cons(al_head(xs), tail));
  }
}

/// Merge two ascending lists of strings in O(n) time and O(1) stack.
// local
[[nodiscard]] std::vector<std::string> merge_str_lists(std::vector<std::string> a, std::vector<std::string> b, std::vector<std::string> acc) {
  if (al_list_empty(a)) {
    return rev_append_str(acc, b);
  } else if (al_list_empty(b)) {
    return rev_append_str(acc, a);
  } else if (str_lt(al_head(b), al_head(a))) {
    return merge_str_lists(a, al_tail(b), al_cons(al_head(b), acc));
  } else {
    return merge_str_lists(al_tail(a), b, al_cons(al_head(a), acc));
  }
}

/// Wrap each string in a singleton run for bottom-up merge sort.
// local
[[nodiscard]] std::vector<std::vector<std::string>> msort_str_init(std::vector<std::string> xs, std::vector<std::vector<std::string>> acc) {
  if (al_list_empty(xs)) {
    return acc;
  } else {
    return msort_str_init(al_tail(xs), al_cons(al_list(al_head(xs)), acc));
  }
}

/// Perform one pairwise merge pass over sorted string runs.
// local
[[nodiscard]] std::vector<std::vector<std::string>> msort_str_pass(std::vector<std::vector<std::string>> runs, std::vector<std::vector<std::string>> acc) {
  if (al_list_empty(runs)) {
    return acc;
  } else if (al_list_empty(al_tail(runs))) {
    return al_cons(al_head(runs), acc);
  } else {
    return msort_str_pass(
      al_tail(al_tail(runs)),
      al_cons(merge_str_lists(al_head(runs), al_head(al_tail(runs)), {}), acc)
    );
  }
}

/// Repeatedly merge string runs until a single sorted list remains.
// local
[[nodiscard]] std::vector<std::string> msort_str_all(std::vector<std::vector<std::string>> runs) {
  if (al_list_empty(runs)) {
    return {};
  } else if (al_list_empty(al_tail(runs))) {
    return al_head(runs);
  } else {
    return msort_str_all(msort_str_pass(runs, {}));
  }
}

/// Sort a list of strings in ascending bytewise order.
// local
[[nodiscard]] std::vector<std::string> sort_strings(std::vector<std::string> xs) {
  return msort_str_all(msort_str_init(xs, {}));
}

/// Join a reversed list of string chunks into one string in O(N) total time via bytes-concat.
// local
[[nodiscard]] std::string join_chunks(std::vector<std::string> chunks, std::string acc) {
  if (al_len(acc) == int64_t{0}) {
    return al_bytes_concat(al_reverse(chunks));
  } else {
    return al_bytes_concat(al_reverse(al_cons(acc, chunks)));
  }
}

/// Pointwise maximum merge of keys from ks in src into dst (keeping only positive entries).
// local
[[nodiscard]] std::unordered_map<std::string, int64_t> merge_i64_map_keys(std::vector<std::string> ks, std::unordered_map<std::string, int64_t> src, std::unordered_map<std::string, int64_t> dst) {
  if (al_list_empty(ks)) {
    return dst;
  } else {
    const auto k = al_head(ks);
    const auto sv = al_map_get_or(src, k, int64_t{0});
    const auto dv = al_map_get_or(dst, k, int64_t{0});
    const auto mv = fx_max(sv, dv);
    return merge_i64_map_keys(
      al_tail(ks),
      src,
      al_if((mv > int64_t{0}), [&]() { return al_put(dst, k, mv); }, [&]() { return dst; })
    );
  }
}

/// Pointwise maximum of two non-negative (map str i64) maps.
// local
[[nodiscard]] std::unordered_map<std::string, int64_t> merge_i64_maps(std::unordered_map<std::string, int64_t> a, std::unordered_map<std::string, int64_t> b) {
  return merge_i64_map_keys(al_map_keys(b), b, merge_i64_map_keys(al_map_keys(a), a, {}));
}

/// Union keys ks into a (map str bool) set.
// local
[[nodiscard]] std::unordered_map<std::string, bool> union_bool_keys(std::vector<std::string> ks, std::unordered_map<std::string, bool> dst) {
  if (al_list_empty(ks)) {
    return dst;
  } else {
    return union_bool_keys(al_tail(ks), al_put(dst, al_head(ks), true));
  }
}

/// Union two (map str bool) sets.
// local
[[nodiscard]] std::unordered_map<std::string, bool> union_bool_maps(std::unordered_map<std::string, bool> a, std::unordered_map<std::string, bool> b) {
  return union_bool_keys(al_map_keys(b), union_bool_keys(al_map_keys(a), {}));
}

/// Create an empty grow-only counter with zero count for all replicas.
[[nodiscard]] GCounter gcounter_new() {
  return make_gcounter(AlMap{});
}

/// Increment replica's counter slot by delta, saturating at crdt-fx-cap (non-positive deltas are ignored).
[[nodiscard]] GCounter gcounter_inc(GCounter gc, std::string replica, int64_t delta) {
  if (delta <= int64_t{0}) {
    return gc;
  } else {
    const auto m = gc.counts;
    const auto cur = al_map_get_or(m, replica, int64_t{0});
    return make_gcounter(al_put(m, replica, sat_add(cur, delta)));
  }
}

/// Saturating sum of all values in a counter map over its key list.
// local
[[nodiscard]] int64_t sum_counts_loop(std::vector<std::string> ks, std::unordered_map<std::string, int64_t> m, int64_t acc) {
  if (al_list_empty(ks)) {
    return acc;
  } else {
    return sum_counts_loop(
      al_tail(ks),
      m,
      sat_add(acc, al_narrow<int64_t>(al_map_get_or(m, al_head(ks), int64_t{0})))
    );
  }
}

/// Return the total value of a grow-only counter across all replicas (saturating at crdt-fx-cap).
[[nodiscard]] int64_t gcounter_value(GCounter gc) {
  const auto m = gc.counts;
  return sum_counts_loop(al_map_keys(m), m, int64_t{0});
}

/// Semilattice join of two grow-only counters via pointwise maximum.
[[nodiscard]] GCounter gcounter_merge(GCounter a, GCounter b) {
  return make_gcounter(merge_i64_maps(a.counts, b.counts));
}

/// Create an empty positive-negative counter with value 0.
[[nodiscard]] PNCounter pncounter_new() {
  return make_pncounter(gcounter_new(), gcounter_new());
}

/// Increment replica's positive counter by delta (non-positive deltas are ignored).
[[nodiscard]] PNCounter pncounter_inc(PNCounter pn, std::string replica, int64_t delta) {
  return make_pncounter(gcounter_inc(pn.pos, replica, delta), pn.neg);
}

/// Increment replica's negative counter by delta (non-positive deltas are ignored).
[[nodiscard]] PNCounter pncounter_dec(PNCounter pn, std::string replica, int64_t delta) {
  return make_pncounter(pn.pos, gcounter_inc(pn.neg, replica, delta));
}

/// Return the signed net value (pos - neg) of a PN-Counter.
[[nodiscard]] int64_t pncounter_value(PNCounter pn) {
  return al_fx_sub(gcounter_value(pn.pos), gcounter_value(pn.neg));
}

/// Semilattice join of two PN-Counters by merging pos and neg G-Counters independently.
[[nodiscard]] PNCounter pncounter_merge(PNCounter a, PNCounter b) {
  return make_pncounter(gcounter_merge(a.pos, b.pos), gcounter_merge(a.neg, b.neg));
}

/// Create a new LWW-Register with initial value, timestamp, and replica id.
[[nodiscard]] LWWRegister lww_new(std::string val, int64_t ts, std::string replica) {
  return make_lwwregister(val, ts, replica);
}

/// Strict total order on LWWRegister: (ts, replica, val) lexicographically.
// local
[[nodiscard]] bool lww_lt(LWWRegister a, LWWRegister b) {
  const auto ta = a.ts;
  const auto tb = b.ts;
  if (ta < tb) {
    return true;
  } else if (ta > tb) {
    return false;
  } else {
    const auto ra = a.replica;
    const auto rb = b.replica;
    if (str_lt(ra, rb)) {
      return true;
    } else if (str_lt(rb, ra)) {
      return false;
    } else {
      return str_lt(a.val, b.val);
    }
  }
}

/// Semilattice join of two LWW-Registers using deterministic (ts, replica, val) ordering.
[[nodiscard]] LWWRegister lww_merge(LWWRegister a, LWWRegister b) {
  if (lww_lt(a, b)) {
    return b;
  } else {
    return a;
  }
}

/// Monotonically update an LWW-Register by merging with a candidate (val, ts, replica) write.
[[nodiscard]] LWWRegister lww_set(LWWRegister reg, std::string val, int64_t ts, std::string replica) {
  return lww_merge(reg, make_lwwregister(val, ts, replica));
}

/// Read the current string value stored in an LWW-Register.
[[nodiscard]] std::string lww_get(LWWRegister reg) {
  return reg.val;
}

/// Read the winning timestamp stored in an LWW-Register.
[[nodiscard]] int64_t lww_ts(LWWRegister reg) {
  return reg.ts;
}

/// Read the winning replica id stored in an LWW-Register.
[[nodiscard]] std::string lww_replica(LWWRegister reg) {
  return reg.replica;
}

/// Create an empty observed-remove set.
[[nodiscard]] ORSet orset_new() {
  return make_orset(AlMap{}, AlMap{}, AlMap{});
}

/// Format a collision-free length-prefixed dot tag "(replica, seq)".
// local
[[nodiscard]] std::string make_dot(std::string replica, int64_t seq) {
  return al_cat(al_str(al_len(replica)), ":", replica, ":", al_str(seq));
}

/// Add elem to the OR-Set from replica, minting a fresh (replica, clocks[replica] + 1) dot.
/// The decoder guarantees every dot is <= its replica clock, so the minted dot is fresh; a
/// replica whose clock reached crdt-fx-cap cannot mint and the state is returned unchanged.
[[nodiscard]] ORSet orset_add(ORSet s, std::string replica, std::string elem) {
  const auto clocks = s.clocks;
  const auto cur_seq = al_map_get_or(clocks, replica, int64_t{0});
  if (cur_seq >= crdt_fx_cap()) {
    return s;
  } else {
    const auto next_seq = al_fx_add(int64_t{1}, cur_seq);
    const auto dot = make_dot(replica, next_seq);
    const auto adds = s.adds;
    const auto cur_dots = al_map_get_or(adds, elem, AlMap{});
    const auto new_dots = al_put(cur_dots, dot, true);
    return make_orset(
      al_put(adds, elem, new_dots),
      s.tombstones,
      al_put(clocks, replica, next_seq)
    );
  }
}

/// Remove elem from the OR-Set by tombstoning all currently observed dots of elem.
[[nodiscard]] ORSet orset_remove(ORSet s, std::string elem) {
  const auto adds = s.adds;
  if (al_has(adds, elem)) {
    const auto edots = al_get(adds, elem);
    const auto new_tombs = union_bool_maps(s.tombstones, edots);
    return make_orset(adds, new_tombs, s.clocks);
  } else {
    return s;
  }
}

/// Return t iff at least one dot in ds is absent from tombstones.
// local
[[nodiscard]] bool any_live_dot(std::vector<std::string> ds, std::unordered_map<std::string, bool> tombs) {
  if (al_list_empty(ds)) {
    return false;
  } else if (!(al_has(tombs, al_head(ds)))) {
    return true;
  } else {
    return any_live_dot(al_tail(ds), tombs);
  }
}

/// Return t iff elem is currently present (has at least one non-tombstoned dot).
[[nodiscard]] bool orset_contains(ORSet s, std::string elem) {
  const auto adds = s.adds;
  if (al_has(adds, elem)) {
    return any_live_dot(al_map_keys(al_get(adds, elem)), s.tombstones);
  } else {
    return false;
  }
}

/// Collect all elements in ks that have at least one live dot.
// local
[[nodiscard]] std::vector<std::string> collect_live_elems(std::vector<std::string> ks, std::unordered_map<std::string, std::unordered_map<std::string, bool>> adds, std::unordered_map<std::string, bool> tombs, std::vector<std::string> acc) {
  if (al_list_empty(ks)) {
    return acc;
  } else {
    const auto e = al_head(ks);
    const auto edots = al_get(adds, e);
    return collect_live_elems(
      al_tail(ks),
      adds,
      tombs,
      al_if(any_live_dot(al_map_keys(edots), tombs), [&]() { return al_cons(e, acc); }, [&]() { return acc; })
    );
  }
}

/// Return the sorted list of all elements currently present in the OR-Set.
[[nodiscard]] std::vector<std::string> orset_elements(ORSet s) {
  const auto adds = s.adds;
  return sort_strings(collect_live_elems(al_map_keys(adds), adds, s.tombstones, {}));
}

/// Merge per-element dot sets from src into dst over keys ks.
// local
[[nodiscard]] std::unordered_map<std::string, std::unordered_map<std::string, bool>> merge_adds_keys(std::vector<std::string> ks, std::unordered_map<std::string, std::unordered_map<std::string, bool>> src, std::unordered_map<std::string, std::unordered_map<std::string, bool>> dst) {
  if (al_list_empty(ks)) {
    return dst;
  } else {
    const auto k = al_head(ks);
    const auto sdots = al_get(src, k);
    const auto ndots = al_if(al_has(dst, k), [&]() { return union_bool_maps(al_narrow<std::unordered_map<std::string, bool>>(al_get(dst, k)), sdots); }, [&]() { return union_bool_maps(sdots, {}); });
    return merge_adds_keys(al_tail(ks), src, al_put(dst, k, ndots));
  }
}

/// Semilattice join of two OR-Sets: union of adds, union of tombstones, pointwise max of clocks.
[[nodiscard]] ORSet orset_merge(ORSet a, ORSet b) {
  const auto adds1 = merge_adds_keys(al_map_keys(a.adds), a.adds, {});
  const auto adds2 = merge_adds_keys(al_map_keys(b.adds), b.adds, adds1);
  const auto tombs = union_bool_maps(a.tombstones, b.tombstones);
  const auto clocks = merge_i64_maps(a.clocks, b.clocks);
  return make_orset(adds2, tombs, clocks);
}

/// Create an empty multi-value register with no concurrent values.
[[nodiscard]] MVRegister mvreg_new() {
  return make_mvregister(nullptr);
}

/// Compute the pointwise maximum vector clock across all entries in xs.
// local
[[nodiscard]] std::unordered_map<std::string, int64_t> vc_lub_entries(std::vector<MVEntry> xs, std::unordered_map<std::string, int64_t> acc) {
  if (al_list_empty(xs)) {
    return acc;
  } else {
    return vc_lub_entries(al_tail(xs), merge_i64_maps(acc, al_head(xs).vc));
  }
}

/// Write val from replica, advancing the least upper bound of all observed vector clocks.
/// A replica whose clock component reached crdt-fx-cap cannot advance; the register is returned unchanged.
[[nodiscard]] MVRegister mvreg_set(MVRegister reg, std::string replica, std::string val) {
  const auto lub = vc_lub_entries(reg.entries, {});
  const auto cur_c = al_map_get_or(lub, replica, int64_t{0});
  if (cur_c >= crdt_fx_cap()) {
    return reg;
  } else {
    return make_mvregister(al_list(make_mventry(al_put(lub, replica, al_fx_add(int64_t{1}, cur_c)), val)));
  }
}

/// Extract the list of values from MVEntry records.
// local
[[nodiscard]] std::vector<std::string> mv_extract_vals(std::vector<MVEntry> xs, std::vector<std::string> acc) {
  if (al_list_empty(xs)) {
    return acc;
  } else {
    return mv_extract_vals(al_tail(xs), al_cons(al_head(xs).val, acc));
  }
}

/// Return the sorted list of all currently concurrent values in the MV-Register.
[[nodiscard]] std::vector<std::string> mvreg_get(MVRegister reg) {
  return sort_strings(mv_extract_vals(reg.entries, {}));
}

/// Single-pass scan over sorted vector-clock keys building the canonical key string, positive (k . v) pairs,
/// positive count, saturating sum, and peak component (pk, pv) for O(1) non-domination rejection.
// local
[[nodiscard]] std::tuple<std::string, std::vector<std::pair<std::string, int64_t>>, int64_t, int64_t, std::string, int64_t> prep_vc_loop(std::vector<std::string> ks, std::unordered_map<std::string, int64_t> vc, std::vector<std::string> chunks, std::vector<std::pair<std::string, int64_t>> pairs, int64_t cnt, int64_t sum, std::string pk, int64_t pv) {
  if (al_list_empty(ks)) {
    return std::make_tuple(join_chunks(chunks, ""), pairs, cnt, sum, pk, pv);
  } else {
    const auto k = al_head(ks);
    const auto v = al_map_get_or(vc, k, int64_t{0});
    const auto chunk = al_cat(al_str(al_len(k)), ":", k, "=", al_str(v), ";");
    if (v > int64_t{0}) {
      const auto better = (v > pv);
      return prep_vc_loop(
        al_tail(ks),
        vc,
        al_cons(chunk, chunks),
        al_cons(al_cons(k, v), pairs),
        al_fx_add(cnt, int64_t{1}),
        sat_add(sum, v),
        (al_truthy(better) ? al_str(k) : al_str(pk)),
        al_if(al_truthy(better), [&]() { return v; }, [&]() { return pv; })
      );
    } else {
      return prep_vc_loop(al_tail(ks), vc, al_cons(chunk, chunks), pairs, cnt, sum, pk, pv);
    }
  }
}

/// Precompute canonical key and vector-clock summary for one MVEntry once before sorting and filtering.
// local
[[nodiscard]] MVPrep prep_mventry(MVEntry e) {
  const auto vc = e.vc;
  const auto v = e.val;
  const auto [cks, pairs, cnt, sum, pk, pv] = prep_vc_loop(
    sort_strings(al_map_keys(vc)),
    vc,
    {},
    {},
    int64_t{0},
    int64_t{0},
    "",
    int64_t{0}
  );
  return make_mvprep(
    al_cat(al_str(al_len(cks)), ":", cks, al_str(al_len(v)), ":", v),
    e,
    vc,
    pairs,
    cnt,
    sum,
    pk,
    pv
  );
}

/// Return t iff every positive (k . v) pair in ps has v <= b[k] (zero map-keys allocation).
// local
[[nodiscard]] bool prep_vc_leq(std::vector<std::pair<std::string, int64_t>> ps, std::unordered_map<std::string, int64_t> b) {
  if (al_list_empty(ps)) {
    return true;
  } else if (al_tail(al_head(ps)) > al_map_get_or(b, al_head(al_head(ps)), int64_t{0})) {
    return false;
  } else {
    return prep_vc_leq(al_tail(ps), b);
  }
}

/// Return t iff prepared entry a is strictly causally dominated by prepared entry b.
// local
[[nodiscard]] bool prep_vc_lt(MVPrep a, MVPrep b) {
  const auto sa = a.sum;
  const auto sb = b.sum;
  const auto pv = a.pv;
  if (a.cnt > b.cnt) {
    return false;
  } else if (sa > sb) {
    return false;
  } else if ((sa == sb) && (sb < crdt_fx_cap())) {
    return false;
  } else if ((pv > int64_t{0}) && (pv > al_map_get_or(b.vc, a.pk, int64_t{0}))) {
    return false;
  } else if (!(prep_vc_leq(a.pairs, b.vc))) {
    return false;
  } else if (sa < sb) {
    return true;
  } else {
    return (!(prep_vc_leq(b.pairs, a.vc)));
  }
}

/// Return t iff prepared entry p is strictly dominated by any entry in all.
// local
[[nodiscard]] bool prep_dominated(MVPrep p, std::vector<MVPrep> all) {
  if (al_list_empty(all)) {
    return false;
  } else if (prep_vc_lt(p, al_head(all))) {
    return true;
  } else {
    return prep_dominated(p, al_tail(all));
  }
}

/// Filter prepared entries xs, keeping only entries not strictly dominated by any entry in all.
// local
[[nodiscard]] std::vector<MVEntry> filter_maximal_prep(std::vector<MVPrep> xs, std::vector<MVPrep> all, std::vector<MVEntry> acc) {
  if (al_list_empty(xs)) {
    return acc;
  } else {
    const auto p = al_head(xs);
    return filter_maximal_prep(
      al_tail(xs),
      all,
      al_if(prep_dominated(p, all), [&]() { return acc; }, [&]() { return al_cons(p.entry, acc); })
    );
  }
}

/// Reverse-append MVEntry list onto tail.
// local
[[nodiscard]] std::vector<MVEntry> rev_append_mv(std::vector<MVEntry> xs, std::vector<MVEntry> tail) {
  if (al_list_empty(xs)) {
    return tail;
  } else {
    return rev_append_mv(al_tail(xs), al_cons(al_head(xs), tail));
  }
}

/// Reverse-append MVPrep list onto tail.
// local
[[nodiscard]] std::vector<MVPrep> rev_append_prep(std::vector<MVPrep> xs, std::vector<MVPrep> tail) {
  if (al_list_empty(xs)) {
    return tail;
  } else {
    return rev_append_prep(al_tail(xs), al_cons(al_head(xs), tail));
  }
}

/// Append two MVEntry lists in O(1) stack via two tail-recursive reverse-appends.
// local
[[nodiscard]] std::vector<MVEntry> append_mventries(std::vector<MVEntry> a, std::vector<MVEntry> b) {
  return rev_append_mv(rev_append_mv(a, {}), b);
}

/// Merge two ascending MVPrep lists using precomputed canonical keys (zero key recomputation).
// local
[[nodiscard]] std::vector<MVPrep> merge_prep_lists(std::vector<MVPrep> a, std::vector<MVPrep> b, std::vector<MVPrep> acc) {
  if (al_list_empty(a)) {
    return rev_append_prep(acc, b);
  } else if (al_list_empty(b)) {
    return rev_append_prep(acc, a);
  } else if (str_lt(al_head(b).key, al_head(a).key)) {
    return merge_prep_lists(a, al_tail(b), al_cons(al_head(b), acc));
  } else {
    return merge_prep_lists(al_tail(a), b, al_cons(al_head(a), acc));
  }
}

/// Wrap each prepared MVEntry in a singleton run for bottom-up merge sort.
// local
[[nodiscard]] std::vector<std::vector<MVPrep>> msort_prep_init(std::vector<MVEntry> xs, std::vector<std::vector<MVPrep>> acc) {
  if (al_list_empty(xs)) {
    return acc;
  } else {
    return msort_prep_init(al_tail(xs), al_cons(al_list(prep_mventry(al_head(xs))), acc));
  }
}

/// Perform one pairwise merge pass over sorted MVPrep runs.
// local
[[nodiscard]] std::vector<std::vector<MVPrep>> msort_prep_pass(std::vector<std::vector<MVPrep>> runs, std::vector<std::vector<MVPrep>> acc) {
  if (al_list_empty(runs)) {
    return acc;
  } else if (al_list_empty(al_tail(runs))) {
    return al_cons(al_head(runs), acc);
  } else {
    return msort_prep_pass(
      al_tail(al_tail(runs)),
      al_cons(merge_prep_lists(al_head(runs), al_head(al_tail(runs)), {}), acc)
    );
  }
}

/// Repeatedly merge MVPrep runs until one sorted list remains.
// local
[[nodiscard]] std::vector<MVPrep> msort_prep_all(std::vector<std::vector<MVPrep>> runs) {
  if (al_list_empty(runs)) {
    return {};
  } else if (al_list_empty(al_tail(runs))) {
    return al_head(runs);
  } else {
    return msort_prep_all(msort_prep_pass(runs, {}));
  }
}

/// Deduplicate adjacent equal precomputed keys in a sorted MVPrep list.
// local
[[nodiscard]] std::vector<MVPrep> dedup_sorted_prep(std::vector<MVPrep> xs, std::optional<std::string> prev_key, std::vector<MVPrep> acc) {
  if (al_list_empty(xs)) {
    return rev_append_prep(acc, {});
  } else {
    const auto p = al_head(xs);
    const auto k = p.key;
    if ((!al_is_null(prev_key)) && al_equal(k, prev_key)) {
      return dedup_sorted_prep(al_tail(xs), prev_key, acc);
    } else {
      return dedup_sorted_prep(al_tail(xs), k, al_cons(p, acc));
    }
  }
}

/// Canonical MV entry set: precompute keys/summaries once, sort, deduplicate, and keep maximal entries.
// local
[[nodiscard]] std::vector<MVEntry> mv_normalize(std::vector<MVEntry> xs) {
  if (al_list_empty(xs) || al_list_empty(al_tail(xs))) {
    return xs;
  } else {
    const auto sorted = msort_prep_all(msort_prep_init(xs, {}));
    const auto uniq = dedup_sorted_prep(sorted, std::nullopt, {});
    const auto maxed = filter_maximal_prep(uniq, uniq, {});
    return rev_append_mv(maxed, {});
  }
}

/// Semilattice join of two MV-Registers: maximal undominated (vc, val) entries, sorted and deduplicated.
[[nodiscard]] MVRegister mvreg_merge(MVRegister a, MVRegister b) {
  return make_mvregister(mv_normalize(append_mventries(a.entries, b.entries)));
}

/// Encode a string with length prefix "<len>:<bytes>".
// local
[[nodiscard]] std::string enc_str(std::string s) {
  return al_cat(al_str(al_len(s)), ":", s);
}

/// Encode a signed fixnum terminated by ";".
// local
[[nodiscard]] std::string enc_i64(int64_t n) {
  return al_cat(al_str(n), ";");
}

/// Parse canonical unsigned decimal digits from pos up to byte delim (-1 means end of string),
/// rejecting empty input, leading zeros, and any value above crdt-fx-cap before it can overflow.
// local
[[nodiscard]] std::optional<std::pair<int64_t, int64_t>> dec_uint_until(std::string s, int64_t pos, int64_t n, int64_t delim, int64_t acc, int64_t ndig) {
  if (pos >= n) {
    if ((delim == int64_t{-1}) && (ndig > int64_t{0})) {
      return al_cons(acc, pos);
    } else {
      return std::nullopt;
    }
  } else {
    const auto b = al_at(s, pos);
    if (b == delim) {
      if (ndig > int64_t{0}) {
        return al_cons(acc, al_fx_add(pos, int64_t{1}));
      } else {
        return std::nullopt;
      }
    } else if ((b >= int64_t{48}) && (b <= int64_t{57})) {
      const auto d = al_fx_sub(b, int64_t{48});
      if ((ndig == int64_t{1}) && (acc == int64_t{0})) {
        return std::nullopt;
      } else if (acc > al_fx_div(al_fx_sub(crdt_fx_cap(), d), int64_t{10})) {
        return std::nullopt;
      } else {
        return dec_uint_until(
          s,
          al_fx_add(pos, int64_t{1}),
          n,
          delim,
          al_fx_add(al_fx_mul(acc, int64_t{10}), d),
          al_fx_add(ndig, int64_t{1})
        );
      }
    } else {
      return std::nullopt;
    }
  }
}

/// Decode a ";"-terminated canonical signed integer in [-cap, cap] starting at pos ("-0" is rejected).
// local
[[nodiscard]] std::optional<std::pair<int64_t, int64_t>> dec_i64(std::string s, int64_t pos) {
  const auto n = al_len(s);
  if (pos >= n) {
    return std::nullopt;
  } else if (al_at(s, pos) == int64_t{45}) {
    const auto r = dec_uint_until(s, al_fx_add(pos, int64_t{1}), n, int64_t{59}, int64_t{0}, int64_t{0});
    if (al_is_null(r) || (al_head(r) == int64_t{0})) {
      return std::nullopt;
    } else {
      return al_cons(al_fx_sub(int64_t{0}, al_head(r)), al_tail(r));
    }
  } else {
    return dec_uint_until(s, pos, n, int64_t{59}, int64_t{0}, int64_t{0});
  }
}

/// Decode a ";"-terminated element count, rejecting counts larger than the bytes remaining after it.
// local
[[nodiscard]] std::optional<std::pair<int64_t, int64_t>> dec_count(std::string s, int64_t pos) {
  const auto r = dec_uint_until(s, pos, al_len(s), int64_t{59}, int64_t{0}, int64_t{0});
  if (al_is_null(r) || (al_head(r) > al_fx_sub(al_len(s), al_tail(r)))) {
    return std::nullopt;
  } else {
    return al_narrow<std::optional<std::pair<int64_t, int64_t>>>(r);
  }
}

/// Decode a length-prefixed string "<len>:<bytes>" starting at pos, bounds-checked without overflow.
// local
[[nodiscard]] std::optional<std::pair<std::string, int64_t>> dec_str(std::string s, int64_t pos) {
  const auto n = al_len(s);
  const auto lr = dec_uint_until(s, pos, n, int64_t{58}, int64_t{0}, int64_t{0});
  if (al_is_null(lr)) {
    return std::nullopt;
  } else {
    const auto slen = al_head(lr);
    const auto start = al_tail(lr);
    if (slen > al_fx_sub(n, start)) {
      return std::nullopt;
    } else {
      return al_cons(al_sub(s, start, al_fx_add(start, slen)), al_fx_add(start, slen));
    }
  }
}

/// Return t iff key k may follow prev in a canonical strictly ascending (duplicate-free) key sequence.
// local
[[nodiscard]] bool key_follows(std::optional<std::string> prev, std::string k) {
  return (al_is_null(prev) || str_lt((*prev), k));
}

/// Encode sorted keys of a (map str i64) into chunks.
// local
[[nodiscard]] std::vector<std::string> enc_i64_map_loop(std::vector<std::string> ks, std::unordered_map<std::string, int64_t> m, std::vector<std::string> acc) {
  if (al_list_empty(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    return enc_i64_map_loop(
      al_tail(ks),
      m,
      al_cons(enc_i64(al_narrow<int64_t>(al_map_get_or(m, k, int64_t{0}))), al_cons(enc_str(k), acc))
    );
  }
}

/// Encode a (map str i64) deterministically with count prefix.
// local
[[nodiscard]] std::string enc_i64_map(std::unordered_map<std::string, int64_t> m) {
  const auto ks = sort_strings(al_map_keys(m));
  const auto chunks = enc_i64_map_loop(ks, m, std::vector<std::string>{enc_i64(al_len(ks))});
  return join_chunks(chunks, "");
}

/// Decode rem entries of a canonical (map str i64): strictly ascending keys, values in [1, cap].
// local
[[nodiscard]] std::optional<std::pair<std::unordered_map<std::string, int64_t>, int64_t>> dec_i64_map_loop(std::string s, int64_t pos, int64_t rem, std::optional<std::string> prev, std::unordered_map<std::string, int64_t> acc) {
  if (rem == int64_t{0}) {
    return al_cons(acc, pos);
  } else {
    const auto kr = dec_str(s, pos);
    if (al_is_null(kr) || (!(key_follows(prev, al_head(kr))))) {
      return std::nullopt;
    } else {
      const auto vr = dec_i64(s, al_tail(kr));
      if (al_is_null(vr) || (al_head(vr) <= int64_t{0})) {
        return std::nullopt;
      } else {
        return dec_i64_map_loop(
          s,
          al_tail(vr),
          al_fx_sub(rem, int64_t{1}),
          al_head(kr),
          al_put(acc, al_head(kr), al_head(vr))
        );
      }
    }
  }
}

/// Decode a count-prefixed canonical positive (map str i64) starting at pos.
// local
[[nodiscard]] std::optional<std::pair<std::unordered_map<std::string, int64_t>, int64_t>> dec_i64_map(std::string s, int64_t pos) {
  const auto cr = dec_count(s, pos);
  if (al_is_null(cr)) {
    return std::nullopt;
  } else {
    return dec_i64_map_loop(s, al_tail(cr), al_head(cr), std::nullopt, {});
  }
}

/// Encode sorted keys of a (map str bool) set into chunks.
// local
[[nodiscard]] std::vector<std::string> enc_bool_map_loop(std::vector<std::string> ks, std::vector<std::string> acc) {
  if (al_list_empty(ks)) {
    return acc;
  } else {
    return enc_bool_map_loop(al_tail(ks), al_cons(enc_str(al_head(ks)), acc));
  }
}

/// Encode a (map str bool) set deterministically with count prefix.
// local
[[nodiscard]] std::string enc_bool_map(std::unordered_map<std::string, bool> m) {
  const auto ks = sort_strings(al_map_keys(m));
  const auto chunks = enc_bool_map_loop(ks, std::vector<std::string>{enc_i64(al_len(ks))});
  return join_chunks(chunks, "");
}

/// Decode rem strictly ascending keys of a (map str bool) set starting at pos.
// local
[[nodiscard]] std::optional<std::pair<std::unordered_map<std::string, bool>, int64_t>> dec_bool_map_loop(std::string s, int64_t pos, int64_t rem, std::optional<std::string> prev, std::unordered_map<std::string, bool> acc) {
  if (rem == int64_t{0}) {
    return al_cons(acc, pos);
  } else {
    const auto kr = dec_str(s, pos);
    if (al_is_null(kr) || (!(key_follows(prev, al_head(kr))))) {
      return std::nullopt;
    } else {
      return dec_bool_map_loop(
        s,
        al_tail(kr),
        al_fx_sub(rem, int64_t{1}),
        al_head(kr),
        al_put(acc, al_head(kr), true)
      );
    }
  }
}

/// Decode a count-prefixed canonical (map str bool) set starting at pos.
// local
[[nodiscard]] std::optional<std::pair<std::unordered_map<std::string, bool>, int64_t>> dec_bool_map(std::string s, int64_t pos) {
  const auto cr = dec_count(s, pos);
  if (al_is_null(cr)) {
    return std::nullopt;
  } else {
    return dec_bool_map_loop(s, al_tail(cr), al_head(cr), std::nullopt, {});
  }
}

/// Check whether wire string s begins with 4-byte magic prefix tag.
// local
[[nodiscard]] bool has_magic(std::string s, std::string tag) {
  return ((al_len(s) >= int64_t{4}) && al_equal(al_sub(s, int64_t{0}, int64_t{4}), tag));
}

/// Encode a GCounter to a canonical wire string.
[[nodiscard]] std::string gcounter_encode(GCounter gc) {
  return al_cat("GC1;", enc_i64_map(gc.counts));
}

/// Decode a GCounter from a wire string, returning nil on malformed or non-canonical input.
[[nodiscard]] std::optional<GCounter> gcounter_decode(std::string s) {
  if (!(has_magic(s, "GC1;"))) {
    return std::nullopt;
  } else {
    const auto r = dec_i64_map(s, int64_t{4});
    if ((!al_is_null(r)) && (al_tail(r) == al_len(s))) {
      return make_gcounter(al_head(r));
    } else {
      return std::nullopt;
    }
  }
}

/// Encode a PNCounter to a canonical wire string.
[[nodiscard]] std::string pncounter_encode(PNCounter pn) {
  return al_cat("PN1;", enc_i64_map(pn.pos.counts), enc_i64_map(pn.neg.counts));
}

/// Decode a PNCounter from a wire string, returning nil on malformed or non-canonical input.
[[nodiscard]] std::optional<PNCounter> pncounter_decode(std::string s) {
  if (!(has_magic(s, "PN1;"))) {
    return std::nullopt;
  } else {
    const auto r1 = dec_i64_map(s, int64_t{4});
    if (al_is_null(r1)) {
      return std::nullopt;
    } else {
      const auto r2 = dec_i64_map(s, al_tail(r1));
      if ((!al_is_null(r2)) && (al_tail(r2) == al_len(s))) {
        return make_pncounter(make_gcounter(al_head(r1)), make_gcounter(al_head(r2)));
      } else {
        return std::nullopt;
      }
    }
  }
}

/// Encode an LWWRegister to a canonical wire string.
[[nodiscard]] std::string lww_encode(LWWRegister reg) {
  return al_cat("LW1;", enc_str(reg.val), enc_i64(reg.ts), enc_str(reg.replica));
}

/// Decode an LWWRegister from a wire string, returning nil on malformed or out-of-range input.
[[nodiscard]] std::optional<LWWRegister> lww_decode(std::string s) {
  if (!(has_magic(s, "LW1;"))) {
    return std::nullopt;
  } else {
    const auto vr = dec_str(s, int64_t{4});
    if (al_is_null(vr)) {
      return std::nullopt;
    } else {
      const auto tr = dec_i64(s, al_tail(vr));
      if (al_is_null(tr)) {
        return std::nullopt;
      } else {
        const auto rr = dec_str(s, al_tail(tr));
        if ((!al_is_null(rr)) && (al_tail(rr) == al_len(s))) {
          return make_lwwregister(al_head(vr), al_head(tr), al_head(rr));
        } else {
          return std::nullopt;
        }
      }
    }
  }
}

/// Encode sorted element->dots entries of an ORSet into chunks.
// local
[[nodiscard]] std::vector<std::string> enc_orset_adds_loop(std::vector<std::string> ks, std::unordered_map<std::string, std::unordered_map<std::string, bool>> adds, std::vector<std::string> acc) {
  if (al_list_empty(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    return enc_orset_adds_loop(
      al_tail(ks),
      adds,
      al_cons(enc_bool_map(al_narrow<std::unordered_map<std::string, bool>>(al_get(adds, k))), al_cons(enc_str(k), acc))
    );
  }
}

/// Encode an ORSet to a canonical wire string.
[[nodiscard]] std::string orset_encode(ORSet os) {
  const auto adds = os.adds;
  const auto ks = sort_strings(al_map_keys(adds));
  const auto chunks = enc_orset_adds_loop(ks, adds, std::vector<std::string>{enc_i64(al_len(ks)), "OR1;"});
  return al_cat(join_chunks(chunks, ""), enc_bool_map(os.tombstones), enc_i64_map(os.clocks));
}

/// Decode rem element->dots entries (strictly ascending elements, non-empty dot sets) starting at pos.
// local
[[nodiscard]] std::optional<std::pair<std::unordered_map<std::string, std::unordered_map<std::string, bool>>, int64_t>> dec_orset_adds_loop(std::string s, int64_t pos, int64_t rem, std::optional<std::string> prev, std::unordered_map<std::string, std::unordered_map<std::string, bool>> acc) {
  if (rem == int64_t{0}) {
    return al_cons(acc, pos);
  } else {
    const auto kr = dec_str(s, pos);
    if (al_is_null(kr) || (!(key_follows(prev, al_head(kr))))) {
      return std::nullopt;
    } else {
      const auto dr = dec_bool_map(s, al_tail(kr));
      if (al_is_null(dr) || al_list_empty(al_map_keys(al_head(dr)))) {
        return std::nullopt;
      } else {
        return dec_orset_adds_loop(
          s,
          al_tail(dr),
          al_fx_sub(rem, int64_t{1}),
          al_head(kr),
          al_put(acc, al_head(kr), al_head(dr))
        );
      }
    }
  }
}

/// Parse a canonical dot "<len>:<replica>:<seq>" into (replica . seq) with seq in [1, cap], or nil.
// local
[[nodiscard]] std::optional<std::pair<std::string, int64_t>> parse_dot(std::string d) {
  const auto n = al_len(d);
  const auto rr = dec_str(d, int64_t{0});
  if (al_is_null(rr) || (al_tail(rr) >= n) || (!(al_at(d, al_tail(rr)) == int64_t{58}))) {
    return std::nullopt;
  } else {
    const auto sr = dec_uint_until(
      d,
      al_fx_add(al_tail(rr), int64_t{1}),
      n,
      int64_t{-1},
      int64_t{0},
      int64_t{0}
    );
    if (al_is_null(sr) || (al_head(sr) <= int64_t{0})) {
      return std::nullopt;
    } else {
      return al_cons(al_head(rr), al_head(sr));
    }
  }
}

/// Validate one element's dots (canonical, seq <= clocks[replica], not owned by another element),
/// returning the extended set of owned dots or nil on the first violation.
// local
[[nodiscard]] std::optional<std::unordered_map<std::string, bool>> check_dots(std::vector<std::string> ds, std::unordered_map<std::string, int64_t> clocks, std::unordered_map<std::string, bool> seen) {
  if (al_list_empty(ds)) {
    return seen;
  } else {
    const auto d = al_head(ds);
    const auto pd = parse_dot(d);
    if (al_is_null(pd)) {
      return std::nullopt;
    } else if (al_tail(pd) > al_map_get_or(clocks, al_head(pd), int64_t{0})) {
      return std::nullopt;
    } else if (al_has(seen, d)) {
      return std::nullopt;
    } else {
      return check_dots(al_tail(ds), clocks, al_put(seen, d, true));
    }
  }
}

/// Validate the dot sets of every element in ks, returning all owned dots or nil on violation.
// local
[[nodiscard]] std::optional<std::unordered_map<std::string, bool>> check_elem_dots(std::vector<std::string> ks, std::unordered_map<std::string, std::unordered_map<std::string, bool>> adds, std::unordered_map<std::string, int64_t> clocks, std::unordered_map<std::string, bool> seen) {
  if (al_list_empty(ks)) {
    return seen;
  } else {
    const auto r = check_dots(al_map_keys(al_get(adds, al_head(ks))), clocks, seen);
    if (al_is_null(r)) {
      return std::nullopt;
    } else {
      return check_elem_dots(al_tail(ks), adds, clocks, (*r));
    }
  }
}

/// Return t iff every key in ks is present in the set m.
// local
[[nodiscard]] bool all_keys_in(std::vector<std::string> ks, std::unordered_map<std::string, bool> m) {
  if (al_list_empty(ks)) {
    return true;
  } else if (!(al_has(m, al_head(ks)))) {
    return false;
  } else {
    return all_keys_in(al_tail(ks), m);
  }
}

/// ORSet clock invariant: dots are canonical, owned by one element, covered by clocks (so orset-add
/// always mints a fresh dot), and every tombstone is an observed dot.
// local
[[nodiscard]] bool orset_wire_valid(std::unordered_map<std::string, std::unordered_map<std::string, bool>> adds, std::unordered_map<std::string, bool> tombs, std::unordered_map<std::string, int64_t> clocks) {
  const auto seen = check_elem_dots(al_map_keys(adds), adds, clocks, {});
  return ((!al_is_null(seen)) && all_keys_in(al_map_keys(tombs), (*seen)));
}

/// Decode an ORSet from a wire string, returning nil on malformed input or a clock-invariant violation.
[[nodiscard]] std::optional<ORSet> orset_decode(std::string s) {
  if (!(has_magic(s, "OR1;"))) {
    return std::nullopt;
  } else {
    const auto cr = dec_count(s, int64_t{4});
    if (al_is_null(cr)) {
      return std::nullopt;
    } else {
      const auto ar = dec_orset_adds_loop(s, al_tail(cr), al_head(cr), std::nullopt, {});
      if (al_is_null(ar)) {
        return std::nullopt;
      } else {
        const auto tr = dec_bool_map(s, al_tail(ar));
        if (al_is_null(tr)) {
          return std::nullopt;
        } else {
          const auto clr = dec_i64_map(s, al_tail(tr));
          if ((!al_is_null(clr)) &&
            (al_tail(clr) == al_len(s)) &&
            orset_wire_valid(al_head(ar), al_head(tr), al_head(clr))) {
            return make_orset(al_head(ar), al_head(tr), al_head(clr));
          } else {
            return std::nullopt;
          }
        }
      }
    }
  }
}

/// Encode MVEntry list into chunks.
// local
[[nodiscard]] std::vector<std::string> enc_mv_entries_loop(std::vector<MVEntry> xs, std::vector<std::string> acc) {
  if (al_list_empty(xs)) {
    return acc;
  } else {
    const auto e = al_head(xs);
    return enc_mv_entries_loop(
      al_tail(xs),
      al_cons(enc_str(e.val), al_cons(enc_i64_map(e.vc), acc))
    );
  }
}

/// Encode an MVRegister to a canonical wire string.
[[nodiscard]] std::string mvreg_encode(MVRegister mv) {
  const auto xs = mv.entries;
  const auto chunks = enc_mv_entries_loop(xs, std::vector<std::string>{enc_i64(al_len(xs)), "MV1;"});
  return join_chunks(chunks, "");
}

/// Decode rem MVEntry items (each with a non-empty positive vector clock) under total vc-budget starting at pos.
// local
[[nodiscard]] std::optional<std::pair<std::vector<MVEntry>, int64_t>> dec_mv_entries_loop(std::string s, int64_t pos, int64_t rem, int64_t vc_budget, std::vector<MVEntry> acc) {
  if (rem == int64_t{0}) {
    return al_cons(acc, pos);
  } else {
    const auto cr = dec_count(s, pos);
    if (al_is_null(cr) || (al_head(cr) <= int64_t{0}) || (al_head(cr) > vc_budget)) {
      return std::nullopt;
    } else {
      const auto vcr = dec_i64_map_loop(s, al_tail(cr), al_head(cr), std::nullopt, {});
      if (al_is_null(vcr)) {
        return std::nullopt;
      } else {
        const auto vr = dec_str(s, al_tail(vcr));
        if (al_is_null(vr)) {
          return std::nullopt;
        } else {
          return dec_mv_entries_loop(
            s,
            al_tail(vr),
            al_fx_sub(rem, int64_t{1}),
            al_fx_sub(vc_budget, al_head(cr)),
            al_cons(make_mventry(al_head(vcr), al_head(vr)), acc)
          );
        }
      }
    }
  }
}

/// Decode an MVRegister (at most crdt-mv-max-entries entries and crdt-mv-max-vc-entries total VC components),
/// normalizing to the canonical maximal antichain so decoded states merge associatively and idempotently.
[[nodiscard]] std::optional<MVRegister> mvreg_decode(std::string s) {
  if (!(has_magic(s, "MV1;"))) {
    return std::nullopt;
  } else {
    const auto cr = dec_count(s, int64_t{4});
    if (al_is_null(cr) || (al_head(cr) > crdt_mv_max_entries())) {
      return std::nullopt;
    } else {
      const auto er = dec_mv_entries_loop(s, al_tail(cr), al_head(cr), crdt_mv_max_vc_entries(), {});
      if ((!al_is_null(er)) && (al_tail(er) == al_len(s))) {
        return make_mvregister(mv_normalize(al_head(er)));
      } else {
        return std::nullopt;
      }
    }
  }
}

/// Deterministic variant rank (GCounter < PNCounter < LWW < ORSet < MVReg) used to totally order
/// mismatched CrdtVal variants so crdt-merge stays commutative, associative and idempotent.
[[nodiscard]] int64_t crdt_tag_rank(CrdtVal v) {
  const auto xar_m = v;
  if (const auto* xar_v = std::get_if<CrdtGCounter>(&xar_m)) {
    (void)xar_v;
    return int64_t{0};
  }
  if (const auto* xar_v = std::get_if<CrdtPNCounter>(&xar_m)) {
    (void)xar_v;
    return int64_t{1};
  }
  if (const auto* xar_v = std::get_if<CrdtLWW>(&xar_m)) {
    (void)xar_v;
    return int64_t{2};
  }
  if (const auto* xar_v = std::get_if<CrdtORSet>(&xar_m)) {
    (void)xar_v;
    return int64_t{3};
  }
  if (const auto* xar_v = std::get_if<CrdtMVReg>(&xar_m)) {
    (void)xar_v;
    return int64_t{4};
  }
  return {};
}

/// Return t iff a and b carry the same CrdtVal variant (so an update is a compatible merge).
[[nodiscard]] bool crdt_same_variant(CrdtVal a, CrdtVal b) {
  return (crdt_tag_rank(a) == crdt_tag_rank(b));
}

/// Generate a typed join arm per variant; an unexpected second tag keeps the original state.
// macro
[[nodiscard]] AlVal crdt_join_variants(auto a, auto b, const std::vector<AlVal>& variants) {
  const auto arms = [=](auto self, auto xs) -> AlVal {
    if (al_is_null(xs)) {
      return nullptr;
    } else {
      const auto row = al_head(xs);
      const auto tag = al_head(row);
      const auto join = al_head(al_tail(row));
      return al_cons(al_quasiquote(sexp(
        sexp(al_unquote(tag), al_sym("left")),
        sexp(
          al_sym("match"),
          al_unquote(b),
          sexp(
            sexp(al_unquote(tag), al_sym("right")),
            sexp(al_unquote(tag), sexp(al_unquote(join), al_sym("left"), al_sym("right")))
          ),
          sexp(al_sym("_"), al_unquote(a))
        )
      )), self(self, al_tail(xs)));
    }
  };
  return al_quasiquote(sexp(al_sym("match"), al_unquote(a), al_unquote_splice(arms(arms, variants))));
}

/// Merge two states of the same variant with that variant's semilattice join.
// local
[[nodiscard]] CrdtVal crdt_merge_same(CrdtVal a, CrdtVal b) {
  return crdt_join_variants(
    a,
    b,
    CrdtGCounter{gcounter_merge},
    CrdtPNCounter{pncounter_merge},
    CrdtLWW{lww_merge},
    CrdtORSet{orset_merge},
    CrdtMVReg{mvreg_merge}
  );
}

/// Join two tagged CrdtVal states as an ordinal sum: same variants merge, otherwise the higher
/// crdt-tag-rank variant wins, so merge(a, b) == merge(b, a) and every gossip key converges.
[[nodiscard]] CrdtVal crdt_merge(CrdtVal a, CrdtVal b) {
  const auto ra = crdt_tag_rank(a);
  const auto rb = crdt_tag_rank(b);
  if (ra < rb) {
    return b;
  } else if (ra > rb) {
    return a;
  } else {
    return crdt_merge_same(a, b);
  }
}

/// Encode any tagged CrdtVal to a canonical self-describing wire string.
[[nodiscard]] std::string crdt_encode(CrdtVal v) {
  const auto xar_m = v;
  if (const auto* xar_v = std::get_if<CrdtGCounter>(&xar_m)) {
    const auto g = xar_v->gc;
    return gcounter_encode(g);
  }
  if (const auto* xar_v = std::get_if<CrdtPNCounter>(&xar_m)) {
    const auto p = xar_v->pn;
    return pncounter_encode(p);
  }
  if (const auto* xar_v = std::get_if<CrdtLWW>(&xar_m)) {
    const auto r = xar_v->reg;
    return lww_encode(r);
  }
  if (const auto* xar_v = std::get_if<CrdtORSet>(&xar_m)) {
    const auto o = xar_v->os;
    return orset_encode(o);
  }
  if (const auto* xar_v = std::get_if<CrdtMVReg>(&xar_m)) {
    const auto m = xar_v->mv;
    return mvreg_encode(m);
  }
  return {};
}

/// Decode any tagged CrdtVal from a self-describing wire string, returning nil on failure.
[[nodiscard]] std::optional<CrdtVal> crdt_decode(std::string s) {
  if (has_magic(s, "GC1;")) {
    const auto r = gcounter_decode(s);
    if (al_is_null(r)) {
      return std::nullopt;
    } else {
      return CrdtGCounter{(*r)};
    }
  } else if (has_magic(s, "PN1;")) {
    const auto r = pncounter_decode(s);
    if (al_is_null(r)) {
      return std::nullopt;
    } else {
      return CrdtPNCounter{(*r)};
    }
  } else if (has_magic(s, "LW1;")) {
    const auto r = lww_decode(s);
    if (al_is_null(r)) {
      return std::nullopt;
    } else {
      return CrdtLWW{(*r)};
    }
  } else if (has_magic(s, "OR1;")) {
    const auto r = orset_decode(s);
    if (al_is_null(r)) {
      return std::nullopt;
    } else {
      return CrdtORSet{(*r)};
    }
  } else if (has_magic(s, "MV1;")) {
    const auto r = mvreg_decode(s);
    if (al_is_null(r)) {
      return std::nullopt;
    } else {
      return CrdtMVReg{(*r)};
    }
  } else {
    return std::nullopt;
  }
}

}  // namespace acr_crdt

