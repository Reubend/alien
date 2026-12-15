// [Alien pure view (cpp) | 146 fns, 0 structs | 0 effectful]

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
template <typename C, typename D> inline auto al_list_head_or(const C& xs, const D& d) {
  using DC = std::decay_t<C>;
  if constexpr (requires { xs.front(); xs.empty(); } && !std::is_same_v<DC, std::string>) {
    using E = typename DC::value_type;
    return xs.empty() ? static_cast<E>(d) : xs.front();
  } else { (void)xs; return AlVal(d); }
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
inline AlVal al_apply(const AlVal&, const AlVal&) { return {}; }
inline void al_assert(bool ok, const char* kind) { if (!ok) throw std::runtime_error(kind); }
template <typename F> inline AlVal al_future(F&& fn) { return fn(); }
inline AlVal al_values() { return {}; }
template <typename First, typename... Rest> inline std::decay_t<First> al_values(First&& first, Rest&&...) { return std::forward<First>(first); }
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
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }

[[nodiscard]] AlVal xar_erl_render_type(auto ty0, auto env, auto stbl, auto tpset);
[[nodiscard]] AlVal xar_erl_add_seen_list(auto xs, auto m);
[[nodiscard]] AlVal xar_erl_render_quote(auto q, auto kw);
[[nodiscard]] std::tuple<AlVal, AlVal> xar_erl_render_qq_depth(auto q, auto env, auto stbl, auto depth);
[[nodiscard]] AlVal xar_erl_all_static_bool_p(auto xs, auto env);
[[nodiscard]] AlVal xar_erl_guard_safe_in_p(auto expr, auto env, auto bool_ctx);
[[nodiscard]] std::tuple<AlVal, AlVal> xar_erl_cond(auto expr, auto env, auto stbl);
[[nodiscard]] std::tuple<AlVal, AlVal> xar_erl_guard_expr(auto expr, auto env, auto stbl);
[[nodiscard]] AlVal xar_erl_pat_expand_list_alts(auto alts, auto rem, auto acc, auto out);
[[nodiscard]] AlVal xar_erl_expand_or_pat(auto pat);
[[nodiscard]] AlVal xar_erl_prepend_head(auto hd, auto arg_lists, auto acc);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_erl_render_pat(auto pat, auto env, auto stbl, auto is_adt, auto pvars);
[[nodiscard]] std::tuple<AlVal, AlVal> xar_erl_render_match_on_var(auto vnm, auto clauses, auto env, auto stbl, auto is_adt, auto lvl);
[[nodiscard]] std::tuple<AlVal, AlVal> xar_erl_expr(auto expr, auto env, auto stbl, auto in_seq, auto lvl);
[[nodiscard]] AlVal xar_erl_render_numeric_call(std::string hn, auto args, int64_t n, auto env, auto stbl, int64_t lvl, auto kw, auto u);
[[nodiscard]] AlVal xar_erl_render_collection_call(std::string hn, auto args, int64_t n, auto env, auto stbl, int64_t lvl, auto kw, auto u);
[[nodiscard]] AlVal xar_erl_call_expr(auto expr, auto env, auto stbl, auto in_seq, auto lvl);

/// Erlang reserved keywords (OTP 27+, including maybe/else)
[[nodiscard]] AlMap xar_erl_kw() {
  return xar_list_to_set(
    al_list(
      "after",
      "and",
      "andalso",
      "band",
      "begin",
      "bnot",
      "bor",
      "bsl",
      "bsr",
      "bxor",
      "case",
      "catch",
      "cond",
      "div",
      "end",
      "fun",
      "if",
      "let",
      "not",
      "of",
      "or",
      "orelse",
      "receive",
      "rem",
      "try",
      "when",
      "xor",
      "maybe",
      "else"
    )
  );
}

/// Auto-imported Erlang BIFs that user-defined top-level functions must not shadow
[[nodiscard]] AlVal xar_erl_bifs() {
  return xar_list_to_set(
    al_list(
      "abs",
      "apply",
      "atom_to_binary",
      "atom_to_list",
      "binary_part",
      "binary_to_atom",
      "binary_to_existing_atom",
      "binary_to_float",
      "binary_to_integer",
      "binary_to_list",
      "binary_to_term",
      "bit_size",
      "bitstring_to_list",
      "byte_size",
      "ceil",
      "date",
      "demonitor",
      "element",
      "erase",
      "error",
      "exit",
      "float",
      "float_to_binary",
      "float_to_list",
      "floor",
      "garbage_collect",
      "get",
      "get_keys",
      "group_leader",
      "halt",
      "hd",
      "integer_to_binary",
      "integer_to_list",
      "iolist_size",
      "iolist_to_binary",
      "is_alive",
      "is_atom",
      "is_binary",
      "is_bitstring",
      "is_boolean",
      "is_float",
      "is_function",
      "is_integer",
      "is_list",
      "is_map",
      "is_map_key",
      "is_number",
      "is_pid",
      "is_port",
      "is_process_alive",
      "is_record",
      "is_reference",
      "is_tuple",
      "length",
      "link",
      "list_to_atom",
      "list_to_binary",
      "list_to_bitstring",
      "list_to_existing_atom",
      "list_to_float",
      "list_to_integer",
      "list_to_pid",
      "list_to_port",
      "list_to_ref",
      "list_to_tuple",
      "make_ref",
      "map_get",
      "map_size",
      "max",
      "min",
      "monitor",
      "monitor_node",
      "node",
      "nodes",
      "now",
      "open_port",
      "pid_to_list",
      "port_close",
      "port_command",
      "port_connect",
      "port_control",
      "pre_loaded",
      "process_flag",
      "process_info",
      "processes",
      "purge_module",
      "put",
      "register",
      "registered",
      "round",
      "self",
      "setelement",
      "size",
      "spawn",
      "spawn_link",
      "spawn_monitor",
      "spawn_opt",
      "split_binary",
      "statistics",
      "term_to_binary",
      "throw",
      "time",
      "tl",
      "trunc",
      "tuple_size",
      "tuple_to_list",
      "unlink",
      "unregister",
      "whereis"
    )
  );
}

/// Reserved helper names emitted by this renderer
[[nodiscard]] AlVal xar_erl_helper_names() {
  return al_list(
    "al_truthy",
    "al_assert",
    "al_div",
    "al_mod",
    "al_wrap",
    "al_equal",
    "al_eq",
    "al_vec",
    "al_at",
    "al_map_get_or",
    "al_map_fold",
    "al_vec_get_or",
    "al_list_head_or",
    "al_try_parse_lisp",
    "al_put",
    "al_len",
    "al_sub",
    "al_nth",
    "al_cons",
    "al_car",
    "al_cdr",
    "al_str",
    "al_int",
    "al_f64",
    "al_f64_trunc",
    "al_sym",
    "al_vec_sum",
    "al_apply",
    "al_future",
    "al_force",
    "al_try",
    "al_while",
    "al_pairp",
    "al_null",
    "al_vecp",
    "al_futurep",
    "al_toplevel"
  );
}

/// Check whether an ASCII byte is a lowercase letter `a`..`z` for Erlang atom/variable classification.
[[nodiscard]] AlVal xar_erl_is_lower(auto cc) {
  return ((cc >= int64_t{97}) && (cc <= int64_t{122}));
}

/// Check whether an ASCII byte is an uppercase letter `A`..`Z` for Erlang variable classification.
[[nodiscard]] AlVal xar_erl_is_upper(auto cc) {
  return ((cc >= int64_t{65}) && (cc <= int64_t{90}));
}

/// Check whether an ASCII byte is an ASCII digit `0`..`9`.
[[nodiscard]] AlVal xar_erl_is_digit(auto cc) {
  return ((cc >= int64_t{48}) && (cc <= int64_t{57}));
}

/// Lowercase an ASCII uppercase byte and return it as a 1-byte string for Erlang atom sanitization.
[[nodiscard]] AlVal xar_erl_low_cc(auto cc) {
  if (al_truthy(xar_erl_is_upper(cc))) {
    return al_bytes_byte(al_fx_add(cc, int64_t{32}));
  } else {
    return al_bytes_byte(cc);
  }
}

/// Format a byte as an Erlang `\x{NN}` escape for control characters or non-UTF-8 raw bytes.
[[nodiscard]] AlVal xar_erl_hex_esc(auto cc) {
  return al_cat("\\x{", xar_hex_nibble((al_shr(cc, int64_t{4}) & int64_t{15})), xar_hex_nibble((cc & int64_t{15})), "}");
}

/// Valid Erlang string / single-quoted atom escaper (handles UTF-8 and raw bytes)
[[nodiscard]] AlVal xar_erl_escape_quoted_loop(auto s, auto i, auto n, auto qcc, auto seg, auto acc) {
  if (i >= n) {
    const auto acc2 = xar_cge_flush(s, seg, i, acc);
    const auto qstr = al_bytes_byte(qcc);
    return al_bytes_concat(al_cons(qstr, al_reverse(al_cons(qstr, acc2))));
  } else {
    const auto cc = al_at(s, i);
    if ((cc == qcc) || (cc == int64_t{92}) || (cc < int64_t{32}) || (cc == int64_t{127})) {
      const auto acc2 = xar_cge_flush(s, seg, i, acc);
      const auto rep = [&]() -> AlVal {
        if (cc == int64_t{10}) {
          return "\\n";
        } else if (cc == int64_t{13}) {
          return "\\r";
        } else if (cc == int64_t{9}) {
          return "\\t";
        } else if (cc == int64_t{92}) {
          return "\\\\";
        } else if (cc == int64_t{34}) {
          return "\\\"";
        } else if (cc == int64_t{39}) {
          return "\\'";
        } else {
          return xar_erl_hex_esc(cc);
        }
      }();
      return xar_erl_escape_quoted_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        qcc,
        al_fx_add(i, int64_t{1}),
        al_cons(rep, acc2)
      );
    } else if (cc >= int64_t{128}) {
      const auto k = xar_utf8_seq_len(s, i, n);
      if (k > int64_t{0}) {
        return xar_erl_escape_quoted_loop(s, al_fx_add(i, k), n, qcc, seg, acc);
      } else {
        return xar_erl_escape_quoted_loop(
          s,
          al_fx_add(i, int64_t{1}),
          n,
          qcc,
          al_fx_add(i, int64_t{1}),
          al_cons(xar_erl_hex_esc(cc), xar_cge_flush(s, seg, i, acc))
        );
      }
    } else {
      return xar_erl_escape_quoted_loop(s, al_fx_add(i, int64_t{1}), n, qcc, seg, acc);
    }
  }
}

/// Wrap a byte string as a double-quoted Erlang string literal with lossless UTF-8 and raw-byte escaping.
[[nodiscard]] AlVal xar_erl_escape_str(auto s) {
  return xar_erl_escape_quoted_loop(s, int64_t{0}, al_len(s), int64_t{34}, int64_t{0}, nullptr);
}

/// Wrap a raw symbol string as a single-quoted Erlang atom literal with lossless escaping.
[[nodiscard]] AlVal xar_erl_escape_atom_q(auto s) {
  return xar_erl_escape_quoted_loop(s, int64_t{0}, al_len(s), int64_t{39}, int64_t{0}, nullptr);
}

/// Check if raw string is a valid bare unquoted Erlang atom
[[nodiscard]] AlVal xar_erl_bare_atom_chars_p(auto s, auto i, auto n) {
  if (i >= n) {
    return true;
  } else {
    const auto cc = al_at(s, i);
    if (al_truthy(xar_erl_is_lower(cc)) || al_truthy(xar_erl_is_digit(cc)) || (cc == int64_t{95})) {
      return xar_erl_bare_atom_chars_p(s, al_fx_add(i, int64_t{1}), n);
    } else {
      return nullptr;
    }
  }
}

/// Check whether a raw string is a valid unquoted Erlang atom that does not collide with Erlang keywords.
[[nodiscard]] AlVal xar_erl_bare_atom_p(auto s, auto kw) {
  const auto n = al_len(s);
  return al_and(
    (n > int64_t{0}),
    [&]() -> AlVal {
      return al_and(
        xar_erl_is_lower(al_at_c<0>(s)),
        [&]() -> AlVal {
          return al_and(
            xar_erl_bare_atom_chars_p(s, int64_t{1}, n),
            [&]() -> AlVal {
              return (!(al_has(kw, s)));
            }
          );
        }
      );
    }
  );
}

/// Compute a deterministic 32-bit FNV-1a hash of byte string `s` using 61-bit fixnum arithmetic.
[[nodiscard]] AlVal xar_fnv1a_loop(auto s, auto i, auto n, auto h) {
  if (i >= n) {
    return h;
  } else {
    return xar_fnv1a_loop(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      (al_fx_mul((h ^ al_at(s, i)), int64_t{16777619}) & int64_t{4294967295LL})
    );
  }
}

/// Format a 32-bit FNV-1a hash as 8 lowercase hexadecimal digits for deterministic long-atom suffixes.
[[nodiscard]] AlVal xar_hash_hex8(auto s) {
  const auto h = xar_fnv1a_loop(s, int64_t{0}, al_len(s), int64_t{2166136261LL});
  return al_cat(xar_hex_nibble((al_shr(h, int64_t{28}) & int64_t{15})), xar_hex_nibble((al_shr(h, int64_t{24}) & int64_t{15})), xar_hex_nibble((al_shr(h, int64_t{20}) & int64_t{15})), xar_hex_nibble((al_shr(h, int64_t{16}) & int64_t{15})), xar_hex_nibble((al_shr(h, int64_t{12}) & int64_t{15})), xar_hex_nibble((al_shr(h, int64_t{8}) & int64_t{15})), xar_hex_nibble((al_shr(h, int64_t{4}) & int64_t{15})), xar_hex_nibble((h & int64_t{15})));
}

/// Measure the BEAM UTF-8 byte length of an escaped Erlang atom (valid UTF-8 sequences keep their
/// byte length; ill-formed bytes `>= 128` escape to `\x{XX}` which occupies 2 UTF-8 bytes in BEAM).
[[nodiscard]] AlVal xar_erl_atom_utf8_len(auto s, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto cc = al_at(s, i);
    if (cc < int64_t{128}) {
      return xar_erl_atom_utf8_len(s, al_fx_add(i, int64_t{1}), n, al_fx_add(acc, int64_t{1}));
    } else {
      const auto k = xar_utf8_seq_len(s, i, n);
      if (k > int64_t{0}) {
        return xar_erl_atom_utf8_len(s, al_fx_add(i, k), n, al_fx_add(acc, k));
      } else {
        return xar_erl_atom_utf8_len(s, al_fx_add(i, int64_t{1}), n, al_fx_add(acc, int64_t{2}));
      }
    }
  }
}

/// Find the largest raw byte prefix offset of `s` whose BEAM UTF-8 atom length does not exceed `lim`,
/// never splitting a valid multi-byte UTF-8 sequence.
[[nodiscard]] AlVal xar_erl_atom_utf8_cut(auto s, auto i, auto n, auto lim, auto acc) {
  if (i >= n) {
    return i;
  } else {
    const auto cc = al_at(s, i);
    if (cc < int64_t{128}) {
      if (al_fx_add(acc, int64_t{1}) > lim) {
        return i;
      } else {
        return xar_erl_atom_utf8_cut(s, al_fx_add(i, int64_t{1}), n, lim, al_fx_add(acc, int64_t{1}));
      }
    } else {
      const auto k = xar_utf8_seq_len(s, i, n);
      if (k > int64_t{0}) {
        if (al_fx_add(acc, k) > lim) {
          return i;
        } else {
          return xar_erl_atom_utf8_cut(s, al_fx_add(i, k), n, lim, al_fx_add(acc, k));
        }
      } else if (al_fx_add(acc, int64_t{2}) > lim) {
        return i;
      } else {
        return xar_erl_atom_utf8_cut(s, al_fx_add(i, int64_t{1}), n, lim, al_fx_add(acc, int64_t{2}));
      }
    }
  }
}

/// Cap an Erlang atom or identifier string to `max-len` BEAM UTF-8 bytes (below BEAM's 255-byte hard
/// limit) by keeping a sequence-safe prefix plus a deterministic `_h<8hex>` suffix.
[[nodiscard]] AlVal xar_erl_cap_atom(auto s, auto max_len) {
  const auto n = al_len(s);
  if (xar_erl_atom_utf8_len(s, int64_t{0}, n, int64_t{0}) <= max_len) {
    return s;
  } else {
    const auto cut = xar_erl_atom_utf8_cut(s, int64_t{0}, n, al_fx_sub(max_len, int64_t{10}), int64_t{0});
    return al_cat(al_sub(s, int64_t{0}, cut), "_h", xar_hash_hex8(s));
  }
}

/// Render an Alien symbol as a bare Erlang atom when valid, or a single-quoted Erlang atom otherwise,
/// capping BEAM UTF-8 atom length safely below BEAM's 255-byte limit.
[[nodiscard]] AlVal xar_erl_atom_lit(auto raw, auto kw) {
  const auto r = xar_erl_cap_atom(xar_t18_erl_symbol_spelling(raw), int64_t{240});
  if (al_truthy(xar_erl_bare_atom_p(r, kw))) {
    return r;
  } else {
    return xar_erl_escape_atom_q(r);
  }
}

/// Sanitize raw Alien identifier to lowercase unquoted Erlang atom base
[[nodiscard]] AlVal xar_erl_san_atom_loop(auto s, auto i, auto n, auto acc) {
  if (i >= n) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto cc = al_at(s, i);
    if ((cc == int64_t{45}) &&
      (al_fx_add(i, int64_t{1}) < n) &&
      (al_at(s, al_fx_add(i, int64_t{1})) == int64_t{62})) {
      return xar_erl_san_atom_loop(s, al_fx_add(i, int64_t{2}), n, al_cons("_to_", acc));
    } else if (cc == int64_t{45}) {
      return xar_erl_san_atom_loop(s, al_fx_add(i, int64_t{1}), n, al_cons("_", acc));
    } else if (al_truthy(xar_erl_is_lower(cc)) || al_truthy(xar_erl_is_digit(cc)) || (cc == int64_t{95})) {
      return xar_erl_san_atom_loop(s, al_fx_add(i, int64_t{1}), n, al_cons(al_bytes_byte(cc), acc));
    } else if (al_truthy(xar_erl_is_upper(cc))) {
      return xar_erl_san_atom_loop(s, al_fx_add(i, int64_t{1}), n, al_cons(xar_erl_low_cc(cc), acc));
    } else {
      const auto tok = xar_san_special(cc, nullptr, (!al_is_null(acc)));
      return xar_erl_san_atom_loop(s, al_fx_add(i, int64_t{1}), n, al_cons(tok, acc));
    }
  }
}

/// Ensure a sanitized Erlang atom starts with a lowercase letter (prefixing `a_`), stays safely below
/// BEAM's 255-char atom cap, and avoids Erlang keywords by appending `_`.
[[nodiscard]] AlVal xar_erl_fix_atom_head(auto s, auto kw) {
  const auto s1 = al_if((al_len(s) == int64_t{0}), [&]() { return "a_sym"; }, [&]() { return s; });
  const auto c0 = al_at_c<0>(s1);
  const auto s2 = al_if(al_truthy(xar_erl_is_lower(c0)), [&]() { return s1; }, [&]() { return al_cat("a_", s1); });
  const auto s3 = xar_erl_cap_atom(s2, int64_t{220});
  if (al_has(kw, s3)) {
    return al_cat(s3, "_");
  } else {
    return s3;
  }
}

/// Compute the base lowercase unquoted Erlang atom name for an Alien identifier, mapping `_` to `a_wild`.
[[nodiscard]] AlVal xar_erl_san_atom_base(auto raw, auto kw) {
  if (al_equal(raw, "_")) {
    return "a_wild";
  } else {
    return xar_erl_fix_atom_head(xar_erl_san_atom_loop(raw, int64_t{0}, al_len(raw), nullptr), kw);
  }
}

/// Sanitize and `_`-join dot-separated module path segments into a single lowercase Erlang atom.
[[nodiscard]] AlVal xar_erl_mod_segs_loop(auto segs, auto kw, auto acc) {
  if (al_is_null(segs)) {
    return xar_erl_fix_atom_head(al_string_join(al_reverse(acc), "_"), kw);
  } else {
    return xar_erl_mod_segs_loop(
      al_tail(segs),
      kw,
      al_cons(xar_erl_san_atom_base(al_head(segs), kw), acc)
    );
  }
}

/// Convert a dotted Alien module name into a valid unquoted Erlang module atom.
[[nodiscard]] AlVal xar_erl_mod_atom(auto mraw, auto kw) {
  const auto segs = xar_split_dot_loop(mraw, int64_t{0}, al_len(mraw), int64_t{0}, nullptr);
  return xar_erl_mod_segs_loop(segs, kw, nullptr);
}

/// Precompute base Erlang atom identifiers and a raw-to-base map in one pass so collision assignment avoids re-sanitizing symbols.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_erl_mangle_bases_and_map(auto names, auto kw, auto bases, auto bmap) {
  if (al_is_null(names)) {
    return std::make_tuple(bases, bmap);
  } else {
    const auto raw = al_head(names);
    const auto b = xar_erl_san_atom_base(raw, kw);
    return xar_erl_mangle_bases_and_map(
      al_tail(names),
      kw,
      al_put(bases, b, true),
      al_put(bmap, raw, b)
    );
  }
}

/// Assign unique Erlang atom identifiers across all symbols while populating the `scache` memo table.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_erl_mangle_assign2(auto names, auto kw, auto bases, auto bmap, auto taken, auto ov, auto scache, auto udefs) {
  if (al_is_null(names)) {
    return std::make_tuple(taken, ov, scache);
  } else {
    const auto raw = al_head(names);
    const auto b = al_get(bmap, raw);
    const auto hit = al_get(taken, b);
    const auto bif_ok = (al_equal(hit, al_sym("bif")) && al_is_null(al_get(udefs, raw)));
    if (al_equal(raw, "_") || al_is_null(hit) || al_truthy(bif_ok)) {
      return xar_erl_mangle_assign2(
        al_tail(names),
        kw,
        bases,
        bmap,
        al_put(taken, b, raw),
        ov,
        al_put(scache, raw, b),
        udefs
      );
    } else {
      const auto cand = xar_mangle_fresh(b, int64_t{2}, taken, bases);
      return xar_erl_mangle_assign2(
        al_tail(names),
        kw,
        bases,
        bmap,
        al_put(taken, cand, raw),
        al_put(ov, al_cat("mg: ", raw), cand),
        al_put(scache, raw, cand),
        udefs
      );
    }
  }
}

/// Seed the Erlang mangling table with auto-imported BIF names marked `'bif` so only user-defined functions of the same name get suffixed.
[[nodiscard]] AlVal xar_erl_mark_bifs(auto ks, auto taken) {
  if (al_is_null(ks)) {
    return taken;
  } else {
    return xar_erl_mark_bifs(al_tail(ks), al_put(taken, al_head(ks), al_sym("bif")));
  }
}

/// Collect user-defined function, macro, and `defvar` names across top-level and module forms to protect Erlang BIFs and helpers.
[[nodiscard]] AlVal xar_erl_collect_all_udefs(auto stk, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto f = al_head(stk);
    const auto rest = al_tail(stk);
    if (!(al_is_pair(f) && al_is_sym(al_head(f)))) {
      return xar_erl_collect_all_udefs(rest, acc);
    } else if ((al_eq(al_head(f), al_sym("def")) ||
        al_eq(al_head(f), al_sym("defun")) ||
        al_eq(al_head(f), al_sym("def-")) ||
        al_eq(al_head(f), al_sym("defun-local"))) &&
      al_is_pair(al_tail(f)) &&
      al_truthy(xar_fn_hdr_p(al_head(al_tail(f))))) {
      const auto [_fsym, fraw, _tps] = xar_split_fn_hdr(al_head(al_tail(f)));
      return xar_erl_collect_all_udefs(rest, al_put(acc, fraw, true));
    } else if ((al_eq(al_head(f), al_sym("defmacro")) || al_eq(al_head(f), al_sym("defvar"))) &&
      al_is_pair(al_tail(f)) &&
      al_is_sym(al_head(al_tail(f)))) {
      return xar_erl_collect_all_udefs(rest, al_put(acc, al_str(al_head(al_tail(f))), true));
    } else if (al_eq(al_head(f), al_sym("module")) && al_is_pair(al_tail(f))) {
      return xar_erl_collect_all_udefs(xar_append_fast(al_tail(al_tail(f)), rest), acc);
    } else {
      return xar_erl_collect_all_udefs(rest, acc);
    }
  }
}

/// Build the per-program Erlang keyword, `scache`, and injective atom mangling map preventing symbol, BIF, and `al_*` helper collisions.
[[nodiscard]] AlVal xar_erl_build_mangle(auto forms, auto stbl) {
  const auto kw00 = al_put(xar_erl_kw(), "qm-on", true);
  const auto kw0 = xar_top_slash_marks(stbl, xar_merge_map(kw00, xar_qual_mods_loop(forms, AlMap{})));
  const auto names = xar_collect_syms(forms, nullptr, AlMap{}, nullptr);
  const auto udefs = xar_erl_collect_all_udefs(forms, AlMap{});
  const auto bifs = xar_erl_bifs();
  const auto taken0 = xar_erl_mark_bifs(al_map_keys(bifs), xar_list_to_set(xar_erl_helper_names()));
  const auto [bases, bmap] = xar_erl_mangle_bases_and_map(names, kw0, AlMap{}, AlMap{});
  const auto [taken, ov, scache] = xar_erl_mangle_assign2(names, kw0, bases, bmap, taken0, AlMap{}, AlMap{}, udefs);
  return al_put(xar_mangle_marks(al_map_keys(taken), xar_merge_map(kw0, ov)), al_sym("scache"), scache);
}

/// Look up the injective mangled Erlang atom via `scache` fast path, `mg:` override, or base atom sanitization.
[[nodiscard]] AlVal xar_erl_atom_ident(auto raw, auto kw) {
  const auto sc = al_get(kw, al_sym("scache"));
  const auto shit = al_if(al_is_null(sc), [&]() { return nullptr; }, [&]() { return al_get(sc, raw); });
  if (!al_is_null(shit)) {
    return shit;
  } else {
    const auto hit = al_get(kw, al_cat("mg: ", raw));
    if (!al_is_null(hit)) {
      return hit;
    } else {
      return xar_erl_san_atom_base(raw, kw);
    }
  }
}

/// Sanitize Alien variable name to valid Erlang variable ([A-Z_][A-Za-z0-9_]*)
[[nodiscard]] AlVal xar_erl_var_loop(auto s, auto i, auto n, auto cap_next, auto acc) {
  if (i >= n) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto cc = al_at(s, i);
    if ((cc == int64_t{45}) &&
      (al_fx_add(i, int64_t{1}) < n) &&
      (al_at(s, al_fx_add(i, int64_t{1})) == int64_t{62})) {
      return xar_erl_var_loop(s, al_fx_add(i, int64_t{2}), n, true, al_cons("To", acc));
    } else if ((cc == int64_t{45}) || (cc == int64_t{95})) {
      return xar_erl_var_loop(s, al_fx_add(i, int64_t{1}), n, true, acc);
    } else if (al_truthy(xar_erl_is_lower(cc)) ||
      al_truthy(xar_erl_is_upper(cc)) ||
      al_truthy(xar_erl_is_digit(cc))) {
      const auto ch = al_if((al_truthy(cap_next) && al_truthy(xar_erl_is_lower(cc))), [&]() { return xar_cap_cc(cc); }, [&]() { return al_bytes_byte(cc); });
      return xar_erl_var_loop(s, al_fx_add(i, int64_t{1}), n, nullptr, al_cons(ch, acc));
    } else {
      const auto tok = xar_san_special(cc, true, (!al_is_null(acc)));
      return xar_erl_var_loop(s, al_fx_add(i, int64_t{1}), n, true, al_cons(tok, acc));
    }
  }
}

/// Convert an Alien variable name into a valid Erlang variable base matching `[A-Z_][A-Za-z0-9_]*`,
/// capping length safely below BEAM's 255-char limit.
[[nodiscard]] AlVal xar_erl_var_base(auto raw) {
  const auto res = [&]() -> AlVal {
    if (al_equal(raw, "_")) {
      return "_";
    } else if (al_len(raw) == int64_t{0}) {
      return "V";
    } else if (al_at_c<0>(raw) == int64_t{95}) {
      const auto rest = xar_erl_var_loop(raw, int64_t{1}, al_len(raw), true, nullptr);
      if (al_len(rest) == int64_t{0}) {
        return "_V";
      } else {
        return al_cat("_", rest);
      }
    } else {
      const auto b = xar_erl_var_loop(raw, int64_t{0}, al_len(raw), true, nullptr);
      if (al_len(b) == int64_t{0}) {
        return "V";
      } else if (al_truthy(xar_erl_is_upper(al_at_c<0>(b)))) {
        return b;
      } else if (al_truthy(xar_erl_is_lower(al_at_c<0>(b)))) {
        return al_cat(xar_cap_cc(al_at_c<0>(b)), al_sub(b, int64_t{1}, al_len(b)));
      } else {
        return al_cat("V", b);
      }
    }
  }();
  if (al_len(res) > int64_t{220}) {
    return xar_erl_cap_atom(res, int64_t{220});
  } else {
    return res;
  }
}

/// Erlang env: (vec rmap used kw curmod aliases unqual funs vars)
[[nodiscard]] AlVal xar_erl_env_make(auto rmap, auto used, auto kw, auto curmod, auto aliases, auto unqual, auto funs, auto vars) {
  return std::vector<AlVal>{rmap, used, kw, curmod, aliases, unqual, funs, vars};
}

/// Read the local variable rename map slot from an Erlang renderer environment vector.
[[nodiscard]] AlVal xar_erl_env_rmap(auto e) {
  return al_at_c<0>(e);
}

/// Read the set of already-allocated Erlang variable names from an Erlang environment vector.
[[nodiscard]] AlVal xar_erl_env_used(auto e) {
  return al_at_c<1>(e);
}

/// Read the keyword and injective mangling map slot from an Erlang environment vector.
[[nodiscard]] AlVal xar_erl_env_kw(auto e) {
  return al_at_c<2>(e);
}

/// Read the enclosing lowercase module name (or nil at top level) from an Erlang environment vector.
[[nodiscard]] AlVal xar_erl_env_curmod(auto e) {
  return al_at_c<3>(e);
}

/// Read the imported module alias map slot from an Erlang environment vector.
[[nodiscard]] AlVal xar_erl_env_aliases(auto e) {
  return al_at_c<4>(e);
}

/// Read the unqualified-import lookup map slot from an Erlang environment vector.
[[nodiscard]] AlVal xar_erl_env_unqual(auto e) {
  return al_at_c<5>(e);
}

/// Read the prescanned function name/arity table slot from an Erlang environment vector.
[[nodiscard]] AlVal xar_erl_env_funs(auto e) {
  return al_at_c<6>(e);
}

/// Read the prescanned zero-arity `defvar` thunk table slot from an Erlang environment vector.
[[nodiscard]] AlVal xar_erl_env_vars(auto e) {
  return al_at_c<7>(e);
}

/// Return a copy of an Erlang environment with an updated set of allocated variable names, reusing `e` when unchanged.
[[nodiscard]] AlVal xar_erl_env_with_used(auto e, auto used) {
  if (al_eq(xar_erl_env_used(e), used)) {
    return e;
  } else {
    return xar_erl_env_make(
      xar_erl_env_rmap(e),
      used,
      xar_erl_env_kw(e),
      xar_erl_env_curmod(e),
      xar_erl_env_aliases(e),
      xar_erl_env_unqual(e),
      xar_erl_env_funs(e),
      xar_erl_env_vars(e)
    );
  }
}

/// Return a copy of an Erlang environment with updated current module, import aliases, and unqualified imports.
[[nodiscard]] AlVal xar_erl_env_with_mod(auto e, auto curmod, auto aliases, auto unqual) {
  return xar_erl_env_make(
    xar_erl_env_rmap(e),
    xar_erl_env_used(e),
    xar_erl_env_kw(e),
    curmod,
    aliases,
    unqual,
    xar_erl_env_funs(e),
    xar_erl_env_vars(e)
  );
}

/// Allocate a fresh single-assignment Erlang variable for a binding (keeping `_` blank) and record it in the scope.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_erl_alloc_var(auto raw_sym, auto env) {
  const auto raw = al_if(al_is_sym(raw_sym), [&]() { return al_str(raw_sym); }, [&]() { return "_v"; });
  if (al_equal(raw, "_")) {
    return std::make_tuple("_", env);
  } else {
    const auto base = xar_erl_var_base(raw);
    const auto used = xar_erl_env_used(env);
    const auto chosen = al_if(al_has(used, base), [&]() { return xar_ts_fresh_imp_id(base, int64_t{1}, used); }, [&]() { return base; });
    const auto nrmap = al_put(xar_erl_env_rmap(env), raw, chosen);
    const auto nused = al_put(used, chosen, true);
    return std::make_tuple(chosen, xar_erl_env_make(
      nrmap,
      nused,
      xar_erl_env_kw(env),
      xar_erl_env_curmod(env),
      xar_erl_env_aliases(env),
      xar_erl_env_unqual(env),
      xar_erl_env_funs(env),
      xar_erl_env_vars(env)
    ));
  }
}

/// Allocate a fresh synthetic Erlang temporary variable (e.g. `AlCond_1`, `Result_1`) and mark it used.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_erl_fresh_tmp(auto pfx, auto env) {
  const auto used = xar_erl_env_used(env);
  const auto chosen = xar_ts_fresh_imp_id(pfx, int64_t{1}, used);
  return std::make_tuple(chosen, xar_erl_env_with_used(env, al_put(used, chosen, true)));
}

/// Float literal normalizer (Erlang requires digits on both sides of '.', no NaN/Inf literals)
[[nodiscard]] AlVal xar_erl_find_char_loop(auto s, auto i, auto n, auto cc) {
  if (i >= n) {
    return int64_t{-1};
  } else if (al_at(s, i) == cc) {
    return i;
  } else {
    return xar_erl_find_char_loop(s, al_fx_add(i, int64_t{1}), n, cc);
  }
}

/// Normalize numeric string syntax to satisfy Erlang's strict float grammar requiring digits on both sides of `.`.
[[nodiscard]] AlVal xar_erl_fix_float_str(auto s) {
  const auto n = al_len(s);
  const auto dot = xar_erl_find_char_loop(s, int64_t{0}, n, int64_t{46});
  const auto el = xar_erl_find_char_loop(s, int64_t{0}, n, int64_t{101});
  const auto eu = xar_erl_find_char_loop(s, int64_t{0}, n, int64_t{69});
  const auto epos = al_if((el >= int64_t{0}), [&]() { return el; }, [&]() { return eu; });
  if ((dot < int64_t{0}) && (epos >= int64_t{0})) {
    return al_cat(al_sub(s, int64_t{0}, epos), ".0", al_sub(s, epos, n));
  } else if (dot < int64_t{0}) {
    return al_cat(s, ".0");
  } else if (dot == int64_t{0}) {
    return al_cat("0", s);
  } else if ((dot == int64_t{1}) && (al_at_c<0>(s) == int64_t{45})) {
    return al_cat("-0", al_sub(s, int64_t{1}, n));
  } else if (al_fx_add(dot, int64_t{1}) == n) {
    return al_cat(s, "0");
  } else if ((epos >= int64_t{0}) && (al_fx_add(dot, int64_t{1}) == epos)) {
    return al_cat(al_sub(s, int64_t{0}, al_fx_add(dot, int64_t{1})), "0", al_sub(s, epos, n));
  } else {
    return s;
  }
}

/// Render an f64 literal for Erlang, mapping NaN and +/-Inf to atoms (`al_nan`, `al_inf`, `al_neg_inf`) since BEAM rejects non-finite floats.
[[nodiscard]] AlVal xar_erl_f64_lit(auto x) {
  const auto t0 = al_str(x);
  if (!(x == x)) {
    return "al_nan";
  } else if (al_equal(t0, "inf")) {
    return "al_inf";
  } else if (al_equal(t0, "-inf")) {
    return "al_neg_inf";
  } else {
    return xar_erl_fix_float_str(t0);
  }
}

/// Render a compacted single-line `% Alien: (...)` source annotation comment for `--annotate` mode.
[[nodiscard]] AlVal xar_erl_annotate_line(auto form) {
  if (al_truthy(xar_t11_synth_def_p(form))) {
    return "";
  } else {
    const auto raw = al_format_sexp(xar_t11_src_view(form));
    const auto cmp = xar_compact_str_loop(raw, int64_t{0}, al_len(raw), int64_t{0}, nullptr, nullptr);
    return al_cat("% Alien: ", cmp, "\n");
  }
}

/// Verify whether a file contains exactly one top-level `(module ...)` form and no sibling top-level forms.
[[nodiscard]] AlVal xar_erl_detect_single_mod_loop(auto forms, auto found) {
  if (al_is_null(forms)) {
    return found;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_eq(al_head(f), al_sym("module")) &&
      al_is_pair(al_tail(f)) &&
      al_is_sym(al_head(al_tail(f))) &&
      al_is_null(found)) {
      return xar_erl_detect_single_mod_loop(
        al_tail(forms),
        al_string_downcase(al_str(al_head(al_tail(f))))
      );
    } else {
      return nullptr;
    }
  }
}

/// Return the lowercased name of the sole top-level `(module ...)` form, or nil if the file has multiple/other top-level forms.
[[nodiscard]] AlVal xar_erl_single_mod(auto forms) {
  return xar_erl_detect_single_mod_loop(forms, nullptr);
}

/// Check whether a module name is the file's sole top-level module so its definitions omit redundant `mod__` prefixes.
[[nodiscard]] AlVal xar_erl_is_single_mod_p(auto mlow, auto stbl) {
  return ((!al_is_null(mlow)) &&
    (!al_is_null(stbl)) &&
    al_equal(al_get(stbl, "__erl_single_mod"), mlow));
}

/// Compute a function or record's Erlang atom name, prefixing `mod__` when multiple modules share one Erlang module.
[[nodiscard]] AlVal xar_erl_flat_fn_name(auto raw, auto curmod, auto kw, auto stbl) {
  const auto base = xar_erl_atom_ident(raw, kw);
  if (al_is_null(curmod) || al_truthy(xar_erl_is_single_mod_p(curmod, stbl))) {
    return base;
  } else {
    return xar_erl_fix_atom_head(al_cat(xar_erl_mod_atom(curmod, kw), "__", base), kw);
  }
}

/// Compute a function's Erlang arity from its parameter list, skipping the `&rest` marker itself so a
/// variadic tail counts as the single list argument callers pack it into.
[[nodiscard]] AlVal xar_erl_count_params_loop(auto ps, auto is_macro, auto acc) {
  if (al_is_null(ps)) {
    return acc;
  } else if (al_is_pair(ps)) {
    if (al_is_sym(al_head(ps)) && al_equal(al_string_downcase(al_str(al_head(ps))), "&rest")) {
      return xar_erl_count_params_loop(al_tail(ps), is_macro, acc);
    } else {
      return xar_erl_count_params_loop(al_tail(ps), is_macro, al_fx_add(acc, int64_t{1}));
    }
  } else if (al_is_sym(ps)) {
    return al_fx_add(acc, int64_t{1});
  } else {
    return acc;
  }
}

/// Return the number of fixed leading parameters of a variadic function or `defmacro`, or -1 when the
/// parameter list is fixed-arity. A dotted tail `(a . xs)` counts as variadic only for `defmacro`, so
/// ordinary dotted-tail functions keep the same shape Python, JS, TS, Rust, and Go give them.
[[nodiscard]] AlVal xar_fn_fixed_arity(auto ps, auto allow_dot, auto acc) {
  if (al_is_null(ps)) {
    return int64_t{-1};
  } else if (al_is_pair(ps)) {
    if (al_is_sym(al_head(ps)) && al_equal(al_string_downcase(al_str(al_head(ps))), "&rest")) {
      if (al_is_pair(al_tail(ps))) {
        return acc;
      } else {
        return int64_t{-1};
      }
    } else {
      return xar_fn_fixed_arity(al_tail(ps), allow_dot, al_fx_add(acc, int64_t{1}));
    }
  } else if (al_is_sym(ps)) {
    if (al_truthy(allow_dot)) {
      return acc;
    } else {
      return int64_t{-1};
    }
  } else {
    return int64_t{-1};
  }
}

/// Bind function or lambda parameters to fresh Erlang variables while collecting `-spec` types,
/// refinement predicates, and `!unique` notes (skipping the `&rest` marker itself).
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> xar_erl_bind_params_ex(auto ps, auto is_macro, auto env, auto stbl, auto acc_n, auto acc_t, auto acc_p, auto acc_u) {
  if (al_is_null(ps)) {
    return std::make_tuple(al_reverse(acc_n), al_reverse(acc_t), al_reverse(acc_p), al_reverse(acc_u), env);
  } else if (al_is_pair(ps)) {
    if (al_is_sym(al_head(ps)) && al_equal(al_string_downcase(al_str(al_head(ps))), "&rest")) {
      return xar_erl_bind_params_ex(al_tail(ps), is_macro, env, stbl, acc_n, acc_t, acc_p, acc_u);
    } else {
      const auto [sym, has_ty, ty, has_pred, pred] = xar_split_typed_param(al_head(ps));
      const auto [nm, env2] = xar_erl_alloc_var(sym, env);
      const auto tys = al_if(al_truthy(has_ty), [&]() { return xar_erl_render_type(xar_t21_bor_erase(ty), env, stbl, nullptr); }, [&]() { return nullptr; });
      const auto nacc_p = al_if(al_truthy(has_pred), [&]() { return al_cons(pred, acc_p); }, [&]() { return acc_p; });
      const auto nacc_u = al_if((al_truthy(has_ty) && al_truthy(xar_ty_is_unique_p(ty))), [&]() { return al_cons(al_cat(nm, ": ", al_str(ty)), acc_u); }, [&]() { return acc_u; });
      return xar_erl_bind_params_ex(
        al_tail(ps),
        is_macro,
        env2,
        stbl,
        al_cons(nm, acc_n),
        al_cons(tys, acc_t),
        nacc_p,
        nacc_u
      );
    }
  } else if (al_is_sym(ps)) {
    const auto [nm, env2] = xar_erl_alloc_var(ps, env);
    return std::make_tuple(al_reverse(al_cons(nm, acc_n)), al_reverse(al_cons(nullptr, acc_t)), al_reverse(acc_p), al_reverse(acc_u), env2);
  } else {
    return std::make_tuple(al_reverse(acc_n), al_reverse(acc_t), al_reverse(acc_p), al_reverse(acc_u), env);
  }
}

/// Render a list of Alien type expressions into Erlang `-type`/`-spec` syntax strings.
[[nodiscard]] AlVal xar_erl_render_type_list(auto tys, auto env, auto stbl, auto tpset, auto acc) {
  if (!al_is_pair(tys)) {
    return al_reverse(acc);
  } else {
    return xar_erl_render_type_list(
      al_tail(tys),
      env,
      stbl,
      tpset,
      al_cons(xar_erl_render_type(al_head(tys), env, stbl, tpset), acc)
    );
  }
}

/// Resolve a user type reference in Erlang across module-qualified, module-local, and imported scopes,
/// returning `(values rendered-name is-remote)`.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_erl_resolve_type_atom(auto raw, auto env, auto stbl) {
  const auto kw = al_if(al_is_null(env), [&]() { return AlMap{}; }, [&]() { return xar_erl_env_kw(env); });
  const auto low = al_string_downcase(raw);
  const auto cm = al_if(al_is_null(env), [&]() { return nullptr; }, [&]() { return xar_erl_env_curmod(env); });
  if ((!al_is_null(cm)) && al_truthy(xar_mod_has_type_p(cm, low, stbl))) {
    return std::make_tuple(xar_erl_flat_fn_name(raw, cm, kw, stbl), nullptr);
  } else {
    const auto n = al_len(raw);
    const auto sl = al_if((al_equal(raw, "/") || al_equal(raw, "fx/") || al_equal(raw, "f64/")), [&]() { return int64_t{-1}; }, [&]() { return xar_last_slash_loop(raw, int64_t{0}, n, int64_t{-1}); });
    if ((sl > int64_t{0}) &&
      (al_fx_add(sl, int64_t{1}) < n) &&
      al_truthy(xar_qual_prefix_ok(raw, al_sub(raw, int64_t{0}, sl), kw)) &&
      (!(al_truthy(xar_top_type_p(raw, stbl))))) {
      const auto pfx = al_string_downcase(al_sub(raw, int64_t{0}, sl));
      const auto mem = al_sub(raw, al_fx_add(sl, int64_t{1}), n);
      const auto al = xar_erl_env_aliases(env);
      const auto tm = al_if(al_is_null(al), [&]() { return pfx; }, [&]() { return al_map_get_or(al, pfx, pfx); });
      if (al_truthy(xar_inline_mod_p(tm, stbl))) {
        return std::make_tuple(xar_erl_flat_fn_name(mem, tm, kw, stbl), nullptr);
      } else {
        return std::make_tuple(al_cat(xar_erl_mod_atom(tm, kw), ":", xar_erl_atom_ident(mem, kw)), true);
      }
    } else if (al_truthy([&]() -> AlVal {
      const auto uq = xar_erl_env_unqual(env);
      const auto tm = al_if(al_is_null(uq), [&]() { return nullptr; }, [&]() { return al_get(uq, low); });
      return al_and(
        (!al_is_null(tm)),
        [&]() -> AlVal {
          return al_and(
            xar_inline_mod_p(tm, stbl),
            [&]() -> AlVal {
              return xar_mod_has_type_p(tm, low, stbl);
            }
          );
        }
      );
    }())) {
      return std::make_tuple(xar_erl_flat_fn_name(raw, al_get(xar_erl_env_unqual(env), low), kw, stbl), nullptr);
    } else {
      return std::make_tuple(xar_erl_atom_ident(low, kw), nullptr);
    }
  }
}

/// Convert a type parameter name to a valid Erlang type variable, mapping bare `_` to `_V` so `erlc` never rejects `-type t(_)`.
[[nodiscard]] AlVal xar_erl_tvar_name(auto tp) {
  const auto v = xar_erl_var_base(tp);
  if (al_equal(v, "_")) {
    return "_V";
  } else {
    return v;
  }
}

/// Translate an Alien gradual type expression into idiomatic Erlang Dialyzer type syntax (`integer()`, `list(...)`, `fun(...)`, etc.).
[[nodiscard]] AlVal xar_erl_render_type(auto ty0, auto env, auto stbl, auto tpset) {
  const auto ty = xar_canon_or_nil_ty(ty0);
  const auto eff_tp = xar_eff_tpset(tpset, stbl);
  const auto kw = al_if(al_is_null(env), [&]() { return AlMap{}; }, [&]() { return xar_erl_env_kw(env); });
  if (al_truthy(xar_t12_sym_lit_p(ty))) {
    return xar_t12_sym_union_erl(al_list(xar_t12_sym_lit_name(ty)), kw, nullptr);
  } else if (al_truthy(xar_t12_refine_p(ty, stbl, xar_env_to_mod_ctx(env)))) {
    return xar_erl_render_type(xar_t12_refine_base(ty), env, stbl, tpset);
  } else if (al_truthy(xar_t15_record_p(ty))) {
    return xar_t15_render_record(ty, "erl", kw, env, stbl, eff_tp);
  } else if (al_truthy(xar_t18b_dyn_type_p(ty))) {
    return xar_t18b_render_dyn_type(ty, "erl", kw, env, stbl, eff_tp);
  } else if (al_truthy(xar_t15_projection_trait(ty, stbl))) {
    return "term()";
  } else if (al_is_sym(ty)) {
    const auto [isb, nm] = xar_strip_bang(al_string_downcase(al_str(ty)));
    const auto raw_sym = al_if(al_truthy(isb), [&]() { return al_sub(al_str(ty), int64_t{1}, al_len(al_str(ty))); }, [&]() { return al_str(ty); });
    if ((!al_is_null(eff_tp)) && al_has(eff_tp, nm)) {
      return xar_erl_tvar_name(nm);
    } else if (al_equal(nm, "i64") || al_equal(nm, "int") || al_equal(nm, "fixnum")) {
      return "integer()";
    } else if (al_truthy(xar_str_eq2(nm, "num", "number"))) {
      return "number()";
    } else if (al_truthy(xar_str_eq2(nm, "f64", "float"))) {
      return "float()";
    } else if (al_truthy(xar_str_eq2(nm, "bool", "boolean"))) {
      return "boolean()";
    } else if (al_equal(nm, "str") || al_equal(nm, "string") || al_equal(nm, "slice")) {
      return "string()";
    } else if (al_truthy(xar_str_eq2(nm, "sym", "symbol"))) {
      return "atom()";
    } else if (al_equal(nm, "pid")) {
      return "pid()";
    } else if (al_equal(nm, "any") || al_equal(nm, "val") || al_equal(nm, "t")) {
      return "any()";
    } else if (al_equal(nm, "f64-vec") || al_equal(nm, "f32-vec")) {
      return "list(float())";
    } else if (al_equal(nm, "i64-vec") || al_equal(nm, "i32-vec") || al_equal(nm, "u8-vec")) {
      return "list(integer())";
    } else if (al_equal(nm, "list") ||
      al_equal(nm, "vec") ||
      al_equal(nm, "vector") ||
      al_equal(nm, "pvec")) {
      return "list()";
    } else if (al_equal(nm, "map")) {
      return "map()";
    } else if (al_equal(nm, "pair")) {
      return "{any(), any()}";
    } else if (al_equal(nm, "tuple")) {
      return "tuple()";
    } else if (al_equal(nm, "future")) {
      return "any()";
    } else {
      const auto [tatom, _rem] = xar_erl_resolve_type_atom(raw_sym, env, stbl);
      return al_cat(tatom, "()");
    }
  } else if (al_is_pair(ty) && al_is_sym(al_head(ty))) {
    const auto [isb, hn] = xar_strip_bang(al_string_downcase(al_str(al_head(ty))));
    const auto args = xar_strip_eff_type_args(al_tail(ty), hn, stbl, xar_env_to_mod_ctx(env));
    const auto raw_hd = al_if(al_truthy(isb), [&]() { return al_sub(al_str(al_head(ty)), int64_t{1}, al_len(al_str(al_head(ty)))); }, [&]() { return al_str(al_head(ty)); });
    if (al_equal(hn, "?")) {
      const auto el = al_if(al_is_pair(args), [&]() { return xar_erl_render_type(al_head(args), env, stbl, eff_tp); }, [&]() { return "any()"; });
      return al_cat(el, " | nil");
    } else if (al_equal(hn, "tuple")) {
      const auto ts = xar_erl_render_type_list(args, env, stbl, eff_tp, nullptr);
      return al_cat("{", al_string_join(ts, ", "), "}");
    } else if (al_equal(hn, "future")) {
      return "any()";
    } else if (al_equal(hn, "list") || al_equal(hn, "vec") || al_equal(hn, "pvec")) {
      const auto el = al_if(al_is_pair(args), [&]() { return xar_erl_render_type(al_head(args), env, stbl, eff_tp); }, [&]() { return "any()"; });
      return al_cat("list(", el, ")");
    } else if (al_truthy(xar_prim_vec_head_p(hn))) {
      if (xar_prim_vec_len(args) < int64_t{0}) {
        return xar_erl_render_type(al_head(ty), env, stbl, eff_tp);
      } else {
        return al_cat("list(", xar_erl_prim_vec_elem(hn), ")");
      }
    } else if (al_equal(hn, "map")) {
      const auto kt = al_if(al_is_pair(args), [&]() { return xar_erl_render_type(al_head(args), env, stbl, eff_tp); }, [&]() { return "any()"; });
      const auto vt = al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return xar_erl_render_type(al_head(al_tail(args)), env, stbl, eff_tp); }, [&]() { return "any()"; });
      return al_cat("#{", kt, " => ", vt, "}");
    } else if (al_equal(hn, "pair")) {
      const auto at = al_if(al_is_pair(args), [&]() { return xar_erl_render_type(al_head(args), env, stbl, eff_tp); }, [&]() { return "any()"; });
      const auto bt = al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return xar_erl_render_type(al_head(al_tail(args)), env, stbl, eff_tp); }, [&]() { return "any()"; });
      return al_cat("{", at, ", ", bt, "}");
    } else if (al_equal(hn, "values")) {
      const auto ts = xar_erl_render_type_list(args, env, stbl, eff_tp, nullptr);
      if (al_is_null(ts)) {
        return "{}";
      } else if (al_is_null(al_tail(ts))) {
        return al_head(ts);
      } else {
        return al_cat("{", al_string_join(ts, ", "), "}");
      }
    } else if (al_truthy(xar_str_eq2(hn, "fn", "function"))) {
      const auto ps = al_if((al_is_pair(args) && al_truthy(xar_proper_list_p(al_head(args)))), [&]() { return xar_erl_render_type_list(al_head(args), env, stbl, eff_tp, nullptr); }, [&]() { return nullptr; });
      const auto rt = al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return xar_erl_render_type(al_head(al_tail(args)), env, stbl, eff_tp); }, [&]() { return "any()"; });
      return al_cat("fun((", al_string_join(ps, ", "), ") -> ", rt, ")");
    } else if (al_equal(hn, "struct")) {
      if (al_is_pair(args) && al_is_null(al_tail(args))) {
        return xar_erl_render_type(al_head(args), env, stbl, eff_tp);
      } else {
        return "any()";
      }
    } else if (al_equal(hn, "or")) {
      const auto sn = xar_t12_sym_union_names(xar_flatten_or_args(args));
      if (!al_is_null(sn)) {
        return xar_t12_sym_union_erl(sn, kw, nullptr);
      } else {
        const auto ts = xar_dedup_strs(xar_erl_render_type_list(xar_flatten_or_args(args), env, stbl, eff_tp, nullptr));
        if (al_is_null(ts)) {
          return "any()";
        } else {
          return al_string_join(ts, " | ");
        }
      }
    } else if (al_equal(hn, "pid")) {
      return "pid()";
    } else {
      const auto [tatom, _rem] = xar_erl_resolve_type_atom(raw_hd, env, stbl);
      const auto ts = xar_erl_render_type_list(args, env, stbl, eff_tp, nullptr);
      return al_cat(tatom, "(", al_string_join(ts, ", "), ")");
    }
  } else {
    return "any()";
  }
}

/// Prescan all top-level and module declarations to build function arity tables, `defvar` thunk tables, and the deduplicated `-export([...])` list.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_erl_collect_funs_loop(auto forms, auto curmod, auto mod_ctx, auto kw, auto stbl, auto funs, auto vars, auto exps, auto exp_seen) {
  if (al_is_null(forms)) {
    return std::make_tuple(funs, vars, al_reverse(exps));
  } else {
    const auto f = al_head(forms);
    const auto rem = al_tail(forms);
    if (!(al_is_pair(f) && al_is_sym(al_head(f)))) {
      return xar_erl_collect_funs_loop(rem, curmod, mod_ctx, kw, stbl, funs, vars, exps, exp_seen);
    } else {
      const auto hn = al_str(al_head(f));
      const auto flen = xar_proper_list_len(f);
      if (al_equal(hn, "import")) {
        return xar_erl_collect_funs_loop(
          rem,
          curmod,
          xar_mod_ctx_apply_import(mod_ctx, f, stbl),
          kw,
          stbl,
          funs,
          vars,
          exps,
          exp_seen
        );
      } else if (al_equal(hn, "module") && (flen >= int64_t{2}) && al_is_sym(al_head(al_tail(f)))) {
        const auto mlow = al_string_downcase(al_str(al_head(al_tail(f))));
        const auto [f1, v1, e1] = xar_erl_collect_funs_loop(
          al_tail(al_tail(f)),
          mlow,
          xar_mod_ctx_empty(mlow),
          kw,
          stbl,
          funs,
          vars,
          nullptr,
          exp_seen
        );
        const auto exps2 = xar_rev_append(e1, exps);
        const auto seen2 = xar_erl_add_seen_list(e1, exp_seen);
        return xar_erl_collect_funs_loop(rem, curmod, mod_ctx, kw, stbl, f1, v1, exps2, seen2);
      } else if (al_truthy(xar_impl_form_p(f))) {
        const auto [traw, _ty] = xar_impl_hdr(f);
        const auto tkey = xar_resolve_trait_key_ctx(traw, mod_ctx, stbl);
        const auto tmod = xar_trait_key_mod(tkey, stbl);
        const auto [mems, fwds] = [&]() -> std::tuple<AlVal, AlVal> {
          if (al_truthy(xar_t15_impl_p(f, nullptr, stbl))) {
            return xar_t15_erl_collect_impl_funs(f, tkey, curmod, kw, stbl);
          } else {
            return xar_impl_expansion_parts_in(f, tkey, curmod, stbl);
          }
        }();
        const auto [f1, v1, e1] = xar_erl_collect_funs_loop(
          mems,
          curmod,
          mod_ctx,
          kw,
          stbl,
          funs,
          vars,
          nullptr,
          exp_seen
        );
        const auto exps1 = xar_rev_append(e1, exps);
        const auto seen1 = xar_erl_add_seen_list(e1, exp_seen);
        if (al_is_null(fwds)) {
          return xar_erl_collect_funs_loop(rem, curmod, mod_ctx, kw, stbl, f1, v1, exps1, seen1);
        } else {
          const auto [f2, v2, e2] = xar_erl_collect_funs_loop(
            fwds,
            tmod,
            xar_mod_ctx_empty(tmod),
            kw,
            stbl,
            f1,
            v1,
            nullptr,
            seen1
          );
          return xar_erl_collect_funs_loop(
            rem,
            curmod,
            mod_ctx,
            kw,
            stbl,
            f2,
            v2,
            xar_rev_append(e2, exps1),
            xar_erl_add_seen_list(e2, seen1)
          );
        }
      } else if ((flen >= int64_t{3}) &&
        (((al_equal(hn, "def") ||
              al_equal(hn, "defun") ||
              al_equal(hn, "def-") ||
              al_equal(hn, "defun-local")) &&
            al_truthy(xar_fn_hdr_p(al_head(al_tail(f))))) ||
          (al_equal(hn, "defmacro") && al_is_sym(al_head(al_tail(f)))))) {
        const auto [_fsym, raw, _tps] = xar_split_fn_hdr(al_head(al_tail(f)));
        const auto low = al_string_downcase(raw);
        const auto is_mac = al_equal(hn, "defmacro");
        const auto plist = al_head(al_tail(al_tail(f)));
        const auto dar = al_if(al_truthy(is_mac), [&]() { return int64_t{0}; }, [&]() { return xar_t15_erl_where_arity(al_head(al_tail(f))); });
        const auto arity = al_fx_add(dar, xar_erl_count_params_loop(plist, is_mac, int64_t{0}));
        const auto fix_k0 = xar_fn_fixed_arity(plist, is_mac, int64_t{0});
        const auto fix_k = al_if((fix_k0 >= int64_t{0}), [&]() { return al_fx_add(dar, fix_k0); }, [&]() { return fix_k0; });
        const auto ename = xar_erl_flat_fn_name(raw, curmod, kw, stbl);
        const auto key = al_if(al_is_null(curmod), [&]() { return low; }, [&]() { return al_cat(curmod, "/", low); });
        const auto ea_key = al_cat(ename, "/", al_str(arity));
        const auto funs0 = al_put(al_put(funs, key, al_cons(ename, arity)), al_cat("__def_", ea_key), true);
        const auto funs1 = al_if((fix_k >= int64_t{0}), [&]() { return al_put(funs0, al_cat("__var_macro_", key), fix_k); }, [&]() { return funs0; });
        const auto is_pub = xar_str_eq2(hn, "def", "defun");
        const auto add_exp = al_and(is_pub, [&]() -> AlVal { return (!(al_has(exp_seen, ea_key))); });
        return xar_erl_collect_funs_loop(
          rem,
          curmod,
          mod_ctx,
          kw,
          stbl,
          funs1,
          vars,
          al_if(al_truthy(add_exp), [&]() { return al_cons(ea_key, exps); }, [&]() { return exps; }),
          al_if(al_truthy(add_exp), [&]() { return al_put(exp_seen, ea_key, true); }, [&]() { return exp_seen; })
        );
      } else if (al_equal(hn, "defvar") && (flen >= int64_t{2}) && al_is_sym(al_head(al_tail(f)))) {
        const auto raw = al_str(al_head(al_tail(f)));
        const auto low = al_string_downcase(raw);
        const auto ename = xar_erl_flat_fn_name(raw, curmod, kw, stbl);
        const auto key = al_if(al_is_null(curmod), [&]() { return low; }, [&]() { return al_cat(curmod, "/", low); });
        const auto ea_key = al_cat(ename, "/0");
        const auto funs1 = al_put(funs, al_cat("__def_", ea_key), true);
        const auto vars1 = al_put(vars, key, ename);
        return xar_erl_collect_funs_loop(rem, curmod, mod_ctx, kw, stbl, funs1, vars1, exps, exp_seen);
      } else {
        return xar_erl_collect_funs_loop(rem, curmod, mod_ctx, kw, stbl, funs, vars, exps, exp_seen);
      }
    }
  }
}

/// Insert a list of exported `name/arity` keys into the export deduplication map.
[[nodiscard]] AlVal xar_erl_add_seen_list(auto xs, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    return xar_erl_add_seen_list(al_tail(xs), al_put(m, al_head(xs), true));
  }
}

/// Resolve a symbol call target to an Erlang local function, flattened inline-module function, or remote `mod:fn` call.
[[nodiscard]] AlVal xar_erl_resolve_call_target(auto raw, auto env, auto stbl) {
  const auto kw = xar_erl_env_kw(env);
  const auto n = al_len(raw);
  const auto sl = al_if((al_equal(raw, "/") || al_equal(raw, "fx/") || al_equal(raw, "f64/")), [&]() { return int64_t{-1}; }, [&]() { return xar_last_slash_loop(raw, int64_t{0}, n, int64_t{-1}); });
  if ((sl > int64_t{0}) &&
    (al_fx_add(sl, int64_t{1}) < n) &&
    al_truthy(xar_qual_prefix_ok(raw, al_sub(raw, int64_t{0}, sl), kw))) {
    const auto pfx = al_string_downcase(al_sub(raw, int64_t{0}, sl));
    const auto mem = al_sub(raw, al_fx_add(sl, int64_t{1}), n);
    const auto al = xar_erl_env_aliases(env);
    const auto tm = al_if(al_is_null(al), [&]() { return pfx; }, [&]() { return al_map_get_or(al, pfx, pfx); });
    if (al_truthy(xar_inline_mod_p(tm, stbl))) {
      return xar_erl_flat_fn_name(mem, tm, kw, stbl);
    } else {
      return al_cat(xar_erl_mod_atom(tm, kw), ":", xar_erl_atom_ident(mem, kw));
    }
  } else {
    const auto low = al_string_downcase(raw);
    const auto cm = xar_erl_env_curmod(env);
    if ((!al_is_null(cm)) &&
      (al_truthy(xar_mod_has_def_p(cm, low, stbl)) ||
        al_has(xar_erl_env_funs(env), al_cat(cm, "/", low)))) {
      return xar_erl_flat_fn_name(raw, cm, kw, stbl);
    } else if (al_truthy([&]() -> AlVal {
      const auto uq = xar_erl_env_unqual(env);
      return al_and(
        (!al_is_null(uq)),
        [&]() -> AlVal {
          return al_and(
            (!(al_is_null(al_get(uq, low)))),
            [&]() -> AlVal {
              return xar_inline_mod_p(al_get(uq, low), stbl);
            }
          );
        }
      );
    }())) {
      return xar_erl_flat_fn_name(raw, al_get(xar_erl_env_unqual(env), low), kw, stbl);
    } else {
      return xar_erl_atom_ident(raw, kw);
    }
  }
}

/// Look up a function's prescanned `(erlang-name . arity)` pair so bare function-value references emit `fun name/arity`.
[[nodiscard]] AlVal xar_erl_lookup_fun_entry(auto raw, auto env, [[maybe_unused]] auto stbl) {
  const auto funs = xar_erl_env_funs(env);
  const auto kw = xar_erl_env_kw(env);
  const auto n = al_len(raw);
  const auto sl = al_if((al_equal(raw, "/") || al_equal(raw, "fx/") || al_equal(raw, "f64/")), [&]() { return int64_t{-1}; }, [&]() { return xar_last_slash_loop(raw, int64_t{0}, n, int64_t{-1}); });
  if ((sl > int64_t{0}) &&
    (al_fx_add(sl, int64_t{1}) < n) &&
    al_truthy(xar_qual_prefix_ok(raw, al_sub(raw, int64_t{0}, sl), kw))) {
    const auto pfx = al_string_downcase(al_sub(raw, int64_t{0}, sl));
    const auto meml = al_string_downcase(al_sub(raw, al_fx_add(sl, int64_t{1}), n));
    const auto al = xar_erl_env_aliases(env);
    const auto tm = al_if(al_is_null(al), [&]() { return pfx; }, [&]() { return al_map_get_or(al, pfx, pfx); });
    return al_get(funs, al_cat(tm, "/", meml));
  } else {
    const auto low = al_string_downcase(raw);
    const auto cm = xar_erl_env_curmod(env);
    const auto hit_cm = al_if(al_is_null(cm), [&]() { return nullptr; }, [&]() { return al_get(funs, al_cat(cm, "/", low)); });
    if (!al_is_null(hit_cm)) {
      return hit_cm;
    } else {
      const auto uq = xar_erl_env_unqual(env);
      const auto tm = al_if(al_is_null(uq), [&]() { return nullptr; }, [&]() { return al_get(uq, low); });
      const auto hit_uq = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return al_get(funs, al_cat(tm, "/", low)); });
      if (!al_is_null(hit_uq)) {
        return hit_uq;
      } else {
        return al_get(funs, low);
      }
    }
  }
}

/// Look up the fixed leading parameter count of a variadic function or `defmacro` (`&rest` or dotted
/// tail) in scope, returning nil for fixed-arity callees.
[[nodiscard]] AlVal xar_erl_lookup_var_macro(auto raw, auto env, [[maybe_unused]] auto stbl) {
  const auto funs = xar_erl_env_funs(env);
  const auto kw = xar_erl_env_kw(env);
  const auto n = al_len(raw);
  const auto sl = al_if((al_equal(raw, "/") || al_equal(raw, "fx/") || al_equal(raw, "f64/")), [&]() { return int64_t{-1}; }, [&]() { return xar_last_slash_loop(raw, int64_t{0}, n, int64_t{-1}); });
  if ((sl > int64_t{0}) &&
    (al_fx_add(sl, int64_t{1}) < n) &&
    al_truthy(xar_qual_prefix_ok(raw, al_sub(raw, int64_t{0}, sl), kw))) {
    const auto pfx = al_string_downcase(al_sub(raw, int64_t{0}, sl));
    const auto meml = al_string_downcase(al_sub(raw, al_fx_add(sl, int64_t{1}), n));
    const auto al = xar_erl_env_aliases(env);
    const auto tm = al_if(al_is_null(al), [&]() { return pfx; }, [&]() { return al_map_get_or(al, pfx, pfx); });
    return al_get(funs, al_cat("__var_macro_", tm, "/", meml));
  } else {
    const auto low = al_string_downcase(raw);
    const auto cm = xar_erl_env_curmod(env);
    const auto hit_cm = al_if(al_is_null(cm), [&]() { return nullptr; }, [&]() { return al_get(funs, al_cat("__var_macro_", cm, "/", low)); });
    if (!al_is_null(hit_cm)) {
      return hit_cm;
    } else {
      const auto uq = xar_erl_env_unqual(env);
      const auto tm = al_if(al_is_null(uq), [&]() { return nullptr; }, [&]() { return al_get(uq, low); });
      const auto hit_uq = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return al_get(funs, al_cat("__var_macro_", tm, "/", low)); });
      if (!al_is_null(hit_uq)) {
        return hit_uq;
      } else {
        return al_get(funs, al_cat("__var_macro_", low));
      }
    }
  }
}

/// Split rendered call arguments into `k` fixed leading arguments (padding with `nil` if short) plus
/// one Erlang list packing all remaining variadic arguments for a `&rest` macro call.
[[nodiscard]] AlVal xar_erl_pack_var_args(auto avals, auto k, auto acc) {
  if (k <= int64_t{0}) {
    return al_reverse(al_cons(al_cat("[", al_string_join(avals, ", "), "]"), acc));
  } else if (al_is_null(avals)) {
    return xar_erl_pack_var_args(nullptr, al_fx_sub(k, int64_t{1}), al_cons("nil", acc));
  } else {
    return xar_erl_pack_var_args(
      al_tail(avals),
      al_fx_sub(k, int64_t{1}),
      al_cons(al_head(avals), acc)
    );
  }
}

/// Pack an Erlang call's trailing arguments into one list after `k` fixed leading arguments, leaving
/// a fixed-arity callee and an under-applied call untouched.
[[nodiscard]] AlVal xar_erl_pack_rest_args(auto avals, auto k) {
  if ((k < int64_t{0}) || (xar_proper_list_len(avals) < k)) {
    return avals;
  } else {
    return xar_erl_pack_var_args(avals, k, nullptr);
  }
}

/// Look up a `defvar` binding in scope so value references emit a zero-arity thunk call `var()`.
[[nodiscard]] AlVal xar_erl_lookup_var_def(auto raw, auto env) {
  const auto vars = xar_erl_env_vars(env);
  const auto low = al_string_downcase(raw);
  const auto cm = xar_erl_env_curmod(env);
  const auto hit_cm = al_if(al_is_null(cm), [&]() { return nullptr; }, [&]() { return al_get(vars, al_cat(cm, "/", low)); });
  if (!al_is_null(hit_cm)) {
    return hit_cm;
  } else {
    return al_get(vars, low);
  }
}

/// Resolve ADT variant tag atom (clean idiomatic lowercase atom: None -> none, WorkResult -> work_result)
[[nodiscard]] AlVal xar_erl_adt_tag(auto vmem, auto kw) {
  return xar_erl_atom_ident(vmem, kw);
}

/// Resolve struct record name atom, keeping a top-level name whose own text contains a slash
/// (`|S/a|` -> `s_div_a`) intact instead of reading it as a `module/member` record.
[[nodiscard]] AlVal xar_erl_struct_rec_name(auto raw, auto env, auto stbl) {
  const auto kw = xar_erl_env_kw(env);
  const auto key = xar_stbl_resolve_key(raw, env, stbl);
  if (al_is_null(key)) {
    return xar_erl_atom_ident(raw, kw);
  } else {
    const auto sl = xar_last_slash_loop(key, int64_t{0}, al_len(key), int64_t{-1});
    if ((sl > int64_t{0}) &&
      (al_fx_add(sl, int64_t{1}) < al_len(key)) &&
      al_truthy(xar_mod_has_type_p(
        al_sub(key, int64_t{0}, sl),
        al_sub(key, al_fx_add(sl, int64_t{1}), al_len(key)),
        stbl
      ))) {
      const auto tm = al_sub(key, int64_t{0}, sl);
      const auto mem = al_sub(key, al_fx_add(sl, int64_t{1}), al_len(key));
      return xar_erl_flat_fn_name(mem, tm, kw, stbl);
    } else {
      return xar_erl_atom_ident(
        al_if(al_equal(al_string_downcase(raw), key), [&]() { return raw; }, [&]() { return key; }),
        kw
      );
    }
  }
}

/// Render a quoted list as an Erlang `[...]` list literal, using `[... | Tail]` syntax on improper/dotted tails.
[[nodiscard]] AlVal xar_erl_quote_list(auto xs, auto kw, auto acc) {
  if (al_is_null(xs)) {
    return xar_fmt_delim("[", "]", al_reverse(acc), "    ", nullptr, int64_t{100});
  } else if (al_is_pair(xs) &&
    (!(al_is_sym(al_head(xs)) && al_eq(al_head(xs), al_sym("__xa_vec_lit"))))) {
    return xar_erl_quote_list(al_tail(xs), kw, al_cons(xar_erl_render_quote(al_head(xs), kw), acc));
  } else {
    const auto tail_s = xar_erl_render_quote(xs, kw);
    return al_cat("[", al_string_join(al_reverse(acc), ", "), " | ", tail_s, "]");
  }
}

/// Render a scalar quoted Alien datum into Erlang syntax.
// local
[[nodiscard]] std::string xar_erl_render_quote_atom(auto q, auto kw) {
  if (al_is_null(q)) {
    return "nil";
  } else if (al_eq(q, true)) {
    return "true";
  } else if (al_is_int(q)) {
    return al_str(q);
  } else if (al_is_f64(q)) {
    return xar_erl_f64_lit(q);
  } else if (al_is_str(q)) {
    return xar_erl_escape_str(q);
  } else if (al_is_sym(q)) {
    return xar_erl_atom_lit(al_str(q), kw);
  } else {
    return xar_erl_escape_str(al_format_sexp(q));
  }
}

/// Render quoted Alien data into Erlang literals iteratively without stack overflow or O(D^3) indentation blowup.
[[nodiscard]] AlVal xar_erl_render_quote(auto q, auto kw) {
  const auto cfg = std::vector<AlVal>{
    "[",
    "]",
    "{al_vec, [",
    "]}",
    "[]",
    al_sym("erl-bar"),
    "[",
    " | ",
    "]",
  };
  return xar_render_quote_iter(
    q,
    [=](auto a) -> AlVal {
      return xar_erl_render_quote_atom(a, kw);
    },
    [=](auto items, auto is_vec) -> AlVal {
      const auto s = xar_fmt_delim("[", "]", items, "    ", nullptr, int64_t{100});
      if (al_truthy(is_vec)) {
        return al_cat("{al_vec, ", s, "}");
      } else {
        return s;
      }
    },
    cfg
  );
}

/// Quasiquote renderer: tracks nesting depth so (unquote x) and (unquote-splicing xs) evaluate only at depth 1.
[[nodiscard]] AlVal xar_erl_qq_list_has_splice_p(auto xs) {
  if (!al_is_pair(xs)) {
    return nullptr;
  } else if (al_is_pair(al_head(xs)) &&
    al_is_sym(al_head(al_head(xs))) &&
    al_eq(al_head(al_head(xs)), al_sym("unquote-splicing"))) {
    return true;
  } else {
    return xar_erl_qq_list_has_splice_p(al_tail(xs));
  }
}

/// Render a splice-free quasiquoted list as an Erlang `[...]` (or `[... | Tail]`) list expression while
/// threading quasiquote nesting depth.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_erl_qq_plain_list(auto xs, auto env, auto stbl, auto depth, auto acc) {
  if (al_is_null(xs)) {
    return std::make_tuple(al_cat("[", al_string_join(al_reverse(acc), ", "), "]"), xar_erl_env_used(env));
  } else if (al_is_pair(xs)) {
    const auto [s, u1] = xar_erl_render_qq_depth(al_head(xs), env, stbl, depth);
    return xar_erl_qq_plain_list(
      al_tail(xs),
      xar_erl_env_with_used(env, u1),
      stbl,
      depth,
      al_cons(s, acc)
    );
  } else {
    const auto [ts, u1] = xar_erl_render_qq_depth(xs, env, stbl, depth);
    return std::make_tuple(al_cat("[", al_string_join(al_reverse(acc), ", "), " | ", ts, "]"), u1);
  }
}

/// Render a depth-1 quasiquoted list containing `unquote-splicing` by concatenating singleton lists and
/// spliced subexpressions with `++`.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_erl_qq_splice_parts(auto xs, auto env, auto stbl, auto depth, auto acc) {
  if (al_is_null(xs)) {
    return std::make_tuple(al_cat("(", al_string_join(al_reverse(acc), " ++ "), ")"), xar_erl_env_used(env));
  } else if (al_is_pair(xs)) {
    const auto it = al_head(xs);
    if ((depth == int64_t{1}) &&
      al_is_pair(it) &&
      al_is_sym(al_head(it)) &&
      al_eq(al_head(it), al_sym("unquote-splicing")) &&
      al_is_pair(al_tail(it))) {
      const auto [s, u1] = xar_erl_expr(al_head(al_tail(it)), env, stbl, nullptr, int64_t{0});
      return xar_erl_qq_splice_parts(
        al_tail(xs),
        xar_erl_env_with_used(env, u1),
        stbl,
        depth,
        al_cons(s, acc)
      );
    } else {
      const auto [s, u1] = xar_erl_render_qq_depth(it, env, stbl, depth);
      return xar_erl_qq_splice_parts(
        al_tail(xs),
        xar_erl_env_with_used(env, u1),
        stbl,
        depth,
        al_cons(al_cat("[", s, "]"), acc)
      );
    }
  } else {
    const auto [ts, u1] = xar_erl_render_qq_depth(xs, env, stbl, depth);
    return std::make_tuple(al_cat("(", al_string_join(al_reverse(al_cons(ts, acc)), " ++ "), ")"), u1);
  }
}

/// Render a quasiquoted template into Erlang expressions while tracking nesting depth so nested
/// quasiquotes emit `[quasiquote, ...]` / `[unquote, ...]` data rather than undefined calls.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_erl_render_qq_depth(auto q, auto env, auto stbl, auto depth) {
  const auto kw = xar_erl_env_kw(env);
  const auto u = xar_erl_env_used(env);
  if (al_is_null(q)) {
    return std::make_tuple("nil", u);
  } else if (al_eq(q, true)) {
    return std::make_tuple("true", u);
  } else if (al_is_int(q)) {
    return std::make_tuple(al_str(q), u);
  } else if (al_is_f64(q)) {
    return std::make_tuple(xar_erl_f64_lit(q), u);
  } else if (al_is_str(q)) {
    return std::make_tuple(xar_erl_escape_str(q), u);
  } else if (al_is_sym(q)) {
    return std::make_tuple(xar_erl_atom_lit(al_str(q), kw), u);
  } else if (al_is_vec(q)) {
    const auto [ls, u1] = xar_erl_qq_plain_list(xar_vec_to_list(q), env, stbl, depth, nullptr);
    return std::make_tuple(al_cat("al_vec(", ls, ")"), u1);
  } else if (al_is_pair(q)) {
    if (al_is_sym(al_head(q)) && al_eq(al_head(q), al_sym("unquote")) && al_is_pair(al_tail(q))) {
      if (depth == int64_t{1}) {
        return xar_erl_expr(al_head(al_tail(q)), env, stbl, nullptr, int64_t{0});
      } else {
        const auto [inner, u1] = xar_erl_render_qq_depth(al_head(al_tail(q)), env, stbl, al_fx_sub(depth, int64_t{1}));
        return std::make_tuple(al_cat("[unquote, ", inner, "]"), u1);
      }
    } else if (al_is_sym(al_head(q)) &&
      al_eq(al_head(q), al_sym("unquote-splicing")) &&
      al_is_pair(al_tail(q))) {
      if (depth == int64_t{1}) {
        return xar_erl_expr(al_head(al_tail(q)), env, stbl, nullptr, int64_t{0});
      } else {
        const auto [inner, u1] = xar_erl_render_qq_depth(al_head(al_tail(q)), env, stbl, al_fx_sub(depth, int64_t{1}));
        return std::make_tuple(al_cat("['unquote-splicing', ", inner, "]"), u1);
      }
    } else if (al_is_sym(al_head(q)) && al_eq(al_head(q), al_sym("quasiquote")) && al_is_pair(al_tail(q))) {
      const auto [inner, u1] = xar_erl_render_qq_depth(al_head(al_tail(q)), env, stbl, al_fx_add(depth, int64_t{1}));
      return std::make_tuple(al_cat("[quasiquote, ", inner, "]"), u1);
    } else if (al_is_sym(al_head(q)) && al_eq(al_head(q), al_sym("__xa_vec_lit"))) {
      const auto [ls, u1] = xar_erl_qq_plain_list(al_tail(q), env, stbl, depth, nullptr);
      return std::make_tuple(al_cat("al_vec(", ls, ")"), u1);
    } else if ((depth == int64_t{1}) && al_truthy(xar_erl_qq_list_has_splice_p(q))) {
      return xar_erl_qq_splice_parts(q, env, stbl, depth, nullptr);
    } else {
      return xar_erl_qq_plain_list(q, env, stbl, depth, nullptr);
    }
  } else {
    return std::make_tuple(xar_erl_escape_str(al_format_sexp(q)), u);
  }
}

/// Render a top-level quasiquoted template (starting at nesting depth 1) into Erlang expressions.
[[nodiscard]] AlVal xar_erl_render_qq(auto q, auto env, auto stbl) {
  return xar_erl_render_qq_depth(q, env, stbl, int64_t{1});
}

/// Zero-allocation check whether an Alien head name is guaranteed to evaluate to an Erlang boolean.
// local
[[nodiscard]] bool xar_erl_bool_head_p(std::string hn) {
  if (al_len(hn) == int64_t{0}) {
    return false;
  } else {
    const auto xar_case_k = al_at_c<0>(hn);
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{60}:
        {
          return (al_equal(hn, "<") || al_equal(hn, "<="));
        }
        case int64_t{62}:
        {
          return (al_equal(hn, ">") || al_equal(hn, ">="));
        }
        case int64_t{61}:
        {
          return al_equal(hn, "=");
        }
        case int64_t{102}:
        {
          return (al_equal(hn, "fx<") ||
            al_equal(hn, "fx<=") ||
            al_equal(hn, "fx>") ||
            al_equal(hn, "fx>=") ||
            al_equal(hn, "fx=") ||
            al_equal(hn, "f64<") ||
            al_equal(hn, "f64>") ||
            al_equal(hn, "f64<=") ||
            al_equal(hn, "f64>=") ||
            al_equal(hn, "f64=") ||
            al_equal(hn, "f64p") ||
            al_equal(hn, "futurep") ||
            al_equal(hn, "f64-vecp") ||
            al_equal(hn, "f32-vecp"));
        }
        case int64_t{101}:
        {
          return (al_equal(hn, "eq") || al_equal(hn, "equal"));
        }
        case int64_t{110}:
        {
          return (al_equal(hn, "null") || al_equal(hn, "not") || al_equal(hn, "numberp"));
        }
        case int64_t{112}:
        {
          return (al_equal(hn, "pairp") || al_equal(hn, "pidp"));
        }
        case int64_t{115}:
        {
          return (al_equal(hn, "symbolp") || al_equal(hn, "stringp"));
        }
        case int64_t{118}:
        {
          return al_equal(hn, "vecp");
        }
        case int64_t{109}:
        {
          return (al_equal(hn, "mapp") || al_equal(hn, "map-has"));
        }
        case int64_t{104}:
        {
          return al_equal(hn, "has");
        }
        case int64_t{105}:
        {
          return (al_equal(hn, "i64-vecp") || al_equal(hn, "i32-vecp"));
        }
        case int64_t{117}:
        {
          return al_equal(hn, "u8-vecp");
        }
        default: break;
      }
    }
    return false;
  }
}

/// Determine whether an expression statically produces an Erlang boolean so `al_truthy(...)` wrapping can be omitted.
[[nodiscard]] AlVal xar_erl_static_bool_p(auto expr, auto env) {
  if (al_eq(expr, true)) {
    return al_is_null(al_get(xar_erl_env_rmap(env), "t"));
  } else if (!al_is_pair(expr)) {
    return nullptr;
  } else if (!al_is_sym(al_head(expr))) {
    return nullptr;
  } else {
    const auto hn = al_str(al_head(expr));
    if (!(al_is_null(al_get(xar_erl_env_rmap(env), hn)))) {
      return nullptr;
    } else if (al_truthy(xar_str_eq2(hn, "and", "or"))) {
      return al_and(
        xar_proper_list_p(al_tail(expr)),
        [&]() -> AlVal {
          return xar_erl_all_static_bool_p(al_tail(expr), env);
        }
      );
    } else {
      return xar_erl_bool_head_p(hn);
    }
  }
}

/// Check that every operand in an `and`/`or` argument list is statically boolean so Erlang `andalso`/`orelse` suffices.
[[nodiscard]] AlVal xar_erl_all_static_bool_p(auto xs, auto env) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_truthy(xar_erl_static_bool_p(al_head(xs), env))) {
    return xar_erl_all_static_bool_p(al_tail(xs), env);
  } else {
    return nullptr;
  }
}

/// Zero-allocation check whether an Alien operator lowers to a legal Erlang `when` guard expression in value position.
// local
[[nodiscard]] bool xar_erl_guard_op_p(std::string hn) {
  if (al_len(hn) == int64_t{0}) {
    return false;
  } else {
    const auto xar_case_k = al_at_c<0>(hn);
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{60}:
        {
          return (al_equal(hn, "<") || al_equal(hn, "<="));
        }
        case int64_t{62}:
        {
          return (al_equal(hn, ">") || al_equal(hn, ">="));
        }
        case int64_t{61}:
        {
          return al_equal(hn, "=");
        }
        case int64_t{43}:
        {
          return al_equal(hn, "+");
        }
        case int64_t{45}:
        {
          return al_equal(hn, "-");
        }
        case int64_t{42}:
        {
          return al_equal(hn, "*");
        }
        case int64_t{101}:
        {
          return (al_equal(hn, "eq") || al_equal(hn, "equal"));
        }
        case int64_t{102}:
        {
          return (al_equal(hn, "fx<") ||
            al_equal(hn, "fx<=") ||
            al_equal(hn, "fx>") ||
            al_equal(hn, "fx>=") ||
            al_equal(hn, "fx=") ||
            al_equal(hn, "f64<") ||
            al_equal(hn, "f64>") ||
            al_equal(hn, "f64<=") ||
            al_equal(hn, "f64>=") ||
            al_equal(hn, "f64=") ||
            al_equal(hn, "f64+") ||
            al_equal(hn, "f64-") ||
            al_equal(hn, "f64*"));
        }
        default: break;
      }
    }
    return false;
  }
}

/// Zero-allocation check whether a unary predicate head maps directly to a 1-arg Erlang guard BIF.
// local
[[nodiscard]] bool xar_erl_guard_unary_pred_p(std::string hn) {
  return (al_equal(hn, "numberp") ||
    al_equal(hn, "f64p") ||
    al_equal(hn, "symbolp") ||
    al_equal(hn, "mapp") ||
    al_equal(hn, "pidp") ||
    al_equal(hn, "stringp"));
}

/// Recursively verify that every argument to a candidate Erlang guard operation is itself guard-safe
/// under the requested boolean-vs-value guard context.
[[nodiscard]] AlVal xar_erl_guard_args_safe_in_p(auto xs, auto env, auto bool_ctx) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs)) {
    return al_and(
      xar_erl_guard_safe_in_p(al_head(xs), env, bool_ctx),
      [&]() -> AlVal {
        return xar_erl_guard_args_safe_in_p(al_tail(xs), env, bool_ctx);
      }
    );
  } else {
    return nullptr;
  }
}

/// Check whether an expression is safe in an Erlang `when` guard under `bool-ctx` (`t` for top-level
/// boolean guard position where `not`/`and`/`or` lower directly; `nil` for value position).
[[nodiscard]] AlVal xar_erl_guard_safe_in_p(auto expr, auto env, auto bool_ctx) {
  if (al_is_null(expr) ||
    al_eq(expr, true) ||
    al_is_int(expr) ||
    al_is_f64(expr) ||
    al_is_str(expr)) {
    return true;
  } else if (al_is_sym(expr)) {
    return (!(al_is_null(al_get(xar_erl_env_rmap(env), al_str(expr)))));
  } else if (al_is_pair(expr) && al_is_sym(al_head(expr))) {
    const auto hn = al_str(al_head(expr));
    const auto args = al_tail(expr);
    if (al_equal(hn, "quote")) {
      return true;
    } else if (!(al_is_null(al_get(xar_erl_env_rmap(env), hn)))) {
      return nullptr;
    } else if (al_equal(hn, "not")) {
      return al_and(
        bool_ctx,
        [&]() -> AlVal {
          return al_and(
            (xar_proper_list_len(args) == int64_t{1}),
            [&]() -> AlVal {
              return xar_erl_guard_safe_in_p(al_head(args), env, true);
            }
          );
        }
      );
    } else if (al_truthy(xar_str_eq2(hn, "and", "or"))) {
      return al_and(
        bool_ctx,
        [&]() -> AlVal {
          return al_and(
            xar_proper_list_p(args),
            [&]() -> AlVal {
              return xar_erl_guard_args_safe_in_p(args, env, true);
            }
          );
        }
      );
    } else if (al_equal(hn, "null") || al_equal(hn, "pairp") || al_equal(hn, "vecp")) {
      return al_and(
        (xar_proper_list_len(args) == int64_t{1}),
        [&]() -> AlVal {
          return al_and(
            xar_atom_expr_p(al_head(args)),
            [&]() -> AlVal {
              return xar_erl_guard_safe_in_p(al_head(args), env, nullptr);
            }
          );
        }
      );
    } else if (xar_erl_guard_unary_pred_p(hn)) {
      return al_and(
        (xar_proper_list_len(args) == int64_t{1}),
        [&]() -> AlVal {
          return xar_erl_guard_safe_in_p(al_head(args), env, nullptr);
        }
      );
    } else if (xar_erl_guard_op_p(hn) && al_truthy(xar_proper_list_p(args))) {
      return xar_erl_guard_args_safe_in_p(args, env, nullptr);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Check whether a `:when` guard expression can be emitted directly in an Erlang `when` clause without
/// violating BEAM guard restrictions.
[[nodiscard]] AlVal xar_erl_guard_safe_p(auto expr, auto env) {
  return xar_erl_guard_safe_in_p(expr, env, true);
}

/// Render a boolean condition expression (always evaluates to true/false)
[[nodiscard]] std::tuple<AlVal, AlVal> xar_erl_cond_list(auto xs, auto env, auto stbl, auto acc) {
  if (al_is_null(xs)) {
    return std::make_tuple(al_reverse(acc), xar_erl_env_used(env));
  } else {
    const auto [s, u1] = xar_erl_cond(al_head(xs), env, stbl);
    return xar_erl_cond_list(al_tail(xs), xar_erl_env_with_used(env, u1), stbl, al_cons(s, acc));
  }
}

/// Render an expression in Erlang boolean context using `not`/`andalso`/`orelse` and wrapping non-booleans in `al_truthy(...)`.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_erl_cond(auto expr, auto env, auto stbl) {
  const auto hn = al_if((al_is_pair(expr) && al_is_sym(al_head(expr))), [&]() { return al_str(al_head(expr)); }, [&]() { return ""; });
  const auto local = (!(al_is_null(al_get(xar_erl_env_rmap(env), hn))));
  const auto args = al_if(al_is_pair(expr), [&]() { return al_tail(expr); }, [&]() { return nullptr; });
  const auto n = xar_proper_list_len(args);
  if (al_truthy(xar_t18_predicate_p(expr))) {
    return xar_erl_expr(expr, env, stbl, nullptr, int64_t{0});
  } else if ((!al_truthy(local)) && al_equal(hn, "not") && (n == int64_t{1})) {
    const auto [s, u1] = xar_erl_cond(al_head(args), env, stbl);
    return std::make_tuple(al_cat("(not ", s, ")"), u1);
  } else if ((!al_truthy(local)) && al_truthy(xar_str_eq2(hn, "and", "or")) && (n >= int64_t{2})) {
    const auto [parts, u1] = xar_erl_cond_list(args, env, stbl, nullptr);
    const auto op = (al_equal(hn, "and") ? "andalso" : "orelse");
    return std::make_tuple(xar_fmt_bin_chain(parts, op, "    ", int64_t{96}), u1);
  } else {
    const auto [s, u1] = xar_erl_expr(expr, env, stbl, nullptr, int64_t{0});
    if (al_truthy(xar_erl_static_bool_p(expr, env))) {
      return std::make_tuple(s, u1);
    } else {
      return std::make_tuple(al_cat("al_truthy(", s, ")"), u1);
    }
  }
}

/// Render each operand of an `and`/`or` guard list in BEAM-legal Erlang `when` guard context.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_erl_guard_expr_list(auto xs, auto env, auto stbl, auto acc) {
  if (al_is_null(xs)) {
    return std::make_tuple(al_reverse(acc), xar_erl_env_used(env));
  } else {
    const auto [s, u1] = xar_erl_guard_expr(al_head(xs), env, stbl);
    return xar_erl_guard_expr_list(
      al_tail(xs),
      xar_erl_env_with_used(env, u1),
      stbl,
      al_cons(s, acc)
    );
  }
}

/// Render a guard-safe expression in Erlang `when` context without ever calling local `al_truthy(...)`,
/// using inline `((X =/= nil) andalso (X =/= false))` for non-statically-boolean subexpressions.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_erl_guard_expr(auto expr, auto env, auto stbl) {
  const auto hn = al_if((al_is_pair(expr) && al_is_sym(al_head(expr))), [&]() { return al_str(al_head(expr)); }, [&]() { return ""; });
  const auto local = (!(al_is_null(al_get(xar_erl_env_rmap(env), hn))));
  const auto args = al_if(al_is_pair(expr), [&]() { return al_tail(expr); }, [&]() { return nullptr; });
  const auto n = xar_proper_list_len(args);
  if ((!al_truthy(local)) && al_equal(hn, "not") && (n == int64_t{1})) {
    const auto [s, u1] = xar_erl_guard_expr(al_head(args), env, stbl);
    return std::make_tuple(al_cat("(not ", s, ")"), u1);
  } else if ((!al_truthy(local)) && al_equal(hn, "and") && (n == int64_t{0})) {
    return std::make_tuple("true", xar_erl_env_used(env));
  } else if ((!al_truthy(local)) && al_equal(hn, "or") && (n == int64_t{0})) {
    return std::make_tuple("false", xar_erl_env_used(env));
  } else if ((!al_truthy(local)) && al_truthy(xar_str_eq2(hn, "and", "or")) && (n == int64_t{1})) {
    return xar_erl_guard_expr(al_head(args), env, stbl);
  } else if ((!al_truthy(local)) && al_truthy(xar_str_eq2(hn, "and", "or")) && (n >= int64_t{2})) {
    const auto [parts, u1] = xar_erl_guard_expr_list(args, env, stbl, nullptr);
    const auto op = (al_equal(hn, "and") ? " andalso " : " orelse ");
    return std::make_tuple(al_cat("(", al_string_join(parts, op), ")"), u1);
  } else {
    const auto [s, u1] = xar_erl_expr(expr, env, stbl, nullptr, int64_t{0});
    if (al_truthy(xar_erl_static_bool_p(expr, env))) {
      return std::make_tuple(s, u1);
    } else {
      return std::make_tuple(al_cat("((", s, " =/= nil) andalso (", s, " =/= false))"), u1);
    }
  }
}

/// Compute the Cartesian expansion of a pattern argument list so nested `(or ...)` patterns flatten into separate Erlang clauses.
[[nodiscard]] AlVal xar_erl_pat_expand_list(auto pats, auto acc) {
  if (!al_is_pair(pats)) {
    return al_list(al_reverse(acc));
  } else {
    const auto alts = xar_erl_expand_or_pat(al_head(pats));
    return xar_erl_pat_expand_list_alts(alts, al_tail(pats), acc, nullptr);
  }
}

/// Helper folding each alternative of a head sub-pattern across the expanded tails of the remaining pattern arguments.
[[nodiscard]] AlVal xar_erl_pat_expand_list_alts(auto alts, auto rem, auto acc, auto out) {
  if (al_is_null(alts)) {
    return out;
  } else {
    const auto sub = xar_erl_pat_expand_list(rem, al_cons(al_head(alts), acc));
    return xar_erl_pat_expand_list_alts(al_tail(alts), rem, acc, xar_append_fast(out, sub));
  }
}

/// Flatten all branches of an `(or p1 p2 ...)` pattern into a single list of expanded alternative patterns.
[[nodiscard]] AlVal xar_erl_expand_or_list(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xar_erl_expand_or_list(
      al_tail(xs),
      xar_append_fast(acc, xar_erl_expand_or_pat(al_head(xs)))
    );
  }
}

/// Expand any `(or ...)` sub-patterns inside an Alien pattern into a list of concrete patterns Erlang `case`/`receive` accepts.
[[nodiscard]] AlVal xar_erl_expand_or_pat(auto pat) {
  if (!al_is_pair(pat)) {
    return al_list(pat);
  } else if (al_is_sym(al_head(pat)) &&
    (al_eq(al_head(pat), al_sym("quote")) || al_eq(al_head(pat), al_sym("__xa_vec_lit")))) {
    return al_list(pat);
  } else if (al_is_sym(al_head(pat)) &&
    al_eq(al_head(pat), al_sym("or")) &&
    al_truthy(xar_proper_list_p(al_tail(pat)))) {
    if (al_is_null(al_tail(pat))) {
      return al_list(al_sym("_"));
    } else {
      return xar_erl_expand_or_list(al_tail(pat), nullptr);
    }
  } else if (al_is_sym(al_head(pat)) && al_truthy(xar_proper_list_p(al_tail(pat)))) {
    const auto arg_lists = xar_erl_pat_expand_list(al_tail(pat), nullptr);
    return xar_erl_prepend_head(al_head(pat), arg_lists, nullptr);
  } else {
    return al_list(pat);
  }
}

/// Re-attach a constructor head symbol to each expanded argument tuple produced by `(or ...)` pattern expansion.
[[nodiscard]] AlVal xar_erl_prepend_head(auto hd, auto arg_lists, auto acc) {
  if (al_is_null(arg_lists)) {
    return al_reverse(acc);
  } else {
    return xar_erl_prepend_head(
      hd,
      al_tail(arg_lists),
      al_cons(al_cons(hd, al_head(arg_lists)), acc)
    );
  }
}

/// Render a sequence of sub-patterns into Erlang patterns while threading pattern-local variable bindings for non-linear checks.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_erl_pat_list(auto pats, auto env, auto stbl, auto is_adt, auto pvars, auto acc) {
  if (!al_is_pair(pats)) {
    return std::make_tuple(al_reverse(acc), env, pvars);
  } else {
    const auto [ps, env1, pv1] = xar_erl_render_pat(al_head(pats), env, stbl, is_adt, pvars);
    return xar_erl_pat_list(al_tail(pats), env1, stbl, is_adt, pv1, al_cons(ps, acc));
  }
}

/// Render struct pattern fields as Erlang `#rec{field = Pat}` matches, omitting wildcard `_` slots.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_erl_pat_struct_fields(auto fields, auto args, auto env, auto stbl, auto is_adt, auto pvars, auto kw, auto acc) {
  if ((!al_is_pair(fields)) || (!al_is_pair(args))) {
    return std::make_tuple(al_reverse(acc), env, pvars);
  } else {
    const auto fname = xar_erl_atom_ident(al_str(al_head(fields)), kw);
    const auto apat = al_head(args);
    if (al_is_sym(apat) && al_equal(al_str(apat), "_")) {
      return xar_erl_pat_struct_fields(
        al_tail(fields),
        al_tail(args),
        env,
        stbl,
        is_adt,
        pvars,
        kw,
        acc
      );
    } else {
      const auto [ps, env1, pv1] = xar_erl_render_pat(apat, env, stbl, is_adt, pvars);
      return xar_erl_pat_struct_fields(
        al_tail(fields),
        al_tail(args),
        env1,
        stbl,
        is_adt,
        pv1,
        kw,
        al_cons(al_cat(fname, " = ", ps), acc)
      );
    }
  }
}

/// Render an Alien pattern (literals, variables, cons/list/vec, ADT tagged tuples, or `#record{}`) into native Erlang pattern syntax.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_erl_render_pat(auto pat, auto env, auto stbl, auto is_adt, auto pvars) {
  const auto kw = xar_erl_env_kw(env);
  if (al_is_null(pat)) {
    return std::make_tuple("nil", env, pvars);
  } else if (al_eq(pat, true)) {
    return std::make_tuple((al_truthy(is_adt) ? "_" : "true"), env, pvars);
  } else if (al_is_int(pat)) {
    return std::make_tuple(al_str(pat), env, pvars);
  } else if (al_is_f64(pat)) {
    return std::make_tuple(xar_erl_f64_lit(pat), env, pvars);
  } else if (al_is_str(pat)) {
    return std::make_tuple(xar_erl_escape_str(pat), env, pvars);
  } else if (al_is_sym(pat)) {
    const auto nm = al_str(pat);
    if (al_equal(nm, "_")) {
      return std::make_tuple("_", env, pvars);
    } else if (al_equal(nm, "nil")) {
      return std::make_tuple("nil", env, pvars);
    } else if (al_equal(nm, "t")) {
      return std::make_tuple((al_truthy(is_adt) ? "_" : "true"), env, pvars);
    } else if (al_truthy(xar_adt_zero_field_in_p(pat, env, stbl))) {
      const auto [_ak, _bk, vmem, _tm] = xar_resolve_adt_var(nm, env, stbl);
      return std::make_tuple(al_cat("{", xar_erl_adt_tag(vmem, kw), "}"), env, pvars);
    } else if (!(al_is_null(al_get(pvars, nm)))) {
      return std::make_tuple(al_get(pvars, nm), env, pvars);
    } else {
      const auto [vnm, env1] = xar_erl_alloc_var(pat, env);
      return std::make_tuple(vnm, env1, al_put(pvars, nm, vnm));
    }
  } else if (!al_is_pair(pat)) {
    return std::make_tuple("_", env, pvars);
  } else if (al_is_sym(al_head(pat)) && al_eq(al_head(pat), al_sym("quote"))) {
    return std::make_tuple(xar_erl_render_quote(
      al_if(al_is_pair(al_tail(pat)), [&]() { return al_head(al_tail(pat)); }, [&]() { return nullptr; }),
      kw
    ), env, pvars);
  } else if (al_is_sym(al_head(pat)) && al_eq(al_head(pat), al_sym("__xa_vec_lit"))) {
    const auto [els, env1, pv1] = xar_erl_pat_list(al_tail(pat), env, stbl, is_adt, pvars, nullptr);
    return std::make_tuple(al_cat("{al_vec, [", al_string_join(els, ", "), "]}"), env1, pv1);
  } else if (al_is_sym(al_head(pat))) {
    const auto hn = al_str(al_head(pat));
    const auto args = al_tail(pat);
    if (al_equal(hn, "cons") && (xar_proper_list_len(args) == int64_t{2})) {
      const auto [hs, env1, pv1] = xar_erl_render_pat(al_head(args), env, stbl, is_adt, pvars);
      const auto [ts, env2, pv2] = xar_erl_render_pat(al_head(al_tail(args)), env1, stbl, is_adt, pv1);
      return std::make_tuple(al_cat("[", hs, " | ", ts, "]"), env2, pv2);
    } else if (al_equal(hn, "list")) {
      const auto [els, env1, pv1] = xar_erl_pat_list(args, env, stbl, is_adt, pvars, nullptr);
      return std::make_tuple(al_cat("[", al_string_join(els, ", "), "]"), env1, pv1);
    } else if (al_equal(hn, "vec")) {
      const auto [els, env1, pv1] = xar_erl_pat_list(args, env, stbl, is_adt, pvars, nullptr);
      return std::make_tuple(al_cat("{al_vec, [", al_string_join(els, ", "), "]}"), env1, pv1);
    } else if (al_truthy(xar_adt_ctor_head_p(hn, env, stbl))) {
      const auto [_ak, _bk, vmem, _tm] = xar_resolve_adt_var(hn, env, stbl);
      const auto [els, env1, pv1] = xar_erl_pat_list(args, env, stbl, is_adt, pvars, nullptr);
      const auto tag = xar_erl_adt_tag(vmem, kw);
      if (al_is_null(els)) {
        return std::make_tuple(al_cat("{", tag, "}"), env1, pv1);
      } else {
        return std::make_tuple(al_cat("{", tag, ", ", al_string_join(els, ", "), "}"), env1, pv1);
      }
    } else if (al_truthy(xar_stbl_has_in_p(hn, env, stbl))) {
      const auto rname = xar_erl_struct_rec_name(hn, env, stbl);
      const auto fields = xar_stbl_get_fields_in(hn, env, stbl);
      const auto [fls, env1, pv1] = xar_erl_pat_struct_fields(fields, args, env, stbl, is_adt, pvars, kw, nullptr);
      return std::make_tuple(al_cat("#", rname, "{", al_string_join(fls, ", "), "}"), env1, pv1);
    } else {
      return std::make_tuple("_", env, pvars);
    }
  } else {
    return std::make_tuple("_", env, pvars);
  }
}

/// Render a list of argument expressions into Erlang expression strings while threading the used-variable set.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_erl_expr_list(auto xs, auto env, auto stbl, auto acc) {
  if (al_is_null(xs)) {
    return std::make_tuple(al_reverse(acc), xar_erl_env_used(env));
  } else if (al_is_pair(xs)) {
    const auto [s, u1] = xar_erl_expr(al_head(xs), env, stbl, nullptr, int64_t{0});
    return xar_erl_expr_list(al_tail(xs), xar_erl_env_with_used(env, u1), stbl, al_cons(s, acc));
  } else {
    const auto [s, u1] = xar_erl_expr(xs, env, stbl, nullptr, int64_t{0});
    return std::make_tuple(al_reverse(al_cons(s, acc)), u1);
  }
}

/// Left-fold rendered operands with an Erlang binary infix operator, parenthesizing each step to preserve Lisp precedence.
[[nodiscard]] AlVal xar_erl_fold_bin(auto op, auto vals, auto acc) {
  if (al_is_null(vals)) {
    return acc;
  } else {
    return xar_erl_fold_bin(op, al_tail(vals), al_cat("(", acc, " ", op, " ", al_head(vals), ")"));
  }
}

/// Expand 2+ comparison operands into pairwise Erlang `andalso`-chained comparisons.
[[nodiscard]] AlVal xar_erl_fold_cmp(auto op, auto vals, auto acc) {
  if (al_is_null(vals) || al_is_null(al_tail(vals))) {
    if (al_is_null(acc)) {
      return "true";
    } else if (al_is_null(al_tail(acc))) {
      return al_head(acc);
    } else {
      return al_cat("(", al_string_join(al_reverse(acc), " andalso "), ")");
    }
  } else {
    return xar_erl_fold_cmp(
      op,
      al_tail(vals),
      al_cons(al_cat("(", al_head(vals), " ", op, " ", al_head(al_tail(vals)), ")"), acc)
    );
  }
}

/// Map Alien arithmetic and bitwise primitives to Erlang infix operators (`+`, `-`, `*`, `/`, `band`, `bor`, `bxor`, `bsl`, `bsr`).
[[nodiscard]] AlVal xar_erl_infix_op(auto hn) {
  if (al_equal(hn, "+") || al_equal(hn, "fx+") || al_equal(hn, "f64+")) {
    return "+";
  } else if (al_equal(hn, "-") || al_equal(hn, "fx-") || al_equal(hn, "f64-")) {
    return "-";
  } else if (al_equal(hn, "*") || al_equal(hn, "fx*") || al_equal(hn, "f64*")) {
    return "*";
  } else if (al_equal(hn, "f64/")) {
    return "/";
  } else if (al_equal(hn, "fxand")) {
    return "band";
  } else if (al_equal(hn, "fxor")) {
    return "bor";
  } else if (al_equal(hn, "fxxor")) {
    return "bxor";
  } else if (al_equal(hn, "fxshl")) {
    return "bsl";
  } else if (al_equal(hn, "fxshr")) {
    return "bsr";
  } else {
    return nullptr;
  }
}

/// Map Alien ordering and equality primitives to Erlang comparison operators (`<`, `=<`, `>`, `>=`, `==`, `=:=`).
[[nodiscard]] AlVal xar_erl_cmp_op(auto hn) {
  if (al_equal(hn, "<") || al_equal(hn, "fx<") || al_equal(hn, "f64<")) {
    return "<";
  } else if (al_equal(hn, "<=") || al_equal(hn, "fx<=") || al_equal(hn, "f64<=")) {
    return "=<";
  } else if (al_equal(hn, ">") || al_equal(hn, "fx>") || al_equal(hn, "f64>")) {
    return ">";
  } else if (al_equal(hn, ">=") || al_equal(hn, "fx>=") || al_equal(hn, "f64>=")) {
    return ">=";
  } else if (al_equal(hn, "=") || al_equal(hn, "f64=")) {
    return "==";
  } else if (al_equal(hn, "fx=") || al_equal(hn, "eq") || al_equal(hn, "equal")) {
    return "=:=";
  } else {
    return nullptr;
  }
}

/// Render sequence of expressions (progn / body). If in-seq is nil and >1 expr, wrap in begin..end.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_erl_render_seq_items(auto exprs, auto env, auto stbl, auto lvl, auto acc) {
  if (!al_is_pair(exprs)) {
    return std::make_tuple(al_reverse(acc), xar_erl_env_used(env));
  } else {
    const auto is_last = (!al_is_pair(al_tail(exprs)));
    const auto [s, u1] = xar_erl_expr(al_head(exprs), env, stbl, is_last, lvl);
    return xar_erl_render_seq_items(
      al_tail(exprs),
      xar_erl_env_with_used(env, u1),
      stbl,
      lvl,
      al_cons(s, acc)
    );
  }
}

/// Render a sequence of expressions as comma-separated Erlang statements, wrapping multi-expression bodies in `begin ... end` when needed.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_erl_render_body(auto exprs, auto env, auto stbl, auto in_seq, auto lvl) {
  const auto pad = xar_indent(lvl);
  if (!al_is_pair(exprs)) {
    return std::make_tuple("nil", xar_erl_env_used(env));
  } else if (!al_is_pair(al_tail(exprs))) {
    return xar_erl_expr(al_head(exprs), env, stbl, in_seq, lvl);
  } else {
    const auto [items, u1] = xar_erl_render_seq_items(
      exprs,
      env,
      stbl,
      al_if(al_truthy(in_seq), [&]() { return lvl; }, [&]() { return al_fx_add(lvl, int64_t{1}); }),
      nullptr
    );
    const auto sep = al_cat(",\n", xar_indent(al_if(al_truthy(in_seq), [&]() { return lvl; }, [&]() { return al_fx_add(lvl, int64_t{1}); })));
    if (al_truthy(in_seq)) {
      return std::make_tuple(al_string_join(items, sep), u1);
    } else {
      return std::make_tuple(al_cat("begin\n", xar_indent(al_fx_add(lvl, int64_t{1})), al_string_join(items, sep), "\n", pad, "end"), u1);
    }
  }
}

/// let / par-let (parallel RHS evaluation in outer-env, fresh LHS vars)
[[nodiscard]] std::tuple<AlVal, AlVal> xar_erl_let_prep(auto bnds, auto outer_env, auto bind_env, auto stbl, auto lvl, auto acc) {
  if (al_is_null(bnds)) {
    return std::make_tuple(al_reverse(acc), bind_env);
  } else {
    const auto b = al_head(bnds);
    const auto lhs = al_if(al_is_pair(b), [&]() { return al_head(b); }, [&]() { return b; });
    const auto rhs = al_if((al_is_pair(b) && al_is_pair(al_tail(b))), [&]() { return al_head(al_tail(b)); }, [&]() { return nullptr; });
    const auto [rstr, u1] = xar_erl_expr(
      rhs,
      xar_erl_env_with_used(outer_env, xar_erl_env_used(bind_env)),
      stbl,
      nullptr,
      lvl
    );
    const auto benv1 = xar_erl_env_with_used(bind_env, u1);
    const auto [sym, _ht, _ty] = xar_split_let_lhs(lhs);
    const auto [nm, benv2] = xar_erl_alloc_var(sym, benv1);
    return xar_erl_let_prep(
      al_tail(bnds),
      outer_env,
      benv2,
      stbl,
      lvl,
      al_cons(al_cat(nm, " = ", rstr), acc)
    );
  }
}

/// Render `(let ...)` / `(par-let ...)` in Erlang by evaluating RHS forms in the outer scope before binding fresh LHS variables.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_erl_render_let(auto bnds, auto body, auto is_par, auto env, auto stbl, auto in_seq, auto lvl) {
  if (al_is_null(bnds) || (!al_truthy(xar_proper_list_p(bnds)))) {
    return xar_erl_render_body(body, env, stbl, in_seq, lvl);
  } else {
    const auto ilvl = al_if(al_truthy(in_seq), [&]() { return lvl; }, [&]() { return al_fx_add(lvl, int64_t{1}); });
    const auto [assigns, env2] = xar_erl_let_prep(bnds, env, env, stbl, ilvl, nullptr);
    const auto [bstr, u2] = xar_erl_render_body(body, env2, stbl, true, ilvl);
    const auto pad = xar_indent(ilvl);
    const auto sep = al_cat(",\n", pad);
    const auto cmt = al_if(al_truthy(is_par), [&]() { return al_cat("% par-let\n", pad); }, [&]() { return ""; });
    const auto seq = al_cat(cmt, al_string_join(assigns, sep), sep, bstr);
    if (al_truthy(in_seq)) {
      return std::make_tuple(seq, u2);
    } else {
      return std::make_tuple(al_cat("begin\n", pad, seq, "\n", xar_indent(lvl), "end"), u2);
    }
  }
}

/// let* (sequential bindings)
[[nodiscard]] std::tuple<AlVal, AlVal> xar_erl_letstar_loop(auto bnds, auto env, auto stbl, auto lvl, auto acc) {
  if (al_is_null(bnds)) {
    return std::make_tuple(al_reverse(acc), env);
  } else {
    const auto b = al_head(bnds);
    const auto lhs = al_if(al_is_pair(b), [&]() { return al_head(b); }, [&]() { return b; });
    const auto rhs = al_if((al_is_pair(b) && al_is_pair(al_tail(b))), [&]() { return al_head(al_tail(b)); }, [&]() { return nullptr; });
    const auto [rstr, u1] = xar_erl_expr(rhs, env, stbl, nullptr, lvl);
    const auto env1 = xar_erl_env_with_used(env, u1);
    const auto [sym, _ht, _ty] = xar_split_let_lhs(lhs);
    const auto [nm, env2] = xar_erl_alloc_var(sym, env1);
    return xar_erl_letstar_loop(
      al_tail(bnds),
      env2,
      stbl,
      lvl,
      al_cons(al_cat(nm, " = ", rstr), acc)
    );
  }
}

/// Render sequential `(let* ...)` bindings in Erlang, wrapping in `begin ... end` when outside a statement sequence.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_erl_render_letstar(auto bnds, auto body, auto env, auto stbl, auto in_seq, auto lvl) {
  if (al_is_null(bnds) || (!al_truthy(xar_proper_list_p(bnds)))) {
    return xar_erl_render_body(body, env, stbl, in_seq, lvl);
  } else {
    const auto ilvl = al_if(al_truthy(in_seq), [&]() { return lvl; }, [&]() { return al_fx_add(lvl, int64_t{1}); });
    const auto [assigns, env2] = xar_erl_letstar_loop(bnds, env, stbl, ilvl, nullptr);
    const auto [bstr, u2] = xar_erl_render_body(body, env2, stbl, true, ilvl);
    const auto pad = xar_indent(ilvl);
    const auto sep = al_cat(",\n", pad);
    const auto seq = al_cat(al_string_join(assigns, sep), sep, bstr);
    if (al_truthy(in_seq)) {
      return std::make_tuple(seq, u2);
    } else {
      return std::make_tuple(al_cat("begin\n", pad, seq, "\n", xar_indent(lvl), "end"), u2);
    }
  }
}

/// bind / mv-let (multiple values via {values, A, B, ...})
[[nodiscard]] std::tuple<AlVal, AlVal> xar_erl_bind_vars_loop(auto vars, auto env, auto acc) {
  if (al_is_null(vars)) {
    return std::make_tuple(al_reverse(acc), env);
  } else {
    const auto [sym, _ht, _ty] = xar_split_let_lhs(al_head(vars));
    const auto [nm, env1] = xar_erl_alloc_var(sym, env);
    return xar_erl_bind_vars_loop(al_tail(vars), env1, al_cons(nm, acc));
  }
}

/// Render `(mv-let ...)` / `(bind ...)` in Erlang by pattern-matching single results or `{values, ...}` tuples.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_erl_render_mvlet(auto vars, auto prod, auto body, auto env, auto stbl, auto in_seq, auto lvl) {
  const auto ilvl = al_if(al_truthy(in_seq), [&]() { return lvl; }, [&]() { return al_fx_add(lvl, int64_t{1}); });
  const auto [pstr, u1] = xar_erl_expr(prod, env, stbl, nullptr, ilvl);
  const auto env1 = xar_erl_env_with_used(env, u1);
  if (al_is_null(vars) || (!al_truthy(xar_proper_list_p(vars)))) {
    const auto [bstr, u2] = xar_erl_render_body(body, env1, stbl, true, ilvl);
    const auto pad = xar_indent(ilvl);
    const auto seq = al_cat("_ = ", pstr, ",\n", pad, bstr);
    if (al_truthy(in_seq)) {
      return std::make_tuple(seq, u2);
    } else {
      return std::make_tuple(al_cat("begin\n", pad, seq, "\n", xar_indent(lvl), "end"), u2);
    }
  } else {
    const auto [vnames, env2] = xar_erl_bind_vars_loop(vars, env1, nullptr);
    const auto [bstr, u2] = xar_erl_render_body(body, env2, stbl, true, ilvl);
    const auto pad = xar_indent(ilvl);
    const auto lhs = al_if(al_is_null(al_tail(vnames)), [&]() { return al_head(vnames); }, [&]() { return al_cat("{values, ", al_string_join(vnames, ", "), "}"); });
    const auto seq = al_cat(lhs, " = ", pstr, ",\n", pad, bstr);
    if (al_truthy(in_seq)) {
      return std::make_tuple(seq, u2);
    } else {
      return std::make_tuple(al_cat("begin\n", pad, seq, "\n", xar_indent(lvl), "end"), u2);
    }
  }
}

/// if / cond (using case ... of true -> ...; false -> ... end so ANY expression is valid!)
/// Cap Erlang nested-case indentation at 200 levels (800 spaces, above all real files) to prevent O(N^2) space DoS.
// local
[[nodiscard]] std::string xar_erl_indent(int64_t lvl) {
  return xar_indent(((lvl > int64_t{200}) ? int64_t{200} : lvl));
}

/// Tail-recursively prepend elements of REVS in reverse order onto TAIL.
// local
[[nodiscard]] XarStrlist xar_erl_rev_append(XarStrlist revs, XarStrlist tail) {
  if (al_is_null(revs)) {
    return tail;
  } else {
    return xar_erl_rev_append(al_tail(revs), al_cons(al_head(revs), tail));
  }
}

[[nodiscard]] AlVal xar_erl_fmt_branch(auto cpad, auto head, auto bstr, auto blvl) {
  if (al_truthy(xar_str_contains_p(bstr, "\n"))) {
    return al_cat(cpad, head, " ->\n", xar_erl_indent(al_narrow<int64_t>(blvl)), bstr);
  } else {
    return al_cat(cpad, head, " -> ", bstr);
  }
}

/// True when `(cond . cls)` is guaranteed to emit a multi-line `case ... of\n...\nend` expression.
// local
[[nodiscard]] bool xar_erl_cond_multiline_p(auto cls, auto env) {
  if (!al_is_pair(cls)) {
    return false;
  } else if (!al_is_pair(al_head(cls))) {
    return xar_erl_cond_multiline_p(al_tail(cls), env);
  } else {
    const auto tst = al_head(al_head(cls));
    return (!((al_eq(tst, true) && al_is_null(al_get(xar_erl_env_rmap(env), "t"))) ||
      (al_eq(tst, al_sym("else")) && al_is_null(al_get(xar_erl_env_rmap(env), "else"))) ||
      (al_is_pair(tst) &&
        al_eq(al_head(tst), al_sym("quote")) &&
        al_eq(al_head(al_tail(tst)), true))));
  }
}

/// Push an Erlang `if` branch (`true`/`false`), unpacking nested `if`/multiline `cond` in O(1) stack.
// local
[[nodiscard]] AlVal xar_erl_push_if_branch(std::string cpad, std::string head, auto expr, int64_t blvl, auto env, auto rest) {
  const auto ip = xar_if_parts(expr);
  if (!al_is_null(ip)) {
    return al_cons(std::vector<AlVal>{al_sym("raw"), al_cat(cpad, head, " ->\n", xar_erl_indent(blvl))}, al_cons(std::vector<AlVal>{
      al_sym("if-node"),
      al_at_c<0>(ip),
      al_at_c<1>(ip),
      al_at_c<2>(ip),
      blvl,
    }, rest));
  } else if (al_is_pair(expr) &&
    al_is_sym(al_head(expr)) &&
    al_eq(al_head(expr), al_sym("cond")) &&
    xar_erl_cond_multiline_p(al_tail(expr), env)) {
    return al_cons(std::vector<AlVal>{al_sym("raw"), al_cat(cpad, head, " ->\n", xar_erl_indent(blvl))}, al_cons(std::vector<AlVal>{al_sym("cond-node"), al_tail(expr), blvl}, rest));
  } else {
    return al_cons(std::vector<AlVal>{al_sym("branch"), cpad, head, expr, blvl}, rest);
  }
}

/// Tail-recursively render arbitrarily deep nested Erlang `if`/`cond` expressions in O(1) stack and O(N) time.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xar_erl_ifcond_loop(auto work, auto env, auto stbl, auto acc) {
  if (al_is_null(work)) {
    return std::make_tuple(al_bytes_concat(al_reverse(acc)), xar_erl_env_used(env));
  } else {
    const auto fr = al_head(work);
    const auto rem = al_tail(work);
    const auto tag = al_at_c<0>(fr);
    if (al_eq(tag, al_sym("raw"))) {
      return xar_erl_ifcond_loop(rem, env, stbl, al_cons(al_at_c<1>(fr), acc));
    } else if (al_eq(tag, al_sym("branch"))) {
      const auto [bstr, u1] = xar_erl_expr(al_at_c<3>(fr), env, stbl, true, al_at_c<4>(fr));
      return xar_erl_ifcond_loop(
        rem,
        xar_erl_env_with_used(env, u1),
        stbl,
        al_cons(xar_erl_fmt_branch(al_at_c<1>(fr), al_at_c<2>(fr), bstr, al_at_c<4>(fr)), acc)
      );
    } else if (al_eq(tag, al_sym("body"))) {
      const auto es = al_at_c<1>(fr);
      const auto lvl = al_at_c<2>(fr);
      if (al_is_pair(es) && al_is_null(al_tail(es))) {
        const auto e = al_head(es);
        const auto ip = xar_if_parts(e);
        if (!al_is_null(ip)) {
          return xar_erl_ifcond_loop(
            al_cons(std::vector<AlVal>{
              al_sym("if-node"),
              al_at_c<0>(ip),
              al_at_c<1>(ip),
              al_at_c<2>(ip),
              lvl,
            }, rem),
            env,
            stbl,
            acc
          );
        } else if (al_is_pair(e) && al_is_sym(al_head(e)) && al_eq(al_head(e), al_sym("cond"))) {
          return xar_erl_ifcond_loop(
            al_cons(std::vector<AlVal>{al_sym("cond-node"), al_tail(e), lvl}, rem),
            env,
            stbl,
            acc
          );
        } else {
          const auto [bstr, u1] = xar_erl_render_body(es, env, stbl, true, lvl);
          return xar_erl_ifcond_loop(rem, xar_erl_env_with_used(env, u1), stbl, al_cons(bstr, acc));
        }
      } else {
        const auto [bstr, u1] = xar_erl_render_body(es, env, stbl, true, lvl);
        return xar_erl_ifcond_loop(rem, xar_erl_env_with_used(env, u1), stbl, al_cons(bstr, acc));
      }
    } else if (al_eq(tag, al_sym("if-node"))) {
      const auto tst = al_at_c<1>(fr);
      const auto thn = al_at_c<2>(fr);
      const auto els = al_at_c<3>(fr);
      const auto lvl = al_at_c<4>(fr);
      const auto [cstr, u1] = xar_erl_cond(tst, env, stbl);
      const auto env1 = xar_erl_env_with_used(env, u1);
      const auto blvl = al_fx_add(lvl, int64_t{2});
      const auto pad = xar_erl_indent(lvl);
      const auto cpad = xar_erl_indent(al_fx_add(lvl, int64_t{1}));
      const auto w1 = xar_erl_push_if_branch(
        cpad,
        "false",
        els,
        blvl,
        env1,
        al_cons(std::vector<AlVal>{al_sym("raw"), al_cat("\n", pad, "end")}, rem)
      );
      const auto w2 = xar_erl_push_if_branch(
        cpad,
        "true",
        thn,
        blvl,
        env1,
        al_cons(std::vector<AlVal>{al_sym("raw"), ";\n"}, w1)
      );
      return xar_erl_ifcond_loop(
        w2,
        env1,
        stbl,
        al_cons(al_cat("case ", xar_indent_cont(cstr, pad), " of\n"), acc)
      );
    } else {
      const auto clauses = al_at_c<1>(fr);
      const auto lvl = al_at_c<2>(fr);
      if (!al_is_pair(clauses)) {
        return xar_erl_ifcond_loop(rem, env, stbl, al_cons("nil", acc));
      } else {
        const auto cl = al_head(clauses);
        const auto crem = al_tail(clauses);
        if (!al_is_pair(cl)) {
          return xar_erl_ifcond_loop(
            al_cons(std::vector<AlVal>{al_sym("cond-node"), crem, lvl}, rem),
            env,
            stbl,
            acc
          );
        } else {
          const auto test = al_head(cl);
          const auto body = al_tail(cl);
          if ((al_eq(test, true) && al_is_null(al_get(xar_erl_env_rmap(env), "t"))) ||
            (al_eq(test, al_sym("else")) && al_is_null(al_get(xar_erl_env_rmap(env), "else"))) ||
            (al_is_pair(test) &&
              al_eq(al_head(test), al_sym("quote")) &&
              al_eq(al_head(al_tail(test)), true))) {
            if (al_is_null(body)) {
              return xar_erl_ifcond_loop(rem, env, stbl, al_cons("true", acc));
            } else {
              return xar_erl_ifcond_loop(
                al_cons(std::vector<AlVal>{al_sym("body"), body, lvl}, rem),
                env,
                stbl,
                acc
              );
            }
          } else if (al_is_null(body)) {
            const auto [ts, u1] = xar_erl_expr(test, env, stbl, nullptr, int64_t{0});
            const auto [vnm, env1] = xar_erl_fresh_tmp("AlCond", xar_erl_env_with_used(env, u1));
            const auto pad = xar_erl_indent(lvl);
            const auto cpad = xar_erl_indent(al_fx_add(lvl, int64_t{1}));
            return xar_erl_ifcond_loop(
              al_cons(std::vector<AlVal>{al_sym("cond-node"), crem, al_fx_add(lvl, int64_t{1})}, al_cons(std::vector<AlVal>{al_sym("raw"), al_cat("\n", pad, "end")}, rem)),
              env1,
              stbl,
              al_cons(al_cat("case ", ts, " of\n", cpad, vnm, " when ", vnm, " =/= nil, ", vnm, " =/= false -> ", vnm, ";\n", cpad, "_ -> "), acc)
            );
          } else {
            const auto [cstr, u1] = xar_erl_cond(test, env, stbl);
            const auto env1 = xar_erl_env_with_used(env, u1);
            const auto clvl = al_fx_add(lvl, int64_t{1});
            const auto pad = xar_erl_indent(lvl);
            const auto cpad = xar_erl_indent(al_fx_add(lvl, int64_t{1}));
            return xar_erl_ifcond_loop(
              al_cons(std::vector<AlVal>{al_sym("body"), body, clvl}, al_cons(std::vector<AlVal>{al_sym("raw"), al_cat(";\n", cpad, "false -> ")}, al_cons(std::vector<AlVal>{al_sym("cond-node"), crem, clvl}, al_cons(std::vector<AlVal>{al_sym("raw"), al_cat("\n", pad, "end")}, rem)))),
              env1,
              stbl,
              al_cons(al_cat("case ", xar_indent_cont(cstr, pad), " of\n", cpad, "true -> "), acc)
            );
          }
        }
      }
    }
  }
}

/// Render `(if ...)` as an Erlang `case <cond> of true -> ...; false -> ... end` in O(1) stack and O(N) time.
[[nodiscard]] AlVal xar_erl_render_if(auto tst, auto thn, auto els, auto env, auto stbl, auto lvl) {
  return xar_erl_ifcond_loop(
    al_list(std::vector<AlVal>{al_sym("if-node"), tst, thn, els, lvl}),
    env,
    stbl,
    nullptr
  );
}

/// Render `(cond ...)` clauses as nested Erlang `case` expressions in O(1) stack and O(N) time.
[[nodiscard]] AlVal xar_erl_render_cond_loop(auto clauses, auto env, auto stbl, auto lvl) {
  return xar_erl_ifcond_loop(
    al_list(std::vector<AlVal>{al_sym("cond-node"), clauses, lvl}),
    env,
    stbl,
    nullptr
  );
}

/// Format an Erlang delimited list or argument list (never emitting a trailing comma) aligned to indent LVL.
[[nodiscard]] std::string xar_erl_fmt_delim(std::string open, std::string close, XarStrlist items, int64_t lvl, int64_t limit) {
  return xar_indent_cont(
    xar_fmt_delim(open, close, items, "    ", nullptr, limit),
    xar_erl_indent(lvl)
  );
}

/// Find the index right after the last non-static-bool operand in an `and`/`or` list (O(N), tail-recursive).
// local
[[nodiscard]] int64_t xar_erl_bool_tail_start(auto xs, auto env, int64_t idx, int64_t last_nb) {
  if (!al_is_pair(xs)) {
    return al_fx_add(last_nb, int64_t{1});
  } else {
    const auto nxt = (al_truthy(xar_erl_static_bool_p(al_head(xs), env)) ? last_nb : idx);
    return xar_erl_bool_tail_start(al_tail(xs), env, al_fx_add(idx, int64_t{1}), nxt);
  }
}

/// Assemble outer multiline `and`/`or` frames in O(N) using prefix/reversed-suffix lists and one bytes-concat.
// local
[[nodiscard]] std::string xar_erl_andor_ml_fold(auto frames, std::string mid, XarStrlist pfxs, XarStrlist rev_sfxs) {
  if (al_is_null(frames)) {
    return al_bytes_concat(al_append(pfxs, al_cons(mid, al_reverse(rev_sfxs))));
  } else {
    const auto fr = al_head(frames);
    const auto kind = al_at_c<0>(fr);
    const auto a = al_at_c<1>(fr);
    const auto b = al_at_c<2>(fr);
    const auto pad = al_at_c<3>(fr);
    const auto cpad = al_at_c<4>(fr);
    const auto bpad = al_at_c<5>(fr);
    if (al_eq(kind, al_sym("and"))) {
      return xar_erl_andor_ml_fold(
        al_tail(frames),
        mid,
        al_cons(al_cat("case ", xar_indent_cont(a, pad), " of\n", cpad, "true ->\n", bpad), pfxs),
        al_cons(al_cat(";\n", cpad, "false -> nil\n", pad, "end"), rev_sfxs)
      );
    } else {
      return xar_erl_andor_ml_fold(
        al_tail(frames),
        mid,
        al_cons(al_cat("case ", a, " of\n", cpad, b, " when ", b, " =/= nil, ", b, " =/= false -> ", b, ";\n", cpad, "_ ->\n", bpad), pfxs),
        al_cons(al_cat("\n", pad, "end"), rev_sfxs)
      );
    }
  }
}

/// Tail-recursively fold inner `and`/`or` frames inline while <= 96 chars with no newline, then switch to O(N) multiline assembly.
// local
[[nodiscard]] std::string xar_erl_andor_fold(auto frames, std::string acc) {
  if (al_is_null(frames)) {
    return acc;
  } else {
    const auto fr = al_head(frames);
    const auto kind = al_at_c<0>(fr);
    const auto a = al_at_c<1>(fr);
    const auto b = al_at_c<2>(fr);
    const auto pad = al_at_c<3>(fr);
    const auto cpad = al_at_c<4>(fr);
    const auto bpad = al_at_c<5>(fr);
    const auto can_inline = ((al_len(acc) <= int64_t{96}) && (al_string_find(acc, "\n", int64_t{0}) < int64_t{0}));
    const auto inline_ = [&]() -> AlVal {
      if (al_truthy(can_inline)) {
        if (al_eq(kind, al_sym("and"))) {
          return al_cat("case ", a, " of true -> ", acc, "; false -> nil end");
        } else {
          return al_cat("case ", a, " of ", b, " when ", b, " =/= nil, ", b, " =/= false -> ", b, "; _ -> ", acc, " end");
        }
      } else {
        return "";
      }
    }();
    if (al_truthy(can_inline) &&
      (al_len(inline_) <= int64_t{96}) &&
      (al_string_find(inline_, "\n", int64_t{0}) < int64_t{0})) {
      return xar_erl_andor_fold(al_tail(frames), inline_);
    } else {
      const auto pfx = al_if(al_eq(kind, al_sym("and")), [&]() { return al_cat("case ", xar_indent_cont(a, pad), " of\n", cpad, "true ->\n", bpad); }, [&]() { return al_cat("case ", a, " of\n", cpad, b, " when ", b, " =/= nil, ", b, " =/= false -> ", b, ";\n", cpad, "_ ->\n", bpad); });
      const auto sfx = al_if(al_eq(kind, al_sym("and")), [&]() { return al_cat(";\n", cpad, "false -> nil\n", pad, "end"); }, [&]() { return al_cat("\n", pad, "end"); });
      return xar_erl_andor_ml_fold(al_tail(frames), acc, al_list(pfx), al_list(sfx));
    }
  }
}

/// Tail-recursively evaluate `and`/`or` operands left-to-right and collect wrapper frames.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xar_erl_andor_fwd(std::string hn, auto args, auto env, auto stbl, int64_t lvl, int64_t idx, int64_t bt_start, auto frames) {
  const auto pad = xar_erl_indent(lvl);
  const auto cpad = xar_erl_indent(al_fx_add(lvl, int64_t{1}));
  const auto bpad = xar_erl_indent(al_fx_add(lvl, int64_t{2}));
  if (!al_is_pair(args)) {
    return std::make_tuple(xar_erl_andor_fold(frames, (al_equal(hn, "and") ? al_str("true") : al_str("nil"))), xar_erl_env_used(env));
  } else if (!al_is_pair(al_tail(args))) {
    const auto [s, u1] = xar_erl_expr(al_head(args), env, stbl, nullptr, lvl);
    return std::make_tuple(xar_erl_andor_fold(frames, s), u1);
  } else if (idx >= bt_start) {
    const auto [parts, u1] = xar_erl_expr_list(args, env, stbl, nullptr);
    const auto op = (al_equal(hn, "and") ? "andalso" : "orelse");
    const auto s = xar_indent_cont(xar_fmt_bin_chain(parts, op, "    ", int64_t{96}), pad);
    return std::make_tuple(xar_erl_andor_fold(frames, s), u1);
  } else if (al_equal(hn, "and")) {
    const auto [cstr, u1] = xar_erl_cond(al_head(args), env, stbl);
    return xar_erl_andor_fwd(
      hn,
      al_tail(args),
      xar_erl_env_with_used(env, u1),
      stbl,
      al_fx_add(lvl, int64_t{2}),
      al_fx_add(idx, int64_t{1}),
      bt_start,
      al_cons(std::vector<AlVal>{al_sym("and"), cstr, "", pad, cpad, bpad}, frames)
    );
  } else {
    const auto [fstr, u1] = xar_erl_expr(al_head(args), env, stbl, nullptr, lvl);
    const auto [vnm, env1] = xar_erl_fresh_tmp("AlOr", xar_erl_env_with_used(env, u1));
    return xar_erl_andor_fwd(
      hn,
      al_tail(args),
      env1,
      stbl,
      al_fx_add(lvl, int64_t{2}),
      al_fx_add(idx, int64_t{1}),
      bt_start,
      al_cons(std::vector<AlVal>{al_sym("or"), fstr, vnm, pad, cpad, bpad}, frames)
    );
  }
}

/// and / or in value position (preserves Alien deciding-operand semantics)
[[nodiscard]] AlVal xar_erl_render_andor(auto hn, auto args, auto env, auto stbl, auto lvl) {
  const auto fargs = xar_flatten_andor_args(hn, args, env);
  const auto bt_start = xar_erl_bool_tail_start(fargs, env, int64_t{0}, int64_t{-1});
  return xar_erl_andor_fwd(
    al_narrow<std::string>(hn),
    fargs,
    env,
    stbl,
    al_narrow<int64_t>(lvl),
    int64_t{0},
    bt_start,
    nullptr
  );
}

/// case (Alien multi-key equality dispatch)
[[nodiscard]] AlVal xar_erl_case_guard_list(auto vnm, auto keys, auto kw, auto acc) {
  if (!al_is_pair(keys)) {
    return al_string_join(al_reverse(acc), "; ");
  } else {
    return xar_erl_case_guard_list(
      vnm,
      al_tail(keys),
      kw,
      al_cons(al_cat(vnm, " =:= ", xar_erl_render_quote(al_head(keys), kw)), acc)
    );
  }
}

/// Render `(case ...)` datum arms into Erlang `case` clauses, using `when V =:= ...` guards for multi-key clauses and stopping at defaults.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_erl_render_case_clauses(auto clauses, auto env, auto stbl, auto lvl, auto has_def, auto acc) {
  if ((!al_is_pair(clauses)) || al_truthy(has_def)) {
    const auto cpad = xar_indent(al_fx_add(lvl, int64_t{1}));
    const auto final_acc = al_if(al_truthy(has_def), [&]() { return acc; }, [&]() { return al_cons(al_cat(cpad, "_ -> nil"), acc); });
    return std::make_tuple(al_reverse(final_acc), xar_erl_env_used(env));
  } else {
    const auto cl = al_head(clauses);
    const auto rem = al_tail(clauses);
    if (!al_is_pair(cl)) {
      return xar_erl_render_case_clauses(rem, env, stbl, lvl, has_def, acc);
    } else {
      const auto kpat = al_head(cl);
      const auto body = al_if(al_is_null(al_tail(cl)), [&]() { return al_list(nullptr); }, [&]() { return al_tail(cl); });
      const auto cpad = xar_indent(al_fx_add(lvl, int64_t{1}));
      const auto kw = xar_erl_env_kw(env);
      if (al_truthy(xar_case_default_p(kpat))) {
        const auto [bstr, u1] = xar_erl_render_body(body, env, stbl, true, al_fx_add(lvl, int64_t{1}));
        return xar_erl_render_case_clauses(
          nullptr,
          xar_erl_env_with_used(env, u1),
          stbl,
          lvl,
          true,
          al_cons(al_cat(cpad, "_ -> ", bstr), acc)
        );
      } else if (al_is_null(xar_case_keys(kpat))) {
        return xar_erl_render_case_clauses(rem, env, stbl, lvl, nullptr, acc);
      } else {
        const auto keys = xar_case_keys(kpat);
        if (al_is_null(al_tail(keys))) {
          const auto klit = xar_erl_render_quote(al_head(keys), kw);
          const auto [bstr, u1] = xar_erl_render_body(body, env, stbl, true, al_fx_add(lvl, int64_t{1}));
          return xar_erl_render_case_clauses(
            rem,
            xar_erl_env_with_used(env, u1),
            stbl,
            lvl,
            nullptr,
            al_cons(al_cat(cpad, klit, " -> ", bstr), acc)
          );
        } else {
          const auto [vnm, env1] = xar_erl_fresh_tmp("AlCase", env);
          const auto grd = xar_erl_case_guard_list(vnm, keys, kw, nullptr);
          const auto [bstr, u1] = xar_erl_render_body(body, env1, stbl, true, al_fx_add(lvl, int64_t{1}));
          return xar_erl_render_case_clauses(
            rem,
            xar_erl_env_with_used(env1, u1),
            stbl,
            lvl,
            nullptr,
            al_cons(al_cat(cpad, vnm, " when ", grd, " -> ", bstr), acc)
          );
        }
      }
    }
  }
}

/// Render `(case ...)` as an Erlang `case <scrut> of ... end` expression, falling back to `nil` when clauses are empty.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_erl_render_case(auto scrut, auto clauses, auto env, auto stbl, auto lvl) {
  const auto [sstr, u1] = xar_erl_expr(scrut, env, stbl, nullptr, int64_t{0});
  const auto env1 = xar_erl_env_with_used(env, u1);
  const auto pad = xar_indent(lvl);
  if (al_is_null(clauses)) {
    return std::make_tuple(al_cat("begin _ = ", sstr, ", nil end"), u1);
  } else {
    const auto [cls, u2] = xar_erl_render_case_clauses(clauses, env1, stbl, lvl, nullptr, nullptr);
    return std::make_tuple(al_cat("case ", sstr, " of\n", al_string_join(cls, ";\n"), "\n", pad, "end"), u2);
  }
}

/// match (Alien structural/ADT pattern matching with :when guards and or-patterns)
[[nodiscard]] AlVal xar_erl_pat_is_wild_p(auto pat, auto env, auto stbl, auto is_adt) {
  if (al_eq(pat, al_sym("_"))) {
    return true;
  } else if (al_eq(pat, al_sym("else"))) {
    return true;
  } else if (al_truthy(is_adt) && al_eq(pat, true)) {
    return true;
  } else if (al_is_sym(pat)) {
    const auto nm = al_str(pat);
    return ((!(al_equal(nm, "nil"))) &&
      (!(al_equal(nm, "t"))) &&
      (!(al_truthy(xar_adt_zero_field_in_p(pat, env, stbl)))));
  } else {
    return nullptr;
  }
}

/// Emit Erlang `case` clauses for each expanded pattern alternative, placing guard-safe `:when` tests in `when` and user-call guards in body fallbacks.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_erl_render_match_alts(auto alts, auto has_g, auto guard, auto body, auto rem_clauses, auto env, auto stbl, auto is_adt, auto lvl, auto acc) {
  if (al_is_null(alts)) {
    return std::make_tuple(acc, xar_erl_env_used(env));
  } else {
    const auto pat = al_head(alts);
    const auto cpad = xar_indent(al_fx_add(lvl, int64_t{1}));
    const auto [pstr, env1, _pv] = xar_erl_render_pat(pat, env, stbl, is_adt, AlMap{});
    if (!al_truthy(has_g)) {
      const auto [bstr, u2] = xar_erl_render_body(body, env1, stbl, true, al_fx_add(lvl, int64_t{1}));
      return xar_erl_render_match_alts(
        al_tail(alts),
        has_g,
        guard,
        body,
        rem_clauses,
        xar_erl_env_with_used(env, u2),
        stbl,
        is_adt,
        lvl,
        al_cons(al_cat(cpad, pstr, " -> ", bstr), acc)
      );
    } else if (al_truthy(xar_erl_guard_safe_p(guard, env1))) {
      const auto [gstr, u2] = xar_erl_guard_expr(guard, env1, stbl);
      const auto [bstr, u3] = xar_erl_render_body(
        body,
        xar_erl_env_with_used(env1, u2),
        stbl,
        true,
        al_fx_add(lvl, int64_t{1})
      );
      return xar_erl_render_match_alts(
        al_tail(alts),
        has_g,
        guard,
        body,
        rem_clauses,
        xar_erl_env_with_used(env, u3),
        stbl,
        is_adt,
        lvl,
        al_cons(al_cat(cpad, pstr, " when ", gstr, " -> ", bstr), acc)
      );
    } else {
      const auto [gstr, u2] = xar_erl_cond(guard, env1, stbl);
      const auto env2 = xar_erl_env_with_used(env1, u2);
      const auto [bstr, u3] = xar_erl_render_body(body, env2, stbl, true, al_fx_add(lvl, int64_t{2}));
      const auto [vnm, env3] = xar_erl_fresh_tmp("AlVal", xar_erl_env_with_used(env, u3));
      const auto [fstr, u4] = [&]() -> std::tuple<AlVal, AlVal> {
        if (al_is_null(rem_clauses)) {
          return std::make_tuple("nil", xar_erl_env_used(env3));
        } else {
          return xar_erl_render_match_on_var(
            vnm,
            rem_clauses,
            env3,
            stbl,
            is_adt,
            al_fx_add(lvl, int64_t{2})
          );
        }
      }();
      const auto pbind = al_if(al_equal(pstr, "_"), [&]() { return vnm; }, [&]() { return al_cat(pstr, " = ", vnm); });
      const auto bpad = xar_indent(al_fx_add(lvl, int64_t{2}));
      const auto cl_s = al_cat(cpad, pbind, " ->\n", bpad, "case ", gstr, " of\n", bpad, "    true -> ", bstr, ";\n", bpad, "    false -> ", fstr, "\n", bpad, "end");
      return xar_erl_render_match_alts(
        al_tail(alts),
        has_g,
        guard,
        body,
        rem_clauses,
        xar_erl_env_with_used(env, u4),
        stbl,
        is_adt,
        lvl,
        al_cons(cl_s, acc)
      );
    }
  }
}

/// Walk `(match ...)` clauses expanding `(or ...)` patterns, stopping after an unguarded wildcard, and appending `_ -> nil` if non-exhaustive.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_erl_render_match_clauses(auto clauses, auto env, auto stbl, auto is_adt, auto lvl, auto has_wild, auto acc) {
  if ((!al_is_pair(clauses)) || al_truthy(has_wild)) {
    const auto cpad = xar_indent(al_fx_add(lvl, int64_t{1}));
    const auto final_acc = al_if(al_truthy(has_wild), [&]() { return acc; }, [&]() { return al_cons(al_cat(cpad, "_ -> nil"), acc); });
    return std::make_tuple(al_reverse(final_acc), xar_erl_env_used(env));
  } else {
    const auto cl = al_head(clauses);
    const auto rem = al_tail(clauses);
    if (!al_is_pair(cl)) {
      return xar_erl_render_match_clauses(rem, env, stbl, is_adt, lvl, has_wild, acc);
    } else {
      const auto [pat, has_g, guard, raw_body] = xar_split_match_clause(cl);
      const auto body = al_if(al_is_null(raw_body), [&]() { return al_list(nullptr); }, [&]() { return raw_body; });
      const auto alts = xar_erl_expand_or_pat(pat);
      const auto wild_now = al_and(
        (!al_truthy(has_g)),
        [&]() -> AlVal {
          return xar_erl_pat_is_wild_p(pat, env, stbl, is_adt);
        }
      );
      const auto [acc1, u1] = xar_erl_render_match_alts(alts, has_g, guard, body, rem, env, stbl, is_adt, lvl, acc);
      return xar_erl_render_match_clauses(
        al_if(al_truthy(wild_now), [&]() { return nullptr; }, [&]() { return rem; }),
        xar_erl_env_with_used(env, u1),
        stbl,
        is_adt,
        lvl,
        wild_now,
        acc1
      );
    }
  }
}

/// Emit a fallback `case Var of ... end` over remaining match clauses when a non-guard-safe `:when` predicate evaluates false.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_erl_render_match_on_var(auto vnm, auto clauses, auto env, auto stbl, auto is_adt, auto lvl) {
  const auto pad = xar_indent(lvl);
  const auto [cls, u1] = xar_erl_render_match_clauses(clauses, env, stbl, is_adt, lvl, nullptr, nullptr);
  return std::make_tuple(al_cat("case ", vnm, " of\n", al_string_join(cls, ";\n"), "\n", pad, "end"), u1);
}

/// Render `(match ...)` as a native Erlang `case` expression with ADT-aware pattern matching and `:when` guards.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_erl_render_match(auto scrut, auto clauses, auto env, auto stbl, auto lvl) {
  const auto [sstr, u1] = xar_erl_expr(scrut, env, stbl, nullptr, int64_t{0});
  const auto env1 = xar_erl_env_with_used(env, u1);
  const auto pad = xar_indent(lvl);
  if (al_is_null(clauses)) {
    return std::make_tuple(al_cat("begin _ = ", sstr, ", nil end"), u1);
  } else {
    const auto is_adt = xar_match_adt_in_p(clauses, env1, stbl);
    const auto [cls, u2] = xar_erl_render_match_clauses(clauses, env1, stbl, is_adt, lvl, nullptr, nullptr);
    return std::make_tuple(al_cat("case ", sstr, " of\n", al_string_join(cls, ";\n"), "\n", pad, "end"), u2);
  }
}

/// recv-match -> native Erlang `receive ... after ... end`!
[[nodiscard]] AlVal xar_erl_find_wild_clause(auto clauses, auto env, auto stbl, auto is_adt) {
  if (!al_is_pair(clauses)) {
    return nullptr;
  } else {
    const auto cl = al_head(clauses);
    if (al_is_pair(cl)) {
      const auto [pat, has_g, _g, raw_body] = xar_split_match_clause(cl);
      if ((!al_truthy(has_g)) && al_truthy(xar_erl_pat_is_wild_p(pat, env, stbl, is_adt))) {
        if (al_is_null(raw_body)) {
          return al_list(nullptr);
        } else {
          return raw_body;
        }
      } else {
        return xar_erl_find_wild_clause(al_tail(clauses), env, stbl, is_adt);
      }
    } else {
      return xar_erl_find_wild_clause(al_tail(clauses), env, stbl, is_adt);
    }
  }
}

/// Emit Erlang `receive` clauses for expanded `recv-match` patterns, falling back to a body check when a `:when` guard calls user functions.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_erl_render_recv_alts(auto alts, auto has_g, auto guard, auto body, auto wild_body, auto env, auto stbl, auto is_adt, auto lvl, auto acc) {
  if (al_is_null(alts)) {
    return std::make_tuple(acc, xar_erl_env_used(env));
  } else {
    const auto pat = al_head(alts);
    const auto cpad = xar_indent(al_fx_add(lvl, int64_t{1}));
    const auto [pstr, env1, _pv] = xar_erl_render_pat(pat, env, stbl, is_adt, AlMap{});
    if (!al_truthy(has_g)) {
      const auto [bstr, u2] = xar_erl_render_body(body, env1, stbl, true, al_fx_add(lvl, int64_t{1}));
      return xar_erl_render_recv_alts(
        al_tail(alts),
        has_g,
        guard,
        body,
        wild_body,
        xar_erl_env_with_used(env, u2),
        stbl,
        is_adt,
        lvl,
        al_cons(al_cat(cpad, pstr, " -> ", bstr), acc)
      );
    } else if (al_truthy(xar_erl_guard_safe_p(guard, env1))) {
      const auto [gstr, u2] = xar_erl_guard_expr(guard, env1, stbl);
      const auto [bstr, u3] = xar_erl_render_body(
        body,
        xar_erl_env_with_used(env1, u2),
        stbl,
        true,
        al_fx_add(lvl, int64_t{1})
      );
      return xar_erl_render_recv_alts(
        al_tail(alts),
        has_g,
        guard,
        body,
        wild_body,
        xar_erl_env_with_used(env, u3),
        stbl,
        is_adt,
        lvl,
        al_cons(al_cat(cpad, pstr, " when ", gstr, " -> ", bstr), acc)
      );
    } else {
      const auto [gstr, u2] = xar_erl_cond(guard, env1, stbl);
      const auto env2 = xar_erl_env_with_used(env1, u2);
      const auto [bstr, u3] = xar_erl_render_body(body, env2, stbl, true, al_fx_add(lvl, int64_t{2}));
      const auto [fstr, u4] = [&]() -> std::tuple<AlVal, AlVal> {
        if (!al_is_null(wild_body)) {
          return xar_erl_render_body(
            wild_body,
            xar_erl_env_with_used(env, u3),
            stbl,
            true,
            al_fx_add(lvl, int64_t{2})
          );
        } else {
          return std::make_tuple("error(invalid_message)", u3);
        }
      }();
      const auto bpad = xar_indent(al_fx_add(lvl, int64_t{2}));
      const auto cl_s = al_cat(cpad, pstr, " ->\n", bpad, "case ", gstr, " of\n", bpad, "    true -> ", bstr, ";\n", bpad, "    false -> ", fstr, "\n", bpad, "end");
      return xar_erl_render_recv_alts(
        al_tail(alts),
        has_g,
        guard,
        body,
        wild_body,
        xar_erl_env_with_used(env, u4),
        stbl,
        is_adt,
        lvl,
        al_cons(cl_s, acc)
      );
    }
  }
}

/// Walk `recv-match` pattern clauses, expanding `(or ...)` patterns and rendering each into Erlang `receive` arms.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_erl_render_recv_clauses(auto clauses, auto wild_body, auto env, auto stbl, auto is_adt, auto lvl, auto acc) {
  if (!al_is_pair(clauses)) {
    return std::make_tuple(al_reverse(acc), xar_erl_env_used(env));
  } else {
    const auto cl = al_head(clauses);
    const auto rem = al_tail(clauses);
    if (!al_is_pair(cl)) {
      return xar_erl_render_recv_clauses(rem, wild_body, env, stbl, is_adt, lvl, acc);
    } else {
      const auto [pat, has_g, guard, raw_body] = xar_split_match_clause(cl);
      const auto body = al_if(al_is_null(raw_body), [&]() { return al_list(nullptr); }, [&]() { return raw_body; });
      const auto alts = xar_erl_expand_or_pat(pat);
      const auto [acc1, u1] = xar_erl_render_recv_alts(
        alts,
        has_g,
        guard,
        body,
        wild_body,
        env,
        stbl,
        is_adt,
        lvl,
        acc
      );
      return xar_erl_render_recv_clauses(
        rem,
        wild_body,
        xar_erl_env_with_used(env, u1),
        stbl,
        is_adt,
        lvl,
        acc1
      );
    }
  }
}

/// Render `(recv-match ...)` as a native Erlang `receive ... [after Timeout -> ...] end` block.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_erl_render_recv_match(auto args, auto env, auto stbl, auto lvl) {
  const auto [pcls, has_after, to_e, abody] = xar_split_recv_clauses(args, nullptr);
  if (al_is_null(pcls) && (!al_truthy(has_after))) {
    return std::make_tuple("nil", xar_erl_env_used(env));
  } else {
    const auto is_adt = xar_match_adt_in_p(pcls, env, stbl);
    const auto wild_body = xar_erl_find_wild_clause(pcls, env, stbl, is_adt);
    const auto pad = xar_indent(lvl);
    const auto cpad = xar_indent(al_fx_add(lvl, int64_t{1}));
    const auto [cls, u1] = xar_erl_render_recv_clauses(pcls, wild_body, env, stbl, is_adt, lvl, nullptr);
    const auto env1 = xar_erl_env_with_used(env, u1);
    const auto pstr = al_if(al_is_null(cls), [&]() { return ""; }, [&]() { return al_cat("\n", al_string_join(cls, ";\n")); });
    if (!al_truthy(has_after)) {
      return std::make_tuple(al_cat("receive", pstr, "\n", pad, "end"), u1);
    } else {
      const auto [tstr, u2] = xar_erl_expr(to_e, env1, stbl, nullptr, int64_t{0});
      const auto [astr, u3] = xar_erl_render_body(
        abody,
        xar_erl_env_with_used(env1, u2),
        stbl,
        true,
        al_fx_add(lvl, int64_t{1})
      );
      return std::make_tuple(al_cat("receive", pstr, "\n", pad, "after ", tstr, " ->\n", cpad, astr, "\n", pad, "end"), u3);
    }
  }
}

/// Pair alternating key/value expressions into `K => V` entries for an Erlang `#{...}` map literal.
[[nodiscard]] XarStrlist xar_erl_map_pairs(XarStrlist vals, XarStrlist acc) {
  if (al_is_null(vals)) {
    return al_reverse(acc);
  } else {
    const auto k = al_head(vals);
    const auto v = al_list_head_or(al_tail(vals), "nil");
    const auto rem = al_if(al_is_pair(al_tail(vals)), [&]() { return al_tail(al_tail(vals)); }, [&]() { return nullptr; });
    return xar_erl_map_pairs(rem, al_cons(al_cat(k, " => ", v), acc));
  }
}

/// Render `(spawn fn [args])` as an Erlang `spawn(fun() -> ... end)` expression, unboxing literal `(list ...)` arg lists directly.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_erl_render_spawn(auto args, auto env, auto stbl) {
  const auto n = xar_proper_list_len(args);
  if (n == int64_t{0}) {
    return std::make_tuple("spawn(fun() -> nil end)", xar_erl_env_used(env));
  } else if (n == int64_t{1}) {
    const auto fn_e = al_head(args);
    if (al_is_sym(fn_e) && al_is_null(al_get(xar_erl_env_rmap(env), al_str(fn_e)))) {
      return std::make_tuple(al_cat("spawn(fun() -> ", xar_erl_resolve_call_target(al_str(fn_e), env, stbl), "() end)"), xar_erl_env_used(env));
    } else {
      const auto [fs, u1] = xar_erl_expr(fn_e, env, stbl, nullptr, int64_t{0});
      return std::make_tuple(al_cat("spawn(fun() -> (", fs, ")() end)"), u1);
    }
  } else {
    const auto fn_e = al_head(args);
    const auto alst = al_head(al_tail(args));
    if (al_is_pair(alst) &&
      al_is_sym(al_head(alst)) &&
      al_eq(al_head(alst), al_sym("list")) &&
      al_truthy(xar_proper_list_p(al_tail(alst)))) {
      const auto [avals, u1] = xar_erl_expr_list(al_tail(alst), env, stbl, nullptr);
      if (al_is_sym(fn_e) && al_is_null(al_get(xar_erl_env_rmap(env), al_str(fn_e)))) {
        return std::make_tuple(al_cat("spawn(fun() -> ", xar_erl_resolve_call_target(al_str(fn_e), env, stbl), "(", al_string_join(avals, ", "), ") end)"), u1);
      } else {
        const auto [fs, u2] = xar_erl_expr(fn_e, xar_erl_env_with_used(env, u1), stbl, nullptr, int64_t{0});
        return std::make_tuple(al_cat("spawn(fun() -> (", fs, ")(", al_string_join(avals, ", "), ") end)"), u2);
      }
    } else {
      const auto [fs, u1] = xar_erl_expr(fn_e, env, stbl, nullptr, int64_t{0});
      const auto [as, u2] = xar_erl_expr(alst, xar_erl_env_with_used(env, u1), stbl, nullptr, int64_t{0});
      return std::make_tuple(al_cat("spawn(fun() -> al_apply(", fs, ", ", as, ") end)"), u2);
    }
  }
}

/// Render any Alien expression to Erlang syntax (atoms, vars, zero-field ADTs, `defvar` thunks, `fun f/n` refs, higher-order calls) threading used vars.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_erl_expr(auto expr, auto env, auto stbl, auto in_seq, auto lvl) {
  const auto kw = xar_erl_env_kw(env);
  const auto u = xar_erl_env_used(env);
  if (al_truthy(xar_t18_marker_p(expr))) {
    return std::make_tuple(xar_t18_expr(expr, env, stbl, "erl"), u);
  } else if (al_is_null(expr)) {
    return std::make_tuple("nil", u);
  } else if (al_eq(expr, true) && al_is_null(al_get(xar_erl_env_rmap(env), "t"))) {
    return std::make_tuple("true", u);
  } else if (al_is_int(expr)) {
    return std::make_tuple(al_str(expr), u);
  } else if (al_is_f64(expr)) {
    return std::make_tuple(xar_erl_f64_lit(expr), u);
  } else if (al_is_str(expr)) {
    return std::make_tuple(xar_erl_escape_str(expr), u);
  } else if (al_is_sym(expr)) {
    const auto raw = al_str(expr);
    const auto lhit = al_get(xar_erl_env_rmap(env), raw);
    if (!al_is_null(lhit)) {
      return std::make_tuple(lhit, u);
    } else if (al_equal(raw, "nil")) {
      return std::make_tuple("nil", u);
    } else if (al_equal(raw, "t")) {
      return std::make_tuple("true", u);
    } else if (al_truthy(xar_adt_zero_field_in_p(expr, env, stbl))) {
      const auto [_ak, _bk, vmem, _tm] = xar_resolve_adt_var(raw, env, stbl);
      return std::make_tuple(al_cat("{", xar_erl_adt_tag(vmem, kw), "}"), u);
    } else if (!(al_is_null(xar_erl_lookup_var_def(raw, env)))) {
      return std::make_tuple(al_cat(xar_erl_lookup_var_def(raw, env), "()"), u);
    } else if (!(al_is_null(xar_erl_lookup_fun_entry(raw, env, stbl)))) {
      const auto fe = xar_erl_lookup_fun_entry(raw, env, stbl);
      return std::make_tuple(al_cat("fun ", al_head(fe), "/", al_str(al_tail(fe))), u);
    } else {
      return std::make_tuple(xar_erl_atom_lit(raw, kw), u);
    }
  } else if (!al_is_pair(expr)) {
    return std::make_tuple(xar_erl_escape_str(al_format_sexp(expr)), u);
  } else if (!al_is_sym(al_head(expr))) {
    const auto [fs, u1] = xar_erl_expr(al_head(expr), env, stbl, nullptr, int64_t{0});
    const auto [avals, u2] = xar_erl_expr_list(al_tail(expr), xar_erl_env_with_used(env, u1), stbl, nullptr);
    return std::make_tuple(al_cat("(", fs, ")(", al_string_join(avals, ", "), ")"), u2);
  } else {
    return xar_erl_call_expr(expr, env, stbl, in_seq, lvl);
  }
}

/// Render one `xar-cge-m-cond` dispatch row as `pre` + comma-joined Erlang arguments + `suf`, threading used vars.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xar_erl_m_call(auto pre, auto suf, auto args, auto env, auto stbl) {
  const auto [avals, u1] = xar_erl_expr_list(args, env, stbl, nullptr);
  return std::make_tuple(al_cat(pre, al_string_join(avals, ", "), suf), u1);
}

/// Render actor, higher-order and control calls while threading used variables.
// local
[[nodiscard]] AlVal xar_erl_render_control_call(std::string hn, auto args, int64_t n, auto env, auto stbl, int64_t lvl, auto kw, auto u) {
  return xar_cge_m_cond(
    hn,
    n,
    xar_erl_m_call(args, env, stbl),
    "self"(int64_t{0}, "self"),
    (al_equal(hn, "spawn"))(xar_erl_render_spawn(args, env, stbl)),
    (("erlang:monitor(process, ")(")"))(int64_t{1}, "monitor"),
    "erlang:demonitor"(int64_t{1}, "demonitor"),
    (al_equal(hn, "send") && (n == int64_t{2}))([&]() -> AlVal {
      const auto [p, u1] = xar_erl_expr(al_head(args), env, stbl, nullptr, int64_t{0});
      const auto [m, u2] = xar_erl_expr(
        al_head(al_tail(args)),
        xar_erl_env_with_used(env, u1),
        stbl,
        nullptr,
        int64_t{0}
      );
      return al_values(al_cat("(", p, " ! ", m, ")"), u2);
    }()),
    (al_equal(hn, "recv") && (n == int64_t{0}))([&]() -> AlVal {
      const auto [mv, env1] = xar_erl_fresh_tmp("AlMsg", env);
      return al_values(al_cat("receive ", mv, " -> ", mv, " end"), xar_erl_env_used(env1));
    }()),
    (al_equal(hn, "recv-timeout") && (n == int64_t{1}))([&]() -> AlVal {
      const auto [ms, u1] = xar_erl_expr(al_head(args), env, stbl, nullptr, int64_t{0});
      const auto [mv, env1] = xar_erl_fresh_tmp("AlMsg", xar_erl_env_with_used(env, u1));
      return al_values(al_cat("receive ", mv, " -> ", mv, " after ", ms, " -> nil end"), xar_erl_env_used(env1));
    }()),
    (al_equal(hn, "recv-match"))(xar_erl_render_recv_match(args, env, stbl, lvl)),
    (al_equal(hn, "lambda"))([&]() -> AlVal {
      const auto params = al_if(al_is_pair(args), [&]() { return al_head(args); }, [&]() { return nullptr; });
      const auto rest = al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return al_tail(args); }, [&]() { return al_list(nullptr); });
      const auto [_has_ret, _ret_ty, body] = xar_split_defun_body(rest);
      const auto [pnames, _pt, _pr, _pu, env1] = xar_erl_bind_params_ex(params, nullptr, env, stbl, nullptr, nullptr, nullptr, nullptr);
      const auto [bstr, u1] = xar_erl_render_body(body, env1, stbl, true, al_fx_add(lvl, int64_t{1}));
      return al_values(al_cat("fun(", al_string_join(pnames, ", "), ") -> ", bstr, " end"), u1);
    }()),
    (al_equal(hn, "funcall") && (n >= int64_t{1}))([&]() -> AlVal {
      const auto [fs, u1] = xar_erl_expr(al_head(args), env, stbl, nullptr, int64_t{0});
      const auto [avals0, u2] = xar_erl_expr_list(al_tail(args), xar_erl_env_with_used(env, u1), stbl, nullptr);
      const auto fcall = [&]() -> AlVal {
        if (al_is_sym(al_head(args)) &&
          (!(al_is_null(al_get(xar_erl_env_rmap(env), al_str(al_head(args))))))) {
          return fs;
        } else {
          return al_cat("(", fs, ")");
        }
      }();
      const auto avals = xar_erl_pack_rest_args(avals0, xar_lamvar_call_k(al_head(args), stbl));
      return al_values(al_cat(fcall, "(", al_string_join(avals, ", "), ")"), u2);
    }()),
    "al_apply"(int64_t{2}, "apply"),
    (al_equal(hn, "values"))([&]() -> AlVal {
      const auto [avals, u1] = xar_erl_expr_list(args, env, stbl, nullptr);
      if (al_is_null(avals)) {
        return al_values("{values}", u1);
      } else if (al_is_null(al_tail(avals))) {
        return al_values(al_head(avals), u1);
      } else {
        return al_values(al_cat("{values, ", al_string_join(avals, ", "), "}"), u1);
      }
    }()),
    (al_equal(hn, "error"))([&]() -> AlVal {
      const auto [avals, u1] = xar_erl_expr_list(args, env, stbl, nullptr);
      if (al_is_null(avals)) {
        return al_values("error(alien_error)", u1);
      } else if (al_is_null(al_tail(avals))) {
        return al_values(al_cat("error(", al_head(avals), ")"), u1);
      } else {
        return al_values(al_cat("error({", al_string_join(avals, ", "), "})"), u1);
      }
    }()),
    (al_equal(hn, "catch-return"))([&]() -> AlVal {
      const auto cbody = al_if(al_is_null(args), [&]() { return al_list(nullptr); }, [&]() { return args; });
      const auto [bstr, u1] = xar_erl_render_body(cbody, env, stbl, true, al_fx_add(lvl, int64_t{1}));
      const auto [rv, env1] = xar_erl_fresh_tmp("AlRv", xar_erl_env_with_used(env, u1));
      const auto pad = xar_indent(lvl);
      const auto cpad = xar_indent(al_fx_add(lvl, int64_t{1}));
      return al_values(al_cat("try\n", cpad, bstr, "\n", pad, "catch\n", cpad, "throw:{al_return, ", rv, "} -> ", rv, "\n", pad, "end"), xar_erl_env_used(env1));
    }()),
    (al_equal(hn, "return-val"))([&]() -> AlVal {
      const auto [vstr, u1] = [&]() -> std::tuple<AlVal, AlVal> {
        if (al_is_null(args)) {
          return std::make_tuple("nil", u);
        } else {
          return xar_erl_expr(al_head(args), env, stbl, nullptr, int64_t{0});
        }
      }();
      return al_values(al_cat("throw({al_return, ", vstr, "})"), u1);
    }()),
    (al_equal(hn, "future") && (n >= int64_t{1}))([&]() -> AlVal {
      const auto [bstr, u1] = xar_erl_render_body(args, env, stbl, true, al_fx_add(lvl, int64_t{1}));
      return al_values(al_cat("al_future(fun() -> ", bstr, " end)"), u1);
    }()),
    "al_force"(int64_t{1}, "force"),
    (al_equal(hn, "futurep") && (n == int64_t{1}))([&]() -> AlVal {
      const auto [xs, u1] = xar_erl_expr(al_head(args), env, stbl, nullptr, int64_t{0});
      if (al_truthy(xar_atom_expr_p(al_head(args)))) {
        return al_values(al_cat("(is_tuple(", xs, ") andalso element(1, ", xs, ") =:= al_future)"), u1);
      } else {
        return al_values(al_cat("al_futurep(", xs, ")"), u1);
      }
    }()),
    "al_try"(int64_t{1}, "xa-try"),
    (al_equal(hn, "setq") && (n == int64_t{2}) && al_is_sym(al_head(args)))([&]() -> AlVal {
      const auto katom = xar_erl_atom_lit(al_str(al_head(args)), kw);
      const auto [vs, u1] = xar_erl_expr(al_head(al_tail(args)), env, stbl, nullptr, int64_t{0});
      const auto [tv, env1] = xar_erl_fresh_tmp("AlSet", xar_erl_env_with_used(env, u1));
      return al_values(al_cat("begin ", tv, " = ", vs, ", _ = put(", katom, ", ", tv, "), ", tv, " end"), xar_erl_env_used(env1));
    }()),
    (al_equal(hn, "while") && (n >= int64_t{1}))([&]() -> AlVal {
      const auto [cs, u1] = xar_erl_cond(al_head(args), env, stbl);
      const auto [bs, u2] = xar_erl_render_body(
        al_if(al_is_null(al_tail(args)), [&]() { return al_list(nullptr); }, [&]() { return al_tail(args); }),
        xar_erl_env_with_used(env, u1),
        stbl,
        true,
        al_fx_add(lvl, int64_t{1})
      );
      return al_values(al_cat("al_while(fun() -> ", cs, " end, fun() -> ", bs, " end)"), u2);
    }()),
    t(xar_erl_render_numeric_call(hn, args, n, env, stbl, lvl, kw, u))
  );
}

/// Render arithmetic and predicates before considering collections and user calls.
// local
[[nodiscard]] AlVal xar_erl_render_numeric_call(std::string hn, auto args, int64_t n, auto env, auto stbl, int64_t lvl, auto kw, auto u) {
  return xar_cge_m_cond(
    hn,
    n,
    xar_erl_m_call(args, env, stbl),
    (al_and(xar_str_eq2(hn, "/", "fx/"), [&]() -> AlVal { return (n >= int64_t{2}); }))([&]() -> AlVal {
      const auto [avals, u1] = xar_erl_expr_list(args, env, stbl, nullptr);
      const auto res = xar_render_helper_fold("al_div", al_tail(avals), al_head(avals));
      return al_values(al_if(al_equal(hn, "fx/"), [&]() { return al_cat("al_wrap(", res, ")"); }, [&]() { return res; }), u1);
    }()),
    (al_and(xar_str_eq2(hn, "mod", "fxmod"), [&]() -> AlVal { return (n >= int64_t{2}); }))([&]() -> AlVal {
      const auto [avals, u1] = xar_erl_expr_list(args, env, stbl, nullptr);
      return al_values(xar_render_helper_fold("al_mod", al_tail(avals), al_head(avals)), u1);
    }()),
    (!al_is_null(xar_erl_infix_op(hn)))([&]() -> AlVal {
      const auto op = xar_erl_infix_op(hn);
      const auto wrap = xar_fx_wrap_op_p(hn);
      if (n == int64_t{0}) {
        if (al_equal(hn, "+") || al_equal(hn, "fx+") || al_equal(hn, "f64+")) {
          return al_values("0", u);
        } else if (al_equal(hn, "*") || al_equal(hn, "fx*") || al_equal(hn, "f64*")) {
          return al_values("1", u);
        } else {
          return al_values("0", u);
        }
      } else if (n == int64_t{1}) {
        const auto [a0, u1] = xar_erl_expr(al_head(args), env, stbl, nullptr, int64_t{0});
        if (al_equal(hn, "-") || al_equal(hn, "fx-") || al_equal(hn, "f64-")) {
          const auto r = al_cat("(-", xar_wrap_recv(a0), ")");
          return al_values(al_if(al_truthy(wrap), [&]() { return al_cat("al_wrap(", r, ")"); }, [&]() { return r; }), u1);
        } else {
          return al_values(a0, u1);
        }
      } else if (al_truthy(xar_str_eq2(hn, "fxshl", "fxshr")) && (n == int64_t{2})) {
        const auto [a0, u1] = xar_erl_expr(al_head(args), env, stbl, nullptr, int64_t{0});
        const auto a1_ast = al_head(al_tail(args));
        const auto [a1, u2] = xar_erl_expr(a1_ast, xar_erl_env_with_used(env, u1), stbl, nullptr, int64_t{0});
        const auto rhs = al_if((al_is_int(a1_ast) && (a1_ast >= int64_t{0}) && (a1_ast <= int64_t{63})), [&]() { return a1; }, [&]() { return al_cat("(", a1, " band 63)"); });
        const auto r = al_cat("(", a0, " ", op, " ", rhs, ")");
        return al_values(al_if(al_truthy(wrap), [&]() { return al_cat("al_wrap(", r, ")"); }, [&]() { return r; }), u2);
      } else {
        const auto [avals, u1] = xar_erl_expr_list(args, env, stbl, nullptr);
        const auto r = xar_erl_fold_bin(op, al_tail(avals), al_head(avals));
        return al_values(al_if(al_truthy(wrap), [&]() { return al_cat("al_wrap(", r, ")"); }, [&]() { return r; }), u1);
      }
    }()),
    (!al_is_null(xar_erl_cmp_op(hn)))([&]() -> AlVal {
      const auto op = xar_erl_cmp_op(hn);
      if (n < int64_t{2}) {
        return al_values("true", u);
      } else {
        const auto [avals, u1] = xar_erl_expr_list(args, env, stbl, nullptr);
        return al_values(xar_erl_fold_cmp(op, avals, nullptr), u1);
      }
    }()),
    (al_equal(hn, "null") && (n == int64_t{1}))([&]() -> AlVal {
      const auto [a0, u1] = xar_erl_expr(al_head(args), env, stbl, nullptr, int64_t{0});
      if (al_truthy(xar_atom_expr_p(al_head(args)))) {
        return al_values(al_cat("(", a0, " =:= nil orelse ", a0, " =:= [])"), u1);
      } else {
        return al_values(al_cat("al_null(", a0, ")"), u1);
      }
    }()),
    (al_equal(hn, "pairp") && (n == int64_t{1}))([&]() -> AlVal {
      const auto [a0, u1] = xar_erl_expr(al_head(args), env, stbl, nullptr, int64_t{0});
      if (al_truthy(xar_atom_expr_p(al_head(args)))) {
        return al_values(al_cat("(is_list(", a0, ") andalso ", a0, " =/= [])"), u1);
      } else {
        return al_values(al_cat("al_pairp(", a0, ")"), u1);
      }
    }()),
    "is_number"(int64_t{1}, "numberp"),
    "is_float"(int64_t{1}, "f64p"),
    "is_atom"(int64_t{1}, "symbolp"),
    "is_list"(int64_t{1}, "stringp"),
    "is_map"(int64_t{1}, "mapp"),
    "is_pid"(int64_t{1}, "pidp"),
    "al_vecp"(int64_t{1}, "pvecp"),
    ((al_equal(hn, "vecp") ||
        al_equal(hn, "i64-vecp") ||
        al_equal(hn, "f64-vecp") ||
        al_equal(hn, "f32-vecp") ||
        al_equal(hn, "i32-vecp") ||
        al_equal(hn, "u8-vecp")) &&
      (n == int64_t{1}))([&]() -> AlVal {
      const auto [a0, u1] = xar_erl_expr(al_head(args), env, stbl, nullptr, int64_t{0});
      if (al_truthy(xar_atom_expr_p(al_head(args)))) {
        return al_values(al_cat("(is_tuple(", a0, ") andalso element(1, ", a0, ") =:= al_vec)"), u1);
      } else {
        return al_values(al_cat("al_vecp(", a0, ")"), u1);
      }
    }()),
    t(xar_erl_render_collection_call(hn, args, n, env, stbl, lvl, kw, u))
  );
}

/// Render collections, conversions, ADT constructors and the final scoped call fallback.
// local
[[nodiscard]] AlVal xar_erl_render_collection_call(std::string hn, auto args, int64_t n, auto env, auto stbl, int64_t lvl, auto kw, auto u) {
  return xar_cge_m_cond(
    hn,
    n,
    xar_erl_m_call(args, env, stbl),
    (al_equal(hn, "cons") && (n == int64_t{2}))([&]() -> AlVal {
      const auto [cnt, hs, tail] = xar_peel_cons_chain(al_cons(al_sym("cons"), args), env, nullptr, int64_t{0});
      if (cnt >= int64_t{16}) {
        const auto [hstrs, u1] = xar_erl_expr_list(hs, env, stbl, nullptr);
        if (al_is_null(tail) ||
          (al_is_pair(tail) &&
            al_is_sym(al_head(tail)) &&
            al_eq(al_head(tail), al_sym("quote")) &&
            al_is_null(al_head(al_tail(tail))))) {
          return al_values(al_cat("[", al_string_join(hstrs, ", "), "]"), u1);
        } else {
          const auto [tl, u2] = xar_erl_expr(tail, xar_erl_env_with_used(env, u1), stbl, nullptr, int64_t{0});
          return al_values(xar_wrap_cons_chain("al_cons(", ", ", ")", hstrs, tl), u2);
        }
      } else {
        const auto [h, u1] = xar_erl_expr(al_head(args), env, stbl, nullptr, int64_t{0});
        const auto tl_ast = al_head(al_tail(args));
        if (al_is_null(tl_ast) ||
          (al_is_pair(tl_ast) &&
            al_is_sym(al_head(tl_ast)) &&
            al_eq(al_head(tl_ast), al_sym("quote")) &&
            al_is_null(al_head(al_tail(tl_ast))))) {
          return al_values(al_cat("[", h, "]"), u1);
        } else if (al_is_pair(tl_ast) &&
          al_is_sym(al_head(tl_ast)) &&
          al_truthy(xar_str_eq2(al_str(al_head(tl_ast)), "list", "cons"))) {
          const auto [tl, u2] = xar_erl_expr(tl_ast, xar_erl_env_with_used(env, u1), stbl, nullptr, int64_t{0});
          return al_values(al_cat("[", h, " | ", tl, "]"), u2);
        } else {
          const auto [tl, u2] = xar_erl_expr(tl_ast, xar_erl_env_with_used(env, u1), stbl, nullptr, int64_t{0});
          return al_values(al_cat("al_cons(", h, ", ", tl, ")"), u2);
        }
      }
    }()),
    "al_car"(int64_t{1}, "car"),
    "al_cdr"(int64_t{1}, "cdr"),
    "al_car(al_cdr("("))")(int64_t{1}, "cadr"),
    "al_cdr(al_cdr("("))")(int64_t{1}, "cddr"),
    (al_equal(hn, "list"))([&]() -> AlVal {
      const auto [avals, u1] = xar_erl_expr_list(args, env, stbl, nullptr);
      return al_values(xar_erl_fmt_delim("[", "]", avals, lvl, int64_t{100}), u1);
    }()),
    (al_equal(hn, "vec"))([&]() -> AlVal {
      const auto [avals, u1] = xar_erl_expr_list(args, env, stbl, nullptr);
      return al_values(xar_erl_fmt_delim("al_vec([", "])", avals, lvl, int64_t{100}), u1);
    }()),
    "al_nth"(int64_t{2}, "nth"),
    "lists:reverse"(int64_t{1}, "reverse"),
    (al_equal(hn, "append") && (n == int64_t{2}))([&]() -> AlVal {
      const auto [a, u1] = xar_erl_expr(al_head(args), env, stbl, nullptr, int64_t{0});
      const auto [b, u2] = xar_erl_expr(
        al_head(al_tail(args)),
        xar_erl_env_with_used(env, u1),
        stbl,
        nullptr,
        int64_t{0}
      );
      return al_values(al_cat("(", a, " ++ ", b, ")"), u2);
    }()),
    (al_equal(hn, "make-map") && (n == int64_t{0}))(al_values("#{}", u)),
    (al_equal(hn, "map"))([&]() -> AlVal {
      if (al_is_null(args)) {
        return al_values("#{}", u);
      } else {
        const auto [avals, u1] = xar_erl_expr_list(args, env, stbl, nullptr);
        return al_values(al_cat("#{", al_string_join(xar_erl_map_pairs(avals, nullptr), ", "), "}"), u1);
      }
    }()),
    (al_and(xar_str_eq2(hn, "map-get", "get"), [&]() -> AlVal { return (n == int64_t{2}); }))([&]() -> AlVal {
      const auto [m, u1] = xar_erl_expr(al_head(args), env, stbl, nullptr, int64_t{0});
      const auto [k, u2] = xar_erl_expr(
        al_head(al_tail(args)),
        xar_erl_env_with_used(env, u1),
        stbl,
        nullptr,
        int64_t{0}
      );
      return al_values(al_cat("maps:get(", k, ", ", m, ", nil)"), u2);
    }()),
    "al_map_get_or"(int64_t{3}, "map-get-or", "get-or"),
    "al_map_fold"(int64_t{3}, "map-fold"),
    "al_vec_get_or"(int64_t{3}, "vec-get-or", "pvec-get-or"),
    "al_list_head_or"(int64_t{2}, "list-head-or"),
    "al_try_parse_lisp"(int64_t{1}, "try-parse-lisp"),
    (al_and(xar_str_eq2(hn, "map-has", "has"), [&]() -> AlVal { return (n == int64_t{2}); }))([&]() -> AlVal {
      const auto [m, u1] = xar_erl_expr(al_head(args), env, stbl, nullptr, int64_t{0});
      const auto [k, u2] = xar_erl_expr(
        al_head(al_tail(args)),
        xar_erl_env_with_used(env, u1),
        stbl,
        nullptr,
        int64_t{0}
      );
      return al_values(al_cat("maps:is_key(", k, ", ", m, ")"), u2);
    }()),
    (al_equal(hn, "map-put") && (n == int64_t{3}))([&]() -> AlVal {
      const auto [avals, u1] = xar_erl_expr_list(args, env, stbl, nullptr);
      return al_values(al_cat("maps:put(", al_head(al_tail(avals)), ", ", al_head(al_tail(al_tail(avals))), ", ", al_head(avals), ")"), u1);
    }()),
    "al_put"(int64_t{3}, "put"),
    (al_and(xar_str_eq2(hn, "map-del", "del"), [&]() -> AlVal { return (n == int64_t{2}); }))([&]() -> AlVal {
      const auto [m, u1] = xar_erl_expr(al_head(args), env, stbl, nullptr, int64_t{0});
      const auto [k, u2] = xar_erl_expr(
        al_head(al_tail(args)),
        xar_erl_env_with_used(env, u1),
        stbl,
        nullptr,
        int64_t{0}
      );
      return al_values(al_cat("maps:remove(", k, ", ", m, ")"), u2);
    }()),
    "maps:keys"(int64_t{1}, "map-keys"),
    (xar_str_eq2(hn, "string-append", "cat"))([&]() -> AlVal {
      const auto [avals, u1] = xar_erl_expr_list(args, env, stbl, nullptr);
      if (al_is_null(avals)) {
        return al_values("\"\"", u1);
      } else if (al_is_null(al_tail(avals))) {
        return al_values(al_head(avals), u1);
      } else {
        return al_values(al_cat("(", al_string_join(avals, " ++ "), ")"), u1);
      }
    }()),
    "al_str"(int64_t{1}, "str", "number-to-string", "symbol-to-string"),
    "al_int"(int64_t{1}, "int", "string-to-number"),
    (al_equal(hn, "f64") && (n == int64_t{1}))([&]() -> AlVal {
      const auto a0_ast = al_head(args);
      if (al_is_int(a0_ast) &&
        (a0_ast >= int64_t{-9223372036854775807LL-1}) &&
        (a0_ast <= int64_t{9223372036854775807LL})) {
        return al_values(al_cat(al_str(a0_ast), ".0"), u);
      } else {
        const auto [a0, u1] = xar_erl_expr(a0_ast, env, stbl, nullptr, int64_t{0});
        return al_values(al_cat("al_f64(", a0, ")"), u1);
      }
    }()),
    "trunc"(int64_t{1}, "f64->int"),
    "math:floor"(int64_t{1}, "f64-floor"),
    "math:ceil"(int64_t{1}, "f64-ceil"),
    "al_f64_trunc"(int64_t{1}, "f64-trunc"),
    "al_str"(int64_t{1}, "f64->str"),
    "al_sym"(int64_t{1}, "string-to-symbol", "sym"),
    "string:lowercase"(int64_t{1}, "string-downcase"),
    "al_len"(int64_t{1}, "string-length", "vec-len", "pvec-len", "map-len", "length", "slice-len", "i64-vec-len", "f64-vec-len", "f32-vec-len", "i32-vec-len", "u8-vec-len", "len"),
    "al_at"(int64_t{2}, "at", "vec-ref", "pvec-ref", "char-code-at", "byte", "i64-vec-ref", "f64-vec-ref", "f32-vec-ref", "i32-vec-ref", "u8-vec-ref"),
    "al_sub"(int64_t{3}, "sub", "slice", "substring"),
    "al_vec"(int64_t{1}, "i64-vec-from-list", "f64-vec-from-list", "f32-vec-from-list", "i32-vec-from-list", "u8-vec-from-list"),
    "al_vec(lists:duplicate("("))")(int64_t{2}, "vec-make", "i64-vec-make", "f64-vec-make", "f32-vec-make", "i32-vec-make", "u8-vec-make"),
    "al_vec_sum"(int64_t{1}, "i64-vec-sum", "f64-vec-sum", "f32-vec-sum", "i32-vec-sum", "u8-vec-sum"),
    (xar_t21a_erl_call_p(hn, env, stbl))(xar_t21a_erl_call(hn, args, env, stbl)),
    (xar_adt_ctor_head_p(hn, env, stbl))([&]() -> AlVal {
      const auto [_ak, _bk, vmem, _tm] = xar_resolve_adt_var(hn, env, stbl);
      const auto [avals, u1] = xar_erl_expr_list(args, env, stbl, nullptr);
      const auto tag = xar_erl_adt_tag(vmem, kw);
      if (al_is_null(avals)) {
        return al_values(al_cat("{", tag, "}"), u1);
      } else {
        return al_values(al_cat("{", tag, ", ", al_string_join(avals, ", "), "}"), u1);
      }
    }()),
    t(
      [&]() -> AlVal {
        const auto target = xar_erl_resolve_call_target(hn, env, stbl);
        const auto vk = xar_erl_lookup_var_macro(hn, env, stbl);
        const auto [avals, u1] = xar_erl_expr_list(args, env, stbl, nullptr);
        const auto fvals = al_if(al_is_null(vk), [&]() { return avals; }, [&]() { return xar_erl_pack_var_args(avals, vk, nullptr); });
        return al_values(xar_erl_fmt_delim(al_cat(target, "("), ")", fvals, lvl, int64_t{100}), u1);
      }()
    )
  );
}

/// Resolve Erlang local call shadowing and syntactic forms before runtime calls.
[[nodiscard]] AlVal xar_erl_call_expr(auto expr, auto env, auto stbl, auto in_seq, auto lvl) {
  const auto hd = al_head(expr);
  const auto args = al_tail(expr);
  const auto hn = al_str(hd);
  const auto n = xar_proper_list_len(args);
  const auto kw = xar_erl_env_kw(env);
  const auto u = xar_erl_env_used(env);
  const auto lhit = al_get(xar_erl_env_rmap(env), hn);
  return xar_cge_m_cond(
    hn,
    n,
    xar_erl_m_call(args, env, stbl),
    (al_equal(hn, "__xar_t15_call"))(xar_t15_erl_render_call(args, env, stbl, lvl)),
    (al_equal(hn, "__xar_t15_generic"))(xar_t15_erl_render_generic(args, env, stbl, lvl)),
    (al_equal(hn, "__xar_t18b_dyn_pack"))(xar_t18b_erl_dyn_pack(args, env, stbl)),
    (al_equal(hn, "__xar_t18b_dyn_call"))(xar_t18b_erl_dyn_call(args, env, stbl)),
    (al_equal(hn, "__xar_t21_vecop"))(xar_t21_render_erl(args, env, stbl)),
    ((!al_truthy(xar_special_head_p(hn))) && (!al_is_null(lhit)))([&]() -> AlVal {
      const auto [avals0, u1] = xar_erl_expr_list(args, env, stbl, nullptr);
      const auto avals = xar_erl_pack_rest_args(avals0, xar_lamvar_call_k(hd, stbl));
      return al_values(al_cat(lhit, "(", al_string_join(avals, ", "), ")"), u1);
    }()),
    (al_equal(hn, "quote"))(al_values(al_if(al_is_pair(args), [&]() { return xar_indent_cont(xar_erl_render_quote(al_head(args), kw), xar_indent(lvl)); }, [&]() { return "nil"; }), u)),
    (al_equal(hn, "quasiquote"))(al_if(al_is_pair(args), [&]() { return xar_erl_render_qq(al_head(args), env, stbl); }, [&]() { return al_values("nil", u); })),
    (al_equal(hn, "__xa_vec_lit"))([&]() -> AlVal {
      const auto [cnt, inner] = xar_peel_singleton_vec(expr, int64_t{0});
      if (cnt >= int64_t{2}) {
        const auto [is, u1] = xar_erl_expr(inner, env, stbl, nullptr, int64_t{0});
        return al_values(xar_repeat_wrap("al_vec([", "])", cnt, is), u1);
      } else {
        const auto [avals, u1] = xar_erl_expr_list(args, env, stbl, nullptr);
        return al_values(xar_erl_fmt_delim("al_vec([", "])", avals, al_narrow<int64_t>(lvl), int64_t{100}), u1);
      }
    }()),
    (al_equal(hn, "->>"))(xar_erl_expr(xar_desugar_thread(args, env), env, stbl, in_seq, lvl)),
    (al_equal(hn, "if"))([&]() -> AlVal {
      if (n < int64_t{2}) {
        return al_values("nil", u);
      } else {
        return xar_erl_render_if(
          al_head(args),
          al_head(al_tail(args)),
          al_if((n >= int64_t{3}), [&]() { return al_head(al_tail(al_tail(args))); }, [&]() { return nullptr; }),
          env,
          stbl,
          lvl
        );
      }
    }()),
    (al_equal(hn, "cond"))(xar_erl_render_cond_loop(args, env, stbl, lvl)),
    (xar_str_eq2(hn, "and", "or"))(xar_erl_render_andor(hn, args, env, stbl, lvl)),
    (al_equal(hn, "not") && (n == int64_t{1}))([&]() -> AlVal {
      const auto [s, u1] = xar_erl_cond(al_head(args), env, stbl);
      return al_values(al_cat("(not ", s, ")"), u1);
    }()),
    (xar_str_eq2(hn, "let", "par-let"))([&]() -> AlVal {
      if (!al_is_pair(args)) {
        return al_values("nil", u);
      } else {
        return xar_erl_render_let(
          al_head(args),
          al_if(al_is_null(al_tail(args)), [&]() { return al_list(nullptr); }, [&]() { return al_tail(args); }),
          al_equal(hn, "par-let"),
          env,
          stbl,
          in_seq,
          lvl
        );
      }
    }()),
    (al_equal(hn, "let*"))([&]() -> AlVal {
      if (!al_is_pair(args)) {
        return al_values("nil", u);
      } else {
        return xar_erl_render_letstar(
          al_head(args),
          al_if(al_is_null(al_tail(args)), [&]() { return al_list(nullptr); }, [&]() { return al_tail(args); }),
          env,
          stbl,
          in_seq,
          lvl
        );
      }
    }()),
    (xar_str_eq2(hn, "bind", "mv-let"))([&]() -> AlVal {
      if (n < int64_t{2}) {
        return al_values("nil", u);
      } else {
        return xar_erl_render_mvlet(
          al_head(args),
          al_head(al_tail(args)),
          al_if(al_is_null(al_tail(al_tail(args))), [&]() { return al_list(nullptr); }, [&]() { return al_tail(al_tail(args)); }),
          env,
          stbl,
          in_seq,
          lvl
        );
      }
    }()),
    (al_equal(hn, "progn"))(xar_erl_render_body(args, env, stbl, in_seq, lvl)),
    (al_equal(hn, "with-arena"))([&]() -> AlVal {
      const auto ilvl = al_if(al_truthy(in_seq), [&]() { return lvl; }, [&]() { return al_fx_add(lvl, int64_t{1}); });
      const auto [bstr, u1] = xar_erl_render_body(args, env, stbl, true, ilvl);
      if (al_truthy(in_seq)) {
        return al_values(al_cat("% with-arena\n", xar_indent(ilvl), bstr), u1);
      } else {
        return al_values(al_cat("begin\n", xar_indent(ilvl), "% with-arena\n", xar_indent(ilvl), bstr, "\n", xar_indent(lvl), "end"), u1);
      }
    }()),
    (al_equal(hn, "case"))(al_if((!al_is_pair(args)), [&]() { return al_values("nil", u); }, [&]() { return xar_erl_render_case(al_head(args), al_tail(args), env, stbl, lvl); })),
    (al_equal(hn, "match"))(al_if((!al_is_pair(args)), [&]() { return al_values("nil", u); }, [&]() { return xar_erl_render_match(al_head(args), al_tail(args), env, stbl, lvl); })),
    t(xar_erl_render_control_call(hn, args, n, env, stbl, al_narrow<int64_t>(lvl), kw, u))
  );
}

/// Render `requires` or `ensures` contract predicates as indented `al_assert(..., kind)` Erlang expressions.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_erl_render_asserts(auto exprs, auto kind, auto env, auto stbl, auto acc) {
  if (al_is_null(exprs)) {
    return std::make_tuple(al_reverse(acc), xar_erl_env_used(env));
  } else {
    const auto [cs, u1] = xar_erl_cond(al_head(exprs), env, stbl);
    return xar_erl_render_asserts(
      al_tail(exprs),
      kind,
      xar_erl_env_with_used(env, u1),
      stbl,
      al_cons(al_cat("    al_assert(", cs, ", \"", kind, "\")"), acc)
    );
  }
}

