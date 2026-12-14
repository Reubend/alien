// [Alien pure view (cpp) | 52 fns, 0 structs | 0 effectful]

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
template <typename C> inline auto al_vec_from_list(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<D, std::string>) return xs;
  else { (void)xs; return std::vector<AlVal>{}; }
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
inline std::string al_format_sexp(const AlVal&) { return {}; }
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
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
inline std::string al_sha256(const std::string&) { return std::string(32, '\0'); }
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline int64_t al_bytes_u32_at(const std::string& s, int64_t i) {
  if (i < 0 || static_cast<std::size_t>(i) + 4 > s.size()) return 0;
  const auto k = static_cast<std::size_t>(i);
  return static_cast<int64_t>(static_cast<uint32_t>(static_cast<unsigned char>(s[k])) |
    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 1])) << 8) |
    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 2])) << 16) |
    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 3])) << 24));
}
inline std::vector<AlVal> al_try_parse_lisp(const std::string&) { return {}; }

[[nodiscard]] AlVal xa_xao_ae_decode_pfx(std::string tx, int64_t s, int64_t p, int64_t n, bool o16, auto rex, int64_t k);
[[nodiscard]] AlVal xa_xao_ae_decode_0f(std::string tx, int64_t s, int64_t p, int64_t n, bool o16);
[[nodiscard]] std::tuple<AlVal, std::unordered_map<int64_t, std::vector<AlVal>>> xa_xao_ae_provider_diag_cached(std::string sym, int64_t owner, std::vector<AlVal> ctx, std::unordered_map<int64_t, std::vector<AlVal>> lcache);
[[nodiscard]] AlVal xa_xao_ae_obj_at(std::vector<XalIdxobjpair> iobjs, int64_t oi);
[[nodiscard]] bool xa_xao_ae_line_ok_p(std::string text, int64_t s, int64_t e);
[[nodiscard]] bool xa_xao_ae_any_entry_p(auto fs);
[[nodiscard]] bool xa_xao_ae_hex_from_p(std::string s, int64_t i);
[[nodiscard]] bool xa_xao_abi_entry_form_ok_p(auto f);

/// True for an accepted legacy prefix byte (lock, rep, segment and operand size). The address-size prefix `67` is
/// rejected: no emitter uses it and it changes the length of `moffs` and ModRM forms, so accepting it could desync.
[[nodiscard]] bool xa_xao_ae_legacy_pfx_p(int64_t b) {
  return ((b == int64_t{240}) ||
    (b == int64_t{242}) ||
    (b == int64_t{243}) ||
    (b == int64_t{46}) ||
    (b == int64_t{54}) ||
    (b == int64_t{62}) ||
    (b == int64_t{38}) ||
    (b == int64_t{100}) ||
    (b == int64_t{101}) ||
    (b == int64_t{102}));
}

/// Byte length of the ModRM operand (ModRM, SIB and displacement) at `p` of `t` bounded by `n`, as `(vec len dlen)`
/// with the displacement length, or nil when truncated.
[[nodiscard]] AlVal xa_xao_ae_modrm(std::string tx, int64_t p, int64_t n) {
  if (p >= n) {
    return nullptr;
  } else {
    const auto m = al_at(tx, p);
    const auto md = al_shr(m, int64_t{6});
    const auto rm = (m & int64_t{7});
    const auto sib = ((!(md == int64_t{3})) && (rm == int64_t{4}));
    const auto base = al_if((al_truthy(sib) && (al_fx_add(p, int64_t{1}) < n)), [&]() { return (al_at(tx, al_fx_add(p, int64_t{1})) & int64_t{7}); }, [&]() { return int64_t{-1}; });
    const auto dl = [&]() -> AlVal {
      if (md == int64_t{3}) {
        return int64_t{0};
      } else if (md == int64_t{1}) {
        return int64_t{1};
      } else if (md == int64_t{2}) {
        return int64_t{4};
      } else if ((md == int64_t{0}) && (rm == int64_t{5})) {
        return int64_t{4};
      } else if ((md == int64_t{0}) && al_truthy(sib) && (base == int64_t{5})) {
        return int64_t{4};
      } else {
        return int64_t{0};
      }
    }();
    const auto ln = al_fx_add(int64_t{1}, al_fx_add((al_truthy(sib) ? int64_t{1} : int64_t{0}), dl));
    if ((al_truthy(sib) && (al_fx_add(p, int64_t{1}) >= n)) || (al_fx_add(p, ln) > n)) {
      return nullptr;
    } else {
      return std::vector<AlVal>{ln, dl};
    }
  }
}

/// Operand shape of one-byte opcode `b` as `(vec modrm-p imm-len)` given REX.W `w` and an operand-size prefix `o16`,
/// or nil for an opcode invalid in 64-bit mode. A negative immediate length `-k` marks `F6`/`F7`, whose `/0` and `/1`
/// (`test`) carry a `k`-byte immediate. REX.W overrides `66`, so a 16-bit immediate needs `66` without REX.W; a
/// `66`-prefixed `E8`/`E9` (a `rel16` form) is rejected outright.
[[nodiscard]] AlVal xa_xao_ae_op1(int64_t b, bool w, bool o16) {
  const auto iz = ((o16 && (!w)) ? int64_t{2} : int64_t{4});
  if (b < int64_t{64}) {
    const auto lo = (b & int64_t{7});
    if ((b == int64_t{6}) ||
      (b == int64_t{7}) ||
      (b == int64_t{14}) ||
      (b == int64_t{22}) ||
      (b == int64_t{23}) ||
      (b == int64_t{30}) ||
      (b == int64_t{31}) ||
      (b == int64_t{39}) ||
      (b == int64_t{47}) ||
      (b == int64_t{55}) ||
      (b == int64_t{63}) ||
      (b == int64_t{15})) {
      return nullptr;
    } else if (lo < int64_t{4}) {
      return std::vector<AlVal>{true, int64_t{0}};
    } else if (lo == int64_t{4}) {
      return std::vector<AlVal>{nullptr, int64_t{1}};
    } else if (lo == int64_t{5}) {
      return std::vector<AlVal>{nullptr, iz};
    } else {
      return nullptr;
    }
  } else if (b < int64_t{80}) {
    return nullptr;
  } else if (b < int64_t{96}) {
    return std::vector<AlVal>{nullptr, int64_t{0}};
  } else if (b == int64_t{99}) {
    return std::vector<AlVal>{true, int64_t{0}};
  } else if (b == int64_t{104}) {
    return std::vector<AlVal>{nullptr, iz};
  } else if (b == int64_t{105}) {
    return std::vector<AlVal>{true, iz};
  } else if (b == int64_t{106}) {
    return std::vector<AlVal>{nullptr, int64_t{1}};
  } else if (b == int64_t{107}) {
    return std::vector<AlVal>{true, int64_t{1}};
  } else if ((b >= int64_t{108}) && (b <= int64_t{111})) {
    return std::vector<AlVal>{nullptr, int64_t{0}};
  } else if ((b >= int64_t{112}) && (b <= int64_t{127})) {
    return std::vector<AlVal>{nullptr, int64_t{1}};
  } else if ((b == int64_t{128}) || (b == int64_t{131})) {
    return std::vector<AlVal>{true, int64_t{1}};
  } else if (b == int64_t{129}) {
    return std::vector<AlVal>{true, iz};
  } else if ((b >= int64_t{132}) && (b <= int64_t{143})) {
    return std::vector<AlVal>{true, int64_t{0}};
  } else if ((b >= int64_t{144}) && (b <= int64_t{153})) {
    return std::vector<AlVal>{nullptr, int64_t{0}};
  } else if ((b >= int64_t{155}) && (b <= int64_t{159})) {
    return std::vector<AlVal>{nullptr, int64_t{0}};
  } else if ((b >= int64_t{160}) && (b <= int64_t{163})) {
    return std::vector<AlVal>{nullptr, int64_t{8}};
  } else if ((b >= int64_t{164}) && (b <= int64_t{167})) {
    return std::vector<AlVal>{nullptr, int64_t{0}};
  } else if (b == int64_t{168}) {
    return std::vector<AlVal>{nullptr, int64_t{1}};
  } else if (b == int64_t{169}) {
    return std::vector<AlVal>{nullptr, iz};
  } else if ((b >= int64_t{170}) && (b <= int64_t{175})) {
    return std::vector<AlVal>{nullptr, int64_t{0}};
  } else if ((b >= int64_t{176}) && (b <= int64_t{183})) {
    return std::vector<AlVal>{nullptr, int64_t{1}};
  } else if ((b >= int64_t{184}) && (b <= int64_t{191})) {
    return std::vector<AlVal>{
      nullptr,
      al_if(w, [&]() { return int64_t{8}; }, [&]() { return iz; }),
    };
  } else if ((b == int64_t{192}) || (b == int64_t{193}) || (b == int64_t{198})) {
    return std::vector<AlVal>{true, int64_t{1}};
  } else if (b == int64_t{194}) {
    return std::vector<AlVal>{nullptr, int64_t{2}};
  } else if (b == int64_t{195}) {
    return std::vector<AlVal>{nullptr, int64_t{0}};
  } else if (b == int64_t{199}) {
    return std::vector<AlVal>{true, iz};
  } else if (b == int64_t{200}) {
    return std::vector<AlVal>{nullptr, int64_t{3}};
  } else if ((b == int64_t{201}) || (b == int64_t{203}) || (b == int64_t{204}) || (b == int64_t{207})) {
    return std::vector<AlVal>{nullptr, int64_t{0}};
  } else if (b == int64_t{202}) {
    return std::vector<AlVal>{nullptr, int64_t{2}};
  } else if (b == int64_t{205}) {
    return std::vector<AlVal>{nullptr, int64_t{1}};
  } else if ((b >= int64_t{208}) && (b <= int64_t{211})) {
    return std::vector<AlVal>{true, int64_t{0}};
  } else if (b == int64_t{215}) {
    return std::vector<AlVal>{nullptr, int64_t{0}};
  } else if ((b >= int64_t{216}) && (b <= int64_t{223})) {
    return std::vector<AlVal>{true, int64_t{0}};
  } else if ((b >= int64_t{224}) && (b <= int64_t{231})) {
    return std::vector<AlVal>{nullptr, int64_t{1}};
  } else if ((b == int64_t{232}) || (b == int64_t{233})) {
    if (o16) {
      return nullptr;
    } else {
      return std::vector<AlVal>{nullptr, int64_t{4}};
    }
  } else if (b == int64_t{235}) {
    return std::vector<AlVal>{nullptr, int64_t{1}};
  } else if ((b >= int64_t{236}) && (b <= int64_t{239})) {
    return std::vector<AlVal>{nullptr, int64_t{0}};
  } else if ((b == int64_t{241}) || (b == int64_t{244}) || (b == int64_t{245})) {
    return std::vector<AlVal>{nullptr, int64_t{0}};
  } else if (b == int64_t{246}) {
    return std::vector<AlVal>{true, int64_t{-1}};
  } else if (b == int64_t{247}) {
    return std::vector<AlVal>{true, al_fx_sub(int64_t{0}, iz)};
  } else if ((b >= int64_t{248}) && (b <= int64_t{253})) {
    return std::vector<AlVal>{nullptr, int64_t{0}};
  } else if ((b == int64_t{254}) || (b == int64_t{255})) {
    return std::vector<AlVal>{true, int64_t{0}};
  } else {
    return nullptr;
  }
}

/// Operand shape of two-byte opcode `0F b` (as xa-xao-ae-op1; 0F 38 / 0F 3A are handled by the caller), or nil for
/// an opcode outside the accepted set (system, invalid or unused encodings) or a `66`-prefixed `jcc rel16`.
[[nodiscard]] AlVal xa_xao_ae_op2(int64_t b, bool o16) {
  if (o16 && (b >= int64_t{128}) && (b <= int64_t{143})) {
    return nullptr;
  } else if ((b == int64_t{5}) ||
    (b == int64_t{11}) ||
    (b == int64_t{49}) ||
    (b == int64_t{162}) ||
    (b == int64_t{119})) {
    return std::vector<AlVal>{nullptr, int64_t{0}};
  } else if (b == int64_t{1}) {
    return std::vector<AlVal>{true, int64_t{0}};
  } else if (b == int64_t{13}) {
    return std::vector<AlVal>{true, int64_t{0}};
  } else if ((b >= int64_t{16}) && (b <= int64_t{31})) {
    return std::vector<AlVal>{true, int64_t{0}};
  } else if ((b >= int64_t{40}) && (b <= int64_t{47})) {
    return std::vector<AlVal>{true, int64_t{0}};
  } else if ((b >= int64_t{64}) && (b <= int64_t{79})) {
    return std::vector<AlVal>{true, int64_t{0}};
  } else if ((b >= int64_t{80}) && (b <= int64_t{111})) {
    return std::vector<AlVal>{true, int64_t{0}};
  } else if ((b >= int64_t{112}) && (b <= int64_t{115})) {
    return std::vector<AlVal>{true, int64_t{1}};
  } else if ((b >= int64_t{116}) && (b <= int64_t{118})) {
    return std::vector<AlVal>{true, int64_t{0}};
  } else if ((b >= int64_t{124}) && (b <= int64_t{127})) {
    return std::vector<AlVal>{true, int64_t{0}};
  } else if ((b >= int64_t{128}) && (b <= int64_t{143})) {
    return std::vector<AlVal>{nullptr, int64_t{4}};
  } else if ((b >= int64_t{144}) && (b <= int64_t{159})) {
    return std::vector<AlVal>{true, int64_t{0}};
  } else if ((b == int64_t{163}) ||
    (b == int64_t{165}) ||
    (b == int64_t{171}) ||
    (b == int64_t{173}) ||
    (b == int64_t{174}) ||
    (b == int64_t{175})) {
    return std::vector<AlVal>{true, int64_t{0}};
  } else if ((b == int64_t{164}) ||
    (b == int64_t{172}) ||
    (b == int64_t{186}) ||
    (b == int64_t{194}) ||
    (b == int64_t{196}) ||
    (b == int64_t{197}) ||
    (b == int64_t{198})) {
    return std::vector<AlVal>{true, int64_t{1}};
  } else if ((b == int64_t{176}) ||
    (b == int64_t{177}) ||
    (b == int64_t{179}) ||
    (b == int64_t{182}) ||
    (b == int64_t{183}) ||
    (b == int64_t{184})) {
    return std::vector<AlVal>{true, int64_t{0}};
  } else if ((b >= int64_t{187}) && (b <= int64_t{193})) {
    return std::vector<AlVal>{true, int64_t{0}};
  } else if ((b == int64_t{195}) || (b == int64_t{199})) {
    return std::vector<AlVal>{true, int64_t{0}};
  } else if ((b >= int64_t{200}) && (b <= int64_t{207})) {
    return std::vector<AlVal>{nullptr, int64_t{0}};
  } else if ((b >= int64_t{208}) && (b <= int64_t{254})) {
    return std::vector<AlVal>{true, int64_t{0}};
  } else {
    return nullptr;
  }
}

/// Decoded instruction (see the section comment) from the operand shape `sh` of the opcode whose last byte sits at
/// `q - 1` (`op` its class), the instruction starting at `s`; nil when truncated, past 15 bytes, or invalid (`FF /7`,
/// `FE /2..7`, `8F /1..7`, `C6`/`C7` with a nonzero reg).
[[nodiscard]] AlVal xa_xao_ae_finish(std::string tx, int64_t s, int64_t q, int64_t n, auto sh, int64_t op) {
  if (al_is_null(sh)) {
    return nullptr;
  } else {
    const auto mr = al_if(al_truthy(al_at_c<0>(sh)), [&]() { return xa_xao_ae_modrm(tx, q, n); }, [&]() { return nullptr; });
    const auto reg = al_if((al_truthy(al_at_c<0>(sh)) && (q < n)), [&]() { return (al_shr(al_at(tx, q), int64_t{3}) & int64_t{7}); }, [&]() { return int64_t{0}; });
    const auto bad = al_or(
      al_and(al_at_c<0>(sh), [&]() -> AlVal { return al_is_null(mr); }),
      [&]() -> AlVal {
        return (((op == int64_t{255}) && (reg == int64_t{7})) ||
          ((op == int64_t{254}) && (reg > int64_t{1})) ||
          ((op == int64_t{143}) && (reg > int64_t{0})) ||
          (((op == int64_t{198}) || (op == int64_t{199})) && (reg > int64_t{0})));
      }
    );
    const auto ml = al_if(al_is_null(mr), [&]() { return int64_t{0}; }, [&]() { return al_at_c<0>(mr); });
    const auto il0 = al_at_c<1>(sh);
    const auto il = [&]() -> AlVal {
      if (il0 < int64_t{0}) {
        if (reg <= int64_t{1}) {
          return al_fx_sub(int64_t{0}, il0);
        } else {
          return int64_t{0};
        }
      } else {
        return il0;
      }
    }();
    const auto e = al_fx_add(q, al_fx_add(ml, il));
    if (al_truthy(bad) || (e > n) || (al_fx_sub(e, s) > int64_t{15})) {
      return nullptr;
    } else {
      return std::vector<AlVal>{
        s,
        al_fx_sub(e, s),
        al_if((al_is_null(mr) || (al_at_c<1>(mr) == int64_t{0})), [&]() { return int64_t{-1}; }, [&]() { return al_fx_sub(al_fx_add(q, ml), al_at_c<1>(mr)); }),
        al_if(al_is_null(mr), [&]() { return int64_t{0}; }, [&]() { return al_at_c<1>(mr); }),
        al_if((il == int64_t{0}), [&]() { return int64_t{-1}; }, [&]() { return al_fx_add(q, ml); }),
        il,
        op,
      };
    }
  }
}

/// Decoded VEX instruction at `s` whose VEX prefix byte (`C4` or `C5`) sits at `p`, or nil.
[[nodiscard]] AlVal xa_xao_ae_vex(std::string tx, int64_t s, int64_t p, int64_t n) {
  const auto c4 = (al_at(tx, p) == int64_t{196});
  const auto mp = [&]() -> AlVal {
    if (!al_truthy(c4)) {
      return int64_t{1};
    } else if (al_fx_add(p, int64_t{1}) < n) {
      return (al_at(tx, al_fx_add(p, int64_t{1})) & int64_t{31});
    } else {
      return int64_t{-1};
    }
  }();
  const auto o = al_fx_add(p, (al_truthy(c4) ? int64_t{3} : int64_t{2}));
  if ((mp < int64_t{1}) || (mp > int64_t{3}) || (o >= n)) {
    return nullptr;
  } else {
    const auto b = al_at(tx, o);
    const auto nomr = ((mp == int64_t{1}) && (b == int64_t{119}));
    const auto imm = ((mp == int64_t{3}) ||
      ((mp == int64_t{1}) &&
        (((b >= int64_t{112}) && (b <= int64_t{115})) ||
          (b == int64_t{194}) ||
          (b == int64_t{196}) ||
          (b == int64_t{197}) ||
          (b == int64_t{198}))));
    return xa_xao_ae_finish(
      tx,
      s,
      al_fx_add(o, int64_t{1}),
      n,
      std::vector<AlVal>{(!al_truthy(nomr)), (al_truthy(imm) ? int64_t{1} : int64_t{0})},
      al_fx_add(int64_t{512}, b)
    );
  }
}

/// Decoded EVEX (AVX-512) instruction at `s` whose `62` prefix byte sits at `p`: three payload bytes, an opcode in map
/// 1, 2 or 3 (`0F`, `0F38`, `0F3A`), a ModRM operand (a compressed `disp8*N` is still one byte), and an `imm8` for map 3
/// and the immediate forms of map 1 (map 2 has none); nil otherwise, so the unused `MAP5`/`MAP6` fail closed.
[[nodiscard]] AlVal xa_xao_ae_evex(std::string tx, int64_t s, int64_t p, int64_t n) {
  if (al_fx_add(p, int64_t{4}) >= n) {
    return nullptr;
  } else {
    const auto p0 = al_at(tx, al_fx_add(p, int64_t{1}));
    const auto p1 = al_at(tx, al_fx_add(p, int64_t{2}));
    const auto mp = (p0 & int64_t{7});
    const auto b = al_at(tx, al_fx_add(p, int64_t{4}));
    const auto imm = ((mp == int64_t{3}) ||
      ((mp == int64_t{1}) &&
        (((b >= int64_t{112}) && (b <= int64_t{115})) ||
          (b == int64_t{194}) ||
          (b == int64_t{196}) ||
          (b == int64_t{197}) ||
          (b == int64_t{198}))));
    if ((!((p0 & int64_t{12}) == int64_t{0})) ||
      ((p1 & int64_t{4}) == int64_t{0}) ||
      (!((mp == int64_t{1}) || (mp == int64_t{2}) || (mp == int64_t{3})))) {
      return nullptr;
    } else {
      return xa_xao_ae_finish(
        tx,
        s,
        al_fx_add(p, int64_t{5}),
        n,
        std::vector<AlVal>{true, (al_truthy(imm) ? int64_t{1} : int64_t{0})},
        al_fx_add(int64_t{1280}, b)
      );
    }
  }
}

/// Decoded instruction at offset `s` of text `t` (length `n`), or nil for an unknown, invalid or truncated encoding.
[[nodiscard]] AlVal xa_xao_ae_decode(std::string tx, int64_t s, int64_t n) {
  return xa_xao_ae_decode_pfx(tx, s, s, n, false, nullptr, int64_t{0});
}

/// Prefix scan of xa-xao-ae-decode at `p` (`o16` operand-size prefix seen, `rex` the REX byte or nil, `k` prefixes).
[[nodiscard]] AlVal xa_xao_ae_decode_pfx(std::string tx, int64_t s, int64_t p, int64_t n, bool o16, auto rex, int64_t k) {
  if ((p >= n) || (k > int64_t{14})) {
    return nullptr;
  } else {
    const auto b = al_at(tx, p);
    if (al_is_null(rex) && xa_xao_ae_legacy_pfx_p(b)) {
      return xa_xao_ae_decode_pfx(
        tx,
        s,
        al_fx_add(p, int64_t{1}),
        n,
        (o16 || (b == int64_t{102})),
        nullptr,
        al_fx_add(k, int64_t{1})
      );
    } else if (al_is_null(rex) && (b >= int64_t{64}) && (b <= int64_t{79})) {
      return xa_xao_ae_decode_pfx(
        tx,
        s,
        al_fx_add(p, int64_t{1}),
        n,
        o16,
        b,
        al_fx_add(k, int64_t{1})
      );
    } else if ((b == int64_t{196}) || (b == int64_t{197})) {
      if ((!al_is_null(rex)) || (k > int64_t{0})) {
        return nullptr;
      } else {
        return xa_xao_ae_vex(tx, s, p, n);
      }
    } else if (b == int64_t{98}) {
      if ((!al_is_null(rex)) || (k > int64_t{0})) {
        return nullptr;
      } else {
        return xa_xao_ae_evex(tx, s, p, n);
      }
    } else if (b == int64_t{15}) {
      return xa_xao_ae_decode_0f(tx, s, al_fx_add(p, int64_t{1}), n, o16);
    } else {
      return xa_xao_ae_finish(
        tx,
        s,
        al_fx_add(p, int64_t{1}),
        n,
        xa_xao_ae_op1(b, ((!al_is_null(rex)) && ((rex & int64_t{8}) == int64_t{8})), o16),
        b
      );
    }
  }
}

/// Two- and three-byte (`0F 38`, `0F 3A`) opcodes whose `0F` escape ends at `p` (`o16`: a `66` prefix was seen).
[[nodiscard]] AlVal xa_xao_ae_decode_0f(std::string tx, int64_t s, int64_t p, int64_t n, bool o16) {
  if (p >= n) {
    return nullptr;
  } else {
    const auto b = al_at(tx, p);
    if (b == int64_t{56}) {
      if (al_fx_add(p, int64_t{1}) >= n) {
        return nullptr;
      } else {
        return xa_xao_ae_finish(
          tx,
          s,
          al_fx_add(p, int64_t{2}),
          n,
          std::vector<AlVal>{true, int64_t{0}},
          al_fx_add(int64_t{768}, al_at(tx, al_fx_add(p, int64_t{1})))
        );
      }
    } else if (b == int64_t{58}) {
      if (al_fx_add(p, int64_t{1}) >= n) {
        return nullptr;
      } else {
        return xa_xao_ae_finish(
          tx,
          s,
          al_fx_add(p, int64_t{2}),
          n,
          std::vector<AlVal>{true, int64_t{1}},
          al_fx_add(int64_t{1024}, al_at(tx, al_fx_add(p, int64_t{1})))
        );
      }
    } else {
      return xa_xao_ae_finish(
        tx,
        s,
        al_fx_add(p, int64_t{1}),
        n,
        xa_xao_ae_op2(b, o16),
        al_fx_add(int64_t{256}, b)
      );
    }
  }
}

/// Linear decode of `t` from offset `s` to exactly `n`: `(vec insts nil)` with the instructions in order (a vector), or
/// `(vec nil off)` with the offset of the first byte no valid instruction covers.
[[nodiscard]] std::vector<AlVal> xa_xao_ae_decode_all(std::string tx, int64_t s, int64_t n, std::vector<AlVal> acc) {
  if (s >= n) {
    return std::vector<AlVal>{al_vec_from_list(al_reverse(acc)), nullptr};
  } else {
    const auto ins = xa_xao_ae_decode(tx, s, n);
    if (al_is_null(ins)) {
      return std::vector<AlVal>{nullptr, s};
    } else {
      return xa_xao_ae_decode_all(tx, al_fx_add(s, al_at_c<1>(ins)), n, al_cons(ins, acc));
    }
  }
}

/// Index of the decoded instruction (of `iv`, sorted by start) containing byte offset `off`, else -1.
[[nodiscard]] int64_t xa_xao_ae_find(std::vector<AlVal> iv, int64_t off, int64_t lo, int64_t hi) {
  if (lo > hi) {
    return int64_t{-1};
  } else {
    const auto mid = al_fx_div(al_fx_add(lo, hi), int64_t{2});
    const auto ins = al_at(iv, mid);
    const auto s = al_at_c<0>(ins);
    if (off < s) {
      return xa_xao_ae_find(iv, off, lo, al_fx_sub(mid, int64_t{1}));
    } else if (off >= al_fx_add(s, al_at_c<1>(ins))) {
      return xa_xao_ae_find(iv, off, al_fx_add(mid, int64_t{1}), hi);
    } else {
      return mid;
    }
  }
}

/// True when `off` is the start of a decoded instruction of `iv`.
[[nodiscard]] bool xa_xao_ae_boundary_p(std::vector<AlVal> iv, int64_t off) {
  const auto k = xa_xao_ae_find(iv, off, int64_t{0}, al_fx_sub(al_len(iv), int64_t{1}));
  return ((k >= int64_t{0}) && (al_at_c<0>(al_at(iv, k)) == off));
}

/// True when the 4-byte field at `off` is exactly the displacement or the 32-bit immediate of one decoded instruction.
[[nodiscard]] bool xa_xao_ae_field_ok_p(std::vector<AlVal> iv, int64_t off) {
  const auto k = xa_xao_ae_find(iv, off, int64_t{0}, al_fx_sub(al_len(iv), int64_t{1}));
  return ((k >= int64_t{0}) &&
    al_truthy([&]() -> AlVal {
      const auto ins = al_at(iv, k);
      return (((al_at_c<2>(ins) == off) && (al_at_c<3>(ins) == int64_t{4})) ||
        ((al_at_c<4>(ins) == off) && (al_at_c<5>(ins) == int64_t{4})));
    }()));
}

/// True when the field at `off` is the `rel32` of a 5-byte unprefixed `E8` / `E9` that starts at `off - 1`.
[[nodiscard]] bool xa_xao_ae_direct_p(std::vector<AlVal> iv, int64_t off) {
  const auto k = xa_xao_ae_find(iv, off, int64_t{0}, al_fx_sub(al_len(iv), int64_t{1}));
  return ((k >= int64_t{0}) &&
    al_truthy([&]() -> AlVal {
      const auto ins = al_at(iv, k);
      return ((al_at_c<0>(ins) == al_fx_sub(off, int64_t{1})) &&
        (al_at_c<1>(ins) == int64_t{5}) &&
        ((al_at_c<6>(ins) == int64_t{232}) || (al_at_c<6>(ins) == int64_t{233})));
    }()));
}

/// Index of `sym` in the packed external symbol table `bin` (`[u32 slen, bytes]*`) from position `pos`, else -1.
[[nodiscard]] int64_t xa_xao_ae_sym_idx(std::string bin, int64_t pos, int64_t n, int64_t k, std::string sym) {
  if (pos >= n) {
    return int64_t{-1};
  } else {
    const auto [s, npos] = xal_read_str_at(bin, pos);
    if (al_equal(s, sym)) {
      return k;
    } else {
      return xa_xao_ae_sym_idx(bin, npos, n, al_fx_add(k, int64_t{1}), sym);
    }
  }
}

/// Offsets (raw packed offset words) of the `[u32 off, u32 target]` relocations of `rbin` (from `pos`) whose target
/// code is the external symbol index `k`.
[[nodiscard]] std::vector<AlVal> xa_xao_ae_rels_to(std::string rbin, int64_t pos, int64_t k, std::vector<AlVal> acc) {
  if (al_fx_add(pos, int64_t{8}) > al_len(rbin)) {
    return al_reverse(acc);
  } else {
    return xa_xao_ae_rels_to(
      rbin,
      al_fx_add(pos, int64_t{8}),
      k,
      al_if((al_bytes_u32_at(rbin, al_fx_add(pos, int64_t{4})) == k), [&]() { return al_cons(al_bytes_u32_at(rbin, pos), acc); }, [&]() { return acc; })
    );
  }
}

/// Every relocation field offset of the packed text relocation table `rbin` (x86-64: raw offsets).
[[nodiscard]] std::vector<AlVal> xa_xao_ae_all_offs(std::string rbin, int64_t pos, std::vector<AlVal> acc) {
  if (al_fx_add(pos, int64_t{8}) > al_len(rbin)) {
    return al_reverse(acc);
  } else {
    return xa_xao_ae_all_offs(
      rbin,
      al_fx_add(pos, int64_t{8}),
      al_cons(al_bytes_u32_at(rbin, pos), acc)
    );
  }
}

/// Local `.text` targets (`bit31` set, section 0) of the relocations of `rbin` (text or cdata), as offsets.
[[nodiscard]] std::vector<AlVal> xa_xao_ae_local_text_tgts(std::string rbin, int64_t pos, std::vector<AlVal> acc) {
  if (al_fx_add(pos, int64_t{8}) > al_len(rbin)) {
    return acc;
  } else {
    const auto tc = al_bytes_u32_at(rbin, al_fx_add(pos, int64_t{4}));
    return xa_xao_ae_local_text_tgts(
      rbin,
      al_fx_add(pos, int64_t{8}),
      [&]() -> AlVal {
        if (((al_shr(tc, int64_t{31}) & int64_t{1}) == int64_t{1}) &&
          ((al_shr(tc, int64_t{29}) & int64_t{3}) == int64_t{0})) {
          return al_cons((tc & int64_t{536870911}), acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Offsets of the global definitions of the packed table `bin` (`[u32 off, u32 slen, sym]*`), returning `(vec ok offs)`
/// and failing closed (`ok = nil`) on truncated headers or overflowing `slen` instead of silently dropping entries.
[[nodiscard]] std::vector<AlVal> xa_xao_ae_def_offs(std::string bin, int64_t pos, std::vector<AlVal> acc) {
  const auto n = al_len(bin);
  if (pos == n) {
    return std::vector<AlVal>{true, acc};
  } else if (al_fx_add(pos, int64_t{8}) > n) {
    return std::vector<AlVal>{nullptr, nullptr};
  } else {
    const auto slen = al_bytes_u32_at(bin, al_fx_add(pos, int64_t{4}));
    if ((slen < int64_t{0}) || (slen > al_fx_sub(n, al_fx_add(pos, int64_t{8})))) {
      return std::vector<AlVal>{nullptr, nullptr};
    } else {
      return xa_xao_ae_def_offs(
        bin,
        al_fx_add(al_fx_add(pos, int64_t{8}), slen),
        al_cons(al_bytes_u32_at(bin, pos), acc)
      );
    }
  }
}

/// First offset of `offs` that is not a decoded instruction boundary of `iv`, else -1.
[[nodiscard]] int64_t xa_xao_ae_off_not_boundary(std::vector<AlVal> iv, std::vector<AlVal> offs) {
  if (al_list_empty(offs)) {
    return int64_t{-1};
  } else if (xa_xao_ae_boundary_p(iv, al_head(offs))) {
    return xa_xao_ae_off_not_boundary(iv, al_tail(offs));
  } else {
    return al_head(offs);
  }
}

/// First relocation field offset of `offs` not lying on a decoded displacement or 32-bit immediate, else -1.
[[nodiscard]] int64_t xa_xao_ae_field_bad(std::vector<AlVal> iv, std::vector<AlVal> offs) {
  if (al_list_empty(offs)) {
    return int64_t{-1};
  } else if (xa_xao_ae_field_ok_p(iv, al_head(offs))) {
    return xa_xao_ae_field_bad(iv, al_tail(offs));
  } else {
    return al_head(offs);
  }
}

/// Diagnostic (or nil) of the x86-64 text layout of object `obj` (steps 1 to 3 of Section 7.4): one uninterrupted
/// linear decode of `[0, |text|)`, every text definition and local text target on a decoded boundary, and every
/// `text-rel32` field wholly inside one instruction's displacement or immediate. Also returns the decode: `(vec err iv)`.
[[nodiscard]] std::vector<AlVal> xa_xao_ae_x64_layout(std::vector<AlVal> obj) {
  const auto tx = al_at_c<3>(obj);
  const auto d = xa_xao_ae_decode_all(tx, int64_t{0}, al_len(tx), {});
  const auto oid = al_str(al_at_c<0>(obj));
  if (al_is_null(al_at_c<0>(d))) {
    return std::vector<AlVal>{
      al_cat("Link error: ", al_cat(oid, al_cat(": .text does not decode as one linear instruction chain at offset ", al_str(al_at_c<1>(d))))),
      nullptr,
    };
  } else {
    const auto iv = al_at_c<0>(d);
    const auto dr = xa_xao_ae_def_offs(
      al_at_c<7>(obj),
      int64_t{0},
      xa_xao_ae_local_text_tgts(
        al_at_c<11>(obj),
        int64_t{0},
        xa_xao_ae_local_text_tgts(al_at_c<12>(obj), int64_t{0}, {})
      )
    );
    const auto defs_ok = al_at_c<0>(dr);
    const auto nb = al_if(al_truthy(defs_ok), [&]() { return xa_xao_ae_off_not_boundary(iv, al_at_c<1>(dr)); }, [&]() { return int64_t{-1}; });
    const auto fb = al_if((al_truthy(defs_ok) && (nb < int64_t{0})), [&]() { return xa_xao_ae_field_bad(iv, xa_xao_ae_all_offs(al_at_c<11>(obj), int64_t{0}, {})); }, [&]() { return int64_t{-1}; });
    if (!al_truthy(defs_ok)) {
      return std::vector<AlVal>{
        al_cat("Link error: ", al_cat(oid, ": malformed or truncated text_defs table")),
        iv,
      };
    } else if (nb >= int64_t{0}) {
      return std::vector<AlVal>{
        al_cat("Link error: ", al_cat(oid, al_cat(": text definition at ", al_cat(al_str(nb), " is not on a decoded instruction boundary")))),
        iv,
      };
    } else if (fb >= int64_t{0}) {
      return std::vector<AlVal>{
        al_cat("Link error: ", al_cat(oid, al_cat(": text relocation at ", al_cat(al_str(fb), " splits a decoded instruction")))),
        iv,
      };
    } else {
      return std::vector<AlVal>{nullptr, iv};
    }
  }
}

/// Diagnostic (or nil) for the relocation fields `offs` of `obj` against a worker alias on x86-64 (step 4).
[[nodiscard]] AlVal xa_xao_ae_x64_direct(std::vector<AlVal> iv, std::vector<AlVal> offs, std::string oid, std::string sym) {
  if (al_list_empty(offs)) {
    return nullptr;
  } else if (xa_xao_ae_direct_p(iv, al_head(offs))) {
    return xa_xao_ae_x64_direct(iv, al_tail(offs), oid, sym);
  } else {
    return al_cat("Link error: relocation against guard-eliding worker alias ", al_cat(sym, al_cat(" in ", al_cat(oid, al_cat(" at ", al_cat(al_str(al_head(offs)), " is not the rel32 of a direct call or jump"))))));
  }
}

/// Diagnostic (or nil) for the packed AArch64 relocations `raws` of `obj` against a worker alias: kind `CALL26` (0) on
/// a `bl` word or `JUMP26` (1) on a `b` word, 4-aligned and inside `.text`; `ADR21`, `ABS64` and mismatches fail.
[[nodiscard]] AlVal xa_xao_ae_a64_direct(std::string tx, std::vector<AlVal> raws, std::string oid, std::string sym) {
  if (al_list_empty(raws)) {
    return nullptr;
  } else {
    const auto raw = al_head(raws);
    const auto kind = al_shr(raw, int64_t{29});
    const auto off = (raw & int64_t{536870911});
    const auto w = ((((off & int64_t{3}) == int64_t{0}) && (al_fx_add(off, int64_t{4}) <= al_len(tx))) ? al_bytes_u32_at(tx, off) : int64_t{-1});
    const auto top = al_if((w < int64_t{0}), [&]() { return int64_t{-1}; }, [&]() { return (w & int64_t{4227858432LL}); });
    const auto ok = (((kind == int64_t{0}) && (top == int64_t{2483027968LL})) ||
      ((kind == int64_t{1}) && (top == int64_t{335544320})));
    if (al_truthy(ok)) {
      return xa_xao_ae_a64_direct(tx, al_tail(raws), oid, sym);
    } else {
      return al_cat("Link error: AArch64 relocation against guard-eliding worker alias ", al_cat(sym, al_cat(" in ", al_cat(oid, " is not a CALL26 bl or JUMP26 b"))));
    }
  }
}

/// Emitter descriptor (`abi-desc`) the provider object `prov` carries for worker alias `sym`, or nil. The object
/// format has no descriptor slot before W13-Z (B's `xa-air-dual-abi-desc` emits none), so every lookup fails closed.
[[nodiscard]] AlVal xa_xao_ae_provider_desc([[maybe_unused]] std::vector<AlVal> prov, [[maybe_unused]] std::string sym) {
  return nullptr;
}

/// Cached x86-64 layout lookup for object `obj` (index `oi`), decoding `.text` at most once per object index.
[[nodiscard]] std::tuple<std::vector<AlVal>, std::unordered_map<int64_t, std::vector<AlVal>>> xa_xao_ae_x64_layout_cached(int64_t oi, std::vector<AlVal> obj, std::unordered_map<int64_t, std::vector<AlVal>> lcache) {
  if (al_has(lcache, oi)) {
    return std::make_tuple(al_narrow<std::vector<AlVal>>(al_get(lcache, oi)), lcache);
  } else {
    const auto lay = xa_xao_ae_x64_layout(obj);
    return std::make_tuple(lay, al_put(lcache, oi, lay));
  }
}

/// Memoized diagnostic (or nil) plus updated layout cache for relocations against worker alias `sym` in `obj` (`oi`).
[[nodiscard]] std::tuple<AlVal, std::unordered_map<int64_t, std::vector<AlVal>>> xa_xao_ae_rel_diag_cached(std::string sym, int64_t oi, std::vector<AlVal> obj, std::vector<AlVal> ctx, std::unordered_map<int64_t, std::vector<AlVal>> lcache) {
  const auto k = xa_xao_ae_sym_idx(
    al_at_c<13>(obj),
    int64_t{0},
    al_len(al_at_c<13>(obj)),
    int64_t{0},
    sym
  );
  const auto trels = al_if((k < int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_xao_ae_rels_to(al_at_c<11>(obj), int64_t{0}, k, {}); });
  const auto crels = al_if((k < int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_xao_ae_rels_to(al_at_c<12>(obj), int64_t{0}, k, {}); });
  const auto owner = al_get(al_at_c<2>(ctx), sym);
  const auto oid = al_str(al_at_c<0>(obj));
  const auto is_a64 = al_at_c<1>(ctx);
  if (al_is_pair(crels)) {
    return std::make_tuple(al_cat("Link error: data relocation against guard-eliding worker alias ", al_cat(sym, al_cat(" in ", oid))), lcache);
  } else if (al_is_null(owner)) {
    return std::make_tuple(al_cat("Link error: guard-eliding worker alias ", al_cat(sym, " has no defining object")), lcache);
  } else if (owner == oi) {
    return std::make_tuple(al_cat("Link error: object ", al_cat(oid, al_cat(" references its own worker alias ", sym))), lcache);
  } else if (al_truthy(is_a64)) {
    const auto derr = xa_xao_ae_a64_direct(al_at_c<3>(obj), trels, oid, sym);
    if (al_truthy(derr)) {
      return std::make_tuple(derr, lcache);
    } else {
      return xa_xao_ae_provider_diag_cached(sym, owner, ctx, lcache);
    }
  } else {
    const auto [lay, lc1] = xa_xao_ae_x64_layout_cached(oi, obj, lcache);
    const auto derr = al_or(
      al_at_c<0>(lay),
      [&]() -> AlVal {
        return xa_xao_ae_x64_direct(al_at_c<1>(lay), trels, oid, sym);
      }
    );
    if (al_truthy(derr)) {
      return std::make_tuple(derr, lc1);
    } else {
      return xa_xao_ae_provider_diag_cached(sym, owner, ctx, lc1);
    }
  }
}

/// Memoized diagnostic (or nil) plus updated layout cache for the provider object `owner` of worker alias `sym`.
[[nodiscard]] std::tuple<AlVal, std::unordered_map<int64_t, std::vector<AlVal>>> xa_xao_ae_provider_diag_cached(std::string sym, int64_t owner, std::vector<AlVal> ctx, std::unordered_map<int64_t, std::vector<AlVal>> lcache) {
  const auto prov = xa_xao_ae_obj_at(al_at_c<0>(ctx), owner);
  if (al_is_null(prov)) {
    return std::make_tuple(al_cat("Link error: provider of guard-eliding worker alias ", al_cat(sym, " is not linked")), lcache);
  } else if (!al_truthy(al_at_c<1>(ctx))) {
    const auto [lay, lc1] = xa_xao_ae_x64_layout_cached(owner, prov, lcache);
    if (al_is_str(al_at_c<0>(lay))) {
      return std::make_tuple(al_at_c<0>(lay), lc1);
    } else if (al_is_null(xa_xao_ae_provider_desc(prov, sym))) {
      return std::make_tuple(al_cat("Link error: stale abi-entry for ", al_cat(sym, al_cat("; rebuild ", al_cat(al_str(al_at_c<0>(prov)), " importers (provider has no abi-desc)")))), lc1);
    } else {
      return std::make_tuple(nullptr, lc1);
    }
  } else if (al_is_null(xa_xao_ae_provider_desc(prov, sym))) {
    return std::make_tuple(al_cat("Link error: stale abi-entry for ", al_cat(sym, al_cat("; rebuild ", al_cat(al_str(al_at_c<0>(prov)), " importers (provider has no abi-desc)")))), lcache);
  } else {
    return std::make_tuple(nullptr, lcache);
  }
}

/// Linked object with index `oi` among `iobjs`, else nil.
[[nodiscard]] AlVal xa_xao_ae_obj_at(std::vector<XalIdxobjpair> iobjs, int64_t oi) {
  if (al_list_empty(iobjs)) {
    return nullptr;
  } else if (al_head(al_head(iobjs)) == oi) {
    return al_tail(al_head(iobjs));
  } else {
    return xa_xao_ae_obj_at(al_tail(iobjs), oi);
  }
}

/// True when every `M` line of the XIF1 interface `text` from position `pos` that holds an `abi-entry` form (head in
/// any case, any spacing) is exactly one well-formed current record (xa-xao-abi-entry-form-ok-p); other lines are left
/// to the interface parser.
[[nodiscard]] bool xa_xao_abi_entry_check_at(std::string text, int64_t pos) {
  if (pos >= al_len(text)) {
    return true;
  } else {
    const auto le0 = al_string_find(text, "\n", pos);
    const auto le = al_if((le0 < int64_t{0}), [&]() { return al_len(text); }, [&]() { return le0; });
    return (xa_xao_ae_line_ok_p(text, pos, le) &&
      xa_xao_abi_entry_check_at(text, al_fx_add(le, int64_t{1})));
  }
}

/// True unless line `[s, e)` of an interface is an `M` line naming an `abi-entry` that is not one valid record.
[[nodiscard]] bool xa_xao_ae_line_ok_p(std::string text, int64_t s, int64_t e) {
  const auto m_p = ((al_fx_sub(e, s) > int64_t{2}) && al_string_eq_at(text, s, "M "));
  const auto body = al_if(al_truthy(m_p), [&]() { return xal_xif_unesc_line(text, al_fx_add(s, int64_t{2}), e); }, [&]() { return nullptr; });
  const auto r = al_if(al_is_str(body), [&]() { return al_try_parse_lisp(body); }, [&]() { return nullptr; });
  const auto fs = al_if((al_is_vec(r) && al_eq(al_at_c<0>(r), al_sym("ok"))), [&]() { return al_at_c<1>(r); }, [&]() { return nullptr; });
  if (!xa_xao_ae_any_entry_p(fs)) {
    return true;
  } else if (al_is_pair(al_tail(fs))) {
    return false;
  } else {
    return xa_xao_abi_entry_form_ok_p(al_head(fs));
  }
}

/// True when a form of `fs` is a list whose head symbol is `abi-entry` in any case.
[[nodiscard]] bool xa_xao_ae_any_entry_p(auto fs) {
  if (!al_is_pair(fs)) {
    return false;
  } else if (al_is_pair(al_head(fs)) &&
    al_is_sym(al_head(al_head(fs))) &&
    al_equal(al_string_downcase(al_str(al_head(al_head(fs)))), "abi-entry")) {
    return true;
  } else {
    return xa_xao_ae_any_entry_p(al_tail(fs));
  }
}

/// Field `(k ...)` (head compared in lower case) of the record field list `fs`, else nil.
[[nodiscard]] AlVal xa_xao_ae_field(auto fs, std::string k) {
  if (!al_is_pair(fs)) {
    return nullptr;
  } else if (al_is_pair(al_head(fs)) &&
    al_is_sym(al_head(al_head(fs))) &&
    al_equal(al_string_downcase(al_str(al_head(al_head(fs)))), k)) {
    return al_head(fs);
  } else {
    return xa_xao_ae_field(al_tail(fs), k);
  }
}

/// True when every field of `fs` is a proper list with one of the nine record heads and no head repeats.
[[nodiscard]] bool xa_xao_ae_fields_ok_p(auto fs, auto seen) {
  if (al_is_null(fs)) {
    return (al_len(seen) == int64_t{9});
  } else if (!(al_is_pair(fs) &&
    al_is_pair(al_head(fs)) &&
    al_truthy(xal_xif_proper_list_p(al_head(fs))) &&
    al_is_sym(al_head(al_head(fs))))) {
    return false;
  } else {
    const auto h = al_string_downcase(al_str(al_head(al_head(fs))));
    return ((!(al_has(seen, h))) &&
      (al_equal(h, "abi") ||
        al_equal(h, "provider") ||
        al_equal(h, "target") ||
        al_equal(h, "opts") ||
        al_equal(h, "obj") ||
        al_equal(h, "worker-kind") ||
        al_equal(h, "params") ||
        al_equal(h, "rets") ||
        al_equal(h, "dropped-guards")) &&
      xa_xao_ae_fields_ok_p(al_tail(fs), al_put(seen, h, true)));
  }
}

/// True when field `f` is `(k "<non-empty string>")`.
[[nodiscard]] bool xa_xao_ae_str1_p(auto f) {
  return (al_is_pair(f) &&
    al_is_pair(al_tail(f)) &&
    al_is_null(al_tail(al_tail(f))) &&
    al_is_str(al_nth(int64_t{1}, f)) &&
    (al_len(al_nth(int64_t{1}, f)) > int64_t{0}));
}

/// True when every element of `xs` is a rep symbol `val`, `i64` or `f64`.
[[nodiscard]] bool xa_xao_ae_reps_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (!(al_is_pair(xs) && al_is_sym(al_head(xs)))) {
    return false;
  } else if (al_truthy([&]() -> AlVal {
    const auto r = al_str(al_head(xs));
    return (al_equal(r, "val") || al_equal(r, "i64") || al_equal(r, "f64"));
  }())) {
    return xa_xao_ae_reps_p(al_tail(xs));
  } else {
    return false;
  }
}

/// True when every element of `xs` is a dropped guard `(I FACT)` with a fixnum `I >= 0`.
[[nodiscard]] bool xa_xao_ae_guards_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (!(al_is_pair(xs) &&
    al_is_pair(al_head(xs)) &&
    al_is_pair(al_tail(al_head(xs))) &&
    al_is_null(al_tail(al_tail(al_head(xs)))))) {
    return false;
  } else if (al_is_int(al_head(al_head(xs))) &&
    (!al_is_f64(al_head(al_head(xs)))) &&
    (al_head(al_head(xs)) >= int64_t{0})) {
    return xa_xao_ae_guards_p(al_tail(xs));
  } else {
    return false;
  }
}

/// True when `s` is 64 lowercase hex digits.
[[nodiscard]] bool xa_xao_ae_hex64_p(auto s) {
  return (al_is_str(s) &&
    (al_len(s) == int64_t{64}) &&
    xa_xao_ae_hex_from_p(al_narrow<std::string>(s), int64_t{0}));
}

/// True when bytes `i..` of `s` are lowercase hex digits.
[[nodiscard]] bool xa_xao_ae_hex_from_p(std::string s, int64_t i) {
  if (i >= al_len(s)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto c = al_at(s, i);
    return (((c >= int64_t{48}) && (c <= int64_t{57})) || ((c >= int64_t{97}) && (c <= int64_t{102})));
  }())) {
    return xa_xao_ae_hex_from_p(s, al_fx_add(i, int64_t{1}));
  } else {
    return false;
  }
}

/// Lowercase hex text of bytes `[i, n)` of the byte string `b`.
[[nodiscard]] std::string xa_xao_ae_hex(std::string b, int64_t i, int64_t n, std::vector<AlVal> acc) {
  if (i >= n) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xa_xao_ae_hex(
      b,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(al_sub("0123456789abcdef", (al_at(b, i) & int64_t{15}), al_fx_add((al_at(b, i) & int64_t{15}), int64_t{1})), al_cons(al_sub("0123456789abcdef", al_shr(al_at(b, i), int64_t{4}), al_fx_add(al_shr(al_at(b, i), int64_t{4}), int64_t{1})), acc))
    );
  }
}

/// Record fields `fs` without the `obj` field, in order.
[[nodiscard]] std::vector<AlVal> xa_xao_ae_no_obj(auto fs, std::vector<AlVal> acc) {
  if (al_is_null(fs)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(fs)) &&
    al_equal(al_string_downcase(al_str(al_head(al_head(fs)))), "obj")) {
    return xa_xao_ae_no_obj(al_tail(fs), acc);
  } else {
    return xa_xao_ae_no_obj(al_tail(fs), al_cons(al_head(fs), acc));
  }
}

/// Alias `__air_w_<h16>_<name>` recomputed from record `f` with the builtin `sha256` over the same canonical text the
/// compiler hashes (xa-xif-abi-entry-h16: the record without its worker symbol and `obj`, provider identity included).
[[nodiscard]] std::string xa_xao_ae_alias(auto f) {
  const auto d = al_sha256(al_format_sexp(al_cons(al_sym("abi-entry"), al_cons(al_nth(int64_t{1}, f), xa_xao_ae_no_obj(al_tail(al_tail(al_tail(f))), {})))));
  return al_cat("__air_w_", al_cat(xa_xao_ae_hex(d, int64_t{0}, int64_t{8}, {}), al_cat("_", al_nth(int64_t{1}, f))));
}

/// Count `(ngpr . nfp)` representations in rep list `rs`.
// local
[[nodiscard]] XalIntpair xa_xao_ae_cnt_reps(auto rs, int64_t ng, int64_t nf) {
  if (al_is_null(rs)) {
    return al_cons(ng, nf);
  } else if (al_equal(al_str(al_head(rs)), "f64")) {
    return xa_xao_ae_cnt_reps(al_tail(rs), ng, al_fx_add(nf, int64_t{1}));
  } else {
    return xa_xao_ae_cnt_reps(al_tail(rs), al_fx_add(ng, int64_t{1}), nf);
  }
}

/// True when `(k, tgt, ps, rs)` satisfies target-aware worker-kind representation consistency.
// local
[[nodiscard]] bool xa_xao_ae_worker_kind_ok_p(std::string k, std::string tgt, auto ps, auto rs) {
  const auto nrs = al_len(rs);
  const auto nps = al_len(ps);
  const auto rc = xa_xao_ae_cnt_reps(rs, int64_t{0}, int64_t{0});
  const auto ng = al_head(rc);
  const auto nf = al_tail(rc);
  const auto win64 = ((al_string_find(tgt, "windows", int64_t{0}) >= int64_t{0}) || al_equal(tgt, "win64"));
  const auto x64 = al_or(
    win64,
    [&]() -> AlVal {
      return ((al_string_find(tgt, "x86_64", int64_t{0}) >= int64_t{0}) ||
        (al_string_find(tgt, "x86-64", int64_t{0}) >= int64_t{0}));
    }
  );
  const auto mv_ok = ((nrs >= int64_t{2}) &&
    (nrs <= int64_t{8}) &&
    ((!al_truthy(x64)) || (ng <= int64_t{4})) &&
    ((!al_truthy(win64)) || (nf <= int64_t{6})));
  const auto v2_ok = ((!al_truthy(win64)) &&
    (nps <= int64_t{32}) &&
    (al_tail(xa_xao_ae_cnt_reps(ps, int64_t{0}, int64_t{0})) > int64_t{0}));
  if (al_equal(k, "raw-f64") || al_equal(k, "raw-f64+unchecked")) {
    return ((nrs == int64_t{1}) &&
      ((al_tail(xa_xao_ae_cnt_reps(ps, int64_t{0}, int64_t{0})) > int64_t{0}) ||
        (nf > int64_t{0})));
  } else if (al_equal(k, "unchecked")) {
    return (nrs == int64_t{1});
  } else if (al_equal(k, "raw-f64-v2") || al_equal(k, "raw-f64-v2+unchecked")) {
    return ((nrs == int64_t{1}) && al_truthy(v2_ok));
  } else if (al_equal(k, "raw-mv") || al_equal(k, "raw-mv+unchecked")) {
    return al_truthy(mv_ok);
  } else if (al_equal(k, "raw-f64-v2+raw-mv") || al_equal(k, "raw-f64-v2+raw-mv+unchecked")) {
    return (al_truthy(mv_ok) && al_truthy(v2_ok));
  } else {
    return false;
  }
}

/// True for a well-formed current `(abi-entry "<name>" "<worker-sym>" FIELD ...)` record: the full schema (each of the
/// nine fields exactly once, ABI 1, non-empty provider, target and opts, a 64-hex `obj`, a known worker kind matching
/// its target and rep lists, dropped guards) and a worker symbol equal to the recomputed alias.
[[nodiscard]] bool xa_xao_abi_entry_form_ok_p(auto f) {
  return (al_is_pair(f) &&
    al_truthy(xal_xif_proper_list_p(f)) &&
    al_is_pair(al_tail(f)) &&
    al_is_pair(al_tail(al_tail(f))) &&
    al_is_str(al_nth(int64_t{1}, f)) &&
    al_is_str(al_nth(int64_t{2}, f)) &&
    (al_len(al_nth(int64_t{1}, f)) > int64_t{0}) &&
    al_truthy([&]() -> AlVal {
      const auto fs = al_tail(al_tail(al_tail(f)));
      const auto ab = xa_xao_ae_field(fs, "abi");
      const auto ob = xa_xao_ae_field(fs, "obj");
      const auto tg = xa_xao_ae_field(fs, "target");
      const auto wk = xa_xao_ae_field(fs, "worker-kind");
      const auto pf = xa_xao_ae_field(fs, "params");
      const auto rf = xa_xao_ae_field(fs, "rets");
      const auto ps = al_if(al_is_pair(pf), [&]() { return al_tail(pf); }, [&]() { return nullptr; });
      const auto rs = al_if(al_is_pair(rf), [&]() { return al_tail(rf); }, [&]() { return nullptr; });
      const auto k = al_if((al_is_pair(wk) && al_is_pair(al_tail(wk)) && al_is_sym(al_nth(int64_t{1}, wk))), [&]() { return al_str(al_nth(int64_t{1}, wk)); }, [&]() { return ""; });
      return (xa_xao_ae_fields_ok_p(fs, AlMap{}) &&
        al_is_pair(ab) &&
        al_is_pair(al_tail(ab)) &&
        al_equal(al_nth(int64_t{1}, ab), int64_t{1}) &&
        al_is_null(al_tail(al_tail(ab))) &&
        xa_xao_ae_str1_p(xa_xao_ae_field(fs, "provider")) &&
        xa_xao_ae_str1_p(tg) &&
        xa_xao_ae_str1_p(xa_xao_ae_field(fs, "opts")) &&
        xa_xao_ae_str1_p(ob) &&
        xa_xao_ae_hex64_p(al_nth(int64_t{1}, ob)) &&
        xa_xao_ae_reps_p(ps) &&
        xa_xao_ae_reps_p(rs) &&
        al_is_null(al_tail(al_tail(wk))) &&
        xa_xao_ae_worker_kind_ok_p(k, al_nth(int64_t{1}, tg), ps, rs) &&
        xa_xao_ae_guards_p(al_tail(xa_xao_ae_field(fs, "dropped-guards"))) &&
        al_equal(al_nth(int64_t{2}, f), xa_xao_ae_alias(f)));
    }()));
}

/// Vet the `abi-entry` records of one XIF1 interface text before it is parsed.
[[nodiscard]] bool xa_xao_abi_entry_check(std::string text) {
  return xa_xao_abi_entry_check_at(text, int64_t{0});
}

/// `(vec owners err)` after recording every `__air_w_*` definition of the packed `[u32 off, u32 slen, sym]*` table
/// `bin` of object `oi` in `owners`; `err` names any duplicate definition (same or foreign object), else nil.
[[nodiscard]] std::vector<AlVal> xa_xao_abi_entry_owners_bin(std::string bin, int64_t pos, int64_t n, int64_t oi, XalIntmap owners) {
  if (pos >= n) {
    return std::vector<AlVal>{owners, nullptr};
  } else {
    const auto slen = xal_read_u32_at(bin, al_fx_add(pos, int64_t{4}));
    const auto s0 = al_fx_add(pos, int64_t{8});
    const auto sym = xal_read_slice_at(bin, s0, slen, "def sym");
    const auto w_p = al_string_eq_at(sym, int64_t{0}, "__air_w_");
    const auto prev = al_if(al_truthy(w_p), [&]() { return al_get(owners, sym); }, [&]() { return nullptr; });
    if (!al_truthy(w_p)) {
      return xa_xao_abi_entry_owners_bin(bin, al_fx_add(s0, slen), n, oi, owners);
    } else if (!al_is_null(prev)) {
      return std::vector<AlVal>{
        owners,
        al_cat("Link error: guard-eliding worker alias ", sym, " is defined twice or by a foreign object"),
      };
    } else {
      return xa_xao_abi_entry_owners_bin(bin, al_fx_add(s0, slen), n, oi, al_put(owners, sym, oi));
    }
  }
}

/// `(vec owners err)` over the global text and deferred closure definition tables of every non-runtime object of
/// `iobjs`, pinning each worker alias to its one defining object (including objects lacking a local prefix).
[[nodiscard]] std::vector<AlVal> xa_xao_abi_entry_owners(std::vector<XalIdxobjpair> iobjs, XalIntmap owners) {
  if (al_list_empty(iobjs)) {
    return std::vector<AlVal>{owners, nullptr};
  } else {
    const auto oi = al_head(al_head(iobjs));
    const auto obj = al_tail(al_head(iobjs));
    if (al_truthy(al_at_c<2>(obj))) {
      return xa_xao_abi_entry_owners(al_tail(iobjs), owners);
    } else {
      const auto r1 = xa_xao_abi_entry_owners_bin(
        al_at_c<7>(obj),
        int64_t{0},
        al_len(al_at_c<7>(obj)),
        oi,
        owners
      );
      const auto r2 = [&]() -> AlVal {
        if (al_truthy(al_at_c<1>(r1))) {
          return r1;
        } else {
          return xa_xao_abi_entry_owners_bin(
            al_at_c<15>(obj),
            int64_t{0},
            al_len(al_at_c<15>(obj)),
            oi,
            al_at_c<0>(r1)
          );
        }
      }();
      if (al_truthy(al_at_c<1>(r2))) {
        return r2;
      } else {
        return xa_xao_abi_entry_owners(al_tail(iobjs), al_at_c<0>(r2));
      }
    }
  }
}

/// First diagnostic (plus updated layout cache) for a relocation of object `obj` (`oi`) against a worker alias.
[[nodiscard]] std::tuple<AlVal, std::unordered_map<int64_t, std::vector<AlVal>>> xa_xao_abi_entry_obj_rels(std::string rbin, int64_t pos, int64_t n, int64_t oi, std::vector<AlVal> obj, std::vector<AlVal> ctx, std::unordered_map<int64_t, std::vector<AlVal>> lcache) {
  if (pos >= n) {
    return std::make_tuple(nullptr, lcache);
  } else {
    const auto [sym, npos] = xal_read_str_at(rbin, pos);
    if (al_string_eq_at(sym, int64_t{0}, "__air_w_")) {
      const auto [err, lc1] = xa_xao_ae_rel_diag_cached(sym, oi, obj, ctx, lcache);
      if (al_truthy(err)) {
        return std::make_tuple(err, lc1);
      } else {
        return xa_xao_abi_entry_obj_rels(rbin, npos, n, oi, obj, ctx, lc1);
      }
    } else {
      return xa_xao_abi_entry_obj_rels(rbin, npos, n, oi, obj, ctx, lcache);
    }
  }
}

/// First relocation diagnostic over the final packed relocation tables of the objects `xs` (fresh or decoded), or nil.
[[nodiscard]] AlVal xa_xao_abi_entry_rels_loop(std::vector<XalIdxobjpair> xs, std::vector<AlVal> ctx, std::unordered_map<int64_t, std::vector<AlVal>> lcache) {
  if (al_list_empty(xs)) {
    return nullptr;
  } else {
    const auto oi = al_head(al_head(xs));
    const auto obj = al_tail(al_head(xs));
    const auto [err, lc1] = xa_xao_abi_entry_obj_rels(
      al_at_c<13>(obj),
      int64_t{0},
      al_len(al_at_c<13>(obj)),
      oi,
      obj,
      ctx,
      lcache
    );
    if (al_truthy(err)) {
      return err;
    } else {
      return xa_xao_abi_entry_rels_loop(al_tail(xs), ctx, lc1);
    }
  }
}

/// Full `abi-entry` link check over every linked object `iobjs` for the target `is-a64`: pin each worker alias to one
/// defining object, then check every relocation against one; returns the first diagnostic or nil.
[[nodiscard]] AlVal xa_xao_abi_entry_verify_links(std::vector<XalIdxobjpair> iobjs, bool is_a64) {
  const auto ow = xa_xao_abi_entry_owners(iobjs, AlMap{});
  if (al_truthy(al_at_c<1>(ow))) {
    return al_at_c<1>(ow);
  } else {
    return xa_xao_abi_entry_rels_loop(iobjs, std::vector<AlVal>{iobjs, is_a64, al_at_c<0>(ow)}, {});
  }
}

