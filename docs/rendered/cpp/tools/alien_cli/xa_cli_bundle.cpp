// [Alien pure view (cpp) | 223 fns, 0 structs | 96 effectful]
// effects: sys-exec=5, io=2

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
template <typename C, typename I> inline auto al_vec_ref(const C& c, const I& i) { return al_at(c, i); }
template <typename C, typename I, typename D> inline auto al_vec_get_or(const C& c, const I& idx, const D& d) {
  using DC = std::decay_t<C>;
  if constexpr (requires { c.size(); c[std::size_t{0}]; } && !std::is_same_v<DC, std::string>) {
    using E = typename DC::value_type;
    const int64_t n = static_cast<int64_t>(c.size()), raw = al_int(idx), k = raw < 0 ? raw + n : raw;
    return (k >= 0 && k < n) ? c[static_cast<std::size_t>(k)] : static_cast<E>(d);
  } else { (void)c; (void)idx; return AlVal(d); }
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
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}
inline std::string al_sha256(const std::string&) { return std::string(32, '\0'); }
inline AlVal al_print(const AlVal&) { return nullptr; }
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
inline int64_t al_bytes_u32_at(const std::string& s, int64_t i) {
  if (i < 0 || static_cast<std::size_t>(i) + 4 > s.size()) return 0;
  const auto k = static_cast<std::size_t>(i);
  return static_cast<int64_t>(static_cast<uint32_t>(static_cast<unsigned char>(s[k])) |
    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 1])) << 8) |
    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 2])) << 16) |
    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 3])) << 24));
}
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline std::vector<AlVal> al_try_parse_lisp(const std::string&) { return {}; }
inline std::string al_read_file(const std::string&) { return {}; }
inline AlVal al_write_file(const std::string&, const std::string&) { return nullptr; }
inline std::vector<AlVal> al_sys_exec(const AlVal&, const std::string&) { return {}; }
inline int64_t al_sys_time_ns() { return 0; }
inline int64_t al_sys_unlink(const std::string&) { return 0; }

[[nodiscard]] XacStrlist xac_t2_filter_macs(AlVal syms, XacStrset mset, XacStrlist acc);
[[nodiscard]] AlVal xac_read_proc_env();
[[nodiscard]] AlVal xac_env_in_buf(AlVal buf, std::string name);
[[nodiscard]] AlVal xac_getenv(std::string name);
[[nodiscard]] bool xac_has_dot_seg_p(XacStrlist segs);
[[nodiscard]] AlVal xac_path_symlink_hit(AlVal path);
[[nodiscard]] AlVal xac_mc_self_exe_path(AlVal argv0);
[[nodiscard]] XacResult<AlVal> xac_scan_file_imports(std::string path, std::string txt);
[[nodiscard]] std::vector<AlVal> xac_macro_push_vec(AlVal v, int64_t i, int64_t n, std::vector<AlVal> stk);
[[nodiscard]] XacStrset xac_mac_add_sym_list(AlVal xs, XacStrset acc);
[[nodiscard]] bool xac_mac_any_outside_p(XacStrlist syms, XacStrset local, XacStrset target);
[[nodiscard]] bool xac_mac_match_cls_nullary_p(AlVal cls, XacStrset m_defs, XacStrset amb_nulls);
[[nodiscard]] std::pair<std::vector<AlVal>, AlVal> xac_mpm_split_hdrs(AlVal xs, std::vector<AlVal> hdrs);
[[nodiscard]] XacStrset xac_mpm_collect_macs(AlVal body, XacStrset acc);
[[nodiscard]] std::unordered_map<int64_t, std::string> xac_macro_wait_batch(AlVal runner, AlVal ctx, std::vector<AlVal> items, std::unordered_map<int64_t, std::string> res_m);
[[nodiscard]] XacTagged<AlVal> xac_prepare_bundled_file(XacOpts opts, std::string entry_path, std::string self_dir);
[[nodiscard]] AlVal xac_cleanup_bundle(AlVal bpair);

/// Fold an ASCII uppercase byte (A-Z) to lowercase (a-z).
[[nodiscard]] int64_t xac_ascii_tolower(int64_t c) {
  if ((c >= int64_t{65}) && (c <= int64_t{90})) {
    return al_fx_add(c, int64_t{32});
  } else {
    return c;
  }
}

/// Test whether index i begins a case-insensitive delimiter-terminated 'defmacro' token.
[[nodiscard]] bool xac_match_defmacro_at_p(std::string s, int64_t i, int64_t n) {
  return ((al_fx_add(i, int64_t{8}) <= n) &&
    (xac_ascii_tolower(al_at(s, i)) == int64_t{100}) &&
    (xac_ascii_tolower(al_at(s, al_fx_add(i, int64_t{1}))) == int64_t{101}) &&
    (xac_ascii_tolower(al_at(s, al_fx_add(i, int64_t{2}))) == int64_t{102}) &&
    (xac_ascii_tolower(al_at(s, al_fx_add(i, int64_t{3}))) == int64_t{109}) &&
    (xac_ascii_tolower(al_at(s, al_fx_add(i, int64_t{4}))) == int64_t{97}) &&
    (xac_ascii_tolower(al_at(s, al_fx_add(i, int64_t{5}))) == int64_t{99}) &&
    (xac_ascii_tolower(al_at(s, al_fx_add(i, int64_t{6}))) == int64_t{114}) &&
    (xac_ascii_tolower(al_at(s, al_fx_add(i, int64_t{7}))) == int64_t{111}) &&
    ((al_fx_add(i, int64_t{8}) == n) ||
      al_truthy(xac_is_delim(al_at(s, al_fx_add(i, int64_t{8}))))));
}

/// Decode a backslash escape character inside a '|...|' escaped Alien symbol.
[[nodiscard]] int64_t xac_bar_unesc_char(int64_t c) {
  if (c == int64_t{110}) {
    return int64_t{10};
  } else if (c == int64_t{116}) {
    return int64_t{9};
  } else if (c == int64_t{114}) {
    return int64_t{13};
  } else if (c == int64_t{34}) {
    return int64_t{34};
  } else if (c == int64_t{92}) {
    return int64_t{92};
  } else {
    return c;
  }
}

/// Return the expected lowercase ASCII byte at position pos of the keyword 'defmacro'.
[[nodiscard]] int64_t xac_defmacro_byte(int64_t pos) {
  if (pos == int64_t{0}) {
    return int64_t{100};
  } else if (pos == int64_t{1}) {
    return int64_t{101};
  } else if (pos == int64_t{2}) {
    return int64_t{102};
  } else if (pos == int64_t{3}) {
    return int64_t{109};
  } else if (pos == int64_t{4}) {
    return int64_t{97};
  } else if (pos == int64_t{5}) {
    return int64_t{99};
  } else if (pos == int64_t{6}) {
    return int64_t{114};
  } else if (pos == int64_t{7}) {
    return int64_t{111};
  } else {
    return int64_t{-1};
  }
}

/// Scan a '|...|' escaped symbol to check whether its unescaped spelling is 'defmacro'.
[[nodiscard]] std::pair<bool, int64_t> xac_scan_bar_defmacro(std::string s, int64_t idx, int64_t n, int64_t pos, bool ok) {
  if (idx >= n) {
    return std::pair<bool, int64_t>{nullptr, n};
  } else {
    const auto cc = al_at(s, idx);
    if (cc == int64_t{124}) {
      return std::pair<bool, int64_t>{al_and(ok, [&]() -> AlVal { return (pos == int64_t{8}); }), al_fx_add(idx, int64_t{1})};
    } else if (cc == int64_t{92}) {
      if (al_fx_add(idx, int64_t{1}) >= n) {
        return std::pair<bool, int64_t>{nullptr, n};
      } else {
        const auto uc = xac_bar_unesc_char(al_at(s, al_fx_add(idx, int64_t{1})));
        const auto nok = al_and(
          ok,
          [&]() -> AlVal {
            return ((pos < int64_t{8}) && (xac_ascii_tolower(uc) == xac_defmacro_byte(pos)));
          }
        );
        return xac_scan_bar_defmacro(
          s,
          al_fx_add(idx, int64_t{2}),
          n,
          al_fx_add(pos, int64_t{1}),
          al_truthy(nok)
        );
      }
    } else {
      const auto nok = al_and(
        ok,
        [&]() -> AlVal {
          return ((pos < int64_t{8}) && (xac_ascii_tolower(cc) == xac_defmacro_byte(pos)));
        }
      );
      return xac_scan_bar_defmacro(
        s,
        al_fx_add(idx, int64_t{1}),
        n,
        al_fx_add(pos, int64_t{1}),
        al_truthy(nok)
      );
    }
  }
}

/// Lexically scan source text (skipping comments and strings) for any plain or '|...|'-escaped defmacro token.
[[nodiscard]] bool xac_may_have_defmacro_loop(std::string s, int64_t i, int64_t n, bool prev_delim) {
  if (i >= n) {
    return false;
  } else {
    const auto cc = al_at(s, i);
    if (cc == int64_t{59}) {
      return xac_may_have_defmacro_loop(s, xac_skip_comment(s, al_fx_add(i, int64_t{1}), n), n, true);
    } else if (cc == int64_t{34}) {
      return xac_may_have_defmacro_loop(
        s,
        xac_skip_str_bytes(s, al_fx_add(i, int64_t{1}), n),
        n,
        true
      );
    } else if (prev_delim && (cc == int64_t{124})) {
      const auto res = xac_scan_bar_defmacro(s, al_fx_add(i, int64_t{1}), n, int64_t{0}, true);
      if (al_truthy(al_head(res))) {
        return true;
      } else {
        return xac_may_have_defmacro_loop(s, al_tail(res), n, true);
      }
    } else if (al_truthy(xac_is_delim(cc))) {
      return xac_may_have_defmacro_loop(s, al_fx_add(i, int64_t{1}), n, true);
    } else if (prev_delim && xac_match_defmacro_at_p(s, i, n)) {
      return true;
    } else {
      return xac_may_have_defmacro_loop(s, al_fx_add(i, int64_t{1}), n, false);
    }
  }
}

/// Return the byte offset immediately after an optional Unix `#!` shebang line at offset 0 (0 if absent).
[[nodiscard]] int64_t xac_skip_shebang(std::string s, int64_t n) {
  if ((n >= int64_t{2}) && (al_at_c<0>(s) == int64_t{35}) && (al_at_c<1>(s) == int64_t{33})) {
    const auto nl = al_bytes_find_byte(s, int64_t{2}, int64_t{10});
    if (nl < int64_t{0}) {
      return n;
    } else {
      return al_fx_add(nl, int64_t{1});
    }
  } else {
    return int64_t{0};
  }
}

/// Conservative fast check determining whether a source file may contain a defmacro form needing expansion.
[[nodiscard]] bool xac_may_have_defmacro_p(AlVal s) {
  if (al_is_null(s)) {
    return false;
  } else if ((al_bytes_find_byte(s, int64_t{0}, int64_t{124}) < int64_t{0}) &&
    (al_string_find(al_string_downcase(s), "defmacro", int64_t{0}) < int64_t{0})) {
    return false;
  } else {
    const auto n = al_len(s);
    return xac_may_have_defmacro_loop(s, xac_skip_shebang(s, n), n, true);
  }
}

/// Check the CLI and environment bypasses using a single /proc/self/environ read before looking at the cache filesystem.
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] bool xac_macro_cache_enabled_p(XacOpts opts) {
  if (al_truthy(al_get(opts, "no-macro-cache"))) {
    return false;
  } else {
    const auto eb = xac_read_proc_env();
    return ((!(al_equal(xac_env_in_buf(eb, "NO_CACHE"), "1"))) &&
      (!(al_equal(xac_env_in_buf(eb, "ALIEN_NO_MACRO_CACHE"), "1"))) &&
      (!(al_equal(xac_env_in_buf(eb, "ALIEN_NO_DERIVED_CACHE"), "1"))) &&
      (!(al_equal(xac_env_in_buf(eb, "ALIEN_SCRIPT_NO_CACHE"), "1"))));
  }
}

/// Treat an empty override as unset so cache directory precedence is unambiguous.
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xac_macro_cache_env(std::string name) {
  const auto value = xac_getenv(name);
  if (al_truthy(value) && (al_len(value) > int64_t{0})) {
    return value;
  } else {
    return nullptr;
  }
}

/// Build the ordered list of `(abs-path . make-parent)` macro-cache directory candidates.
/// Explicit overrides return at most one candidate (no silent fallback on an unsafe/relative override).
/// Default discovery prefers `$HOME/.cache/alien-macros`, falling back to `$HOME/.alien-macros` and
/// `$XDG_RUNTIME_DIR/alien-macros` when `$HOME/.cache` is group/world-writable (e.g., mode 2775).
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] std::vector<AlVal> xac_macro_cache_roots() {
  const auto direct = xac_macro_cache_env("ALIEN_MACRO_CACHE");
  if (al_truthy(direct)) {
    if (al_truthy(xac_abs_path_p(direct))) {
      return std::vector<AlVal>{al_cons(direct, nullptr)};
    } else {
      return {};
    }
  } else {
    const auto derived = xac_macro_cache_env("ALIEN_DERIVED_CACHE");
    if (al_truthy(derived)) {
      if (al_truthy(xac_abs_path_p(derived))) {
        return std::vector<AlVal>{al_cons(xac_path_join(derived, "macros"), true)};
      } else {
        return {};
      }
    } else {
      const auto xdg = xac_macro_cache_env("XDG_CACHE_HOME");
      if (al_truthy(xac_abs_path_p(xdg))) {
        return std::vector<AlVal>{al_cons(xac_path_join(xdg, "alien-macros"), nullptr)};
      } else {
        const auto home = xac_macro_cache_env("HOME");
        const auto rt = xac_macro_cache_env("XDG_RUNTIME_DIR");
        const auto c2 = al_if(al_truthy(xac_abs_path_p(rt)), [&]() { return al_list(al_cons(xac_path_join(rt, "alien-macros"), nullptr)); }, [&]() { return nullptr; });
        const auto c1 = al_if(al_truthy(xac_abs_path_p(home)), [&]() { return al_cons(al_cons(xac_path_join(home, ".cache/alien-macros"), true), al_cons(al_cons(xac_path_join(home, ".alien-macros"), nullptr), c2)); }, [&]() { return c2; });
        return c1;
      }
    }
  }
}

/// Linux only exposes mode through sys-lstat. Without DAC bypass, successful search of
/// a mode-0700 directory proves ownership (POSIX ACL masks also exclude group/named users).
// local
// effects: (!fs-ro !try)
[[nodiscard]] bool xac_macro_cache_dac_p() {
  const auto r = al_try([=]() -> AlVal {
    return al_read_file("/proc/self/status");
  });
  if (al_eq(al_at_c<0>(r), al_sym("ok"))) {
    const auto s = al_at_c<1>(r);
    const auto i = al_string_find(s, "\nCapEff:\t", int64_t{0});
    const auto end = ((i < int64_t{0}) ? int64_t{-1} : al_bytes_find_byte(s, al_fx_add(i, int64_t{9}), int64_t{10}));
    return ((end == al_fx_add(i, int64_t{25})) &&
      (i >= int64_t{0}) &&
      al_truthy([&]() -> AlVal {
        const auto c = al_at(s, al_fx_sub(end, int64_t{1}));
        return ((c == int64_t{48}) || (c == int64_t{49}) || (c == int64_t{56}) || (c == int64_t{57}));
      }()));
  } else {
    return false;
  }
}

/// Verify every directory component, returning the first missing path if safe to create.
/// A standard sticky temp directory must be followed by a private, searchable directory.
// local
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xac_macro_dir_state(std::string parent, XacStrlist segs, bool sticky) {
  const auto dir = xac_path_join(parent, al_head(segs));
  const auto st = xac_try_lstat(dir);
  if (al_is_null(st)) {
    return dir;
  } else {
    const auto mode = al_nth(int64_t{2}, st);
    if (!(al_truthy(al_nth(int64_t{3}, st)))) {
      return al_sym("unsafe");
    } else if ((sticky || al_is_null(al_tail(segs))) &&
      (!(((mode & int64_t{4095}) == int64_t{448}) && al_truthy(xac_try_lstat(al_cat(dir, "/.")))))) {
      return al_sym("unsafe");
    } else if (al_is_null(al_tail(segs))) {
      return al_sym("ready");
    } else if ((mode & int64_t{18}) == int64_t{0}) {
      return xac_macro_dir_state(dir, al_tail(segs), false);
    } else if ((al_equal(dir, "/tmp") || al_equal(dir, "/var/tmp") || al_equal(dir, "/dev/shm")) &&
      (!((mode & int64_t{512}) == int64_t{0})) &&
      al_truthy(xac_protected_symlinks_p())) {
      return xac_macro_dir_state(dir, al_tail(segs), true);
    } else {
      return al_sym("unsafe");
    }
  }
}

/// Create one component at a time; never chmod or mark an existing user directory.
// local
// effects: !exec
[[nodiscard]] AlVal xac_macro_create_dir(std::string dir, bool leaf) {
  return al_sys_exec(al_list(
    "/bin/sh",
    "-c",
    "PATH=/usr/bin:/bin:/usr/local/bin; unset -f mkdir chmod printf 2>/dev/null; umask 077; if mkdir -- \"$1\"; then chmod -- 00700 \"$1\" 2>/dev/null || chmod -- 0700 \"$1\" || exit; if [ \"$2\" = yes ]; then printf '%s\\n' 'Alien macro cache' > \"$1/.alien-cache-marker\"; fi; fi",
    "_",
    dir,
    (leaf ? "yes" : "no")
  ), "");
}

/// Only create the leaf and, for a managed path, its immediate parent. Recheck after each creation.
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xac_macro_ensure_dir(std::string dir, XacStrlist segs, bool make_parent) {
  const auto state = xac_macro_dir_state("/", segs, false);
  if (al_eq(state, al_sym("ready"))) {
    return dir;
  } else if (al_equal(state, dir)) {
    (void)(al_try([=]() -> AlVal {
      return xac_macro_create_dir(dir, true);
    }));
    if (al_eq(xac_macro_dir_state("/", segs, false), al_sym("ready"))) {
      return dir;
    } else {
      return nullptr;
    }
  } else if (make_parent && al_equal(state, xac_path_parent(dir))) {
    (void)(al_try([=]() -> AlVal {
      return xac_macro_create_dir(state, false);
    }));
    return xac_macro_ensure_dir(dir, segs, false);
  } else {
    return nullptr;
  }
}

/// Try each `(abs-path . make-parent)` candidate in order until one passes every safety check.
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xac_macro_try_roots(std::vector<AlVal> roots) {
  if (al_list_empty(roots)) {
    return nullptr;
  } else {
    const auto root = al_head(roots);
    const auto abs = al_head(root);
    const auto segs = xac_split_path_segs(abs);
    const auto ready = [&]() -> AlVal {
      if (al_truthy(segs) &&
        (!al_truthy(xac_has_bad_path_ctrl_p(abs))) &&
        (!xac_has_dot_seg_p(segs))) {
        return xac_macro_ensure_dir(
          al_cat("/", al_string_join(segs, "/")),
          segs,
          al_truthy(al_tail(root))
        );
      } else {
        return nullptr;
      }
    }();
    if (al_truthy(ready)) {
      return ready;
    } else {
      return xac_macro_try_roots(al_tail(roots));
    }
  }
}

/// Return a private, searchable cache directory or nil. Unsafe and unsupported hosts miss silently.
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xac_macro_cache_dir(XacOpts opts) {
  if (xac_macro_cache_enabled_p(opts) && xac_macro_cache_dac_p()) {
    return xac_macro_try_roots(xac_macro_cache_roots());
  } else {
    return nullptr;
  }
}

/// Encode a raw SHA-256 digest as 64 lowercase hexadecimal bytes for filenames and sidecars.
// local
[[nodiscard]] std::string xac_macro_hex_loop(std::string raw, int64_t i, XacStrlist acc) {
  if (i == int64_t{32}) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto b = al_at(raw, i);
    return xac_macro_hex_loop(
      raw,
      al_fx_add(i, int64_t{1}),
      al_cons(xac_hex_nibble((b & int64_t{15})), al_cons(xac_hex_nibble(al_shr(b, int64_t{4})), acc))
    );
  }
}

/// Format the SHA-256 of source bytes without delegating to a subprocess.
[[nodiscard]] std::string xac_macro_digest(std::string src) {
  return xac_macro_hex_loop(al_sha256(src), int64_t{0}, nullptr);
}

/// Test whether `s` is exactly 64 lowercase hexadecimal digits (`0-9a-f`).
// local
[[nodiscard]] bool xac_macro_hex64_loop(std::string s, int64_t i) {
  if (i == int64_t{64}) {
    return true;
  } else {
    const auto c = al_at(s, i);
    if (((c >= int64_t{48}) && (c <= int64_t{57})) || ((c >= int64_t{97}) && (c <= int64_t{102}))) {
      return xac_macro_hex64_loop(s, al_fx_add(i, int64_t{1}));
    } else {
      return false;
    }
  }
}

/// Split stdout lines from a batched stat invocation, ignoring a single trailing newline.
// local
[[nodiscard]] XacStrlist xac_stat_split_lines(std::string s, int64_t i, int64_t n, XacStrlist acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    const auto nl = al_bytes_find_byte(s, i, int64_t{10});
    const auto end = al_if((nl < int64_t{0}), [&]() { return n; }, [&]() { return nl; });
    const auto ln = xac_trim(al_sub(s, i, end));
    return xac_stat_split_lines(
      s,
      al_if((nl < int64_t{0}), [&]() { return n; }, [&]() { return al_fx_add(nl, int64_t{1}); }),
      n,
      al_cons(ln, acc)
    );
  }
}

/// Stat metadata for multiple paths in one `/usr/bin/stat` call, returning matching lines or nil on error.
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xac_macro_stat_fps(XacStrlist paths) {
  if (al_is_null(paths)) {
    return nullptr;
  } else {
    const auto cmd = al_if(al_truthy(xac_host_is_macos_p()), [&]() { return al_append(al_list("/usr/bin/stat", "-L", "-f", "%d:%i:%z:%m:%c:%Xp", "--"), paths); }, [&]() { return al_append(al_list("/usr/bin/stat", "-Lc", "%d:%i:%s:%y:%z:%f", "--"), paths); });
    const auto ex = al_sys_exec(cmd, "");
    if (!(al_head(ex) == int64_t{0})) {
      return nullptr;
    } else {
      const auto raw = al_nth(int64_t{1}, ex);
      const auto lines = xac_stat_split_lines(raw, int64_t{0}, al_len(raw), nullptr);
      if (al_len(lines) == al_len(paths)) {
        return lines;
      } else {
        return nullptr;
      }
    }
  }
}

/// Stat metadata for large (>256 KiB) compiler binaries capturing device, inode, size, mtime/ctime (ns on Linux), and mode.
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xac_macro_compiler_stat_fp(std::string path) {
  const auto lines = xac_macro_stat_fps(al_list(path));
  if (al_is_pair(lines) && (al_len(al_head(lines)) > int64_t{0})) {
    return al_head(lines);
  } else {
    return nullptr;
  }
}

/// Read a verified private 64-hex cached compiler SHA-256 sidecar, or nil on miss/corruption.
// local
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xac_macro_read_comp_sha(std::string cf) {
  const auto st = xac_try_lstat(cf);
  if (al_truthy(st) &&
    (al_nth(int64_t{2}, st) == int64_t{33152}) &&
    (al_head(st) == int64_t{64})) {
    const auto r = al_try([=]() -> AlVal {
      return al_read_file(cf);
    });
    if (al_eq(al_at_c<0>(r), al_sym("ok")) &&
      al_is_str(al_at_c<1>(r)) &&
      (al_len(al_at_c<1>(r)) == int64_t{64}) &&
      xac_macro_hex64_loop(al_at_c<1>(r), int64_t{0})) {
      return al_at_c<1>(r);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Collect `comp_<64hex>.sha256` sidecar filenames in the macro cache dir for bounded pruning.
// local
[[nodiscard]] XacStrlist xac_macro_comp_files(XacStrlist names, XacStrlist acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    const auto name = al_head(names);
    const auto ok = al_and(
      (al_len(name) == int64_t{76}),
      [&]() -> AlVal {
        return al_and(
          xac_starts_with_p(name, "comp_"),
          [&]() -> AlVal {
            return al_and(
              xac_str_ends_with_p(name, ".sha256"),
              [&]() -> AlVal {
                return xac_macro_hex64_loop(al_sub(name, int64_t{5}, int64_t{69}), int64_t{0});
              }
            );
          }
        );
      }
    );
    return xac_macro_comp_files(
      al_tail(names),
      al_if(al_truthy(ok), [&]() { return al_cons(name, acc); }, [&]() { return acc; })
    );
  }
}

/// Unlink excess `comp_*.sha256` sidecars beyond the small per-directory cap, never removing `keep`.
// local
// effects: !fs
[[nodiscard]] AlVal xac_macro_prune_comp_loop(std::string dir, XacStrlist files, std::string keep, int64_t excess) {
  if (al_is_null(files) || (excess <= int64_t{0})) {
    return nullptr;
  } else {
    const auto p = xac_path_join(dir, al_head(files));
    const auto rm = [&]() -> AlVal {
      if (al_equal(p, keep)) {
        return int64_t{0};
      } else if (al_truthy(al_sys_unlink(p))) {
        return int64_t{1};
      } else {
        return int64_t{0};
      }
    }();
    return xac_macro_prune_comp_loop(dir, al_tail(files), keep, al_fx_sub(excess, rm));
  }
}

/// Atomically publish a cached compiler SHA-256 sidecar (mode 0600) and cap total `comp_*.sha256` files at 16.
// local
// effects: (!fs !try)
[[nodiscard]] AlVal xac_macro_publish_comp_sha(std::string dir, std::string cf, std::string digest) {
  const auto id = xac_read_proc_uuid();
  if (al_truthy(id)) {
    const auto tmp = xac_path_join(dir, al_cat(".tmp.", id, ".sha256"));
    (void)(al_try([=]() -> AlVal {
      if (al_truthy(bytes_write_file(digest, tmp, int64_t{384})) && al_truthy(sys_rename(tmp, cf))) {
        const auto cfs = xac_macro_comp_files(sys_readdir(dir), nullptr);
        const auto n = al_len(cfs);
        if (n > int64_t{16}) {
          return xac_macro_prune_comp_loop(dir, cfs, cf, al_fx_sub(n, int64_t{16}));
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }));
    (void)(al_sys_unlink(tmp));
    return nullptr;
  } else {
    return nullptr;
  }
}

/// Hash small compilers/wrappers (<=256 KiB) directly in-process with zero forks; cache full SHA-256 of larger
/// binaries (<=64 MiB) in a private `comp_*.sha256` sidecar keyed by `(path, dev:ino:size:mtime_ns:ctime_ns:mode)`,
/// reusing an optional precomputed stat fingerprint `pre-sfp` to avoid duplicate `/usr/bin/stat` forks.
// local
// effects: (!fs !exec !try)
[[nodiscard]] AlVal xac_macro_compiler_digest_fp(std::string dir, std::string path, int64_t size, AlVal pre_sfp) {
  const auto r = al_try([=]() -> AlVal {
    if (size <= int64_t{262144}) {
      const auto body = al_read_file(path);
      if (al_len(body) == size) {
        return xac_macro_digest(body);
      } else {
        return nullptr;
      }
    } else {
      const auto sfp = al_if((al_is_str(pre_sfp) && (al_len(pre_sfp) > int64_t{0})), [&]() { return pre_sfp; }, [&]() { return xac_macro_compiler_stat_fp(path); });
      if (al_is_null(sfp)) {
        return nullptr;
      } else if (size > int64_t{67108864}) {
        return al_cat("stat:", sfp);
      } else {
        const auto cf = xac_path_join(
          dir,
          al_cat("comp_", xac_macro_digest(al_cat("comp-sha-v1\n", path, "\n", sfp)), ".sha256")
        );
        const auto hit = xac_macro_read_comp_sha(cf);
        if (al_is_str(hit)) {
          return hit;
        } else {
          const auto body = al_read_file(path);
          if ((al_len(body) == size) && al_equal(sfp, xac_macro_compiler_stat_fp(path))) {
            const auto h = xac_macro_digest(body);
            (void)(xac_macro_publish_comp_sha(dir, cf, h));
            return h;
          } else {
            return nullptr;
          }
        }
      }
    }
  });
  if (al_eq(al_at_c<0>(r), al_sym("ok"))) {
    return al_at_c<1>(r);
  } else {
    return nullptr;
  }
}

/// Compute or load the verified compiler binary SHA-256 digest without a precomputed stat fingerprint.
// local
// effects: (!fs !exec !try)
[[nodiscard]] AlVal xac_macro_compiler_digest(std::string dir, std::string path, int64_t size) {
  return xac_macro_compiler_digest_fp(dir, path, size, nullptr);
}

/// Bind both tiers to the resolved compiler's stat tuple, full content fingerprint, and runtime mode (`acr` vs `stock`),
/// optionally reusing a pre-verified `#(real-path stat-tuple digest)` record to avoid a second `/usr/bin/stat` fork.
// local
// effects: (!fs !exec !try)
[[nodiscard]] AlVal xac_macro_context_with(XacOpts opts, std::string compiler, AlVal pre_comp) {
  const auto dir = xac_macro_cache_dir(opts);
  const auto reuse = al_and(
    dir,
    [&]() -> AlVal {
      return al_and(
        pre_comp,
        [&]() -> AlVal {
          return (al_is_str(al_at_c<0>(pre_comp)) &&
            al_is_str(al_at_c<2>(pre_comp)) &&
            al_equal(al_at_c<1>(pre_comp), xac_try_stat(al_at_c<0>(pre_comp))));
        }
      );
    }
  );
  const auto path = [&]() -> AlVal {
    if (al_is_null(dir)) {
      return nullptr;
    } else if (al_truthy(reuse)) {
      return al_at_c<0>(pre_comp);
    } else {
      return xac_realpath(compiler);
    }
  }();
  const auto st = [&]() -> AlVal {
    if (al_is_null(path)) {
      return nullptr;
    } else if (al_truthy(reuse)) {
      return al_at_c<1>(pre_comp);
    } else {
      return xac_try_stat(path);
    }
  }();
  const auto digest = [&]() -> AlVal {
    if (al_is_null(st)) {
      return nullptr;
    } else if (al_truthy(reuse)) {
      return al_at_c<2>(pre_comp);
    } else if (al_truthy(xac_stat_regular_p(st))) {
      return xac_macro_compiler_digest(dir, path, al_head(st));
    } else {
      return nullptr;
    }
  }();
  const auto mode = (al_truthy(al_get(opts, "acr")) ? "acr" : "stock");
  if (al_truthy(digest) && al_equal(st, xac_try_stat(path))) {
    return al_cons(dir, al_format_sexp(al_list(path, st, digest, mode)));
  } else {
    return nullptr;
  }
}

/// Bind both tiers to the resolved compiler's stat tuple, full content fingerprint, and runtime mode (`acr` vs `stock`).
/// Failed probes bypass caching, and ACR vs non-ACR cache entries stay strictly isolated.
// local
// effects: (!fs !exec !try)
[[nodiscard]] AlVal xac_macro_context(XacOpts opts, std::string compiler) {
  return xac_macro_context_with(opts, compiler, nullptr);
}

/// Invalidate pre-fix cache entries while keeping whole-program and private-module namespaces distinct.
// local
[[nodiscard]] std::string xac_macro_key(AlVal ctx, std::string kind, std::string src) {
  return xac_macro_digest(al_cat((al_equal(kind, "prog") ? "alien-macro-cache-v7\n" : "alien-macro-cache-v5\n"), kind, "\n", al_tail(ctx), "\n", src));
}

/// Give an entry's payload and sidecar the same basename.
// local
[[nodiscard]] std::string xac_macro_entry(AlVal ctx, std::string kind, std::string key) {
  return xac_path_join(al_head(ctx), al_cat(kind, "_", key));
}

/// Verify a private regular payload and its exact digest; return bytes, never an unchecked path.
// local
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xac_macro_read(std::string entry) {
  const auto src = al_cat(entry, ".aln");
  const auto sum = al_cat(entry, ".sha256");
  const auto ss = xac_try_lstat(sum);
  const auto ps = [&]() -> AlVal {
    if (al_truthy(ss) &&
      (al_nth(int64_t{2}, ss) == int64_t{33152}) &&
      (al_head(ss) == int64_t{64})) {
      return xac_try_lstat(src);
    } else {
      return nullptr;
    }
  }();
  if (al_truthy(ps) &&
    (al_nth(int64_t{2}, ps) == int64_t{33152}) &&
    (al_head(ps) <= int64_t{33554432})) {
    const auto r = al_try([=]() -> AlVal {
      const auto body = al_read_file(src);
      if (al_equal(al_read_file(sum), xac_macro_digest(body))) {
        return body;
      } else {
        return nullptr;
      }
    });
    if (al_eq(al_at_c<0>(r), al_sym("ok"))) {
      return al_at_c<1>(r);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Identify only entries in this cache's namespace for best-effort bounded pruning.
// local
[[nodiscard]] XacStrlist xac_macro_prune_stems(XacStrlist names, XacStrlist acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    const auto name = al_head(names);
    const auto n = al_len(name);
    const auto suffix = [&]() -> AlVal {
      if (al_truthy(xac_str_ends_with_p(name, ".aln"))) {
        return int64_t{4};
      } else if (al_truthy(xac_str_ends_with_p(name, ".sha256"))) {
        return int64_t{7};
      } else {
        return int64_t{0};
      }
    }();
    const auto stem = al_sub(name, int64_t{0}, al_fx_sub(n, suffix));
    const auto valid = al_and(
      (suffix > int64_t{0}),
      [&]() -> AlVal {
        return al_and(
          al_or(
            al_and(
              (al_len(stem) == int64_t{68}),
              [&]() -> AlVal {
                return xac_starts_with_p(stem, "mod_");
              }
            ),
            [&]() -> AlVal {
              return al_and(
                (al_len(stem) == int64_t{69}),
                [&]() -> AlVal {
                  return al_or(
                    xac_starts_with_p(stem, "skip_"),
                    [&]() -> AlVal {
                      return xac_starts_with_p(stem, "prog_");
                    }
                  );
                }
              );
            }
          ),
          [&]() -> AlVal {
            return xac_uuid_chars_p(stem, al_fx_sub(al_len(stem), int64_t{64}), al_len(stem));
          }
        );
      }
    );
    return xac_macro_prune_stems(
      al_tail(names),
      al_if(al_truthy(valid), [&]() { return al_cons(stem, acc); }, [&]() { return acc; })
    );
  }
}

/// Remove cache pairs when the number of artifact files exceeds twice the entry budget.
// local
// effects: !fs
[[nodiscard]] AlVal xac_macro_prune_loop(std::string dir, XacStrlist stems, std::string keep, int64_t excess) {
  if (al_is_null(stems) || (excess <= int64_t{0})) {
    return nullptr;
  } else {
    const auto entry = xac_path_join(dir, al_head(stems));
    const auto removed = al_if(al_equal(entry, keep), [&]() { return int64_t{0}; }, [&]() { return al_fx_add((al_truthy(al_sys_unlink(al_cat(entry, ".aln"))) ? int64_t{1} : int64_t{0}), (al_truthy(al_sys_unlink(al_cat(entry, ".sha256"))) ? int64_t{1} : int64_t{0})); });
    return xac_macro_prune_loop(dir, al_tail(stems), keep, al_fx_sub(excess, removed));
  }
}

/// Reap only regular staging files in our namespace that predate this publication by at least a day.
// local
// effects: (!fs !try)
[[nodiscard]] AlVal xac_macro_prune_temps(std::string dir, XacStrlist names, int64_t cutoff) {
  if (al_is_null(names)) {
    return nullptr;
  } else {
    const auto name = al_head(names);
    const auto n = al_len(name);
    const auto end = [&]() -> AlVal {
      if (al_truthy(xac_str_ends_with_p(name, ".aln"))) {
        return al_fx_sub(n, int64_t{4});
      } else if (al_truthy(xac_str_ends_with_p(name, ".sha256"))) {
        return al_fx_sub(n, int64_t{7});
      } else {
        return int64_t{0};
      }
    }();
    if ((end >= int64_t{41}) &&
      (end <= int64_t{69}) &&
      al_truthy(xac_starts_with_p(name, ".tmp.")) &&
      al_truthy(xac_uuid_chars_p(name, int64_t{5}, end))) {
      const auto path = xac_path_join(dir, name);
      const auto st = xac_try_lstat(path);
      if (al_truthy(xac_stat_regular_p(st)) && (al_nth(int64_t{1}, st) < cutoff)) {
        (void)(al_sys_unlink(path));
      }
    }
    return xac_macro_prune_temps(dir, al_tail(names), cutoff);
  }
}

/// Publish checked pairs atomically. A corrupt pair is replaced, not unlinked by racing readers.
// local
// effects: (!fs !try)
[[nodiscard]] AlVal xac_macro_publish(AlVal ctx, std::string entry, std::string body) {
  const auto id = al_if((al_len(body) <= int64_t{33554432}), [&]() { return xac_read_proc_uuid(); }, [&]() { return nullptr; });
  if (al_truthy(id)) {
    const auto dir = al_head(ctx);
    const auto tmp = xac_path_join(dir, al_cat(".tmp.", id));
    const auto s = al_cat(tmp, ".sha256");
    const auto p = al_cat(tmp, ".aln");
    (void)(al_try([=]() -> AlVal {
      if (al_truthy(bytes_write_file(xac_macro_digest(body), s, int64_t{384})) &&
        al_truthy(bytes_write_file(body, p, int64_t{384})) &&
        al_truthy(sys_rename(s, al_cat(entry, ".sha256"))) &&
        al_truthy(sys_rename(p, al_cat(entry, ".aln")))) {
        const auto names = sys_readdir(dir);
        const auto published = xac_try_lstat(al_cat(entry, ".aln"));
        const auto stems = xac_macro_prune_stems(names, nullptr);
        const auto n = al_len(stems);
        if (al_truthy(published)) {
          (void)(xac_macro_prune_temps(dir, names, (al_nth(int64_t{1}, published) - int64_t{86400})));
        }
        if (n > int64_t{1024}) {
          return xac_macro_prune_loop(dir, stems, entry, al_fx_sub(n, int64_t{1024}));
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }));
    (void)(al_sys_unlink(s));
    (void)(al_sys_unlink(p));
    return nullptr;
  } else {
    return nullptr;
  }
}

/// Delete only private staging files or directories. Cache entries are never passed to cleanup.
// effects: (!fs !exec !try)
[[nodiscard]] AlVal xac_cleanup_source_stage(AlVal pair) {
  if (al_truthy(pair)) {
    const auto tok = al_head(pair);
    if (al_eq(tok, al_sym("file"))) {
      (void)(al_try([=]() -> AlVal {
        return al_sys_unlink(al_tail(pair));
      }));
      return nullptr;
    } else {
      return xac_rm_temp_dir(tok);
    }
  } else {
    return nullptr;
  }
}

/// Snapshot source in private staging so a later cache replacement or prune cannot change compiler input.
// effects: (!fs !exec !try)
[[nodiscard]] XacResult<AlVal> xac_stage_source(std::string src) {
  const auto sf = xac_alloc_staging_file(xac_tmp_base(), src);
  if (al_truthy(sf)) {
    return al_cons(true, sf);
  } else {
    return xac_let_ok_with(
      e(al_cons(nullptr, e)),
      dir(xac_mktemp_dir("xa_cli_src"))(),
      [&]() -> AlVal {
        const auto path = xac_path_join(dir, "source.aln");
        const auto r = al_try([=]() -> AlVal {
          return bytes_write_file(src, path, int64_t{384});
        });
        if (al_eq(al_at_c<0>(r), al_sym("ok"))) {
          return al_cons(true, al_cons(dir, path));
        } else {
          (void)(xac_rm_temp_dir(dir));
          return al_cons(nullptr, "cannot write temporary source");
        }
      }()
    );
  }
}

/// Run the native pure macro expander, preserving the subprocess's status and diagnostics.
// local
// effects: !exec
[[nodiscard]] AlVal xac_macro_run(AlVal runner, std::string entry, std::string path) {
  return al_sys_exec(al_append(al_head(runner), al_list(al_tail(runner), "--call", entry, "--aln-file-arg", path, "--raw")), "");
}

/// Expand the exact bytes used as the cache key, not an input path that may have changed.
// local
// effects: (!fs !exec !try)
[[nodiscard]] AlVal xac_macro_run_snapshot(AlVal runner, std::string entry, std::string src) {
  const auto st = xac_stage_source(src);
  if (al_truthy(al_head(st))) {
    const auto pair = al_tail(st);
    const auto r = al_try([=]() -> AlVal {
      return xac_macro_run(runner, entry, al_tail(pair));
    });
    (void)(xac_cleanup_source_stage(pair));
    if (al_eq(al_at_c<0>(r), al_sym("ok"))) {
      return al_at_c<1>(r);
    } else {
      return al_list(int64_t{1}, "", al_format_sexp(al_at_c<1>(r)));
    }
  } else {
    return al_list(int64_t{1}, "", al_tail(st));
  }
}

/// Collect exported macro names of a module from its `(export ...)` headers and local macro set `mset`.
// local
[[nodiscard]] XacStrlist xac_t2_exported_macs(std::vector<AlVal> hdrs, XacStrset mset, XacStrlist acc) {
  if (al_list_empty(hdrs) || (al_len(mset) == int64_t{0})) {
    return acc;
  } else {
    const auto h = al_head(hdrs);
    if (al_is_pair(h) &&
      al_is_sym(al_head(h)) &&
      al_equal(al_string_downcase(al_str(al_head(h))), "export")) {
      const auto syms = al_tail(h);
      if (al_is_pair(syms) && al_is_sym(al_head(syms)) && al_equal(al_str(al_head(syms)), "*")) {
        return al_map_keys(mset);
      } else {
        return xac_t2_exported_macs(al_tail(hdrs), mset, xac_t2_filter_macs(syms, mset, acc));
      }
    } else {
      return xac_t2_exported_macs(al_tail(hdrs), mset, acc);
    }
  }
}

/// Keep symbols in `syms` that belong to `mset`.
// local
[[nodiscard]] XacStrlist xac_t2_filter_macs(AlVal syms, XacStrset mset, XacStrlist acc) {
  if (!al_is_pair(syms)) {
    return acc;
  } else {
    const auto s = al_head(syms);
    return xac_t2_filter_macs(
      al_tail(syms),
      mset,
      al_if((al_is_sym(s) && (!al_is_null(s)) && al_has(mset, al_string_downcase(al_str(s)))), [&]() { return al_cons(al_string_downcase(al_str(s)), acc); }, [&]() { return acc; })
    );
  }
}

/// Add `<pfx>/<m>` (or bare `<m>` when `pfx` is `""`) for each macro name `m` in `ms` into `acc`.
// local
[[nodiscard]] XacStrset xac_t2_put_mac_targets(XacStrlist ms, std::string pfx, AlVal only_set, XacStrset acc) {
  if (al_is_null(ms)) {
    return acc;
  } else {
    const auto m = al_head(ms);
    const auto keep = (al_is_null(only_set) || al_has(only_set, m));
    const auto k = al_if((al_len(pfx) == int64_t{0}), [&]() { return m; }, [&]() { return al_cat(pfx, "/", m); });
    return xac_t2_put_mac_targets(
      al_tail(ms),
      pfx,
      only_set,
      al_if(al_truthy(keep), [&]() { return al_put(acc, k, true); }, [&]() { return acc; })
    );
  }
}

/// Parse `(import D [:as A] [:only (...)])` options into `(cons alias-or-nil only-set-or-nil)` for Tier-2 analysis.
// local
[[nodiscard]] std::pair<AlVal, AlVal> xac_t2_imp_opts(AlVal opts, AlVal alias, AlVal only_set) {
  if (!(al_is_pair(opts) && al_is_sym(al_head(opts)) && al_is_pair(al_tail(opts)))) {
    return std::pair<AlVal, AlVal>{alias, only_set};
  } else {
    const auto k = al_string_downcase(al_str(al_head(opts)));
    if (al_equal(k, ":as") &&
      al_is_sym(al_head(al_tail(opts))) &&
      (!al_is_null(al_head(al_tail(opts))))) {
      return xac_t2_imp_opts(
        al_tail(al_tail(opts)),
        al_string_downcase(al_str(al_head(al_tail(opts)))),
        only_set
      );
    } else if (al_equal(k, ":only")) {
      return xac_t2_imp_opts(
        al_tail(al_tail(opts)),
        alias,
        xac_mac_add_sym_list(al_head(al_tail(opts)), AlMap{})
      );
    } else {
      return xac_t2_imp_opts(al_tail(al_tail(opts)), alias, only_set);
    }
  }
}

/// Collect all qualified and unqualified target symbols by which `hdrs` imports exported macros from `exp-macs`.
// local
[[nodiscard]] XacStrset xac_t2_imp_targets(std::vector<AlVal> hdrs, std::unordered_map<std::string, XacStrlist> exp_macs, XacStrset acc) {
  if (al_list_empty(hdrs)) {
    return acc;
  } else {
    const auto h = al_head(hdrs);
    if (al_is_pair(h) &&
      al_is_sym(al_head(h)) &&
      al_equal(al_string_downcase(al_str(al_head(h))), "import") &&
      al_is_pair(al_tail(h)) &&
      al_is_sym(al_head(al_tail(h))) &&
      (!al_is_null(al_head(al_tail(h))))) {
      const auto dname = al_string_downcase(al_str(al_head(al_tail(h))));
      if (!(al_has(exp_macs, dname))) {
        return xac_t2_imp_targets(al_tail(hdrs), exp_macs, acc);
      } else {
        const auto ms = al_get(exp_macs, dname);
        const auto io = xac_t2_imp_opts(al_tail(al_tail(h)), nullptr, nullptr);
        const auto alias = al_head(io);
        const auto oset = al_tail(io);
        const auto a1 = xac_t2_put_mac_targets(ms, dname, nullptr, acc);
        const auto a2 = [&]() -> AlVal {
          if (al_is_str(alias)) {
            return xac_t2_put_mac_targets(ms, alias, nullptr, a1);
          } else if (!al_is_null(oset)) {
            return xac_t2_put_mac_targets(ms, "", oset, a1);
          } else {
            return xac_t2_put_mac_targets(ms, "", nullptr, a1);
          }
        }();
        return xac_t2_imp_targets(al_tail(hdrs), exp_macs, a2);
      }
    } else {
      return xac_t2_imp_targets(al_tail(hdrs), exp_macs, acc);
    }
  }
}

/// Return true when any symbol token in AST worklist `stk` matches a key in `targets`.
// local
[[nodiscard]] bool xac_t2_any_sym_hit_p(std::vector<AlVal> stk, XacStrset targets) {
  if (al_list_empty(stk)) {
    return false;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(x)) {
      if ((!al_is_null(x)) && al_has(targets, al_string_downcase(al_str(x)))) {
        return true;
      } else {
        return xac_t2_any_sym_hit_p(rem, targets);
      }
    } else if (al_is_pair(x)) {
      return xac_t2_any_sym_hit_p(al_cons(al_head(x), al_cons(al_tail(x), rem)), targets);
    } else if (al_is_vec(x)) {
      return xac_t2_any_sym_hit_p(xac_macro_push_vec(x, int64_t{0}, al_len(x), rem), targets);
    } else {
      return xac_t2_any_sym_hit_p(rem, targets);
    }
  }
}

/// Return true when module `body` has both a private `def-`/`defun-local` and a `struct`/`data`/`trait`/`impl` decl
/// (guaranteed to trigger `xa-mod-flat-drops-privacy-p` when flattened).
// local
[[nodiscard]] bool xac_t2_mod_priv_decl_p(AlVal body, bool has_priv, bool has_decl) {
  if (has_priv && has_decl) {
    return true;
  } else if (!al_is_pair(body)) {
    return false;
  } else {
    const auto f = al_head(body);
    if (al_is_pair(f) && al_is_sym(al_head(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      return xac_t2_mod_priv_decl_p(
        al_tail(body),
        (has_priv || al_equal(hn, "def-") || al_equal(hn, "defun-local")),
        (has_decl ||
          al_equal(hn, "struct") ||
          al_equal(hn, "defstruct") ||
          al_equal(hn, "data") ||
          al_equal(hn, "trait") ||
          al_equal(hn, "impl"))
      );
    } else {
      return xac_t2_mod_priv_decl_p(al_tail(body), has_priv, has_decl);
    }
  }
}

/// Scan top-level `forms` to prove `xa-expand-program-source-cacheable` must return `;; xa-nocache: flattened module privacy`.
// local
[[nodiscard]] bool xac_t2_flat_priv_scan(AlVal forms, bool seen_non_mod, bool mpp_fails, bool has_priv_decl, std::unordered_map<std::string, XacStrlist> exp_macs) {
  if (mpp_fails && has_priv_decl) {
    return true;
  } else if (!al_is_pair(forms)) {
    return false;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_equal(al_string_downcase(al_str(al_head(f))), "module") &&
      al_is_pair(al_tail(f)) &&
      al_is_sym(al_head(al_tail(f))) &&
      (!al_is_null(al_head(al_tail(f))))) {
      const auto mname = al_string_downcase(al_str(al_head(al_tail(f))));
      const auto sp = xac_mpm_split_hdrs(al_tail(al_tail(f)), {});
      const auto hdrs = al_head(sp);
      const auto body = al_tail(sp);
      const auto pd = al_or(has_priv_decl, [&]() -> AlVal { return xac_t2_mod_priv_decl_p(body, false, false); });
      const auto mf0 = al_or(mpp_fails, [&]() -> AlVal { return seen_non_mod; });
      const auto mf = [&]() -> AlVal {
        if (al_truthy(mf0) || (al_len(exp_macs) == int64_t{0})) {
          return mf0;
        } else {
          const auto tgts = xac_t2_imp_targets(hdrs, exp_macs, AlMap{});
          return ((al_len(tgts) > int64_t{0}) && xac_t2_any_sym_hit_p(std::vector<AlVal>{body}, tgts));
        }
      }();
      const auto mset = al_if(seen_non_mod, [&]() { return AlMap{}; }, [&]() { return xac_mpm_collect_macs(body, AlMap{}); });
      const auto ems = al_if((al_len(mset) == int64_t{0}), [&]() { return nullptr; }, [&]() { return xac_t2_exported_macs(hdrs, mset, nullptr); });
      const auto em2 = al_if(al_is_null(ems), [&]() { return exp_macs; }, [&]() { return al_put(exp_macs, mname, ems); });
      return xac_t2_flat_priv_scan(al_tail(forms), seen_non_mod, al_truthy(mf), al_truthy(pd), em2);
    } else {
      return xac_t2_flat_priv_scan(al_tail(forms), true, mpp_fails, has_priv_decl, exp_macs);
    }
  }
}

/// Fast in-process check matching `xa-expand-program-source-cacheable`'s flattened-module-privacy nocache rejection,
/// avoiding a wasted 0.7-1.1s subprocess fork on every cold or edited multi-module build.
// local
[[nodiscard]] bool xac_macro_prog_flat_priv_nocache_p(std::string src) {
  if ((al_string_find(src, "(module", int64_t{0}) < int64_t{0}) &&
    (al_string_find(al_string_downcase(src), "(module", int64_t{0}) < int64_t{0})) {
    return false;
  } else {
    const auto r = xac_parse_lisp(src);
    return (al_truthy(al_head(r)) && xac_t2_flat_priv_scan(al_tail(r), false, false, false, {}));
  }
}

/// Cache reusable expansions and negative skips (privacy or shared literals); required tooling can still print either.
// local
// effects: (!fs !exec !try)
[[nodiscard]] AlVal xac_macro_program(AlVal runner, AlVal ctx, std::string path, std::string src, bool required) {
  if (al_is_null(ctx)) {
    return xac_macro_run(runner, "xa-expand-program-source", path);
  } else {
    const auto entry = xac_macro_entry(ctx, "prog", xac_macro_key(ctx, "prog", src));
    const auto hit = xac_macro_read(entry);
    if (al_is_str(hit)) {
      return al_list(int64_t{0}, hit, "");
    } else {
      const auto skip = xac_macro_entry(ctx, "skip", xac_macro_key(ctx, "prog-skip", src));
      const auto r = [&]() -> AlVal {
        if (al_equal(xac_macro_read(skip), "skip")) {
          return al_list(int64_t{1}, "", "");
        } else if ((!required) && xac_macro_prog_flat_priv_nocache_p(src)) {
          return al_list(int64_t{1}, "", "");
        } else {
          return xac_macro_run_snapshot(runner, "xa-expand-program-source-cacheable", src);
        }
      }();
      if ((al_nth(int64_t{0}, r) == int64_t{0}) &&
        (!(al_string_eq_at(al_nth(int64_t{1}, r), int64_t{0}, ";; xa-nocache:")))) {
        (void)(xac_macro_publish(ctx, entry, al_nth(int64_t{1}, r)));
        return r;
      } else {
        if (al_nth(int64_t{0}, r) == int64_t{0}) {
          (void)(xac_macro_publish(ctx, skip, "skip"));
        }
        if (required) {
          return xac_macro_run_snapshot(runner, "xa-expand-program-source", src);
        } else {
          return al_list(int64_t{1}, "", "");
        }
      }
    }
  }
}

/// Release the staging snapshot of an expansion. It never points at a cache entry.
// effects: (!fs !exec !try)
[[nodiscard]] AlVal xac_cleanup_mac(AlVal mpair) {
  return xac_cleanup_source_stage(mpair);
}

/// Check whether any top-level form in `forms` is a surviving `(defmacro ...)`.
// local
[[nodiscard]] bool xac_forms_have_defmacro_p(AlVal forms) {
  if (!al_is_pair(forms)) {
    return false;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_equal(al_string_downcase(al_str(al_head(f))), "defmacro")) {
      return true;
    } else {
      return xac_forms_have_defmacro_p(al_tail(forms));
    }
  }
}

/// Detect surviving top-level `defmacro` forms in an expanded payload so compile/JIT never runs a spurious second pass.
// local
[[nodiscard]] bool xac_expanded_has_defmacro_p(std::string txt) {
  return (xac_may_have_defmacro_p(txt) &&
    al_truthy([&]() -> AlVal {
      const auto r = xac_parse_lisp(txt);
      if (al_truthy(al_head(r))) {
        return xac_forms_have_defmacro_p(al_tail(r));
      } else {
        return true;
      }
    }()));
}

/// For compile/JIT, only split out expansion when caching is available. Tooling must expand even without it.
// local
// effects: (!fs !exec !try)
[[nodiscard]] XacTagged<AlVal> xac_expand_macro_input(XacOpts opts, AlVal runner, std::string src_path, std::string src, AlVal bundle, bool required) {
  const auto ctx = al_if(al_truthy(bundle), [&]() { return al_at_c<1>(al_head(bundle)); }, [&]() { return xac_macro_context(opts, al_tail(runner)); });
  if (al_truthy(ctx) || required) {
    const auto r = xac_macro_program(runner, ctx, src_path, src, required);
    if (al_nth(int64_t{0}, r) == int64_t{0}) {
      if ((!required) && xac_expanded_has_defmacro_p(al_nth(int64_t{1}, r))) {
        return al_cons(al_sym("direct"), src_path);
      } else {
        return xac_let_ok_with(
          e(al_if(required, [&]() { return al_cons(al_sym("err"), e); }, [&]() { return al_cons(al_sym("direct"), src_path); })),
          (stage(xac_stage_source(al_nth(int64_t{1}, r))))(),
          al_cons(al_sym("expanded"), stage)
        );
      }
    } else if (required) {
      return al_cons(al_sym("err"), xac_pick_err_msg(al_nth(int64_t{1}, r), al_nth(int64_t{2}, r), "macro expansion failed"));
    } else {
      return al_cons(al_sym("direct"), src_path);
    }
  } else {
    return al_cons(al_sym("direct"), src_path);
  }
}

/// Reuse the validated compiler when the bundler already resolved it for Tier 1.
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] XacResult<std::string> xac_bundle_compiler(XacOpts opts, std::string self_dir, AlVal bundle) {
  const auto runner = al_if(al_truthy(bundle), [&]() { return al_at_c<2>(al_head(bundle)); }, [&]() { return nullptr; });
  if (al_truthy(runner)) {
    return al_cons(true, al_tail(runner));
  } else {
    return xac_resolve_compiler(opts, self_dir);
  }
}

/// Expand likely macro sources for tooling; return tagged read failures for the caller's bundle cleanup.
// effects: (!fs !exec !try)
[[nodiscard]] XacTagged<AlVal> xac_maybe_expand_macros(XacOpts opts, std::string self_dir, std::string src_path, AlVal bundle) {
  const auto r = al_try([=]() -> AlVal {
    return al_read_file(src_path);
  });
  if (!(al_eq(al_at_c<0>(r), al_sym("ok")))) {
    return al_cons(al_sym("err"), al_format_sexp(al_at_c<1>(r)));
  } else if (!xac_may_have_defmacro_p(al_at_c<1>(r))) {
    return al_cons(al_sym("direct"), src_path);
  } else {
    return xac_let_ok_with(
      e(al_cons(al_sym("err"), e)),
      (compiler(xac_bundle_compiler(opts, self_dir, bundle)))(),
      xac_expand_macro_input(
        opts,
        al_cons(nullptr, compiler),
        src_path,
        al_at_c<1>(r),
        bundle,
        true
      )
    );
  }
}

/// Skip expansion when the source has no macro token, reusing pre-read text `pre-src` when non-nil.
// local
// effects: (!fs !exec !try)
[[nodiscard]] XacTagged<AlVal> xac_macro_source_input_src(XacOpts opts, AlVal runner, std::string src_path, AlVal bundle, bool required, AlVal pre_src) {
  const auto src = al_if(al_is_str(pre_src), [&]() { return pre_src; }, [&]() { return nullptr; });
  if (al_is_str(src)) {
    if (xac_may_have_defmacro_p(src)) {
      return xac_expand_macro_input(opts, runner, src_path, src, bundle, required);
    } else {
      return al_cons(al_sym("direct"), src_path);
    }
  } else {
    const auto r = al_try([=]() -> AlVal {
      return al_read_file(src_path);
    });
    if (!(al_eq(al_at_c<0>(r), al_sym("ok")))) {
      if (required) {
        return al_cons(al_sym("err"), al_format_sexp(al_at_c<1>(r)));
      } else {
        return al_cons(al_sym("direct"), src_path);
      }
    } else if (xac_may_have_defmacro_p(al_at_c<1>(r))) {
      return xac_expand_macro_input(opts, runner, src_path, al_at_c<1>(r), bundle, required);
    } else {
      return al_cons(al_sym("direct"), src_path);
    }
  }
}

/// Skip expansion when the source has no macro token. Report required reads as tagged errors so callers can clean up.
// local
// effects: (!fs !exec !try)
[[nodiscard]] XacTagged<AlVal> xac_macro_source_input(XacOpts opts, AlVal runner, std::string src_path, AlVal bundle, bool required) {
  return xac_macro_source_input_src(opts, runner, src_path, bundle, required, nullptr);
}

/// Opportunistically expand for compile/JIT using pre-read `pre-src` when available, avoiding env/file I/O on macro-free files.
// local
// effects: (!fs !exec !try)
[[nodiscard]] XacTagged<AlVal> xac_macro_compile_input_src(XacOpts opts, AlVal runner, std::string src_path, AlVal bundle, AlVal pre_src) {
  if (al_is_str(pre_src) && (!xac_may_have_defmacro_p(pre_src))) {
    return al_cons(al_sym("direct"), src_path);
  } else if (xac_macro_cache_enabled_p(opts)) {
    const auto r = al_try([=]() -> AlVal {
      return xac_macro_source_input_src(opts, runner, src_path, bundle, false, pre_src);
    });
    if (al_eq(al_at_c<0>(r), al_sym("ok"))) {
      return al_at_c<1>(r);
    } else {
      return al_cons(al_sym("direct"), src_path);
    }
  } else {
    return al_cons(al_sym("direct"), src_path);
  }
}

/// Opportunistically expand for compile/JIT, falling back to the original compiler path after a failed cache probe.
// local
// effects: (!fs !exec !try)
[[nodiscard]] XacTagged<AlVal> xac_macro_compile_input(XacOpts opts, AlVal runner, std::string src_path, AlVal bundle) {
  return xac_macro_compile_input_src(opts, runner, src_path, bundle, nullptr);
}

/// Find the first active CLI option key in ks rejected by a mode's allowed-key predicate.
[[nodiscard]] AlVal xac_find_bad_opt_key(XacStrlist ks, XacOpts opts, std::function<bool(std::string)> allowed_p) {
  if (al_is_null(ks)) {
    return nullptr;
  } else {
    const auto k = al_head(ks);
    if ((!(al_is_null(al_get(opts, k)))) && (!al_truthy(allowed_p(k)))) {
      return k;
    } else {
      return xac_find_bad_opt_key(al_tail(ks), opts, allowed_p);
    }
  }
}

/// Whitelist option keys permitted alongside --expand-macros.
[[nodiscard]] bool xac_expand_macros_allowed_key_p(std::string k) {
  return (al_equal(k, "lean-out-flag") ||
    al_equal(k, "expand-macros") ||
    al_equal(k, "file") ||
    al_equal(k, "orig-file") ||
    al_equal(k, "lean-out") ||
    al_equal(k, "compiler") ||
    al_equal(k, "lib-dir") ||
    al_equal(k, "mod-cache") ||
    al_equal(k, "no-macro-cache") ||
    al_equal(k, "json") ||
    al_equal(k, "assemble"));
}

/// Find the first active CLI option key incompatible with --expand-macros.
[[nodiscard]] AlVal xac_expand_macros_bad_key(XacStrlist ks, XacOpts opts) {
  return xac_find_bad_opt_key(ks, opts, xac_expand_macros_allowed_key_p);
}

/// Validate that --expand-macros is not combined with conflicting flags.
[[nodiscard]] AlVal xac_expand_macros_conflict_err(XacOpts opts) {
  const auto badk = xac_expand_macros_bad_key(al_map_keys(opts), opts);
  if (al_is_null(badk)) {
    return nullptr;
  } else {
    return al_cat("--expand-macros cannot be combined with ", xac_flag_for_key(opts, badk));
  }
}

/// Guard --out for --expand-macros/--emit-air against control chars, symlinks, input aliasing, directories, and FIFOs/sockets.
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xac_validate_expand_out(XacOpts opts, AlVal out_p, std::string compiler) {
  if (al_is_null(out_p)) {
    return nullptr;
  } else if ((al_len(out_p) == int64_t{0}) || al_truthy(xac_has_bad_path_ctrl_p(out_p))) {
    return al_cat("invalid --out path: ", out_p);
  } else {
    const auto shit = xac_path_symlink_hit(out_p);
    if (!al_is_null(shit)) {
      return al_cat("Security error: refusing symlinked --out path: ", shit);
    } else if (al_truthy(xac_build_output_alias_p(opts, out_p, compiler))) {
      return "output aliases a compiler input";
    } else if (al_truthy([&]() -> AlVal {
      const auto st = xac_try_stat(out_p);
      return al_and(st, [&]() -> AlVal { return al_nth(int64_t{3}, st); });
    }())) {
      return al_cat("--out path is a directory: ", out_p);
    } else if ((!(al_equal(out_p, "/dev/null"))) &&
      al_truthy([&]() -> AlVal {
        const auto lst = xac_try_lstat(out_p);
        return al_and(
          lst,
          [&]() -> AlVal {
            return (!((al_nth(int64_t{2}, lst) & int64_t{61440}) == int64_t{32768}));
          }
        );
      }())) {
      return al_cat("Security error: refusing non-regular --out path: ", out_p);
    } else {
      return nullptr;
    }
  }
}

/// Handle --expand-macros: bundle imports, run xa-expand-program-source in the compiler, and emit to stdout or --out.
// effects: (!io !fs !exec !try)
[[nodiscard]] int64_t xac_do_expand_macros(XacOpts opts, std::string self_dir, int64_t t0) {
  const auto file_p = al_get(opts, "file");
  const auto conf_err = xac_expand_macros_conflict_err(opts);
  if (!al_is_null(conf_err)) {
    return xac_err_opts(opts, "expand-macros", conf_err, int64_t{1}, t0);
  } else if (al_is_null(file_p)) {
    return xac_err_opts(
      opts,
      "expand-macros",
      "--expand-macros requires --file <path>",
      int64_t{1},
      t0
    );
  } else if (!al_truthy(xac_regular_file_p(file_p))) {
    return xac_err_opts(
      opts,
      "expand-macros",
      al_cat("input file not found: ", file_p),
      int64_t{1},
      t0
    );
  } else {
    return xac_let_tagged(
      e(xac_err_opts(opts, "expand-macros", e, int64_t{1}, t0)),
      al_sym("bundled"),
      work_path,
      bpair,
      xac_prepare_bundled_file(opts, file_p, self_dir),
      xac_let_ok_with(
        e(
          [&]() -> AlVal {
            (void)(xac_cleanup_bundle(bpair));
            return xac_err_opts(opts, "expand-macros", e, int64_t{1}, t0);
          }()
        ),
        (compiler(xac_bundle_compiler(opts, self_dir, bpair)))(),
        [&]() -> AlVal {
          const auto out_p = al_get(opts, "lean-out");
          const auto oerr = xac_validate_expand_out(opts, out_p, compiler);
          if (!al_is_null(oerr)) {
            (void)(xac_cleanup_bundle(bpair));
            return xac_err_opts(opts, "expand-macros", oerr, int64_t{1}, t0);
          } else {
            const auto probe = al_try([=]() -> AlVal {
              const auto src = al_read_file(work_path);
              const auto ctx = [&]() -> AlVal {
                if (al_truthy(bpair)) {
                  return al_at_c<1>(al_head(bpair));
                } else if (xac_may_have_defmacro_p(src)) {
                  return xac_macro_context(opts, compiler);
                } else {
                  return nullptr;
                }
              }();
              return xac_macro_program(al_cons(nullptr, compiler), ctx, work_path, src, true);
            });
            const auto ex = al_if(al_eq(al_at_c<0>(probe), al_sym("ok")), [&]() { return al_at_c<1>(probe); }, [&]() { return al_list(int64_t{1}, "", al_format_sexp(al_at_c<1>(probe))); });
            const auto rc = al_nth(int64_t{0}, ex);
            const auto out = al_nth(int64_t{1}, ex);
            const auto err = al_nth(int64_t{2}, ex);
            const auto nrc = xac_norm_rc(rc);
            (void)(xac_cleanup_bundle(bpair));
            if (!(rc == int64_t{0})) {
              if (al_truthy(al_get(opts, "json"))) {
                return xac_emit_json_err(
                  "expand-macros",
                  xac_pick_err_msg(out, err, "macro expansion failed"),
                  nrc,
                  t0
                );
              } else {
                (void)(xac_forward_io(out, err));
                return nrc;
              }
            } else {
              const auto out_txt = al_if(((al_len(out) > int64_t{0}) && (!(al_at(out, int64_t{-1}) == int64_t{10}))), [&]() { return al_cat(out, "\n"); }, [&]() { return out; });
              const auto wres = [&]() -> AlVal {
                if (al_is_null(out_p)) {
                  return std::vector<AlVal>{al_sym("ok"), nullptr};
                } else {
                  return al_try([=]() -> AlVal {
                    return al_write_file(out_p, out_txt);
                  });
                }
              }();
              if (!(al_eq(al_at_c<0>(wres), al_sym("ok")))) {
                return xac_err_opts(
                  opts,
                  "expand-macros",
                  al_cat("cannot write --out file ", out_p, ": ", al_if(al_is_str(al_at_c<1>(wres)), [&]() { return al_at_c<1>(wres); }, [&]() { return al_format_sexp(al_at_c<1>(wres)); })),
                  int64_t{1},
                  t0
                );
              } else if (al_truthy(al_get(opts, "json"))) {
                (void)(al_print(al_bytes_concat(al_list(
                  "{\"ok\":true,\"stage\":\"expand-macros\",\"file\":",
                  xac_json_str(xac_orig_label(opts, "file")),
                  al_if(al_is_null(out_p), [&]() { return al_cat(",\"stdout\":", xac_json_str(out)); }, [&]() { return al_cat(",\"out\":", xac_json_str(out_p)); }),
                  ",\"rc\":0,\"ms\":",
                  xac_format_ms((al_sys_time_ns() - t0)),
                  "}"
                ))));
                return int64_t{0};
              } else {
                if (al_is_null(out_p)) {
                  (void)(xac_forward_io(out, err));
                }
                return int64_t{0};
              }
            }
          }
        }()
      )
    );
  }
}

/// Whitelist option keys permitted alongside --emit-air / --emit-air-l.
[[nodiscard]] bool xac_emit_air_allowed_key_p(std::string k) {
  return (al_equal(k, "lean-out-flag") ||
    al_equal(k, "lean-out") ||
    al_equal(k, "emit-air") ||
    al_equal(k, "emit-air-l") ||
    al_equal(k, "no-macro-cache") ||
    al_equal(k, "mod-cache") ||
    al_equal(k, "file") ||
    al_equal(k, "orig-file") ||
    al_equal(k, "compiler") ||
    al_equal(k, "lib-dir") ||
    al_equal(k, "caps") ||
    al_equal(k, "shake") ||
    al_equal(k, "no-shake") ||
    al_equal(k, "o2") ||
    al_equal(k, "o1-set") ||
    al_equal(k, "strict-types") ||
    al_equal(k, "fp-contract") ||
    al_equal(k, "json") ||
    al_equal(k, "assemble"));
}

/// Find the first active CLI option key incompatible with --emit-air / --emit-air-l.
[[nodiscard]] AlVal xac_emit_air_bad_key(XacStrlist ks, XacOpts opts) {
  return xac_find_bad_opt_key(ks, opts, xac_emit_air_allowed_key_p);
}

/// Reject mutually exclusive or unsupported flag combinations with --emit-air / --emit-air-l.
[[nodiscard]] AlVal xac_emit_air_conflict_err(XacOpts opts) {
  if (al_truthy(al_get(opts, "emit-air")) && al_truthy(al_get(opts, "emit-air-l"))) {
    return "--emit-air and --emit-air-l are mutually exclusive";
  } else if (!(al_is_null(al_get(opts, "manifest")))) {
    return "--emit-air/--emit-air-l does not support --aln-manifest (use --file <path>)";
  } else if (al_truthy(xac_has_bad_ctrl_p(al_get(opts, "caps")))) {
    return "unsafe control character in --caps";
  } else {
    const auto badk = xac_emit_air_bad_key(al_map_keys(opts), opts);
    if (al_is_null(badk)) {
      return nullptr;
    } else {
      return al_cat((al_truthy(al_get(opts, "emit-air-l")) ? "--emit-air-l" : "--emit-air"), " cannot be combined with ", xac_flag_for_key(opts, badk));
    }
  }
}

/// Serialize caps, shake, and O2 options into the S-expression arg list for AIR text emission.
[[nodiscard]] std::string xac_emit_air_args_str(XacOpts opts) {
  const auto caps_str = al_map_get_or(opts, "caps", "all");
  return al_cat("(", xac_lisp_str(caps_str), " ", (al_truthy(al_get(opts, "shake")) ? "t " : "nil "), (al_truthy(al_get(opts, "o2")) ? "t)" : "nil)"));
}

/// Handle --emit-air and --emit-air-l: bundle imports, invoke the compiler's AIR text emitter, and write stdout or --out.
// effects: (!io !fs !exec !try)
[[nodiscard]] int64_t xac_do_emit_air(XacOpts opts, std::string self_dir, int64_t t0) {
  const auto is_l = al_get(opts, "emit-air-l");
  const auto stage = (al_truthy(is_l) ? "emit-air-l" : "emit-air");
  const auto file_p = al_get(opts, "file");
  const auto conf_err = xac_emit_air_conflict_err(opts);
  if (!al_is_null(conf_err)) {
    return xac_err_opts(opts, stage, conf_err, int64_t{1}, t0);
  } else if (al_is_null(file_p)) {
    return xac_err_opts(
      opts,
      stage,
      al_cat("--", stage, " requires --file <path>"),
      int64_t{1},
      t0
    );
  } else if (!al_truthy(xac_regular_file_p(file_p))) {
    return xac_err_opts(opts, stage, al_cat("input file not found: ", file_p), int64_t{1}, t0);
  } else {
    return xac_let_tagged(
      e(xac_err_opts(opts, stage, e, int64_t{1}, t0)),
      al_sym("bundled"),
      work_path,
      bpair,
      xac_prepare_bundled_file(opts, file_p, self_dir),
      xac_let_ok_with(
        e(
          [&]() -> AlVal {
            (void)(xac_cleanup_bundle(bpair));
            return xac_err_opts(opts, stage, e, int64_t{1}, t0);
          }()
        ),
        (compiler(xac_bundle_compiler(opts, self_dir, bpair)))(),
        [&]() -> AlVal {
          const auto out_p = al_get(opts, "lean-out");
          const auto oerr = xac_validate_expand_out(opts, out_p, compiler);
          if (!al_is_null(oerr)) {
            (void)(xac_cleanup_bundle(bpair));
            return xac_err_opts(opts, stage, oerr, int64_t{1}, t0);
          } else {
            const auto entry = (al_truthy(is_l) ? "xa-emit-air-l-text" : "xa-emit-air-text");
            const auto cmd0 = al_list(
              compiler,
              "--call",
              entry,
              "--aln-file-arg",
              work_path,
              "--args",
              xac_emit_air_args_str(opts),
              "--raw"
            );
            const auto cmd1 = al_if(al_truthy(al_get(opts, "strict-types")), [&]() { return al_append(cmd0, al_list("--strict-types")); }, [&]() { return cmd0; });
            const auto fpc = al_get(opts, "fp-contract");
            const auto cmd = al_if(al_is_null(fpc), [&]() { return cmd1; }, [&]() { return al_append(cmd1, al_list("--", al_cat("--fp-contract=", fpc))); });
            const auto ex = al_sys_exec(cmd, "");
            const auto rc = al_nth(int64_t{0}, ex);
            const auto out = al_nth(int64_t{1}, ex);
            const auto err = al_nth(int64_t{2}, ex);
            const auto nrc = xac_norm_rc(rc);
            (void)(xac_cleanup_bundle(bpair));
            if (!(rc == int64_t{0})) {
              if (al_truthy(al_get(opts, "json"))) {
                return xac_emit_json_err(stage, xac_pick_err_msg(out, err, "AIR emission failed"), nrc, t0);
              } else {
                (void)(xac_forward_io(out, err));
                return nrc;
              }
            } else {
              const auto out_txt = al_if(((al_len(out) > int64_t{0}) && (!(al_at(out, int64_t{-1}) == int64_t{10}))), [&]() { return al_cat(out, "\n"); }, [&]() { return out; });
              const auto wres = [&]() -> AlVal {
                if (al_is_null(out_p)) {
                  return std::vector<AlVal>{al_sym("ok"), nullptr};
                } else {
                  return al_try([=]() -> AlVal {
                    return al_write_file(out_p, out_txt);
                  });
                }
              }();
              if (!(al_eq(al_at_c<0>(wres), al_sym("ok")))) {
                return xac_err_opts(
                  opts,
                  stage,
                  al_cat("cannot write --out file ", out_p, ": ", al_if(al_is_str(al_at_c<1>(wres)), [&]() { return al_at_c<1>(wres); }, [&]() { return al_format_sexp(al_at_c<1>(wres)); })),
                  int64_t{1},
                  t0
                );
              } else if (al_truthy(al_get(opts, "json"))) {
                (void)(al_print(al_bytes_concat(al_list(
                  "{\"ok\":true,\"stage\":",
                  xac_json_str(stage),
                  ",\"file\":",
                  xac_json_str(xac_orig_label(opts, "file")),
                  al_if(al_is_null(out_p), [&]() { return al_cat(",\"stdout\":", xac_json_str(out_txt)); }, [&]() { return al_cat(",\"out\":", xac_json_str(out_p)); }),
                  ",\"rc\":0,\"ms\":",
                  xac_format_ms((al_sys_time_ns() - t0)),
                  "}"
                ))));
                return int64_t{0};
              } else {
                if (al_is_null(out_p)) {
                  (void)(xac_forward_io(out_txt, err));
                }
                return int64_t{0};
              }
            }
          }
        }()
      )
    );
  }
}

/// Return the smaller non-negative position of a and b, or -1 when both are negative.
// local
[[nodiscard]] int64_t xac_min_pos(int64_t a, int64_t b) {
  if ((a >= int64_t{0}) && (b >= int64_t{0})) {
    if (a < b) {
      return a;
    } else {
      return b;
    }
  } else if (a >= int64_t{0}) {
    return a;
  } else {
    return b;
  }
}

/// Find earliest index >= start where s[st..st+5] matches ASCII case-insensitive "import",
/// scanning on the rarer 'p'/'P' byte at offset +2 to minimize candidate probes.
// local
[[nodiscard]] int64_t xac_find_import_ci_from(std::string s, int64_t i, int64_t last, int64_t p_lo, int64_t p_hi) {
  const auto p1 = (((p_lo == int64_t{-2}) || ((p_lo >= int64_t{0}) && (p_lo < i))) ? al_bytes_find_byte(s, i, int64_t{112}) : p_lo);
  const auto p2 = (((p_hi == int64_t{-2}) || ((p_hi >= int64_t{0}) && (p_hi < i))) ? al_bytes_find_byte(s, i, int64_t{80}) : p_hi);
  const auto hit = xac_min_pos(p1, p2);
  if ((hit < int64_t{0}) || (hit > last)) {
    return int64_t{-1};
  } else {
    const auto st = al_fx_sub(hit, int64_t{2});
    if (((al_bytes_u32_at(s, st) & int64_t{3755991007LL}) == int64_t{1330662729}) &&
      ((al_bytes_u32_at(s, hit) & int64_t{3755991007LL}) == int64_t{1414680400})) {
      return st;
    } else {
      return xac_find_import_ci_from(s, al_fx_add(hit, int64_t{1}), last, p1, p2);
    }
  }
}

/// Return earliest index >= start where case-insensitive "import" occurs in s, or -1.
// local
[[nodiscard]] int64_t xac_find_import_pos(std::string s, int64_t start, int64_t n) {
  if (al_fx_add(start, int64_t{6}) > n) {
    return int64_t{-1};
  } else {
    return xac_find_import_ci_from(
      s,
      al_fx_add(start, int64_t{2}),
      al_fx_sub(n, int64_t{4}),
      int64_t{-2},
      int64_t{-2}
    );
  }
}

/// Search only at a candidate i/I. Folding bit 5 matches ASCII case pairs without copying the source.
[[nodiscard]] bool xac_find_import_case(std::string s, int64_t i, int64_t last, int64_t lead) {
  const auto p = al_bytes_find_byte(s, i, lead);
  return ((p >= int64_t{0}) &&
    (p <= last) &&
    ((((al_bytes_u32_at(s, p) & int64_t{3755991007LL}) == int64_t{1330662729}) &&
        ((al_bytes_u32_at(s, al_fx_add(p, int64_t{2})) & int64_t{3755991007LL}) == int64_t{1414680400})) ||
      xac_find_import_case(s, al_fx_add(p, int64_t{1}), last, lead)));
}

/// Strictly O(n) string-body skipper retaining the next '"' position across non-quote escapes (\n, \\, etc.).
// local
[[nodiscard]] int64_t xac_skip_str_body_q(std::string s, int64_t i, int64_t n, int64_t q) {
  if (i >= n) {
    return int64_t{-1};
  } else {
    const auto q1 = (((q == int64_t{-2}) || ((q >= int64_t{0}) && (q < i))) ? al_bytes_find_byte(s, i, int64_t{34}) : q);
    if (q1 < int64_t{0}) {
      return int64_t{-1};
    } else {
      const auto bs = al_bytes_find_byte(s, i, int64_t{92});
      if ((bs < int64_t{0}) || (bs > q1)) {
        return al_fx_add(q1, int64_t{1});
      } else if (al_fx_add(bs, int64_t{1}) >= n) {
        return int64_t{-1};
      } else {
        return xac_skip_str_body_q(s, al_fx_add(bs, int64_t{2}), n, q1);
      }
    }
  }
}

/// Advance past a double-quoted string literal body starting at i in O(n) time, returning index after closing '"' or -1 on EOF.
[[nodiscard]] int64_t xac_skip_str_body(std::string s, int64_t i, int64_t n) {
  return xac_skip_str_body_q(s, i, n, int64_t{-2});
}

/// Jump-scan outside strings and ';' comments for '|' or case-insensitive "import" using cached native byte-search cursors.
// local
[[nodiscard]] bool xac_scan_code_import_fast(std::string s, int64_t i, int64_t n, int64_t nq, int64_t ns, int64_t nb, int64_t ni) {
  if (i >= n) {
    return false;
  } else {
    const auto b1 = (((nb == int64_t{-2}) || ((nb >= int64_t{0}) && (nb < i))) ? al_bytes_find_byte(s, i, int64_t{124}) : nb);
    const auto i1 = al_if(((ni == int64_t{-2}) || ((ni >= int64_t{0}) && (ni < i))), [&]() { return xac_find_import_pos(s, i, n); }, [&]() { return ni; });
    const auto hit = xac_min_pos(b1, i1);
    if (hit < int64_t{0}) {
      return false;
    } else {
      const auto q1 = (((nq == int64_t{-2}) || ((nq >= int64_t{0}) && (nq < i))) ? al_bytes_find_byte(s, i, int64_t{34}) : nq);
      const auto s1 = (((ns == int64_t{-2}) || ((ns >= int64_t{0}) && (ns < i))) ? al_bytes_find_byte(s, i, int64_t{59}) : ns);
      const auto delim = xac_min_pos(q1, s1);
      if ((delim < int64_t{0}) || (hit < delim)) {
        return true;
      } else if (delim == q1) {
        const auto nxt = xac_skip_str_body(s, al_fx_add(delim, int64_t{1}), n);
        if (nxt < int64_t{0}) {
          return true;
        } else {
          return xac_scan_code_import_fast(s, nxt, n, int64_t{-2}, s1, b1, i1);
        }
      } else {
        const auto nl = al_bytes_find_byte(s, al_fx_add(delim, int64_t{1}), int64_t{10});
        if (nl < int64_t{0}) {
          return false;
        } else {
          return xac_scan_code_import_fast(s, al_fx_add(nl, int64_t{1}), n, q1, int64_t{-2}, b1, i1);
        }
      }
    }
  }
}

/// Return nil when no '|' or case-insensitive "import" occurs outside strings and comments, skipping full AST parse.
[[nodiscard]] bool xac_src_may_have_import_code_p(std::string s) {
  const auto n = al_len(s);
  const auto st = xac_skip_shebang(s, n);
  return xac_scan_code_import_fast(s, st, n, int64_t{-2}, int64_t{-2}, int64_t{-2}, int64_t{-2});
}

/// Preserve the conservative reader gate: import text anywhere, bars, or backslashes trigger the full parse.
[[nodiscard]] bool xac_may_have_import_p(AlVal s) {
  return ((!al_is_null(s)) &&
    ((al_bytes_find_byte(s, int64_t{0}, int64_t{124}) >= int64_t{0}) ||
      (al_bytes_find_byte(s, int64_t{0}, int64_t{92}) >= int64_t{0}) ||
      (xac_find_import_pos(s, int64_t{0}, al_len(s)) >= int64_t{0})));
}

/// Check whether a byte is a valid leading character of a dotted module path segment (letter or underscore).
[[nodiscard]] bool xac_mod_seg_start_p(int64_t c) {
  return (((c >= int64_t{65}) && (c <= int64_t{90})) ||
    ((c >= int64_t{97}) && (c <= int64_t{122})) ||
    (c == int64_t{95}));
}

/// Check whether a byte is valid inside a module path segment (alphanumeric, underscore, or hyphen).
[[nodiscard]] bool xac_mod_seg_char_p(int64_t c) {
  return (xac_mod_seg_start_p(c) || ((c >= int64_t{48}) && (c <= int64_t{57})) || (c == int64_t{45}));
}

/// Validate dot-separated module segments (at most 8 segments, no empty segments, safe identifier charset).
[[nodiscard]] bool xac_valid_mod_name_loop(std::string s, int64_t i, int64_t n, int64_t seg_len, int64_t seg_cnt) {
  if (i >= n) {
    return ((seg_len > int64_t{0}) && (seg_cnt <= int64_t{8}));
  } else {
    const auto c = al_at(s, i);
    if (c == int64_t{46}) {
      if ((seg_len == int64_t{0}) || (seg_cnt >= int64_t{8})) {
        return false;
      } else {
        return xac_valid_mod_name_loop(
          s,
          al_fx_add(i, int64_t{1}),
          n,
          int64_t{0},
          al_fx_add(seg_cnt, int64_t{1})
        );
      }
    } else if (seg_len == int64_t{0}) {
      if (xac_mod_seg_start_p(c)) {
        return xac_valid_mod_name_loop(s, al_fx_add(i, int64_t{1}), n, int64_t{1}, seg_cnt);
      } else {
        return false;
      }
    } else if (xac_mod_seg_char_p(c)) {
      return xac_valid_mod_name_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_add(seg_len, int64_t{1}),
        seg_cnt
      );
    } else {
      return false;
    }
  }
}

/// Enforce module name syntax (1..64 bytes, safe dotted segments) to block path traversal in (import ...).
[[nodiscard]] bool xac_valid_mod_name_p(AlVal name) {
  if (al_is_null(name) || (!al_is_str(name))) {
    return false;
  } else {
    const auto n = al_len(name);
    if ((n == int64_t{0}) || (n > int64_t{64})) {
      return false;
    } else {
      return xac_valid_mod_name_loop(name, int64_t{0}, n, int64_t{0}, int64_t{1});
    }
  }
}

/// Tail-recursively split a validated dotted module name on '.' into path segments.
[[nodiscard]] XacStrlist xac_split_mod_segs_loop(std::string s, int64_t i, int64_t n, int64_t start, XacStrlist acc) {
  if (i >= n) {
    return al_reverse(al_cons(al_sub(s, start, n), acc));
  } else if (al_at(s, i) == int64_t{46}) {
    return xac_split_mod_segs_loop(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      al_fx_add(i, int64_t{1}),
      al_cons(al_sub(s, start, i), acc)
    );
  } else {
    return xac_split_mod_segs_loop(s, al_fx_add(i, int64_t{1}), n, start, acc);
  }
}

/// Split a module name like 'a.b.c' into relative directory/file segments.
[[nodiscard]] XacStrlist xac_split_mod_segs(std::string name) {
  return xac_split_mod_segs_loop(name, int64_t{0}, al_len(name), int64_t{0}, nullptr);
}

/// Test via sys-lstat whether a path (with trailing slashes stripped) is itself a symbolic link.
// effects: (!fs-ro !try)
[[nodiscard]] bool xac_symlink_p(AlVal path) {
  if (al_is_null(path) ||
    (al_len(path) == int64_t{0}) ||
    al_truthy(xac_has_bad_path_ctrl_p(path))) {
    return false;
  } else {
    return al_truthy(xac_lstat_symlink_p(xac_strip_trailing_slashes(path)));
  }
}

/// Check via sys-stat that a path exists and is a directory.
// effects: (!fs-ro !try)
[[nodiscard]] bool xac_dir_p(std::string p) {
  const auto st = xac_try_stat(p);
  return ((!al_is_null(st)) && (!(al_is_null(al_nth(int64_t{3}, st)))));
}

/// Scan NUL-delimited KEY=VAL records in /proc/self/environ for an exact variable name match.
[[nodiscard]] AlVal xac_proc_env_find_loop(std::string buf, int64_t pos, int64_t n, std::string name, int64_t nlen) {
  if (pos >= n) {
    return nullptr;
  } else {
    const auto nul = al_bytes_find_byte(buf, pos, int64_t{0});
    const auto end = al_if((nul < int64_t{0}), [&]() { return n; }, [&]() { return nul; });
    const auto elen = al_fx_sub(end, pos);
    if ((elen > nlen) &&
      (al_at(buf, al_fx_add(pos, nlen)) == int64_t{61}) &&
      al_truthy(xac_match_at_loop(buf, pos, name, int64_t{0}, nlen))) {
      return al_cons(true, al_sub(buf, al_fx_add(pos, al_fx_add(nlen, int64_t{1})), end));
    } else {
      return xac_proc_env_find_loop(buf, al_fx_add(end, int64_t{1}), n, name, nlen);
    }
  }
}

/// Read /proc/self/environ once into a reusable buffer (or nil when procfs is absent).
// local
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xac_read_proc_env() {
  const auto pr = al_try([=]() -> AlVal {
    return al_read_file("/proc/self/environ");
  });
  if (al_eq(al_at_c<0>(pr), al_sym("ok"))) {
    return al_at_c<1>(pr);
  } else {
    return nullptr;
  }
}

/// Look up an environment variable in a pre-read /proc/self/environ buffer, falling back to xac-getenv when nil.
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xac_env_in_buf(AlVal buf, std::string name) {
  if (al_is_str(buf)) {
    const auto hit = xac_proc_env_find_loop(buf, int64_t{0}, al_len(buf), name, al_len(name));
    if (al_is_null(hit)) {
      return nullptr;
    } else {
      return al_tail(hit);
    }
  } else {
    return xac_getenv(name);
  }
}

/// Look up an environment variable via /proc/self/environ without forking, falling back to /bin/sh if procfs is absent.
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xac_getenv(std::string name) {
  const auto pr = al_try([=]() -> AlVal {
    return al_read_file("/proc/self/environ");
  });
  if (al_eq(al_at_c<0>(pr), al_sym("ok"))) {
    const auto buf = al_at_c<1>(pr);
    const auto hit = xac_proc_env_find_loop(buf, int64_t{0}, al_len(buf), name, al_len(name));
    if (al_is_null(hit)) {
      return nullptr;
    } else {
      return al_tail(hit);
    }
  } else {
    const auto sh_cmd = "case \"$1\" in ''|[!A-Za-z_]*|*[!A-Za-z0-9_]*) exit 2;; esac; eval \"if [ \\\"\\${$1+x}\\\" = x ]; then printf '%s' \\\"\\$$1\\\"; exit 0; else exit 1; fi\"";
    const auto ex = al_sys_exec(al_list("/bin/sh", "-c", sh_cmd, "_", name), "");
    if (al_nth(int64_t{0}, ex) == int64_t{0}) {
      return al_nth(int64_t{1}, ex);
    } else {
      return nullptr;
    }
  }
}

/// Check whether a segment list contains "." or ".." traversal components.
[[nodiscard]] bool xac_has_dot_seg_p(XacStrlist segs) {
  if (al_is_null(segs)) {
    return false;
  } else if (al_equal(al_head(segs), ".") || al_equal(al_head(segs), "..")) {
    return true;
  } else {
    return xac_has_dot_seg_p(al_tail(segs));
  }
}

/// Return POSIX logical CWD ($PWD when valid existing dir resolving to physical CWD, else sys-getcwd) or nil on error.
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xac_logical_cwd() {
  const auto phys = xac_current_dir();
  if (al_is_null(phys)) {
    return nullptr;
  } else {
    const auto pwd_raw = xac_getenv("PWD");
    if ((!al_is_null(pwd_raw)) &&
      al_truthy(xac_abs_path_p(pwd_raw)) &&
      (!al_truthy(xac_has_bad_ctrl_p(pwd_raw)))) {
      const auto pwd_clean = xac_strip_trailing_slashes(pwd_raw);
      if ((!xac_has_dot_seg_p(xac_split_path_segs(pwd_clean))) &&
        xac_dir_p(pwd_clean) &&
        al_equal(xac_realpath(pwd_clean), phys)) {
        return pwd_clean;
      } else {
        return phys;
      }
    } else {
      return phys;
    }
  }
}

/// Incrementally walk an absolute path's segments with a normalized prefix stack, lstat-checking every pushed component before any '..' can pop it.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xac_walk_abs_symlink_stack(XacStrlist segs, XacStrlist stk) {
  if (al_is_null(segs)) {
    return nullptr;
  } else {
    const auto seg = al_head(segs);
    const auto rem = al_tail(segs);
    if (al_equal(seg, "") || al_equal(seg, ".")) {
      return xac_walk_abs_symlink_stack(rem, stk);
    } else if (al_equal(seg, "..")) {
      return xac_walk_abs_symlink_stack(
        rem,
        al_if(al_is_null(stk), [&]() { return nullptr; }, [&]() { return al_tail(stk); })
      );
    } else {
      const auto next_p = al_if(al_is_null(stk), [&]() { return al_cat("/", seg); }, [&]() { return al_cat(al_head(stk), "/", seg); });
      if (al_truthy(xac_lstat_symlink_p(next_p))) {
        const auto os = al_if(al_is_null(stk), [&]() { return xac_apple_os_symlink_target(next_p); }, [&]() { return nullptr; });
        if (al_is_null(os)) {
          return next_p;
        } else {
          return xac_walk_abs_symlink_stack(rem, al_list(os, "/private"));
        }
      } else {
        return xac_walk_abs_symlink_stack(rem, al_cons(next_p, stk));
      }
    }
  }
}

/// Incrementally walk a relative path's segments with a normalized stack (preserving leading '..'), lstat-checking every pushed component before '..' can pop it.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xac_walk_rel_symlink_stack(XacStrlist segs, AlVal stk) {
  if (al_is_null(segs)) {
    return nullptr;
  } else {
    const auto seg = al_head(segs);
    const auto rem = al_tail(segs);
    if (al_equal(seg, "") || al_equal(seg, ".")) {
      return xac_walk_rel_symlink_stack(rem, stk);
    } else if (al_equal(seg, "..")) {
      if ((!al_is_null(stk)) && (!(al_equal(al_head(al_head(stk)), "..")))) {
        return xac_walk_rel_symlink_stack(rem, al_tail(stk));
      } else {
        const auto next_p = al_if(al_is_null(stk), [&]() { return ".."; }, [&]() { return al_cat(al_tail(al_head(stk)), "/.."); });
        return xac_walk_rel_symlink_stack(rem, al_cons(al_cons("..", next_p), stk));
      }
    } else {
      const auto next_p = al_if(al_is_null(stk), [&]() { return seg; }, [&]() { return al_cat(al_tail(al_head(stk)), "/", seg); });
      if (al_truthy(xac_lstat_symlink_p(next_p))) {
        return next_p;
      } else {
        return xac_walk_rel_symlink_stack(rem, al_cons(al_cons(seg, next_p), stk));
      }
    }
  }
}

/// Check every incrementally-pushed prefix of an absolute path so ghost/../sym/.. traversal cannot evade symlink guards.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xac_check_abs_symlink_hit(std::string abs_path) {
  return xac_walk_abs_symlink_stack(xac_split_path_segs(abs_path), nullptr);
}

/// Check every incrementally-pushed prefix of a relative path without prepending $PWD.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xac_check_rel_symlink_hit(std::string rel_path) {
  return xac_walk_rel_symlink_stack(xac_split_path_segs(rel_path), nullptr);
}

/// Walk prefix components of a read-only module or --lib-dir path via sys-lstat without prepending $PWD for relative paths.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xac_mod_path_symlink_hit(AlVal path) {
  if (al_is_null(path) || (al_len(path) == int64_t{0})) {
    return nullptr;
  } else if (al_truthy(xac_has_bad_path_ctrl_p(path))) {
    return path;
  } else {
    const auto p = xac_strip_trailing_slashes(path);
    if (al_truthy(xac_abs_path_p(p))) {
      return xac_check_abs_symlink_hit(p);
    } else {
      return xac_check_rel_symlink_hit(p);
    }
  }
}

/// Walk every prefix component of a writable path (expanding logical $PWD for relative paths and incrementally checking every segment) via sys-lstat, optionally permitting legal POSIX tab/LF/CR bytes.
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xac_path_symlink_hit_ex(AlVal path, bool allow_ws_ctrl) {
  if (al_is_null(path) || (al_len(path) == int64_t{0})) {
    return nullptr;
  } else if (al_truthy(al_if(allow_ws_ctrl, [&]() { return xac_has_bad_ctrl_p(path); }, [&]() { return xac_has_bad_path_ctrl_p(path); }))) {
    return path;
  } else {
    const auto p = xac_strip_trailing_slashes(path);
    if (al_truthy(xac_abs_path_p(p))) {
      return xac_check_abs_symlink_hit(p);
    } else {
      const auto lcwd = xac_logical_cwd();
      if (al_is_null(lcwd)) {
        return path;
      } else {
        return xac_check_abs_symlink_hit(xac_path_join(lcwd, p));
      }
    }
  }
}

/// Walk every prefix component of a writable path (expanding logical $PWD for relative paths and incrementally checking every segment) via sys-lstat.
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xac_path_symlink_hit(AlVal path) {
  return xac_path_symlink_hit_ex(path, false);
}

/// Validate that --lib-dir has no control chars, contains no symlinks along its path, and is an existing directory.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xac_validate_lib_dir(XacOpts opts) {
  const auto ld = al_get(opts, "lib-dir");
  if (al_is_null(ld)) {
    return nullptr;
  } else if ((al_len(ld) == int64_t{0}) || al_truthy(xac_has_bad_path_ctrl_p(ld))) {
    return al_cat("--lib-dir is invalid: ", ld);
  } else {
    const auto shit = xac_mod_path_symlink_hit(ld);
    if (!al_is_null(shit)) {
      return al_cat("Security error: refusing symlinked --lib-dir path: ", shit);
    } else {
      const auto st = xac_try_stat(ld);
      if (al_is_null(st) || al_is_null(al_nth(int64_t{3}, st))) {
        return al_cat("--lib-dir is not an existing directory: ", ld);
      } else {
        return nullptr;
      }
    }
  }
}

/// Walk module segments under a verified root via sys-lstat, refusing symlinks and non-regular leaf files.
// effects: (!fs-ro !try)
[[nodiscard]] XacTagged<AlVal> xac_probe_mod_segs_loop(std::string cur, XacStrlist segs) {
  if (al_is_null(segs)) {
    return al_cons(al_sym("missing"), nullptr);
  } else {
    const auto last_p = al_is_null(al_tail(segs));
    const auto seg = al_if(al_truthy(last_p), [&]() { return al_cat(al_head(segs), ".aln"); }, [&]() { return al_head(segs); });
    const auto next_p = al_if((al_at(cur, int64_t{-1}) == int64_t{47}), [&]() { return al_cat(cur, seg); }, [&]() { return al_cat(cur, "/", seg); });
    const auto st = xac_try_lstat(next_p);
    if (al_is_null(st)) {
      return al_cons(al_sym("missing"), nullptr);
    } else if ((al_nth(int64_t{2}, st) & int64_t{61440}) == int64_t{40960}) {
      return al_cons(al_sym("sec"), al_cat("Security error: refusing symlinked module path: ", next_p));
    } else if (al_truthy(last_p)) {
      if ((al_nth(int64_t{2}, st) & int64_t{61440}) == int64_t{32768}) {
        return al_cons(al_sym("ok"), next_p);
      } else {
        return al_cons(al_sym("sec"), al_cat("Security error: module path is not a regular file: ", next_p));
      }
    } else if (al_is_null(al_nth(int64_t{3}, st))) {
      return al_cons(al_sym("missing"), nullptr);
    } else {
      return xac_probe_mod_segs_loop(next_p, al_tail(segs));
    }
  }
}

/// Pre-validate a module search root once (control chars, symlink-free prefix, and directory check) for repeated DFS lookups.
// local
// effects: (!fs-ro !try)
[[nodiscard]] XacTagged<AlVal> xac_prep_mod_root(AlVal root) {
  if (al_is_null(root) || (al_len(root) == int64_t{0})) {
    return al_cons(al_sym("missing"), nullptr);
  } else if (al_truthy(xac_has_bad_path_ctrl_p(root))) {
    return al_cons(al_sym("sec"), al_cat("Security error: invalid search root: ", root));
  } else {
    const auto r = xac_strip_trailing_slashes(root);
    if (al_len(r) == int64_t{0}) {
      return al_cons(al_sym("missing"), nullptr);
    } else {
      const auto shit = xac_mod_path_symlink_hit(r);
      if (!al_is_null(shit)) {
        return al_cons(al_sym("sec"), al_cat("Security error: refusing symlinked module path: ", shit));
      } else {
        const auto rst = xac_try_lstat(r);
        if (al_is_null(rst) || al_is_null(al_nth(int64_t{3}, rst))) {
          return al_cons(al_sym("missing"), nullptr);
        } else {
          return al_cons(al_sym("ok"), r);
        }
      }
    }
  }
}

/// Probe a module under an already-validated search root descriptor without repeating ancestor lstat walks.
// local
// effects: (!fs-ro !try)
[[nodiscard]] XacTagged<AlVal> xac_probe_prepped_root(XacTagged<AlVal> prep, XacStrlist segs) {
  if (al_eq(al_head(prep), al_sym("ok"))) {
    return xac_probe_mod_segs_loop(al_tail(prep), segs);
  } else {
    return prep;
  }
}

/// Locate an imported module file using pre-validated entry-dir and lib-dir descriptors.
// local
// effects: (!fs-ro !try)
[[nodiscard]] XacTagged<std::string> xac_find_mod_file_prepped(std::string mod_name, XacTagged<AlVal> entry_r, XacTagged<AlVal> lib_r, std::string entry_dir, AlVal lib_dir) {
  if (!xac_valid_mod_name_p(mod_name)) {
    return al_cons(al_sym("err"), al_cat("Security error: invalid module name: ", mod_name));
  } else {
    const auto segs = xac_split_mod_segs(mod_name);
    const auto r1 = xac_probe_prepped_root(entry_r, segs);
    if (al_eq(al_head(r1), al_sym("ok"))) {
      return r1;
    } else if (al_eq(al_head(r1), al_sym("sec"))) {
      return al_cons(al_sym("err"), al_tail(r1));
    } else if (!al_is_null(lib_dir)) {
      const auto r2 = xac_probe_prepped_root(lib_r, segs);
      if (al_eq(al_head(r2), al_sym("ok"))) {
        return r2;
      } else if (al_eq(al_head(r2), al_sym("sec"))) {
        return al_cons(al_sym("err"), al_tail(r2));
      } else {
        return al_cons(al_sym("err"), al_cat("Module error: module '", mod_name, "' not found in ", entry_dir, " or ", lib_dir));
      }
    } else {
      return al_cons(al_sym("err"), al_cat("Module error: module '", mod_name, "' not found in ", entry_dir));
    }
  }
}

/// Safely resolve a module under a trusted root via native sys-lstat, refusing symlinks at any ancestor or leaf and requiring a regular file.
// effects: (!fs-ro !try)
[[nodiscard]] XacTagged<AlVal> xac_probe_mod_in_root(std::string root, XacStrlist segs) {
  return xac_probe_prepped_root(xac_prep_mod_root(root), segs);
}

/// Locate an imported module file by probing the entry directory first and optional --lib-dir second.
// effects: (!fs-ro !try)
[[nodiscard]] XacTagged<std::string> xac_find_mod_file(std::string mod_name, std::string entry_dir, AlVal lib_dir) {
  return xac_find_mod_file_prepped(
    mod_name,
    xac_prep_mod_root(entry_dir),
    xac_prep_mod_root(lib_dir),
    entry_dir,
    lib_dir
  );
}

/// Format a non-symbol (import ...) argument for security error reporting.
[[nodiscard]] std::string xac_format_bad_mod_arg(AlVal arg) {
  if (al_is_str(arg)) {
    return al_narrow<std::string>(arg);
  } else if (al_is_null(arg)) {
    return "nil";
  } else if (al_eq(arg, true)) {
    return "t";
  } else if (al_is_sym(arg)) {
    return al_str(arg);
  } else {
    return al_format_sexp(arg);
  }
}

/// Validate one (import <sym>) form against module naming rules and self-import cycles, deduplicating seen imports.
[[nodiscard]] XacResult<AlVal> xac_check_import_form(std::pair<AlVal, AlVal> form, AlVal cur_mod, XacStrset seen_imps, XacStrlist imps_rev) {
  if (!al_is_pair(al_tail(form))) {
    return al_cons(nullptr, "Security error: invalid module name: ");
  } else {
    const auto arg = al_head(al_tail(form));
    if (!al_is_sym(arg)) {
      return al_cons(nullptr, al_cat("Security error: invalid module name: ", xac_format_bad_mod_arg(arg)));
    } else {
      const auto nm = al_str(arg);
      if (!xac_valid_mod_name_p(nm)) {
        return al_cons(nullptr, al_cat("Security error: invalid module name: ", nm));
      } else if ((!al_is_null(cur_mod)) && al_equal(nm, cur_mod)) {
        return al_cons(nullptr, al_cat("Module error: circular import detected: ", cur_mod, " -> ", cur_mod));
      } else if (al_has(seen_imps, nm)) {
        return al_cons(true, al_cons(seen_imps, imps_rev));
      } else {
        return al_cons(true, al_cons(al_put(seen_imps, nm, true), al_cons(nm, imps_rev)));
      }
    }
  }
}

/// Scan direct child forms inside a (module ...) block to collect and validate its (import ...) declarations.
[[nodiscard]] XacResult<AlVal> xac_scan_mod_children(AlVal forms, AlVal cur_mod, XacStrset seen_imps, XacStrlist imps_rev) {
  if (!al_is_pair(forms)) {
    return al_cons(true, al_cons(seen_imps, imps_rev));
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_eq(al_head(f), al_sym("import"))) {
      return xac_let_ok(
        (ir(xac_check_import_form(f, cur_mod, seen_imps, imps_rev)))(),
        xac_scan_mod_children(al_tail(forms), cur_mod, al_head(ir), al_tail(ir))
      );
    } else {
      return xac_scan_mod_children(al_tail(forms), cur_mod, seen_imps, imps_rev);
    }
  }
}

/// Walk top-level forms of a file to collect inline (module ...) names and deduplicated (import ...) dependencies.
[[nodiscard]] XacResult<AlVal> xac_scan_ast_mods_loop(AlVal forms, XacStrset inlines, XacStrset seen_imps, XacStrlist imps_rev) {
  if (!al_is_pair(forms)) {
    return al_cons(true, std::vector<AlVal>{inlines, al_reverse(imps_rev)});
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_eq(al_head(f), al_sym("module"))) {
      const auto mname = al_if((al_is_pair(al_tail(f)) && al_is_sym(al_head(al_tail(f)))), [&]() { return al_str(al_head(al_tail(f))); }, [&]() { return nullptr; });
      const auto in2 = al_if((!al_is_null(mname)), [&]() { return al_put(inlines, mname, true); }, [&]() { return inlines; });
      return xac_let_ok(
        (cr(al_if(al_is_pair(al_tail(f)), [&]() { return xac_scan_mod_children(al_tail(al_tail(f)), mname, seen_imps, imps_rev); }, [&]() { return al_cons(true, al_cons(seen_imps, imps_rev)); })))(),
        xac_scan_ast_mods_loop(al_tail(forms), in2, al_head(cr), al_tail(cr))
      );
    } else if (al_is_pair(f) && al_eq(al_head(f), al_sym("import"))) {
      return xac_let_ok(
        (ir(xac_check_import_form(f, nullptr, seen_imps, imps_rev)))(),
        xac_scan_ast_mods_loop(al_tail(forms), inlines, al_head(ir), al_tail(ir))
      );
    } else {
      return xac_scan_ast_mods_loop(al_tail(forms), inlines, seen_imps, imps_rev);
    }
  }
}

/// Scan a parsed file's top-level forms for inline module declarations and imported module names.
[[nodiscard]] XacResult<AlVal> xac_scan_ast_mods_imports(AlVal forms) {
  return xac_scan_ast_mods_loop(forms, AlMap{}, AlMap{}, nullptr);
}

/// Filter out inline-defined modules from an import list, retaining only external file dependencies.
[[nodiscard]] XacStrlist xac_filter_ext_imports_loop(XacStrlist imps, XacStrset inlines, XacStrlist acc) {
  if (al_is_null(imps)) {
    return al_reverse(acc);
  } else {
    const auto m = al_head(imps);
    if (al_has(inlines, m)) {
      return xac_filter_ext_imports_loop(al_tail(imps), inlines, acc);
    } else {
      return xac_filter_ext_imports_loop(al_tail(imps), inlines, al_cons(m, acc));
    }
  }
}

/// Format a circular (import ...) chain from the active DFS stack for module error diagnostics.
[[nodiscard]] std::string xac_format_cycle_loop(XacStrlist active, std::string target, XacStrlist acc) {
  if (al_is_null(active)) {
    return al_string_join(al_cons(target, acc), " -> ");
  } else {
    const auto m = al_head(active);
    if (al_equal(m, target)) {
      return al_string_join(al_cons(m, acc), " -> ");
    } else {
      return xac_format_cycle_loop(al_tail(active), target, al_cons(m, acc));
    }
  }
}

/// Push pending ('visit mod depth) frames onto the explicit iterative DFS stack.
[[nodiscard]] std::vector<AlVal> xac_push_visit_frames(XacStrlist imps, int64_t depth, std::vector<AlVal> stack) {
  if (al_is_null(imps)) {
    return stack;
  } else {
    return xac_push_visit_frames(
      al_tail(imps),
      depth,
      al_cons(al_list(al_sym("visit"), al_head(imps), depth), stack)
    );
  }
}

/// Return true when `--mod-cache` is not disabled by global or script cache bypass env vars in `eb`.
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] bool xac_mc_enabled_buf_p(AlVal eb) {
  return ((!(al_equal(xac_env_in_buf(eb, "NO_CACHE"), "1"))) &&
    (!(al_equal(xac_env_in_buf(eb, "ALIEN_NO_MOD_CACHE"), "1"))) &&
    (!(al_equal(xac_env_in_buf(eb, "ALIEN_NO_DERIVED_CACHE"), "1"))) &&
    (!(al_equal(xac_env_in_buf(eb, "ALIEN_SCRIPT_NO_CACHE"), "1"))));
}

/// Return true when `--mod-cache` is not disabled by global or script cache bypass env vars.
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] bool xac_mc_enabled_p() {
  return xac_mc_enabled_buf_p(xac_read_proc_env());
}

/// Build private user-owned candidate roots for bare `--mod-cache` (never falling back to world-shared `/tmp`).
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] std::vector<AlVal> xac_mc_default_roots() {
  const auto direct = xac_macro_cache_env("ALIEN_MOD_CACHE");
  if (al_truthy(direct)) {
    if (al_truthy(xac_abs_path_p(direct))) {
      return std::vector<AlVal>{al_cons(direct, nullptr)};
    } else {
      return {};
    }
  } else {
    const auto derived = xac_macro_cache_env("ALIEN_DERIVED_CACHE");
    if (al_truthy(derived)) {
      if (al_truthy(xac_abs_path_p(derived))) {
        return std::vector<AlVal>{al_cons(xac_path_join(derived, "modcache"), true)};
      } else {
        return {};
      }
    } else {
      const auto xdg = xac_macro_cache_env("XDG_CACHE_HOME");
      if (al_truthy(xac_abs_path_p(xdg))) {
        return std::vector<AlVal>{al_cons(xac_path_join(xdg, "alien-modcache"), nullptr)};
      } else {
        const auto home = xac_macro_cache_env("HOME");
        const auto rt = xac_macro_cache_env("XDG_RUNTIME_DIR");
        const auto c2 = al_if(al_truthy(xac_abs_path_p(rt)), [&]() { return al_list(al_cons(xac_path_join(rt, "alien-modcache"), nullptr)); }, [&]() { return nullptr; });
        if (al_truthy(xac_abs_path_p(home))) {
          return al_cons(al_cons(xac_path_join(home, ".cache/alien-modcache"), true), al_cons(al_cons(xac_path_join(home, ".alien-modcache"), nullptr), c2));
        } else {
          return c2;
        }
      }
    }
  }
}

/// Filter out `.` segments while rejecting `..` segments; returns `(cons t segs)` or `(cons nil nil)`.
// local
[[nodiscard]] std::pair<bool, AlVal> xac_mc_clean_segs(XacStrlist segs, XacStrlist acc) {
  if (al_is_null(segs)) {
    return std::pair<bool, AlVal>{true, al_reverse(acc)};
  } else if (al_equal(al_head(segs), ".")) {
    return xac_mc_clean_segs(al_tail(segs), acc);
  } else if (al_equal(al_head(segs), "..")) {
    return std::pair<bool, AlVal>{nullptr, nullptr};
  } else {
    return xac_mc_clean_segs(al_tail(segs), al_cons(al_head(segs), acc));
  }
}

/// Normalize an explicit `--mod-cache` directory to a clean absolute path (resolving relative paths against CWD).
// local
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xac_mc_norm_abs(std::string raw) {
  if ((al_len(raw) == int64_t{0}) || al_truthy(xac_has_bad_path_ctrl_p(raw))) {
    return nullptr;
  } else {
    const auto abs = [&]() -> AlVal {
      if (al_truthy(xac_abs_path_p(raw))) {
        return raw;
      } else {
        const auto cr = al_try([=]() -> AlVal {
          return sys_getcwd();
        });
        if (al_eq(al_at_c<0>(cr), al_sym("ok")) &&
          al_is_str(al_at_c<1>(cr)) &&
          al_truthy(xac_abs_path_p(al_at_c<1>(cr)))) {
          return xac_path_join(al_at_c<1>(cr), raw);
        } else {
          return nullptr;
        }
      }
    }();
    const auto segs = al_if(al_is_str(abs), [&]() { return xac_split_path_segs(abs); }, [&]() { return nullptr; });
    const auto cln = al_if(al_is_pair(segs), [&]() { return xac_mc_clean_segs(segs, nullptr); }, [&]() { return al_cons(nullptr, nullptr); });
    if (al_truthy(al_head(cln)) && al_is_pair(al_tail(cln))) {
      return al_cons(al_cat("/", al_string_join(al_tail(cln), "/")), al_tail(cln));
    } else {
      return nullptr;
    }
  }
}

/// Resolve and strictly validate the `--mod-cache` directory via mode-0700 non-symlink DAC checks using one env read.
/// Returns `('ok . abs-dir)`, `('off . nil)` when disabled/unavailable, or `('err . msg)` on unsafe explicit `--mod-cache`.
// effects: (!fs !exec !try)
[[nodiscard]] XacTagged<AlVal> xac_mc_resolve_dir_checked(XacOpts opts) {
  const auto opt_v = al_get(opts, "mod-cache");
  const auto eb = xac_read_proc_env();
  if (!al_is_str(opt_v)) {
    const auto env_v = xac_env_in_buf(eb, "ALIEN_MOD_CACHE");
    if (al_is_null(env_v) ||
      (al_len(env_v) == int64_t{0}) ||
      (!al_truthy(xac_abs_path_p(env_v))) ||
      (!xac_mc_enabled_buf_p(eb))) {
      return al_cons(al_sym("off"), nullptr);
    } else {
      const auto ready = al_if(xac_macro_cache_dac_p(), [&]() { return xac_macro_try_roots(std::vector<AlVal>{al_cons(env_v, nullptr)}); }, [&]() { return nullptr; });
      if (al_is_str(ready)) {
        return al_cons(al_sym("ok"), ready);
      } else {
        return al_cons(al_sym("off"), nullptr);
      }
    }
  } else if (!xac_mc_enabled_buf_p(eb)) {
    return al_cons(al_sym("off"), nullptr);
  } else if (al_len(opt_v) > int64_t{0}) {
    if (!(al_truthy(al_head(xac_mc_clean_segs(xac_split_path_segs(opt_v), nullptr))))) {
      return al_cons(al_sym("err"), al_cat("unsafe --mod-cache directory: ", opt_v, " (--mod-cache path must not contain '..')"));
    } else {
      const auto norm = al_if(xac_macro_cache_dac_p(), [&]() { return xac_mc_norm_abs(opt_v); }, [&]() { return nullptr; });
      if (al_is_null(norm)) {
        return al_cons(al_sym("err"), al_cat("unsafe --mod-cache directory: ", opt_v, " (must be a private mode-0700 non-symlink directory)"));
      } else {
        const auto ready = xac_macro_ensure_dir(al_head(norm), al_tail(norm), false);
        if (al_is_str(ready)) {
          return al_cons(al_sym("ok"), ready);
        } else {
          return al_cons(al_sym("err"), al_cat("unsafe --mod-cache directory: ", opt_v, " (must be a private mode-0700 non-symlink directory)"));
        }
      }
    }
  } else {
    const auto ready = al_if(xac_macro_cache_dac_p(), [&]() { return xac_macro_try_roots(xac_mc_default_roots()); }, [&]() { return nullptr; });
    if (al_is_str(ready)) {
      return al_cons(al_sym("ok"), ready);
    } else {
      return al_cons(al_sym("off"), nullptr);
    }
  }
}

/// Compute verified SHA-256 fingerprints for both compiler and CLI self-exe in ONE batched `/usr/bin/stat` call.
/// Returns `(vec comp-rec self-fp)` where `comp-rec` is `#(comp-real comp-st comp-fp)` or nil.
// effects: (!fs !exec !try)
[[nodiscard]] std::vector<AlVal> xac_mc_dual_fps(std::string mc_dir, AlVal compiler) {
  const auto cpath = al_if((al_is_str(compiler) && (al_len(compiler) > int64_t{0})), [&]() { return xac_realpath(compiler); }, [&]() { return nullptr; });
  const auto spath = xac_mc_self_exe_path(nullptr);
  const auto cst = al_if(al_is_str(cpath), [&]() { return xac_try_stat(cpath); }, [&]() { return nullptr; });
  const auto sst = al_if(al_is_str(spath), [&]() { return xac_try_stat(spath); }, [&]() { return nullptr; });
  const auto c_big = al_and(xac_stat_regular_p(cst), [&]() -> AlVal { return (al_head(cst) > int64_t{262144}); });
  const auto s_big = al_and(xac_stat_regular_p(sst), [&]() -> AlVal { return (al_head(sst) > int64_t{262144}); });
  const auto fps = [&]() -> AlVal {
    if (al_truthy(c_big) && al_truthy(s_big)) {
      return xac_macro_stat_fps(al_list(cpath, spath));
    } else if (al_truthy(c_big)) {
      return xac_macro_stat_fps(al_list(cpath));
    } else if (al_truthy(s_big)) {
      return xac_macro_stat_fps(al_list(spath));
    } else {
      return nullptr;
    }
  }();
  const auto csfp = al_if((al_truthy(c_big) && al_is_pair(fps)), [&]() { return al_head(fps); }, [&]() { return nullptr; });
  const auto ssfp = [&]() -> AlVal {
    if (al_truthy(c_big) && al_truthy(s_big) && al_is_pair(fps) && al_is_pair(al_tail(fps))) {
      return al_head(al_tail(fps));
    } else if ((!al_truthy(c_big)) && al_truthy(s_big) && al_is_pair(fps)) {
      return al_head(fps);
    } else {
      return nullptr;
    }
  }();
  const auto cdig = al_if(al_truthy(xac_stat_regular_p(cst)), [&]() { return xac_macro_compiler_digest_fp(mc_dir, cpath, al_head(cst), csfp); }, [&]() { return nullptr; });
  const auto sdig = al_if(al_truthy(xac_stat_regular_p(sst)), [&]() { return xac_macro_compiler_digest_fp(mc_dir, spath, al_head(sst), ssfp); }, [&]() { return nullptr; });
  const auto crec = al_if((al_is_str(cdig) && (al_len(cdig) == int64_t{64}) && al_equal(cst, xac_try_stat(cpath))), [&]() { return std::vector<AlVal>{cpath, cst, cdig}; }, [&]() { return nullptr; });
  const auto sfp = al_if((al_is_str(sdig) && (al_len(sdig) == int64_t{64}) && al_equal(sst, xac_try_stat(spath))), [&]() { return sdig; }, [&]() { return nullptr; });
  return std::vector<AlVal>{crec, sfp};
}

/// Compute a verified compiler binary SHA-256 fingerprint cached inside `mc-dir`, failing closed (nil) on any error.
// effects: (!fs !exec !try)
[[nodiscard]] AlVal xac_mc_comp_fp(std::string mc_dir, AlVal compiler) {
  if (!(al_is_str(compiler) && (al_len(compiler) > int64_t{0}))) {
    return nullptr;
  } else {
    const auto path = xac_realpath(compiler);
    const auto st = al_if(al_is_str(path), [&]() { return xac_try_stat(path); }, [&]() { return nullptr; });
    const auto dig = al_if(al_truthy(xac_stat_regular_p(st)), [&]() { return xac_macro_compiler_digest(mc_dir, path, al_head(st)); }, [&]() { return nullptr; });
    if (al_is_str(dig) && (al_len(dig) == int64_t{64}) && al_equal(st, xac_try_stat(path))) {
      return dig;
    } else {
      return nullptr;
    }
  }
}

/// Resolve the running CLI binary path via `/proc/self/exe` (zero `!io`, Linux) or `argv0` fallback (macOS).
// local
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xac_mc_self_exe_path(AlVal argv0) {
  const auto out = sys_readlink("/proc/self/exe");
  if (al_is_str(out) && (al_len(out) > int64_t{1}) && al_truthy(xac_abs_path_p(out))) {
    return out;
  } else if (al_is_str(argv0) && (al_len(argv0) > int64_t{0})) {
    return xac_realpath(argv0);
  } else {
    return nullptr;
  }
}

/// Compute the verified SHA-256 fingerprint of the running `alien` CLI driver binary, failing closed (nil) on error.
// effects: (!fs !exec !try)
[[nodiscard]] AlVal xac_mc_self_fp(std::string mc_dir) {
  return xac_mc_comp_fp(mc_dir, xac_mc_self_exe_path(nullptr));
}

/// Build a Layer-1 `--mod-cache` metadata context keyed on the CLI self-exe digest, propagating unsafe explicit dir errors.
// local
// effects: (!fs !exec !try)
[[nodiscard]] XacTagged<AlVal> xac_mc_meta_context(XacOpts opts) {
  const auto dr = xac_mc_resolve_dir_checked(opts);
  if (al_eq(al_head(dr), al_sym("err"))) {
    return dr;
  } else if (!(al_eq(al_head(dr), al_sym("ok")))) {
    return al_cons(al_sym("off"), nullptr);
  } else {
    const auto dir = al_tail(dr);
    const auto sfp = xac_mc_self_fp(dir);
    if (al_is_str(sfp)) {
      return al_cons(al_sym("ok"), al_cons(dir, sfp));
    } else {
      return al_cons(al_sym("off"), nullptr);
    }
  }
}

/// Collect `--mod-cache` artifact filenames (`.mc1`, `.mc2`, `.mc3`) for bounded pruning.
// local
[[nodiscard]] XacStrlist xac_mc_prune_files(XacStrlist names, XacStrlist acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    const auto nm = al_head(names);
    const auto n = al_len(nm);
    const auto ok = al_or(
      al_and(
        (n == int64_t{72}),
        [&]() -> AlVal {
          return al_and(
            xac_starts_with_p(nm, "mod_"),
            [&]() -> AlVal {
              return al_and(
                xac_str_ends_with_p(nm, ".mc1"),
                [&]() -> AlVal {
                  return xac_macro_hex64_loop(al_sub(nm, int64_t{4}, int64_t{68}), int64_t{0});
                }
              );
            }
          );
        }
      ),
      [&]() -> AlVal {
        return al_or(
          al_and(
            (n == int64_t{71}),
            [&]() -> AlVal {
              return al_and(
                xac_starts_with_p(nm, "pf_"),
                [&]() -> AlVal {
                  return al_and(
                    xac_str_ends_with_p(nm, ".mc2"),
                    [&]() -> AlVal {
                      return xac_macro_hex64_loop(al_sub(nm, int64_t{3}, int64_t{67}), int64_t{0});
                    }
                  );
                }
              );
            }
          ),
          [&]() -> AlVal {
            return al_and(
              (n == int64_t{72}),
              [&]() -> AlVal {
                return al_and(
                  xac_starts_with_p(nm, "art_"),
                  [&]() -> AlVal {
                    return al_and(
                      xac_str_ends_with_p(nm, ".mc3"),
                      [&]() -> AlVal {
                        return xac_macro_hex64_loop(al_sub(nm, int64_t{4}, int64_t{68}), int64_t{0});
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
    return xac_mc_prune_files(
      al_tail(names),
      al_if(al_truthy(ok), [&]() { return al_cons(nm, acc); }, [&]() { return acc; })
    );
  }
}

/// Unlink excess `--mod-cache` files beyond the per-directory cap, never removing `keep`.
// local
// effects: !fs
[[nodiscard]] AlVal xac_mc_prune_loop(std::string dir, XacStrlist files, std::string keep, int64_t excess) {
  if (al_is_null(files) || (excess <= int64_t{0})) {
    return nullptr;
  } else {
    const auto p = xac_path_join(dir, al_head(files));
    const auto rm = [&]() -> AlVal {
      if (al_equal(p, keep)) {
        return int64_t{0};
      } else if (al_truthy(al_sys_unlink(p))) {
        return int64_t{1};
      } else {
        return int64_t{0};
      }
    }();
    return xac_mc_prune_loop(dir, al_tail(files), keep, al_fx_sub(excess, rm));
  }
}

/// Best-effort bounded pruning of `--mod-cache` entries (cap 1024 entries) after publication.
// effects: (!fs !try)
[[nodiscard]] AlVal xac_mc_prune_dir(std::string dir, std::string keep) {
  (void)(al_try([=]() -> AlVal {
    const auto names = sys_readdir(dir);
    const auto files = xac_mc_prune_files(names, nullptr);
    const auto n = al_len(files);
    if (n > int64_t{1024}) {
      return xac_mc_prune_loop(dir, files, keep, al_fx_sub(n, int64_t{1024}));
    } else {
      return nullptr;
    }
  }));
  return nullptr;
}

/// Verify that every element of `xs` is a string.
// local
[[nodiscard]] bool xac_mc_str_list_p(AlVal xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs) && al_is_str(al_head(xs))) {
    return xac_mc_str_list_p(al_tail(xs));
  } else {
    return false;
  }
}

/// Convert a list of strings into a `xac-StrSet` map.
// local
[[nodiscard]] XacStrset xac_mc_strs_to_set(XacStrlist xs, XacStrset acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xac_mc_strs_to_set(al_tail(xs), al_put(acc, al_head(xs), true));
  }
}

/// Read and verify a private mode-0600 `ALNMC1` per-module metadata entry bound to `key`; returns vec or nil.
// local
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xac_mc_read_meta(std::string path, std::string key) {
  const auto st = xac_try_lstat(path);
  if (!(al_truthy(st) &&
    (al_nth(int64_t{2}, st) == int64_t{33152}) &&
    (al_head(st) <= int64_t{4194304}))) {
    return nullptr;
  } else {
    const auto r = al_try([=]() -> AlVal {
      return al_read_file(path);
    });
    if (!(al_eq(al_at_c<0>(r), al_sym("ok")) && al_is_str(al_at_c<1>(r)))) {
      return nullptr;
    } else {
      const auto raw = al_at_c<1>(r);
      const auto n = al_len(raw);
      if ((n < int64_t{74}) ||
        (!(al_equal(al_sub(raw, int64_t{0}, int64_t{7}), "ALNMC1\n"))) ||
        (!(al_at(raw, int64_t{71}) == int64_t{10}))) {
        return nullptr;
      } else {
        const auto csum = al_sub(raw, int64_t{7}, int64_t{71});
        const auto payload = al_sub(raw, int64_t{72}, n);
        const auto want = xac_macro_digest(al_cat("ALNMC1-SUM\n", key, "\n", payload));
        if (!(al_equal(want, csum))) {
          return nullptr;
        } else {
          const auto pr = al_try_parse_lisp(payload);
          if (!(al_eq(al_at_c<0>(pr), al_sym("ok")) &&
            al_is_pair(al_at_c<1>(pr)) &&
            al_is_null(al_tail(al_at_c<1>(pr))))) {
            return nullptr;
          } else {
            const auto rec = al_head(al_at_c<1>(pr));
            if (al_is_pair(rec) &&
              al_is_pair(al_tail(rec)) &&
              al_is_pair(al_tail(al_tail(rec))) &&
              al_is_null(al_tail(al_tail(al_tail(rec)))) &&
              xac_mc_str_list_p(al_head(rec)) &&
              xac_mc_str_list_p(al_head(al_tail(rec)))) {
              return std::vector<AlVal>{
                xac_mc_strs_to_set(al_head(rec), AlMap{}),
                al_head(al_tail(rec)),
                (!(al_is_null(al_nth(int64_t{2}, rec)))),
              };
            } else {
              return nullptr;
            }
          }
        }
      }
    }
  }
}

/// Atomically write a key-bound mode-0600 `ALNMC1` metadata entry via random UUID temp + `sys-rename` + pruning.
// local
// effects: (!fs !try)
[[nodiscard]] AlVal xac_mc_write_meta(std::string dir, std::string path, std::string key, XacStrset inlines, XacStrlist imps, bool single_p) {
  const auto id = xac_read_proc_uuid();
  if (al_is_null(id)) {
    return nullptr;
  } else {
    const auto payload = al_format_sexp(al_list(
      al_map_keys(inlines),
      imps,
      al_if(single_p, [&]() { return true; }, [&]() { return nullptr; })
    ));
    const auto csum = xac_macro_digest(al_cat("ALNMC1-SUM\n", key, "\n", payload));
    const auto body = al_cat("ALNMC1\n", csum, "\n", payload);
    const auto tmp = xac_path_join(dir, al_cat(".tmp.", id, ".mc1"));
    const auto wr = al_try([=]() -> AlVal {
      return al_and(
        bytes_write_file(body, tmp, int64_t{384}),
        [&]() -> AlVal {
          return sys_rename(tmp, path);
        }
      );
    });
    if (al_eq(al_at_c<0>(wr), al_sym("ok")) && al_truthy(al_at_c<1>(wr))) {
      return xac_mc_prune_dir(dir, path);
    } else {
      (void)(al_try([=]() -> AlVal {
        return al_sys_unlink(tmp);
      }));
      return nullptr;
    }
  }
}

/// Scan imports for one file, serving from `--mod-cache` when `mc-ctx` is active and valid.
// local
// effects: (!fs !try)
[[nodiscard]] XacResult<AlVal> xac_mc_scan_file_imports(AlVal mc_ctx, std::string path, std::string txt) {
  if (al_is_null(mc_ctx)) {
    return xac_scan_file_imports(path, txt);
  } else {
    const auto key = xac_macro_digest(al_cat("ALNMC1-META\n", al_tail(mc_ctx), "\n", al_str(al_len(txt)), "\n", txt));
    const auto cpath = xac_path_join(al_head(mc_ctx), al_cat("mod_", key, ".mc1"));
    const auto hit = xac_mc_read_meta(cpath, key);
    if (!al_is_null(hit)) {
      return al_cons(true, hit);
    } else {
      const auto res = xac_scan_file_imports(path, txt);
      if (al_truthy(al_head(res))) {
        const auto info = al_tail(res);
        (void)(xac_mc_write_meta(
          al_head(mc_ctx),
          cpath,
          key,
          al_at_c<0>(info),
          al_at_c<1>(info),
          al_truthy(al_at_c<2>(info))
        ));
        return res;
      } else {
        return res;
      }
    }
  }
}

/// Scan an Alien source file for inline module names, external imports, and single-module flag using the zero-AST fast scanner,
/// falling back to full `xac-parse-lisp` on malformed syntax, nested modules, or `|...|` heads.
[[nodiscard]] XacResult<AlVal> xac_scan_file_imports(std::string path, std::string txt) {
  const auto fr = xac_fast_scan_imports(txt);
  if (al_eq(al_at_c<0>(fr), al_sym("ok"))) {
    return al_cons(true, std::vector<AlVal>{al_at_c<1>(fr), al_at_c<2>(fr), al_at_c<3>(fr), nullptr});
  } else if (al_eq(al_at_c<0>(fr), al_sym("err"))) {
    return al_cons(nullptr, al_at_c<1>(fr));
  } else {
    return xac_let_ok_with(
      e(al_cons(nullptr, al_cat("parse error in ", path, ": ", e))),
      forms(xac_parse_lisp(txt))(),
      xac_let_ok(
        info(xac_scan_ast_mods_imports(forms))(),
        al_cons(true, std::vector<AlVal>{
          al_at_c<0>(info),
          al_at_c<1>(info),
          (al_is_pair(forms) &&
            al_is_null(al_tail(forms)) &&
            al_is_pair(al_head(forms)) &&
            al_eq(al_head(al_head(forms)), al_sym("module"))),
          forms,
        })
      )
    );
  }
}

/// Resolve dependencies in topological order using pre-validated search roots, retaining parsed forms for Tier 1.
// local
// effects: (!fs !exec !try)
[[nodiscard]] XacResult<AlVal> xac_resolve_dfs_prepped(std::vector<AlVal> stack, XacStrset visiting, XacStrlist active, XacStrset visited, int64_t cnt, std::vector<AlVal> ordered_rev, std::string entry_dir, AlVal lib_dir, XacTagged<AlVal> entry_r, XacTagged<AlVal> lib_r, AlVal mc_ctx) {
  if (al_list_empty(stack)) {
    return al_cons(true, al_reverse(ordered_rev));
  } else {
    const auto fr = al_head(stack);
    const auto rem = al_tail(stack);
    const auto tag = al_head(fr);
    const auto mname = al_nth(int64_t{1}, fr);
    if (al_eq(tag, al_sym("finish"))) {
      return xac_resolve_dfs_prepped(
        rem,
        al_del(visiting, mname),
        al_tail(active),
        al_put(visited, mname, true),
        cnt,
        al_cons(al_nth(int64_t{2}, fr), ordered_rev),
        entry_dir,
        lib_dir,
        entry_r,
        lib_r,
        mc_ctx
      );
    } else {
      const auto depth = al_nth(int64_t{2}, fr);
      if (al_has(visited, mname)) {
        return xac_resolve_dfs_prepped(
          rem,
          visiting,
          active,
          visited,
          cnt,
          ordered_rev,
          entry_dir,
          lib_dir,
          entry_r,
          lib_r,
          mc_ctx
        );
      } else if (al_has(visiting, mname)) {
        return al_cons(nullptr, al_cat("Module error: circular import detected: ", xac_format_cycle_loop(active, mname, al_list(mname))));
      } else if (depth > int64_t{64}) {
        return al_cons(nullptr, "Module error: import recursion depth exceeds limit (64)");
      } else if (cnt >= int64_t{256}) {
        return al_cons(nullptr, "Module error: resolved module count exceeds limit (256)");
      } else {
        return xac_let_err_with(
          e(al_cons(nullptr, e)),
          (mpath(xac_find_mod_file_prepped(mname, entry_r, lib_r, entry_dir, lib_dir)))(),
          xac_let_ok_with(
            e(al_cons(nullptr, al_cat("Module error: ", e))),
            mtxt(xac_try_read_file(mpath))(),
            xac_let_ok(
              (info(xac_mc_scan_file_imports(mc_ctx, mpath, mtxt)))(),
              [&]() -> AlVal {
                const auto inlines = al_at_c<0>(info);
                const auto imps = al_at_c<1>(info);
                if (!(al_has(inlines, mname))) {
                  return al_cons(nullptr, al_cat("Module error: file ", mpath, " must declare (module ", mname, " ...)"));
                } else if (al_truthy(xac_str_list_contains_p(imps, mname))) {
                  return al_cons(nullptr, al_cat("Module error: circular import detected: ", mname, " -> ", mname));
                } else {
                  const auto ext_imps = xac_filter_ext_imports_loop(imps, inlines, nullptr);
                  const auto part = std::vector<AlVal>{
                    al_cons(mpath, mtxt),
                    mname,
                    ext_imps,
                    al_at_c<2>(info),
                    al_vec_get_or(info, int64_t{3}, nullptr),
                  };
                  const auto st1 = al_cons(al_list(al_sym("finish"), mname, part), rem);
                  const auto st2 = xac_push_visit_frames(al_reverse(ext_imps), al_fx_add(depth, int64_t{1}), st1);
                  return xac_resolve_dfs_prepped(
                    st2,
                    al_put(visiting, mname, true),
                    al_cons(mname, active),
                    visited,
                    al_fx_add(cnt, int64_t{1}),
                    ordered_rev,
                    entry_dir,
                    lib_dir,
                    entry_r,
                    lib_r,
                    mc_ctx
                  );
                }
              }()
            )
          )
        );
      }
    }
  }
}

/// Resolve dependencies in topological order, retaining each file's name, imports and single-module flag for Tier 1.
// effects: (!fs !exec !try)
[[nodiscard]] XacResult<AlVal> xac_resolve_dfs_loop(std::vector<AlVal> stack, XacStrset visiting, XacStrlist active, XacStrset visited, int64_t cnt, std::vector<AlVal> ordered_rev, std::string entry_dir, AlVal lib_dir, AlVal mc_ctx) {
  return xac_resolve_dfs_prepped(
    stack,
    visiting,
    active,
    visited,
    cnt,
    ordered_rev,
    entry_dir,
    lib_dir,
    xac_prep_mod_root(entry_dir),
    xac_prep_mod_root(lib_dir),
    mc_ctx
  );
}

/// Tail-recursively check whether output (with precomputed sys-stat tuple out-st) aliases any resolved module path.
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xac_module_output_alias_loop(auto output, auto out_st, auto modules) {
  if (al_is_null(modules)) {
    return nullptr;
  } else {
    return al_or(
      xac_output_alias_st_p(output, out_st, al_head(al_head(modules))),
      [&]() -> AlVal {
        return xac_module_output_alias_loop(output, out_st, al_tail(modules));
      }
    );
  }
}

/// Check whether a build output path aliases any resolved imported module file.
// effects: (!fs-ro !exec !try)
[[nodiscard]] bool xac_module_output_alias_p(AlVal output, std::vector<XacStrpair> modules) {
  if (al_is_null(output) || al_list_empty(modules)) {
    return false;
  } else {
    const auto out_st = xac_try_stat(output);
    if (al_is_null(out_st)) {
      return false;
    } else {
      return al_truthy(xac_module_output_alias_loop(output, out_st, modules));
    }
  }
}

/// Project resolved records back to source pairs for bundling and output-alias checks.
// local
[[nodiscard]] std::vector<XacStrpair> xac_dep_source_pairs(std::vector<AlVal> parts, std::vector<XacStrpair> acc) {
  if (al_list_empty(parts)) {
    return al_reverse(acc);
  } else {
    return xac_dep_source_pairs(al_tail(parts), al_cons(al_at_c<0>(al_head(parts)), acc));
  }
}

/// Resolve transitive imports with optional precomputed `--mod-cache` metadata context `pre-mc` (`'probe` to probe).
// local
// effects: (!fs !exec !try)
[[nodiscard]] XacTagged<AlVal> xac_resolve_entry_deps_info_mc(XacOpts opts, std::string entry_path, bool lib_ok, AlVal pre_mc) {
  const auto lib_err = al_if(lib_ok, [&]() { return nullptr; }, [&]() { return xac_validate_lib_dir(opts); });
  if (!al_is_null(lib_err)) {
    return al_cons(al_sym("err"), lib_err);
  } else {
    const auto mc_res = al_if(al_eq(pre_mc, al_sym("probe")), [&]() { return xac_mc_meta_context(opts); }, [&]() { return pre_mc; });
    if (al_eq(al_head(mc_res), al_sym("err"))) {
      return mc_res;
    } else {
      return xac_let_ok_with(
        e(al_cons(al_sym("err"), e)),
        src(xac_try_read_file(entry_path))(),
        [&]() -> AlVal {
          const auto mc_ctx = al_if(al_eq(al_head(mc_res), al_sym("ok")), [&]() { return al_tail(mc_res); }, [&]() { return nullptr; });
          if (!xac_src_may_have_import_code_p(src)) {
            return al_cons(al_sym("direct"), al_cons(entry_path, src));
          } else {
            return xac_let_ok_with(
              e(al_cons(al_sym("err"), e)),
              (info(xac_mc_scan_file_imports(mc_ctx, entry_path, src)))(),
              [&]() -> AlVal {
                const auto inlines = al_at_c<0>(info);
                const auto imps = al_at_c<1>(info);
                const auto ext_imps = xac_filter_ext_imports_loop(imps, inlines, nullptr);
                if (al_is_null(ext_imps)) {
                  return al_cons(al_sym("direct"), al_cons(entry_path, src));
                } else {
                  const auto entry_dir = xac_dirname(entry_path);
                  const auto lib_dir = al_get(opts, "lib-dir");
                  const auto entry_r = xac_prep_mod_root(entry_dir);
                  const auto lib_r = xac_prep_mod_root(lib_dir);
                  const auto init_st = xac_push_visit_frames(al_reverse(ext_imps), int64_t{1}, {});
                  return xac_let_ok_with(
                    e(al_cons(al_sym("err"), e)),
                    (mods(
                      xac_resolve_dfs_prepped(
                        init_st,
                        AlMap{},
                        nullptr,
                        AlMap{},
                        int64_t{0},
                        {},
                        entry_dir,
                        lib_dir,
                        entry_r,
                        lib_r,
                        mc_ctx
                      )
                    ))(),
                    [&]() -> AlVal {
                      const auto pairs = xac_dep_source_pairs(mods, {});
                      if (xac_module_output_alias_p(al_get(opts, "bin"), pairs) ||
                        xac_module_output_alias_p(al_get(opts, "out-obj"), pairs) ||
                        xac_module_output_alias_p(al_get(opts, "link-exe"), pairs) ||
                        xac_module_output_alias_p(al_get(opts, "link-shared"), pairs) ||
                        xac_module_output_alias_p(al_get(opts, "link-staticlib"), pairs) ||
                        xac_module_output_alias_p(al_get(opts, "emit-header"), pairs) ||
                        xac_module_output_alias_p(al_get(opts, "emit-modulemap"), pairs) ||
                        ((al_truthy(al_get(opts, "expand-macros")) ||
                            al_truthy(al_get(opts, "emit-air")) ||
                            al_truthy(al_get(opts, "emit-air-l"))) &&
                          xac_module_output_alias_p(al_get(opts, "lean-out"), pairs))) {
                        return al_cons(al_sym("err"), "output aliases an imported source");
                      } else {
                        return al_cons(al_sym("mods"), al_append(mods, al_list(
                          std::vector<AlVal>{
                            al_cons(entry_path, src),
                            nullptr,
                            nullptr,
                            nullptr,
                            al_vec_get_or(info, int64_t{3}, nullptr),
                          }
                        )));
                      }
                    }()
                  );
                }
              }()
            );
          }
        }()
      );
    }
  }
}

/// Resolve transitive imports and retain their metadata for macro expansion, with the entry record last.
// local
// effects: (!fs !exec !try)
[[nodiscard]] XacTagged<AlVal> xac_resolve_entry_deps_info(XacOpts opts, std::string entry_path, bool lib_ok) {
  return xac_resolve_entry_deps_info_mc(opts, entry_path, lib_ok, al_sym("probe"));
}

/// Return the original source pairs to callers that do not need Tier 1 dependency metadata.
// local
// effects: (!fs !exec !try)
[[nodiscard]] XacTagged<AlVal> xac_resolve_entry_deps_ex(XacOpts opts, std::string entry_path, bool lib_ok) {
  const auto r = xac_resolve_entry_deps_info(opts, entry_path, lib_ok);
  if (al_eq(al_head(r), al_sym("mods"))) {
    return al_cons(al_sym("mods"), xac_dep_source_pairs(al_tail(r), {}));
  } else {
    return r;
  }
}

/// Resolve transitive external imports for an entry file, guarding --lib-dir and output aliasing.
// effects: (!fs !exec !try)
[[nodiscard]] XacTagged<AlVal> xac_resolve_entry_deps(XacOpts opts, std::string entry_path) {
  return xac_resolve_entry_deps_ex(opts, entry_path, false);
}

/// Concatenate ordered (path . source) module pairs with trailing newlines into a single bundle string,
/// stripping any byte-0 `#!` shebang from each file (replacing with LF so line 2 cannot become a shebang).
[[nodiscard]] std::string xac_concat_pair_contents_loop(std::vector<XacStrpair> pairs, XacStrlist acc) {
  if (al_list_empty(pairs)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto raw = al_tail(al_head(pairs));
    const auto n = al_len(raw);
    const auto sb = xac_skip_shebang(raw, n);
    const auto txt = al_if((sb > int64_t{0}), [&]() { return al_cat("\n", al_sub(raw, sb, n)); }, [&]() { return raw; });
    const auto tn = al_len(txt);
    const auto acc1 = al_cons(txt, acc);
    const auto acc2 = al_if(((tn > int64_t{0}) && (al_at(txt, int64_t{-1}) == int64_t{10})), [&]() { return acc1; }, [&]() { return al_cons("\n", acc1); });
    return xac_concat_pair_contents_loop(al_tail(pairs), acc2);
  }
}

/// Check raw bundle parts so macro-free builds never resolve or hash a compiler for the cache.
// local
[[nodiscard]] bool xac_macro_pairs_p(std::vector<XacStrpair> pairs) {
  return ((!al_list_empty(pairs)) &&
    (xac_may_have_defmacro_p(al_tail(al_head(pairs))) || xac_macro_pairs_p(al_tail(pairs))));
}

/// Extract the lowercased declared name from a bare symbol or generic `(name ...)` header, or nil if invalid.
// local
[[nodiscard]] AlVal xac_macro_hdr_name(AlVal hdr) {
  const auto s = al_if(al_is_pair(hdr), [&]() { return al_head(hdr); }, [&]() { return hdr; });
  if (al_is_sym(s) && (!al_is_null(s))) {
    return al_string_downcase(al_str(s));
  } else {
    return nullptr;
  }
}

/// Record a lowercased ambient top-level name unless it is missing or collides with reserved `__mg_` gensyms.
// local
[[nodiscard]] AlVal xac_macro_add_name(AlVal nm, XacStrset names) {
  if (al_is_str(nm) &&
    (al_len(nm) > int64_t{0}) &&
    (!(al_truthy(xac_starts_with_p(nm, "__mg_"))))) {
    return al_put(names, nm, true);
  } else {
    return nullptr;
  }
}

/// Record conservative `<struct>-<sym>` and `<struct>-with-<sym>` names for every symbol in a struct's field specs.
// local
[[nodiscard]] AlVal xac_macro_add_struct_fields(std::string sname, std::vector<AlVal> stk, XacStrset names) {
  if (al_list_empty(stk)) {
    return names;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_null(x)) {
      return xac_macro_add_struct_fields(sname, rem, names);
    } else if (al_is_sym(x)) {
      const auto fn = al_string_downcase(al_str(x));
      const auto a = xac_macro_add_name(al_cat(sname, "-", fn), names);
      const auto b = al_if(al_truthy(a), [&]() { return xac_macro_add_name(al_cat(sname, "-with-", fn), a); }, [&]() { return nullptr; });
      if (al_truthy(b)) {
        return xac_macro_add_struct_fields(sname, rem, b);
      } else {
        return nullptr;
      }
    } else if (al_is_pair(x)) {
      return xac_macro_add_struct_fields(sname, al_cons(al_head(x), al_cons(al_tail(x), rem)), names);
    } else {
      return xac_macro_add_struct_fields(sname, rem, names);
    }
  }
}

/// Record `<variant>-<field>` accessor names for a top-level `data` variant's field list.
// local
[[nodiscard]] AlVal xac_macro_add_data_fields(std::string vname, AlVal fields, XacStrset names) {
  if (al_is_null(fields)) {
    return names;
  } else if (!al_is_pair(fields)) {
    return nullptr;
  } else {
    const auto fl = al_head(fields);
    const auto fs = al_if(al_is_pair(fl), [&]() { return al_head(fl); }, [&]() { return fl; });
    const auto n1 = al_if((al_is_sym(fs) && (!al_is_null(fs))), [&]() { return xac_macro_add_name(al_cat(vname, "-", al_string_downcase(al_str(fs))), names); }, [&]() { return names; });
    if (al_truthy(n1)) {
      return xac_macro_add_data_fields(vname, al_tail(fields), n1);
    } else {
      return nullptr;
    }
  }
}

/// Record constructor, predicate, field-accessor, and nullary variant names for every variant of a top-level `data` form.
// local
[[nodiscard]] AlVal xac_macro_add_data_vars_ex(AlVal vars, XacStrset names, XacStrset nulls) {
  if (al_is_null(vars)) {
    return al_cons(names, nulls);
  } else if (!al_is_pair(vars)) {
    return nullptr;
  } else {
    const auto v = al_head(vars);
    const auto vs = al_if(al_is_pair(v), [&]() { return al_head(v); }, [&]() { return v; });
    const auto vn = al_if((al_is_sym(vs) && (!al_is_null(vs))), [&]() { return al_string_downcase(al_str(vs)); }, [&]() { return nullptr; });
    const auto n1 = al_if(al_truthy(vn), [&]() { return xac_macro_add_name(vn, names); }, [&]() { return nullptr; });
    const auto n2 = al_if(al_truthy(n1), [&]() { return xac_macro_add_name(al_cat(vn, "-p"), n1); }, [&]() { return nullptr; });
    const auto n3 = al_if((al_truthy(n2) && al_is_pair(v)), [&]() { return xac_macro_add_data_fields(vn, al_tail(v), n2); }, [&]() { return n2; });
    const auto is_nullary = (al_is_sym(v) || (al_is_pair(v) && al_is_null(al_tail(v))));
    const auto nu1 = al_if((al_truthy(n3) && al_truthy(is_nullary) && al_truthy(vn)), [&]() { return al_put(nulls, vn, true); }, [&]() { return nulls; });
    if (al_truthy(n3)) {
      return xac_macro_add_data_vars_ex(al_tail(vars), n3, nu1);
    } else {
      return nullptr;
    }
  }
}

/// Record method names declared by a top-level `trait` form.
// local
[[nodiscard]] AlVal xac_macro_add_trait_methods(AlVal ms, XacStrset names) {
  if (al_is_null(ms)) {
    return names;
  } else if (!al_is_pair(ms)) {
    return nullptr;
  } else {
    const auto m = al_head(ms);
    const auto mn = al_if((al_is_pair(m) && al_is_sym(al_head(m)) && (!al_is_null(al_head(m)))), [&]() { return al_string_downcase(al_str(al_head(m))); }, [&]() { return nullptr; });
    const auto n1 = al_if(al_truthy(mn), [&]() { return xac_macro_add_name(mn, names); }, [&]() { return nullptr; });
    if (al_truthy(n1)) {
      return xac_macro_add_trait_methods(al_tail(ms), n1);
    } else {
      return nullptr;
    }
  }
}

/// Collect top-level `(vec all-names type-names nullary-variants)` outside `(module ...)` blocks; return nil on
/// top-level `defmacro`, `progn`, bare expressions, or malformed forms.
// local
[[nodiscard]] AlVal xac_macro_ambient_forms(AlVal forms, XacStrset names, XacStrset typs, XacStrset nulls) {
  if (al_is_null(forms)) {
    return std::vector<AlVal>{names, typs, nulls};
  } else if (!al_is_pair(forms)) {
    return nullptr;
  } else {
    const auto f = al_head(forms);
    if ((!al_is_pair(f)) ||
      (!al_is_sym(al_head(f))) ||
      al_is_null(al_head(f)) ||
      (xac_proper_list_len_loop(f, int64_t{0}) < int64_t{2})) {
      return nullptr;
    } else {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      const auto st = [&]() -> AlVal {
        if (al_equal(hn, "module") ||
          al_equal(hn, "import") ||
          al_equal(hn, "export") ||
          al_equal(hn, "impl") ||
          al_equal(hn, "export-c")) {
          return std::vector<AlVal>{names, typs, nulls};
        } else if (al_equal(hn, "def") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "defun-local") ||
          al_equal(hn, "defvar") ||
          al_equal(hn, "extern-c")) {
          const auto n1 = xac_macro_add_name(xac_macro_hdr_name(al_head(al_tail(f))), names);
          if (al_truthy(n1)) {
            return std::vector<AlVal>{n1, typs, nulls};
          } else {
            return nullptr;
          }
        } else if (al_equal(hn, "type")) {
          const auto tn = xac_macro_hdr_name(al_head(al_tail(f)));
          const auto n1 = al_if(al_truthy(tn), [&]() { return xac_macro_add_name(tn, names); }, [&]() { return nullptr; });
          if (al_truthy(n1)) {
            return std::vector<AlVal>{n1, al_put(typs, tn, true), nulls};
          } else {
            return nullptr;
          }
        } else if (al_equal(hn, "struct") || al_equal(hn, "defstruct")) {
          const auto sn = xac_macro_hdr_name(al_head(al_tail(f)));
          const auto a = al_if(al_truthy(sn), [&]() { return xac_macro_add_name(sn, names); }, [&]() { return nullptr; });
          const auto b = al_if(al_truthy(a), [&]() { return xac_macro_add_name(al_cat("make-", sn), a); }, [&]() { return nullptr; });
          const auto c = al_if(al_truthy(b), [&]() { return xac_macro_add_name(al_cat(sn, "-p"), b); }, [&]() { return nullptr; });
          const auto d = al_if(al_truthy(c), [&]() { return xac_macro_add_struct_fields(sn, al_tail(al_tail(f)), c); }, [&]() { return nullptr; });
          if (al_truthy(d)) {
            return std::vector<AlVal>{d, al_put(typs, sn, true), nulls};
          } else {
            return nullptr;
          }
        } else if (al_equal(hn, "data")) {
          const auto dn = xac_macro_hdr_name(al_head(al_tail(f)));
          const auto a = al_if(al_truthy(dn), [&]() { return xac_macro_add_name(dn, names); }, [&]() { return nullptr; });
          const auto b = al_if(al_truthy(a), [&]() { return xac_macro_add_name(al_cat(dn, "-p"), a); }, [&]() { return nullptr; });
          const auto pr = al_if(al_truthy(b), [&]() { return xac_macro_add_data_vars_ex(al_tail(al_tail(f)), b, nulls); }, [&]() { return nullptr; });
          if (al_truthy(pr)) {
            return std::vector<AlVal>{al_head(pr), al_put(typs, dn, true), al_tail(pr)};
          } else {
            return nullptr;
          }
        } else if (al_equal(hn, "trait")) {
          const auto tn = xac_macro_hdr_name(al_head(al_tail(f)));
          const auto a = al_if(al_truthy(tn), [&]() { return xac_macro_add_name(tn, names); }, [&]() { return nullptr; });
          const auto b = al_if(al_truthy(a), [&]() { return xac_macro_add_trait_methods(al_tail(al_tail(f)), a); }, [&]() { return nullptr; });
          if (al_truthy(b)) {
            return std::vector<AlVal>{b, typs, nulls};
          } else {
            return nullptr;
          }
        } else {
          return nullptr;
        }
      }();
      if (al_truthy(st)) {
        return xac_macro_ambient_forms(al_tail(forms), al_at_c<0>(st), al_at_c<1>(st), al_at_c<2>(st));
      } else {
        return nullptr;
      }
    }
  }
}

/// Scan all non-single-module bundle parts (entry file and multi-form files) for ambient top-level names;
/// return `(vec amb-all amb-types amb-nullaries)` or nil if any part is unparseable or holds a top-level macro/progn/expr.
// local
[[nodiscard]] AlVal xac_macro_ambient_scope(std::vector<AlVal> parts, XacStrset names, XacStrset typs, XacStrset nulls) {
  if (al_list_empty(parts)) {
    return std::vector<AlVal>{names, typs, nulls};
  } else {
    const auto part = al_head(parts);
    if (al_truthy(al_at_c<3>(part))) {
      return xac_macro_ambient_scope(al_tail(parts), names, typs, nulls);
    } else {
      const auto cached = al_vec_get_or(part, int64_t{4}, nullptr);
      const auto r = al_if((!al_is_null(cached)), [&]() { return al_cons(true, cached); }, [&]() { return xac_parse_lisp(al_tail(al_at_c<0>(part))); });
      if (al_truthy(al_head(r))) {
        const auto st = xac_macro_ambient_forms(al_tail(r), names, typs, nulls);
        if (al_truthy(st)) {
          return xac_macro_ambient_scope(al_tail(parts), al_at_c<0>(st), al_at_c<1>(st), al_at_c<2>(st));
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }
  }
}

/// Push vector elements onto an iterative AST worklist.
// local
[[nodiscard]] std::vector<AlVal> xac_macro_push_vec(AlVal v, int64_t i, int64_t n, std::vector<AlVal> stk) {
  if (i >= n) {
    return stk;
  } else {
    return xac_macro_push_vec(v, al_fx_add(i, int64_t{1}), n, al_cons(al_vec_ref(v, i), stk));
  }
}

/// Collect all lowercased symbol names appearing anywhere in an AST worklist.
// local
[[nodiscard]] XacStrlist xac_mac_all_syms(std::vector<AlVal> stk, XacStrlist out) {
  if (al_list_empty(stk)) {
    return out;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(x)) {
      return xac_mac_all_syms(rem, al_cons(al_string_downcase(al_str(x)), out));
    } else if (al_is_pair(x)) {
      return xac_mac_all_syms(al_cons(al_head(x), al_cons(al_tail(x), rem)), out);
    } else if (al_is_vec(x)) {
      return xac_mac_all_syms(xac_macro_push_vec(x, int64_t{0}, al_len(x), rem), out);
    } else {
      return xac_mac_all_syms(rem, out);
    }
  }
}

/// Add one parameter or binder name (ignoring `&rest`) into a lexical-shadowing set.
// local
[[nodiscard]] XacStrset xac_mac_bind_one(AlVal p, XacStrset lex) {
  const auto s = al_if(al_is_pair(p), [&]() { return al_head(p); }, [&]() { return p; });
  if (al_is_sym(s) && (!al_is_null(s))) {
    const auto sn = al_string_downcase(al_str(s));
    if (al_equal(sn, "&rest")) {
      return lex;
    } else {
      return al_put(lex, sn, true);
    }
  } else {
    return lex;
  }
}

/// Add all parameter names from a proper or dotted parameter list into a lexical-shadowing set.
// local
[[nodiscard]] XacStrset xac_mac_bind_ps(AlVal ps, XacStrset lex) {
  if (al_is_null(ps)) {
    return lex;
  } else if (al_is_pair(ps)) {
    return xac_mac_bind_ps(al_tail(ps), xac_mac_bind_one(al_head(ps), lex));
  } else {
    return xac_mac_bind_one(ps, lex);
  }
}

/// Push proper or dotted list elements paired with lexical set `lex` onto the eval-symbol worklist.
// local
[[nodiscard]] std::vector<AlVal> xac_mac_push_lex(AlVal xs, XacStrset lex, std::vector<AlVal> stk) {
  if (al_is_null(xs)) {
    return stk;
  } else if (al_is_pair(xs)) {
    return xac_mac_push_lex(al_tail(xs), lex, al_cons(al_cons(al_head(xs), lex), stk));
  } else {
    return al_cons(al_cons(xs, lex), stk);
  }
}

/// Push all elements (including dotted tail) onto a plain AST worklist.
// local
[[nodiscard]] std::vector<AlVal> xac_mac_push_any(AlVal xs, std::vector<AlVal> stk) {
  if (al_is_null(xs)) {
    return stk;
  } else if (al_is_pair(xs)) {
    return xac_mac_push_any(al_tail(xs), al_cons(al_head(xs), stk));
  } else {
    return al_cons(xs, stk);
  }
}

/// Push vector elements paired with quasiquote depth `d` onto the quasiquote unquote-scanner stack.
// local
[[nodiscard]] std::vector<AlVal> xac_mac_push_qq_vec(AlVal v, int64_t i, int64_t n, int64_t d, std::vector<AlVal> stk) {
  if (i >= n) {
    return stk;
  } else {
    return xac_mac_push_qq_vec(
      v,
      al_fx_add(i, int64_t{1}),
      n,
      d,
      al_cons(al_cons(al_vec_ref(v, i), d), stk)
    );
  }
}

/// Push list elements paired with quasiquote depth `d` onto the quasiquote unquote-scanner stack.
// local
[[nodiscard]] std::vector<AlVal> xac_mac_push_qq_list(AlVal xs, int64_t d, std::vector<AlVal> stk) {
  if (al_is_null(xs)) {
    return stk;
  } else if (al_is_pair(xs)) {
    return xac_mac_push_qq_list(al_tail(xs), d, al_cons(al_cons(al_head(xs), d), stk));
  } else {
    return al_cons(al_cons(xs, d), stk);
  }
}

/// Walk a quasiquote template (including `#(...)` vectors) and enqueue only depth-0 `unquote`/`unquote-splicing` expressions.
// local
[[nodiscard]] std::vector<AlVal> xac_mac_push_qq_unq(std::vector<AlVal> stk, XacStrset lex, std::vector<AlVal> out) {
  if (al_list_empty(stk)) {
    return out;
  } else {
    const auto it = al_head(stk);
    const auto rem = al_tail(stk);
    const auto e = al_head(it);
    const auto d = al_tail(it);
    if (al_is_vec(e)) {
      return xac_mac_push_qq_unq(xac_mac_push_qq_vec(e, int64_t{0}, al_len(e), d, rem), lex, out);
    } else if (!al_is_pair(e)) {
      return xac_mac_push_qq_unq(rem, lex, out);
    } else {
      const auto hd = al_head(e);
      const auto tl = al_tail(e);
      if (al_is_sym(hd) && al_equal(al_string_downcase(al_str(hd)), "__xa_vec_lit")) {
        return xac_mac_push_qq_unq(xac_mac_push_qq_list(tl, d, rem), lex, out);
      } else if (al_is_sym(hd) &&
        (al_equal(al_string_downcase(al_str(hd)), "unquote") ||
          al_equal(al_string_downcase(al_str(hd)), "unquote-splicing")) &&
        al_is_pair(tl) &&
        al_is_null(al_tail(tl))) {
        if (d == int64_t{0}) {
          return xac_mac_push_qq_unq(rem, lex, al_cons(al_cons(al_head(tl), lex), out));
        } else {
          return xac_mac_push_qq_unq(
            al_cons(al_cons(al_head(tl), al_fx_sub(d, int64_t{1})), rem),
            lex,
            out
          );
        }
      } else if (al_is_sym(hd) &&
        al_equal(al_string_downcase(al_str(hd)), "quasiquote") &&
        al_is_pair(tl) &&
        al_is_null(al_tail(tl))) {
        return xac_mac_push_qq_unq(
          al_cons(al_cons(al_head(tl), al_fx_add(d, int64_t{1})), rem),
          lex,
          out
        );
      } else {
        return xac_mac_push_qq_unq(al_cons(al_cons(hd, d), al_cons(al_cons(tl, d), rem)), lex, out);
      }
    }
  }
}

/// Collect pattern-bound variable names (excluding `_`) from a `match`/`recv-match` pattern.
// local
[[nodiscard]] XacStrset xac_mac_pat_lex(std::vector<AlVal> stk, XacStrset lex) {
  if (al_list_empty(stk)) {
    return lex;
  } else {
    const auto p = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_null(p) || al_eq(p, true) || al_is_int(p) || al_is_f64(p) || al_is_str(p)) {
      return xac_mac_pat_lex(rem, lex);
    } else if (al_is_sym(p)) {
      const auto sn = al_string_downcase(al_str(p));
      if (al_equal(sn, "_")) {
        return xac_mac_pat_lex(rem, lex);
      } else {
        return xac_mac_pat_lex(rem, al_put(lex, sn, true));
      }
    } else if (al_is_pair(p)) {
      if (al_is_sym(al_head(p)) &&
        (al_equal(al_string_downcase(al_str(al_head(p))), "quote") ||
          al_equal(al_string_downcase(al_str(al_head(p))), "__xa_vec_lit"))) {
        return xac_mac_pat_lex(rem, lex);
      } else {
        return xac_mac_pat_lex(xac_mac_push_any(al_tail(p), rem), lex);
      }
    } else {
      return xac_mac_pat_lex(rem, lex);
    }
  }
}

/// Shadowing set of one `match` clause pattern (bare top-level `else` binds nothing).
// local
[[nodiscard]] XacStrset xac_mac_clause_pat_lex(AlVal pat, XacStrset lex) {
  if (al_is_sym(pat) && (!al_is_null(pat)) && al_equal(al_string_downcase(al_str(pat)), "else")) {
    return lex;
  } else {
    return xac_mac_pat_lex(std::vector<AlVal>{pat}, lex);
  }
}

/// Enqueue constructor heads appearing inside `match` patterns so top-level/module ADTs are tracked.
// local
[[nodiscard]] std::vector<AlVal> xac_mac_push_pat_ctors(std::vector<AlVal> pstk, XacStrset lex, std::vector<AlVal> stk) {
  if (al_list_empty(pstk)) {
    return stk;
  } else {
    const auto p = al_head(pstk);
    const auto rem = al_tail(pstk);
    if (!al_is_pair(p)) {
      return xac_mac_push_pat_ctors(rem, lex, stk);
    } else {
      const auto hd = al_head(p);
      if (!al_is_sym(hd)) {
        return xac_mac_push_pat_ctors(rem, lex, stk);
      } else {
        const auto hn = al_string_downcase(al_str(hd));
        if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
          return xac_mac_push_pat_ctors(rem, lex, stk);
        } else if (al_equal(hn, "or") ||
          al_equal(hn, "cons") ||
          al_equal(hn, "list") ||
          al_equal(hn, "vec") ||
          al_equal(hn, "and") ||
          al_equal(hn, "as")) {
          return xac_mac_push_pat_ctors(xac_mac_push_any(al_tail(p), rem), lex, stk);
        } else {
          return xac_mac_push_pat_ctors(
            xac_mac_push_any(al_tail(p), rem),
            lex,
            al_cons(al_cons(hd, lex), stk)
          );
        }
      }
    }
  }
}

/// Enqueue `let`/`let*`/`par-let` binding RHSs and typed-binder type annotations, returning `(vec stk blex out)`.
// local
[[nodiscard]] AlVal xac_mac_scan_let_bnds(AlVal bnds, XacStrset lex, XacStrset blex, bool is_st, std::vector<AlVal> stk, XacStrlist out) {
  if (!al_is_pair(bnds)) {
    return std::vector<AlVal>{stk, blex, out};
  } else {
    const auto b = al_head(bnds);
    if (al_is_pair(b) && al_is_pair(al_tail(b)) && al_is_null(al_tail(al_tail(b)))) {
      const auto lhs = al_head(b);
      const auto s1 = al_cons(al_cons(al_head(al_tail(b)), (is_st ? blex : lex)), stk);
      const auto nb = xac_mac_bind_one(lhs, blex);
      const auto out1 = al_if((al_is_pair(lhs) && al_is_pair(al_tail(lhs))), [&]() { return xac_mac_all_syms(std::vector<AlVal>{al_tail(lhs)}, out); }, [&]() { return out; });
      return xac_mac_scan_let_bnds(al_tail(bnds), lex, nb, is_st, s1, out1);
    } else {
      const auto nb = xac_mac_bind_one(
        al_if(al_is_pair(b), [&]() { return al_head(b); }, [&]() { return b; }),
        blex
      );
      return xac_mac_scan_let_bnds(al_tail(bnds), lex, nb, is_st, stk, out);
    }
  }
}

/// Enqueue parameter type annotations and refinement predicates of a `def*` or `lambda` parameter list.
// local
[[nodiscard]] std::pair<std::vector<AlVal>, XacStrlist> xac_mac_scan_param_meta(AlVal ps, XacStrset lex, std::vector<AlVal> stk, XacStrlist out) {
  if (!al_is_pair(ps)) {
    return std::pair<std::vector<AlVal>, XacStrlist>{stk, out};
  } else {
    const auto p = al_head(ps);
    if (al_is_pair(p) && al_is_pair(al_tail(p))) {
      const auto out1 = xac_mac_all_syms(std::vector<AlVal>{al_head(al_tail(p))}, out);
      const auto stk1 = al_if(al_is_pair(al_tail(al_tail(p))), [&]() { return al_cons(al_cons(al_nth(int64_t{2}, p), lex), stk); }, [&]() { return stk; });
      return xac_mac_scan_param_meta(al_tail(ps), lex, stk1, out1);
    } else {
      return xac_mac_scan_param_meta(al_tail(ps), lex, stk, out);
    }
  }
}

/// Enqueue `case` clause bodies (skipping datum keys) for free-symbol scanning.
// local
[[nodiscard]] std::vector<AlVal> xac_mac_scan_case_cls(AlVal cls, XacStrset lex, std::vector<AlVal> stk) {
  if (!al_is_pair(cls)) {
    return stk;
  } else {
    const auto cl = al_head(cls);
    if (al_is_pair(cl)) {
      return xac_mac_scan_case_cls(al_tail(cls), lex, xac_mac_push_lex(al_tail(cl), lex, stk));
    } else {
      return xac_mac_scan_case_cls(al_tail(cls), lex, stk);
    }
  }
}

/// Enqueue `match`/`recv-match` pattern constructors, `:after` timeouts, and arm bodies with pattern vars shadowed.
// local
[[nodiscard]] std::vector<AlVal> xac_mac_scan_match_cls(AlVal cls, bool isrecv, XacStrset lex, std::vector<AlVal> stk) {
  if (!al_is_pair(cls)) {
    return stk;
  } else {
    const auto cl = al_head(cls);
    if (!al_is_pair(cl)) {
      return xac_mac_scan_match_cls(al_tail(cls), isrecv, lex, stk);
    } else {
      const auto pat = al_head(cl);
      const auto crem = al_tail(cl);
      if (isrecv &&
        al_is_pair(pat) &&
        al_is_sym(al_head(pat)) &&
        al_equal(al_string_downcase(al_str(al_head(pat))), ":after") &&
        al_is_pair(al_tail(pat))) {
        return xac_mac_scan_match_cls(
          al_tail(cls),
          isrecv,
          lex,
          al_cons(al_cons(al_head(al_tail(pat)), lex), xac_mac_push_lex(crem, lex, stk))
        );
      } else {
        const auto nlex = xac_mac_clause_pat_lex(pat, lex);
        const auto stk1 = xac_mac_push_pat_ctors(std::vector<AlVal>{pat}, lex, xac_mac_push_lex(crem, nlex, stk));
        return xac_mac_scan_match_cls(al_tail(cls), isrecv, lex, stk1);
      }
    }
  }
}

/// Collect free symbols referenced in evaluated positions (respecting quotes, quasiquotes, `let`, `lambda`, `match`, `case`).
// local
[[nodiscard]] XacStrlist xac_mac_scan_eval_syms(std::vector<AlVal> stk, XacStrlist out) {
  if (al_list_empty(stk)) {
    return out;
  } else {
    const auto it = al_head(stk);
    const auto rem = al_tail(stk);
    const auto e = al_head(it);
    const auto lex = al_tail(it);
    if (al_is_sym(e)) {
      const auto sn = al_string_downcase(al_str(e));
      if (al_has(lex, sn)) {
        return xac_mac_scan_eval_syms(rem, out);
      } else {
        return xac_mac_scan_eval_syms(rem, al_cons(sn, out));
      }
    } else if (!al_is_pair(e)) {
      return xac_mac_scan_eval_syms(rem, out);
    } else if (!al_is_sym(al_head(e))) {
      return xac_mac_scan_eval_syms(xac_mac_push_lex(e, lex, rem), out);
    } else {
      const auto hd = al_head(e);
      const auto args = al_tail(e);
      const auto hn = al_string_downcase(al_str(al_head(e)));
      if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
        return xac_mac_scan_eval_syms(rem, out);
      } else if (al_equal(hn, "quasiquote") && al_is_pair(args) && al_is_null(al_tail(args))) {
        return xac_mac_scan_eval_syms(
          xac_mac_push_qq_unq(std::vector<AlVal>{al_cons(al_head(args), int64_t{0})}, lex, rem),
          out
        );
      } else if ((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) &&
        al_is_pair(args)) {
        const auto pr = xac_mac_scan_let_bnds(al_head(args), lex, lex, al_equal(hn, "let*"), rem, out);
        return xac_mac_scan_eval_syms(
          xac_mac_push_lex(al_tail(args), al_at_c<1>(pr), al_at_c<0>(pr)),
          al_at_c<2>(pr)
        );
      } else if ((al_equal(hn, "mv-let") || al_equal(hn, "bind")) &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args))) {
        const auto nlex = xac_mac_bind_ps(al_head(args), lex);
        return xac_mac_scan_eval_syms(
          al_cons(al_cons(al_head(al_tail(args)), lex), xac_mac_push_lex(al_tail(al_tail(args)), nlex, rem)),
          out
        );
      } else if (al_equal(hn, "lambda") && al_is_pair(args)) {
        const auto nlex = xac_mac_bind_ps(al_head(args), lex);
        const auto pm = xac_mac_scan_param_meta(al_head(args), nlex, rem, out);
        const auto aft0 = al_tail(args);
        const auto has_ret = al_and(
          al_is_pair(aft0),
          [&]() -> AlVal {
            return al_and(xac_arrow_sym_p(al_head(aft0)), [&]() -> AlVal { return al_is_pair(al_tail(aft0)); });
          }
        );
        const auto out1 = al_if(al_truthy(has_ret), [&]() { return xac_mac_all_syms(std::vector<AlVal>{al_head(al_tail(aft0))}, al_tail(pm)); }, [&]() { return al_tail(pm); });
        const auto stk1 = [&]() -> AlVal {
          if (al_truthy(has_ret) &&
            al_is_pair(al_head(al_tail(aft0))) &&
            al_is_pair(al_tail(al_head(al_tail(aft0))))) {
            return al_cons(al_cons(al_head(al_tail(al_head(al_tail(aft0)))), al_put(nlex, "result", true)), al_head(pm));
          } else {
            return al_head(pm);
          }
        }();
        const auto aft1 = al_if(al_truthy(has_ret), [&]() { return al_tail(al_tail(aft0)); }, [&]() { return aft0; });
        const auto body = xac_skip_cap_spec(aft1);
        return xac_mac_scan_eval_syms(xac_mac_push_lex(body, nlex, stk1), out1);
      } else if (al_equal(hn, "case") && al_is_pair(args)) {
        return xac_mac_scan_eval_syms(
          al_cons(al_cons(al_head(args), lex), xac_mac_scan_case_cls(al_tail(args), lex, rem)),
          out
        );
      } else if (al_equal(hn, "match") && al_is_pair(args)) {
        return xac_mac_scan_eval_syms(
          al_cons(al_cons(al_head(args), lex), xac_mac_scan_match_cls(al_tail(args), false, lex, rem)),
          out
        );
      } else if (al_equal(hn, "recv-match")) {
        return xac_mac_scan_eval_syms(xac_mac_scan_match_cls(args, true, lex, rem), out);
      } else {
        return xac_mac_scan_eval_syms(al_cons(al_cons(hd, lex), xac_mac_push_lex(args, lex, rem)), out);
      }
    }
  }
}

/// Add lowercased symbols from an `(export ...)` or `:only (...)` list into an `xac-StrSet`.
// local
[[nodiscard]] XacStrset xac_mac_add_sym_list(AlVal xs, XacStrset acc) {
  if (!al_is_pair(xs)) {
    return acc;
  } else {
    const auto s = al_head(xs);
    return xac_mac_add_sym_list(
      al_tail(xs),
      al_if((al_is_sym(s) && (!al_is_null(s))), [&]() { return al_put(acc, al_string_downcase(al_str(s)), true); }, [&]() { return acc; })
    );
  }
}

/// Collect all names defined inside one module body (used for local def sets and `(export *)` resolution).
// local
[[nodiscard]] std::pair<XacStrset, XacStrset> xac_mac_mod_def_set(AlVal body, XacStrset defs, XacStrset typs) {
  if (!al_is_pair(body)) {
    return std::pair<XacStrset, XacStrset>{defs, typs};
  } else {
    const auto f = al_head(body);
    if ((!al_is_pair(f)) || (!al_is_sym(al_head(f))) || (!al_is_pair(al_tail(f)))) {
      return xac_mac_mod_def_set(al_tail(body), defs, typs);
    } else {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "def") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "defun") ||
        al_equal(hn, "defun-local") ||
        al_equal(hn, "defmacro")) {
        const auto nm = xac_macro_hdr_name(al_head(al_tail(f)));
        return xac_mac_mod_def_set(
          al_tail(body),
          al_if(al_truthy(nm), [&]() { return al_put(defs, nm, true); }, [&]() { return defs; }),
          typs
        );
      } else if (al_equal(hn, "type")) {
        const auto tn = xac_macro_hdr_name(al_head(al_tail(f)));
        return xac_mac_mod_def_set(
          al_tail(body),
          al_if(al_truthy(tn), [&]() { return al_put(defs, tn, true); }, [&]() { return defs; }),
          al_if(al_truthy(tn), [&]() { return al_put(typs, tn, true); }, [&]() { return typs; })
        );
      } else if (al_equal(hn, "struct") || al_equal(hn, "defstruct")) {
        const auto sn = xac_macro_hdr_name(al_head(al_tail(f)));
        const auto d1 = al_if(al_truthy(sn), [&]() { return al_put(al_put(al_put(defs, sn, true), al_cat("make-", sn), true), al_cat(sn, "-p"), true); }, [&]() { return defs; });
        const auto d2 = [&]() -> AlVal {
          if (al_truthy(sn)) {
            return al_or(
              xac_macro_add_struct_fields(sn, al_tail(al_tail(f)), d1),
              [&]() -> AlVal {
                return d1;
              }
            );
          } else {
            return d1;
          }
        }();
        return xac_mac_mod_def_set(
          al_tail(body),
          d2,
          al_if(al_truthy(sn), [&]() { return al_put(typs, sn, true); }, [&]() { return typs; })
        );
      } else if (al_equal(hn, "data")) {
        const auto dn = xac_macro_hdr_name(al_head(al_tail(f)));
        const auto d1 = al_if(al_truthy(dn), [&]() { return al_put(al_put(defs, dn, true), al_cat(dn, "-p"), true); }, [&]() { return defs; });
        const auto pr = al_if(al_truthy(dn), [&]() { return xac_macro_add_data_vars_ex(al_tail(al_tail(f)), d1, AlMap{}); }, [&]() { return nullptr; });
        const auto d2 = al_if(al_truthy(pr), [&]() { return al_head(pr); }, [&]() { return d1; });
        return xac_mac_mod_def_set(
          al_tail(body),
          d2,
          al_if(al_truthy(dn), [&]() { return al_put(typs, dn, true); }, [&]() { return typs; })
        );
      } else if (al_equal(hn, "trait")) {
        const auto tn = xac_macro_hdr_name(al_head(al_tail(f)));
        const auto d1 = al_if(al_truthy(tn), [&]() { return al_put(defs, tn, true); }, [&]() { return defs; });
        const auto d2 = al_if(al_truthy(tn), [&]() { return al_or(xac_macro_add_trait_methods(al_tail(al_tail(f)), d1), [&]() -> AlVal { return d1; }); }, [&]() { return d1; });
        return xac_mac_mod_def_set(al_tail(body), d2, typs);
      } else {
        return xac_mac_mod_def_set(al_tail(body), defs, typs);
      }
    }
  }
}

/// Collect exported names of a dependency `(module dname ...)` form into an `xac-StrSet`.
// local
[[nodiscard]] XacStrset xac_mac_mod_exports(AlVal body, XacStrset all_defs, XacStrset exps) {
  if (!al_is_pair(body)) {
    return exps;
  } else {
    const auto f = al_head(body);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_equal(al_string_downcase(al_str(al_head(f))), "export")) {
      const auto syms = al_tail(f);
      if (al_is_pair(syms) && al_is_sym(al_head(syms)) && al_equal(al_str(al_head(syms)), "*")) {
        return all_defs;
      } else {
        return xac_mac_mod_exports(al_tail(body), all_defs, xac_mac_add_sym_list(syms, exps));
      }
    } else {
      return xac_mac_mod_exports(al_tail(body), all_defs, exps);
    }
  }
}

/// Check whether an `(import mod ...)` clause is unqualified (no `:as`), returning `(cons t only-list-or-nil)` or `nil`.
// local
[[nodiscard]] AlVal xac_mac_unqual_imp_opts(AlVal opts, AlVal only) {
  if (al_is_null(opts)) {
    return al_cons(true, only);
  } else if (!al_is_pair(opts)) {
    return nullptr;
  } else if (!al_is_sym(al_head(opts))) {
    return nullptr;
  } else {
    const auto k = al_string_downcase(al_str(al_head(opts)));
    if (al_equal(k, ":as")) {
      return nullptr;
    } else if (al_equal(k, ":only") && al_is_pair(al_tail(opts))) {
      return xac_mac_unqual_imp_opts(al_tail(al_tail(opts)), al_head(al_tail(opts)));
    } else {
      return nullptr;
    }
  }
}

/// Put every key from `src` into `dst`.
// local
[[nodiscard]] XacStrset xac_mac_union_set(XacStrlist ks, XacStrset dst) {
  if (al_is_null(ks)) {
    return dst;
  } else {
    return xac_mac_union_set(al_tail(ks), al_put(dst, al_head(ks), true));
  }
}

/// Index struct generated accessors/updaters into `vmap` pointing to the defining `struct` form.
// local
[[nodiscard]] std::unordered_map<std::string, AlVal> xac_mac_put_struct_vmap(std::string sname, std::vector<AlVal> stk, AlVal f, std::unordered_map<std::string, AlVal> vmap) {
  if (al_list_empty(stk)) {
    return vmap;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_null(x)) {
      return xac_mac_put_struct_vmap(sname, rem, f, vmap);
    } else if (al_is_sym(x)) {
      const auto fn = al_string_downcase(al_str(x));
      return xac_mac_put_struct_vmap(
        sname,
        rem,
        f,
        al_put(al_put(vmap, al_cat(sname, "-", fn), f), al_cat(sname, "-with-", fn), f)
      );
    } else if (al_is_pair(x)) {
      return xac_mac_put_struct_vmap(sname, al_cons(al_head(x), al_cons(al_tail(x), rem)), f, vmap);
    } else {
      return xac_mac_put_struct_vmap(sname, rem, f, vmap);
    }
  }
}

/// Index data variant constructors/predicates into `vmap` pointing to the defining `data` form.
// local
[[nodiscard]] std::unordered_map<std::string, AlVal> xac_mac_put_data_vmap(AlVal vars, AlVal f, std::unordered_map<std::string, AlVal> vmap) {
  if (!al_is_pair(vars)) {
    return vmap;
  } else {
    const auto v = al_head(vars);
    const auto vs = al_if(al_is_pair(v), [&]() { return al_head(v); }, [&]() { return v; });
    const auto v1 = [&]() -> AlVal {
      if (al_is_sym(vs) && (!al_is_null(vs))) {
        const auto vn = al_string_downcase(al_str(vs));
        return al_put(al_put(vmap, vn, f), al_cat(vn, "-p"), f);
      } else {
        return vmap;
      }
    }();
    return xac_mac_put_data_vmap(al_tail(vars), f, v1);
  }
}

/// Index target module macros, local+imported defs, pure helper value map, and type map in one body pass.
// local
[[nodiscard]] AlVal xac_mac_index_target(AlVal body, std::unordered_map<std::string, XacStrset> dep_exps, std::vector<AlVal> macs, XacStrset mset, XacStrset defs, std::unordered_map<std::string, AlVal> vmap, std::unordered_map<std::string, AlVal> tmap) {
  if (!al_is_pair(body)) {
    return std::vector<AlVal>{al_reverse(macs), mset, defs, vmap, tmap};
  } else {
    const auto f = al_head(body);
    if ((!al_is_pair(f)) || (!al_is_sym(al_head(f))) || (!al_is_pair(al_tail(f)))) {
      return xac_mac_index_target(al_tail(body), dep_exps, macs, mset, defs, vmap, tmap);
    } else {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "defmacro")) {
        const auto mn = xac_macro_hdr_name(al_head(al_tail(f)));
        return xac_mac_index_target(
          al_tail(body),
          dep_exps,
          al_cons(f, macs),
          al_if(al_truthy(mn), [&]() { return al_put(mset, mn, true); }, [&]() { return mset; }),
          al_if(al_truthy(mn), [&]() { return al_put(defs, mn, true); }, [&]() { return defs; }),
          vmap,
          tmap
        );
      } else if (al_equal(hn, "import")) {
        const auto dn = al_if(al_is_sym(al_head(al_tail(f))), [&]() { return al_string_downcase(al_str(al_head(al_tail(f)))); }, [&]() { return nullptr; });
        const auto uo = al_if(al_truthy(dn), [&]() { return xac_mac_unqual_imp_opts(al_tail(al_tail(f)), nullptr); }, [&]() { return nullptr; });
        const auto defs1 = [&]() -> AlVal {
          if (al_is_null(uo)) {
            return defs;
          } else if (!al_is_null(al_tail(uo))) {
            return xac_mac_add_sym_list(al_tail(uo), defs);
          } else if (al_truthy(dn) && al_has(dep_exps, dn)) {
            return xac_mac_union_set(al_map_keys(al_get(dep_exps, dn)), defs);
          } else {
            return defs;
          }
        }();
        return xac_mac_index_target(al_tail(body), dep_exps, macs, mset, defs1, vmap, tmap);
      } else if (al_equal(hn, "def") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "defun") ||
        al_equal(hn, "defun-local")) {
        const auto nm = xac_macro_hdr_name(al_head(al_tail(f)));
        return xac_mac_index_target(
          al_tail(body),
          dep_exps,
          macs,
          mset,
          al_if(al_truthy(nm), [&]() { return al_put(defs, nm, true); }, [&]() { return defs; }),
          al_if((al_truthy(nm) && (xac_proper_list_len_loop(f, int64_t{0}) >= int64_t{4})), [&]() { return al_put(vmap, nm, f); }, [&]() { return vmap; }),
          tmap
        );
      } else if (al_equal(hn, "type")) {
        const auto tn = xac_macro_hdr_name(al_head(al_tail(f)));
        return xac_mac_index_target(
          al_tail(body),
          dep_exps,
          macs,
          mset,
          al_if(al_truthy(tn), [&]() { return al_put(defs, tn, true); }, [&]() { return defs; }),
          vmap,
          al_if(al_truthy(tn), [&]() { return al_put(tmap, tn, f); }, [&]() { return tmap; })
        );
      } else if (al_equal(hn, "struct") || al_equal(hn, "defstruct")) {
        const auto sn = xac_macro_hdr_name(al_head(al_tail(f)));
        const auto d1 = al_if(al_truthy(sn), [&]() { return al_put(al_put(al_put(defs, sn, true), al_cat("make-", sn), true), al_cat(sn, "-p"), true); }, [&]() { return defs; });
        const auto d2 = [&]() -> AlVal {
          if (al_truthy(sn)) {
            return al_or(
              xac_macro_add_struct_fields(sn, al_tail(al_tail(f)), d1),
              [&]() -> AlVal {
                return d1;
              }
            );
          } else {
            return d1;
          }
        }();
        const auto v1 = [&]() -> AlVal {
          if (al_truthy(sn)) {
            return xac_mac_put_struct_vmap(
              sn,
              al_tail(al_tail(f)),
              f,
              al_put(al_put(vmap, al_cat("make-", sn), f), al_cat(sn, "-p"), f)
            );
          } else {
            return vmap;
          }
        }();
        return xac_mac_index_target(
          al_tail(body),
          dep_exps,
          macs,
          mset,
          d2,
          v1,
          al_if(al_truthy(sn), [&]() { return al_put(tmap, sn, f); }, [&]() { return tmap; })
        );
      } else if (al_equal(hn, "data")) {
        const auto dn = xac_macro_hdr_name(al_head(al_tail(f)));
        const auto d1 = al_if(al_truthy(dn), [&]() { return al_put(al_put(defs, dn, true), al_cat(dn, "-p"), true); }, [&]() { return defs; });
        const auto pr = al_if(al_truthy(dn), [&]() { return xac_macro_add_data_vars_ex(al_tail(al_tail(f)), d1, AlMap{}); }, [&]() { return nullptr; });
        const auto d2 = al_if(al_truthy(pr), [&]() { return al_head(pr); }, [&]() { return d1; });
        const auto v1 = al_if(al_truthy(dn), [&]() { return xac_mac_put_data_vmap(al_tail(al_tail(f)), f, al_put(vmap, al_cat(dn, "-p"), f)); }, [&]() { return vmap; });
        return xac_mac_index_target(
          al_tail(body),
          dep_exps,
          macs,
          mset,
          d2,
          v1,
          al_if(al_truthy(dn), [&]() { return al_put(tmap, dn, f); }, [&]() { return tmap; })
        );
      } else if (al_equal(hn, "trait")) {
        const auto tn = xac_macro_hdr_name(al_head(al_tail(f)));
        const auto d1 = al_if(al_truthy(tn), [&]() { return al_put(defs, tn, true); }, [&]() { return defs; });
        const auto d2 = al_if(al_truthy(tn), [&]() { return al_or(xac_macro_add_trait_methods(al_tail(al_tail(f)), d1), [&]() -> AlVal { return d1; }); }, [&]() { return d1; });
        return xac_mac_index_target(al_tail(body), dep_exps, macs, mset, d2, vmap, tmap);
      } else {
        return xac_mac_index_target(al_tail(body), dep_exps, macs, mset, defs, vmap, tmap);
      }
    }
  }
}

/// Collect symbols from `all-s` that appear in `vmap` (ADT constructors) or `tmap` (local types).
// local
[[nodiscard]] XacStrlist xac_mac_filter_local_refs(XacStrlist all_s, std::unordered_map<std::string, AlVal> vmap, std::unordered_map<std::string, AlVal> tmap, XacStrlist acc) {
  if (al_is_null(all_s)) {
    return acc;
  } else {
    const auto nm = al_head(all_s);
    if (al_has(tmap, nm) ||
      (al_has(vmap, nm) &&
        al_truthy([&]() -> AlVal {
          const auto hf = al_get(vmap, nm);
          return (al_is_pair(hf) &&
            al_is_sym(al_head(hf)) &&
            al_equal(al_string_downcase(al_str(al_head(hf))), "data"));
        }()))) {
      return xac_mac_filter_local_refs(al_tail(all_s), vmap, tmap, al_cons(nm, acc));
    } else {
      return xac_mac_filter_local_refs(al_tail(all_s), vmap, tmap, acc);
    }
  }
}

/// Test whether any symbol in `xs` is present in `sset`.
// local
[[nodiscard]] bool xac_mac_any_in_set_p(XacStrlist xs, XacStrset sset) {
  if (al_is_null(xs)) {
    return false;
  } else if (al_has(sset, al_head(xs))) {
    return true;
  } else {
    return xac_mac_any_in_set_p(al_tail(xs), sset);
  }
}

/// Check whether any `defmacro` in `macs` is multi-wave (evaluates another module macro or mentions `defmacro`).
// local
[[nodiscard]] bool xac_mac_any_multi_wave_p(std::vector<AlVal> macs, XacStrset mset) {
  if (al_list_empty(macs)) {
    return false;
  } else {
    const auto mf = al_head(macs);
    if (xac_proper_list_len_loop(mf, int64_t{0}) < int64_t{4}) {
      return true;
    } else {
      const auto ps = al_nth(int64_t{2}, mf);
      const auto body = al_tail(al_tail(al_tail(mf)));
      const auto mlex = xac_mac_bind_ps(ps, AlMap{});
      const auto esyms = xac_mac_scan_eval_syms(xac_mac_push_lex(body, mlex, {}), nullptr);
      const auto all_s = xac_mac_all_syms(std::vector<AlVal>{body}, nullptr);
      if (xac_mac_any_in_set_p(esyms, mset) || al_truthy(xac_str_list_contains_p(all_s, "defmacro"))) {
        return true;
      } else {
        return xac_mac_any_multi_wave_p(al_tail(macs), mset);
      }
    }
  }
}

/// Extract all compile-time referenced symbols (evaluated body, param/return types & refinements) of a module helper form.
/// When `multi-wave` is true, include all symbols in the helper body so quoted Wave-2 code cannot bypass conflict checks.
// local
[[nodiscard]] XacStrlist xac_mac_helper_syms(AlVal hf, std::unordered_map<std::string, AlVal> vmap, std::unordered_map<std::string, AlVal> tmap, bool multi_wave) {
  const auto hhd = al_string_downcase(al_str(al_head(hf)));
  if (al_equal(hhd, "struct") ||
    al_equal(hhd, "defstruct") ||
    al_equal(hhd, "data") ||
    al_equal(hhd, "type")) {
    return xac_mac_all_syms(std::vector<AlVal>{al_tail(al_tail(hf))}, nullptr);
  } else if ((al_equal(hhd, "def") ||
      al_equal(hhd, "defun") ||
      al_equal(hhd, "def-") ||
      al_equal(hhd, "defun-local")) &&
    (xac_proper_list_len_loop(hf, int64_t{0}) >= int64_t{4})) {
    const auto ps = al_nth(int64_t{2}, hf);
    const auto hlex = xac_mac_bind_ps(ps, AlMap{});
    const auto pm = xac_mac_scan_param_meta(ps, hlex, {}, nullptr);
    const auto rest0 = al_tail(al_tail(al_tail(hf)));
    const auto has_ret = al_and(
      al_is_pair(rest0),
      [&]() -> AlVal {
        return al_and(
          xac_arrow_sym_p(al_head(rest0)),
          [&]() -> AlVal {
            return al_is_pair(al_tail(rest0));
          }
        );
      }
    );
    const auto out1 = al_if(al_truthy(has_ret), [&]() { return xac_mac_all_syms(std::vector<AlVal>{al_head(al_tail(rest0))}, al_tail(pm)); }, [&]() { return al_tail(pm); });
    const auto stk1 = [&]() -> AlVal {
      if (al_truthy(has_ret) &&
        al_is_pair(al_head(al_tail(rest0))) &&
        al_is_pair(al_tail(al_head(al_tail(rest0))))) {
        return al_cons(al_cons(al_head(al_tail(al_head(al_tail(rest0)))), al_put(hlex, "result", true)), al_head(pm));
      } else {
        return al_head(pm);
      }
    }();
    const auto rest1 = al_if(al_truthy(has_ret), [&]() { return al_tail(al_tail(rest0)); }, [&]() { return rest0; });
    const auto hbody = xac_skip_cap_spec(rest1);
    const auto es = xac_mac_scan_eval_syms(xac_mac_push_lex(hbody, hlex, stk1), out1);
    const auto all_b = xac_mac_all_syms(std::vector<AlVal>{hbody}, nullptr);
    if (multi_wave) {
      return al_append(all_b, es);
    } else {
      return xac_mac_filter_local_refs(all_b, vmap, tmap, es);
    }
  } else {
    return nullptr;
  }
}

/// Collect initial compile-time symbol roots from all `defmacro` bodies in `macs`.
// local
[[nodiscard]] XacStrlist xac_mac_macro_roots(std::vector<AlVal> macs, std::unordered_map<std::string, AlVal> vmap, std::unordered_map<std::string, AlVal> tmap, bool multi_wave, XacStrlist acc) {
  if (al_list_empty(macs)) {
    return acc;
  } else {
    const auto mf = al_head(macs);
    if (xac_proper_list_len_loop(mf, int64_t{0}) < int64_t{4}) {
      return xac_mac_macro_roots(
        al_tail(macs),
        vmap,
        tmap,
        multi_wave,
        xac_mac_all_syms(std::vector<AlVal>{mf}, acc)
      );
    } else {
      const auto ps = al_nth(int64_t{2}, mf);
      const auto body = al_tail(al_tail(al_tail(mf)));
      const auto mlex = xac_mac_bind_ps(ps, AlMap{});
      const auto esyms = xac_mac_scan_eval_syms(xac_mac_push_lex(body, mlex, {}), nullptr);
      const auto all_s = xac_mac_all_syms(std::vector<AlVal>{body}, nullptr);
      const auto acc1 = al_if(multi_wave, [&]() { return al_append(all_s, acc); }, [&]() { return xac_mac_filter_local_refs(all_s, vmap, tmap, al_append(esyms, acc)); });
      return xac_mac_macro_roots(al_tail(macs), vmap, tmap, multi_wave, acc1);
    }
  }
}

/// Follow reachable module-internal macro helpers and return true iff any genuinely free compile-time symbol hits
/// `amb-all`; if a reachable helper calls another module macro (indirect multi-wave), restart conservatively.
// local
[[nodiscard]] bool xac_mac_reach_conflict_loop(XacStrlist todo, std::vector<AlVal> macs, XacStrset mset, XacStrset m_defs, std::unordered_map<std::string, AlVal> vmap, std::unordered_map<std::string, AlVal> tmap, XacStrset amb_all, bool multi_wave, XacStrset seen) {
  if (al_is_null(todo)) {
    return false;
  } else {
    const auto nm = al_head(todo);
    const auto rem = al_tail(todo);
    if ((al_string_find(nm, "/", int64_t{0}) >= int64_t{0}) || al_has(seen, nm)) {
      return xac_mac_reach_conflict_loop(
        rem,
        macs,
        mset,
        m_defs,
        vmap,
        tmap,
        amb_all,
        multi_wave,
        seen
      );
    } else if ((!multi_wave) && al_has(mset, nm)) {
      return xac_mac_reach_conflict_loop(
        xac_mac_macro_roots(macs, vmap, tmap, true, nullptr),
        macs,
        mset,
        m_defs,
        vmap,
        tmap,
        amb_all,
        true,
        AlMap{}
      );
    } else if (!(al_has(m_defs, nm))) {
      if (al_has(amb_all, nm)) {
        return true;
      } else {
        return xac_mac_reach_conflict_loop(
          rem,
          macs,
          mset,
          m_defs,
          vmap,
          tmap,
          amb_all,
          multi_wave,
          al_put(seen, nm, true)
        );
      }
    } else {
      const auto s1 = al_put(seen, nm, true);
      const auto t1 = al_if(al_has(vmap, nm), [&]() { return al_append(xac_mac_helper_syms(al_get(vmap, nm), vmap, tmap, multi_wave), rem); }, [&]() { return rem; });
      const auto t2 = al_if(al_has(tmap, nm), [&]() { return al_append(xac_mac_helper_syms(al_get(tmap, nm), vmap, tmap, multi_wave), t1); }, [&]() { return t1; });
      return xac_mac_reach_conflict_loop(t2, macs, mset, m_defs, vmap, tmap, amb_all, multi_wave, s1);
    }
  }
}

/// Check whether any `(struct ...)`/`(defstruct ...)` field spec in `body` references an ambient type not defined locally.
// local
[[nodiscard]] bool xac_mac_struct_type_conflict_p(AlVal body, XacStrset local_typs, XacStrset amb_typs) {
  if (!al_is_pair(body)) {
    return false;
  } else {
    const auto f = al_head(body);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_truthy([&]() -> AlVal {
        const auto hn = al_string_downcase(al_str(al_head(f)));
        return (al_equal(hn, "struct") || al_equal(hn, "defstruct"));
      }()) &&
      al_is_pair(al_tail(f))) {
      const auto syms = xac_mac_all_syms(std::vector<AlVal>{al_tail(al_tail(f))}, nullptr);
      if (xac_mac_any_outside_p(syms, local_typs, amb_typs)) {
        return true;
      } else {
        return xac_mac_struct_type_conflict_p(al_tail(body), local_typs, amb_typs);
      }
    } else {
      return xac_mac_struct_type_conflict_p(al_tail(body), local_typs, amb_typs);
    }
  }
}

/// Return true iff any symbol in `syms` is in `target` and NOT in `local`.
// local
[[nodiscard]] bool xac_mac_any_outside_p(XacStrlist syms, XacStrset local, XacStrset target) {
  if (al_is_null(syms)) {
    return false;
  } else {
    const auto s = al_head(syms);
    if (al_has(target, s) && (!(al_has(local, s)))) {
      return true;
    } else {
      return xac_mac_any_outside_p(al_tail(syms), local, target);
    }
  }
}

/// Check whether any `match`/`recv-match` pattern in `stk` mentions an ambient nullary ADT variant not defined in `m-defs`.
// local
[[nodiscard]] bool xac_mac_match_nullary_conflict_p(std::vector<AlVal> stk, XacStrset m_defs, XacStrset amb_nulls) {
  if (al_list_empty(stk)) {
    return false;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (!al_is_pair(x)) {
      return xac_mac_match_nullary_conflict_p(rem, m_defs, amb_nulls);
    } else {
      const auto hd = al_head(x);
      if (al_is_sym(hd) &&
        al_truthy([&]() -> AlVal {
          const auto hn = al_string_downcase(al_str(hd));
          return (al_equal(hn, "match") || al_equal(hn, "recv-match"));
        }())) {
        const auto cls = [&]() -> AlVal {
          if (al_equal(al_string_downcase(al_str(hd)), "match")) {
            if (al_is_pair(al_tail(x))) {
              return al_tail(al_tail(x));
            } else {
              return nullptr;
            }
          } else {
            return al_tail(x);
          }
        }();
        if (xac_mac_match_cls_nullary_p(cls, m_defs, amb_nulls)) {
          return true;
        } else {
          return xac_mac_match_nullary_conflict_p(xac_mac_push_any(al_tail(x), rem), m_defs, amb_nulls);
        }
      } else {
        return xac_mac_match_nullary_conflict_p(
          al_cons(hd, al_cons(al_tail(x), rem)),
          m_defs,
          amb_nulls
        );
      }
    }
  }
}

/// Check clause heads of one `match`/`recv-match` against `amb-nulls` (ignoring local defs).
// local
[[nodiscard]] bool xac_mac_match_cls_nullary_p(AlVal cls, XacStrset m_defs, XacStrset amb_nulls) {
  if (!al_is_pair(cls)) {
    return false;
  } else {
    const auto cl = al_head(cls);
    if (al_is_pair(cl) &&
      xac_mac_any_outside_p(
        xac_mac_all_syms(std::vector<AlVal>{al_head(cl)}, nullptr),
        m_defs,
        amb_nulls
      )) {
      return true;
    } else {
      return xac_mac_match_cls_nullary_p(al_tail(cls), m_defs, amb_nulls);
    }
  }
}

/// Parse a single-module part once (reusing cached forms in slot 4 when present) into `#(mod-form typ-conflict-p dname exps)` or nil.
// local
[[nodiscard]] AlVal xac_mac_part_meta(std::string src, AlVal cached_forms, XacStrset amb_typs) {
  const auto r = al_if((!al_is_null(cached_forms)), [&]() { return al_cons(true, cached_forms); }, [&]() { return xac_parse_lisp(src); });
  const auto forms = al_if(al_truthy(al_head(r)), [&]() { return al_tail(r); }, [&]() { return nullptr; });
  const auto m = al_if((al_is_pair(forms) && al_is_null(al_tail(forms))), [&]() { return al_head(forms); }, [&]() { return nullptr; });
  if ((!al_is_pair(m)) ||
    (!al_is_sym(al_head(m))) ||
    (!(al_equal(al_string_downcase(al_str(al_head(m))), "module"))) ||
    (!al_is_pair(al_tail(m))) ||
    (!al_is_sym(al_head(al_tail(m))))) {
    return nullptr;
  } else {
    const auto body = al_tail(al_tail(m));
    const auto dt = xac_mac_mod_def_set(body, AlMap{}, AlMap{});
    const auto tconf = ((al_len(amb_typs) > int64_t{0}) &&
      xac_mac_struct_type_conflict_p(body, al_tail(dt), amb_typs));
    const auto dname = al_string_downcase(al_str(al_head(al_tail(m))));
    const auto exps = xac_mac_mod_exports(body, al_head(dt), AlMap{});
    return std::vector<AlVal>{m, tconf, dname, exps};
  }
}

/// Check whether target `part` (and its clean dependency closure `deps`) can observe any ambient top-level declaration in `amb`,
/// reusing per-module parsed metadata in O(M) instead of re-parsing concatenated closures.
// local
[[nodiscard]] bool xac_macro_part_conflicts_p(AlVal part, std::unordered_map<std::string, XacStrset> dep_exps, AlVal amb) {
  const auto amb_all = al_at_c<0>(amb);
  const auto amb_typs = al_at_c<1>(amb);
  const auto amb_nulls = al_at_c<2>(amb);
  if (al_len(amb_all) == int64_t{0}) {
    return false;
  } else {
    const auto pm = xac_mac_part_meta(
      al_tail(al_at_c<0>(part)),
      al_vec_get_or(part, int64_t{4}, nullptr),
      amb_typs
    );
    if (al_is_null(pm) || al_truthy(al_at_c<1>(pm))) {
      return true;
    } else {
      const auto body = al_tail(al_tail(al_at_c<0>(pm)));
      const auto idx = xac_mac_index_target(body, dep_exps, {}, AlMap{}, AlMap{}, {}, {});
      const auto macs = al_at_c<0>(idx);
      const auto mset = al_at_c<1>(idx);
      const auto m_defs = al_at_c<2>(idx);
      const auto vmap = al_at_c<3>(idx);
      const auto tmap = al_at_c<4>(idx);
      return (((al_len(amb_nulls) > int64_t{0}) &&
          xac_mac_match_nullary_conflict_p(body, m_defs, amb_nulls)) ||
        al_truthy([&]() -> AlVal {
          const auto mw = xac_mac_any_multi_wave_p(macs, mset);
          const auto roots = xac_mac_macro_roots(macs, vmap, tmap, al_truthy(mw), nullptr);
          return xac_mac_reach_conflict_loop(
            roots,
            macs,
            mset,
            m_defs,
            vmap,
            tmap,
            amb_all,
            al_truthy(mw),
            AlMap{}
          );
        }()));
    }
  }
}

/// Order a target's clean dependency closure and accumulate cached `dep-exps` (returning `'conflict` on any bypassed or type-conflicting dep).
// local
[[nodiscard]] XacTagged<AlVal> xac_macro_deps_loop(std::vector<AlVal> pending, std::unordered_map<std::string, AlVal> clean_deps, XacStrset conflict_deps, XacStrset seen, std::vector<XacStrpair> acc, std::unordered_map<std::string, XacStrset> dep_exps, XacStrset amb_typs, bool need_exps) {
  if (al_list_empty(pending)) {
    return al_cons(al_sym("ok"), al_cons(al_reverse(acc), dep_exps));
  } else {
    const auto item = al_head(pending);
    const auto rest = al_tail(pending);
    if (al_is_pair(item)) {
      return xac_macro_deps_loop(
        rest,
        clean_deps,
        conflict_deps,
        seen,
        al_cons(item, acc),
        dep_exps,
        amb_typs,
        need_exps
      );
    } else if (al_has(seen, item)) {
      return xac_macro_deps_loop(
        rest,
        clean_deps,
        conflict_deps,
        seen,
        acc,
        dep_exps,
        amb_typs,
        need_exps
      );
    } else if (al_has(conflict_deps, item)) {
      return al_cons(al_sym("conflict"), nullptr);
    } else if (al_has(clean_deps, item)) {
      const auto dep = al_get(clean_deps, item);
      const auto dm = [&]() -> AlVal {
        if (need_exps) {
          return al_or(
            al_at_c<2>(dep),
            [&]() -> AlVal {
              return xac_mac_part_meta(al_tail(al_at_c<0>(dep)), al_at_c<3>(dep), amb_typs);
            }
          );
        } else {
          return nullptr;
        }
      }();
      if (need_exps && (al_is_null(dm) || al_truthy(al_at_c<1>(dm)))) {
        return al_cons(al_sym("conflict"), nullptr);
      } else {
        return xac_macro_deps_loop(
          al_append(al_at_c<1>(dep), al_cons(al_at_c<0>(dep), rest)),
          clean_deps,
          conflict_deps,
          al_put(seen, item, true),
          acc,
          al_if(need_exps, [&]() { return al_put(dep_exps, al_at_c<2>(dm), al_at_c<3>(dm)); }, [&]() { return dep_exps; }),
          amb_typs,
          need_exps
        );
      }
    } else {
      return al_cons(al_sym("miss"), nullptr);
    }
  }
}

/// Build `(cons input dep-exps)` for a target module, `'conflict` on caller shadowing, or `nil` when closure is incomplete.
// local
[[nodiscard]] AlVal xac_macro_module_input_ex(AlVal part, std::unordered_map<std::string, AlVal> clean_deps, XacStrset conflict_deps, AlVal amb) {
  if (al_truthy(al_at_c<3>(part))) {
    const auto imports = al_at_c<2>(part);
    const auto pair = al_at_c<0>(part);
    const auto need_exps = (al_len(al_at_c<0>(amb)) > int64_t{0});
    if (al_is_null(imports)) {
      return al_cons(al_tail(pair), AlMap{});
    } else {
      const auto deps = xac_macro_deps_loop(
        imports,
        clean_deps,
        conflict_deps,
        AlMap{},
        {},
        {},
        al_at_c<1>(amb),
        al_truthy(need_exps)
      );
      if (al_eq(al_head(deps), al_sym("ok"))) {
        return al_cons(xac_concat_pair_contents_loop(al_append(al_head(al_tail(deps)), al_list(pair)), nullptr), al_tail(al_tail(deps)));
      } else if (al_eq(al_head(deps), al_sym("conflict"))) {
        return al_sym("conflict");
      } else {
        return nullptr;
      }
    }
  } else {
    return nullptr;
  }
}

/// Only a single macro-free module with the target name can replace one source pair in the bundle.
// local
[[nodiscard]] bool xac_macro_module_output_p(std::string out, std::string name) {
  return ((!xac_may_have_defmacro_p(out)) &&
    al_truthy([&]() -> AlVal {
      const auto r = xac_parse_lisp(out);
      const auto forms = al_tail(r);
      const auto form = al_if(al_is_pair(forms), [&]() { return al_head(forms); }, [&]() { return nullptr; });
      return al_and(
        al_head(r),
        [&]() -> AlVal {
          return (al_is_pair(form) &&
            al_is_null(al_tail(forms)) &&
            al_eq(al_head(form), al_sym("module")) &&
            al_is_pair(al_tail(form)) &&
            al_is_sym(al_head(al_tail(form))) &&
            al_equal(al_str(al_head(al_tail(form))), name) &&
            (xac_proper_list_len_loop(form, int64_t{0}) >= int64_t{2}));
        }
      );
    }()));
}

/// Split leading `(import ...)`/`(export ...)` headers from body forms inside a module form.
// local
[[nodiscard]] std::pair<std::vector<AlVal>, AlVal> xac_mpm_split_hdrs(AlVal xs, std::vector<AlVal> hdrs) {
  if (al_is_pair(xs) &&
    al_is_pair(al_head(xs)) &&
    al_is_sym(al_head(al_head(xs))) &&
    al_truthy([&]() -> AlVal {
      const auto h = al_string_downcase(al_str(al_head(al_head(xs))));
      return (al_equal(h, "import") || al_equal(h, "export"));
    }())) {
    return xac_mpm_split_hdrs(al_tail(xs), al_cons(al_head(xs), hdrs));
  } else {
    return std::pair<std::vector<AlVal>, AlVal>{al_reverse(hdrs), xs};
  }
}

/// Collect lowercase names of top-level `(defmacro <name> ...)` forms in a module body.
// local
[[nodiscard]] XacStrset xac_mpm_collect_macs(AlVal body, XacStrset acc) {
  if (!al_is_pair(body)) {
    return acc;
  } else {
    const auto f = al_head(body);
    return xac_mpm_collect_macs(
      al_tail(body),
      [&]() -> AlVal {
        if (al_is_pair(f) &&
          al_is_sym(al_head(f)) &&
          al_equal(al_string_downcase(al_str(al_head(f))), "defmacro") &&
          al_is_pair(al_tail(f)) &&
          al_is_sym(al_head(al_tail(f))) &&
          (!al_is_null(al_head(al_tail(f))))) {
          return al_put(acc, al_string_downcase(al_str(al_head(al_tail(f)))), true);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// True when an `(export ...)` symbol list contains `*` or any macro name in `mset`.
// local
[[nodiscard]] bool xac_mpm_exports_mac_syms_p(AlVal syms, XacStrset mset) {
  if (!al_is_pair(syms)) {
    return false;
  } else if (al_is_sym(al_head(syms)) &&
    (!al_is_null(al_head(syms))) &&
    al_truthy([&]() -> AlVal {
      const auto s = al_string_downcase(al_str(al_head(syms)));
      return (al_equal(s, "*") || al_has(mset, s));
    }())) {
    return true;
  } else {
    return xac_mpm_exports_mac_syms_p(al_tail(syms), mset);
  }
}

/// True when any `(export ...)` clause in `hdrs` exports `*` or a macro in `mset`.
// local
[[nodiscard]] bool xac_mpm_hdrs_export_mac_p(std::vector<AlVal> hdrs, XacStrset mset) {
  if (al_list_empty(hdrs)) {
    return false;
  } else if (al_is_pair(al_head(hdrs)) &&
    al_is_sym(al_head(al_head(hdrs))) &&
    al_equal(al_string_downcase(al_str(al_head(al_head(hdrs)))), "export") &&
    xac_mpm_exports_mac_syms_p(al_tail(al_head(hdrs)), mset)) {
    return true;
  } else {
    return xac_mpm_hdrs_export_mac_p(al_tail(hdrs), mset);
  }
}

/// Fast in-process check matching `xa-expand-module-private-macros-source`'s `NOT_PRIVATE_MODULE` rejection using optional cached forms.
// local
[[nodiscard]] bool xac_macro_not_private_forms_p(std::string src, AlVal cached_forms) {
  const auto r = al_if((!al_is_null(cached_forms)), [&]() { return al_cons(true, cached_forms); }, [&]() { return xac_parse_lisp(src); });
  const auto forms = al_tail(r);
  const auto mf = al_if((al_truthy(al_head(r)) && al_is_pair(forms) && al_is_null(al_tail(forms))), [&]() { return al_head(forms); }, [&]() { return nullptr; });
  if (al_is_pair(mf) &&
    al_is_sym(al_head(mf)) &&
    al_equal(al_string_downcase(al_str(al_head(mf))), "module") &&
    al_is_pair(al_tail(mf)) &&
    al_is_sym(al_head(al_tail(mf)))) {
    const auto sp = xac_mpm_split_hdrs(al_tail(al_tail(mf)), {});
    const auto mset = xac_mpm_collect_macs(al_tail(sp), AlMap{});
    return ((al_len(mset) == int64_t{0}) || xac_mpm_hdrs_export_mac_p(al_head(sp), mset));
  } else {
    return false;
  }
}

/// Finalize one Tier-1 compiler run `(rc out err)`, publishing a valid `mod_` expansion or `skip_` marker.
// local
// effects: (!fs !try)
[[nodiscard]] std::string xac_macro_finish_mod_run(AlVal ctx, std::string src, std::string name, std::string entry, std::string skip, AlVal r) {
  const auto rc = al_nth(int64_t{0}, r);
  const auto out = al_nth(int64_t{1}, r);
  if ((rc == int64_t{0}) && xac_macro_module_output_p(out, name)) {
    (void)(xac_macro_publish(ctx, entry, out));
    return out;
  } else {
    const auto msg = al_cat(out, al_nth(int64_t{2}, r));
    if ((rc == int64_t{0}) ||
      (al_string_find(msg, "NOT_PRIVATE_MODULE:", int64_t{0}) >= int64_t{0}) ||
      (al_string_find(msg, "Unknown exported function", int64_t{0}) >= int64_t{0})) {
      (void)(xac_macro_publish(ctx, skip, "skip"));
    }
    return src;
  }
}

/// Spawn one Tier-1 expansion job asynchronously via `proc-spawn` into private staging files, or return nil to run sequentially.
// local
// effects: (!fs !exec !try)
[[nodiscard]] AlVal xac_macro_spawn_par_job(std::string compiler, std::vector<AlVal> job) {
  const auto base = xac_tmp_base();
  const auto in_sf = xac_alloc_staging_file(base, al_at_c<2>(job));
  const auto out_sf = al_if(al_truthy(in_sf), [&]() { return xac_alloc_staging_file(base, ""); }, [&]() { return nullptr; });
  const auto err_sf = al_if(al_truthy(out_sf), [&]() { return xac_alloc_staging_file(base, ""); }, [&]() { return nullptr; });
  if (al_is_null(err_sf)) {
    (void)(xac_cleanup_source_stage(out_sf));
    (void)(xac_cleanup_source_stage(in_sf));
    return nullptr;
  } else {
    const auto sr = al_try([=]() -> AlVal {
      return proc_spawn(
        al_list(
          "/bin/sh",
          "-c",
          "exec \"$1\" --call xa-expand-module-private-macros-source --aln-file-arg \"$2\" --raw >\"$3\" 2>\"$4\"",
          "_",
          compiler,
          al_tail(in_sf),
          al_tail(out_sf),
          al_tail(err_sf)
        )
      );
    });
    if (al_eq(al_at_c<0>(sr), al_sym("ok"))) {
      return std::vector<AlVal>{al_at_c<1>(sr), in_sf, out_sf, err_sf, job};
    } else {
      (void)(xac_cleanup_source_stage(err_sf));
      (void)(xac_cleanup_source_stage(out_sf));
      (void)(xac_cleanup_source_stage(in_sf));
      return nullptr;
    }
  }
}

/// Spawn up to `lim` jobs from `jobs` concurrently; returns `(cons spawned-rev remaining-jobs)`.
// local
// effects: (!fs !exec !try)
[[nodiscard]] std::pair<std::vector<AlVal>, std::vector<std::vector<AlVal>>> xac_macro_spawn_batch(std::string compiler, std::vector<std::vector<AlVal>> jobs, int64_t lim, std::vector<AlVal> acc) {
  if (al_list_empty(jobs) || (lim <= int64_t{0})) {
    return std::pair<std::vector<AlVal>, std::vector<std::vector<AlVal>>>{acc, jobs};
  } else {
    const auto sp = xac_macro_spawn_par_job(compiler, al_head(jobs));
    return xac_macro_spawn_batch(
      compiler,
      al_tail(jobs),
      al_fx_sub(lim, int64_t{1}),
      al_cons(al_if(al_truthy(sp), [&]() { return al_cons(al_sym("par"), sp); }, [&]() { return al_cons(al_sym("seq"), al_head(jobs)); }), acc)
    );
  }
}

/// Wait for one spawned/fallback Tier-1 job, clean up staging files, and return `(cons idx expanded-src)`.
// local
// effects: (!fs !exec !try)
[[nodiscard]] std::pair<int64_t, std::string> xac_macro_wait_one(AlVal runner, AlVal ctx, AlVal item) {
  if (al_eq(al_head(item), al_sym("seq"))) {
    const auto job = al_tail(item);
    const auto part = al_at_c<1>(job);
    const auto src = al_tail(al_at_c<0>(part));
    const auto r = xac_macro_run_snapshot(
      runner,
      "xa-expand-module-private-macros-source",
      al_at_c<2>(job)
    );
    return std::pair<int64_t, std::string>{al_at_c<0>(job), xac_macro_finish_mod_run(
      ctx,
      src,
      al_at_c<1>(part),
      al_at_c<3>(job),
      al_at_c<4>(job),
      r
    )};
  } else {
    const auto sp = al_tail(item);
    const auto h = al_at_c<0>(sp);
    const auto in_sf = al_at_c<1>(sp);
    const auto out_sf = al_at_c<2>(sp);
    const auto err_sf = al_at_c<3>(sp);
    const auto job = al_at_c<4>(sp);
    const auto part = al_at_c<1>(job);
    const auto src = al_tail(al_at_c<0>(part));
    const auto wr = al_try([=]() -> AlVal {
      return proc_wait(h);
    });
    const auto rc = al_if(al_eq(al_at_c<0>(wr), al_sym("ok")), [&]() { return al_at_c<1>(wr); }, [&]() { return int64_t{1}; });
    const auto ro = al_try([=]() -> AlVal {
      return al_read_file(al_tail(out_sf));
    });
    const auto re = al_try([=]() -> AlVal {
      return al_read_file(al_tail(err_sf));
    });
    const auto out = al_if((al_eq(al_at_c<0>(ro), al_sym("ok")) && al_is_str(al_at_c<1>(ro))), [&]() { return al_at_c<1>(ro); }, [&]() { return ""; });
    const auto err = al_if((al_eq(al_at_c<0>(re), al_sym("ok")) && al_is_str(al_at_c<1>(re))), [&]() { return al_at_c<1>(re); }, [&]() { return ""; });
    (void)(xac_cleanup_source_stage(err_sf));
    (void)(xac_cleanup_source_stage(out_sf));
    (void)(xac_cleanup_source_stage(in_sf));
    return std::pair<int64_t, std::string>{al_at_c<0>(job), xac_macro_finish_mod_run(
      ctx,
      src,
      al_at_c<1>(part),
      al_at_c<3>(job),
      al_at_c<4>(job),
      al_list(rc, out, err)
    )};
  }
}

/// Run a wave of Tier-1 cache misses in parallel batches of up to 8 workers, returning `idx -> expanded-src` map.
// local
// effects: (!fs !exec !try)
[[nodiscard]] std::unordered_map<int64_t, std::string> xac_macro_run_wave(AlVal runner, AlVal ctx, std::vector<std::vector<AlVal>> jobs, std::unordered_map<int64_t, std::string> res_m) {
  if (al_list_empty(jobs)) {
    return res_m;
  } else if (al_list_empty(al_tail(jobs)) || (!al_is_null(al_head(runner)))) {
    const auto one = xac_macro_wait_one(runner, ctx, al_cons(al_sym("seq"), al_head(jobs)));
    return xac_macro_run_wave(
      runner,
      ctx,
      al_tail(jobs),
      al_put(res_m, al_head(one), al_tail(one))
    );
  } else {
    const auto sp = xac_macro_spawn_batch(al_tail(runner), jobs, int64_t{8}, {});
    const auto res2 = xac_macro_wait_batch(runner, ctx, al_reverse(al_head(sp)), res_m);
    return xac_macro_run_wave(runner, ctx, al_tail(sp), res2);
  }
}

/// Drain a spawned batch of Tier-1 jobs into `res-m`.
// local
// effects: (!fs !exec !try)
[[nodiscard]] std::unordered_map<int64_t, std::string> xac_macro_wait_batch(AlVal runner, AlVal ctx, std::vector<AlVal> items, std::unordered_map<int64_t, std::string> res_m) {
  if (al_list_empty(items)) {
    return res_m;
  } else {
    const auto one = xac_macro_wait_one(runner, ctx, al_head(items));
    return xac_macro_wait_batch(
      runner,
      ctx,
      al_tail(items),
      al_put(res_m, al_head(one), al_tail(one))
    );
  }
}

/// True when every import name in `imps` is present in `done-set`.
// local
[[nodiscard]] bool xac_mac_all_in_set_p(XacStrlist imps, XacStrset done_set) {
  if (al_is_null(imps)) {
    return true;
  } else if (al_has(done_set, al_head(imps))) {
    return xac_mac_all_in_set_p(al_tail(imps), done_set);
  } else {
    return false;
  }
}

/// Record a finished module `part` with final text `txt` into `(vec out-m clean-deps conflict-deps done-set)`.
// local
[[nodiscard]] std::vector<AlVal> xac_mac_record_done(int64_t idx, AlVal part, std::string txt, bool conflict, XacStrset amb_typs, std::unordered_map<int64_t, XacStrpair> out_m, std::unordered_map<std::string, AlVal> clean_deps, XacStrset conflict_deps, XacStrset done_set) {
  const auto item = al_at_c<0>(part);
  const auto next = al_if(al_eq(txt, al_tail(item)), [&]() { return item; }, [&]() { return al_cons(al_head(item), txt); });
  const auto mname = al_at_c<1>(part);
  const auto cdeps = al_if((conflict && al_is_str(mname)), [&]() { return al_put(conflict_deps, mname, true); }, [&]() { return conflict_deps; });
  const auto dset = al_if(al_is_str(mname), [&]() { return al_put(done_set, mname, true); }, [&]() { return done_set; });
  const auto clean = [&]() -> AlVal {
    if (al_truthy(al_at_c<3>(part)) &&
      al_is_str(mname) &&
      al_is_null(xac_may_have_defmacro_p(al_tail(next)))) {
      const auto dm = [&]() -> AlVal {
        if (al_len(amb_typs) > int64_t{0}) {
          return xac_mac_part_meta(
            al_tail(next),
            al_if(al_eq(txt, al_tail(item)), [&]() { return al_vec_get_or(part, int64_t{4}, nullptr); }, [&]() { return nullptr; }),
            amb_typs
          );
        } else {
          return nullptr;
        }
      }();
      return al_put(clean_deps, mname, std::vector<AlVal>{
        next,
        al_at_c<2>(part),
        dm,
        al_if(al_eq(txt, al_tail(item)), [&]() { return al_vec_get_or(part, int64_t{4}, nullptr); }, [&]() { return nullptr; }),
      });
    } else {
      return clean_deps;
    }
  }();
  return std::vector<AlVal>{al_put(out_m, idx, next), clean, cdeps, dset};
}

/// Scan remaining indexed non-entry parts for one topological wave: handle hits/skips/conflicts in-process and collect misses into `jobs`.
// local
// effects: (!fs !try)
[[nodiscard]] std::vector<AlVal> xac_mac_wave_step(AlVal ctx, std::vector<std::pair<int64_t, AlVal>> rem, AlVal amb, std::unordered_map<int64_t, XacStrpair> out_m, std::unordered_map<std::string, AlVal> clean_deps, XacStrset conflict_deps, XacStrset done_set, std::vector<std::vector<AlVal>> jobs, std::vector<std::pair<int64_t, AlVal>> later) {
  if (al_list_empty(rem)) {
    return std::vector<AlVal>{
      out_m,
      clean_deps,
      conflict_deps,
      done_set,
      al_reverse(jobs),
      al_reverse(later),
    };
  } else {
    const auto ip = al_head(rem);
    const auto idx = al_head(ip);
    const auto part = al_tail(ip);
    const auto item = al_at_c<0>(part);
    const auto src = al_tail(item);
    const auto imps = al_at_c<2>(part);
    if (!(xac_mac_all_in_set_p(imps, done_set))) {
      return xac_mac_wave_step(
        ctx,
        al_tail(rem),
        amb,
        out_m,
        clean_deps,
        conflict_deps,
        done_set,
        jobs,
        al_cons(ip, later)
      );
    } else {
      const auto has_mac = xac_may_have_defmacro_p(src);
      if (!al_truthy(has_mac)) {
        const auto st = xac_mac_record_done(
          idx,
          part,
          src,
          false,
          al_at_c<1>(amb),
          out_m,
          clean_deps,
          conflict_deps,
          done_set
        );
        return xac_mac_wave_step(
          ctx,
          al_tail(rem),
          amb,
          al_at_c<0>(st),
          al_at_c<1>(st),
          al_at_c<2>(st),
          al_at_c<3>(st),
          jobs,
          later
        );
      } else {
        const auto ires = xac_macro_module_input_ex(part, clean_deps, conflict_deps, amb);
        const auto input = al_if(al_is_pair(ires), [&]() { return al_head(ires); }, [&]() { return nullptr; });
        const auto conflict = al_or(
          al_eq(ires, al_sym("conflict")),
          [&]() -> AlVal {
            return (al_is_pair(ires) && xac_macro_part_conflicts_p(part, al_tail(ires), amb));
          }
        );
        if (al_truthy(conflict)) {
          const auto st = xac_mac_record_done(
            idx,
            part,
            src,
            true,
            al_at_c<1>(amb),
            out_m,
            clean_deps,
            conflict_deps,
            done_set
          );
          return xac_mac_wave_step(
            ctx,
            al_tail(rem),
            amb,
            al_at_c<0>(st),
            al_at_c<1>(st),
            al_at_c<2>(st),
            al_at_c<3>(st),
            jobs,
            later
          );
        } else {
          const auto entry = al_if(al_truthy(input), [&]() { return xac_macro_entry(ctx, "mod", xac_macro_key(ctx, "mod", input)); }, [&]() { return nullptr; });
          const auto hit = al_if(al_truthy(entry), [&]() { return xac_macro_read(entry); }, [&]() { return nullptr; });
          if (al_is_str(hit)) {
            const auto st = xac_mac_record_done(
              idx,
              part,
              hit,
              false,
              al_at_c<1>(amb),
              out_m,
              clean_deps,
              conflict_deps,
              done_set
            );
            return xac_mac_wave_step(
              ctx,
              al_tail(rem),
              amb,
              al_at_c<0>(st),
              al_at_c<1>(st),
              al_at_c<2>(st),
              al_at_c<3>(st),
              jobs,
              later
            );
          } else {
            const auto skip = xac_macro_entry(
              ctx,
              "skip",
              xac_macro_key(ctx, "skip", (al_truthy(input) ? al_str(input) : al_str(src)))
            );
            if (al_equal(xac_macro_read(skip), "skip")) {
              const auto st = xac_mac_record_done(
                idx,
                part,
                src,
                false,
                al_at_c<1>(amb),
                out_m,
                clean_deps,
                conflict_deps,
                done_set
              );
              return xac_mac_wave_step(
                ctx,
                al_tail(rem),
                amb,
                al_at_c<0>(st),
                al_at_c<1>(st),
                al_at_c<2>(st),
                al_at_c<3>(st),
                jobs,
                later
              );
            } else if (al_is_null(input) ||
              xac_macro_not_private_forms_p(src, al_vec_get_or(part, int64_t{4}, nullptr))) {
              (void)(xac_macro_publish(ctx, skip, "skip"));
              const auto st = xac_mac_record_done(
                idx,
                part,
                src,
                false,
                al_at_c<1>(amb),
                out_m,
                clean_deps,
                conflict_deps,
                done_set
              );
              return xac_mac_wave_step(
                ctx,
                al_tail(rem),
                amb,
                al_at_c<0>(st),
                al_at_c<1>(st),
                al_at_c<2>(st),
                al_at_c<3>(st),
                jobs,
                later
              );
            } else {
              return xac_mac_wave_step(
                ctx,
                al_tail(rem),
                amb,
                out_m,
                clean_deps,
                conflict_deps,
                done_set,
                al_cons(std::vector<AlVal>{idx, part, input, entry, skip}, jobs),
                later
              );
            }
          }
        }
      }
    }
  }
}

/// Commit completed parallel wave job outputs into `(vec out-m clean-deps conflict-deps done-set)`.
// local
[[nodiscard]] std::vector<AlVal> xac_mac_commit_wave(std::vector<std::vector<AlVal>> jobs, std::unordered_map<int64_t, std::string> res_m, XacStrset amb_typs, std::unordered_map<int64_t, XacStrpair> out_m, std::unordered_map<std::string, AlVal> clean_deps, XacStrset conflict_deps, XacStrset done_set) {
  if (al_list_empty(jobs)) {
    return std::vector<AlVal>{out_m, clean_deps, conflict_deps, done_set};
  } else {
    const auto job = al_head(jobs);
    const auto idx = al_at_c<0>(job);
    const auto part = al_at_c<1>(job);
    const auto txt = al_map_get_or(res_m, idx, al_tail(al_at_c<0>(part)));
    const auto st = xac_mac_record_done(
      idx,
      part,
      txt,
      false,
      amb_typs,
      out_m,
      clean_deps,
      conflict_deps,
      done_set
    );
    return xac_mac_commit_wave(
      al_tail(jobs),
      res_m,
      amb_typs,
      al_at_c<0>(st),
      al_at_c<1>(st),
      al_at_c<2>(st),
      al_at_c<3>(st)
    );
  }
}

/// Populate any remaining stalled wave items with their raw `(path . src)` pairs so `out-m` never has missing indices.
// local
[[nodiscard]] std::unordered_map<int64_t, XacStrpair> xac_mac_fill_raw(std::vector<std::pair<int64_t, AlVal>> rem, std::unordered_map<int64_t, XacStrpair> out_m) {
  if (al_list_empty(rem)) {
    return out_m;
  } else {
    const auto ip = al_head(rem);
    return xac_mac_fill_raw(al_tail(rem), al_put(out_m, al_head(ip), al_at_c<0>(al_tail(ip))));
  }
}

/// Execute Tier-1 private-macro pre-expansion in parallel topological waves while preserving exact bundle order.
// local
// effects: (!fs !exec !try)
[[nodiscard]] std::unordered_map<int64_t, XacStrpair> xac_macro_modules_waves(AlVal runner, AlVal ctx, std::vector<std::pair<int64_t, AlVal>> rem, AlVal amb, std::unordered_map<int64_t, XacStrpair> out_m, std::unordered_map<std::string, AlVal> clean_deps, XacStrset conflict_deps, XacStrset done_set) {
  if (al_list_empty(rem)) {
    return out_m;
  } else {
    const auto ws = xac_mac_wave_step(ctx, rem, amb, out_m, clean_deps, conflict_deps, done_set, {}, {});
    const auto jobs = al_at_c<4>(ws);
    const auto later = al_at_c<5>(ws);
    if (al_is_null(jobs)) {
      if (al_is_null(later) || (al_len(later) == al_len(rem))) {
        return xac_mac_fill_raw(later, al_at_c<0>(ws));
      } else {
        return xac_macro_modules_waves(
          runner,
          ctx,
          later,
          amb,
          al_at_c<0>(ws),
          al_at_c<1>(ws),
          al_at_c<2>(ws),
          al_at_c<3>(ws)
        );
      }
    } else {
      const auto res_m = xac_macro_run_wave(runner, ctx, jobs, {});
      const auto st = xac_mac_commit_wave(
        jobs,
        res_m,
        al_at_c<1>(amb),
        al_at_c<0>(ws),
        al_at_c<1>(ws),
        al_at_c<2>(ws),
        al_at_c<3>(ws)
      );
      return xac_macro_modules_waves(
        runner,
        ctx,
        later,
        amb,
        al_at_c<0>(st),
        al_at_c<1>(st),
        al_at_c<2>(st),
        al_at_c<3>(st)
      );
    }
  }
}

/// Index non-entry parts as `(idx . part)` and return `(cons indexed-non-entry entry-pair)`.
// local
[[nodiscard]] std::pair<std::vector<std::pair<int64_t, AlVal>>, XacStrpair> xac_mac_index_non_entry(std::vector<AlVal> parts, int64_t idx, std::vector<std::pair<int64_t, AlVal>> acc) {
  if (al_list_empty(al_tail(parts))) {
    return std::pair<std::vector<std::pair<int64_t, AlVal>>, XacStrpair>{al_reverse(acc), al_at_c<0>(al_head(parts))};
  } else {
    return xac_mac_index_non_entry(
      al_tail(parts),
      al_fx_add(idx, int64_t{1}),
      al_cons(al_cons(idx, al_head(parts)), acc)
    );
  }
}

/// Rebuild ordered `(list xac-StrPair)` from `out-m` (`0..n-1`) plus trailing `entry-item`.
// local
[[nodiscard]] std::vector<XacStrpair> xac_mac_collect_ordered(int64_t idx, int64_t n, std::unordered_map<int64_t, XacStrpair> out_m, XacStrpair entry_item, std::vector<XacStrpair> acc) {
  if (idx >= n) {
    return al_reverse(al_cons(entry_item, acc));
  } else {
    return xac_mac_collect_ordered(
      al_fx_add(idx, int64_t{1}),
      n,
      out_m,
      entry_item,
      al_cons(al_get(out_m, idx), acc)
    );
  }
}

/// Preserve bundle order and index preceding macro-free modules, bypassing Tier 1 without publishing `skip_` when
/// caller top-level names overlap free compile-time references of the target's macros or its type/pattern scopes.
// local
// effects: (!fs !exec !try)
[[nodiscard]] std::vector<XacStrpair> xac_macro_modules_loop(AlVal runner, AlVal ctx, std::vector<AlVal> parts, AlVal amb) {
  const auto ix = xac_mac_index_non_entry(parts, int64_t{0}, {});
  const auto non_entry = al_head(ix);
  const auto entry_item = al_tail(ix);
  const auto out_m = xac_macro_modules_waves(runner, ctx, non_entry, amb, {}, {}, AlMap{}, AlMap{});
  return xac_mac_collect_ordered(int64_t{0}, al_len(non_entry), out_m, entry_item, {});
}

/// Run Tier-1 private-macro pre-expansion over `resolved` bundle records and return `#(ctx mac-runner entry-txt work-src)`.
// local
// effects: (!fs !exec !try)
[[nodiscard]] std::vector<AlVal> xac_finish_bundle_macros(XacOpts opts, std::string self_dir, AlVal runner, AlVal pre_comp, std::vector<AlVal> resolved, std::vector<XacStrpair> pairs) {
  const auto mac_runner = [&]() -> AlVal {
    if (xac_macro_cache_enabled_p(opts) && xac_macro_pairs_p(pairs)) {
      if (al_truthy(runner)) {
        return runner;
      } else {
        const auto r = xac_resolve_compiler(opts, self_dir);
        if (al_truthy(al_head(r))) {
          return al_cons(nullptr, al_tail(r));
        } else {
          return nullptr;
        }
      }
    } else {
      return nullptr;
    }
  }();
  const auto ctx = al_if(al_truthy(mac_runner), [&]() { return xac_macro_context_with(opts, al_tail(mac_runner), pre_comp); }, [&]() { return nullptr; });
  const auto amb = al_if(al_truthy(ctx), [&]() { return xac_macro_ambient_scope(resolved, AlMap{}, AlMap{}, AlMap{}); }, [&]() { return nullptr; });
  const auto parts = al_if(al_truthy(amb), [&]() { return xac_macro_modules_loop(mac_runner, ctx, resolved, amb); }, [&]() { return pairs; });
  const auto src = xac_concat_pair_contents_loop(parts, nullptr);
  const auto entry_txt = al_tail(al_head(al_reverse(pairs)));
  return std::vector<AlVal>{ctx, mac_runner, entry_txt, src};
}

/// Materialize imports with optional precomputed `--mod-cache` meta context `pre-mc`, precomputed compiler fingerprint `pre-comp`,
/// `stage-p` (when nil, defers Tier-1 macro expansion and returns `('raw . #(resolved pairs raw-src))`), and `keep-direct-src`
/// (when true, returns `('direct-fast . (entry-path . src))` for standalone files so callers avoid re-reading `entry-path`).
// local
// effects: (!fs !exec !try)
[[nodiscard]] XacTagged<AlVal> xac_prepare_bundle_src_opt(XacOpts opts, std::string entry_path, bool lib_ok, std::string self_dir, AlVal runner, AlVal pre_mc, AlVal pre_comp, bool stage_p, bool keep_direct_src) {
  const auto dres = xac_resolve_entry_deps_info_mc(opts, entry_path, lib_ok, pre_mc);
  if (al_eq(al_head(dres), al_sym("err"))) {
    return dres;
  } else if (al_eq(al_head(dres), al_sym("direct"))) {
    if (!stage_p) {
      return al_cons(al_sym("direct-src"), al_tail(dres));
    } else if (keep_direct_src) {
      return al_cons(al_sym("direct-fast"), al_tail(dres));
    } else {
      return al_cons(al_sym("direct"), entry_path);
    }
  } else {
    const auto resolved = al_tail(dres);
    const auto pairs = xac_dep_source_pairs(resolved, {});
    if (!stage_p) {
      return al_cons(al_sym("raw"), std::vector<AlVal>{resolved, pairs, xac_concat_pair_contents_loop(pairs, nullptr)});
    } else {
      const auto mv = xac_finish_bundle_macros(opts, self_dir, runner, pre_comp, resolved, pairs);
      return xac_let_ok_with(
        e(al_cons(al_sym("err"), e)),
        stage(xac_stage_source(al_at_c<3>(mv)))(),
        al_cons(al_sym("bundled"), al_cons(std::vector<AlVal>{stage, al_at_c<0>(mv), al_at_c<1>(mv), al_at_c<2>(mv)}, al_tail(stage)))
      );
    }
  }
}

/// Materialize imports with optional precomputed `--mod-cache` meta context `pre-mc`, precomputed compiler fingerprint `pre-comp`,
/// and `stage-p` (when nil, defers Tier-1 macro expansion and returns `('raw . #(resolved pairs raw-src))` for zero-macro Layer-3 hits).
// local
// effects: (!fs !exec !try)
[[nodiscard]] XacTagged<AlVal> xac_prepare_bundle_src_ex(XacOpts opts, std::string entry_path, bool lib_ok, std::string self_dir, AlVal runner, AlVal pre_mc, AlVal pre_comp, bool stage_p) {
  return xac_prepare_bundle_src_opt(
    opts,
    entry_path,
    lib_ok,
    self_dir,
    runner,
    pre_mc,
    pre_comp,
    stage_p,
    false
  );
}

/// Materialize imports and carry one cache context through both expansion tiers. The bundle record is
/// (vec stage ctx mac-runner entry-text): entry-text is the in-memory entry source the bundle ends with, so
/// `--verify` can tell entry modules from library modules without re-reading the entry file.
// local
// effects: (!fs !exec !try)
[[nodiscard]] XacTagged<AlVal> xac_prepare_bundled_file_ex(XacOpts opts, std::string entry_path, bool lib_ok, std::string self_dir, AlVal runner) {
  return xac_prepare_bundle_src_ex(
    opts,
    entry_path,
    lib_ok,
    self_dir,
    runner,
    al_sym("probe"),
    nullptr,
    true
  );
}

/// Return a self-contained entry directly or snapshot resolved imports for source tooling.
// effects: (!fs !exec !try)
[[nodiscard]] XacTagged<AlVal> xac_prepare_bundled_file(XacOpts opts, std::string entry_path, std::string self_dir) {
  return xac_prepare_bundled_file_ex(opts, entry_path, false, self_dir, nullptr);
}

/// Release only the staging snapshot, not the cache context or any of its entries.
// effects: (!fs !exec !try)
[[nodiscard]] AlVal xac_cleanup_bundle(AlVal bpair) {
  if (al_truthy(bpair)) {
    return xac_cleanup_source_stage(al_at_c<0>(al_head(bpair)));
  } else {
    return nullptr;
  }
}

