// [Alien pure view (cpp) | 36 fns, 2 structs | 20 effectful]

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
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }

namespace acr_http_client {

// export: httpclientresp, format-http-request-wire, read-http-response-loop, read-http-response-cap, http-request-impl, tls-read-http-response-loop, tls-read-http-response-cap, https-fetch-pinned-impl, https-fetch-dial-impl, tls-connect-safe, http-ipv4-literal-p, http-authority-split, httprespex, make-httprespex, httprespex-p, httprespex-status, httprespex-version, httprespex-header-list, httprespex-head-bytes, httprespex-body, httprespex-keep-alive, httpreadex, make-httpreadex, httpreadex-p, httpreadex-tag, httpreadex-why, httpreadex-resp, httpreadex-rest, httpreadex-src, read-http-response-ex, tls-read-http-response-ex, httppoolidle, pool-expire-entries, pool-idle-count, pool-expire-idle, pool-exchange, pool-pop-live, pool-headers-safe-p

// namespace net = acr_net  (import acr_net)
// namespace tls = acr_tls  (import acr_tls)
// using namespace acr_http_parse  (import acr_http_parse)

/// Parsed HTTP/1.1 client response record returned by plain TCP and TLS 1.3 client readers.
using HttpClientResp = AlMap /* record {:body: std::string, :headers: std::unordered_map<std::string, AlVal>, :reason: std::string, :status: int64_t, :version: std::string} */;

/// Typed final response: status, version, raw header lines (name . value) in wire order, the final head's raw byte
/// count, the body, and whether the connection may be pooled (RFC 9112 framing, no bytes past the body).
struct HttpRespEx {
  int64_t status;
  std::string version;
  std::vector<std::pair<std::string, std::string>> header_list;
  int64_t head_bytes;
  std::string body;
  bool keep_alive;
};

[[nodiscard]] inline HttpRespEx make_httprespex(int64_t status, std::string version, std::vector<std::pair<std::string, std::string>> header_list, int64_t head_bytes, std::string body, bool keep_alive) {
  return HttpRespEx{std::move(status), std::move(version), std::move(header_list), std::move(head_bytes), std::move(body), std::move(keep_alive)};
}

/// Outcome of an -ex read: tag 'ok (resp set), 'timeout, 'head-too-large, 'body-too-large, 'protocol, 'closed (clean
/// EOF before any response byte), 'reset0 (a read failure before any byte) or 'reset; a detail, the rest and the source.
struct HttpReadEx {
  AlSym tag;
  std::string why;
  std::optional<HttpRespEx> resp;
  std::string rest;
  Dlsrc src;
};

[[nodiscard]] inline HttpReadEx make_httpreadex(AlSym tag, std::string why, std::optional<HttpRespEx> resp, std::string rest, Dlsrc src) {
  return HttpReadEx{std::move(tag), std::move(why), std::move(resp), std::move(rest), std::move(src)};
}

/// Each origin has a bounded list of truly idle sockets with monotonic expiries.
using HttpPoolIdle = std::unordered_map<std::string, std::vector<std::pair<int64_t, int64_t>>>;

struct HttpRespEx;
struct HttpReadEx;
[[nodiscard]] std::pair<std::optional<HttpClientResp>, bool> read_http_response_cap(int64_t fd, std::string buf, std::string method, int64_t timeout_ms, int64_t rem_1xx, int64_t max_body);
template <typename K = AlVal, typename U = AlVal>
[[nodiscard]] std::optional<HttpClientResp> acr_http_send_request(std::string host, int64_t port, std::string method, std::string req_path, std::optional<std::unordered_map<K, U>> headers, std::string body, int64_t timeout_ms);
[[nodiscard]] std::tuple<AlSym, std::optional<HttpClientResp>, std::string, tls::Tlsconnection> tls_read_http_response_cap(tls::Tlsconnection conn, std::string buf, std::string method, int64_t timeout_ms, int64_t rem_1xx, int64_t max_body);
[[nodiscard]] HttpReadEx resp_ex_loop(Dlsrc s, std::string buf, std::string method, int64_t dl, int64_t max_head, int64_t max_body, int64_t used, int64_t n);
[[nodiscard]] HttpReadEx resp_ex_body(Dlsrc s, std::string rest, std::string method, int64_t dl, int64_t max_body, std::string ver, int64_t status, Httpheaders hm, std::vector<std::pair<std::string, std::string>> hl, int64_t hb);

/// Copies s[i..n) into sb omitting all ASCII whitespace and control bytes (<= 0x20 or 0x7F).
// local
// !unique: sb: !strbuf
[[nodiscard]] std::string strip_wire_atom_loop(std::string s, int64_t i, int64_t n, Strbuf sb) {
  if (i >= n) {
    return strbuf_to_str(sb);
  } else {
    const auto c = al_at(s, i);
    if ((c <= int64_t{32}) || (c == int64_t{127})) {
      return strip_wire_atom_loop(s, al_fx_add(i, int64_t{1}), n, sb);
    } else {
      return strip_wire_atom_loop(s, al_fx_add(i, int64_t{1}), n, strbuf_push_byte_bang(sb, c));
    }
  }
}

/// Sanitizes a request-line or Host authority atom against CRLF/CTL/space smuggling (zero-copy when already clean).
// local
[[nodiscard]] std::string sanitize_wire_atom(std::string s) {
  if (al_truthy(wire_atom_p(s))) {
    return s;
  } else {
    return strip_wire_atom_loop(s, int64_t{0}, al_len(s), strbuf_new(al_len(s)));
  }
}

/// Formats a validated HTTP/1.1 request wire message with sanitized request-line, headers, Host, Connection, and
/// Content-Length. Suppresses Content-Length when Transfer-Encoding is already supplied.
template <typename K = AlVal, typename U = AlVal>
[[nodiscard]] std::string format_http_request_wire(std::string host, int64_t port, std::string method, std::string req_path, std::optional<std::unordered_map<K, U>> headers, std::string body, bool keep_alive) {
  const auto hdrs = al_if(al_is_map(headers), [&]() { return headers; }, [&]() { return AlMap{}; });
  const auto req_body = al_if(al_is_str(body), [&]() { return body; }, [&]() { return ""; });
  const auto safe_method = sanitize_wire_atom(method);
  const auto safe_path = [&]() -> AlVal {
    const auto sp = sanitize_wire_atom(req_path);
    if (al_len(sp) > int64_t{0}) {
      return sp;
    } else {
      return "/";
    }
  }();
  const auto safe_host = sanitize_wire_atom(host);
  const auto req_line = al_cat(safe_method, " ", safe_path, " HTTP/1.1\r\n");
  const auto ft = format_headers_tracked(
    hdrs,
    al_map_keys(hdrs),
    al_list(req_line),
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    true,
    nullptr
  );
  const auto h1 = al_at_c<0>(ft);
  const auto has_cl = al_at_c<1>(ft);
  const auto has_conn = al_at_c<2>(ft);
  const auto has_te = al_at_c<3>(ft);
  const auto has_host = al_at_c<4>(ft);
  const auto host_hdr = [&]() -> AlVal {
    if ((al_len(safe_host) > int64_t{0}) &&
      (al_bytes_find_byte(safe_host, int64_t{0}, int64_t{58}) >= int64_t{0}) &&
      (!(al_at_c<0>(safe_host) == int64_t{91}))) {
      return al_cat("[", safe_host, "]");
    } else {
      return safe_host;
    }
  }();
  const auto h2 = al_if(al_truthy(has_host), [&]() { return h1; }, [&]() { return al_cons(al_cat("Host: ", host_hdr, ":", al_str(port), "\r\n"), h1); });
  const auto h3 = al_if(al_truthy(has_conn), [&]() { return h2; }, [&]() { return al_cons((keep_alive ? "Connection: keep-alive\r\n" : "Connection: close\r\n"), h2); });
  const auto h4 = [&]() -> AlVal {
    if (al_truthy(has_cl) ||
      al_truthy(has_te) ||
      ((al_len(req_body) == int64_t{0}) &&
        (al_equal(safe_method, "GET") || al_equal(safe_method, "HEAD")))) {
      return h3;
    } else {
      return al_cons(al_cat("Content-Length: ", al_str(al_len(req_body)), "\r\n"), h3);
    }
  }();
  const auto parts = al_if((al_len(req_body) > int64_t{0}), [&]() { return al_cons(req_body, al_cons("\r\n", h4)); }, [&]() { return al_cons("\r\n", h4); });
  return al_bytes_concat(al_reverse(parts));
}

/// Validates response Transfer-Encoding and Content-Length framing headers per RFC 9110 Section 8.6
/// and RFC 9112 Sections 6.1/6.3, including for bodyless responses (101, 204, 304, HEAD, CONNECT 2xx).
// local
[[nodiscard]] bool resp_framing_ok_p(int64_t status, bool upgrade, bool has_te, std::string te, bool has_cl, int64_t cl) {
  if ((upgrade || (status == int64_t{204})) && (has_te || has_cl)) {
    return false;
  } else if (has_te && has_cl) {
    return false;
  } else if (has_te && (!(al_equal(http_ascii_lower(http_trim_ows(te)), "chunked")))) {
    return false;
  } else if (has_cl && (cl < int64_t{0})) {
    return false;
  } else {
    return true;
  }
}

/// read-http-response-cap with the default 16 MiB response body bound.
// effects: !io
[[nodiscard]] std::pair<std::optional<HttpClientResp>, bool> read_http_response_loop(int64_t fd, std::string buf, std::string method, int64_t timeout_ms, int64_t rem_1xx) {
  return read_http_response_cap(fd, buf, method, timeout_ms, rem_1xx, int64_t{16777216});
}

/// Reads and parses an HTTP/1.1 response from connected socket fd, skipping bounded 1xx interim
/// responses (other than 101 Switching Protocols) per RFC 9110/9112 before parsing the final response;
/// a body (declared or read) over max-body fails the read.
// effects: !io
[[nodiscard]] std::pair<std::optional<HttpClientResp>, bool> read_http_response_cap(int64_t fd, std::string buf, std::string method, int64_t timeout_ms, int64_t rem_1xx, int64_t max_body) {
  const auto hr = read_header_block(fd, buf, int64_t{65536}, timeout_ms, int64_t{0});
  if (!(al_eq(al_at_c<0>(hr), al_sym("ok")))) {
    return std::pair<std::optional<HttpClientResp>, bool>{nullptr, nullptr};
  } else {
    const auto hdr_block = al_at_c<1>(hr);
    const auto rest0 = al_at_c<2>(hr);
    const auto hblen = al_len(hdr_block);
    const auto first_crlf = al_string_find(hdr_block, "\r\n", int64_t{0});
    const auto sline = al_if((first_crlf >= int64_t{0}), [&]() { return al_sub(hdr_block, int64_t{0}, first_crlf); }, [&]() { return hdr_block; });
    const auto hdr_start = al_if((first_crlf >= int64_t{0}), [&]() { return al_fx_add(first_crlf, int64_t{2}); }, [&]() { return hblen; });
    const auto sl = al_if(al_truthy(http_head_framing_ok_p(hdr_block)), [&]() { return parse_status_line(sline); }, [&]() { return std::vector<AlVal>{al_sym("err"), "invalid header framing", int64_t{0}, ""}; });
    if (!(al_eq(al_at_c<0>(sl), al_sym("ok")))) {
      return std::pair<std::optional<HttpClientResp>, bool>{nullptr, nullptr};
    } else {
      const auto version = al_at_c<1>(sl);
      const auto status = al_at_c<2>(sl);
      const auto reason = al_at_c<3>(sl);
      const auto headers0 = http_parse_headers(hdr_block, hdr_start, hblen);
      const auto headers = al_if(al_is_null(headers0), [&]() { return AlMap{}; }, [&]() { return headers0; });
      const auto has_te = al_has(headers, "transfer-encoding");
      const auto te0 = al_if(al_truthy(has_te), [&]() { return al_get(headers, "transfer-encoding"); }, [&]() { return ""; });
      const auto te = al_if(al_is_str(te0), [&]() { return te0; }, [&]() { return ""; });
      const auto has_cl = al_has(headers, "content-length");
      const auto cl0 = al_if(al_truthy(has_cl), [&]() { return al_get(headers, "content-length"); }, [&]() { return ""; });
      const auto cl = al_if((al_truthy(has_cl) && al_is_str(cl0)), [&]() { return http_parse_nonneg_int(cl0); }, [&]() { return int64_t{-1}; });
      const auto is_interim = ((status >= int64_t{100}) && (status < int64_t{200}) && (!(status == int64_t{101})));
      const auto upgrade = ((status == int64_t{101}) ||
        (al_equal(method, "CONNECT") && (status >= int64_t{200}) && (status < int64_t{300})));
      const auto no_body = al_or(
        upgrade,
        [&]() -> AlVal {
          return (al_equal(method, "HEAD") || (status == int64_t{204}) || (status == int64_t{304}));
        }
      );
      if (al_is_null(headers0)) {
        return std::pair<std::optional<HttpClientResp>, bool>{nullptr, nullptr};
      } else if (al_truthy(is_interim)) {
        if (al_truthy(has_te) || al_truthy(has_cl) || (rem_1xx <= int64_t{0})) {
          return std::pair<std::optional<HttpClientResp>, bool>{nullptr, nullptr};
        } else {
          return read_http_response_cap(
            fd,
            rest0,
            method,
            timeout_ms,
            al_fx_sub(rem_1xx, int64_t{1}),
            max_body
          );
        }
      } else if (!(resp_framing_ok_p(
        status,
        al_truthy(upgrade),
        al_truthy(has_te),
        te,
        al_truthy(has_cl),
        cl
      ))) {
        return std::pair<std::optional<HttpClientResp>, bool>{nullptr, nullptr};
      } else if (al_truthy(no_body)) {
        return std::pair<std::optional<HttpClientResp>, bool>{AlMap{
          {al_sym(":status"), status},
          {al_sym(":reason"), reason},
          {al_sym(":version"), version},
          {al_sym(":headers"), headers},
          {al_sym(":body"), ""},
        }, nullptr};
      } else {
        const auto br = [&]() -> AlVal {
          if (al_truthy(has_te)) {
            return http_read_chunked(fd, rest0, max_body, timeout_ms);
          } else if (al_truthy(has_cl)) {
            if (cl <= max_body) {
              return http_read_exact_body(fd, rest0, cl, timeout_ms);
            } else {
              return std::vector<AlVal>{al_sym("err"), "invalid content length", ""};
            }
          } else if (al_len(rest0) > int64_t{0}) {
            return read_until_eof_loop(fd, max_body, timeout_ms, al_len(rest0), al_list(rest0));
          } else {
            return read_until_eof_loop(fd, max_body, timeout_ms, int64_t{0}, nullptr);
          }
        }();
        if (!(al_eq(al_at_c<0>(br), al_sym("ok")))) {
          return std::pair<std::optional<HttpClientResp>, bool>{nullptr, nullptr};
        } else {
          return std::pair<std::optional<HttpClientResp>, bool>{AlMap{
            {al_sym(":status"), status},
            {al_sym(":reason"), reason},
            {al_sym(":version"), version},
            {al_sym(":headers"), headers},
            {al_sym(":body"), al_at_c<1>(br)},
          }, al_and(
            al_or(has_te, [&]() -> AlVal { return has_cl; }),
            [&]() -> AlVal {
              return al_and(
                (al_len(al_at_c<2>(br)) == int64_t{0}),
                [&]() -> AlVal {
                  return al_and(
                    (!(al_truthy(has_te) && al_equal(version, "HTTP/1.0"))),
                    [&]() -> AlVal {
                      return http_should_keep_alive_p(version, headers);
                    }
                  );
                }
              );
            }
          )};
        }
      }
    }
  }
}

/// Reads and parses an HTTP/1.1 response from connected socket fd, returning response record or nil.
// local
// effects: !io
[[nodiscard]] std::optional<HttpClientResp> read_http_response(int64_t fd, std::string method, int64_t timeout_ms) {
  return al_head(read_http_response_loop(fd, "", method, timeout_ms, int64_t{16}));
}

/// Validates the request target and performs the request for acr-http-request, returning the response or nil.
// effects: !io
template <typename K = AlVal, typename U = AlVal>
[[nodiscard]] std::optional<HttpClientResp> http_request_impl(std::string host, int64_t port, std::string method, std::string path, std::optional<std::unordered_map<K, U>> headers, std::string body, int64_t timeout_ms) {
  const auto req_path = al_if((al_is_str(path) && (al_len(path) > int64_t{0})), [&]() { return path; }, [&]() { return "/"; });
  if (!(al_is_str(method) &&
    al_truthy(http_token_range_p(method, int64_t{0}, al_len(method))) &&
    al_truthy(wire_atom_p(req_path)) &&
    al_truthy(wire_atom_p(host)))) {
    return std::nullopt;
  } else {
    return acr_http_send_request(host, port, method, req_path, headers, body, timeout_ms);
  }
}

/// Connects, writes one validated HTTP/1.1 request, and reads the response for acr-http-request.
// local
// effects: !io
template <typename K, typename U>
[[nodiscard]] std::optional<HttpClientResp> acr_http_send_request(std::string host, int64_t port, std::string method, std::string req_path, std::optional<std::unordered_map<K, U>> headers, std::string body, int64_t timeout_ms) {
  const auto fd = net::acr_tcp_connect_opt(host, port, timeout_ms);
  if (al_is_null(fd)) {
    return std::nullopt;
  } else {
    const auto wire = format_http_request_wire(host, port, method, req_path, headers, body, false);
    const auto nw = net::acr_tcp_write_opt(fd, wire, timeout_ms);
    if (al_is_null(nw) || (!(nw == al_len(wire)))) {
      (void)(net::acr_tcp_close(fd));
      return std::nullopt;
    } else {
      const auto resp = read_http_response(fd, method, timeout_ms);
      (void)(net::acr_tcp_close(fd));
      return al_narrow<std::optional<HttpClientResp>>(resp);
    }
  }
}

/// tls-read-http-response-cap with the default 16 MiB response body bound.
// effects: !io
[[nodiscard]] std::tuple<AlSym, std::optional<HttpClientResp>, std::string, tls::Tlsconnection> tls_read_http_response_loop(tls::Tlsconnection conn, std::string buf, std::string method, int64_t timeout_ms, int64_t rem_1xx) {
  return tls_read_http_response_cap(conn, buf, method, timeout_ms, rem_1xx, int64_t{16777216});
}

/// Reads and parses an HTTP/1.1 response over TLS 1.3, skipping bounded 1xx interim responses
/// (other than 101 Switching Protocols) per RFC 9110/9112; a body over max-body fails the read.
/// Returns #('ok resp next-buf conn1) or #('err nil "" conn1).
// effects: !io
[[nodiscard]] std::tuple<AlSym, std::optional<HttpClientResp>, std::string, tls::Tlsconnection> tls_read_http_response_cap(tls::Tlsconnection conn, std::string buf, std::string method, int64_t timeout_ms, int64_t rem_1xx, int64_t max_body) {
  (void)(tls_read_header_block(conn, buf, int64_t{65536}, timeout_ms, int64_t{0}));
  if (false) {
    return std::make_tuple(al_sym("err"), std::nullopt, "", c1);
  }
  if (false) {
    const auto hblen = al_len(hdr_block);
    const auto first_crlf = al_string_find(hdr_block, "\r\n", int64_t{0});
    const auto sline = al_if((first_crlf >= int64_t{0}), [&]() { return al_sub(hdr_block, int64_t{0}, first_crlf); }, [&]() { return hdr_block; });
    const auto hdr_start = al_if((first_crlf >= int64_t{0}), [&]() { return al_fx_add(first_crlf, int64_t{2}); }, [&]() { return hblen; });
    const auto sl = al_if(al_truthy(http_head_framing_ok_p(hdr_block)), [&]() { return parse_status_line(sline); }, [&]() { return std::vector<AlVal>{al_sym("err"), "invalid header framing", int64_t{0}, ""}; });
    if (!(al_eq(al_at_c<0>(sl), al_sym("ok")))) {
      return std::make_tuple(al_sym("err"), std::nullopt, "", c1);
    } else {
      const auto version = al_at_c<1>(sl);
      const auto status = al_at_c<2>(sl);
      const auto reason = al_at_c<3>(sl);
      const auto headers0 = http_parse_headers(hdr_block, hdr_start, hblen);
      const auto headers = al_if(al_is_null(headers0), [&]() { return AlMap{}; }, [&]() { return headers0; });
      const auto has_te = al_has(headers, "transfer-encoding");
      const auto te0 = al_if(al_truthy(has_te), [&]() { return al_get(headers, "transfer-encoding"); }, [&]() { return ""; });
      const auto te = al_if(al_is_str(te0), [&]() { return te0; }, [&]() { return ""; });
      const auto has_cl = al_has(headers, "content-length");
      const auto cl0 = al_if(al_truthy(has_cl), [&]() { return al_get(headers, "content-length"); }, [&]() { return ""; });
      const auto cl = al_if((al_truthy(has_cl) && al_is_str(cl0)), [&]() { return http_parse_nonneg_int(cl0); }, [&]() { return int64_t{-1}; });
      const auto is_interim = ((status >= int64_t{100}) && (status < int64_t{200}) && (!(status == int64_t{101})));
      const auto upgrade = ((status == int64_t{101}) ||
        (al_equal(method, "CONNECT") && (status >= int64_t{200}) && (status < int64_t{300})));
      const auto no_body = al_or(
        upgrade,
        [&]() -> AlVal {
          return (al_equal(method, "HEAD") || (status == int64_t{204}) || (status == int64_t{304}));
        }
      );
      if (al_is_null(headers0)) {
        return std::make_tuple(al_sym("err"), std::nullopt, "", c1);
      } else if (al_truthy(is_interim)) {
        if (al_truthy(has_te) || al_truthy(has_cl) || (rem_1xx <= int64_t{0})) {
          return std::make_tuple(al_sym("err"), std::nullopt, "", c1);
        } else {
          return tls_read_http_response_cap(
            c1,
            rest0,
            method,
            timeout_ms,
            al_fx_sub(rem_1xx, int64_t{1}),
            max_body
          );
        }
      } else if (!(resp_framing_ok_p(
        status,
        al_truthy(upgrade),
        al_truthy(has_te),
        te,
        al_truthy(has_cl),
        cl
      ))) {
        return std::make_tuple(al_sym("err"), std::nullopt, "", c1);
      } else if (al_truthy(no_body)) {
        return std::make_tuple(
          al_sym("ok"),
          AlMap{
            {al_sym(":status"), status},
            {al_sym(":reason"), reason},
            {al_sym(":version"), version},
            {al_sym(":headers"), headers},
            {al_sym(":body"), ""},
          },
          rest0,
          c1
        );
      } else if (al_truthy(has_te)) {
        (void)(tls_read_chunked_loop(c1, rest0, max_body, timeout_ms, int64_t{0}, nullptr));
        if (false) {
          return std::make_tuple(al_sym("err"), std::nullopt, "", c2);
        }
        if (false) {
          return std::make_tuple(al_sym("err"), std::nullopt, "", c2);
        }
        if (false) {
          return std::make_tuple(
            al_sym("ok"),
            AlMap{
              {al_sym(":status"), status},
              {al_sym(":reason"), reason},
              {al_sym(":version"), version},
              {al_sym(":headers"), headers},
              {al_sym(":body"), body},
            },
            rest1,
            c2
          );
        }
        return {};
      } else if (al_truthy(has_cl)) {
        if (cl > max_body) {
          return std::make_tuple(al_sym("err"), std::nullopt, "", c1);
        } else {
          (void)(tls_read_exact_body(c1, rest0, cl, timeout_ms));
          if (false) {
            return std::make_tuple(al_sym("err"), std::nullopt, "", c2);
          }
          if (false) {
            return std::make_tuple(al_sym("err"), std::nullopt, "", c2);
          }
          if (false) {
            return std::make_tuple(
              al_sym("ok"),
              AlMap{
                {al_sym(":status"), status},
                {al_sym(":reason"), reason},
                {al_sym(":version"), version},
                {al_sym(":headers"), headers},
                {al_sym(":body"), body},
              },
              rest1,
              c2
            );
          }
          return {};
        }
      } else {
        const auto br = al_if((al_len(rest0) > int64_t{0}), [&]() { return tls_read_until_eof_loop(c1, max_body, timeout_ms, al_len(rest0), al_list(rest0)); }, [&]() { return tls_read_until_eof_loop(c1, max_body, timeout_ms, int64_t{0}, nullptr); });
        (void)(br);
        if (false) {
          return std::make_tuple(al_sym("err"), std::nullopt, "", c2);
        }
        if (false) {
          return std::make_tuple(al_sym("err"), std::nullopt, "", c2);
        }
        if (false) {
          return std::make_tuple(
            al_sym("ok"),
            AlMap{
              {al_sym(":status"), status},
              {al_sym(":reason"), reason},
              {al_sym(":version"), version},
              {al_sym(":headers"), headers},
              {al_sym(":body"), body},
            },
            rest1,
            c2
          );
        }
        return {};
      }
    }
  }
  return {};
}

/// Decimal value of s[i, hi), or -1 when any byte is not an ASCII digit.
// local
[[nodiscard]] int64_t dec_val(std::string s, int64_t i, int64_t hi, int64_t acc) {
  if (i >= hi) {
    return acc;
  } else if ((al_at(s, i) < int64_t{48}) || (al_at(s, i) > int64_t{57})) {
    return int64_t{-1};
  } else {
    return dec_val(
      s,
      al_fx_add(i, int64_t{1}),
      hi,
      al_fx_add(al_fx_mul(acc, int64_t{10}), al_fx_sub(al_at(s, i), int64_t{48}))
    );
  }
}

/// True when s[lo, hi) is a canonical decimal (1-5 digits, no leading zero) within [min-v, max-v].
// local
[[nodiscard]] bool dec_ok_p(std::string s, int64_t lo, int64_t hi, int64_t min_v, int64_t max_v) {
  const auto n = al_fx_sub(hi, lo);
  return ((n > int64_t{0}) &&
    (n <= int64_t{5}) &&
    ((n == int64_t{1}) || (!(al_at(s, lo) == int64_t{48}))) &&
    al_truthy([&]() -> AlVal {
      const auto v = dec_val(s, lo, hi, int64_t{0});
      return ((v >= min_v) && (v <= max_v));
    }()));
}

/// True when ip[i..] completes a canonical IPv4 dotted quad.
// local
[[nodiscard]] bool ipv4_octets_p(std::string ip, int64_t i, int64_t n, int64_t parts) {
  const auto d = al_bytes_find_byte(ip, i, int64_t{46});
  const auto e = al_if((d < int64_t{0}), [&]() { return n; }, [&]() { return d; });
  if (!(dec_ok_p(ip, i, e, int64_t{0}, int64_t{255}))) {
    return false;
  } else if (d < int64_t{0}) {
    return (parts == int64_t{3});
  } else {
    return ((parts < int64_t{3}) &&
      ipv4_octets_p(ip, al_fx_add(d, int64_t{1}), n, al_fx_add(parts, int64_t{1})));
  }
}

/// True when ip is a canonical IPv4 dotted quad (no leading zeros), the only literal ACR TCP and TLS dial verbatim.
[[nodiscard]] bool http_ipv4_literal_p(std::string ip) {
  return ((al_len(ip) <= int64_t{15}) && ipv4_octets_p(ip, int64_t{0}, al_len(ip), int64_t{0}));
}

/// True when every byte of s[i, hi) is an ASCII letter, digit, '.', '-', or '_' (reg-name host byte).
// local
[[nodiscard]] bool host_chars_p(std::string s, int64_t i, int64_t hi) {
  if (i >= hi) {
    return true;
  } else {
    const auto c = al_at(s, i);
    return ((((c >= int64_t{48}) && (c <= int64_t{57})) ||
        ((c >= int64_t{97}) && (c <= int64_t{122})) ||
        ((c >= int64_t{65}) && (c <= int64_t{90})) ||
        (c == int64_t{46}) ||
        (c == int64_t{45}) ||
        (c == int64_t{95})) &&
      host_chars_p(s, al_fx_add(i, int64_t{1}), hi));
  }
}

/// Split a "host[:port]" or "[v6][:port]" authority into (host . port) with brackets stripped and port 0 when
/// absent; host is "" when the authority is invalid (CTL, space, userinfo, path, bad IPv6/port, or over 262 bytes).
[[nodiscard]] std::pair<std::string, int64_t> http_authority_split(std::string a) {
  const auto n = al_len(a);
  if ((n == int64_t{0}) || (n > int64_t{262})) {
    return std::pair<std::string, int64_t>{"", int64_t{0}};
  } else if (al_at_c<0>(a) == int64_t{91}) {
    const auto rb = al_bytes_find_byte(a, int64_t{0}, int64_t{93});
    const auto lit = al_if((rb > int64_t{1}), [&]() { return al_sub(a, int64_t{0}, al_fx_add(rb, int64_t{1})); }, [&]() { return ""; });
    if (!((rb > int64_t{1}) &&
      (al_bytes_find_byte(lit, int64_t{1}, int64_t{58}) >= int64_t{0}) &&
      al_truthy(tls::acr_tls_hostname_match(lit, al_list(lit), "", true)))) {
      return std::pair<std::string, int64_t>{"", int64_t{0}};
    } else if (al_fx_add(rb, int64_t{1}) == n) {
      return std::pair<std::string, int64_t>{al_sub(a, int64_t{1}, rb), int64_t{0}};
    } else if ((al_at(a, al_fx_add(rb, int64_t{1})) == int64_t{58}) &&
      dec_ok_p(a, al_fx_add(rb, int64_t{2}), n, int64_t{1}, int64_t{65535})) {
      return std::pair<std::string, int64_t>{al_sub(a, int64_t{1}, rb), dec_val(a, al_fx_add(rb, int64_t{2}), n, int64_t{0})};
    } else {
      return std::pair<std::string, int64_t>{"", int64_t{0}};
    }
  } else {
    const auto c = al_bytes_find_byte(a, int64_t{0}, int64_t{58});
    if (c < int64_t{0}) {
      return std::pair<std::string, int64_t>{al_if(host_chars_p(a, int64_t{0}, n), [&]() { return a; }, [&]() { return ""; }), int64_t{0}};
    } else if ((c > int64_t{0}) &&
      host_chars_p(a, int64_t{0}, c) &&
      dec_ok_p(a, al_fx_add(c, int64_t{1}), n, int64_t{1}, int64_t{65535})) {
      return std::pair<std::string, int64_t>{al_sub(a, int64_t{0}, c), dec_val(a, al_fx_add(c, int64_t{1}), n, int64_t{0})};
    } else {
      return std::pair<std::string, int64_t>{"", int64_t{0}};
    }
  }
}

/// Write one request on an established TLS connection, read the response and close the connection.
// local
// effects: !io
template <typename K = AlVal, typename U = AlVal>
[[nodiscard]] std::optional<HttpClientResp> tls_exchange_once(tls::Tlsconnection conn, std::string host, int64_t port, std::string method, std::string req_path, std::optional<std::unordered_map<K, U>> headers, std::string body, int64_t timeout_ms) {
  const auto wire = format_http_request_wire(host, port, method, req_path, headers, body, false);
  const auto c2 = tls::acr_tls_write(conn, wire);
  if (al_is_null(c2)) {
    return std::nullopt;
  } else {
    const auto rr = tls_read_http_response_loop(c2, "", method, timeout_ms, int64_t{16});
    (void)(tls::acr_tls_close(al_at_c<3>(rr)));
    if (al_eq(al_at_c<0>(rr), al_sym("ok"))) {
      return al_at_c<1>(rr);
    } else {
      return std::nullopt;
    }
  }
}

/// True when method and request target are valid for one HTTP/1.1 request line.
// local
[[nodiscard]] bool request_target_ok_p(std::string method, std::string req_path) {
  return (al_is_str(method) &&
    al_truthy(http_token_range_p(method, int64_t{0}, al_len(method))) &&
    al_truthy(wire_atom_p(req_path)));
}

/// Internal implementation of acr-https-fetch-pinned returning (? HttpClientResp).
// effects: (!io !fs-ro)
template <typename K = AlVal, typename U = AlVal>
[[nodiscard]] std::optional<HttpClientResp> https_fetch_pinned_impl(std::string host, int64_t port, std::string method, std::string path, std::optional<std::unordered_map<K, U>> headers, std::string body, std::string expected_pub, int64_t timeout_ms) {
  const auto req_path = al_if((al_is_str(path) && (al_len(path) > int64_t{0})), [&]() { return path; }, [&]() { return "/"; });
  if (!(request_target_ok_p(method, req_path) &&
    al_truthy(wire_atom_p(host)) &&
    (al_len(expected_pub) == int64_t{32}))) {
    return std::nullopt;
  } else {
    const auto conn = tls::acr_tls_connect_pinned(host, port, expected_pub, timeout_ms);
    if (al_is_null(conn)) {
      return std::nullopt;
    } else {
      return tls_exchange_once(conn, host, port, method, req_path, headers, body, timeout_ms);
    }
  }
}

/// Fail-closed acr-tls-connect-opts: a CA or client identity load that throws (non-PEM string read as a path,
/// NUL byte, missing or unreadable file) yields nil before any socket is opened instead of unwinding the caller.
// effects: (!io !fs-ro !try)
[[nodiscard]] std::optional<tls::Tlsconnection> tls_connect_safe(std::string host, int64_t port, std::string sni, std::unordered_map<AlSym, std::string> opts) {
  const auto r = al_try([=]() -> std::optional<tls::Tlsconnection> {
    return tls::acr_tls_connect_opts(host, port, sni, opts);
  });
  if (al_is_vec(r) && al_eq(al_at_c<0>(r), al_sym("ok"))) {
    return al_at_c<1>(r);
  } else {
    return std::nullopt;
  }
}

/// One-shot DNS-rebind-safe HTTPS: dials the canonical IPv4 dial-ip verbatim while sending the non-empty DNS name
/// sni as TLS server name (and as the default Host). tls-opts are acr-tls-connect-opts options that must carry a
/// 32-byte 'pin or a 'ca-pem (checked against sni) and never 'insecure-skip-verify; returns nil (never throws) on
/// bad input before connecting, on an unloadable 'ca-pem or client identity, or on any TLS/HTTP failure.
// effects: (!io !fs-ro !try)
template <typename K = AlVal, typename U = AlVal>
[[nodiscard]] std::optional<HttpClientResp> https_fetch_dial_impl(std::string dial_ip, int64_t port, std::string sni, std::string method, std::string path, std::optional<std::unordered_map<K, U>> headers, std::string body, std::unordered_map<AlSym, std::string> tls_opts, int64_t timeout_ms) {
  const auto req_path = al_if((al_is_str(path) && (al_len(path) > int64_t{0})), [&]() { return path; }, [&]() { return "/"; });
  const auto pin = al_map_get_or(tls_opts, al_sym("pin"), "");
  if (!(request_target_ok_p(method, req_path) &&
    http_ipv4_literal_p(dial_ip) &&
    (port > int64_t{0}) &&
    (port <= int64_t{65535}) &&
    (al_len(sni) > int64_t{0}) &&
    al_equal(http_authority_split(sni), al_cons(sni, int64_t{0})) &&
    al_equal(al_map_get_or(tls_opts, al_sym("insecure-skip-verify"), "false"), "false") &&
    ((al_len(pin) == int64_t{32}) ||
      (al_equal(pin, "") && (al_len(al_map_get_or(tls_opts, al_sym("ca-pem"), "")) > int64_t{0}))))) {
    return std::nullopt;
  } else {
    const auto conn = tls_connect_safe(
      dial_ip,
      port,
      sni,
      al_put(tls_opts, al_sym("timeout-ms"), al_str(timeout_ms))
    );
    if (al_is_null(conn)) {
      return std::nullopt;
    } else {
      return tls_exchange_once((*conn), sni, port, method, req_path, headers, body, timeout_ms);
    }
  }
}

/// HttpReadEx of a failed -dl read: 'too-large becomes big, a clean EOF or read failure before any byte of the first
/// head becomes 'closed / 'reset0. EOF or transport failure after any response bytes is 'reset.
// local
[[nodiscard]] HttpReadEx ex_fail(Dlres r, bool first, AlSym big) {
  const auto tg = dlres_tag(r);
  return make_httpreadex(
    [&]() -> AlVal {
      if (al_eq(tg, al_sym("timeout"))) {
        return al_sym("timeout");
      } else if (al_eq(tg, al_sym("too-large"))) {
        return big;
      } else if (first && al_eq(tg, al_sym("eof"))) {
        return al_sym("closed");
      } else if (first && al_eq(tg, al_sym("err"))) {
        return al_sym("reset0");
      } else if (al_eq(tg, al_sym("err")) ||
        al_eq(tg, al_sym("err-partial")) ||
        al_eq(tg, al_sym("eof")) ||
        al_eq(tg, al_sym("eof-partial"))) {
        return al_sym("reset");
      } else {
        return al_sym("protocol");
      }
    }(),
    dlres_data(r),
    nullptr,
    "",
    dlres_src(r)
  );
}

/// Raw (name . OWS-trimmed value) header lines of the validated head blk[i, n) in wire order.
// local
[[nodiscard]] std::vector<std::pair<std::string, std::string>> raw_header_list(std::string blk, int64_t i, int64_t n, std::vector<std::pair<std::string, std::string>> acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    const auto e0 = al_string_find(blk, "\r\n", i);
    const auto e = al_if(((e0 < int64_t{0}) || (e0 > n)), [&]() { return n; }, [&]() { return e0; });
    const auto c = al_bytes_find_byte(blk, i, int64_t{58});
    return raw_header_list(
      blk,
      al_fx_add(e, int64_t{2}),
      n,
      al_if(((c < int64_t{0}) || (c > e)), [&]() { return acc; }, [&]() { return al_cons(al_cons(al_sub(blk, i, c), http_trim_ows(al_sub(blk, al_fx_add(c, int64_t{1}), e))), acc); })
    );
  }
}

/// One HTTP/1.1 response from s (buf already buffered) before the absolute monotonic deadline dl: the raw bytes of every
/// interim 1xx head (at most 8; 101 is 'protocol "switching-protocols") and of the final head count against one
/// cumulative max-head cap, enforced before any body byte is parsed or read; the body is capped at max-body.
// effects: !io
[[nodiscard]] HttpReadEx read_http_response_ex(Dlsrc s, std::string buf, std::string method, int64_t dl, int64_t max_head, int64_t max_body) {
  return resp_ex_loop(s, buf, method, dl, max_head, max_body, int64_t{0}, int64_t{0});
}

/// read-http-response-ex over a TLS 1.3 connection (the result's source carries the latest connection).
// effects: !io
[[nodiscard]] HttpReadEx tls_read_http_response_ex(tls::Tlsconnection conn, std::string buf, std::string method, int64_t dl, int64_t max_head, int64_t max_body) {
  return read_http_response_ex(dltls(conn), buf, method, dl, max_head, max_body);
}

/// Head loop of read-http-response-ex: used raw head bytes so far and n interim heads consumed.
// local
// effects: !io
[[nodiscard]] HttpReadEx resp_ex_loop(Dlsrc s, std::string buf, std::string method, int64_t dl, int64_t max_head, int64_t max_body, int64_t used, int64_t n) {
  const auto hr = [&]() -> AlVal {
    if (al_fx_sub(max_head, used) < int64_t{4}) {
      return make_dlres(al_sym("too-large"), "head too large", "", s);
    } else {
      return read_header_range_dl(
        s,
        buf,
        "\r\n\r\n",
        al_fx_sub(al_fx_sub(max_head, used), int64_t{4}),
        dl
      );
    }
  }();
  if (!(al_eq(dlres_tag(hr), al_sym("ok")))) {
    return ex_fail(hr, (used == int64_t{0}), al_sym("head-too-large"));
  } else {
    const auto blk = dlres_data(hr);
    const auto s1 = dlres_src(hr);
    const auto fc0 = al_string_find(blk, "\r\n", int64_t{0});
    const auto fc = al_if((fc0 < int64_t{0}), [&]() { return al_len(blk); }, [&]() { return fc0; });
    const auto hs = al_if((fc0 < int64_t{0}), [&]() { return al_len(blk); }, [&]() { return al_fx_add(fc0, int64_t{2}); });
    const auto sl = al_if(al_truthy(http_head_framing_ok_p(blk)), [&]() { return parse_status_line(al_sub(blk, int64_t{0}, fc)); }, [&]() { return std::vector<AlVal>{al_sym("err"), "invalid header framing", int64_t{0}, ""}; });
    const auto hm = http_parse_headers(blk, hs, al_len(blk));
    const auto st = al_at_c<2>(sl);
    if ((!(al_eq(al_at_c<0>(sl), al_sym("ok")))) || al_is_null(hm)) {
      return make_httpreadex(al_sym("protocol"), "malformed response head", nullptr, "", s1);
    } else if (st == int64_t{101}) {
      return make_httpreadex(al_sym("protocol"), "switching-protocols", nullptr, "", s1);
    } else if ((st >= int64_t{100}) && (st < int64_t{200})) {
      if (al_has(hm, "transfer-encoding") || al_has(hm, "content-length")) {
        return make_httpreadex(
          al_sym("protocol"),
          "framing header in interim response",
          nullptr,
          "",
          s1
        );
      } else if (n >= int64_t{8}) {
        return make_httpreadex(al_sym("head-too-large"), "too many interim heads", nullptr, "", s1);
      } else {
        return resp_ex_loop(
          s1,
          dlres_rest(hr),
          method,
          dl,
          max_head,
          max_body,
          al_fx_add(used, al_fx_add(al_len(blk), int64_t{4})),
          al_fx_add(n, int64_t{1})
        );
      }
    } else {
      return resp_ex_body(
        s1,
        dlres_rest(hr),
        method,
        dl,
        max_body,
        al_at_c<1>(sl),
        st,
        hm,
        raw_header_list(blk, hs, al_len(blk), {}),
        al_fx_add(al_len(blk), int64_t{4})
      );
    }
  }
}

/// Body of a final response (RFC 9112 framing: HEAD, 204 and 304 have none; Transfer-Encoding with Content-Length,
/// a non-chunked coding or a bad length is 'protocol; a declared length over max-body fails before any body read).
// local
// effects: !io
[[nodiscard]] HttpReadEx resp_ex_body(Dlsrc s, std::string rest, std::string method, int64_t dl, int64_t max_body, std::string ver, int64_t status, Httpheaders hm, std::vector<std::pair<std::string, std::string>> hl, int64_t hb) {
  const auto has_te = al_has(hm, "transfer-encoding");
  const auto has_cl = al_has(hm, "content-length");
  const auto te0 = al_if(al_truthy(has_te), [&]() { return al_get(hm, "transfer-encoding"); }, [&]() { return ""; });
  const auto te = al_if(al_is_str(te0), [&]() { return te0; }, [&]() { return ""; });
  const auto cl0 = al_if(al_truthy(has_cl), [&]() { return al_get(hm, "content-length"); }, [&]() { return ""; });
  const auto cl = al_if(al_is_str(cl0), [&]() { return http_parse_nonneg_int(cl0); }, [&]() { return int64_t{-1}; });
  const auto connect_2xx = (al_equal(method, "CONNECT") && (status >= int64_t{200}) && (status < int64_t{300}));
  const auto no_body = al_or(
    al_equal(method, "HEAD"),
    [&]() -> AlVal {
      return al_or(
        (status == int64_t{204}),
        [&]() -> AlVal {
          return al_or((status == int64_t{304}), [&]() -> AlVal { return connect_2xx; });
        }
      );
    }
  );
  const auto br = [&]() -> AlVal {
    if ((status == int64_t{204}) && (al_truthy(has_te) || al_truthy(has_cl))) {
      return make_dlres(al_sym("bad"), "framing header in 204 response", "", s);
    } else if (al_truthy(connect_2xx) && (al_truthy(has_te) || al_truthy(has_cl))) {
      return make_dlres(al_sym("bad"), "framing header in CONNECT 2xx response", "", s);
    } else if (al_truthy(has_te) && al_truthy(has_cl)) {
      return make_dlres(al_sym("bad"), "transfer-encoding with content-length", "", s);
    } else if (al_truthy(has_te) && (!(al_equal(http_ascii_lower(http_trim_ows(te)), "chunked")))) {
      return make_dlres(al_sym("bad"), "unsupported transfer encoding", "", s);
    } else if (al_truthy(has_cl) && (cl < int64_t{0})) {
      return make_dlres(al_sym("bad"), "invalid content length", "", s);
    } else if (al_truthy(no_body)) {
      return make_dlres(al_sym("ok"), "", rest, s);
    } else if (al_truthy(has_te)) {
      return read_chunked_loop_dl(s, rest, max_body, dl, int64_t{0}, nullptr);
    } else if (al_truthy(has_cl) && (cl > max_body)) {
      return make_dlres(al_sym("too-large"), "body too large", "", s);
    } else if (al_truthy(has_cl)) {
      return read_exact_loop_dl(s, rest, cl, dl);
    } else {
      return read_until_eof_dl(
        s,
        al_if(al_equal(rest, ""), [&]() { return nullptr; }, [&]() { return al_list(rest); }),
        al_len(rest),
        max_body,
        dl
      );
    }
  }();
  if (!(al_eq(dlres_tag(br), al_sym("ok")))) {
    return ex_fail(br, false, al_sym("body-too-large"));
  } else {
    return make_httpreadex(
      al_sym("ok"),
      "",
      make_httprespex(
        status,
        ver,
        hl,
        hb,
        dlres_data(br),
        al_and(
          (!al_truthy(no_body)),
          [&]() -> AlVal {
            return al_and(
              (!(al_equal(method, "CONNECT"))),
              [&]() -> AlVal {
                return al_and(
                  al_or(has_te, [&]() -> AlVal { return has_cl; }),
                  [&]() -> AlVal {
                    return al_and(
                      (al_len(dlres_rest(br)) == int64_t{0}),
                      [&]() -> AlVal {
                        return al_and(
                          (!(al_truthy(has_te) && al_equal(ver, "HTTP/1.0"))),
                          [&]() -> AlVal {
                            return al_and(
                              [&]() -> AlVal {
                                (void)(dlres_src(br));
                                if (false) {
                                  return (al_len(tls::acr_tls_read_ahead(c)) == int64_t{0});
                                }
                                return true;
                              }(),
                              [&]() -> AlVal {
                                return http_should_keep_alive_p(ver, hm);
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
        )
      ),
      dlres_rest(br),
      dlres_src(br)
    );
  }
}

/// Tail-recursive helper closing expired idle entries in O(1) stack while preserving live entry order.
// local
// effects: !io
[[nodiscard]] std::vector<std::pair<int64_t, int64_t>> pool_expire_entries_loop(std::vector<std::pair<int64_t, int64_t>> entries, int64_t now, bool stop, std::vector<std::pair<int64_t, int64_t>> acc) {
  if (al_list_empty(entries)) {
    return al_reverse(acc);
  } else if (stop || (al_tail(al_head(entries)) <= now)) {
    (void)(net::acr_tcp_close(al_head(al_head(entries))));
    return pool_expire_entries_loop(al_tail(entries), now, stop, acc);
  } else {
    return pool_expire_entries_loop(al_tail(entries), now, stop, al_cons(al_head(entries), acc));
  }
}

/// Closes expired entries without probing TCP or waiting for network activity.
// effects: !io
[[nodiscard]] std::vector<std::pair<int64_t, int64_t>> pool_expire_entries(std::vector<std::pair<int64_t, int64_t>> entries, int64_t now, bool stop) {
  return pool_expire_entries_loop(entries, now, stop, {});
}

/// Tail-recursive helper summing idle socket counts across origin keys in O(1) stack.
// local
[[nodiscard]] int64_t pool_idle_count_loop(HttpPoolIdle idle, std::vector<std::string> keys, int64_t acc) {
  if (al_list_empty(keys)) {
    return acc;
  } else {
    return pool_idle_count_loop(
      idle,
      al_tail(keys),
      al_fx_add(acc, al_len(al_get(idle, al_head(keys))))
    );
  }
}

/// Counts sockets rather than origins for the public idle statistic.
[[nodiscard]] int64_t pool_idle_count(HttpPoolIdle idle, std::vector<std::string> keys) {
  return pool_idle_count_loop(idle, keys, int64_t{0});
}

/// Releases expired sockets during a sweep, or all sockets on graceful stop.
// effects: !io
[[nodiscard]] HttpPoolIdle pool_expire_idle(HttpPoolIdle idle, std::vector<std::string> keys, int64_t now_ns, bool stop) {
  if (al_list_empty(keys)) {
    return idle;
  } else {
    const auto key = al_head(keys);
    const auto entries = pool_expire_entries(
      al_narrow<std::vector<std::pair<int64_t, int64_t>>>(al_get(idle, key)),
      now_ns,
      stop
    );
    return pool_expire_idle(
      al_if(al_list_empty(entries), [&]() { return al_del(idle, key); }, [&]() { return al_put(idle, key, entries); }),
      al_tail(keys),
      now_ns,
      stop
    );
  }
}

/// Reports write completion separately so stale-cache failures are not counted as hits.
// effects: !io
[[nodiscard]] std::tuple<std::optional<HttpClientResp>, bool, bool> pool_exchange(int64_t fd, std::string wire, std::string method, int64_t timeout_ms) {
  [[maybe_unused]] const auto _x_xar_t18_tmp320 = net::acr_tcp_write_opt(fd, wire, timeout_ms);
  if (al_is_null(_x_xar_t18_tmp320)) {
    return std::make_tuple(std::nullopt, false, false);
  } else {
    const auto nw = ([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(_x_xar_t18_tmp320);
    if (nw == al_len(wire)) {
      const auto result = read_http_response_loop(fd, "", method, timeout_ms, int64_t{16});
      return std::make_tuple(al_head(result), al_truthy(al_tail(result)), true);
    } else {
      return std::make_tuple(std::nullopt, false, false);
    }
  }
}

/// Pops the first non-expired idle socket for an origin, closing any expired entries found.
// effects: !io
[[nodiscard]] std::pair<std::optional<int64_t>, std::vector<std::pair<int64_t, int64_t>>> pool_pop_live(std::vector<std::pair<int64_t, int64_t>> entries, int64_t now) {
  if (al_list_empty(entries)) {
    return std::pair<std::optional<int64_t>, std::vector<std::pair<int64_t, int64_t>>>{nullptr, nullptr};
  } else if (al_tail(al_head(entries)) <= now) {
    (void)(net::acr_tcp_close(al_head(al_head(entries))));
    return pool_pop_live(al_tail(entries), now);
  } else {
    return std::pair<std::optional<int64_t>, std::vector<std::pair<int64_t, int64_t>>>{al_head(al_head(entries)), al_tail(entries)};
  }
}

/// Rejects caller-controlled framing and connection headers, including case aliases and lists.
template <typename K = AlVal, typename U = AlVal>
[[nodiscard]] bool pool_headers_safe_p(std::unordered_map<K, U> headers, std::vector<K> keys) {
  if (al_list_empty(keys)) {
    return true;
  } else {
    const auto name = http_ascii_lower(http_trim_ows(al_str(al_head(keys))));
    return ((!(al_equal(name, "transfer-encoding") ||
        al_equal(name, "content-length") ||
        al_equal(name, "connection"))) &&
      pool_headers_safe_p(headers, al_tail(keys)));
  }
}

}  // namespace acr_http_client

