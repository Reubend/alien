// [Alien pure view (cpp) | 228 fns, 0 structs | 0 effectful]
// effects: pmap=1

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
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}

[[nodiscard]] bool xa_air_reserved_clause_p(auto hd);
[[nodiscard]] AlVal xa_air_guard_kind_p(auto k);
[[nodiscard]] AlVal xa_air_entry_aliases_ok_p(auto xs);
[[nodiscard]] AlVal xa_air_wproof_h_ops_p(auto blocks, auto b);
[[nodiscard]] AlVal xa_air_wproof_h_insts_p(auto insts, auto i);
[[nodiscard]] AlVal xa_air_wproof_blk_errs(auto blocks, auto b, auto l_p, auto fname, auto acc);
[[nodiscard]] AlVal xa_air_wproof_ps_errs(auto ps, auto all, auto ok_place, auto l_p, auto fname, auto acc);
[[nodiscard]] AlVal xa_air_wproof_fs_errs(auto fs, auto all, auto ok_place, auto l_p, auto fname, auto acc);
[[nodiscard]] AlVal xa_air_wproof_peers_in_p(auto ts, auto ps);
[[nodiscard]] AlVal xa_air_wproof_param_named_p(auto ps, auto n);
[[nodiscard]] AlVal xa_air_wproof_inst_errs(auto insts, auto i, auto fname, auto acc);
[[nodiscard]] AlVal xa_air_wproof_nt_p(auto x, auto k);
[[nodiscard]] AlVal xa_air_wproof_nt_loop(auto stk, auto k);
[[nodiscard]] AlVal xa_air_wproof_pd_ps_p(auto ps, auto vt);
[[nodiscard]] AlVal xa_air_wproof_pd_fs_p(auto fs, auto vt);
[[nodiscard]] AlVal xa_air_wproof_pd_blks_p(auto blocks, auto b, auto vt);
[[nodiscard]] AlVal xa_air_wproof_pd_ps(auto ps, auto vt, auto acc);
[[nodiscard]] AlVal xa_air_wproof_pd_fs(auto fs, auto vt, auto acc);
[[nodiscard]] AlVal xa_air_wproof_pd_blks(auto blocks, auto b, auto vt, auto acc);
[[nodiscard]] AlVal xa_air_wproof_parse_fact(auto hd, auto form);
[[nodiscard]] AlVal xa_air_wproof_parse_terms(auto xs, auto acc);
[[nodiscard]] AlVal xa_air_wproof_fmt_fact(auto f);
[[nodiscard]] AlVal xa_air_wproof_fmt_claim(auto f);
[[nodiscard]] AlVal xa_air_wproof_fmt_named(auto ts, auto acc);
[[nodiscard]] AlVal xa_air_wproof_fmt_idx(auto ts, auto acc);
[[nodiscard]] AlVal xa_air_wproof_fmt_clause(auto v);
[[nodiscard]] AlVal xa_air_wproof_fmt_ops(auto xs, auto acc);
[[nodiscard]] AlVal xa_air_wproof_fmt_wits(auto ws, auto acc);
[[nodiscard]] AlVal xa_air_wproof_fmt_body(auto x);
[[nodiscard]] AlVal xa_air_wproof_fmt_entry(auto es, auto acc);
[[nodiscard]] AlVal xa_air_wproof_st_sites(auto blocks, auto b, auto wits, auto acc);
[[nodiscard]] AlVal xa_air_wproof_st_isites(auto insts, auto i, auto b, auto wits, auto acc);
[[nodiscard]] AlVal xa_air_wproof_st_call_p(auto op, auto args);
[[nodiscard]] AlVal xa_air_wproof_st_strip_blks(auto blocks, auto b, auto acc);
[[nodiscard]] AlVal xa_air_wproof_st_first_call(auto ts);
[[nodiscard]] AlVal xa_air_wproof_st_callee_twin();
[[nodiscard]] AlVal xa_air_wproof_st_site_attrs(auto fn);
[[nodiscard]] AlVal xa_air_wproof_st_relied(auto fns, auto tbl);
[[nodiscard]] AlVal xa_air_r2u_base_free_p(int64_t j, int64_t lim, auto pfx, auto vkeys, auto bkeys, auto vt, auto bi);
[[nodiscard]] AlVal xa_air_r2u_keep_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, int64_t pre_bid, auto npblk, auto drop_m, auto acc);
[[nodiscard]] AlVal xa_air_r2m_merge_map(auto ks, auto src, auto dst);
[[nodiscard]] AlVal xa_air_r2rl_is_param_p(auto vnm, auto ps);
[[nodiscard]] int64_t xa_air_r2rl_param_of(auto vnm, auto ps, auto i0, auto ichk, int64_t i);
[[nodiscard]] AlVal xa_air_r2rl_sub_insts(std::vector<AlVal> insts, auto sm);
[[nodiscard]] AlVal xa_air_r2rl_sub_loop(std::vector<AlVal> insts, int64_t i, int64_t n, auto sm, auto acc);
[[nodiscard]] AlVal xa_air_r2eq_targs(auto ops, auto bi, auto acc);
[[nodiscard]] AlVal xa_air_r2eq_insts_has(std::vector<AlVal> insts, int64_t i, int64_t n, auto v, int64_t k);

/// Parses an S-expression scalar or (v/vec elem lanes) vector type into canonical AIR representation.
[[nodiscard]] AlVal xa_air_parse_type(auto form) {
  if (al_is_sym(form)) {
    const auto s = al_str(form);
    if (al_truthy(xa_air_type_valid_p(s))) {
      return xa_air_ok(s);
    } else {
      return xa_air_err(al_cat("air-parse: invalid type ", s));
    }
  } else if (al_is_str(form)) {
    if (al_truthy(xa_air_type_valid_p(form))) {
      return xa_air_ok(form);
    } else {
      return xa_air_err(al_cat("air-parse: invalid type ", form));
    }
  } else if (al_is_pair(form) &&
    al_truthy(xa_air_proper_list_p(form)) &&
    al_equal(xa_list_len(form), int64_t{3})) {
    const auto hd = xa_air_ident_str(al_head(form));
    const auto el = xa_air_ident_str(al_nth(int64_t{1}, form));
    const auto lanes = al_nth(int64_t{2}, form);
    if ((al_equal(hd, "v") || al_equal(hd, "vec")) && al_is_str(el)) {
      const auto vty = al_list(al_sym("vec"), el, lanes);
      if (al_truthy(xa_air_type_valid_p(vty))) {
        return xa_air_ok(vty);
      } else {
        return xa_air_err("air-parse: invalid vector type");
      }
    } else {
      return xa_air_err("air-parse: invalid type form");
    }
  } else {
    return xa_air_err("air-parse: invalid type form");
  }
}

/// Parses an S-expression refinement fact (fix, kind, tag, range, len-of, len-is, len-class, the W13-C claims
/// `len-lin` / `shape`, etc.) with domain validation; the internal `cert` wrapper is rejected.
[[nodiscard]] AlVal xa_air_parse_fact(auto form) {
  if (al_is_sym(form)) {
    const auto s = al_str(form);
    if (al_truthy(xa_air_fact_valid_p(s))) {
      return xa_air_ok(s);
    } else {
      return xa_air_err(al_cat("air-parse: invalid fact ", s));
    }
  } else if (al_is_str(form)) {
    if (al_truthy(xa_air_fact_valid_p(form))) {
      return xa_air_ok(form);
    } else {
      return xa_air_err(al_cat("air-parse: invalid fact ", form));
    }
  } else if (al_is_pair(form) && al_truthy(xa_air_proper_list_p(form))) {
    const auto hd = xa_air_ident_str(al_head(form));
    const auto n = xa_list_len(form);
    if (al_equal(hd, "kind") && al_equal(n, int64_t{2})) {
      const auto k = xa_air_ident_str(al_nth(int64_t{1}, form));
      if (al_is_str(k) && (al_equal(k, "list") || (!al_is_null(xa_air_kind_info(k))))) {
        return xa_air_ok(al_list("kind", k));
      } else {
        return xa_air_err("air-parse: invalid kind in fact");
      }
    } else if (al_equal(hd, "tag") && al_equal(n, int64_t{2})) {
      const auto tg = al_nth(int64_t{1}, form);
      if (al_is_int(tg) && (tg >= int64_t{0}) && (tg <= int64_t{7})) {
        return xa_air_ok(al_list("tag", tg));
      } else {
        return xa_air_err("air-parse: invalid tag in fact");
      }
    } else if (al_equal(hd, "range") && al_equal(n, int64_t{3})) {
      const auto lo = al_nth(int64_t{1}, form);
      const auto hi = al_nth(int64_t{2}, form);
      if (al_is_int(lo) && al_is_int(hi) && (lo <= hi)) {
        return xa_air_ok(al_list("range", lo, hi));
      } else {
        return xa_air_err("air-parse: invalid range in fact");
      }
    } else if (al_equal(hd, "len-of") && al_equal(n, int64_t{2})) {
      const auto vn = xa_air_val_ident_str(al_nth(int64_t{1}, form));
      if (al_is_str(vn)) {
        return xa_air_ok(al_list("len-of", vn));
      } else {
        return xa_air_err("air-parse: invalid len-of in fact");
      }
    } else if ((al_equal(hd, "len-is") || al_equal(hd, "len-class")) && al_equal(n, int64_t{2})) {
      const auto f = al_list(
        hd,
        al_if(al_equal(hd, "len-is"), [&]() { return al_nth(int64_t{1}, form); }, [&]() { return xa_air_ident_str(al_nth(int64_t{1}, form)); })
      );
      if (al_truthy(xa_air_fact_valid_p(f))) {
        return xa_air_ok(f);
      } else {
        return xa_air_err(al_cat("air-parse: invalid ", al_cat(hd, " in fact")));
      }
    } else if (al_equal(hd, "len-lin") || al_equal(hd, "shape") || al_equal(hd, "cert")) {
      return xa_air_wproof_parse_fact(hd, form);
    } else {
      return xa_air_err("air-parse: invalid fact form");
    }
  } else {
    return xa_air_err("air-parse: invalid fact form");
  }
}

/// Tail-recursively parses a list of refinement facts, short-circuiting on the first error.
[[nodiscard]] AlVal xa_air_parse_facts_loop(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return xa_air_ok(al_reverse(acc));
  } else {
    const auto fr = xa_air_parse_fact(al_head(xs));
    if (al_truthy(xa_air_err_p(fr))) {
      return fr;
    } else {
      return xa_air_parse_facts_loop(al_tail(xs), al_cons(al_tail(fr), acc));
    }
  }
}

/// Parses a function or block parameter (bare name defaulting to val, or typed with optional facts).
[[nodiscard]] AlVal xa_air_parse_param(auto form) {
  if (al_is_sym(form)) {
    const auto nm = xa_air_val_ident_str(form);
    if (al_is_null(nm)) {
      return xa_air_err("air-parse: invalid param name");
    } else {
      return xa_air_ok(al_list(nm, "val", nullptr));
    }
  } else if (al_is_pair(form) &&
    al_truthy(xa_air_proper_list_p(form)) &&
    (xa_list_len(form) >= int64_t{2})) {
    const auto nm = xa_air_val_ident_str(al_head(form));
    if (al_is_null(nm)) {
      return xa_air_err("air-parse: param name must be non-empty symbol or string (not t)");
    } else {
      const auto tr = xa_air_parse_type(al_nth(int64_t{1}, form));
      if (al_truthy(xa_air_err_p(tr))) {
        return tr;
      } else {
        const auto rest = al_tail(al_tail(form));
        if (al_is_null(rest)) {
          return xa_air_ok(al_list(nm, al_tail(tr), nullptr));
        } else if (al_is_null(al_tail(rest))) {
          const auto f1 = al_head(rest);
          if (al_is_null(f1)) {
            return xa_air_ok(al_list(nm, al_tail(tr), nullptr));
          } else {
            const auto sfr = xa_air_parse_fact(f1);
            if (!al_truthy(xa_air_err_p(sfr))) {
              return xa_air_ok(al_list(nm, al_tail(tr), al_list(al_tail(sfr))));
            } else if (al_is_pair(f1) && al_truthy(xa_air_proper_list_p(f1))) {
              const auto lfr = xa_air_parse_facts_loop(f1, nullptr);
              if (al_truthy(xa_air_err_p(lfr))) {
                return lfr;
              } else {
                return xa_air_ok(al_list(nm, al_tail(tr), al_tail(lfr)));
              }
            } else {
              return sfr;
            }
          }
        } else {
          const auto fr = xa_air_parse_facts_loop(rest, nullptr);
          if (al_truthy(xa_air_err_p(fr))) {
            return fr;
          } else {
            return xa_air_ok(al_list(nm, al_tail(tr), al_tail(fr)));
          }
        }
      }
    }
  } else {
    return xa_air_err("air-parse: malformed parameter");
  }
}

/// Tail-recursively parses a parameter list into canonical (name type facts) entries.
[[nodiscard]] AlVal xa_air_parse_params_loop(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return xa_air_ok(al_reverse(acc));
  } else {
    const auto pr = xa_air_parse_param(al_head(xs));
    if (al_truthy(xa_air_err_p(pr))) {
      return pr;
    } else {
      return xa_air_parse_params_loop(al_tail(xs), al_cons(al_tail(pr), acc));
    }
  }
}

/// Rejects duplicate SSA value names within a parameter list using a balanced string map.
[[nodiscard]] AlVal xa_air_check_dup_params_loop(auto ps, auto seen) {
  if (al_is_null(ps)) {
    return xa_air_ok(true);
  } else {
    const auto nm = al_nth(int64_t{0}, al_head(ps));
    if (al_truthy(xa_sb_has_p(nm, seen))) {
      return xa_air_err(al_cat("air-parse: duplicate SSA value ", nm));
    } else {
      return xa_air_check_dup_params_loop(al_tail(ps), xa_sb_put(nm, true, seen));
    }
  }
}

/// Tail-recursively parses a function's return type signature list.
[[nodiscard]] AlVal xa_air_parse_rets_loop(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return xa_air_ok(al_reverse(acc));
  } else {
    const auto tr = xa_air_parse_type(al_head(xs));
    if (al_truthy(xa_air_err_p(tr))) {
      return tr;
    } else {
      return xa_air_parse_rets_loop(al_tail(xs), al_cons(al_tail(tr), acc));
    }
  }
}

/// Folds a list of effect names or integer masks into a validated 9-bit effect bitmask.
[[nodiscard]] AlVal xa_air_parse_effs_loop(auto xs, auto mask) {
  if (al_is_null(xs)) {
    return xa_air_ok(mask);
  } else {
    const auto x = al_head(xs);
    if (al_is_int(x)) {
      if ((x >= int64_t{0}) && (x <= int64_t{511})) {
        return xa_air_parse_effs_loop(al_tail(xs), (mask | x));
      } else {
        return xa_air_err("air-parse: effect mask out of range 0..511");
      }
    } else {
      const auto s = xa_air_ident_str(x);
      if (al_is_null(s)) {
        return xa_air_err("air-parse: invalid effect entry");
      } else {
        const auto b = xa_air_eff_bit(s);
        if (al_equal(b, int64_t{0})) {
          return xa_air_err(al_cat("air-parse: unknown effect ", s));
        } else {
          return xa_air_parse_effs_loop(al_tail(xs), (mask | b));
        }
      }
    }
  }
}

/// Folds a list of capability names or integer masks into a validated 10-bit capability bitmask (0..1023).
[[nodiscard]] AlVal xa_air_parse_caps_loop(auto xs, auto mask) {
  if (al_is_null(xs)) {
    return xa_air_ok(mask);
  } else {
    const auto x = al_head(xs);
    if (al_is_int(x)) {
      if ((x >= int64_t{0}) && (x <= int64_t{1023})) {
        return xa_air_parse_caps_loop(al_tail(xs), (mask | x));
      } else {
        return xa_air_err("air-parse: cap mask out of range 0..1023");
      }
    } else {
      const auto s = xa_air_ident_str(x);
      if (al_is_null(s)) {
        return xa_air_err("air-parse: invalid cap entry");
      } else {
        const auto b = xa_air_cap_bit(s);
        if (al_equal(b, int64_t{0})) {
          return xa_air_err(al_cat("air-parse: unknown cap ", s));
        } else {
          return xa_air_parse_caps_loop(al_tail(xs), (mask | b));
        }
      }
    }
  }
}

/// Canonicalizes textual special floating-point literals (inf, +inf, -inf, nan).
[[nodiscard]] AlVal xa_air_special_float_str(auto s) {
  const auto low = al_string_downcase(s);
  if (al_equal(low, "inf") || al_equal(low, "+inf")) {
    return "inf";
  } else if (al_equal(low, "-inf")) {
    return "-inf";
  } else if (al_equal(low, "nan")) {
    return "nan";
  } else {
    return nullptr;
  }
}

/// Parses an (f ...) float immediate payload, accepting numbers, hex bit patterns, and special floats.
[[nodiscard]] AlVal xa_air_parse_operand_f(auto v) {
  if (al_is_f64(v)) {
    return xa_air_ok(al_list(al_sym("imm-f"), al_str(v)));
  } else if (al_is_int(v)) {
    return xa_air_ok(al_list(al_sym("imm-f"), al_str(al_f64(v))));
  } else if (al_is_sym(v)) {
    const auto s = al_str(v);
    if (al_truthy(xa_air_hex_imm_p(s))) {
      return xa_air_ok(al_list(al_sym("imm-f"), s));
    } else {
      const auto sp = xa_air_special_float_str(s);
      if (al_is_str(sp)) {
        return xa_air_ok(al_list(al_sym("imm-f"), sp));
      } else {
        return xa_air_err(al_cat("air-parse: invalid (f ...) float literal ", s));
      }
    }
  } else if (al_is_str(v)) {
    if (al_truthy(xa_air_hex_imm_p(v))) {
      return xa_air_ok(al_list(al_sym("imm-f"), v));
    } else if (al_truthy(xa_std_fl_lit_p(v))) {
      return xa_air_ok(al_list(al_sym("imm-f"), al_str(al_f64(v))));
    } else {
      const auto sp = xa_air_special_float_str(v);
      if (al_is_str(sp)) {
        return xa_air_ok(al_list(al_sym("imm-f"), sp));
      } else {
        return xa_air_err(al_cat("air-parse: invalid (f ...) float literal ", v));
      }
    }
  } else {
    return xa_air_err("air-parse: invalid (f ...) operand");
  }
}

/// Parses a non-block-ref AIR operand (literals, SSA vars, and tagged immediate forms).
[[nodiscard]] AlVal xa_air_parse_simple_operand(auto form) {
  if (al_is_null(form)) {
    return xa_air_ok(al_list(al_sym("imm-nil")));
  } else if (al_equal(form, true)) {
    return xa_air_ok(al_list(al_sym("imm-t")));
  } else if (al_is_sym(form)) {
    const auto s = al_str(form);
    if (al_len(s) > int64_t{0}) {
      return xa_air_ok(al_list(al_sym("var"), s));
    } else {
      return xa_air_err("air-parse: empty var name");
    }
  } else if (al_is_int(form)) {
    return xa_air_ok(al_list(al_sym("imm-i"), form));
  } else if (al_is_f64(form)) {
    return xa_air_ok(al_list(al_sym("imm-f"), al_str(form)));
  } else if (al_is_str(form)) {
    return xa_air_ok(al_list(al_sym("imm-str"), form));
  } else if (al_is_pair(form) && al_truthy(xa_air_proper_list_p(form))) {
    const auto hd = xa_air_ident_str(al_head(form));
    const auto n = xa_list_len(form);
    if (al_equal(hd, "i") && al_equal(n, int64_t{2}) && al_is_int(al_nth(int64_t{1}, form))) {
      return xa_air_ok(al_list(al_sym("imm-i"), al_nth(int64_t{1}, form)));
    } else if (al_equal(hd, "f") && al_equal(n, int64_t{2})) {
      return xa_air_parse_operand_f(al_nth(int64_t{1}, form));
    } else if (al_equal(hd, "sym") && al_equal(n, int64_t{2})) {
      const auto v = al_nth(int64_t{1}, form);
      if (al_is_sym(v)) {
        return xa_air_ok(al_list(al_sym("imm-sym"), al_str(v)));
      } else if (al_is_str(v)) {
        return xa_air_ok(al_list(al_sym("imm-sym"), al_string_downcase(v)));
      } else {
        return xa_air_err("air-parse: invalid (sym ...) operand");
      }
    } else if (al_equal(hd, "str") && al_equal(n, int64_t{2}) && al_is_str(al_nth(int64_t{1}, form))) {
      return xa_air_ok(al_list(al_sym("imm-str"), al_nth(int64_t{1}, form)));
    } else if (al_equal(hd, "data") && al_equal(n, int64_t{2})) {
      const auto lbl = xa_air_ident_str(al_nth(int64_t{1}, form));
      if (al_is_null(lbl)) {
        return xa_air_err("air-parse: invalid (data ...) operand");
      } else {
        return xa_air_ok(al_list(al_sym("imm-data"), lbl));
      }
    } else if (al_equal(hd, "type") && al_equal(n, int64_t{2})) {
      const auto tr = xa_air_parse_type(al_nth(int64_t{1}, form));
      if (al_truthy(xa_air_err_p(tr))) {
        return tr;
      } else {
        return xa_air_ok(al_list(al_sym("imm-type"), al_tail(tr)));
      }
    } else if (al_equal(hd, "kind") && al_equal(n, int64_t{2})) {
      const auto k = xa_air_ident_str(al_nth(int64_t{1}, form));
      if (al_truthy(xa_air_guard_kind_p(k))) {
        return xa_air_ok(al_list(al_sym("imm-kind"), k));
      } else {
        return xa_air_err("air-parse: unknown kind in (kind ...)");
      }
    } else if (al_equal(hd, "fact") && al_equal(n, int64_t{2})) {
      const auto fr = xa_air_parse_fact(al_nth(int64_t{1}, form));
      if (al_truthy(xa_air_err_p(fr))) {
        return fr;
      } else {
        return xa_air_ok(al_list(al_sym("imm-fact"), al_tail(fr)));
      }
    } else if (al_equal(hd, "blk")) {
      return xa_air_err("air-parse: nested (blk ...) not allowed inside block-ref args");
    } else if (al_equal(hd, "v") || al_equal(hd, "vec")) {
      const auto tr = xa_air_parse_type(form);
      if (al_truthy(xa_air_err_p(tr))) {
        return tr;
      } else {
        return xa_air_ok(al_list(al_sym("imm-type"), al_tail(tr)));
      }
    } else {
      return xa_air_err("air-parse: malformed operand form");
    }
  } else {
    return xa_air_err("air-parse: malformed operand");
  }
}

/// Tail-recursively parses the argument operands passed to a block target reference.
[[nodiscard]] AlVal xa_air_parse_blk_ref_args(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return xa_air_ok(al_reverse(acc));
  } else {
    const auto or1 = xa_air_parse_simple_operand(al_head(xs));
    if (al_truthy(xa_air_err_p(or1))) {
      return or1;
    } else {
      return xa_air_parse_blk_ref_args(al_tail(xs), al_cons(al_tail(or1), acc));
    }
  }
}

/// Parses a block jump target as either a bare label or (label arg...) carrying block arguments.
[[nodiscard]] AlVal xa_air_parse_blk_ref(auto form) {
  if (al_is_sym(form) || al_is_str(form)) {
    const auto bn = xa_air_ident_str(form);
    if (al_is_null(bn)) {
      return xa_air_err("air-parse: block ref name must be non-empty symbol or string");
    } else {
      return xa_air_ok(al_list(al_sym("blk-ref"), bn, nullptr));
    }
  } else if (al_is_pair(form) && al_truthy(xa_air_proper_list_p(form))) {
    const auto bn = xa_air_ident_str(al_head(form));
    if (al_is_null(bn)) {
      return xa_air_err("air-parse: block ref name must be non-empty symbol or string");
    } else {
      const auto ar = xa_air_parse_blk_ref_args(al_tail(form), nullptr);
      if (al_truthy(xa_air_err_p(ar))) {
        return ar;
      } else {
        return xa_air_ok(al_list(al_sym("blk-ref"), bn, al_tail(ar)));
      }
    }
  } else {
    return xa_air_err("air-parse: malformed block ref");
  }
}

/// Parses any instruction operand, routing (blk ...) forms to block-ref parsing and others to simple operands.
[[nodiscard]] AlVal xa_air_parse_operand(auto form) {
  if (al_is_pair(form) &&
    al_truthy(xa_air_proper_list_p(form)) &&
    (xa_list_len(form) >= int64_t{2}) &&
    al_equal(xa_air_ident_str(al_head(form)), "blk")) {
    return xa_air_parse_blk_ref(al_tail(form));
  } else {
    return xa_air_parse_simple_operand(form);
  }
}

/// Tests whether an S-expression is a trailing metadata clause (facts, src, ord, reuse, cap, eff, attr).
[[nodiscard]] AlVal xa_air_clause_head_p(auto x) {
  if (al_is_pair(x) && al_truthy(xa_air_proper_list_p(x))) {
    const auto hd = xa_air_ident_str(al_head(x));
    return (al_equal(hd, "facts") ||
      al_equal(hd, "src") ||
      al_equal(hd, "ord") ||
      al_equal(hd, "reuse") ||
      al_equal(hd, "cap") ||
      al_equal(hd, "eff") ||
      al_equal(hd, "attr") ||
      xa_air_reserved_clause_p(hd));
  } else {
    return nullptr;
  }
}

/// Wave-13 internal trailing clauses: only the compiler creates them in memory, so parsed input must not carry them.
[[nodiscard]] bool xa_air_reserved_clause_p(auto hd) {
  return (al_equal(hd, "wproof") ||
    al_equal(hd, "wproof-body") ||
    al_equal(hd, "wproof-calls") ||
    al_equal(hd, "abi") ||
    al_equal(hd, "fma3") ||
    al_equal(hd, "f16c") ||
    al_equal(hd, "sse41") ||
    al_equal(hd, "fpre") ||
    al_equal(hd, "nz") ||
    al_equal(hd, "u32"));
}

/// Internal function attributes (`wproof-body`, `wproof-calls`, `fpre`, `h-final`, `mod-local`, `raw-mv`, `raw-f64-v2`,
/// `closed-world`, and the leaf clone compile's `leaf-nojt`), rejected in parsed input as atoms and as list heads since
/// `xa-air-v-has-tag-p` matches both shapes.
[[nodiscard]] bool xa_air_reserved_fn_attr_p(auto x) {
  const auto k = [&]() -> AlVal {
    if (al_is_pair(x) && al_truthy(xa_air_proper_list_p(x))) {
      return xa_air_ident_str(al_head(x));
    } else if (al_is_sym(x) || al_is_str(x)) {
      return xa_air_ident_str(x);
    } else {
      return nullptr;
    }
  }();
  return (al_equal(k, "h-final") ||
    al_equal(k, "wproof-body") ||
    al_equal(k, "wproof-calls") ||
    al_equal(k, "fpre") ||
    al_equal(k, "mod-local") ||
    al_equal(k, "raw-mv") ||
    al_equal(k, "raw-f64-v2") ||
    al_equal(k, "closed-world") ||
    al_equal(k, "leaf-nojt"));
}

/// Rejects (attr k v) keys that have dedicated first-class clause syntax.
[[nodiscard]] AlVal xa_air_reserved_attr_key_p(auto k) {
  return (al_equal(k, "ord") ||
    al_equal(k, "reuse") ||
    al_equal(k, "cap") ||
    al_equal(k, "eff") ||
    al_equal(k, "facts") ||
    al_equal(k, "src") ||
    xa_air_reserved_clause_p(k));
}

/// Checks whether an attribute alist already contains a key to detect duplicate clauses.
[[nodiscard]] AlVal xa_air_attr_has_key_p(auto attrs, auto k) {
  if (al_is_null(attrs)) {
    return nullptr;
  } else if (al_equal(al_nth(int64_t{0}, al_head(attrs)), k)) {
    return true;
  } else {
    return xa_air_attr_has_key_p(al_tail(attrs), k);
  }
}

/// Strips trailing metadata clauses off a reversed raw argument list, separating operands from clauses.
[[nodiscard]] AlVal xa_air_split_tail_clauses_loop(auto rev_xs, auto clauses) {
  if (al_is_pair(rev_xs) && al_truthy(xa_air_clause_head_p(al_head(rev_xs)))) {
    return xa_air_split_tail_clauses_loop(al_tail(rev_xs), al_cons(al_head(rev_xs), clauses));
  } else {
    return al_cons(al_reverse(rev_xs), clauses);
  }
}

/// Parses trailing instruction/terminator clauses into (facts src attrs), enforcing uniqueness and domains.
[[nodiscard]] AlVal xa_air_parse_clauses_loop(auto xs, auto facts, auto src, auto attrs) {
  if (al_is_null(xs)) {
    return xa_air_ok(al_list(facts, src, al_reverse(attrs)));
  } else {
    const auto cl = al_head(xs);
    if (!(al_is_pair(cl) && al_truthy(xa_air_proper_list_p(cl)))) {
      return xa_air_err("air-parse: malformed trailing clause");
    } else {
      const auto hd = xa_air_ident_str(al_head(cl));
      const auto n = xa_list_len(cl);
      if (xa_air_reserved_clause_p(hd)) {
        return xa_air_err(xa_cat3("air-parse: reserved (", hd, " ...) clause"));
      } else if (al_equal(hd, "facts")) {
        const auto fr = xa_air_parse_facts_loop(al_tail(cl), nullptr);
        if (al_truthy(xa_air_err_p(fr))) {
          return fr;
        } else {
          return xa_air_parse_clauses_loop(al_tail(xs), xa_append_fast(facts, al_tail(fr)), src, attrs);
        }
      } else if (al_equal(hd, "src") && al_equal(n, int64_t{2})) {
        const auto v = al_nth(int64_t{1}, cl);
        if (al_is_null(v) ||
          (al_is_int(v) && (v >= int64_t{0}) && (v <= int64_t{2305843009213693951LL}))) {
          return xa_air_parse_clauses_loop(al_tail(xs), facts, v, attrs);
        } else {
          return xa_air_err("air-parse: (src ...) expects non-negative fixnum or nil");
        }
      } else if (al_equal(hd, "ord") && al_equal(n, int64_t{2})) {
        const auto o = xa_air_ident_str(al_nth(int64_t{1}, cl));
        if ((!al_is_str(o)) || (!al_truthy(xa_air_ord_valid_p(o)))) {
          return xa_air_err("air-parse: invalid (ord ...) clause");
        } else if (al_truthy(xa_air_attr_has_key_p(attrs, "ord"))) {
          return xa_air_err("air-parse: duplicate (ord ...) clause");
        } else {
          return xa_air_parse_clauses_loop(al_tail(xs), facts, src, al_cons(al_list("ord", o), attrs));
        }
      } else if (al_equal(hd, "reuse") && (n <= int64_t{2})) {
        const auto rv = al_if((n == int64_t{2}), [&]() { return al_nth(int64_t{1}, cl); }, [&]() { return true; });
        if ((!al_is_null(rv)) && (!(al_equal(rv, true)))) {
          return xa_air_err("air-parse: (reuse ...) expects boolean or no args");
        } else if (al_truthy(xa_air_attr_has_key_p(attrs, "reuse"))) {
          return xa_air_err("air-parse: duplicate (reuse ...) clause");
        } else {
          return xa_air_parse_clauses_loop(
            al_tail(xs),
            facts,
            src,
            al_cons(al_list(
              "reuse",
              al_if(al_is_null(rv), [&]() { return nullptr; }, [&]() { return true; })
            ), attrs)
          );
        }
      } else if (al_equal(hd, "cap") && al_equal(n, int64_t{2})) {
        const auto cp = xa_air_ident_str(al_nth(int64_t{1}, cl));
        if ((!al_is_str(cp)) || al_equal(xa_air_cap_bit(cp), int64_t{0})) {
          return xa_air_err(al_cat("air-parse: invalid (cap ...) clause ", al_if(al_is_str(cp), [&]() { return cp; }, [&]() { return ""; })));
        } else if (al_truthy(xa_air_attr_has_key_p(attrs, "cap"))) {
          return xa_air_err("air-parse: duplicate (cap ...) clause");
        } else {
          return xa_air_parse_clauses_loop(al_tail(xs), facts, src, al_cons(al_list("cap", cp), attrs));
        }
      } else if (al_equal(hd, "eff") && (n >= int64_t{2})) {
        if (al_truthy(xa_air_attr_has_key_p(attrs, "eff"))) {
          return xa_air_err("air-parse: duplicate (eff ...) clause");
        } else {
          const auto er = xa_air_parse_effs_loop(al_tail(cl), int64_t{0});
          if (al_truthy(xa_air_err_p(er))) {
            return er;
          } else {
            return xa_air_parse_clauses_loop(
              al_tail(xs),
              facts,
              src,
              al_cons(al_list("eff", al_tail(er)), attrs)
            );
          }
        }
      } else if (al_equal(hd, "attr") && al_equal(n, int64_t{3})) {
        const auto ak = xa_air_ident_str(al_nth(int64_t{1}, cl));
        if (!al_is_str(ak)) {
          return xa_air_err("air-parse: invalid (attr ...) key");
        } else if (al_truthy(xa_air_reserved_attr_key_p(ak))) {
          return xa_air_err(al_cat("air-parse: reserved attr key ", ak));
        } else {
          return xa_air_parse_clauses_loop(
            al_tail(xs),
            facts,
            src,
            al_cons(al_list(ak, al_nth(int64_t{2}, cl)), attrs)
          );
        }
      } else {
        return xa_air_err(al_cat("air-parse: invalid or unknown clause ", al_if(al_is_str(hd), [&]() { return hd; }, [&]() { return ""; })));
      }
    }
  }
}

/// Tail-recursively parses a homogeneous list of general AIR operands.
[[nodiscard]] AlVal xa_air_parse_op_list_loop(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return xa_air_ok(al_reverse(acc));
  } else {
    const auto or1 = xa_air_parse_operand(al_head(xs));
    if (al_truthy(xa_air_err_p(or1))) {
      return or1;
    } else {
      return xa_air_parse_op_list_loop(al_tail(xs), al_cons(al_tail(or1), acc));
    }
  }
}

/// Identifies memory and atomic ops whose first argument is a type token rather than a regular operand.
[[nodiscard]] AlVal xa_air_op_takes_type0_p(auto op) {
  return (al_equal(op, "l.load") ||
    al_equal(op, "l.load.imm") ||
    al_equal(op, "l.load.vol") ||
    al_equal(op, "l.store") ||
    al_equal(op, "l.store.vol") ||
    al_equal(op, "l.loadx") ||
    al_equal(op, "l.storex") ||
    al_equal(op, "l.load.acq") ||
    al_equal(op, "l.load.sc") ||
    al_equal(op, "l.store.rel") ||
    al_equal(op, "l.store.sc") ||
    al_equal(op, "l.cas") ||
    al_equal(op, "l.xchg") ||
    al_equal(op, "l.xadd") ||
    al_equal(op, "v.load") ||
    al_equal(op, "v.store"));
}

/// Identifies call, trap, syscall, and symbol ops whose first argument is a bare symbol name.
[[nodiscard]] AlVal xa_air_op_takes_sym0_p(auto op) {
  return (al_equal(op, "call") ||
    al_equal(op, "call.u") ||
    al_equal(op, "call.rt") ||
    al_equal(op, "call.ext") ||
    al_equal(op, "call.ext.raw") ||
    al_equal(op, "tailcall") ||
    al_equal(op, "tailcall.u") ||
    al_equal(op, "tailcall.rt") ||
    al_equal(op, "h.clo.new") ||
    al_equal(op, "l.cpu.has") ||
    al_equal(op, "l.sys") ||
    al_equal(op, "l.sym.addr") ||
    al_equal(op, "trap"));
}

/// Identifies guard ops (h.is, h.check) whose first argument is a runtime kind tag.
[[nodiscard]] AlVal xa_air_op_takes_kind0_p(auto op) {
  return (al_equal(op, "h.is") || al_equal(op, "h.check"));
}

/// Tests whether a raw argument parses as an explicit (type ...) form or a bare AIR type name.
[[nodiscard]] AlVal xa_air_type_form_p(auto x) {
  return al_or(
    al_and(
      al_is_pair(x),
      [&]() -> AlVal {
        return al_and(
          xa_air_proper_list_p(x),
          [&]() -> AlVal {
            return al_equal(xa_air_ident_str(al_head(x)), "type");
          }
        );
      }
    ),
    [&]() -> AlVal {
      return (!al_truthy(xa_air_err_p(xa_air_parse_type(x))));
    }
  );
}

/// Parses a leading type argument, accepting either bare type syntax or explicit (type ...).
[[nodiscard]] AlVal xa_air_parse_type_arg0(auto a0) {
  if (al_is_pair(a0) &&
    al_truthy(xa_air_proper_list_p(a0)) &&
    al_equal(xa_air_ident_str(al_head(a0)), "type")) {
    return xa_air_parse_simple_operand(a0);
  } else {
    const auto tr = xa_air_parse_type(a0);
    if (al_truthy(xa_air_err_p(tr))) {
      return tr;
    } else {
      return xa_air_ok(al_list(al_sym("imm-type"), al_tail(tr)));
    }
  }
}

/// Parses a leading symbol argument, promoting bare symbols or strings to (imm-sym ...) immediates.
[[nodiscard]] AlVal xa_air_parse_sym_arg0(auto a0) {
  if (al_is_sym(a0) && (!(al_equal(a0, true)))) {
    const auto s = al_str(a0);
    if (al_len(s) > int64_t{0}) {
      return xa_air_ok(al_list(al_sym("imm-sym"), s));
    } else {
      return xa_air_err("air-parse: empty symbol arg");
    }
  } else if (al_is_str(a0)) {
    if (al_len(a0) > int64_t{0}) {
      return xa_air_ok(al_list(al_sym("imm-sym"), a0));
    } else {
      return xa_air_err("air-parse: empty string arg");
    }
  } else {
    return xa_air_parse_operand(a0);
  }
}

/// Checks whether a string is a valid runtime guard kind (header kinds plus fix, nil, number, and list).
[[nodiscard]] AlVal xa_air_guard_kind_p(auto k) {
  return (al_is_str(k) &&
    (!(al_equal(k, "t"))) &&
    (al_equal(k, "fix") ||
      al_equal(k, "nil") ||
      al_equal(k, "number") ||
      al_equal(k, "list") ||
      (!al_is_null(xa_air_kind_info(k)))));
}

/// Parses a leading kind argument for h.is/h.check, accepting bare names or (kind ...).
[[nodiscard]] AlVal xa_air_parse_kind_arg0(auto a0) {
  if (al_is_pair(a0) &&
    al_truthy(xa_air_proper_list_p(a0)) &&
    al_equal(xa_air_ident_str(al_head(a0)), "kind")) {
    return xa_air_parse_simple_operand(a0);
  } else {
    const auto k = xa_air_ident_str(a0);
    if (al_truthy(xa_air_guard_kind_p(k))) {
      return xa_air_ok(al_list(al_sym("imm-kind"), k));
    } else {
      return xa_air_err(al_cat("air-parse: unknown kind ", al_if(al_is_str(k), [&]() { return k; }, [&]() { return ""; })));
    }
  }
}

/// Parses the refinement fact argument of h.refine, accepting bare fact syntax or (fact ...).
[[nodiscard]] AlVal xa_air_parse_fact_arg(auto a1) {
  if (al_is_pair(a1) &&
    al_truthy(xa_air_proper_list_p(a1)) &&
    al_equal(xa_air_ident_str(al_head(a1)), "fact")) {
    return xa_air_parse_simple_operand(a1);
  } else {
    const auto fr = xa_air_parse_fact(a1);
    if (al_truthy(xa_air_err_p(fr))) {
      return fr;
    } else {
      return xa_air_ok(al_list(al_sym("imm-fact"), al_tail(fr)));
    }
  }
}

/// Parses a switch or h.case arm key (integer, symbol, string, (i ...), or (sym ...)).
[[nodiscard]] AlVal xa_air_parse_sw_key(auto k) {
  if (al_is_int(k)) {
    return xa_air_ok(k);
  } else if (al_is_sym(k)) {
    const auto s = al_str(k);
    if (al_len(s) > int64_t{0}) {
      return xa_air_ok(s);
    } else {
      return xa_air_err("air-parse: empty switch key");
    }
  } else if (al_is_str(k)) {
    if (al_len(k) > int64_t{0}) {
      return xa_air_ok(k);
    } else {
      return xa_air_err("air-parse: empty switch key");
    }
  } else if (al_is_pair(k) &&
    al_truthy(xa_air_proper_list_p(k)) &&
    al_equal(xa_air_ident_str(al_head(k)), "sym") &&
    al_equal(xa_list_len(k), int64_t{2})) {
    const auto s = xa_air_ident_str(al_nth(int64_t{1}, k));
    if (al_is_str(s)) {
      return xa_air_ok(s);
    } else {
      return xa_air_err("air-parse: invalid switch key");
    }
  } else if (al_is_pair(k) &&
    al_truthy(xa_air_proper_list_p(k)) &&
    al_equal(xa_air_ident_str(al_head(k)), "i") &&
    al_equal(xa_list_len(k), int64_t{2}) &&
    al_is_int(al_nth(int64_t{1}, k))) {
    return xa_air_ok(al_nth(int64_t{1}, k));
  } else {
    return xa_air_err("air-parse: invalid switch key");
  }
}

/// Parses a single (key target) branch arm into a (sw-arm key blk-ref) record.
[[nodiscard]] AlVal xa_air_parse_sw_arm(auto arm) {
  if (!(al_is_pair(arm) &&
    al_truthy(xa_air_proper_list_p(arm)) &&
    al_equal(xa_list_len(arm), int64_t{2}))) {
    return xa_air_err("air-parse: malformed switch arm");
  } else {
    const auto kr = xa_air_parse_sw_key(al_head(arm));
    if (al_truthy(xa_air_err_p(kr))) {
      return kr;
    } else {
      const auto br1 = xa_air_parse_blk_ref(al_nth(int64_t{1}, arm));
      if (al_truthy(xa_air_err_p(br1))) {
        return br1;
      } else {
        return xa_air_ok(al_list(al_sym("sw-arm"), al_tail(kr), al_tail(br1)));
      }
    }
  }
}

/// Tail-recursively parses a list of switch arms into sw-arm records.
[[nodiscard]] AlVal xa_air_parse_sw_arms_loop(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return xa_air_ok(al_reverse(acc));
  } else {
    const auto ar = xa_air_parse_sw_arm(al_head(xs));
    if (al_truthy(xa_air_err_p(ar))) {
      return ar;
    } else {
      return xa_air_parse_sw_arms_loop(al_tail(xs), al_cons(al_tail(ar), acc));
    }
  }
}

/// Checks whether an element has the 2-item proper-list shape of a grouped switch arm.
[[nodiscard]] AlVal xa_air_grouped_sw_arm_elem_p(auto a) {
  return al_and(
    al_is_pair(a),
    [&]() -> AlVal {
      return al_and(
        xa_air_proper_list_p(a),
        [&]() -> AlVal {
          return al_equal(xa_list_len(a), int64_t{2});
        }
      );
    }
  );
}

/// Verifies that every entry in a candidate grouped switch-arm list has valid 2-item arm shape.
[[nodiscard]] AlVal xa_air_all_sw_arms_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_truthy(xa_air_grouped_sw_arm_elem_p(al_head(xs)))) {
    return xa_air_all_sw_arms_p(al_tail(xs));
  } else {
    return nullptr;
  }
}

/// Distinguishes grouped ((k blk) ...) switch syntax from flat arm lists or tagged (i/sym ...) operands.
[[nodiscard]] AlVal xa_air_grouped_sw_arms_p(auto r1) {
  if (al_is_null(r1)) {
    return true;
  } else if (al_is_pair(r1) &&
    al_truthy(xa_air_proper_list_p(r1)) &&
    al_truthy(xa_air_all_sw_arms_p(r1))) {
    const auto a0 = al_head(r1);
    const auto hd = xa_air_ident_str(al_head(a0));
    return (((!(al_equal(hd, "i"))) && (!(al_equal(hd, "sym")))) || al_is_pair(al_nth(int64_t{1}, a0)));
  } else {
    return nullptr;
  }
}

/// Recognizes a (default target) clause in switch and h.case forms.
[[nodiscard]] AlVal xa_air_default_clause_p(auto x) {
  return al_and(
    al_is_pair(x),
    [&]() -> AlVal {
      return al_and(
        xa_air_proper_list_p(x),
        [&]() -> AlVal {
          return (al_equal(xa_list_len(x), int64_t{2}) && al_equal(xa_air_ident_str(al_head(x)), "default"));
        }
      );
    }
  );
}

/// Identifies S-expression heads that denote tagged AIR operands rather than h.case dispatch arms.
[[nodiscard]] AlVal xa_air_operand_tag_hd_p(auto hd) {
  return (al_equal(hd, "i") ||
    al_equal(hd, "f") ||
    al_equal(hd, "sym") ||
    al_equal(hd, "str") ||
    al_equal(hd, "data") ||
    al_equal(hd, "type") ||
    al_equal(hd, "kind") ||
    al_equal(hd, "fact") ||
    al_equal(hd, "blk"));
}

/// Parses flat h.case arguments, disambiguating (default ...), tagged operands, and (key target) arms.
[[nodiscard]] AlVal xa_air_parse_hcase_flat_loop(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return xa_air_ok(al_reverse(acc));
  } else {
    const auto x = al_head(xs);
    if (al_is_pair(x) &&
      al_truthy(xa_air_proper_list_p(x)) &&
      al_equal(xa_list_len(x), int64_t{2})) {
      const auto hd = xa_air_ident_str(al_head(x));
      const auto x1 = al_nth(int64_t{1}, x);
      if (al_equal(hd, "default")) {
        const auto dr = xa_air_parse_blk_ref(x1);
        if (al_truthy(xa_air_err_p(dr))) {
          return dr;
        } else {
          return xa_air_parse_hcase_flat_loop(al_tail(xs), al_cons(al_tail(dr), acc));
        }
      } else if (al_truthy(xa_air_operand_tag_hd_p(hd)) && (!al_is_pair(x1))) {
        const auto or1 = xa_air_parse_operand(x);
        if (al_truthy(xa_air_err_p(or1))) {
          return or1;
        } else {
          return xa_air_parse_hcase_flat_loop(al_tail(xs), al_cons(al_tail(or1), acc));
        }
      } else {
        const auto ar = xa_air_parse_sw_arm(x);
        if (al_truthy(xa_air_err_p(ar))) {
          return ar;
        } else {
          return xa_air_parse_hcase_flat_loop(al_tail(xs), al_cons(al_tail(ar), acc));
        }
      }
    } else {
      const auto or1 = xa_air_parse_operand(x);
      if (al_truthy(xa_air_err_p(or1))) {
        return or1;
      } else {
        return xa_air_parse_hcase_flat_loop(al_tail(xs), al_cons(al_tail(or1), acc));
      }
    }
  }
}

/// Parses h.case arms and optional default target in either grouped or flat textual syntax.
[[nodiscard]] AlVal xa_air_parse_hcase_tail(auto rest) {
  if (al_is_null(rest)) {
    return xa_air_ok(nullptr);
  } else {
    const auto r1 = al_head(rest);
    const auto tail = al_tail(rest);
    if (al_truthy(xa_air_grouped_sw_arms_p(r1)) &&
      (al_is_null(tail) || al_truthy(xa_air_default_clause_p(al_head(tail))))) {
      const auto ar = xa_air_parse_sw_arms_loop(r1, nullptr);
      if (al_truthy(xa_air_err_p(ar))) {
        return ar;
      } else if (al_is_null(tail)) {
        return xa_air_ok(al_tail(ar));
      } else {
        const auto dr = xa_air_parse_blk_ref(al_nth(int64_t{1}, al_head(tail)));
        const auto rr = xa_air_parse_op_list_loop(al_tail(tail), nullptr);
        if (al_truthy(xa_air_err_p(dr))) {
          return dr;
        } else if (al_truthy(xa_air_err_p(rr))) {
          return rr;
        } else {
          return xa_air_ok(xa_append_fast(al_tail(ar), al_cons(al_tail(dr), al_tail(rr))));
        }
      }
    } else {
      return xa_air_parse_hcase_flat_loop(rest, nullptr);
    }
  }
}

/// Parses a leading type argument followed by standard operands for typed memory and cast ops.
[[nodiscard]] AlVal xa_air_parse_typed0_and_rest(auto a0, auto rest) {
  const auto r0 = xa_air_parse_type_arg0(a0);
  if (al_truthy(xa_air_err_p(r0))) {
    return r0;
  } else {
    const auto rr = xa_air_parse_op_list_loop(rest, nullptr);
    if (al_truthy(xa_air_err_p(rr))) {
      return rr;
    } else {
      return xa_air_ok(al_cons(al_tail(r0), al_tail(rr)));
    }
  }
}

/// Parses a leading symbol argument followed by standard operands for calls, traps, and intrinsics.
[[nodiscard]] AlVal xa_air_parse_sym0_and_rest(auto a0, auto rest) {
  const auto r0 = xa_air_parse_sym_arg0(a0);
  if (al_truthy(xa_air_err_p(r0))) {
    return r0;
  } else {
    const auto rr = xa_air_parse_op_list_loop(rest, nullptr);
    if (al_truthy(xa_air_err_p(rr))) {
      return rr;
    } else {
      return xa_air_ok(al_cons(al_tail(r0), al_tail(rr)));
    }
  }
}

/// Parses l.tc.load/l.tc.store arguments, handling the optional leading type before the TC slot name.
[[nodiscard]] AlVal xa_air_parse_tc_args(auto op, auto a0, auto rest, auto n) {
  if ((al_equal(op, "l.tc.load") && (al_equal(n, int64_t{2}) || al_equal(n, int64_t{3}))) ||
    (al_equal(op, "l.tc.store") && (al_equal(n, int64_t{3}) || al_equal(n, int64_t{4})))) {
    if (al_truthy(xa_air_type_form_p(a0))) {
      const auto r0 = xa_air_parse_type_arg0(a0);
      const auto r1 = xa_air_parse_sym_arg0(al_head(rest));
      const auto rr = xa_air_parse_op_list_loop(al_tail(rest), nullptr);
      if (al_truthy(xa_air_err_p(r0))) {
        return r0;
      } else if (al_truthy(xa_air_err_p(r1))) {
        return r1;
      } else if (al_truthy(xa_air_err_p(rr))) {
        return rr;
      } else {
        return xa_air_ok(al_cons(al_tail(r0), al_cons(al_tail(r1), al_tail(rr))));
      }
    } else {
      return xa_air_parse_sym0_and_rest(a0, rest);
    }
  } else {
    return xa_air_parse_sym0_and_rest(a0, rest);
  }
}

/// Identifies conversion and broadcast ops that accept an optional leading target-type argument.
[[nodiscard]] AlVal xa_air_parse_opt_width_op_p(auto op) {
  return (al_equal(op, "l.zext") ||
    al_equal(op, "l.sext") ||
    al_equal(op, "l.trunc") ||
    al_equal(op, "l.bitcast") ||
    (al_equal(op, "v.broadcast") || al_equal(op, "v.pack") || al_equal(op, "v.packh")) ||
    al_equal(op, "v.movemask") ||
    al_equal(op, "v.widen") ||
    al_equal(op, "v.extract"));
}

/// Dispatches op-specific argument parsing so bare types, symbols, kinds, facts, and h.case arms normalize cleanly.
[[nodiscard]] AlVal xa_air_parse_op_args(auto op, auto raw_args) {
  if (al_is_null(raw_args)) {
    return xa_air_ok(nullptr);
  } else {
    const auto a0 = al_head(raw_args);
    const auto rest = al_tail(raw_args);
    const auto n = xa_list_len(raw_args);
    if (al_truthy(xa_air_op_takes_type0_p(op))) {
      return xa_air_parse_typed0_and_rest(a0, rest);
    } else if (al_equal(op, "l.tc.load") || al_equal(op, "l.tc.store")) {
      return xa_air_parse_tc_args(op, a0, rest, n);
    } else if (al_equal(op, "l.store.wb") && al_equal(n, int64_t{4}) && al_truthy(xa_air_type_form_p(a0))) {
      return xa_air_parse_typed0_and_rest(a0, rest);
    } else if (al_truthy(xa_air_parse_opt_width_op_p(op)) &&
      al_equal(n, int64_t{2}) &&
      al_truthy(xa_air_type_form_p(a0))) {
      return xa_air_parse_typed0_and_rest(a0, rest);
    } else if (al_truthy(xa_air_op_takes_sym0_p(op))) {
      return xa_air_parse_sym0_and_rest(a0, rest);
    } else if (al_truthy(xa_air_op_takes_kind0_p(op))) {
      const auto r0 = xa_air_parse_kind_arg0(a0);
      if (al_truthy(xa_air_err_p(r0))) {
        return r0;
      } else {
        const auto rr = xa_air_parse_op_list_loop(rest, nullptr);
        if (al_truthy(xa_air_err_p(rr))) {
          return rr;
        } else {
          return xa_air_ok(al_cons(al_tail(r0), al_tail(rr)));
        }
      }
    } else if (al_equal(op, "h.refine") && al_equal(n, int64_t{2})) {
      const auto r0 = xa_air_parse_operand(a0);
      if (al_truthy(xa_air_err_p(r0))) {
        return r0;
      } else {
        const auto r1 = xa_air_parse_fact_arg(al_nth(int64_t{1}, raw_args));
        if (al_truthy(xa_air_err_p(r1))) {
          return r1;
        } else {
          return xa_air_ok(al_list(al_tail(r0), al_tail(r1)));
        }
      }
    } else if (al_equal(op, "h.catch.enter") && al_equal(n, int64_t{1})) {
      const auto br1 = [&]() -> AlVal {
        if (al_is_pair(a0) &&
          al_truthy(xa_air_proper_list_p(a0)) &&
          al_equal(xa_air_ident_str(al_head(a0)), "blk")) {
          return xa_air_parse_blk_ref(al_tail(a0));
        } else {
          return xa_air_parse_blk_ref(a0);
        }
      }();
      if (al_truthy(xa_air_err_p(br1))) {
        return br1;
      } else {
        return xa_air_ok(al_list(al_tail(br1)));
      }
    } else if (al_equal(op, "l.fcmp") &&
      al_equal(n, int64_t{3}) &&
      (al_is_sym(a0) ||
        al_is_str(a0) ||
        (al_is_pair(a0) &&
          al_truthy(xa_air_proper_list_p(a0)) &&
          al_equal(xa_air_ident_str(al_head(a0)), "sym")))) {
      return xa_air_parse_sym0_and_rest(a0, rest);
    } else if (al_equal(op, "v.reduce") &&
      (al_equal(n, int64_t{2}) || al_equal(n, int64_t{3})) &&
      (al_is_sym(a0) ||
        al_is_str(a0) ||
        (al_is_pair(a0) &&
          al_truthy(xa_air_proper_list_p(a0)) &&
          al_equal(xa_air_ident_str(al_head(a0)), "sym")))) {
      return xa_air_parse_sym0_and_rest(a0, rest);
    } else if (al_equal(op, "l.fence") && al_equal(n, int64_t{1}) && al_is_sym(a0)) {
      const auto s = xa_air_ident_str(a0);
      if (al_is_null(s)) {
        return xa_air_err("air-parse: empty fence ordering");
      } else {
        return xa_air_ok(al_list(al_list(al_sym("imm-sym"), s)));
      }
    } else if (al_equal(op, "h.struct.new")) {
      const auto k0 = xa_air_ident_str(a0);
      if (al_is_str(k0) && (!al_is_null(xa_air_kind_info(k0)))) {
        const auto rr = xa_air_parse_op_list_loop(rest, nullptr);
        if (al_truthy(xa_air_err_p(rr))) {
          return rr;
        } else {
          return xa_air_ok(al_cons(al_list(al_sym("imm-kind"), k0), al_tail(rr)));
        }
      } else {
        return xa_air_parse_op_list_loop(raw_args, nullptr);
      }
    } else if (al_equal(op, "h.struct.get") && al_equal(n, int64_t{3})) {
      const auto k0 = xa_air_ident_str(a0);
      if (al_is_str(k0) && (!al_is_null(xa_air_kind_info(k0)))) {
        const auto rr = xa_air_parse_op_list_loop(rest, nullptr);
        if (al_truthy(xa_air_err_p(rr))) {
          return rr;
        } else {
          return xa_air_ok(al_cons(al_list(al_sym("imm-kind"), k0), al_tail(rr)));
        }
      } else {
        return xa_air_parse_op_list_loop(raw_args, nullptr);
      }
    } else if (al_equal(op, "h.case")) {
      const auto r0 = xa_air_parse_operand(a0);
      if (al_truthy(xa_air_err_p(r0))) {
        return r0;
      } else {
        const auto rr = xa_air_parse_hcase_tail(rest);
        if (al_truthy(xa_air_err_p(rr))) {
          return rr;
        } else {
          return xa_air_ok(al_cons(al_tail(r0), al_tail(rr)));
        }
      }
    } else {
      return xa_air_parse_op_list_loop(raw_args, nullptr);
    }
  }
}

/// Parses a single SSA destination as either a bare name (defaulting to val) or (name type).
[[nodiscard]] AlVal xa_air_parse_dst_spec(auto spec) {
  if (al_is_sym(spec)) {
    const auto nm = xa_air_val_ident_str(spec);
    if (al_is_null(nm)) {
      return xa_air_err("air-parse: invalid dst name");
    } else {
      return xa_air_ok(al_list(nm, "val"));
    }
  } else if (al_is_str(spec)) {
    const auto nm = xa_air_val_ident_str(spec);
    if (al_is_null(nm)) {
      return xa_air_err("air-parse: invalid dst name");
    } else {
      return xa_air_ok(al_list(nm, "val"));
    }
  } else if (al_is_pair(spec) &&
    al_truthy(xa_air_proper_list_p(spec)) &&
    al_equal(xa_list_len(spec), int64_t{2})) {
    const auto nm = xa_air_val_ident_str(al_head(spec));
    if (al_is_null(nm)) {
      return xa_air_err("air-parse: dst name must be non-empty symbol or string (not t)");
    } else {
      const auto tr = xa_air_parse_type(al_nth(int64_t{1}, spec));
      if (al_truthy(xa_air_err_p(tr))) {
        return tr;
      } else {
        return xa_air_ok(al_list(nm, al_tail(tr)));
      }
    }
  } else {
    return xa_air_err("air-parse: malformed dst spec");
  }
}

/// Tail-recursively parses a multi-destination list for instructions returning multiple SSA values.
[[nodiscard]] AlVal xa_air_parse_dsts_loop(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return xa_air_ok(al_reverse(acc));
  } else {
    const auto dr = xa_air_parse_dst_spec(al_head(xs));
    if (al_truthy(xa_air_err_p(dr))) {
      return dr;
    } else {
      return xa_air_parse_dsts_loop(al_tail(xs), al_cons(al_tail(dr), acc));
    }
  }
}

/// Disambiguates a single typed destination (v i64) from a 2-element list of untyped destinations.
[[nodiscard]] AlVal xa_air_single_typed_dst_p(auto dst_form) {
  if (al_is_pair(dst_form) &&
    al_truthy(xa_air_proper_list_p(dst_form)) &&
    al_equal(xa_list_len(dst_form), int64_t{2})) {
    const auto nm = al_head(dst_form);
    const auto ty = al_nth(int64_t{1}, dst_form);
    return ((!al_is_null(xa_air_val_ident_str(nm))) &&
      (!al_truthy(xa_air_err_p(xa_air_parse_type(ty)))));
  } else {
    return nullptr;
  }
}

/// Parses the destination clause of (= dst ...) for bare, single-typed, or multi-value bindings.
[[nodiscard]] AlVal xa_air_parse_dsts(auto dst_form) {
  if (al_is_null(dst_form)) {
    return xa_air_ok(nullptr);
  } else if (al_is_sym(dst_form)) {
    const auto nm = xa_air_val_ident_str(dst_form);
    if (al_is_null(nm)) {
      return xa_air_err("air-parse: invalid dst name");
    } else {
      return xa_air_ok(al_list(al_list(nm, "val")));
    }
  } else if (al_truthy(xa_air_single_typed_dst_p(dst_form))) {
    const auto tr = xa_air_parse_type(al_nth(int64_t{1}, dst_form));
    return xa_air_ok(al_list(al_list(xa_air_val_ident_str(al_head(dst_form)), al_tail(tr))));
  } else if (al_is_pair(dst_form) && al_truthy(xa_air_proper_list_p(dst_form))) {
    return xa_air_parse_dsts_loop(dst_form, nullptr);
  } else {
    return xa_air_err("air-parse: malformed dst list");
  }
}

/// Parses a single AIR instruction in either (= dst (op ...)) or void (op ...) form with trailing clauses.
[[nodiscard]] AlVal xa_air_parse_inst(auto form) {
  if (!(al_is_pair(form) && al_truthy(xa_air_proper_list_p(form)))) {
    return xa_air_err("air-parse: malformed instruction");
  } else {
    const auto hd = xa_air_ident_str(al_head(form));
    if (al_equal(hd, "=")) {
      if (xa_list_len(form) < int64_t{3}) {
        return xa_air_err("air-parse: (= dst (op ...)) requires dst and op form");
      } else {
        const auto dr = xa_air_parse_dsts(al_nth(int64_t{1}, form));
        const auto opform = al_nth(int64_t{2}, form);
        const auto clauses = al_tail(al_tail(al_tail(form)));
        if (al_truthy(xa_air_err_p(dr))) {
          return dr;
        } else if (al_is_null(al_tail(dr))) {
          return xa_air_err("air-parse: = requires at least one destination");
        } else if (!(al_is_pair(opform) && al_truthy(xa_air_proper_list_p(opform)))) {
          return xa_air_err("air-parse: expected (op args...) in =");
        } else {
          const auto op = xa_air_ident_str(al_head(opform));
          if (al_is_null(op)) {
            return xa_air_err("air-parse: op must be non-empty symbol or string");
          } else {
            const auto ar = xa_air_parse_op_args(op, al_tail(opform));
            const auto cr = xa_air_parse_clauses_loop(clauses, nullptr, nullptr, nullptr);
            if (al_truthy(xa_air_err_p(ar))) {
              return ar;
            } else if (al_truthy(xa_air_err_p(cr))) {
              return cr;
            } else {
              const auto cinfo = al_tail(cr);
              return xa_air_ok(
                xa_air_mk_inst(
                  al_tail(dr),
                  op,
                  al_tail(ar),
                  al_nth(int64_t{0}, cinfo),
                  al_nth(int64_t{1}, cinfo),
                  al_nth(int64_t{2}, cinfo)
                )
              );
            }
          }
        }
      }
    } else {
      const auto split = xa_air_split_tail_clauses_loop(al_reverse(al_tail(form)), nullptr);
      const auto raw_args = al_head(split);
      const auto clauses = al_tail(split);
      if (al_is_null(hd)) {
        return xa_air_err("air-parse: op must be non-empty symbol or string");
      } else {
        const auto ar = xa_air_parse_op_args(hd, raw_args);
        const auto cr = xa_air_parse_clauses_loop(clauses, nullptr, nullptr, nullptr);
        if (al_truthy(xa_air_err_p(ar))) {
          return ar;
        } else if (al_truthy(xa_air_err_p(cr))) {
          return cr;
        } else {
          const auto cinfo = al_tail(cr);
          return xa_air_ok(
            xa_air_mk_inst(
              nullptr,
              hd,
              al_tail(ar),
              al_nth(int64_t{0}, cinfo),
              al_nth(int64_t{1}, cinfo),
              al_nth(int64_t{2}, cinfo)
            )
          );
        }
      }
    }
  }
}

/// Parses a jump terminator supporting both (jump (blk args...)) and shorthand (jump blk args...).
[[nodiscard]] AlVal xa_air_parse_jump_term(auto raw_args) {
  if (al_is_null(raw_args)) {
    return xa_air_err("air-parse: jump requires target block");
  } else if (al_equal(xa_list_len(raw_args), int64_t{1}) && al_is_pair(al_head(raw_args))) {
    const auto br1 = xa_air_parse_blk_ref(al_head(raw_args));
    if (al_truthy(xa_air_err_p(br1))) {
      return br1;
    } else {
      return xa_air_ok(al_list(al_tail(br1)));
    }
  } else {
    const auto bn = xa_air_ident_str(al_head(raw_args));
    if (al_is_null(bn)) {
      return xa_air_err("air-parse: jump target must be block name");
    } else {
      const auto ar = xa_air_parse_blk_ref_args(al_tail(raw_args), nullptr);
      if (al_truthy(xa_air_err_p(ar))) {
        return ar;
      } else {
        return xa_air_ok(al_list(al_list(al_sym("blk-ref"), bn, al_tail(ar))));
      }
    }
  }
}

/// Parses a conditional br terminator's condition operand and true/false block references.
[[nodiscard]] AlVal xa_air_parse_br_term(auto raw_args) {
  if (!(al_equal(xa_list_len(raw_args), int64_t{3}))) {
    return xa_air_err("air-parse: br requires cond and 2 branch targets");
  } else {
    const auto cnd = xa_air_parse_operand(al_nth(int64_t{0}, raw_args));
    const auto b1 = xa_air_parse_blk_ref(al_nth(int64_t{1}, raw_args));
    const auto b2 = xa_air_parse_blk_ref(al_nth(int64_t{2}, raw_args));
    if (al_truthy(xa_air_err_p(cnd))) {
      return cnd;
    } else if (al_truthy(xa_air_err_p(b1))) {
      return b1;
    } else if (al_truthy(xa_air_err_p(b2))) {
      return b2;
    } else {
      return xa_air_ok(al_list(al_tail(cnd), al_tail(b1), al_tail(b2)));
    }
  }
}

/// Splits flat switch arguments at the (default ...) clause into arms, default, and trailing clauses.
[[nodiscard]] AlVal xa_air_split_switch_flat(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return xa_air_err("air-parse: switch missing (default ...) clause");
  } else if (al_truthy(xa_air_default_clause_p(al_head(xs)))) {
    return xa_air_ok(al_list(al_reverse(acc), al_head(xs), al_tail(xs)));
  } else {
    return xa_air_split_switch_flat(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Parses a switch terminator in grouped or flat arm syntax along with its default target and clauses.
[[nodiscard]] AlVal xa_air_parse_switch_term(auto raw_args) {
  if (xa_list_len(raw_args) < int64_t{2}) {
    return xa_air_err("air-parse: switch requires value, arms, and default");
  } else {
    const auto vr = xa_air_parse_operand(al_head(raw_args));
    const auto rest = al_tail(raw_args);
    if (al_truthy(xa_air_err_p(vr))) {
      return vr;
    } else {
      const auto r1 = al_head(rest);
      if (al_truthy(xa_air_grouped_sw_arms_p(r1)) &&
        (xa_list_len(rest) >= int64_t{2}) &&
        al_truthy(xa_air_default_clause_p(al_nth(int64_t{1}, rest)))) {
        const auto ar = xa_air_parse_sw_arms_loop(r1, nullptr);
        const auto dr = xa_air_parse_blk_ref(al_nth(int64_t{1}, al_nth(int64_t{1}, rest)));
        const auto cr = xa_air_parse_clauses_loop(al_tail(al_tail(rest)), nullptr, nullptr, nullptr);
        if (al_truthy(xa_air_err_p(ar))) {
          return ar;
        } else if (al_truthy(xa_air_err_p(dr))) {
          return dr;
        } else if (al_truthy(xa_air_err_p(cr))) {
          return cr;
        } else {
          return xa_air_ok(
            al_list(
              al_cons(al_tail(vr), xa_append_fast(al_tail(ar), al_list(al_tail(dr)))),
              al_tail(cr)
            )
          );
        }
      } else {
        const auto sr = xa_air_split_switch_flat(rest, nullptr);
        if (al_truthy(xa_air_err_p(sr))) {
          return sr;
        } else {
          const auto sinfo = al_tail(sr);
          const auto ar = xa_air_parse_sw_arms_loop(al_nth(int64_t{0}, sinfo), nullptr);
          const auto dr = xa_air_parse_blk_ref(al_nth(int64_t{1}, al_nth(int64_t{1}, sinfo)));
          const auto cr = xa_air_parse_clauses_loop(al_nth(int64_t{2}, sinfo), nullptr, nullptr, nullptr);
          if (al_truthy(xa_air_err_p(ar))) {
            return ar;
          } else if (al_truthy(xa_air_err_p(dr))) {
            return dr;
          } else if (al_truthy(xa_air_err_p(cr))) {
            return cr;
          } else {
            return xa_air_ok(
              al_list(
                al_cons(al_tail(vr), xa_append_fast(al_tail(ar), al_list(al_tail(dr)))),
                al_tail(cr)
              )
            );
          }
        }
      }
    }
  }
}

/// Validates that a parsed terminator carries no (facts ...) clause and constructs the air-term record.
[[nodiscard]] AlVal xa_air_finish_term(auto op, auto args, auto ci) {
  if (!(al_is_null(al_nth(int64_t{0}, ci)))) {
    return xa_air_err("air-parse: terminators cannot have (facts ...) clause");
  } else {
    return xa_air_ok(xa_air_mk_term(op, args, al_nth(int64_t{1}, ci), al_nth(int64_t{2}, ci)));
  }
}

/// Parses a basic block's final terminator form (br, switch, jump, ret, tailcall, trap, unreachable, h.catch-ret).
[[nodiscard]] AlVal xa_air_parse_term(auto form) {
  if (!(al_is_pair(form) && al_truthy(xa_air_proper_list_p(form)))) {
    return xa_air_err("air-parse: malformed terminator");
  } else {
    const auto op = xa_air_ident_str(al_head(form));
    if (al_is_null(op)) {
      return xa_air_err("air-parse: terminator op must be symbol or string");
    } else if (al_equal(op, "=")) {
      return xa_air_err("air-parse: block cannot end with = instruction");
    } else if (al_equal(op, "br")) {
      const auto raw = al_tail(form);
      if (xa_list_len(raw) < int64_t{3}) {
        return xa_air_err("air-parse: br requires cond and 2 targets");
      } else {
        const auto fixed = al_list(al_nth(int64_t{0}, raw), al_nth(int64_t{1}, raw), al_nth(int64_t{2}, raw));
        const auto clauses = al_tail(al_tail(al_tail(raw)));
        const auto brr = xa_air_parse_br_term(fixed);
        const auto cr = xa_air_parse_clauses_loop(clauses, nullptr, nullptr, nullptr);
        if (al_truthy(xa_air_err_p(brr))) {
          return brr;
        } else if (al_truthy(xa_air_err_p(cr))) {
          return cr;
        } else {
          return xa_air_finish_term(op, al_tail(brr), al_tail(cr));
        }
      }
    } else if (al_equal(op, "switch")) {
      const auto swr = xa_air_parse_switch_term(al_tail(form));
      if (al_truthy(xa_air_err_p(swr))) {
        return swr;
      } else {
        const auto swi = al_tail(swr);
        return xa_air_finish_term(op, al_nth(int64_t{0}, swi), al_nth(int64_t{1}, swi));
      }
    } else if (al_equal(op, "jump")) {
      const auto raw = al_tail(form);
      if (al_is_null(raw)) {
        return xa_air_err("air-parse: jump requires target block");
      } else {
        const auto split = xa_air_split_tail_clauses_loop(al_reverse(al_tail(raw)), nullptr);
        const auto raw_args = al_cons(al_head(raw), al_head(split));
        const auto clauses = al_tail(split);
        const auto ar = xa_air_parse_jump_term(raw_args);
        const auto cr = xa_air_parse_clauses_loop(clauses, nullptr, nullptr, nullptr);
        if (al_truthy(xa_air_err_p(ar))) {
          return ar;
        } else if (al_truthy(xa_air_err_p(cr))) {
          return cr;
        } else {
          return xa_air_finish_term(op, al_tail(ar), al_tail(cr));
        }
      }
    } else {
      const auto split = xa_air_split_tail_clauses_loop(al_reverse(al_tail(form)), nullptr);
      const auto raw_args = al_head(split);
      const auto clauses = al_tail(split);
      const auto ar = xa_air_parse_op_args(op, raw_args);
      const auto cr = xa_air_parse_clauses_loop(clauses, nullptr, nullptr, nullptr);
      if (al_truthy(xa_air_err_p(ar))) {
        return ar;
      } else if (al_truthy(xa_air_err_p(cr))) {
        return cr;
      } else {
        return xa_air_finish_term(op, al_tail(ar), al_tail(cr));
      }
    }
  }
}

/// Tests whether an opcode mnemonic names a block terminator rather than an ordinary instruction.
[[nodiscard]] AlVal xa_air_term_op_p(auto op) {
  const auto info = xa_air_op_info_term(op);
  return (!al_is_null(info));
}

/// Tail-recursively parses a list of non-empty symbol or string attribute tags.
[[nodiscard]] AlVal xa_air_parse_str_attrs_loop(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return xa_air_ok(al_reverse(acc));
  } else {
    const auto s = xa_air_ident_str(al_head(xs));
    if (al_is_str(s)) {
      return xa_air_parse_str_attrs_loop(al_tail(xs), al_cons(s, acc));
    } else {
      return xa_air_err("air-parse: attr must be non-empty symbol or string");
    }
  }
}

/// Parses a block's body forms into sequential instructions and requires the final form to be a terminator.
[[nodiscard]] AlVal xa_air_parse_blk_insts_loop(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return xa_air_err("air-parse: block missing terminator");
  } else if (al_is_null(al_tail(xs))) {
    const auto lastf = al_head(xs);
    if (!(al_is_pair(lastf) && al_truthy(xa_air_proper_list_p(lastf)))) {
      return xa_air_err("air-parse: malformed block terminator");
    } else {
      const auto hd = xa_air_ident_str(al_head(lastf));
      if (al_equal(hd, "=")) {
        return xa_air_err("air-parse: block cannot end with = instruction");
      } else if (al_is_str(hd) && (!al_truthy(xa_air_term_op_p(hd))) && (!al_is_null(xa_air_op_info(hd)))) {
        return xa_air_err(al_cat("air-parse: block missing terminator after ", hd));
      } else {
        const auto tr = xa_air_parse_term(lastf);
        if (al_truthy(xa_air_err_p(tr))) {
          return tr;
        } else {
          return xa_air_ok(al_cons(al_reverse(acc), al_tail(tr)));
        }
      }
    }
  } else {
    const auto ir = xa_air_parse_inst(al_head(xs));
    if (al_truthy(xa_air_err_p(ir))) {
      return ir;
    } else {
      return xa_air_parse_blk_insts_loop(al_tail(xs), al_cons(al_tail(ir), acc));
    }
  }
}

/// Parses a (block name (params...) [(attrs ...)] insts... term) form into an air-blk record.
[[nodiscard]] AlVal xa_air_parse_block(auto form, auto blk_id) {
  if (!(al_is_pair(form) &&
    al_truthy(xa_air_proper_list_p(form)) &&
    (xa_list_len(form) >= int64_t{4}))) {
    return xa_air_err("air-parse: malformed block form");
  } else {
    const auto hd = xa_air_ident_str(al_head(form));
    const auto bname = xa_air_ident_str(al_nth(int64_t{1}, form));
    const auto pforms = al_nth(int64_t{2}, form);
    const auto rest = al_tail(al_tail(al_tail(form)));
    if (!(al_equal(hd, "block"))) {
      return xa_air_err("air-parse: expected (block ...)");
    } else if (al_is_null(bname)) {
      return xa_air_err("air-parse: block name must be non-empty symbol or string");
    } else if (!al_truthy(xa_air_proper_list_p(pforms))) {
      return xa_air_err("air-parse: block params must be a proper list");
    } else {
      const auto pr = xa_air_parse_params_loop(pforms, nullptr);
      if (al_truthy(xa_air_err_p(pr))) {
        return pr;
      } else {
        const auto has_attrs = al_and(
          al_is_pair(rest),
          [&]() -> AlVal {
            return al_and(
              al_is_pair(al_head(rest)),
              [&]() -> AlVal {
                return al_and(
                  xa_air_proper_list_p(al_head(rest)),
                  [&]() -> AlVal {
                    return al_equal(xa_air_ident_str(al_head(al_head(rest))), "attrs");
                  }
                );
              }
            );
          }
        );
        const auto ar = al_if(al_truthy(has_attrs), [&]() { return xa_air_parse_str_attrs_loop(al_tail(al_head(rest)), nullptr); }, [&]() { return xa_air_ok(nullptr); });
        const auto body = al_if(al_truthy(has_attrs), [&]() { return al_tail(rest); }, [&]() { return rest; });
        if (al_truthy(xa_air_err_p(ar))) {
          return ar;
        } else {
          const auto br1 = xa_air_parse_blk_insts_loop(body, nullptr);
          if (al_truthy(xa_air_err_p(br1))) {
            return br1;
          } else {
            const auto ilist = al_head(al_tail(br1));
            const auto term = al_tail(al_tail(br1));
            return xa_air_ok(xa_air_mk_blk(blk_id, bname, al_tail(pr), xa_air_list_to_vec(ilist), term, al_tail(ar)));
          }
        }
      }
    }
  }
}

/// Registers block parameter SSA bindings into the function value table, rejecting duplicate names.
[[nodiscard]] AlVal xa_air_reg_params_valtbl(auto params, auto blk_id, auto valtbl, auto valord_rev, auto vid) {
  if (al_is_null(params)) {
    return xa_air_ok(al_list(valtbl, valord_rev, vid));
  } else {
    const auto p = al_head(params);
    const auto pname = al_nth(int64_t{0}, p);
    const auto pty = al_nth(int64_t{1}, p);
    const auto pfacts = al_nth(int64_t{2}, p);
    if (al_truthy(xa_sb_has_p(pname, valtbl))) {
      return xa_air_err(al_cat("air-parse: duplicate SSA value ", pname));
    } else {
      return xa_air_reg_params_valtbl(
        al_tail(params),
        blk_id,
        xa_sb_put(pname, al_list(vid, pty, pfacts, blk_id, int64_t{-1}, "param"), valtbl),
        al_cons(pname, valord_rev),
        al_fx_add(vid, int64_t{1})
      );
    }
  }
}

/// Registers an instruction's SSA destination bindings into the value table, rejecting duplicate names.
[[nodiscard]] AlVal xa_air_reg_dsts_valtbl(auto dsts, auto op, auto facts, auto blk_id, auto idx, auto valtbl, auto valord_rev, auto vid) {
  if (al_is_null(dsts)) {
    return xa_air_ok(al_list(valtbl, valord_rev, vid));
  } else {
    const auto d = al_head(dsts);
    const auto dname = al_nth(int64_t{0}, d);
    const auto dty = al_nth(int64_t{1}, d);
    if (al_truthy(xa_sb_has_p(dname, valtbl))) {
      return xa_air_err(al_cat("air-parse: duplicate SSA value ", dname));
    } else {
      return xa_air_reg_dsts_valtbl(
        al_tail(dsts),
        op,
        facts,
        blk_id,
        idx,
        xa_sb_put(dname, al_list(vid, dty, facts, blk_id, idx, op), valtbl),
        al_cons(dname, valord_rev),
        al_fx_add(vid, int64_t{1})
      );
    }
  }
}

/// Walks all instructions in a block to populate the function's SSA value table and definition order.
[[nodiscard]] AlVal xa_air_reg_insts_valtbl(auto insts, auto i, auto n, auto blk_id, auto valtbl, auto valord_rev, auto vid) {
  if (i >= n) {
    return xa_air_ok(al_list(valtbl, valord_rev, vid));
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto dsts = xa_air_inst_dsts(ins);
    const auto op = xa_air_inst_op(ins);
    const auto facts = xa_air_inst_facts(ins);
    const auto str = xa_air_reg_dsts_valtbl(dsts, op, facts, blk_id, i, valtbl, valord_rev, vid);
    if (al_truthy(xa_air_err_p(str))) {
      return str;
    } else {
      const auto st = al_tail(str);
      return xa_air_reg_insts_valtbl(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        blk_id,
        al_nth(int64_t{0}, st),
        al_nth(int64_t{1}, st),
        al_nth(int64_t{2}, st)
      );
    }
  }
}

/// Parses all blocks in a function while building its value table, definition order, and block-name index.
[[nodiscard]] AlVal xa_air_parse_blocks_loop(auto bforms, auto blk_id, auto blk_acc, auto valtbl, auto valord_rev, auto vid, auto blkidx) {
  if (al_is_null(bforms)) {
    return xa_air_ok(al_list(al_reverse(blk_acc), valtbl, al_reverse(valord_rev), blkidx));
  } else {
    const auto br1 = xa_air_parse_block(al_head(bforms), blk_id);
    if (al_truthy(xa_air_err_p(br1))) {
      return br1;
    } else {
      const auto blk = al_tail(br1);
      const auto bname = xa_air_blk_name(blk);
      const auto nblkidx = al_if((!(al_truthy(xa_sb_has_p(bname, blkidx)))), [&]() { return xa_sb_put(bname, blk_id, blkidx); }, [&]() { return blkidx; });
      const auto stpr = xa_air_reg_params_valtbl(xa_air_blk_params(blk), blk_id, valtbl, valord_rev, vid);
      if (al_truthy(xa_air_err_p(stpr))) {
        return stpr;
      } else {
        const auto stp = al_tail(stpr);
        const auto insts = xa_air_blk_insts(blk);
        const auto stir = xa_air_reg_insts_valtbl(
          insts,
          int64_t{0},
          al_len(insts),
          blk_id,
          al_nth(int64_t{0}, stp),
          al_nth(int64_t{1}, stp),
          al_nth(int64_t{2}, stp)
        );
        if (al_truthy(xa_air_err_p(stir))) {
          return stir;
        } else {
          const auto sti = al_tail(stir);
          return xa_air_parse_blocks_loop(
            al_tail(bforms),
            al_fx_add(blk_id, int64_t{1}),
            al_cons(blk, blk_acc),
            al_nth(int64_t{0}, sti),
            al_nth(int64_t{1}, sti),
            al_nth(int64_t{2}, sti),
            nblkidx
          );
        }
      }
    }
  }
}

/// Validates that an (entry ...) function attribute lists at least one valid exported alias.
[[nodiscard]] AlVal xa_air_entry_attr_valid_p(auto xs) {
  return al_and(al_is_pair(xs), [&]() -> AlVal { return xa_air_entry_aliases_ok_p(xs); });
}

/// Checks that every entry-point alias in an (entry ...) attribute is a non-empty string or non-t symbol.
[[nodiscard]] AlVal xa_air_entry_aliases_ok_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else {
    const auto a = al_head(xs);
    if ((al_is_str(a) && (al_len(a) > int64_t{0})) ||
      (al_is_sym(a) && (!(al_equal(a, true))) && (al_len(al_str(a)) > int64_t{0}))) {
      return xa_air_entry_aliases_ok_p(al_tail(xs));
    } else {
      return nullptr;
    }
  }
}

/// Parses a function's (attrs ...) clause, folding effects/caps bitmasks and preserving extra attributes.
[[nodiscard]] AlVal xa_air_parse_fn_attrs_loop(auto xs, auto effs, auto caps, auto attrs) {
  if (al_is_null(xs)) {
    return xa_air_ok(al_list(effs, caps, al_reverse(attrs)));
  } else {
    const auto x = al_head(xs);
    if (xa_air_reserved_fn_attr_p(x)) {
      return xa_air_err(
        xa_cat3(
          "air-parse: reserved (",
          xa_air_ident_str(al_if(al_is_pair(x), [&]() { return al_head(x); }, [&]() { return x; })),
          " ...) clause"
        )
      );
    } else if (al_is_pair(x) &&
      al_truthy(xa_air_proper_list_p(x)) &&
      al_equal(xa_air_ident_str(al_head(x)), "effects")) {
      const auto er = xa_air_parse_effs_loop(al_tail(x), effs);
      if (al_truthy(xa_air_err_p(er))) {
        return er;
      } else {
        return xa_air_parse_fn_attrs_loop(al_tail(xs), al_tail(er), caps, attrs);
      }
    } else if (al_is_pair(x) &&
      al_truthy(xa_air_proper_list_p(x)) &&
      al_equal(xa_air_ident_str(al_head(x)), "caps")) {
      const auto cr = xa_air_parse_caps_loop(al_tail(x), caps);
      if (al_truthy(xa_air_err_p(cr))) {
        return cr;
      } else {
        return xa_air_parse_fn_attrs_loop(al_tail(xs), effs, al_tail(cr), attrs);
      }
    } else if (al_is_pair(x) &&
      al_truthy(xa_air_proper_list_p(x)) &&
      al_equal(xa_air_ident_str(al_head(x)), "entry")) {
      if (al_truthy(xa_air_entry_attr_valid_p(al_tail(x)))) {
        return xa_air_parse_fn_attrs_loop(
          al_tail(xs),
          effs,
          caps,
          al_cons(al_cons(al_sym("entry"), al_tail(x)), attrs)
        );
      } else {
        return xa_air_err("air-parse: (entry ...) requires non-empty string or symbol aliases");
      }
    } else if (al_is_sym(x) || al_is_str(x)) {
      const auto s = xa_air_ident_str(x);
      if (al_is_str(s)) {
        return xa_air_parse_fn_attrs_loop(al_tail(xs), effs, caps, al_cons(s, attrs));
      } else {
        return xa_air_err("air-parse: empty function attr");
      }
    } else if (al_is_pair(x) && al_truthy(xa_air_proper_list_p(x))) {
      return xa_air_parse_fn_attrs_loop(al_tail(xs), effs, caps, al_cons(x, attrs));
    } else {
      return xa_air_err("air-parse: invalid function attr");
    }
  }
}

/// Parses a (func name (params) [-> (rets)] [(attrs ...)] blocks...) form into an air-fn record.
[[nodiscard]] AlVal xa_air_parse_func(auto form) {
  if (!(al_is_pair(form) &&
    al_truthy(xa_air_proper_list_p(form)) &&
    (xa_list_len(form) >= int64_t{4}))) {
    return xa_air_err("air-parse: malformed func form");
  } else {
    const auto hd = xa_air_ident_str(al_head(form));
    const auto fname = xa_air_ident_str(al_nth(int64_t{1}, form));
    const auto pforms = al_nth(int64_t{2}, form);
    const auto after_p = al_tail(al_tail(al_tail(form)));
    if (!(al_equal(hd, "func"))) {
      return xa_air_err("air-parse: expected (func ...)");
    } else if (al_is_null(fname)) {
      return xa_air_err("air-parse: func name must be non-empty symbol or string");
    } else if (!al_truthy(xa_air_proper_list_p(pforms))) {
      return xa_air_err("air-parse: func params must be a proper list");
    } else {
      const auto pr = xa_air_parse_params_loop(pforms, nullptr);
      if (al_truthy(xa_air_err_p(pr))) {
        return pr;
      } else {
        const auto dpr = xa_air_check_dup_params_loop(al_tail(pr), nullptr);
        if (al_truthy(xa_air_err_p(dpr))) {
          return dpr;
        } else {
          const auto has_arrow = (al_is_pair(after_p) && al_equal(xa_air_ident_str(al_head(after_p)), "->"));
          const auto rr = [&]() -> AlVal {
            if (al_truthy(has_arrow)) {
              if (al_is_pair(al_tail(after_p)) &&
                al_truthy(xa_air_proper_list_p(al_nth(int64_t{1}, after_p)))) {
                return xa_air_parse_rets_loop(al_nth(int64_t{1}, after_p), nullptr);
              } else {
                return xa_air_err("air-parse: -> must be followed by proper return type list");
              }
            } else {
              return xa_air_ok(nullptr);
            }
          }();
          const auto body0 = al_if(al_truthy(has_arrow), [&]() { return al_tail(al_tail(after_p)); }, [&]() { return after_p; });
          if (al_truthy(xa_air_err_p(rr))) {
            return rr;
          } else {
            const auto has_attrs = al_and(
              al_is_pair(body0),
              [&]() -> AlVal {
                return al_and(
                  al_is_pair(al_head(body0)),
                  [&]() -> AlVal {
                    return al_and(
                      xa_air_proper_list_p(al_head(body0)),
                      [&]() -> AlVal {
                        return al_equal(xa_air_ident_str(al_head(al_head(body0))), "attrs");
                      }
                    );
                  }
                );
              }
            );
            const auto ar = al_if(al_truthy(has_attrs), [&]() { return xa_air_parse_fn_attrs_loop(al_tail(al_head(body0)), int64_t{0}, int64_t{0}, nullptr); }, [&]() { return xa_air_ok(al_list(int64_t{0}, int64_t{0}, nullptr)); });
            const auto bforms = al_if(al_truthy(has_attrs), [&]() { return al_tail(body0); }, [&]() { return body0; });
            if (al_truthy(xa_air_err_p(ar))) {
              return ar;
            } else if (al_is_null(bforms)) {
              return xa_air_err("air-parse: func requires at least one block");
            } else {
              const auto br1 = xa_air_parse_blocks_loop(
                bforms,
                int64_t{0},
                nullptr,
                nullptr,
                nullptr,
                int64_t{0},
                nullptr
              );
              if (al_truthy(xa_air_err_p(br1))) {
                return br1;
              } else {
                const auto ai = al_tail(ar);
                const auto bi = al_tail(br1);
                return xa_air_ok(
                  xa_air_mk_fn(
                    fname,
                    al_tail(pr),
                    al_tail(rr),
                    al_nth(int64_t{0}, ai),
                    al_nth(int64_t{1}, ai),
                    xa_air_list_to_vec(al_nth(int64_t{0}, bi)),
                    al_nth(int64_t{1}, bi),
                    al_nth(int64_t{2}, bi),
                    al_nth(int64_t{3}, bi),
                    al_nth(int64_t{2}, ai)
                  )
                );
              }
            }
          }
        }
      }
    }
  }
}

/// Tests whether a value is a non-float integer in the unsigned byte range 0..255.
[[nodiscard]] AlVal xa_air_v_byte_int_p(auto x) {
  return (al_is_int(x) && (!al_is_f64(x)) && (x >= int64_t{0}) && (x <= int64_t{255}));
}

/// Validates that a proper list contains only unsigned byte integers (0..255) for static data payloads.
[[nodiscard]] AlVal xa_air_v_byte_list_ok_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs)) {
    if (al_truthy(xa_air_v_byte_int_p(al_head(xs)))) {
      return xa_air_v_byte_list_ok_p(al_tail(xs));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Tail-recursively verifies that every element of a vector is an unsigned byte (0..255).
[[nodiscard]] AlVal xa_air_v_byte_vec_ok_loop(auto v, auto i, auto n) {
  if (i >= n) {
    return true;
  } else if (al_truthy(xa_air_v_byte_int_p(al_vec_ref(v, i)))) {
    return xa_air_v_byte_vec_ok_loop(v, al_fx_add(i, int64_t{1}), n);
  } else {
    return nullptr;
  }
}

/// Tests whether a value is a vector of valid unsigned bytes (0..255).
[[nodiscard]] AlVal xa_air_v_byte_vec_ok_p(auto v) {
  return al_and(
    al_is_vec(v),
    [&]() -> AlVal {
      return xa_air_v_byte_vec_ok_loop(v, int64_t{0}, al_len(v));
    }
  );
}

/// Validates static (data ...) payload shapes for bytes (string/byte-list/byte-vec) and raw (plus integers).
[[nodiscard]] AlVal xa_air_v_data_payload_ok_p(auto kind, auto payload) {
  if (al_equal(kind, "bytes")) {
    return al_or(
      al_is_str(payload),
      [&]() -> AlVal {
        return al_or(
          xa_air_v_byte_list_ok_p(payload),
          [&]() -> AlVal {
            return xa_air_v_byte_vec_ok_p(payload);
          }
        );
      }
    );
  } else if (al_equal(kind, "raw")) {
    return al_or(
      (al_is_int(payload) && (!al_is_f64(payload))),
      [&]() -> AlVal {
        return al_or(
          al_is_str(payload),
          [&]() -> AlVal {
            return al_or(
              xa_air_v_byte_list_ok_p(payload),
              [&]() -> AlVal {
                return xa_air_v_byte_vec_ok_p(payload);
              }
            );
          }
        );
      }
    );
  } else {
    return true;
  }
}

/// Checks whether a static data kind is a known heap header kind, bytes, or raw.
[[nodiscard]] AlVal xa_air_data_kind_valid_p(auto k) {
  return ((!al_is_null(xa_air_kind_info(k))) || al_equal(k, "bytes") || al_equal(k, "raw"));
}

/// Parses a module-level (data label kind payload) declaration after validating its kind and payload.
[[nodiscard]] AlVal xa_air_parse_data(auto form) {
  if (!(al_is_pair(form) &&
    al_truthy(xa_air_proper_list_p(form)) &&
    al_equal(xa_list_len(form), int64_t{4}))) {
    return xa_air_err("air-parse: (data LABEL KIND PAYLOAD) expects 3 arguments");
  } else {
    const auto lbl = xa_air_ident_str(al_nth(int64_t{1}, form));
    const auto kind = xa_air_ident_str(al_nth(int64_t{2}, form));
    const auto payload = al_nth(int64_t{3}, form);
    if ((!al_is_str(lbl)) || (!al_is_str(kind))) {
      return xa_air_err("air-parse: data label and kind must be non-empty symbols or strings");
    } else if (!al_truthy(xa_air_data_kind_valid_p(kind))) {
      return xa_air_err(al_cat("air-parse: invalid data kind ", kind));
    } else if (!(al_truthy(xa_air_v_data_payload_ok_p(kind, payload)))) {
      return xa_air_err(xa_cat4("air-parse: invalid ", kind, " data payload on ", lbl));
    } else {
      return xa_air_ok(al_list(lbl, kind, payload));
    }
  }
}

/// Partitions top-level module body forms into (attrs ...), (data ...), and (func ...) lists.
[[nodiscard]] AlVal xa_air_parse_mod_items(auto items, auto data_acc, auto fn_acc, auto attr_acc) {
  if (al_is_null(items)) {
    return xa_air_ok(al_list(al_reverse(data_acc), al_reverse(fn_acc), al_reverse(attr_acc)));
  } else {
    const auto it = al_head(items);
    if (!(al_is_pair(it) && al_truthy(xa_air_proper_list_p(it)))) {
      return xa_air_err("air-parse: malformed module item");
    } else {
      const auto hd = xa_air_ident_str(al_head(it));
      if (al_equal(hd, "attrs")) {
        const auto ar = xa_air_parse_str_attrs_loop(al_tail(it), nullptr);
        if (al_truthy(xa_air_err_p(ar))) {
          return ar;
        } else {
          return xa_air_parse_mod_items(
            al_tail(items),
            data_acc,
            fn_acc,
            xa_rev_prepend(al_tail(ar), attr_acc)
          );
        }
      } else if (al_equal(hd, "data")) {
        const auto dr = xa_air_parse_data(it);
        if (al_truthy(xa_air_err_p(dr))) {
          return dr;
        } else {
          return xa_air_parse_mod_items(al_tail(items), al_cons(al_tail(dr), data_acc), fn_acc, attr_acc);
        }
      } else if (al_equal(hd, "func")) {
        const auto fr = xa_air_parse_func(it);
        if (al_truthy(xa_air_err_p(fr))) {
          return fr;
        } else {
          return xa_air_parse_mod_items(al_tail(items), data_acc, al_cons(al_tail(fr), fn_acc), attr_acc);
        }
      } else {
        return xa_air_err(al_cat("air-parse: unknown module item ", al_if(al_is_str(hd), [&]() { return hd; }, [&]() { return ""; })));
      }
    }
  }
}

/// Parses an (air-module name ...) S-expression into a complete air-mod record.
[[nodiscard]] AlVal xa_air_parse_mod(auto form) {
  if (!(al_is_pair(form) &&
    al_truthy(xa_air_proper_list_p(form)) &&
    (xa_list_len(form) >= int64_t{2}))) {
    return xa_air_err("air-parse: expected (air-module NAME ...)");
  } else {
    const auto hd = xa_air_ident_str(al_head(form));
    const auto mname = xa_air_ident_str(al_nth(int64_t{1}, form));
    if (!(al_equal(hd, "air-module"))) {
      return xa_air_err("air-parse: expected air-module");
    } else if (al_is_null(mname)) {
      return xa_air_err("air-parse: module name must be non-empty symbol or string");
    } else {
      const auto ir = xa_air_parse_mod_items(al_tail(al_tail(form)), nullptr, nullptr, nullptr);
      if (al_truthy(xa_air_err_p(ir))) {
        return ir;
      } else {
        const auto info = al_tail(ir);
        return xa_air_ok(
          xa_air_mk_mod(
            mname,
            al_nth(int64_t{0}, info),
            al_nth(int64_t{1}, info),
            al_nth(int64_t{2}, info)
          )
        );
      }
    }
  }
}

/// Reads textual AIR source via xa-std-parse-lisp and parses its single top-level air-module.
[[nodiscard]] AlVal xa_air_parse_str(auto src) {
  if (!al_is_str(src)) {
    return xa_air_err("air-parse: expected string source");
  } else {
    const auto forms = xa_std_parse_lisp(src);
    if (al_is_null(forms)) {
      return xa_air_err("air-parse: empty input");
    } else if (!al_truthy(xa_air_proper_list_p(forms))) {
      return xa_air_err("air-parse: malformed top-level forms");
    } else if (al_is_pair(al_tail(forms))) {
      return xa_air_err("air-parse: expected single air-module form");
    } else {
      return xa_air_parse_mod(al_head(forms));
    }
  }
}

/// Renders a normalized scalar or SIMD vector AIR type to its canonical S-expression string.
[[nodiscard]] std::string xa_air_fmt_type(auto ty) {
  if (al_is_str(ty)) {
    return xa_air_sym_repr(ty);
  } else if (al_is_pair(ty) && al_equal(al_head(ty), al_sym("vec"))) {
    return xa_cat5(
      "(v ",
      xa_air_sym_repr(al_nth(int64_t{1}, ty)),
      " ",
      al_str(al_nth(int64_t{2}, ty)),
      ")"
    );
  } else {
    return "val";
  }
}

/// Renders an atomic or structured AIR refinement fact (kind, tag, range, len-of, len-is, len-class) to canonical text.
[[nodiscard]] std::string xa_air_fmt_fact(auto f) {
  if (al_is_str(f)) {
    return xa_air_sym_repr(f);
  } else if (al_is_pair(f)) {
    const auto hd = al_head(f);
    if (al_equal(hd, "kind")) {
      return al_cat("(kind ", al_cat(xa_air_sym_repr(al_nth(int64_t{1}, f)), ")"));
    } else if (al_equal(hd, "tag")) {
      return al_cat("(tag ", al_cat(al_str(al_nth(int64_t{1}, f)), ")"));
    } else if (al_equal(hd, "range")) {
      return xa_cat5(
        "(range ",
        al_str(al_nth(int64_t{1}, f)),
        " ",
        al_str(al_nth(int64_t{2}, f)),
        ")"
      );
    } else if (al_equal(hd, "len-of")) {
      return al_cat("(len-of ", al_cat(xa_air_sym_repr(al_nth(int64_t{1}, f)), ")"));
    } else if (al_equal(hd, "len-is")) {
      return al_cat("(len-is ", al_cat(al_str(al_nth(int64_t{1}, f)), ")"));
    } else if (al_equal(hd, "len-class")) {
      return al_cat("(len-class ", al_cat(xa_air_sym_repr(al_nth(int64_t{1}, f)), ")"));
    } else if (al_equal(hd, "len-lin") || al_equal(hd, "shape") || al_equal(hd, "cert")) {
      return xa_air_wproof_fmt_fact(f);
    } else {
      return xa_std_format_sexp(f);
    }
  } else {
    return xa_std_format_sexp(f);
  }
}

/// Tail-recursively formats a list of refinement facts into printable strings.
[[nodiscard]] XaAirStrList xa_air_fmt_facts_loop(std::vector<AlVal> fs, XaAirStrList acc) {
  return xa_air_map_list_loop(xa_air_fmt_fact, fs, acc);
}

/// Formats a function or block parameter as (name type) or (name type (facts...)).
[[nodiscard]] std::string xa_air_fmt_param(std::vector<AlVal> p) {
  const auto nm = xa_air_sym_repr(al_nth(int64_t{0}, p));
  const auto ty = xa_air_fmt_type(al_nth(int64_t{1}, p));
  const auto fs = al_nth(int64_t{2}, p);
  if (al_is_null(fs)) {
    return xa_cat5("(", nm, " ", ty, ")");
  } else {
    return xa_cat5(
      "(",
      nm,
      " ",
      ty,
      xa_cat3(" (", xa_air_join_sp(xa_air_fmt_facts_loop(fs, nullptr)), "))")
    );
  }
}

/// Formats a parameter list as a parenthesized, space-separated sequence.
[[nodiscard]] std::string xa_air_fmt_params_loop(std::vector<AlVal> ps, XaAirStrList acc) {
  if (al_list_empty(ps)) {
    return xa_cat3("(", xa_air_join_sp(al_reverse(acc)), ")");
  } else {
    return xa_air_fmt_params_loop(al_tail(ps), al_cons(xa_air_fmt_param(al_head(ps)), acc));
  }
}

/// Formats a function's return type list as a parenthesized, space-separated sequence.
[[nodiscard]] std::string xa_air_fmt_rets_loop(std::vector<AlVal> rs, XaAirStrList acc) {
  if (al_list_empty(rs)) {
    return xa_cat3("(", xa_air_join_sp(al_reverse(acc)), ")");
  } else {
    return xa_air_fmt_rets_loop(al_tail(rs), al_cons(xa_air_fmt_type(al_head(rs)), acc));
  }
}

/// Renders a float immediate as (f literal) for hex/numeric literals or (f "str") for special values.
[[nodiscard]] std::string xa_air_fmt_imm_f(std::string s) {
  if (al_truthy(xa_air_hex_imm_p(s)) || al_truthy(xa_std_fl_lit_p(s))) {
    return xa_cat3("(f ", s, ")");
  } else {
    return xa_cat3("(f ", xa_std_escape_str(s), ")");
  }
}

/// Renders a non-block-ref AIR operand (SSA var or tagged immediate) into canonical syntax.
[[nodiscard]] std::string xa_air_fmt_simple_operand(auto opnd) {
  if (!al_is_pair(opnd)) {
    return xa_std_format_sexp(opnd);
  } else {
    const auto tag = al_head(opnd);
    if (al_equal(tag, al_sym("var"))) {
      return xa_air_sym_repr(al_nth(int64_t{1}, opnd));
    } else if (al_equal(tag, al_sym("imm-i"))) {
      return xa_cat3("(i ", al_str(al_nth(int64_t{1}, opnd)), ")");
    } else if (al_equal(tag, al_sym("imm-f"))) {
      return xa_air_fmt_imm_f(al_nth(int64_t{1}, opnd));
    } else if (al_equal(tag, al_sym("imm-nil"))) {
      return "nil";
    } else if (al_equal(tag, al_sym("imm-t"))) {
      return "t";
    } else if (al_equal(tag, al_sym("imm-sym"))) {
      return xa_cat3("(sym ", xa_air_sym_repr(al_nth(int64_t{1}, opnd)), ")");
    } else if (al_equal(tag, al_sym("imm-str"))) {
      return xa_cat3("(str ", xa_std_escape_str(al_nth(int64_t{1}, opnd)), ")");
    } else if (al_equal(tag, al_sym("imm-data"))) {
      return xa_cat3("(data ", xa_air_sym_repr(al_nth(int64_t{1}, opnd)), ")");
    } else if (al_equal(tag, al_sym("imm-type"))) {
      return xa_cat3("(type ", xa_air_fmt_type(al_nth(int64_t{1}, opnd)), ")");
    } else if (al_equal(tag, al_sym("imm-kind"))) {
      return xa_cat3("(kind ", xa_air_sym_repr(al_nth(int64_t{1}, opnd)), ")");
    } else if (al_equal(tag, al_sym("imm-fact"))) {
      return xa_cat3("(fact ", xa_air_fmt_fact(al_nth(int64_t{1}, opnd)), ")");
    } else if (al_equal(tag, al_sym("blk-ref"))) {
      throw std::runtime_error(al_str("air-print: nested blk-ref not allowed in block-ref args"));
    } else {
      return xa_std_format_sexp(opnd);
    }
  }
}

/// Tail-recursively formats a list of simple operands into canonical text fragments.
[[nodiscard]] XaAirStrList xa_air_fmt_simple_op_list_loop(std::vector<AlVal> xs, XaAirStrList acc) {
  return xa_air_map_list_loop(xa_air_fmt_simple_operand, xs, acc);
}

/// Renders a block reference as a parenthesized (label args...) form (used in switch and h.case arms).
[[nodiscard]] std::string xa_air_fmt_blk_ref_list(std::vector<AlVal> br1) {
  const auto bn = xa_air_sym_repr(al_nth(int64_t{1}, br1));
  const auto args = al_nth(int64_t{2}, br1);
  if (al_is_null(args)) {
    return xa_cat3("(", bn, ")");
  } else {
    return xa_cat4(
      "(",
      bn,
      " ",
      al_cat(xa_air_join_sp(xa_air_fmt_simple_op_list_loop(args, nullptr)), ")")
    );
  }
}

/// Renders a br target as bare label when nullary or (label args...) when passing block arguments.
[[nodiscard]] std::string xa_air_fmt_blk_ref_br(std::vector<AlVal> br1) {
  const auto bn = xa_air_sym_repr(al_nth(int64_t{1}, br1));
  const auto args = al_nth(int64_t{2}, br1);
  if (al_is_null(args)) {
    return bn;
  } else {
    return xa_cat4(
      "(",
      bn,
      " ",
      al_cat(xa_air_join_sp(xa_air_fmt_simple_op_list_loop(args, nullptr)), ")")
    );
  }
}

/// Renders a switch arm key as a decimal integer or canonical AIR symbol.
[[nodiscard]] std::string xa_air_fmt_sw_key(auto k) {
  if (al_is_int(k)) {
    return al_str(k);
  } else {
    return xa_air_sym_repr(k);
  }
}

/// Renders a (sw-arm key blk-ref) entry as (key (label args...)).
[[nodiscard]] std::string xa_air_fmt_sw_arm(std::vector<AlVal> arm) {
  const auto k = xa_air_fmt_sw_key(al_nth(int64_t{1}, arm));
  const auto br1 = xa_air_fmt_blk_ref_list(al_nth(int64_t{2}, arm));
  return xa_cat5("(", k, " ", br1, ")");
}

/// Renders any instruction operand, including (blk label args...) references and sw-arm entries.
[[nodiscard]] std::string xa_air_fmt_operand(auto opnd) {
  if (!al_is_pair(opnd)) {
    return xa_std_format_sexp(opnd);
  } else {
    const auto tag = al_head(opnd);
    if (al_equal(tag, al_sym("blk-ref"))) {
      const auto bn = xa_air_sym_repr(al_nth(int64_t{1}, opnd));
      const auto args = al_nth(int64_t{2}, opnd);
      if (al_is_null(args)) {
        return xa_cat3("(blk ", bn, ")");
      } else {
        return xa_cat3(
          "(blk ",
          bn,
          al_cat(" ", al_cat(xa_air_join_sp(xa_air_fmt_simple_op_list_loop(args, nullptr)), ")"))
        );
      }
    } else if (al_equal(tag, al_sym("sw-arm"))) {
      return xa_air_fmt_sw_arm(al_narrow<std::vector<AlVal>>(opnd));
    } else {
      return xa_air_fmt_simple_operand(opnd);
    }
  }
}

/// Tail-recursively formats a list of general AIR operands into canonical strings.
[[nodiscard]] XaAirStrList xa_air_fmt_op_list_loop(std::vector<AlVal> xs, XaAirStrList acc) {
  return xa_air_map_list_loop(xa_air_fmt_operand, xs, acc);
}

/// Renders an attribute entry as its dedicated clause (ord/reuse/cap/eff) or generic (attr k v).
[[nodiscard]] AlVal xa_air_fmt_attr(auto kv) {
  if (!(al_is_pair(kv) && al_is_pair(al_tail(kv)))) {
    return xa_cat3("(attr unknown ", xa_std_format_sexp(kv), ")");
  } else {
    const auto k = al_nth(int64_t{0}, kv);
    const auto v = al_nth(int64_t{1}, kv);
    if (al_equal(k, "ord")) {
      return xa_cat3(
        "(ord ",
        al_if(al_is_str(v), [&]() { return xa_air_sym_repr(v); }, [&]() { return xa_std_format_sexp(v); }),
        ")"
      );
    } else if (al_equal(k, "reuse")) {
      if (al_is_null(v)) {
        return "(reuse nil)";
      } else {
        return "(reuse t)";
      }
    } else if (al_equal(k, "wproof")) {
      return xa_air_wproof_fmt_clause(v);
    } else if (al_equal(k, "cap")) {
      return xa_cat3(
        "(cap ",
        al_if(al_is_str(v), [&]() { return xa_air_sym_repr(v); }, [&]() { return xa_std_format_sexp(v); }),
        ")"
      );
    } else if (al_equal(k, "eff")) {
      if (al_is_int(v)) {
        const auto names = xa_air_eff_names(v);
        if (al_is_null(names)) {
          return "(eff 0)";
        } else {
          return xa_cat3("(eff ", xa_air_join_sp(names), ")");
        }
      } else {
        return xa_cat3(
          "(eff ",
          al_if(al_is_str(v), [&]() { return xa_air_sym_repr(v); }, [&]() { return xa_std_format_sexp(v); }),
          ")"
        );
      }
    } else {
      return xa_cat5(
        "(attr ",
        al_if(al_is_str(k), [&]() { return xa_air_sym_repr(k); }, [&]() { return xa_std_format_sexp(k); }),
        " ",
        xa_std_format_sexp(v),
        ")"
      );
    }
  }
}

/// Tail-recursively formats an instruction or terminator attribute list into trailing clause strings.
[[nodiscard]] AlVal xa_air_fmt_attrs_clauses(auto attrs, auto acc) {
  if (al_is_null(attrs)) {
    return al_reverse(acc);
  } else {
    return xa_air_fmt_attrs_clauses(al_tail(attrs), al_cons(xa_air_fmt_attr(al_head(attrs)), acc));
  }
}

/// Extracts the integer source position from a plain fixnum or an inlined `#(inl pos chain)` tag.
[[nodiscard]] AlVal xa_air_fmt_src_pos(auto src) {
  if (al_is_int(src)) {
    return src;
  } else if (al_is_vec(src) && (al_len(src) >= int64_t{2}) && al_eq(al_at_c<0>(src), al_sym("inl"))) {
    return al_at_c<1>(src);
  } else {
    return nullptr;
  }
}

/// Assembles trailing (facts ...), (src ...), and attribute clauses for canonical printing.
[[nodiscard]] AlVal xa_air_fmt_tail_clauses(auto facts, auto src, auto attrs) {
  const auto c1 = [&]() -> AlVal {
    if (al_is_null(facts)) {
      return nullptr;
    } else {
      return al_list(
        xa_cat3(
          "(facts ",
          xa_air_join_sp(xa_air_fmt_facts_loop(al_narrow<std::vector<AlVal>>(facts), nullptr)),
          ")"
        )
      );
    }
  }();
  const auto spos = xa_air_fmt_src_pos(src);
  const auto c2 = al_if(al_is_null(spos), [&]() { return c1; }, [&]() { return xa_append_fast(c1, al_list(xa_cat3("(src ", al_str(spos), ")"))); });
  const auto c3 = al_if(al_is_null(attrs), [&]() { return c2; }, [&]() { return xa_append_fast(c2, xa_air_fmt_attrs_clauses(attrs, nullptr)); });
  return c3;
}

/// Formats a single SSA destination binding as (name type).
[[nodiscard]] AlVal xa_air_fmt_dst(auto d) {
  return xa_cat5(
    "(",
    xa_air_sym_repr(al_nth(int64_t{0}, d)),
    " ",
    xa_air_fmt_type(al_nth(int64_t{1}, d)),
    ")"
  );
}

/// Formats a multi-value SSA destination list as ((v1 t1) (v2 t2) ...).
[[nodiscard]] AlVal xa_air_fmt_dsts_loop(auto ds, auto acc) {
  if (al_is_null(ds)) {
    return xa_cat3("(", xa_air_join_sp(al_reverse(acc)), ")");
  } else {
    return xa_air_fmt_dsts_loop(al_tail(ds), al_cons(xa_air_fmt_dst(al_head(ds)), acc));
  }
}

/// Formats an instruction's destination list, omitting outer parens for single-result bindings.
[[nodiscard]] AlVal xa_air_fmt_dsts(auto ds) {
  if (al_is_null(al_tail(ds))) {
    return xa_air_fmt_dst(al_head(ds));
  } else {
    return xa_air_fmt_dsts_loop(ds, nullptr);
  }
}

/// Separates h.case arguments into formatted arms, the optional default block ref, and trailing operands.
[[nodiscard]] AlVal xa_air_split_hcase_args(auto xs, auto arms_acc, auto def_blk, auto extra_acc) {
  if (al_is_null(xs)) {
    return al_list(al_reverse(arms_acc), def_blk, al_reverse(extra_acc));
  } else {
    const auto x = al_head(xs);
    if (al_is_pair(x) &&
      al_equal(al_head(x), al_sym("sw-arm")) &&
      al_is_null(def_blk) &&
      al_is_null(extra_acc)) {
      return xa_air_split_hcase_args(
        al_tail(xs),
        al_cons(xa_air_fmt_sw_arm(x), arms_acc),
        def_blk,
        extra_acc
      );
    } else if (al_is_pair(x) &&
      al_equal(al_head(x), al_sym("blk-ref")) &&
      al_is_null(def_blk) &&
      al_is_null(extra_acc)) {
      return xa_air_split_hcase_args(al_tail(xs), arms_acc, x, extra_acc);
    } else {
      return xa_air_split_hcase_args(
        al_tail(xs),
        arms_acc,
        def_blk,
        al_cons(xa_air_fmt_operand(x), extra_acc)
      );
    }
  }
}

/// Formats h.case into its canonical grouped-arms and (default ...) token sequence.
[[nodiscard]] AlVal xa_air_fmt_hcase_parts(auto args) {
  if (al_is_null(args)) {
    return al_list("h.case");
  } else {
    const auto vstr = xa_air_fmt_operand(al_head(args));
    const auto hc = xa_air_split_hcase_args(al_tail(args), nullptr, nullptr, nullptr);
    const auto arms = al_nth(int64_t{0}, hc);
    const auto def_blk = al_nth(int64_t{1}, hc);
    const auto extras = al_nth(int64_t{2}, hc);
    const auto arms_str = xa_cat3("(", xa_air_join_sp(arms), ")");
    const auto p1 = al_list("h.case", vstr, arms_str);
    const auto p2 = al_if(al_is_null(def_blk), [&]() { return p1; }, [&]() { return xa_append_fast(p1, al_list(xa_cat3("(default ", xa_air_fmt_blk_ref_list(def_blk), ")"))); });
    return xa_append_fast(p2, extras);
  }
}

/// Renders the (op args...) RHS expression of an assignment instruction, special-casing h.case.
[[nodiscard]] AlVal xa_air_fmt_call_str(auto op, auto args) {
  if (al_equal(op, "h.case")) {
    return xa_cat3("(", xa_air_join_sp(xa_air_fmt_hcase_parts(args)), ")");
  } else {
    const auto sop = xa_air_sym_repr(op);
    if (al_is_null(args)) {
      return xa_cat3("(", sop, ")");
    } else {
      return xa_cat5(
        "(",
        sop,
        " ",
        xa_air_join_sp(xa_air_fmt_op_list_loop(al_narrow<std::vector<AlVal>>(args), nullptr)),
        ")"
      );
    }
  }
}

/// Renders a single AIR instruction line (assignment or void form) with 6-space indentation and clauses.
[[nodiscard]] AlVal xa_air_fmt_inst(auto ins) {
  const auto dsts = xa_air_inst_dsts(ins);
  const auto op = xa_air_inst_op(ins);
  const auto args = xa_air_inst_args(ins);
  const auto facts = xa_air_inst_facts(ins);
  const auto src = xa_air_inst_src(ins);
  const auto attrs = xa_air_inst_attrs(ins);
  const auto clauses = xa_air_fmt_tail_clauses(facts, src, attrs);
  if (al_is_null(dsts)) {
    const auto base_parts = al_if(al_equal(op, "h.case"), [&]() { return xa_air_fmt_hcase_parts(args); }, [&]() { return al_cons(xa_air_sym_repr(op), xa_air_fmt_op_list_loop(args, nullptr)); });
    const auto parts = xa_append_fast(base_parts, clauses);
    return xa_cat3("      (", xa_air_join_sp(parts), ")");
  } else {
    const auto dstr = xa_air_fmt_dsts(dsts);
    const auto cstr = xa_air_fmt_call_str(op, args);
    if (al_is_null(clauses)) {
      return xa_cat5("      (= ", dstr, " ", cstr, ")");
    } else {
      return xa_cat5("      (= ", dstr, al_cat(" ", cstr), al_cat(" ", xa_air_join_sp(clauses)), ")");
    }
  }
}

/// Splits a switch terminator's argument tail into formatted arms and the final default block ref.
[[nodiscard]] AlVal xa_air_fmt_switch_arms(auto xs, auto arms_acc) {
  if (al_is_null(xs)) {
    return al_cons(al_reverse(arms_acc), nullptr);
  } else if (al_is_null(al_tail(xs))) {
    return al_cons(al_reverse(arms_acc), al_head(xs));
  } else {
    return xa_air_fmt_switch_arms(al_tail(xs), al_cons(xa_air_fmt_sw_arm(al_head(xs)), arms_acc));
  }
}

/// Renders a block's terminator line with canonical syntax for jump, br, switch, and general terminators.
[[nodiscard]] AlVal xa_air_fmt_term(auto tm) {
  const auto op = xa_air_term_op(tm);
  const auto args = xa_air_term_args(tm);
  const auto src = xa_air_term_src(tm);
  const auto attrs = xa_air_term_attrs(tm);
  const auto clauses = xa_air_fmt_tail_clauses(nullptr, src, attrs);
  const auto core = [&]() -> AlVal {
    if (al_equal(op, "jump") &&
      al_is_pair(args) &&
      al_is_pair(al_head(args)) &&
      al_equal(al_head(al_head(args)), al_sym("blk-ref"))) {
      const auto br1 = al_head(args);
      const auto bn = xa_air_sym_repr(al_nth(int64_t{1}, br1));
      const auto bargs = al_nth(int64_t{2}, br1);
      return al_cons("jump", al_cons(bn, xa_air_fmt_simple_op_list_loop(bargs, nullptr)));
    } else if (al_equal(op, "br") && al_equal(xa_list_len(args), int64_t{3})) {
      return al_list(
        "br",
        xa_air_fmt_operand(al_nth(int64_t{0}, args)),
        xa_air_fmt_blk_ref_br(al_nth(int64_t{1}, args)),
        xa_air_fmt_blk_ref_br(al_nth(int64_t{2}, args))
      );
    } else if (al_equal(op, "switch") && (xa_list_len(args) >= int64_t{2})) {
      const auto vstr = xa_air_fmt_operand(al_head(args));
      const auto sa = xa_air_fmt_switch_arms(al_tail(args), nullptr);
      const auto arms_str = xa_cat3("(", xa_air_join_sp(al_head(sa)), ")");
      const auto def_str = xa_cat3("(default ", xa_air_fmt_blk_ref_list(al_tail(sa)), ")");
      return al_list("switch", vstr, arms_str, def_str);
    } else {
      return al_cons(xa_air_sym_repr(op), xa_air_fmt_op_list_loop(args, nullptr));
    }
  }();
  return xa_cat3("      (", xa_air_join_sp(xa_append_fast(core, clauses)), ")");
}

/// Tail-recursively formats a list of attribute symbol names using canonical escaping.
[[nodiscard]] AlVal xa_air_fmt_sym_list(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xa_air_fmt_sym_list(al_tail(xs), al_cons(xa_air_sym_repr(al_head(xs)), acc));
  }
}

/// Appends all formatted instructions of a basic block onto a reversed string accumulator.
[[nodiscard]] AlVal xa_air_fmt_blk_insts(auto insts, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    return xa_air_fmt_blk_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons("\n", al_cons(xa_air_fmt_inst(al_vec_ref(insts, i)), acc))
    );
  }
}

/// Appends a formatted (block ...) form (header, attrs, instructions, terminator) onto a reversed accumulator.
[[nodiscard]] AlVal xa_air_fmt_block(auto blk, auto acc) {
  const auto bname = xa_air_sym_repr(xa_air_blk_name(blk));
  const auto pstr = xa_air_fmt_params_loop(xa_air_blk_params(blk), nullptr);
  const auto attrs = xa_air_blk_attrs(blk);
  const auto insts = xa_air_blk_insts(blk);
  const auto term = xa_air_blk_term(blk);
  const auto acc1 = al_cons("\n", al_cons(xa_cat4("    (block ", bname, " ", pstr), acc));
  const auto acc2 = al_if(al_is_null(attrs), [&]() { return acc1; }, [&]() { return al_cons("\n", al_cons(xa_cat3("      (attrs ", xa_air_join_sp(xa_air_fmt_sym_list(attrs, nullptr)), ")"), acc1)); });
  const auto acc3 = xa_air_fmt_blk_insts(insts, int64_t{0}, al_len(insts), acc2);
  const auto acc4 = al_cons(")", al_cons(xa_air_fmt_term(term), acc3));
  return acc4;
}

/// Appends all formatted basic blocks of a function onto a reversed string accumulator.
[[nodiscard]] AlVal xa_air_fmt_fn_blocks(auto blocks, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    return xa_air_fmt_fn_blocks(
      blocks,
      al_fx_add(i, int64_t{1}),
      n,
      xa_air_fmt_block(al_vec_ref(blocks, i), al_cons("\n", acc))
    );
  }
}

/// Formats non-effects/non-caps function attributes for inclusion in a function's (attrs ...) clause.
[[nodiscard]] AlVal xa_air_fmt_fn_extra_attrs(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto x = al_head(xs);
    if (al_equal(x, "mod-local")) {
      return xa_air_fmt_fn_extra_attrs(al_tail(xs), acc);
    } else {
      return xa_air_fmt_fn_extra_attrs(
        al_tail(xs),
        al_cons([&]() -> AlVal {
          if (al_is_str(x)) {
            return xa_air_sym_repr(x);
          } else if (al_is_pair(x) && al_equal(al_head(x), "wproof-body")) {
            return xa_air_wproof_fmt_body(x);
          } else {
            return xa_std_format_sexp(x);
          }
        }(), acc)
      );
    }
  }
}

/// Collects formatted (effects ...), (caps ...), and extra attribute entries for a function header.
[[nodiscard]] AlVal xa_air_fmt_fn_attrs(auto fn) {
  const auto effs = xa_air_fn_effects(fn);
  const auto caps = xa_air_fn_caps(fn);
  const auto extra = xa_air_fn_attrs(fn);
  const auto p1 = al_if(al_equal(effs, int64_t{0}), [&]() { return nullptr; }, [&]() { return al_list(xa_cat3("(effects ", xa_air_join_sp(xa_air_eff_names(effs)), ")")); });
  const auto p2 = [&]() -> AlVal {
    if (al_equal(caps, int64_t{0})) {
      return p1;
    } else {
      return xa_append_fast(
        p1,
        al_list(xa_cat3("(caps ", xa_air_join_sp(xa_air_cap_names(caps)), ")"))
      );
    }
  }();
  const auto p3 = al_if(al_is_null(extra), [&]() { return p2; }, [&]() { return xa_append_fast(p2, xa_air_fmt_fn_extra_attrs(extra, nullptr)); });
  return p3;
}

/// Appends a complete formatted (func ...) definition onto a reversed string accumulator.
[[nodiscard]] AlVal xa_air_fmt_fn_into(auto fn, auto acc) {
  const auto fname = xa_air_sym_repr(xa_air_fn_name(fn));
  const auto pstr = xa_air_fmt_params_loop(xa_air_fn_params(fn), nullptr);
  const auto rstr = xa_air_fmt_rets_loop(xa_air_fn_rets(fn), nullptr);
  const auto fattrs = xa_air_fmt_fn_attrs(fn);
  const auto blocks = xa_air_fn_blocks(fn);
  const auto hdr = xa_cat5("  (func ", fname, " ", pstr, al_cat(" -> ", rstr));
  const auto acc1 = al_cons(hdr, acc);
  [[maybe_unused]] const auto _x_th_1 = al_if(al_is_null(fattrs), [&]() { return acc1; }, [&]() { return al_cons(xa_cat3("    (attrs ", xa_air_join_sp(fattrs), ")"), al_cons("\n", acc1)); });
  [[maybe_unused]] const auto _x_th_2 = xa_air_fmt_fn_blocks(blocks, int64_t{0}, al_len(blocks), _x_th_1);
  return al_cons(")", _x_th_2);
}

/// Renders a single air-fn record to a canonical S-expression string.
[[nodiscard]] AlVal xa_air_print_fn(auto fn) {
  return xa_join_rev(xa_air_fmt_fn_into(fn, nullptr));
}

/// Appends all formatted (data ...) declarations of a module onto a reversed string accumulator.
[[nodiscard]] AlVal xa_air_fmt_mod_data(auto ds, auto acc) {
  if (al_is_null(ds)) {
    return acc;
  } else {
    const auto d = al_head(ds);
    const auto line = xa_cat5(
      "  (data ",
      xa_air_sym_repr(al_nth(int64_t{0}, d)),
      " ",
      xa_air_sym_repr(al_nth(int64_t{1}, d)),
      al_cat(" ", al_cat(xa_std_format_sexp(al_nth(int64_t{2}, d)), ")"))
    );
    return xa_air_fmt_mod_data(al_tail(ds), al_cons(line, al_cons("\n", acc)));
  }
}

/// Appends all formatted (func ...) definitions of a module onto a reversed string accumulator.
[[nodiscard]] AlVal xa_air_fmt_mod_funcs(auto fns, auto acc) {
  if (al_is_null(fns)) {
    return acc;
  } else {
    return xa_air_fmt_mod_funcs(al_tail(fns), xa_air_fmt_fn_into(al_head(fns), al_cons("\n", acc)));
  }
}

/// Renders a complete air-mod record to a canonical round-trippable S-expression string.
[[nodiscard]] AlVal xa_air_print_mod(auto mod) {
  const auto mname = xa_air_sym_repr(xa_air_mod_name(mod));
  const auto attrs = xa_air_mod_attrs(mod);
  const auto data = xa_air_mod_data(mod);
  const auto funcs = xa_air_mod_funcs(mod);
  const auto acc0 = al_list(al_cat("(air-module ", mname));
  [[maybe_unused]] const auto _x_th_1 = al_if(al_is_null(attrs), [&]() { return acc0; }, [&]() { return al_cons(xa_cat3("  (attrs ", xa_air_join_sp(xa_air_fmt_sym_list(attrs, nullptr)), ")"), al_cons("\n", acc0)); });
  [[maybe_unused]] const auto _x_th_2 = xa_air_fmt_mod_data(data, _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_air_fmt_mod_funcs(funcs, _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(")", _x_th_3);
  return xa_join_rev(_x_th_4);
}

/// Claim-fact errors of function `fn` (consed onto `acc`): C-F1 `len-lin` / `shape` only on entry and `body_0` loop
/// parameters with peers among the same parameters and never on an instruction; C-F2 no `cert` wrapper anywhere and
/// no claim in AIR-L (a function with no AIR-H operation beyond `h.const` / `h.refine`); C-F3 a `shape` names a
/// `__struct_` symbol; C-N1 no `nt:` string in an attribute, a fact or an `h.const` type.
[[nodiscard]] AlVal xa_air_wproof_fact_errs(auto fn, auto fname, auto acc) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto l_p = (!(al_truthy(xa_air_wproof_h_ops_p(blocks, int64_t{0}))));
  const auto e0 = xa_air_wproof_ps_errs(xa_air_fn_params(fn), xa_air_fn_params(fn), true, l_p, fname, acc);
  const auto e1 = al_if(al_truthy(xa_air_wproof_nt_p(xa_air_fn_attrs(fn), int64_t{4096})), [&]() { return al_cons(al_cat("[AIR verify] ", al_cat(fname, ": nt: string survives (C-N1)")), e0); }, [&]() { return e0; });
  return xa_air_wproof_blk_errs(blocks, int64_t{0}, l_p, fname, e1);
}

/// True when a block of `blocks` from `b` holds an AIR-H operation other than `h.const` / `h.refine`.
[[nodiscard]] AlVal xa_air_wproof_h_ops_p(auto blocks, auto b) {
  if (b >= al_len(blocks)) {
    return nullptr;
  } else if (al_truthy(xa_air_wproof_h_insts_p(xa_air_blk_insts(al_vec_ref(blocks, b)), int64_t{0}))) {
    return true;
  } else {
    return xa_air_wproof_h_ops_p(blocks, al_fx_add(b, int64_t{1}));
  }
}

/// Scan of instructions `i..` for xa-air-wproof-h-ops-p.
[[nodiscard]] AlVal xa_air_wproof_h_insts_p(auto insts, auto i) {
  if (i >= al_len(insts)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto o = al_str(xa_air_inst_op(al_vec_ref(insts, i)));
    return (al_string_eq_at(o, int64_t{0}, "h.") &&
      (!(al_equal(o, "h.const"))) &&
      (!(al_equal(o, "h.refine"))));
  }())) {
    return true;
  } else {
    return xa_air_wproof_h_insts_p(insts, al_fx_add(i, int64_t{1}));
  }
}

/// Errors of blocks `b..`: their parameters (claims allowed only on block 0 and `body_0` of AIR-H) and instructions.
[[nodiscard]] AlVal xa_air_wproof_blk_errs(auto blocks, auto b, auto l_p, auto fname, auto acc) {
  if (b >= al_len(blocks)) {
    return acc;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto ps = xa_air_blk_params(blk);
    const auto e1 = xa_air_wproof_ps_errs(
      ps,
      ps,
      ((b == int64_t{0}) || al_equal(xa_air_blk_name(blk), "body_0")),
      l_p,
      fname,
      acc
    );
    return xa_air_wproof_blk_errs(
      blocks,
      al_fx_add(b, int64_t{1}),
      l_p,
      fname,
      xa_air_wproof_inst_errs(xa_air_blk_insts(blk), int64_t{0}, fname, e1)
    );
  }
}

/// Errors of parameters `ps` (peer scope `all`, claims placed legally when `ok-place` and not AIR-L `l-p`).
[[nodiscard]] AlVal xa_air_wproof_ps_errs(auto ps, auto all, auto ok_place, auto l_p, auto fname, auto acc) {
  if (al_is_null(ps)) {
    return acc;
  } else {
    return xa_air_wproof_ps_errs(
      al_tail(ps),
      all,
      ok_place,
      l_p,
      fname,
      xa_air_wproof_fs_errs(xa_air_v_param_facts(al_head(ps)), all, ok_place, l_p, fname, acc)
    );
  }
}

/// Errors of the fact list `fs` of one parameter.
[[nodiscard]] AlVal xa_air_wproof_fs_errs(auto fs, auto all, auto ok_place, auto l_p, auto fname, auto acc) {
  if (al_is_null(fs)) {
    return acc;
  } else {
    const auto f = al_head(fs);
    const auto h = al_if(al_is_pair(f), [&]() { return al_str(al_head(f)); }, [&]() { return ""; });
    const auto e = [&]() -> AlVal {
      if (al_truthy(xa_air_wproof_nt_p(f, int64_t{256}))) {
        return "nt: string survives (C-N1)";
      } else if (al_equal(h, "cert")) {
        return "internal (cert ...) fact (C-F2)";
      } else if (!(al_equal(h, "len-lin") || al_equal(h, "shape"))) {
        return nullptr;
      } else if (al_truthy(l_p)) {
        return "len-lin / shape claim survives into AIR-L (C-F2)";
      } else if (!al_truthy(ok_place)) {
        return "len-lin / shape claim off an entry or body_0 parameter (C-F1)";
      } else if (al_equal(h, "shape") &&
        (!(al_string_eq_at(al_str(al_nth(int64_t{1}, f)), int64_t{0}, "__struct_")))) {
        return "shape names no struct symbol (C-F3)";
      } else if (al_equal(h, "len-lin") &&
        (!(al_truthy(xa_air_wproof_peers_in_p(al_tail(al_tail(f)), all))))) {
        return "len-lin peer is no parameter of the same list (C-F1)";
      } else {
        return nullptr;
      }
    }();
    return xa_air_wproof_fs_errs(
      al_tail(fs),
      all,
      ok_place,
      l_p,
      fname,
      al_if(al_is_null(e), [&]() { return acc; }, [&]() { return al_cons(al_cat("[AIR verify] ", al_cat(fname, al_cat(": ", e))), acc); })
    );
  }
}

/// True when every `(C P)` term of `ts` names a parameter of `ps`.
[[nodiscard]] AlVal xa_air_wproof_peers_in_p(auto ts, auto ps) {
  if (al_is_null(ts)) {
    return true;
  } else if (al_is_pair(al_head(ts)) &&
    al_truthy(xa_air_wproof_param_named_p(ps, al_str(al_nth(int64_t{1}, al_head(ts)))))) {
    return xa_air_wproof_peers_in_p(al_tail(ts), ps);
  } else {
    return nullptr;
  }
}

/// True when a parameter of `ps` is named `n`.
[[nodiscard]] AlVal xa_air_wproof_param_named_p(auto ps, auto n) {
  if (al_is_null(ps)) {
    return nullptr;
  } else if (al_equal(xa_air_v_param_name(al_head(ps)), n)) {
    return true;
  } else {
    return xa_air_wproof_param_named_p(al_tail(ps), n);
  }
}

/// Errors of instructions `i..`: a claim or `cert` in instruction facts (C-F1 / C-F2) and `nt:` strings (C-N1).
[[nodiscard]] AlVal xa_air_wproof_inst_errs(auto insts, auto i, auto fname, auto acc) {
  if (i >= al_len(insts)) {
    return acc;
  } else {
    const auto x = al_vec_ref(insts, i);
    const auto e = [&]() -> AlVal {
      if (al_truthy(xa_air_wproof_facts_claim_p(xa_air_inst_facts(x)))) {
        return "claim or (cert ...) fact on an instruction (C-F1/C-F2)";
      } else if (al_truthy(xa_air_wproof_nt_p(xa_air_inst_facts(x), int64_t{256})) ||
        al_truthy(xa_air_wproof_nt_p(xa_air_inst_attrs(x), int64_t{256})) ||
        (al_equal(al_str(xa_air_inst_op(x)), "h.const") &&
          al_eq(xa_air_v_op_tag(al_head(xa_air_inst_args(x))), al_sym("imm-type")) &&
          al_truthy(xa_air_wproof_nt_p(xa_air_inst_args(x), int64_t{64})))) {
        return "nt: string survives (C-N1)";
      } else {
        return nullptr;
      }
    }();
    return xa_air_wproof_inst_errs(
      insts,
      al_fx_add(i, int64_t{1}),
      fname,
      al_if(al_is_null(e), [&]() { return acc; }, [&]() { return al_cons(al_cat("[AIR verify] ", al_cat(fname, al_cat(": ", e))), acc); })
    );
  }
}

/// True when the tree `x` (at most `k` nodes visited) holds a string or symbol starting with `nt:`.
[[nodiscard]] AlVal xa_air_wproof_nt_p(auto x, auto k) {
  return xa_air_wproof_nt_loop(al_list(x), k);
}

/// Worklist loop of xa-air-wproof-nt-p.
[[nodiscard]] AlVal xa_air_wproof_nt_loop(auto stk, auto k) {
  if (al_is_null(stk) || (k <= int64_t{0})) {
    return nullptr;
  } else if (al_is_pair(al_head(stk))) {
    return xa_air_wproof_nt_loop(
      al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))),
      al_fx_sub(k, int64_t{1})
    );
  } else if ((al_is_str(al_head(stk)) || (al_is_sym(al_head(stk)) && (!al_is_null(al_head(stk))))) &&
    al_string_eq_at(al_str(al_head(stk)), int64_t{0}, "nt:")) {
    return true;
  } else {
    return xa_air_wproof_nt_loop(al_tail(stk), al_fx_sub(k, int64_t{1}));
  }
}

/// Defensive peer drop (Section 7.1) at the start of the AIR-L pipeline: every `len-of` fact on a parameter that names
/// no value of `fn`, and every `len-lin` / `shape` / `cert` claim, is removed; `fn` itself when none is present.
[[nodiscard]] AlVal xa_air_wproof_peer_drop(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  if (!(al_is_vec(blocks) &&
    (al_truthy(xa_air_wproof_pd_ps_p(xa_air_fn_params(fn), xa_air_fn_valtbl(fn))) ||
      al_truthy(xa_air_wproof_pd_blks_p(blocks, int64_t{0}, xa_air_fn_valtbl(fn)))))) {
    return fn;
  } else {
    return xa_air_mk_fn(
      xa_air_fn_name(fn),
      xa_air_wproof_pd_ps(xa_air_fn_params(fn), xa_air_fn_valtbl(fn), nullptr),
      xa_air_fn_rets(fn),
      xa_air_fn_effects(fn),
      xa_air_fn_caps(fn),
      xa_air_list_to_vec(xa_air_wproof_pd_blks(blocks, int64_t{0}, xa_air_fn_valtbl(fn), nullptr)),
      xa_air_fn_valtbl(fn),
      xa_air_fn_valord(fn),
      xa_air_fn_blkidx(fn),
      xa_air_fn_attrs(fn)
    );
  }
}

/// True for a parameter fact the peer drop removes.
[[nodiscard]] AlVal xa_air_wproof_pd_fact_p(auto f, auto vt) {
  return al_or(
    xa_air_wproof_claim_p(f),
    [&]() -> AlVal {
      return (al_is_pair(f) &&
        al_equal(al_str(al_head(f)), "len-of") &&
        al_is_pair(al_tail(f)) &&
        al_is_null(xa_air_v_val_entry(al_str(al_nth(int64_t{1}, f)), vt)));
    }
  );
}

/// True when a parameter of `ps` carries a fact the peer drop removes.
[[nodiscard]] AlVal xa_air_wproof_pd_ps_p(auto ps, auto vt) {
  if (al_is_null(ps)) {
    return nullptr;
  } else if (al_truthy(xa_air_wproof_pd_fs_p(xa_air_v_param_facts(al_head(ps)), vt))) {
    return true;
  } else {
    return xa_air_wproof_pd_ps_p(al_tail(ps), vt);
  }
}

/// True when the fact list `fs` holds a fact the peer drop removes.
[[nodiscard]] AlVal xa_air_wproof_pd_fs_p(auto fs, auto vt) {
  if (al_is_null(fs)) {
    return nullptr;
  } else if (al_truthy(xa_air_wproof_pd_fact_p(al_head(fs), vt))) {
    return true;
  } else {
    return xa_air_wproof_pd_fs_p(al_tail(fs), vt);
  }
}

/// True when the function or a block of `blocks` (from `b`) carries a fact the peer drop removes.
[[nodiscard]] AlVal xa_air_wproof_pd_blks_p(auto blocks, auto b, auto vt) {
  if (b >= al_len(blocks)) {
    return nullptr;
  } else if (al_truthy(xa_air_wproof_pd_ps_p(xa_air_blk_params(al_vec_ref(blocks, b)), vt))) {
    return true;
  } else {
    return xa_air_wproof_pd_blks_p(blocks, al_fx_add(b, int64_t{1}), vt);
  }
}

/// Parameters `ps` with the dropped facts removed.
[[nodiscard]] AlVal xa_air_wproof_pd_ps(auto ps, auto vt, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    const auto fs = xa_air_wproof_pd_fs(xa_air_v_param_facts(p), vt, nullptr);
    return xa_air_wproof_pd_ps(
      al_tail(ps),
      vt,
      al_cons(al_if(al_is_null(fs), [&]() { return al_list(al_nth(int64_t{0}, p), al_nth(int64_t{1}, p)); }, [&]() { return al_list(al_nth(int64_t{0}, p), al_nth(int64_t{1}, p), fs); }), acc)
    );
  }
}

/// Fact list `fs` without the dropped facts.
[[nodiscard]] AlVal xa_air_wproof_pd_fs(auto fs, auto vt, auto acc) {
  if (al_is_null(fs)) {
    return al_reverse(acc);
  } else if (al_truthy(xa_air_wproof_pd_fact_p(al_head(fs), vt))) {
    return xa_air_wproof_pd_fs(al_tail(fs), vt, acc);
  } else {
    return xa_air_wproof_pd_fs(al_tail(fs), vt, al_cons(al_head(fs), acc));
  }
}

/// Blocks `b..` with the dropped parameter facts removed.
[[nodiscard]] AlVal xa_air_wproof_pd_blks(auto blocks, auto b, auto vt, auto acc) {
  if (b >= al_len(blocks)) {
    return al_reverse(acc);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    return xa_air_wproof_pd_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      vt,
      al_cons([&]() -> AlVal {
        if (al_truthy(xa_air_wproof_pd_ps_p(xa_air_blk_params(blk), vt))) {
          return xa_air_mk_blk(
            xa_air_blk_id(blk),
            xa_air_blk_name(blk),
            xa_air_wproof_pd_ps(xa_air_blk_params(blk), vt, nullptr),
            xa_air_blk_insts(blk),
            xa_air_blk_term(blk),
            xa_air_blk_attrs(blk)
          );
        } else {
          return blk;
        }
      }(), acc)
    );
  }
}

/// Parse a W13-C claim fact form `(len-lin K (C P) ...)` or `(shape NAME)` (head `hd`) into its validated fact; the
/// internal `(cert ...)` wrapper is never accepted from input.
[[nodiscard]] AlVal xa_air_wproof_parse_fact(auto hd, auto form) {
  if (al_equal(hd, "cert")) {
    return xa_air_err("air-parse: reserved (cert ...) fact");
  } else if (al_equal(hd, "shape")) {
    const auto f = al_list("shape", xa_air_ident_str(al_nth(int64_t{1}, form)));
    if ((xa_list_len(form) == int64_t{2}) && al_truthy(xa_air_fact_valid_p(f))) {
      return xa_air_ok(f);
    } else {
      return xa_air_err("air-parse: invalid shape in fact");
    }
  } else {
    const auto ts = xa_air_wproof_parse_terms(al_tail(al_tail(form)), nullptr);
    const auto f = al_if(al_eq(ts, al_sym("bad")), [&]() { return nullptr; }, [&]() { return al_cons("len-lin", al_cons(al_nth(int64_t{1}, form), ts)); });
    if (al_is_pair(f) && al_truthy(xa_air_fact_valid_p(f))) {
      return xa_air_ok(f);
    } else {
      return xa_air_err("air-parse: invalid len-lin in fact");
    }
  }
}

/// `(C "P")` terms of a parsed `len-lin` form, or 'bad.
[[nodiscard]] AlVal xa_air_wproof_parse_terms(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(xs)) &&
    al_truthy(xa_air_proper_list_p(al_head(xs))) &&
    (xa_list_len(al_head(xs)) == int64_t{2}) &&
    al_is_int(al_nth(int64_t{0}, al_head(xs)))) {
    const auto p = xa_air_val_ident_str(al_nth(int64_t{1}, al_head(xs)));
    if (al_is_str(p)) {
      return xa_air_wproof_parse_terms(
        al_tail(xs),
        al_cons(al_list(al_nth(int64_t{0}, al_head(xs)), p), acc)
      );
    } else {
      return al_sym("bad");
    }
  } else {
    return al_sym("bad");
  }
}

/// Canonical text of a claim fact (`len-lin`, `shape`) or of the internal `cert` wrapper (dumps only).
[[nodiscard]] AlVal xa_air_wproof_fmt_fact(auto f) {
  if (al_equal(al_head(f), "cert")) {
    return al_cat("(cert ", al_cat(xa_air_wproof_fmt_claim(al_nth(int64_t{1}, f)), ")"));
  } else {
    return xa_air_wproof_fmt_claim(f);
  }
}

/// Canonical text of a `len-lin` or `shape` claim.
[[nodiscard]] AlVal xa_air_wproof_fmt_claim(auto f) {
  if (!al_is_pair(f)) {
    return xa_std_format_sexp(f);
  } else if (al_equal(al_head(f), "shape")) {
    return al_cat("(shape ", al_cat(xa_air_sym_repr(al_str(al_nth(int64_t{1}, f))), ")"));
  } else {
    return al_cat("(len-lin ", al_cat(al_str(al_nth(int64_t{1}, f)), al_cat(xa_air_wproof_fmt_named(al_tail(al_tail(f)), nullptr), ")")));
  }
}

/// ` (C P)` texts of named `len-lin` terms.
[[nodiscard]] AlVal xa_air_wproof_fmt_named(auto ts, auto acc) {
  if (al_is_null(ts)) {
    return xa_join_rev(acc);
  } else {
    return xa_air_wproof_fmt_named(
      al_tail(ts),
      al_cons(al_cat(" (", al_cat(al_str(al_nth(int64_t{0}, al_head(ts))), al_cat(" ", al_cat(xa_air_sym_repr(al_str(al_nth(int64_t{1}, al_head(ts)))), ")")))), acc)
    );
  }
}

/// Text `(len-lin K (C J) ...)` of a canonical fact `(K . ((J . C) ...))`, peers named by parameter index, or
/// `(shape S)` of a `shape` fact.
[[nodiscard]] AlVal xa_air_wproof_fmt_canon(auto cn) {
  if (al_truthy(xa_air_wproof_shape_p(cn))) {
    return al_cat("(shape ", al_cat(xa_air_sym_repr(al_str(al_nth(int64_t{1}, cn))), ")"));
  } else {
    return al_cat("(len-lin ", al_cat(al_str(al_head(cn)), al_cat(xa_air_wproof_fmt_idx(al_tail(cn), nullptr), ")")));
  }
}

/// ` (C J)` texts of canonical terms.
[[nodiscard]] AlVal xa_air_wproof_fmt_idx(auto ts, auto acc) {
  if (al_is_null(ts)) {
    return xa_join_rev(acc);
  } else {
    return xa_air_wproof_fmt_idx(
      al_tail(ts),
      al_cons(al_cat(" (", al_cat(al_str(al_tail(al_head(ts))), al_cat(" ", al_cat(al_str(al_head(al_head(ts))), ")")))), acc)
    );
  }
}

/// Text of a `wproof` clause `(ID ("ops" V ...) ("wit" (I KIND canon) ...))`: `(attr wproof (ID (ops V ...) (wit (I KIND
/// FACT) ...)))`, printed for dumps only. The compiler parser rejects the reserved `wproof` attribute key, and the
/// generic `(attr ...)` shape keeps the dump readable by `alien-ir-verify`, which treats it as an untrusted claim.
[[nodiscard]] AlVal xa_air_wproof_fmt_clause(auto v) {
  if (!(al_is_pair(v) && al_is_pair(al_tail(v)) && al_is_pair(al_tail(al_tail(v))))) {
    return "(attr wproof ?)";
  } else {
    return al_cat("(attr wproof (", al_cat(xa_air_sym_repr(al_str(al_head(v))), al_cat(" (ops", al_cat(xa_air_wproof_fmt_ops(al_tail(al_nth(int64_t{1}, v)), nullptr), al_cat(") (wit", al_cat(xa_air_wproof_fmt_wits(al_tail(al_nth(int64_t{2}, v)), nullptr), ")))"))))));
  }
}

/// ` V` texts of clause operands (`_` for a non-variable operand).
[[nodiscard]] AlVal xa_air_wproof_fmt_ops(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return xa_join_rev(acc);
  } else {
    return xa_air_wproof_fmt_ops(
      al_tail(xs),
      al_cons(al_cat(" ", al_if(al_is_str(al_head(xs)), [&]() { return xa_air_sym_repr(al_head(xs)); }, [&]() { return "_"; })), acc)
    );
  }
}

/// ` (I KIND FACT)` texts of clause witnesses.
[[nodiscard]] AlVal xa_air_wproof_fmt_wits(auto ws, auto acc) {
  if (al_is_null(ws)) {
    return xa_join_rev(acc);
  } else {
    const auto w = al_head(ws);
    return xa_air_wproof_fmt_wits(
      al_tail(ws),
      al_cons([&]() -> AlVal {
        if (al_is_pair(w) &&
          al_is_pair(al_tail(w)) &&
          al_is_pair(al_tail(al_tail(w))) &&
          al_is_pair(al_nth(int64_t{2}, w))) {
          return al_cat(" (", al_cat(al_str(al_nth(int64_t{0}, w)), al_cat(" ", al_cat(al_str(al_nth(int64_t{1}, w)), al_cat(" ", al_cat(xa_air_wproof_fmt_canon(al_nth(int64_t{2}, w)), ")"))))));
        } else {
          return " ?";
        }
      }(), acc)
    );
  }
}

/// Text of the internal function attribute `("wproof-body" ("twin" ("entry" (I . canon) ...)))` (or `checked`).
[[nodiscard]] AlVal xa_air_wproof_fmt_body(auto x) {
  const auto b = al_if(al_is_pair(al_tail(x)), [&]() { return al_nth(int64_t{1}, x); }, [&]() { return nullptr; });
  const auto k = al_if(al_is_pair(b), [&]() { return al_str(al_head(b)); }, [&]() { return "checked"; });
  const auto es = al_if((al_is_pair(b) && al_is_pair(al_tail(b))), [&]() { return al_tail(al_nth(int64_t{1}, b)); }, [&]() { return nullptr; });
  if (al_equal(k, "twin")) {
    return al_cat("(wproof-body twin (entry", al_cat(xa_air_wproof_fmt_entry(es, nullptr), "))"));
  } else {
    return al_cat("(wproof-body ", al_cat(k, ")"));
  }
}

/// ` (I FACT)` texts of a twin's entry facts.
[[nodiscard]] AlVal xa_air_wproof_fmt_entry(auto es, auto acc) {
  if (al_is_null(es)) {
    return xa_join_rev(acc);
  } else {
    return xa_air_wproof_fmt_entry(
      al_tail(es),
      al_cons(al_cat(" (", al_cat(al_str(al_head(al_head(es))), al_cat(" ", al_cat(xa_air_wproof_fmt_canon(al_tail(al_head(es))), ")")))), acc)
    );
  }
}

/// AIR-L caller text of the self-test: `len(a) = len(b) + 1` guarded by the value-word `l.eq` H2L emits (compare word
/// `cmp`, success branch order `ord`), then `pre` instructions and the site `site` in block `ok`.
[[nodiscard]] AlVal xa_air_wproof_st_src(auto cmp, auto ord, auto pre, auto site) {
  return al_cat("(air-module st (attrs target-independent)\n  (func c ((a val) (b val) (d val)) -> (val)\n    (block entry ((a val) (b val) (d val))\n", al_cat("      (= (r0 val) (call.rt (sym rt_b_len) a))\n      (= (r1 val) (call.rt (sym rt_b_len) b))\n", al_cat("      (= (v2 val) (h.const (i 1)))\n      (= (s val) (call.rt (sym rt_add2) r1 v2))\n", al_cat("      (= (x0 i64) (l.val.bits r0))\n      (= (x1 i64) (l.val.bits ", al_cat(cmp, al_cat("))\n      (= (c0 b1) (l.eq x0 x1))\n      (br c0 ", al_cat(ord, al_cat("))\n    (block ok ()\n", al_cat(pre, al_cat(site, "\n    (block bad ()\n      (trap (sym type)))))\n"))))))))));
}

/// First function of parsed AIR text `src`, or nil.
[[nodiscard]] AlVal xa_air_wproof_st_fn(auto src) {
  const auto pr = xa_air_parse_str(src);
  if (al_is_null(al_head(pr))) {
    return nullptr;
  } else {
    return al_head(xa_air_mod_funcs(al_tail(pr)));
  }
}

/// `fn` with the `wproof` clause `wits` attached to every worker call (instructions and terminators).
[[nodiscard]] AlVal xa_air_wproof_st_attach(auto fn, auto wits) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto sm = xa_air_wproof_st_sites(blocks, int64_t{0}, wits, AlMap{});
  return xa_air_wproof_retarget_fn(fn, sm);
}

/// Retarget map naming each worker call of blocks `b..` with itself as the target and the claimed `wits`.
[[nodiscard]] AlVal xa_air_wproof_st_sites(auto blocks, auto b, auto wits, auto acc) {
  if (b >= al_len(blocks)) {
    return acc;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto term = xa_air_blk_term(blk);
    const auto a1 = [&]() -> AlVal {
      if ((!al_is_null(term)) &&
        al_truthy(xa_air_wproof_st_call_p(al_str(xa_air_term_op(term)), xa_air_term_args(term)))) {
        return al_put(acc, xa_air_wproof_site_key(b, int64_t{-1}), al_list(xa_air_v_callee_name(xa_air_term_args(term)), wits));
      } else {
        return acc;
      }
    }();
    return xa_air_wproof_st_sites(
      blocks,
      al_fx_add(b, int64_t{1}),
      wits,
      xa_air_wproof_st_isites(xa_air_blk_insts(blk), int64_t{0}, b, wits, a1)
    );
  }
}

/// Instruction part of xa-air-wproof-st-sites.
[[nodiscard]] AlVal xa_air_wproof_st_isites(auto insts, auto i, auto b, auto wits, auto acc) {
  if (i >= al_len(insts)) {
    return acc;
  } else {
    const auto x = al_vec_ref(insts, i);
    return xa_air_wproof_st_isites(
      insts,
      al_fx_add(i, int64_t{1}),
      b,
      wits,
      al_if(al_truthy(xa_air_wproof_st_call_p(al_str(xa_air_inst_op(x)), xa_air_inst_args(x))), [&]() { return al_put(acc, xa_air_wproof_site_key(b, i), al_list(xa_air_v_callee_name(xa_air_inst_args(x)), wits)); }, [&]() { return acc; })
    );
  }
}

/// True for a self-test call whose callee has a worker prefix (fixtures only; production uses worker sets).
[[nodiscard]] AlVal xa_air_wproof_st_call_p(auto op, auto args) {
  return al_and(
    (al_equal(op, "call") || al_equal(op, "tailcall")),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(args),
        [&]() -> AlVal {
          return xa_air_wproof_worker_sym_p(xa_air_v_callee_name(args));
        }
      );
    }
  );
}

/// `fn` with every `wproof` clause dropped (its `wproof-calls` attribute kept): a pass that lost the clauses.
[[nodiscard]] AlVal xa_air_wproof_st_strip(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  return xa_air_mk_fn(
    xa_air_fn_name(fn),
    xa_air_fn_params(fn),
    xa_air_fn_rets(fn),
    xa_air_fn_effects(fn),
    xa_air_fn_caps(fn),
    xa_air_list_to_vec(xa_air_wproof_st_strip_blks(blocks, int64_t{0}, nullptr)),
    xa_air_fn_valtbl(fn),
    xa_air_fn_valord(fn),
    xa_air_fn_blkidx(fn),
    xa_air_fn_attrs(fn)
  );
}

/// Blocks `b..` with clause-free terminators.
[[nodiscard]] AlVal xa_air_wproof_st_strip_blks(auto blocks, auto b, auto acc) {
  if (b >= al_len(blocks)) {
    return al_reverse(acc);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto term = xa_air_blk_term(blk);
    return xa_air_wproof_st_strip_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      al_cons(xa_air_mk_blk(
        xa_air_blk_id(blk),
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        xa_air_blk_insts(blk),
        [&]() -> AlVal {
          if (al_is_null(term)) {
            return term;
          } else {
            return xa_air_mk_term(
              xa_air_term_op(term),
              xa_air_term_args(term),
              xa_air_term_src(term),
              xa_air_wproof_drop_clause(xa_air_term_attrs(term), nullptr)
            );
          }
        }(),
        xa_air_blk_attrs(blk)
      ), acc)
    );
  }
}

/// `fn` carrying the twin attribute with entry facts `efs` (in memory; no parser accepts it).
[[nodiscard]] AlVal xa_air_wproof_st_twin(auto fn, auto efs) {
  return xa_air_mk_fn(
    xa_air_fn_name(fn),
    xa_air_fn_params(fn),
    xa_air_fn_rets(fn),
    xa_air_fn_effects(fn),
    xa_air_fn_caps(fn),
    xa_air_fn_blocks(fn),
    xa_air_fn_valtbl(fn),
    xa_air_fn_valord(fn),
    xa_air_fn_blkidx(fn),
    al_cons(al_list("wproof-body", al_list("twin", al_cons("entry", efs))), xa_air_fn_attrs(fn))
  );
}

/// Callee of the terminator call of `fn`'s block named `bname`, else of its first call instruction, else nil.
[[nodiscard]] AlVal xa_air_wproof_st_callee(auto fn, auto bname) {
  const auto b = al_get(xa_air_fn_blkidx(fn), bname);
  const auto blk = al_if(al_is_null(b), [&]() { return nullptr; }, [&]() { return al_vec_ref(xa_air_fn_blocks(fn), b); });
  if (al_is_null(blk)) {
    return nullptr;
  } else {
    return xa_air_wproof_st_first_call(
      al_cons(al_list(
        xa_air_term_op(xa_air_blk_term(blk)),
        xa_air_term_args(xa_air_blk_term(blk)),
        nullptr
      ), al_reverse(xa_air_wproof_triples_insts(xa_air_blk_insts(blk), int64_t{0}, nullptr)))
    );
  }
}

/// Callee of the first call triple of `ts`.
[[nodiscard]] AlVal xa_air_wproof_st_first_call(auto ts) {
  if (al_is_null(ts)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto o = al_str(al_head(al_head(ts)));
    return (al_equal(o, "call") || al_equal(o, "tailcall"));
  }())) {
    return xa_air_v_callee_name(al_nth(int64_t{1}, al_head(ts)));
  } else {
    return xa_air_wproof_st_first_call(al_tail(ts));
  }
}

/// True when AIR-L function `fn` (with `wits` attached unless `bare`) keeps its site in block `ok` on the worker when
/// `keep`, or demotes it to `partner` otherwise, and the strict backstop agrees (no error exactly when kept).
[[nodiscard]] AlVal xa_air_wproof_st_case_p(auto fn, auto wits, auto bare, auto keep, auto partner) {
  if (al_is_null(fn)) {
    return nullptr;
  } else {
    const auto f1 = al_if(al_truthy(bare), [&]() { return fn; }, [&]() { return xa_air_wproof_st_attach(fn, wits); });
    const auto l = xa_air_wproof_l_check(f1);
    const auto errs = xa_air_wproof_verify_mod(al_list(f1, xa_air_wproof_st_callee_twin()), nullptr);
    const auto cn = xa_air_wproof_st_callee(l, "ok");
    if (al_truthy(keep)) {
      return al_and(xa_air_wproof_worker_sym_p(cn), [&]() -> AlVal { return al_is_null(errs); });
    } else {
      return (al_equal(cn, partner) &&
        al_is_pair(errs) &&
        al_is_null(xa_air_wproof_clause_of(xa_air_wproof_st_site_attrs(l))));
    }
  }
}

/// The self-test callee twin `__air_u_f` (entry fact `len(a) = 1 + len(b)`), so the backstop knows it is a worker.
[[nodiscard]] AlVal xa_air_wproof_st_callee_twin() {
  return xa_air_wproof_st_twin(
    xa_air_wproof_st_fn("(air-module st (attrs target-independent)\n  (func __air_u_f ((a val) (b val) (d val)) -> (val)\n    (block entry ((a val) (b val) (d val))\n      (ret a))))\n"),
    al_list(al_cons(int64_t{0}, al_cons(int64_t{1}, al_list(al_cons(int64_t{1}, int64_t{1})))))
  );
}

/// Attributes of the site in block `ok` of `fn` (terminator first, else the first call instruction).
[[nodiscard]] AlVal xa_air_wproof_st_site_attrs(auto fn) {
  const auto b = al_get(xa_air_fn_blkidx(fn), "ok");
  const auto term = al_if(al_is_null(b), [&]() { return nullptr; }, [&]() { return xa_air_blk_term(al_vec_ref(xa_air_fn_blocks(fn), b)); });
  if (al_is_null(term)) {
    return nullptr;
  } else {
    return xa_air_term_attrs(term);
  }
}

/// Pillar C arithmetic bound pins: `x + (2^28 - 2)` and `(-200000000) + 3 * 100000000 + x` normalize, while a literal
/// `2^28` and an accumulator `c0 + sc*k = 2^28 - 1` do not.
[[nodiscard]] AlVal xa_air_wproof_st_bounds_p() {
  const auto fn = xa_air_wproof_st_fn(al_cat("(air-module st (attrs target-independent)\n  (func h ((x val)) -> (val)\n    (block entry ((x val))\n", al_cat("      (= (n val) (call.rt (sym rt_b_len) x))\n      (= (k1 val) (h.const (i 268435454)))\n", al_cat("      (= (e1 val) (h.add n k1))\n      (= (m val) (h.const (i -200000000)))\n      (= (k3 val) (h.const (i 3)))\n", al_cat("      (= (h8 val) (h.const (i 100000000)))\n      (= (p val) (h.mul k3 h8))\n      (= (q val) (h.add m p))\n", al_cat("      (= (e2 val) (h.add q n))\n      (= (big val) (h.const (i 268435456)))\n      (= (e3 val) (h.add n big))\n", al_cat("      (= (one val) (h.const (i 1)))\n      (= (w val) (h.add e1 one))\n", "      (ret n))))\n")))))));
  if (al_is_null(fn)) {
    return nullptr;
  } else {
    const auto fi = xa_air_wproof_h_info(fn);
    return (al_is_pair(xa_air_wproof_h_eval(fi, al_list(al_sym("var"), "e1"))) &&
      al_is_pair(xa_air_wproof_h_eval(fi, al_list(al_sym("var"), "e2"))) &&
      al_is_null(xa_air_wproof_h_eval(fi, al_list(al_sym("var"), "e3"))) &&
      al_is_null(xa_air_wproof_h_eval(fi, al_list(al_sym("var"), "w"))) &&
      al_equal(xa_air_wproof_lin_canon(
        al_cons(int64_t{1}, al_list(al_cons("q", int64_t{2}), al_cons("p", int64_t{1}))),
        xa_sb_put("q", int64_t{1}, xa_sb_put("p", int64_t{0}, AlMap{}))
      ), al_cons(int64_t{1}, al_list(al_cons(int64_t{0}, int64_t{1}), al_cons(int64_t{1}, int64_t{2})))));
  }
}

/// Self-test entry: certify the parsed AIR-H module `src`, then lower its first relied-upon base body after an extra
/// function attribute changed its text; the gate must stop with `wproof: <fn> changed after certification`.
[[nodiscard]] AlVal xa_air_wproof_st_changed(auto src) {
  const auto pr = xa_air_parse_str(src);
  const auto fns = al_if(al_is_null(al_head(pr)), [&]() { return nullptr; }, [&]() { return xa_air_mod_funcs(al_tail(pr)); });
  const auto dk = al_if(al_is_null(fns), [&]() { return AlMap{}; }, [&]() { return xa_air_h2l_build_data_kinds(xa_air_mod_data(al_tail(pr)), AlMap{}); });
  const auto wcr = xa_air_wproof_certify_fns(fns, dk);
  const auto tbl = xa_air_wproof_tbl(al_tail(wcr));
  const auto fn = xa_air_wproof_st_relied(al_head(wcr), tbl);
  if (al_is_null(fn)) {
    return "no certified body";
  } else {
    const auto m = xa_air_mk_fn(
      xa_air_fn_name(fn),
      xa_air_fn_params(fn),
      xa_air_fn_rets(fn),
      xa_air_fn_effects(fn),
      xa_air_fn_caps(fn),
      xa_air_fn_blocks(fn),
      xa_air_fn_valtbl(fn),
      xa_air_fn_valord(fn),
      xa_air_fn_blkidx(fn),
      al_cons("no-loop-vec", xa_air_fn_attrs(fn))
    );
    return xa_air_print_fn(xa_air_h2l_fn_with_data(m, al_tail(wcr)));
  }
}

/// First function of `fns` whose table entry pins its text (a base or twin something relies on), else nil.
[[nodiscard]] AlVal xa_air_wproof_st_relied(auto fns, auto tbl) {
  if (al_is_null(fns) || al_is_null(tbl)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto e = xa_sb_get_val(xa_air_fn_name(al_head(fns)), tbl);
    return ((!al_is_null(e)) && al_is_str(al_at_c<1>(e)));
  }())) {
    return al_head(fns);
  } else {
    return xa_air_wproof_st_relied(al_tail(fns), tbl);
  }
}

/// Self-test entry over AIR-L text `src` (driven by tests/compiler/w13c_wproof_airl_test.aln): the first function,
/// marked a twin with entry facts `efs` when given, gets the `wproof` clause `wits` on every worker call; then
/// xa-air-wproof-l-check runs, and the backstop verifies the clause beside the second function marked a twin with
/// entry facts `cefs`. Returns `(callee-of-block-ok backstop-error-count)`, or `("parse-error" -1)`.
[[nodiscard]] AlVal xa_air_wproof_st_l(auto src, auto wits, auto efs, auto cefs) {
  const auto pr = xa_air_parse_str(src);
  const auto fs = al_if(al_is_null(al_head(pr)), [&]() { return nullptr; }, [&]() { return xa_air_mod_funcs(al_tail(pr)); });
  if (al_is_null(fs)) {
    return al_list("parse-error", int64_t{-1});
  } else {
    const auto f0 = al_if(al_is_null(efs), [&]() { return al_head(fs); }, [&]() { return xa_air_wproof_st_twin(al_head(fs), efs); });
    const auto f1 = xa_air_wproof_st_attach(f0, wits);
    const auto l = xa_air_wproof_l_check(f1);
    const auto tw = al_if(al_is_pair(al_tail(fs)), [&]() { return al_list(xa_air_wproof_st_twin(al_nth(int64_t{1}, fs), cefs)); }, [&]() { return nullptr; });
    return al_list(
      xa_air_wproof_st_callee(l, "ok"),
      xa_list_len(xa_air_wproof_verify_mod(al_cons(f1, tw), nullptr))
    );
  }
}

/// Peer-drop pin (Section 7.1): a block parameter `len-of` fact naming a value the function lacks is removed by
/// xa-air-wproof-peer-drop while one naming a live value stays, and a function without such facts comes back `eq`.
[[nodiscard]] AlVal xa_air_wproof_st_peer_drop_p() {
  const auto fn = xa_air_wproof_st_fn(al_cat("(air-module st (attrs target-independent)\n  (func h ((a val)) -> (val)\n    (block entry ((a val))\n", "      (jump k a a))\n    (block k ((x val ((len-of zz))) (y val ((len-of a))))\n      (ret x))))\n"));
  const auto d = al_if(al_is_null(fn), [&]() { return nullptr; }, [&]() { return xa_air_wproof_peer_drop(fn); });
  const auto ps = al_if(al_is_null(d), [&]() { return nullptr; }, [&]() { return xa_air_blk_params(al_at_c<1>(xa_air_fn_blocks(d))); });
  return (al_is_pair(ps) &&
    al_is_null(xa_air_v_param_facts(al_nth(int64_t{0}, ps))) &&
    al_equal(xa_air_v_param_facts(al_nth(int64_t{1}, ps)), al_list(al_list("len-of", "a"))) &&
    al_eq(xa_air_wproof_peer_drop(d), d));
}

/// Self-test helper: verify AIR-L len/range IPA (call + tailcall), AIR-H plist IPA, x86-64 sv-nomv promotion,
/// and KD constant seeding all propagate W13-C worker (`__air_u_*`) call sites into their checked fallback partners.
[[nodiscard]] AlVal xa_air_wproof_ipa_st_p() {
  const auto lr_src = al_cat("(air-module st_wp_lr\n", "  (func f ((w val (fix))) -> (val) (attrs (ipa-owner main))\n", "    (block entry ((w val (fix))) (ret w)))\n", "  (func __air_u_f ((w val (fix))) -> (val) (attrs (ipa-owner main))\n", "    (block entry ((w val (fix))) (ret w)))\n", "  (func main ((k val)) -> (val) (attrs entry)\n", "    (block entry ((k val)) (= (z val) (h.const (i 0)) (facts fix))\n", "      (= (o val) (h.const (i 1)) (facts fix)) (= (r0 val) (call (sym __air_u_f) z))\n", "      (= (r1 val) (call (sym f) o)) (ret r1))))");
  const auto tc_src = al_cat("(air-module st_wp_tc\n", "  (func f ((w val (fix))) -> (val) (attrs (ipa-owner main))\n", "    (block entry ((w val (fix))) (ret w)))\n", "  (func __air_u_f ((w val (fix))) -> (val) (attrs (ipa-owner main))\n", "    (block entry ((w val (fix))) (ret w)))\n", "  (func main ((k val)) -> (val) (attrs entry)\n", "    (block entry ((k val)) (= (z val) (h.const (i 0)) (facts fix))\n", "      (= (o val) (h.const (i 2)) (facts fix)) (= (r1 val) (call (sym f) o))\n", "      (tailcall (sym __air_u_f) z))))");
  const auto pl_src = al_cat("(air-module st_wp_pl\n", "  (func f ((x val)) -> (val) (attrs (ipa-owner main))\n", "    (block entry ((x val)) (ret x)))\n", "  (func __air_u_f ((x val)) -> (val) (attrs (ipa-owner main))\n", "    (block entry ((x val)) (ret x)))\n", "  (func main ((k val)) -> (val) (attrs entry)\n", "    (block entry ((k val)) (= (n val) (h.const (i 42)) (facts fix))\n", "      (= (e val) (h.const nil) (facts (tag 7))) (= (r0 val) (call (sym __air_u_f) n))\n", "      (= (r1 val) (call (sym f) e)) (ret r1))))");
  const auto sv_src = al_cat("(air-module st_wp_sv\n", "  (func f ((x val)) -> (val) (attrs (effects read write alloc))\n", "    (block entry ((x val)) (= (r val) (call.rt (sym rt_b_apply) x x)) (ret r)))\n", "  (func __air_u_f ((x val)) -> (val)\n", "    (block entry ((x val)) (ret x)))\n", "  (func caller ((x val)) -> (val) (attrs (ipa-owner main))\n", "    (block entry ((x val)) (= (r val) (call (sym __air_u_f) x)) (ret r))))");
  const auto kd_src = al_cat("(air-module st_wp_kd\n", "  (func f ((w val (fix))) -> (val) (block entry ((w val (fix))) (ret w)))\n", "  (func __air_u_f ((w val (fix))) -> (val) (block entry ((w val (fix))) (ret w)))\n", "  (func main ((k val)) -> (val) (attrs entry)\n", "    (block entry ((k val)) (= (a val) (h.const (i -5)) (facts fix))\n", "      (= (b val) (h.const (i 10)) (facts fix)) (= (r0 val) (call (sym __air_u_f) a))\n", "      (= (r1 val) (call (sym f) b)) (ret r1))))");
  const auto lr_p = xa_air_parse_str(lr_src);
  const auto tc_p = xa_air_parse_str(tc_src);
  const auto pl_p = xa_air_parse_str(pl_src);
  const auto sv_p = xa_air_parse_str(sv_src);
  const auto kd_p = xa_air_parse_str(kd_src);
  const auto lr_fns = al_if(al_truthy(xa_air_err_p(lr_p)), [&]() { return nullptr; }, [&]() { return xa_air_ipa_len_range_l_mod(xa_air_mod_funcs(al_tail(lr_p)), nullptr); });
  const auto tc_fns = al_if(al_truthy(xa_air_err_p(tc_p)), [&]() { return nullptr; }, [&]() { return xa_air_ipa_len_range_l_mod(xa_air_mod_funcs(al_tail(tc_p)), nullptr); });
  const auto pl_fns = al_if(al_truthy(xa_air_err_p(pl_p)), [&]() { return nullptr; }, [&]() { return xa_air_ipa_plist_mod(xa_air_mod_funcs(al_tail(pl_p)), AlMap{}); });
  const auto sv_fns0 = al_if(al_truthy(xa_air_err_p(sv_p)), [&]() { return nullptr; }, [&]() { return xa_air_mod_funcs(al_tail(sv_p)); });
  const auto sv_c0 = [&]() -> AlVal {
    if (al_is_pair(sv_fns0) &&
      al_is_pair(al_tail(sv_fns0)) &&
      al_is_pair(al_tail(al_tail(sv_fns0)))) {
      return al_nth(int64_t{2}, sv_fns0);
    } else {
      return nullptr;
    }
  }();
  const auto sv_c1 = [&]() -> AlVal {
    if (al_is_null(sv_c0)) {
      return nullptr;
    } else {
      return xa_air_mk_fn(
        xa_air_fn_name(sv_c0),
        xa_air_fn_params(sv_c0),
        xa_air_fn_rets(sv_c0),
        xa_air_fn_effects(sv_c0),
        xa_air_fn_caps(sv_c0),
        xa_air_fn_blocks(sv_c0),
        xa_air_fn_valtbl(sv_c0),
        xa_air_fn_valord(sv_c0),
        xa_air_fn_blkidx(sv_c0),
        al_cons("sv-nomv-a64", xa_air_fn_attrs(sv_c0))
      );
    }
  }();
  const auto sv_fns = al_if(al_is_null(sv_c1), [&]() { return nullptr; }, [&]() { return xa_air_ipa_svnm_promote_x64(al_list(al_nth(int64_t{0}, sv_fns0), al_nth(int64_t{1}, sv_fns0), sv_c1)); });
  const auto kd_sr = al_if(al_truthy(xa_air_err_p(kd_p)), [&]() { return nullptr; }, [&]() { return xa_air_opt_kd_collect_seeds(xa_air_mod_funcs(al_tail(kd_p)), nullptr); });
  const auto lr_r = al_if(al_is_pair(lr_fns), [&]() { return xa_air_opt_kb_param_rng(xa_air_v_param_facts(al_head(xa_air_fn_params(al_head(lr_fns))))); }, [&]() { return nullptr; });
  const auto tc_r = al_if(al_is_pair(tc_fns), [&]() { return xa_air_opt_kb_param_rng(xa_air_v_param_facts(al_head(xa_air_fn_params(al_head(tc_fns))))); }, [&]() { return nullptr; });
  const auto pl_fs = al_if(al_is_pair(pl_fns), [&]() { return xa_air_v_param_facts(al_head(xa_air_fn_params(al_head(pl_fns)))); }, [&]() { return nullptr; });
  const auto sv_ok = (al_is_pair(sv_fns) &&
    al_is_pair(al_tail(al_tail(sv_fns))) &&
    (!(al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(al_nth(int64_t{2}, sv_fns)), "sv-nomv")))));
  const auto kd_tup = al_if(al_is_pair(kd_sr), [&]() { return al_get(al_tail(kd_sr), "f"); }, [&]() { return nullptr; });
  const auto kd_ok = (al_is_pair(kd_tup) &&
    al_is_pair(al_head(kd_tup)) &&
    (al_head(al_head(kd_tup)) <= int64_t{-40}));
  return al_and(
    al_is_pair(lr_r),
    [&]() -> AlVal {
      return al_and(
        (al_head(lr_r) <= int64_t{0}),
        [&]() -> AlVal {
          return al_and(
            (al_tail(lr_r) >= int64_t{1}),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(tc_r),
                [&]() -> AlVal {
                  return al_and(
                    (al_head(tc_r) <= int64_t{0}),
                    [&]() -> AlVal {
                      return al_and(
                        (al_tail(tc_r) >= int64_t{2}),
                        [&]() -> AlVal {
                          return al_and(
                            al_is_null(pl_fs),
                            [&]() -> AlVal {
                              return al_and(sv_ok, [&]() -> AlVal { return kd_ok; });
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

/// True when `pred` is a valid IEEE-754 floating-point comparison predicate for `l.fcmp`.
[[nodiscard]] bool xa_air_v_fcmp_pred_ok_p(auto pred) {
  const auto p = al_string_downcase(al_str(pred));
  return (al_equal(p, "eq") ||
    al_equal(p, "ne") ||
    al_equal(p, "lt") ||
    al_equal(p, "le") ||
    al_equal(p, "gt") ||
    al_equal(p, "ge") ||
    al_equal(p, "oeq") ||
    al_equal(p, "one") ||
    al_equal(p, "olt") ||
    al_equal(p, "ole") ||
    al_equal(p, "ogt") ||
    al_equal(p, "oge") ||
    al_equal(p, "ueq") ||
    al_equal(p, "une") ||
    al_equal(p, "ult") ||
    al_equal(p, "ule") ||
    al_equal(p, "ugt") ||
    al_equal(p, "uge") ||
    al_equal(p, "ord") ||
    al_equal(p, "uno") ||
    al_equal(p, "==") ||
    al_equal(p, "!=") ||
    al_equal(p, "<") ||
    al_equal(p, "<=") ||
    al_equal(p, ">") ||
    al_equal(p, ">="));
}

/// Validate optional `scale` and `off` operands of `l.loadx` (`has-val-p` nil) / `l.storex` (`has-val-p` t) are i64.
[[nodiscard]] AlVal xa_air_v_check_idx_tail(auto rem, auto has_val_p, auto valtbl, auto fn_name, auto blk_name, auto src, auto opstr, auto errs) {
  const auto nrem = xa_list_len(rem);
  const auto has_sc = (nrem >= (al_truthy(has_val_p) ? int64_t{4} : int64_t{3}));
  const auto has_off = (nrem >= (al_truthy(has_val_p) ? int64_t{5} : int64_t{4}));
  const auto sty = al_if(al_truthy(has_sc), [&]() { return xa_air_v_op_type(al_nth(int64_t{2}, rem), valtbl); }, [&]() { return nullptr; });
  const auto oty = al_if(al_truthy(has_off), [&]() { return xa_air_v_op_type(al_nth(int64_t{3}, rem), valtbl); }, [&]() { return nullptr; });
  const auto e1 = al_if(((!al_truthy(has_sc)) || ((!al_is_null(sty)) && al_truthy(xa_air_v_type_is_p(sty, "i64")))), [&]() { return errs; }, [&]() { return xa_air_v_push_err(errs, fn_name, blk_name, src, al_cat(opstr, " scale must be i64")); });
  if ((!al_truthy(has_off)) || ((!al_is_null(oty)) && al_truthy(xa_air_v_type_is_p(oty, "i64")))) {
    return e1;
  } else {
    return xa_air_v_push_err(e1, fn_name, blk_name, src, al_cat(opstr, " offset must be i64"));
  }
}

/// Reject writes or atomic RMWs targeting static read-only `(data ...)` in unprivileged AIR modules.
[[nodiscard]] AlVal xa_air_v_check_mut_base(auto base_op, auto priv_p, auto fn_name, auto blk_name, auto src, auto opstr, auto errs) {
  if (al_is_null(priv_p) && al_eq(xa_air_v_op_tag(base_op), al_sym("imm-data"))) {
    return xa_air_v_push_err(
      errs,
      fn_name,
      blk_name,
      src,
      al_cat(opstr, " illegal on immutable static data base")
    );
  } else {
    return errs;
  }
}

/// Check typing of `l.fcmp` (valid IEEE-754 predicate, 1 b1 dst, matching float operands).
[[nodiscard]] AlVal xa_air_v_check_fcmp(auto args, auto ndsts, auto d0ty, auto valtbl, auto fn_name, auto blk_name, auto src, auto errs) {
  const auto has_p = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")));
  const auto rem = al_if(al_truthy(has_p), [&]() { return al_tail(args); }, [&]() { return args; });
  const auto a0ty = al_if(al_is_pair(rem), [&]() { return xa_air_v_op_type(al_nth(int64_t{0}, rem), valtbl); }, [&]() { return nullptr; });
  const auto a1ty = al_if((al_is_pair(rem) && al_is_pair(al_tail(rem))), [&]() { return xa_air_v_op_type(al_nth(int64_t{1}, rem), valtbl); }, [&]() { return nullptr; });
  const auto e0 = al_if(((!al_truthy(has_p)) || xa_air_v_fcmp_pred_ok_p(xa_air_v_op_arg1(al_head(args)))), [&]() { return errs; }, [&]() { return xa_air_v_push_err(errs, fn_name, blk_name, src, "l.fcmp unknown predicate"); });
  const auto e1 = al_if(((ndsts == int64_t{1}) && al_truthy(xa_air_v_type_is_p(d0ty, "b1"))), [&]() { return e0; }, [&]() { return xa_air_v_push_err(e0, fn_name, blk_name, src, "l.fcmp must produce 1 b1 dst"); });
  if (al_truthy(xa_air_v_float_type_p(a0ty)) &&
    al_truthy(xa_air_v_float_type_p(a1ty)) &&
    al_truthy(xa_air_type_eq_p(a0ty, a1ty))) {
    return e1;
  } else {
    return xa_air_v_push_err(e1, fn_name, blk_name, src, "l.fcmp expects matching float operands");
  }
}

/// Rename ops/insts/blocks of one unrolled copy `k` (blocks in `lset` get suffix `sfx`; header back-edges target `nxt-h`).
// local
[[nodiscard]] AlVal xa_air_r2u_ren_bargs(auto ops, auto vren, auto acc) {
  if (al_is_null(ops)) {
    return al_reverse(acc);
  } else {
    const auto op = al_head(ops);
    const auto nv = al_if(al_eq(xa_air_v_op_tag(op), al_sym("var")), [&]() { return al_get(vren, xa_air_v_op_arg1(op)); }, [&]() { return nullptr; });
    return xa_air_r2u_ren_bargs(
      al_tail(ops),
      vren,
      al_cons(al_if(al_is_null(nv), [&]() { return op; }, [&]() { return al_list(al_sym("var"), nv); }), acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r2u_ren_bref(auto op, auto vren, auto lset_n, auto hname, auto nxt_h, auto sfx) {
  const auto bn = al_str(xa_air_v_op_arg1(op));
  const auto nbn = [&]() -> AlVal {
    if (al_equal(bn, hname)) {
      return nxt_h;
    } else if (al_has(lset_n, bn)) {
      return al_cat(bn, sfx);
    } else {
      return bn;
    }
  }();
  return al_list(
    al_sym("blk-ref"),
    nbn,
    xa_air_r2u_ren_bargs(xa_air_v_op_arg2(op), vren, nullptr)
  );
}

[[nodiscard]] AlVal xa_air_r2u_ren_ops(auto ops, auto vren, auto lset_n, auto hname, auto nxt_h, auto sfx, auto acc) {
  if (al_is_null(ops)) {
    return al_reverse(acc);
  } else {
    const auto op = al_head(ops);
    const auto tg = xa_air_v_op_tag(op);
    const auto nop = [&]() -> AlVal {
      if (al_eq(tg, al_sym("var"))) {
        const auto nv = al_get(vren, xa_air_v_op_arg1(op));
        if (al_is_null(nv)) {
          return op;
        } else {
          return al_list(al_sym("var"), nv);
        }
      } else if (al_eq(tg, al_sym("blk-ref"))) {
        return xa_air_r2u_ren_bref(op, vren, lset_n, hname, nxt_h, sfx);
      } else if (al_eq(tg, al_sym("sw-arm"))) {
        const auto br = al_nth(int64_t{2}, op);
        return al_list(
          al_sym("sw-arm"),
          al_nth(int64_t{1}, op),
          al_if(al_eq(xa_air_v_op_tag(br), al_sym("blk-ref")), [&]() { return xa_air_r2u_ren_bref(br, vren, lset_n, hname, nxt_h, sfx); }, [&]() { return br; })
        );
      } else {
        return op;
      }
    }();
    return xa_air_r2u_ren_ops(al_tail(ops), vren, lset_n, hname, nxt_h, sfx, al_cons(nop, acc));
  }
}

[[nodiscard]] AlVal xa_air_r2u_ren_dsts(auto ds, auto vren, auto acc) {
  if (al_is_null(ds)) {
    return al_reverse(acc);
  } else {
    const auto d = al_head(ds);
    const auto nm = xa_air_v_dst_name(d);
    const auto nv = al_get(vren, nm);
    return xa_air_r2u_ren_dsts(
      al_tail(ds),
      vren,
      al_cons(al_if(al_is_null(nv), [&]() { return d; }, [&]() { return al_cons(nv, al_tail(d)); }), acc)
    );
  }
}

[[nodiscard]] AlVal xa_air_r2u_ren_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto vren, auto lset_n, auto hname, auto nxt_h, auto sfx, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto ins = al_vec_ref(insts, i);
    return xa_air_r2u_ren_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      vren,
      lset_n,
      hname,
      nxt_h,
      sfx,
      al_cons(xa_air_mk_inst(
        xa_air_r2u_ren_dsts(xa_air_inst_dsts(ins), vren, nullptr),
        xa_air_inst_op(ins),
        xa_air_r2u_ren_ops(xa_air_inst_args(ins), vren, lset_n, hname, nxt_h, sfx, nullptr),
        xa_air_inst_facts(ins),
        xa_air_inst_src(ins),
        xa_air_inst_attrs(ins)
      ), acc)
    );
  }
}

[[nodiscard]] AlVal xa_air_r2u_strip_lh(auto at, auto acc) {
  if (al_is_null(at)) {
    return al_reverse(acc);
  } else {
    return xa_air_r2u_strip_lh(
      al_tail(at),
      al_if(al_equal(al_str(al_head(at)), "loop-header"), [&]() { return acc; }, [&]() { return al_cons(al_head(at), acc); })
    );
  }
}

[[nodiscard]] AlVal xa_air_r2u_build_vren(auto keys, auto sfx, auto m) {
  if (al_is_null(keys)) {
    return m;
  } else {
    return xa_air_r2u_build_vren(
      al_tail(keys),
      sfx,
      al_put(m, al_head(keys), al_cat(al_head(keys), sfx))
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r2u_pin_iv(std::vector<AlVal> insts, int64_t i, int64_t n, auto ivb_nm, int64_t vk, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto hit = (al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      al_equal(xa_air_v_dst_name(al_head(ds)), ivb_nm) &&
      al_equal(al_str(xa_air_inst_op(ins)), "l.val.bits"));
    const auto nins = [&]() -> AlVal {
      if (al_truthy(hit)) {
        return xa_air_mk_inst(
          ds,
          "l.add",
          al_list(al_list(al_sym("imm-i"), vk), al_list(al_sym("imm-i"), int64_t{0})),
          nullptr,
          xa_air_inst_src(ins),
          nullptr
        );
      } else {
        return ins;
      }
    }();
    return xa_air_r2u_pin_iv(insts, al_fx_add(i, int64_t{1}), n, ivb_nm, vk, al_cons(nins, acc));
  }
}

// local
[[nodiscard]] AlVal xa_air_r2u_clone_copy(auto lbids, int64_t hbid, auto blocks, auto hname, auto nxt_h, auto lset_n, auto sfx, auto vren, auto exit_on_true, auto ivb_nm, int64_t vk, auto pin_p, auto acc) {
  if (al_is_null(lbids)) {
    return al_reverse(acc);
  } else {
    const auto b = al_head(lbids);
    const auto blk = al_vec_ref(blocks, b);
    const auto bn = al_cat(al_str(xa_air_blk_name(blk)), sfx);
    const auto nps = xa_air_r2u_ren_dsts(xa_air_blk_params(blk), vren, nullptr);
    const auto nis0 = xa_air_r2u_ren_insts(
      xa_air_blk_insts(blk),
      int64_t{0},
      al_len(xa_air_blk_insts(blk)),
      vren,
      lset_n,
      hname,
      nxt_h,
      sfx,
      nullptr
    );
    const auto nis = al_if((al_truthy(pin_p) && (b == hbid) && (!al_is_null(ivb_nm))), [&]() { return xa_air_r2u_pin_iv(nis0, int64_t{0}, al_len(nis0), al_cat(ivb_nm, sfx), vk, nullptr); }, [&]() { return nis0; });
    const auto tm = xa_air_blk_term(blk);
    const auto ntm = [&]() -> AlVal {
      if (al_is_null(tm)) {
        return nullptr;
      } else if (b == hbid) {
        const auto tas = xa_air_r2u_ren_ops(xa_air_term_args(tm), vren, lset_n, hname, nxt_h, sfx, nullptr);
        return xa_air_mk_term(
          "jump",
          al_list(al_if(al_truthy(exit_on_true), [&]() { return al_nth(int64_t{2}, tas); }, [&]() { return al_nth(int64_t{1}, tas); })),
          xa_air_term_src(tm),
          nullptr
        );
      } else {
        return xa_air_mk_term(
          xa_air_term_op(tm),
          xa_air_r2u_ren_ops(xa_air_term_args(tm), vren, lset_n, hname, nxt_h, sfx, nullptr),
          xa_air_term_src(tm),
          xa_air_term_attrs(tm)
        );
      }
    }();
    const auto nat = al_if((b == hbid), [&]() { return xa_air_r2u_strip_lh(xa_air_blk_attrs(blk), nullptr); }, [&]() { return xa_air_blk_attrs(blk); });
    return xa_air_r2u_clone_copy(
      al_tail(lbids),
      hbid,
      blocks,
      hname,
      nxt_h,
      lset_n,
      sfx,
      vren,
      exit_on_true,
      ivb_nm,
      vk,
      pin_p,
      al_cons(xa_air_mk_blk(int64_t{-1}, bn, nps, nis, ntm, nat), acc)
    );
  }
}

[[nodiscard]] AlVal xa_air_r2u_clone_all(int64_t k, int64_t trip, auto lbids, int64_t hbid, auto blocks, auto hname, auto lset_n, auto defkeys, auto pfx, auto exit_on_true, auto ivb_nm, int64_t start, int64_t stp, auto pin_p, auto acc) {
  if (k >= trip) {
    return acc;
  } else {
    const auto sfx = al_cat(pfx, al_str(k));
    const auto nxt = al_cat(hname, al_cat(pfx, al_str(al_fx_add(k, int64_t{1}))));
    const auto vren = xa_air_r2u_build_vren(defkeys, sfx, AlMap{});
    const auto cl = xa_air_r2u_clone_copy(
      lbids,
      hbid,
      blocks,
      hname,
      nxt,
      lset_n,
      sfx,
      vren,
      exit_on_true,
      ivb_nm,
      (start + (k * stp)),
      pin_p,
      nullptr
    );
    return xa_air_r2u_clone_all(
      al_fx_add(k, int64_t{1}),
      trip,
      lbids,
      hbid,
      blocks,
      hname,
      lset_n,
      defkeys,
      pfx,
      exit_on_true,
      ivb_nm,
      start,
      stp,
      pin_p,
      xa_append_fast(acc, cl)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r2_no_frefs_p(auto ks, auto frefs) {
  if (al_is_null(ks)) {
    return true;
  } else if (al_has(frefs, al_head(ks))) {
    return nullptr;
  } else {
    return xa_air_r2_no_frefs_p(al_tail(ks), frefs);
  }
}

[[nodiscard]] AlVal xa_air_r2u_facts_clean_p(auto fn, auto blocks, auto defset) {
  return xa_air_r2_no_frefs_p(
    al_map_keys(defset),
    xa_air_uiv_fact_refs(
      fn,
      blocks,
      int64_t{0},
      al_len(blocks),
      xa_air_dbp_mark_pfacts(xa_air_fn_params(fn), AlMap{})
    )
  );
}

[[nodiscard]] AlVal xa_air_r2u_try_header(auto fn, auto blocks, int64_t hbid, auto preds_m, auto idom, auto inst_tgts, auto def_m, auto vt) {
  const auto nb = al_len(blocks);
  const auto hblk = al_vec_ref(blocks, hbid);
  const auto hname = al_str(xa_air_blk_name(hblk));
  const auto ps = al_get(preds_m, hbid);
  if ((!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(hblk), "loop-header")))) ||
    al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(hblk), "handler")) ||
    al_has(inst_tgts, hname) ||
    al_is_null(ps)) {
    return nullptr;
  } else {
    const auto pp = xa_air_r2u_part_preds(ps, hbid, idom, nb, nullptr, nullptr);
    const auto exts = al_head(pp);
    const auto lats = al_tail(pp);
    if (al_is_null(exts) || al_is_pair(al_tail(exts)) || al_is_null(lats)) {
      return nullptr;
    } else {
      const auto pre_bid = al_head(exts);
      const auto pblk = al_vec_ref(blocks, pre_bid);
      const auto ptm = xa_air_blk_term(pblk);
      const auto lset_raw = xa_air_r2u_bfs(lats, hbid, preds_m, idom, nb, al_put(AlMap{}, hbid, true));
      const auto htm = xa_air_blk_term(hblk);
      const auto htas = al_if(al_is_null(htm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(htm); });
      const auto blkidx = xa_air_fn_blkidx(fn);
      const auto hexit = [&]() -> AlVal {
        if ((!al_is_null(lset_raw)) &&
          (!al_is_null(htm)) &&
          al_equal(al_str(xa_air_term_op(htm)), "br") &&
          (xa_list_len(htas) >= int64_t{3}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, htas)), al_sym("blk-ref")) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, htas)), al_sym("blk-ref"))) {
          const auto tb = al_get(blkidx, xa_air_v_op_arg1(al_nth(int64_t{1}, htas)));
          const auto fb = al_get(blkidx, xa_air_v_op_arg1(al_nth(int64_t{2}, htas)));
          if ((!al_is_null(tb)) && (!(al_has(lset_raw, tb)))) {
            return tb;
          } else if ((!al_is_null(fb)) && (!(al_has(lset_raw, fb)))) {
            return fb;
          } else {
            return int64_t{-1};
          }
        } else {
          return int64_t{-1};
        }
      }();
      const auto lset0 = al_if(al_is_null(lset_raw), [&]() { return nullptr; }, [&]() { return xa_air_r2u_add_exits(blocks, int64_t{0}, nb, hbid, hexit, preds_m, idom, lset_raw); });
      const auto he_blk = al_if((hexit >= int64_t{0}), [&]() { return al_vec_ref(blocks, hexit); }, [&]() { return nullptr; });
      const auto he_ok = ((!al_is_null(he_blk)) &&
        al_equal(xa_list_len(al_get(preds_m, hexit)), int64_t{1}) &&
        (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(he_blk), "handler")))) &&
        (!(al_has(inst_tgts, al_str(xa_air_blk_name(he_blk))))) &&
        (al_is_null(lset0) || (!(al_truthy(xa_air_r2u_he_reenters_p(he_blk, lset0, blkidx))))));
      const auto esc_set = al_if(((!al_is_null(lset0)) && al_truthy(he_ok)), [&]() { return al_put(lset0, hexit, true); }, [&]() { return lset0; });
      if (al_is_null(lset0) ||
        al_is_null(ptm) ||
        (!(al_equal(al_str(xa_air_term_op(ptm)), "jump"))) ||
        (!al_is_null(xa_air_term_attrs(htm)))) {
        return nullptr;
      } else {
        const auto lbids = al_map_keys(lset0);
        const auto ck = xa_air_r2u_check_body(
          lbids,
          hbid,
          blocks,
          preds_m,
          lset0,
          inst_tgts,
          int64_t{0},
          int64_t{0},
          AlMap{}
        );
        if (al_is_null(ck)) {
          return nullptr;
        } else {
          const auto nins = al_nth(int64_t{0}, ck);
          const auto ninner = al_nth(int64_t{1}, ck);
          const auto defset = al_nth(int64_t{2}, ck);
          const auto he_clone = al_and(
            he_ok,
            [&]() -> AlVal {
              return (!(al_truthy(xa_air_r2u_no_esc(blocks, hexit, al_fx_add(hexit, int64_t{1}), AlMap{}, defset))));
            }
          );
          const auto esc_set1 = al_if(al_truthy(he_clone), [&]() { return esc_set; }, [&]() { return lset0; });
          const auto max_t = [&]() -> AlVal {
            if (ninner == int64_t{0}) {
              return int64_t{8};
            } else if (ninner <= int64_t{2}) {
              return int64_t{4};
            } else {
              return int64_t{0};
            }
          }();
          const auto sz_ok = al_and(
            (max_t > int64_t{0}),
            [&]() -> AlVal {
              return ((ninner == int64_t{0}) ? ((xa_list_len(lbids) <= int64_t{12}) && (nins <= int64_t{52})) : ((xa_list_len(lbids) <= int64_t{22}) && (nins <= int64_t{205})));
            }
          );
          if ((!al_truthy(sz_ok)) ||
            (!(al_truthy(xa_air_r2u_no_esc(blocks, int64_t{0}, nb, esc_set1, defset)))) ||
            (!(al_truthy(xa_air_r2u_facts_clean_p(fn, blocks, defset))))) {
            return nullptr;
          } else {
            return xa_air_r2u_match_iv(fn, blocks, hbid, pre_bid, lbids, lset0, defset, max_t, def_m, vt);
          }
        }
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r2u_lset_names(auto lbids, auto blocks, auto m) {
  if (al_is_null(lbids)) {
    return m;
  } else {
    return xa_air_r2u_lset_names(
      al_tail(lbids),
      blocks,
      al_put(m, al_str(xa_air_blk_name(al_vec_ref(blocks, al_head(lbids)))), true)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r2u_pick_base(auto vkeys, auto bkeys, auto vt, auto bi, int64_t k, int64_t trip) {
  const auto pfx = al_cat("_u", al_cat(al_str(k), "_"));
  if (al_truthy(xa_air_r2u_base_free_p(
    int64_t{0},
    al_fx_add(trip, int64_t{1}),
    pfx,
    vkeys,
    bkeys,
    vt,
    bi
  ))) {
    return pfx;
  } else {
    return xa_air_r2u_pick_base(vkeys, bkeys, vt, bi, al_fx_add(k, int64_t{1}), trip);
  }
}

// local
[[nodiscard]] AlVal xa_air_r2u_base_free_p(int64_t j, int64_t lim, auto pfx, auto vkeys, auto bkeys, auto vt, auto bi) {
  if (j >= lim) {
    return true;
  } else {
    const auto sfx = al_cat(pfx, al_str(j));
    if (al_truthy(xa_air_r2_sfx_free_p(vkeys, sfx, vt)) &&
      al_truthy(xa_air_r2_sfx_free_p(bkeys, sfx, bi))) {
      return xa_air_r2u_base_free_p(al_fx_add(j, int64_t{1}), lim, pfx, vkeys, bkeys, vt, bi);
    } else {
      return nullptr;
    }
  }
}

[[nodiscard]] AlVal xa_air_r2u_emit(auto fn, auto blocks, int64_t hbid, int64_t pre_bid, auto lbids, auto lset, auto defset, int64_t trip, int64_t pos, auto ic, int64_t stp, auto iv_bits, auto exit_on_true, int64_t hexit, auto vt) {
  const auto nb = al_len(blocks);
  const auto bi = xa_air_fn_blkidx(fn);
  const auto hblk = al_vec_ref(blocks, hbid);
  const auto hname = al_str(xa_air_blk_name(hblk));
  const auto pblk = al_vec_ref(blocks, pre_bid);
  const auto ptm = xa_air_blk_term(pblk);
  const auto lset_n = xa_air_r2u_lset_names(lbids, blocks, AlMap{});
  const auto he_blk = al_if(((hexit >= int64_t{0}) && (!(al_has(lset, hexit)))), [&]() { return al_vec_ref(blocks, hexit); }, [&]() { return nullptr; });
  const auto he_clone_p = ((!al_is_null(he_blk)) &&
    (!(al_truthy(xa_air_r2u_no_esc(blocks, hexit, al_fx_add(hexit, int64_t{1}), AlMap{}, defset)))));
  const auto defkeys = al_map_keys(defset);
  const auto pfx = xa_air_r2u_pick_base(defkeys, al_map_keys(lset_n), vt, bi, hbid, trip);
  const auto tsfx = al_cat(pfx, al_str(trip));
  const auto h0_nm = al_cat(hname, al_cat(pfx, "0"));
  const auto ht_nm = al_cat(hname, tsfx);
  const auto pin_p = (!al_is_null(al_head(ic)));
  const auto clones = xa_air_r2u_clone_all(
    int64_t{0},
    trip,
    lbids,
    hbid,
    blocks,
    hname,
    lset_n,
    defkeys,
    pfx,
    exit_on_true,
    iv_bits,
    al_tail(ic),
    stp,
    pin_p,
    nullptr
  );
  const auto vren_t = xa_air_r2u_build_vren(defkeys, tsfx, AlMap{});
  const auto ht_tas = xa_air_r2u_ren_ops(
    xa_air_term_args(xa_air_blk_term(hblk)),
    vren_t,
    lset_n,
    hname,
    ht_nm,
    tsfx,
    nullptr
  );
  const auto ht_ntm = xa_air_mk_term(
    "jump",
    al_list(al_if(al_truthy(exit_on_true), [&]() { return al_nth(int64_t{1}, ht_tas); }, [&]() { return al_nth(int64_t{2}, ht_tas); })),
    xa_air_term_src(xa_air_blk_term(hblk)),
    nullptr
  );
  const auto ht_blk = xa_air_mk_blk(
    int64_t{-1},
    ht_nm,
    xa_air_r2u_ren_dsts(xa_air_blk_params(hblk), vren_t, nullptr),
    xa_air_r2u_ren_insts(
      xa_air_blk_insts(hblk),
      int64_t{0},
      al_len(xa_air_blk_insts(hblk)),
      vren_t,
      lset_n,
      hname,
      ht_nm,
      tsfx,
      nullptr
    ),
    ht_ntm,
    xa_air_r2u_strip_lh(xa_air_blk_attrs(hblk), nullptr)
  );
  const auto he_cl = [&]() -> AlVal {
    if (!al_truthy(he_clone_p)) {
      return nullptr;
    } else {
      const auto he_is = xa_air_r2u_ren_he_insts(
        xa_air_blk_insts(he_blk),
        int64_t{0},
        al_len(xa_air_blk_insts(he_blk)),
        vren_t,
        nullptr
      );
      const auto he_tm = xa_air_blk_term(he_blk);
      const auto he_ntm = [&]() -> AlVal {
        if (al_is_null(he_tm)) {
          return nullptr;
        } else {
          return xa_air_mk_term(
            xa_air_term_op(he_tm),
            xa_air_r2u_ren_ops(xa_air_term_args(he_tm), vren_t, AlMap{}, "", "", "", nullptr),
            xa_air_term_src(he_tm),
            xa_air_term_attrs(he_tm)
          );
        }
      }();
      return al_list(
        xa_air_mk_blk(
          int64_t{-1},
          xa_air_blk_name(he_blk),
          xa_air_blk_params(he_blk),
          he_is,
          he_ntm,
          xa_air_blk_attrs(he_blk)
        )
      );
    }
  }();
  const auto need_hc = al_eq(al_head(ic), al_sym("range"));
  const auto hc_nm = al_if(al_truthy(need_hc), [&]() { return xa_air_opt_loop_fresh_blk("_r2u_c", "", hbid, vt, AlMap{}); }, [&]() { return nullptr; });
  const auto pinsts = [&]() -> AlVal {
    if (al_truthy(need_hc)) {
      const auto kv = al_shr(al_tail(ic), int64_t{3});
      return xa_air_list_to_vec(
        xa_append_fast(
          al_reverse(xa_air_opt_gvn_prefix(
            xa_air_blk_insts(pblk),
            int64_t{0},
            al_len(xa_air_blk_insts(pblk)),
            nullptr
          )),
          al_list(
            xa_air_mk_inst(
              al_list(al_list(hc_nm, "val")),
              "h.const",
              al_list(al_list(al_sym("imm-i"), kv)),
              al_list("fix", al_list("range", kv, kv)),
              nullptr,
              nullptr
            )
          )
        )
      );
    } else {
      return xa_air_blk_insts(pblk);
    }
  }();
  const auto p_bref = al_head(xa_air_term_args(ptm));
  const auto p_args = [&]() -> AlVal {
    if (al_truthy(need_hc)) {
      return xa_air_uiv_set_nth(
        al_nth(int64_t{2}, p_bref),
        pos,
        al_list(al_sym("var"), hc_nm),
        nullptr
      );
    } else {
      return al_nth(int64_t{2}, p_bref);
    }
  }();
  const auto npblk = xa_air_mk_blk(
    pre_bid,
    xa_air_blk_name(pblk),
    xa_air_blk_params(pblk),
    pinsts,
    xa_air_mk_term(
      "jump",
      al_list(al_list(al_sym("blk-ref"), h0_nm, p_args)),
      xa_air_term_src(ptm),
      xa_air_term_attrs(ptm)
    ),
    xa_air_blk_attrs(pblk)
  );
  const auto drop_m = al_if(al_truthy(he_clone_p), [&]() { return al_put(lset, hexit, true); }, [&]() { return lset; });
  const auto blks1 = xa_air_r2u_keep_blks(
    al_narrow<std::vector<AlVal>>(blocks),
    int64_t{0},
    nb,
    pre_bid,
    npblk,
    drop_m,
    nullptr
  );
  const auto blks2 = xa_air_opt_l_append_blks(
    blks1,
    int64_t{0},
    al_len(blks1),
    xa_append_fast(clones, al_cons(ht_blk, he_cl)),
    nullptr
  );
  return xa_air_opt_l_fn_core(xa_air_opt_l_alg_fold_fn(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, blks2))));
}

// local
[[nodiscard]] AlVal xa_air_r2u_keep_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, int64_t pre_bid, auto npblk, auto drop_m, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    if (b == pre_bid) {
      return xa_air_r2u_keep_blks(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        pre_bid,
        npblk,
        drop_m,
        al_cons(npblk, acc)
      );
    } else if (al_has(drop_m, b)) {
      return xa_air_r2u_keep_blks(blocks, al_fx_add(b, int64_t{1}), nb, pre_bid, npblk, drop_m, acc);
    } else {
      return xa_air_r2u_keep_blks(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        pre_bid,
        npblk,
        drop_m,
        al_cons(al_vec_ref(blocks, b), acc)
      );
    }
  }
}

/// Constant-offset `v.load`/`v.store` & `l.load`/`l.store` forwarding + self-store DSE.
/// Caps store->load forwarding distance at `<= 160` insts on large blocks (`> 64` insts) to avoid extending live ranges across hundreds of FP ops and causing XMM stack spills.
// local
[[nodiscard]] AlVal xa_air_r2m_fwd_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto vt, auto ents, auto sub_m, auto acc, auto chg) {
  if (i >= n) {
    return al_list(
      al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return insts; }),
      sub_m,
      chg
    );
  } else {
    const auto ins0 = al_vec_ref(insts, i);
    const auto ins = [&]() -> AlVal {
      if (al_len(sub_m) == int64_t{0}) {
        return ins0;
      } else {
        return xa_air_mk_inst(
          xa_air_inst_dsts(ins0),
          xa_air_inst_op(ins0),
          xa_air_opt_subst_ops(xa_air_inst_args(ins0), sub_m, nullptr),
          xa_air_inst_facts(ins0),
          xa_air_inst_src(ins0),
          xa_air_inst_attrs(ins0)
        );
      }
    }();
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto ds = xa_air_inst_dsts(ins);
    if ((al_equal(op, "l.load") || al_equal(op, "v.load")) &&
      (xa_list_len(as) == int64_t{3}) &&
      al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      al_is_null(xa_air_inst_attrs(ins)) &&
      al_is_null(xa_air_inst_facts(ins)) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{2}, as)))) &&
      (xa_air_v_op_arg1(al_nth(int64_t{2}, as)) >= int64_t{0})) {
      const auto ty0 = xa_air_v_op_arg1(al_nth(int64_t{0}, as));
      const auto tk = xa_air_r2m_ty_key(ty0);
      const auto sz = xa_air_r2m_ty_sz(ty0);
      const auto base = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
      const auto d = xa_air_v_op_arg1(al_nth(int64_t{2}, as));
      const auto hit = al_if((sz > int64_t{0}), [&]() { return xa_air_r2m_find(ents, base, tk, d); }, [&]() { return nullptr; });
      const auto dist_ok = al_and(
        (!al_is_null(hit)),
        [&]() -> AlVal {
          return al_or(
            (n <= int64_t{64}),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                const auto hp = al_nth(int64_t{6}, hit);
                return (al_is_int(hp) && (al_fx_sub(i, hp) <= int64_t{160}));
              }();
            }
          );
        }
      );
      const auto hit_ok = al_and(
        dist_ok,
        [&]() -> AlVal {
          return al_or(
            al_eq(al_nth(int64_t{5}, hit), al_sym("ld")),
            [&]() -> AlVal {
              return al_and(
                ((sz == int64_t{8}) || (sz == int64_t{16})),
                [&]() -> AlVal {
                  return xa_air_type_eq_p(
                    xa_air_v_op_type(al_nth(int64_t{4}, hit), vt),
                    xa_air_v_dst_type(al_head(ds))
                  );
                }
              );
            }
          );
        }
      );
      if (al_truthy(hit_ok)) {
        return xa_air_r2m_fwd_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          vt,
          ents,
          al_put(sub_m, xa_air_v_dst_name(al_head(ds)), al_nth(int64_t{4}, hit)),
          acc,
          true
        );
      } else {
        const auto e1 = [&]() -> AlVal {
          if ((n <= int64_t{40}) && (sz > int64_t{0})) {
            return al_cons(al_list(
              base,
              tk,
              d,
              sz,
              al_list(al_sym("var"), xa_air_v_dst_name(al_head(ds))),
              al_sym("ld"),
              i
            ), ents);
          } else {
            return ents;
          }
        }();
        return xa_air_r2m_fwd_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          vt,
          e1,
          sub_m,
          al_cons(ins, acc),
          chg
        );
      }
    } else if ((al_equal(op, "l.store") || al_equal(op, "v.store")) &&
      (xa_list_len(as) == int64_t{4}) &&
      al_is_null(xa_air_inst_attrs(ins)) &&
      al_is_null(xa_air_inst_facts(ins)) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{2}, as)))) &&
      (xa_air_v_op_arg1(al_nth(int64_t{2}, as)) >= int64_t{0})) {
      const auto ty0 = xa_air_v_op_arg1(al_nth(int64_t{0}, as));
      const auto tk = xa_air_r2m_ty_key(ty0);
      const auto sz = xa_air_r2m_ty_sz(ty0);
      const auto base = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
      const auto d = xa_air_v_op_arg1(al_nth(int64_t{2}, as));
      const auto val = al_nth(int64_t{3}, as);
      const auto cur = al_if((sz > int64_t{0}), [&]() { return xa_air_r2m_find(ents, base, tk, d); }, [&]() { return nullptr; });
      if (sz <= int64_t{0}) {
        return xa_air_r2m_fwd_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          vt,
          nullptr,
          sub_m,
          al_cons(ins, acc),
          chg
        );
      } else if ((!al_is_null(cur)) &&
        al_eq(al_nth(int64_t{5}, cur), al_sym("st")) &&
        al_equal(al_nth(int64_t{4}, cur), val)) {
        return xa_air_r2m_fwd_insts(insts, al_fx_add(i, int64_t{1}), n, vt, ents, sub_m, acc, true);
      } else {
        const auto e1 = al_if(al_eq(xa_air_v_op_tag(val), al_sym("var")), [&]() { return al_cons(al_list(base, tk, d, sz, val, al_sym("st"), i), xa_air_r2m_kill(ents, base, d, sz, nullptr)); }, [&]() { return xa_air_r2m_kill(ents, base, d, sz, nullptr); });
        return xa_air_r2m_fwd_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          vt,
          e1,
          sub_m,
          al_cons(ins, acc),
          chg
        );
      }
    } else if (al_equal(op, "l.loadx") ||
      al_equal(op, "l.val.bits") ||
      al_equal(op, "l.fix.word") ||
      al_equal(op, "l.bitcast") ||
      al_equal(op, "l.fadd") ||
      al_equal(op, "l.fsub") ||
      al_equal(op, "l.fmul") ||
      al_equal(op, "l.fdiv") ||
      al_equal(op, "l.fsqrt") ||
      al_equal(op, "l.ffloor") ||
      al_equal(op, "l.fceil") ||
      al_equal(op, "l.ftrunc") ||
      al_equal(op, "v.add") ||
      al_equal(op, "v.sub") ||
      al_equal(op, "v.mul") ||
      al_equal(op, "v.div") ||
      al_equal(op, "v.sqrt") ||
      al_equal(op, "v.broadcast") ||
      al_equal(op, "v.pack") ||
      al_equal(op, "v.packh") ||
      al_equal(op, "v.extract") ||
      al_equal(op, "l.add") ||
      al_equal(op, "l.sub") ||
      al_equal(op, "l.mul") ||
      al_equal(op, "l.sar") ||
      al_equal(op, "l.shl") ||
      al_equal(op, "l.sext") ||
      al_equal(op, "l.zext") ||
      al_equal(op, "l.trunc") ||
      al_equal(op, "l.and") ||
      al_equal(op, "l.or") ||
      al_equal(op, "l.xor") ||
      al_equal(op, "l.eq") ||
      al_equal(op, "l.ne") ||
      al_equal(op, "l.lt") ||
      al_equal(op, "l.le") ||
      al_equal(op, "l.gt") ||
      al_equal(op, "l.ge") ||
      al_equal(op, "l.ult") ||
      al_equal(op, "l.ule") ||
      al_equal(op, "l.select") ||
      al_equal(op, "h.const")) {
      return xa_air_r2m_fwd_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        vt,
        ents,
        sub_m,
        al_cons(ins, acc),
        chg
      );
    } else {
      return xa_air_r2m_fwd_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        vt,
        nullptr,
        sub_m,
        al_cons(ins, acc),
        chg
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r2m_dse_insts(std::vector<AlVal> insts, int64_t i, auto live_st, auto acc, auto chg) {
  if (i < int64_t{0}) {
    return al_cons(al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(acc); }, [&]() { return insts; }), chg);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    if ((al_equal(op, "l.store") || al_equal(op, "v.store")) &&
      (xa_list_len(as) == int64_t{4}) &&
      al_is_null(xa_air_inst_attrs(ins)) &&
      al_is_null(xa_air_inst_facts(ins)) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{2}, as)))) &&
      (xa_air_v_op_arg1(al_nth(int64_t{2}, as)) >= int64_t{0})) {
      const auto ty0 = xa_air_v_op_arg1(al_nth(int64_t{0}, as));
      const auto tk = xa_air_r2m_ty_key(ty0);
      const auto sz = xa_air_r2m_ty_sz(ty0);
      const auto base = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
      const auto d = xa_air_v_op_arg1(al_nth(int64_t{2}, as));
      if (sz <= int64_t{0}) {
        return xa_air_r2m_dse_insts(insts, al_fx_sub(i, int64_t{1}), nullptr, al_cons(ins, acc), chg);
      } else if (!(al_is_null(xa_air_r2m_find(live_st, base, tk, d)))) {
        return xa_air_r2m_dse_insts(insts, al_fx_sub(i, int64_t{1}), live_st, acc, true);
      } else {
        return xa_air_r2m_dse_insts(
          insts,
          al_fx_sub(i, int64_t{1}),
          al_cons(al_list(base, tk, d, sz, true), xa_air_r2m_kill(live_st, base, d, sz, nullptr)),
          al_cons(ins, acc),
          chg
        );
      }
    } else if ((al_equal(op, "l.load") || al_equal(op, "v.load")) &&
      (xa_list_len(as) == int64_t{3}) &&
      al_is_null(xa_air_inst_attrs(ins)) &&
      al_is_null(xa_air_inst_facts(ins)) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("imm-i")) &&
      al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{2}, as))))) {
      const auto sz = xa_air_r2m_ty_sz(xa_air_v_op_arg1(al_nth(int64_t{0}, as)));
      const auto base = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
      const auto d = xa_air_v_op_arg1(al_nth(int64_t{2}, as));
      return xa_air_r2m_dse_insts(
        insts,
        al_fx_sub(i, int64_t{1}),
        al_if((sz > int64_t{0}), [&]() { return xa_air_r2m_kill(live_st, base, d, sz, nullptr); }, [&]() { return nullptr; }),
        al_cons(ins, acc),
        chg
      );
    } else if (al_equal(op, "l.val.bits") ||
      al_equal(op, "l.fix.word") ||
      al_equal(op, "l.bitcast") ||
      al_equal(op, "l.fadd") ||
      al_equal(op, "l.fsub") ||
      al_equal(op, "l.fmul") ||
      al_equal(op, "l.fdiv") ||
      al_equal(op, "l.fsqrt") ||
      al_equal(op, "l.ffloor") ||
      al_equal(op, "l.fceil") ||
      al_equal(op, "l.ftrunc") ||
      al_equal(op, "v.add") ||
      al_equal(op, "v.sub") ||
      al_equal(op, "v.mul") ||
      al_equal(op, "v.div") ||
      al_equal(op, "v.sqrt") ||
      al_equal(op, "v.broadcast") ||
      al_equal(op, "v.pack") ||
      al_equal(op, "v.packh") ||
      al_equal(op, "v.extract") ||
      al_equal(op, "l.add") ||
      al_equal(op, "l.sub") ||
      al_equal(op, "l.mul") ||
      al_equal(op, "l.sar") ||
      al_equal(op, "l.shl") ||
      al_equal(op, "l.sext") ||
      al_equal(op, "l.zext") ||
      al_equal(op, "l.trunc") ||
      al_equal(op, "l.and") ||
      al_equal(op, "l.or") ||
      al_equal(op, "l.xor") ||
      al_equal(op, "l.eq") ||
      al_equal(op, "l.ne") ||
      al_equal(op, "l.lt") ||
      al_equal(op, "l.le") ||
      al_equal(op, "l.gt") ||
      al_equal(op, "l.ge") ||
      al_equal(op, "l.ult") ||
      al_equal(op, "l.ule") ||
      al_equal(op, "l.select") ||
      al_equal(op, "h.const")) {
      return xa_air_r2m_dse_insts(insts, al_fx_sub(i, int64_t{1}), live_st, al_cons(ins, acc), chg);
    } else {
      return xa_air_r2m_dse_insts(insts, al_fx_sub(i, int64_t{1}), nullptr, al_cons(ins, acc), chg);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r2m_blks(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto vt, auto sub_m, auto acc, auto chg) {
  if (b >= nb) {
    return al_list(xa_air_list_to_vec(al_reverse(acc)), sub_m, chg);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto fr = xa_air_r2m_fwd_insts(iv, int64_t{0}, al_len(iv), vt, nullptr, AlMap{}, nullptr, nullptr);
    const auto dr = xa_air_r2m_dse_insts(
      al_nth(int64_t{0}, fr),
      al_fx_sub(al_len(al_nth(int64_t{0}, fr)), int64_t{1}),
      nullptr,
      nullptr,
      nullptr
    );
    const auto bchg = al_or(al_nth(int64_t{2}, fr), [&]() -> AlVal { return al_tail(dr); });
    const auto nblk = [&]() -> AlVal {
      if (al_truthy(bchg)) {
        return xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          al_head(dr),
          xa_air_blk_term(blk),
          xa_air_blk_attrs(blk)
        );
      } else {
        return blk;
      }
    }();
    const auto sm1 = al_if((al_len(al_nth(int64_t{1}, fr)) == int64_t{0}), [&]() { return sub_m; }, [&]() { return xa_air_r2m_merge_map(al_map_keys(al_nth(int64_t{1}, fr)), al_nth(int64_t{1}, fr), sub_m); });
    return xa_air_r2m_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      vt,
      sm1,
      al_cons(nblk, acc),
      al_or(chg, [&]() -> AlVal { return bchg; })
    );
  }
}

[[nodiscard]] AlVal xa_air_r2m_merge_map(auto ks, auto src, auto dst) {
  if (al_is_null(ks)) {
    return dst;
  } else {
    return xa_air_r2m_merge_map(
      al_tail(ks),
      src,
      al_put(dst, al_head(ks), al_get(src, al_head(ks)))
    );
  }
}

[[nodiscard]] AlVal xa_air_opt_r2_memfwd_fn(auto fn) {
  if (!al_truthy(xa_air_opt_loop_enabled_p(fn))) {
    return fn;
  } else {
    const auto blocks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blocks);
    const auto vt = xa_air_fn_valtbl(fn);
    const auto r = xa_air_r2m_blks(blocks, int64_t{0}, nb, vt, AlMap{}, nullptr, nullptr);
    if (!(al_truthy(al_nth(int64_t{2}, r)))) {
      return fn;
    } else {
      const auto blks1 = al_nth(int64_t{0}, r);
      const auto sm0 = al_nth(int64_t{1}, r);
      const auto n0 = al_len(sm0);
      const auto sm = al_if((n0 == int64_t{0}), [&]() { return sm0; }, [&]() { return xa_air_r2m_flatten(al_map_keys(sm0), sm0, al_fx_add(n0, int64_t{2}), AlMap{}); });
      if (al_is_null(sm) ||
        ((al_len(sm) > int64_t{0}) && (!(al_truthy(xa_air_r2u_facts_clean_p(fn, blocks, sm)))))) {
        return fn;
      } else {
        const auto blks2 = al_if((al_len(sm) == int64_t{0}), [&]() { return blks1; }, [&]() { return xa_air_opt_apply_subst_blks(blks1, int64_t{0}, nb, sm, nullptr); });
        return xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, blks2));
      }
    }
  }
}

[[nodiscard]] AlVal xa_air_r2j_bind_params(auto ps, auto args, auto sm) {
  if (al_is_null(ps) || al_is_null(args)) {
    return sm;
  } else {
    return xa_air_r2j_bind_params(
      al_tail(ps),
      al_tail(args),
      al_put(sm, xa_air_v_param_name(al_head(ps)), al_head(args))
    );
  }
}

/// Preserve `handler`, `loop-header`, `lv-avx2`, `lv-wdisp`, `pwf-cold`, `cold` (unless `cur-cold`), and `lv-wfh`
/// whenever the function has any `lv-wdisp` ACR-revocable dispatch block; allow benign unrolled metadata attrs.
// local
[[nodiscard]] AlVal xa_air_r2j_attrs_ok_p(auto tat, auto cur_cold, auto has_wdisp) {
  if (al_is_null(tat)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto s = al_str(al_if(al_is_pair(al_head(tat)), [&]() { return al_head(al_head(tat)); }, [&]() { return al_head(tat); }));
    return al_or(
      al_equal(s, "r3wg-done"),
      [&]() -> AlVal {
        return al_or(
          al_equal(s, "lv-bce-fh"),
          [&]() -> AlVal {
            return al_or(
              al_and(cur_cold, [&]() -> AlVal { return al_equal(s, "cold"); }),
              [&]() -> AlVal {
                return ((!al_truthy(has_wdisp)) && al_equal(s, "lv-wfh"));
              }
            );
          }
        );
      }
    );
  }())) {
    return xa_air_r2j_attrs_ok_p(al_tail(tat), cur_cold, has_wdisp);
  } else {
    return nullptr;
  }
}

// local
[[nodiscard]] AlVal xa_air_r2j_has_wdisp_p(std::vector<AlVal> blocks, int64_t b, int64_t nb) {
  if (b >= nb) {
    return nullptr;
  } else if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "lv-wdisp"))) {
    return true;
  } else {
    return xa_air_r2j_has_wdisp_p(blocks, al_fx_add(b, int64_t{1}), nb);
  }
}

/// Find a single-pred jump target `tid` safe to merge into `b`, preserving target block attributes (`lv-avx2`, `cold`, etc.).
// local
[[nodiscard]] AlVal xa_air_r2j_find(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto blkidx, auto pred_cnt, auto inst_tgts, auto frefs, int64_t max_bi, auto has_wdisp) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto tm = xa_air_blk_term(blk);
    if (al_is_null(tm) ||
      (!(al_equal(al_str(xa_air_term_op(tm)), "jump"))) ||
      (!al_is_null(xa_air_term_attrs(tm)))) {
      return xa_air_r2j_find(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        blkidx,
        pred_cnt,
        inst_tgts,
        frefs,
        max_bi,
        has_wdisp
      );
    } else {
      const auto tas = xa_air_term_args(tm);
      const auto bref = [&]() -> AlVal {
        if (al_is_pair(tas) &&
          al_is_null(al_tail(tas)) &&
          al_eq(xa_air_v_op_tag(al_head(tas)), al_sym("blk-ref"))) {
          return al_head(tas);
        } else {
          return nullptr;
        }
      }();
      const auto tnm = al_if(al_is_null(bref), [&]() { return nullptr; }, [&]() { return al_str(xa_air_v_op_arg1(bref)); });
      const auto tid = al_if(al_is_null(tnm), [&]() { return nullptr; }, [&]() { return al_get(blkidx, tnm); });
      if (al_is_null(tid) ||
        (tid == int64_t{0}) ||
        (tid == b) ||
        (!(al_equal(al_get(pred_cnt, tid), int64_t{1}))) ||
        al_has(inst_tgts, tnm)) {
        return xa_air_r2j_find(
          blocks,
          al_fx_add(b, int64_t{1}),
          nb,
          blkidx,
          pred_cnt,
          inst_tgts,
          frefs,
          max_bi,
          has_wdisp
        );
      } else {
        const auto tblk = al_vec_ref(blocks, tid);
        const auto tat = xa_air_blk_attrs(tblk);
        const auto tps = xa_air_blk_params(tblk);
        if ((!(al_truthy(xa_air_r2j_attrs_ok_p(
            tat,
            xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold"),
            has_wdisp
          )))) ||
          al_truthy(xa_air_opt_l_sc_starts_pinned_p(xa_air_blk_insts(tblk))) ||
          ((max_bi >= int64_t{0}) && (al_len(xa_air_blk_insts(tblk)) > max_bi)) ||
          (!(xa_list_len(tps) == xa_list_len(al_nth(int64_t{2}, bref)))) ||
          (!(al_truthy(xa_air_r2_no_frefs_p(al_map_keys(xa_air_opt_loop_dset(tps, AlMap{})), frefs))))) {
          return xa_air_r2j_find(
            blocks,
            al_fx_add(b, int64_t{1}),
            nb,
            blkidx,
            pred_cnt,
            inst_tgts,
            frefs,
            max_bi,
            has_wdisp
          );
        } else {
          return al_list(b, tid, al_nth(int64_t{2}, bref));
        }
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r2j_apply(auto fn, std::vector<AlVal> blocks, int64_t nb, auto hit) {
  const auto aid = al_nth(int64_t{0}, hit);
  const auto bid = al_nth(int64_t{1}, hit);
  const auto eargs = al_nth(int64_t{2}, hit);
  const auto ablk = al_vec_ref(blocks, aid);
  const auto bblk = al_vec_ref(blocks, bid);
  const auto sm = xa_air_r2j_bind_params(xa_air_blk_params(bblk), eargs, AlMap{});
  const auto ai = xa_air_blk_insts(ablk);
  const auto bi = xa_air_blk_insts(bblk);
  const auto comb = xa_air_list_to_vec(
    xa_append_fast(
      al_reverse(xa_air_opt_gvn_prefix(ai, int64_t{0}, al_len(ai), nullptr)),
      al_reverse(xa_air_opt_gvn_prefix(bi, int64_t{0}, al_len(bi), nullptr))
    )
  );
  const auto nablk = xa_air_mk_blk(
    aid,
    xa_air_blk_name(ablk),
    xa_air_blk_params(ablk),
    comb,
    xa_air_blk_term(bblk),
    xa_air_blk_attrs(ablk)
  );
  const auto blks1 = xa_air_r2u_keep_blks(
    blocks,
    int64_t{0},
    nb,
    aid,
    nablk,
    al_put(AlMap{}, bid, true),
    nullptr
  );
  const auto blks2 = al_if((al_len(sm) == int64_t{0}), [&]() { return blks1; }, [&]() { return xa_air_opt_apply_subst_blks(blks1, int64_t{0}, al_len(blks1), sm, nullptr); });
  return xa_air_opt_rebuild_fn(fn, blks2);
}

[[nodiscard]] AlVal xa_air_r2j_loop_ex(auto fn, int64_t rem, int64_t max_bi) {
  if (rem <= int64_t{0}) {
    return fn;
  } else {
    const auto blocks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blocks);
    if (nb < int64_t{2}) {
      return fn;
    } else {
      const auto blkidx = xa_air_fn_blkidx(fn);
      const auto pred_cnt = xa_air_opt_l_dp_pred_counts(blocks, int64_t{0}, nb, blkidx, AlMap{});
      const auto inst_tgts = xa_air_dbp_inst_tgts_blks(blocks, int64_t{0}, nb, AlMap{});
      const auto frefs = xa_air_uiv_fact_refs(
        fn,
        blocks,
        int64_t{0},
        nb,
        xa_air_dbp_mark_pfacts(xa_air_fn_params(fn), AlMap{})
      );
      const auto has_wdisp = xa_air_r2j_has_wdisp_p(blocks, int64_t{0}, nb);
      const auto hit = xa_air_r2j_find(
        blocks,
        int64_t{0},
        nb,
        blkidx,
        pred_cnt,
        inst_tgts,
        frefs,
        max_bi,
        has_wdisp
      );
      if (al_is_null(hit)) {
        return fn;
      } else {
        return xa_air_r2j_loop_ex(
          xa_air_r2j_apply(fn, blocks, nb, hit),
          al_fx_sub(rem, int64_t{1}),
          max_bi
        );
      }
    }
  }
}

[[nodiscard]] AlVal xa_air_r2j_loop(auto fn, int64_t rem) {
  return xa_air_r2j_loop_ex(fn, rem, int64_t{-1});
}

/// Recognize a self-recursive call/alloc-free leaf base case at entry (stores allowed; cloned faithfully):
///   entry -> [optional cold-trap-guarded fallthrough b1] -> br (l.eq (l.val.bits p_k) (i C)) base_blk rec_blk
/// where `base_blk` is call/alloc-free (<= 6 insts) ending in `(ret rv)`.
// local
[[nodiscard]] AlVal xa_air_r2rl_pure_insts_p(std::vector<AlVal> insts, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else {
    const auto op = al_str(xa_air_inst_op(al_vec_ref(insts, i)));
    if (al_truthy(xa_air_v_any_call_op_p(op)) ||
      al_equal(op, "h.refine") ||
      al_equal(op, "l.alloc") ||
      al_equal(op, "l.alloc.clo") ||
      al_equal(op, "h.arena.enter") ||
      al_equal(op, "h.arena.exit") ||
      al_equal(op, "h.catch.enter") ||
      al_equal(op, "h.catch.exit")) {
      return nullptr;
    } else {
      return xa_air_r2rl_pure_insts_p(insts, al_fx_add(i, int64_t{1}), n);
    }
  }
}

[[nodiscard]] AlVal xa_air_r2rl_cold_trap_p(auto blk) {
  const auto tm = xa_air_blk_term(blk);
  return ((!al_is_null(tm)) &&
    (al_equal(al_str(xa_air_term_op(tm)), "trap") ||
      al_equal(al_str(xa_air_term_op(tm)), "unreachable")) &&
    (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")))));
}

// local
[[nodiscard]] AlVal xa_air_r2rl_blk_plain_p(auto blk, auto inst_tgts) {
  const auto at = xa_air_blk_attrs(blk);
  return ((!(al_truthy(xa_air_v_has_attr_p(at, "handler")))) &&
    (!(al_truthy(xa_air_v_has_attr_p(at, "loop-header")))) &&
    (!(al_has(inst_tgts, al_str(xa_air_blk_name(blk))))));
}

// local
[[nodiscard]] AlVal xa_air_r2rl_match_base(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  const auto blkidx = xa_air_fn_blkidx(fn);
  if ((nb < int64_t{4}) ||
    (!(xa_list_len(xa_air_fn_rets(fn)) == int64_t{1})) ||
    al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "opt-size")) ||
    al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "wproof-body"))) {
    return nullptr;
  } else {
    const auto inst_tgts = xa_air_dbp_inst_tgts_blks(blocks, int64_t{0}, nb, AlMap{});
    const auto b0 = al_at_c<0>(blocks);
    const auto tm0 = xa_air_blk_term(b0);
    const auto i0 = xa_air_blk_insts(b0);
    if (al_is_null(tm0) ||
      (!(al_equal(al_str(xa_air_term_op(tm0)), "br"))) ||
      (!al_is_null(xa_air_term_attrs(tm0))) ||
      (!(al_truthy(xa_air_r2rl_blk_plain_p(b0, inst_tgts)))) ||
      (!(al_truthy(xa_air_r2rl_pure_insts_p(i0, int64_t{0}, al_len(i0))))) ||
      (al_len(i0) > int64_t{8})) {
      return nullptr;
    } else {
      const auto tas0 = xa_air_term_args(tm0);
      const auto t0 = [&]() -> AlVal {
        if ((xa_list_len(tas0) >= int64_t{3}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas0)), al_sym("blk-ref"))) {
          return al_get(blkidx, xa_air_v_op_arg1(al_nth(int64_t{1}, tas0)));
        } else {
          return nullptr;
        }
      }();
      const auto f0 = [&]() -> AlVal {
        if ((xa_list_len(tas0) >= int64_t{3}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, tas0)), al_sym("blk-ref"))) {
          return al_get(blkidx, xa_air_v_op_arg1(al_nth(int64_t{2}, tas0)));
        } else {
          return nullptr;
        }
      }();
      const auto step1 = [&]() -> AlVal {
        if ((!al_is_null(t0)) &&
          (!al_is_null(f0)) &&
          al_truthy(xa_air_r2rl_cold_trap_p(al_vec_ref(blocks, f0))) &&
          al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, tas0))) &&
          al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, tas0)))) {
          return al_list(t0, f0, true);
        } else if ((!al_is_null(t0)) &&
          (!al_is_null(f0)) &&
          al_truthy(xa_air_r2rl_cold_trap_p(al_vec_ref(blocks, t0))) &&
          al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, tas0))) &&
          al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, tas0)))) {
          return al_list(f0, t0, nullptr);
        } else {
          return nullptr;
        }
      }();
      const auto chk_bid = al_if(al_is_null(step1), [&]() { return int64_t{0}; }, [&]() { return al_nth(int64_t{0}, step1); });
      const auto trap_bid = al_if(al_is_null(step1), [&]() { return int64_t{-1}; }, [&]() { return al_nth(int64_t{1}, step1); });
      const auto bchk = al_vec_ref(blocks, chk_bid);
      const auto ichk = xa_air_blk_insts(bchk);
      const auto tmc = xa_air_blk_term(bchk);
      if (al_is_null(tmc) ||
        (!(al_equal(al_str(xa_air_term_op(tmc)), "br"))) ||
        (!al_is_null(xa_air_term_attrs(tmc))) ||
        (!(al_truthy(xa_air_r2rl_blk_plain_p(bchk, inst_tgts)))) ||
        ((trap_bid >= int64_t{0}) &&
          al_has(inst_tgts, al_str(xa_air_blk_name(al_vec_ref(blocks, trap_bid))))) ||
        (!(al_truthy(xa_air_r2rl_pure_insts_p(ichk, int64_t{0}, al_len(ichk))))) ||
        (al_len(ichk) > int64_t{8})) {
        return nullptr;
      } else {
        const auto tasc = xa_air_term_args(tmc);
        const auto nc = al_len(ichk);
        const auto cins = al_if((nc >= int64_t{1}), [&]() { return al_vec_ref(ichk, al_fx_sub(nc, int64_t{1})); }, [&]() { return nullptr; });
        const auto cop = al_if(al_is_null(cins), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(cins)); });
        const auto cas = al_if(al_is_null(cins), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(cins); });
        const auto cond_ok = ((!al_is_null(cins)) &&
          (al_equal(cop, "l.eq") || al_equal(cop, "l.ne")) &&
          (xa_list_len(cas) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, cas)), al_sym("var")) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, cas)), al_sym("imm-i")) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, tasc)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, tasc)), xa_air_v_dst_name(al_head(xa_air_inst_dsts(cins)))));
        const auto base_ref = [&]() -> AlVal {
          if (!al_truthy(cond_ok)) {
            return nullptr;
          } else if (al_equal(cop, "l.eq")) {
            return al_nth(int64_t{1}, tasc);
          } else {
            return al_nth(int64_t{2}, tasc);
          }
        }();
        const auto base_id = [&]() -> AlVal {
          if ((!al_is_null(base_ref)) &&
            al_eq(xa_air_v_op_tag(base_ref), al_sym("blk-ref")) &&
            al_is_null(al_nth(int64_t{2}, base_ref))) {
            return al_get(blkidx, xa_air_v_op_arg1(base_ref));
          } else {
            return nullptr;
          }
        }();
        const auto bbase = al_if(al_is_null(base_id), [&]() { return nullptr; }, [&]() { return al_vec_ref(blocks, base_id); });
        const auto tmb = al_if(al_is_null(bbase), [&]() { return nullptr; }, [&]() { return xa_air_blk_term(bbase); });
        const auto rv = [&]() -> AlVal {
          if ((!al_is_null(tmb)) &&
            al_equal(al_str(xa_air_term_op(tmb)), "ret") &&
            al_is_null(xa_air_term_attrs(tmb)) &&
            al_truthy(xa_air_r2rl_blk_plain_p(bbase, inst_tgts)) &&
            (xa_list_len(xa_air_term_args(tmb)) == int64_t{1}) &&
            al_truthy(xa_air_r2rl_pure_insts_p(
              xa_air_blk_insts(bbase),
              int64_t{0},
              al_len(xa_air_blk_insts(bbase))
            )) &&
            (al_len(xa_air_blk_insts(bbase)) <= int64_t{6})) {
            return al_head(xa_air_term_args(tmb));
          } else {
            return nullptr;
          }
        }();
        const auto vb_p = ((!al_is_null(rv)) &&
          (!(al_truthy(xa_air_r2rl_is_param_p(xa_air_v_op_arg1(al_nth(int64_t{0}, cas)), xa_air_blk_params(b0))))));
        const auto pidx = [&]() -> AlVal {
          if (al_is_null(rv)) {
            return int64_t{-1};
          } else {
            return xa_air_r2rl_param_of(
              xa_air_v_op_arg1(al_nth(int64_t{0}, cas)),
              xa_air_blk_params(b0),
              i0,
              ichk,
              int64_t{0}
            );
          }
        }();
        if (pidx < int64_t{0}) {
          return nullptr;
        } else {
          return al_list(
            pidx,
            xa_air_v_op_arg1(al_nth(int64_t{1}, cas)),
            chk_bid,
            trap_bid,
            base_id,
            rv,
            al_if(al_is_null(step1), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{2}, step1); }),
            vb_p
          );
        }
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r2rl_is_param_p(auto vnm, auto ps) {
  if (al_is_null(ps)) {
    return nullptr;
  } else if (al_equal(xa_air_v_param_name(al_head(ps)), vnm)) {
    return true;
  } else {
    return xa_air_r2rl_is_param_p(vnm, al_tail(ps));
  }
}

[[nodiscard]] int64_t xa_air_r2rl_param_of(auto vnm, auto ps, auto i0, auto ichk, int64_t i) {
  if (al_is_null(ps)) {
    return int64_t{-1};
  } else {
    const auto pn = xa_air_v_param_name(al_head(ps));
    if (al_equal(pn, vnm) ||
      al_equal(xa_air_uiv_find_vbits(i0, int64_t{0}, al_len(i0), pn), vnm) ||
      al_equal(xa_air_uiv_find_vbits(ichk, int64_t{0}, al_len(ichk), pn), vnm)) {
      return i;
    } else {
      return xa_air_r2rl_param_of(vnm, al_tail(ps), i0, ichk, al_fx_add(i, int64_t{1}));
    }
  }
}

[[nodiscard]] AlVal xa_air_r2rl_no_reg_p(std::vector<AlVal> iv, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else {
    const auto op = al_str(xa_air_inst_op(al_vec_ref(iv, i)));
    if (((al_len(op) >= int64_t{8}) && al_string_eq_at(op, int64_t{0}, "h.catch.")) ||
      ((al_len(op) >= int64_t{8}) && al_string_eq_at(op, int64_t{0}, "h.arena."))) {
      return nullptr;
    } else {
      return xa_air_r2rl_no_reg_p(iv, al_fx_add(i, int64_t{1}), n);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r2rl_find_inst(std::vector<AlVal> insts, int64_t i, int64_t n, auto fname, int64_t np) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto ds = xa_air_inst_dsts(ins);
    const auto as = xa_air_inst_args(ins);
    if ((al_equal(op, "call") || al_equal(op, "call.u")) &&
      al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      al_is_pair(as) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-sym")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_head(as))), fname) &&
      (xa_list_len(al_tail(as)) == np)) {
      return al_list(i, ins);
    } else {
      return xa_air_r2rl_find_inst(insts, al_fx_add(i, int64_t{1}), n, fname, np);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r2rl_find_site(std::vector<AlVal> blocks, int64_t b, int64_t lim, auto fname, int64_t np, auto skip_m, auto inst_tgts) {
  if (b >= lim) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    if (al_has(skip_m, b) ||
      al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")) ||
      al_has(inst_tgts, al_str(xa_air_blk_name(blk))) ||
      (!(al_truthy(xa_air_r2rl_no_reg_p(xa_air_blk_insts(blk), int64_t{0}, al_len(xa_air_blk_insts(blk))))))) {
      return xa_air_r2rl_find_site(
        blocks,
        al_fx_add(b, int64_t{1}),
        lim,
        fname,
        np,
        skip_m,
        inst_tgts
      );
    } else {
      const auto iv = xa_air_blk_insts(blk);
      const auto hit = xa_air_r2rl_find_inst(iv, int64_t{0}, al_len(iv), fname, np);
      if (al_is_null(hit)) {
        return xa_air_r2rl_find_site(
          blocks,
          al_fx_add(b, int64_t{1}),
          lim,
          fname,
          np,
          skip_m,
          inst_tgts
        );
      } else {
        return al_cons(b, hit);
      }
    }
  }
}

/// Inline the matched leaf base case at self-call site `(bid idx call-ins)` in `fn`.
// local
[[nodiscard]] AlVal xa_air_r2rl_apply(auto fn, auto spec, auto site, int64_t seq) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  const auto vt = xa_air_fn_valtbl(fn);
  const auto bi = xa_air_fn_blkidx(fn);
  const auto pidx = al_nth(int64_t{0}, spec);
  const auto kval = al_nth(int64_t{1}, spec);
  const auto chk_bid = al_nth(int64_t{2}, spec);
  const auto trap_bid = al_nth(int64_t{3}, spec);
  const auto base_id = al_nth(int64_t{4}, spec);
  const auto rv = al_nth(int64_t{5}, spec);
  const auto t_is_chk = al_nth(int64_t{6}, spec);
  const auto vb_p = al_nth(int64_t{7}, spec);
  const auto bid = al_nth(int64_t{0}, site);
  const auto idx = al_nth(int64_t{1}, site);
  const auto cins = al_nth(int64_t{2}, site);
  const auto cdst = al_head(xa_air_inst_dsts(cins));
  const auto rty = xa_air_v_dst_type(cdst);
  const auto cargs = al_tail(xa_air_inst_args(cins));
  const auto blk = al_vec_ref(blocks, bid);
  const auto iv = xa_air_blk_insts(blk);
  const auto ni = al_len(iv);
  const auto b0 = al_at_c<0>(blocks);
  const auto bchk = al_vec_ref(blocks, chk_bid);
  const auto bbase = al_vec_ref(blocks, base_id);
  const auto ps0 = xa_air_blk_params(b0);
  const auto pmap = xa_air_r2j_bind_params(ps0, cargs, AlMap{});
  const auto dset0 = xa_air_opt_loop_dset_insts(
    xa_air_blk_insts(b0),
    int64_t{0},
    al_len(xa_air_blk_insts(b0)),
    AlMap{}
  );
  const auto dset1 = [&]() -> AlVal {
    if (chk_bid == int64_t{0}) {
      return dset0;
    } else {
      return xa_air_opt_loop_dset_insts(
        xa_air_blk_insts(bchk),
        int64_t{0},
        al_len(xa_air_blk_insts(bchk)),
        dset0
      );
    }
  }();
  const auto dset2 = xa_air_opt_loop_dset_insts(
    xa_air_blk_insts(bbase),
    int64_t{0},
    al_len(xa_air_blk_insts(bbase)),
    dset1
  );
  const auto dset3 = [&]() -> AlVal {
    if (trap_bid < int64_t{0}) {
      return dset2;
    } else {
      return xa_air_opt_loop_dset_insts(
        xa_air_blk_insts(al_vec_ref(blocks, trap_bid)),
        int64_t{0},
        al_len(xa_air_blk_insts(al_vec_ref(blocks, trap_bid))),
        dset2
      );
    }
  }();
  const auto rv_sub = al_if((al_eq(xa_air_v_op_tag(rv), al_sym("var")) && al_has(pmap, xa_air_v_op_arg1(rv))), [&]() { return al_get(pmap, xa_air_v_op_arg1(rv)); }, [&]() { return rv; });
  const auto c_fs = xa_air_inst_facts(cins);
  if ((!(al_truthy(xa_air_r2u_facts_clean_p(fn, blocks, dset3)))) ||
    (!(al_truthy(xa_air_r2u_facts_clean_p(fn, blocks, pmap)))) ||
    ((!al_is_null(c_fs)) &&
      (!(((!(al_eq(xa_air_v_op_tag(rv), al_sym("var")))) || al_has(pmap, xa_air_v_op_arg1(rv))) &&
        al_truthy(xa_air_opt_ll_facts_cover_p(c_fs, xa_air_opt_ll_arg_facts(rv_sub, vt, blocks))))))) {
    return fn;
  } else {
    const auto sfx = xa_air_r2_pick_sfx("_rl", al_map_keys(dset3), nullptr, vt, bi, seq);
    const auto vren = xa_air_r2u_build_vren(al_map_keys(dset3), sfx, AlMap{});
    const auto lset_n = AlMap{};
    const auto argk = al_nth(pidx, cargs);
    const auto vb_nm = xa_air_opt_loop_fresh_blk("_rlb_", "", seq, vt, AlMap{});
    const auto cmp_nm = xa_air_opt_loop_fresh_blk("_rlc_", "", seq, vt, al_put(AlMap{}, vb_nm, true));
    const auto rsl_nm = xa_air_opt_loop_fresh_blk(
      "_rls_",
      "",
      seq,
      vt,
      al_put(al_put(AlMap{}, vb_nm, true), cmp_nm, true)
    );
    const auto fast_nm = xa_air_opt_loop_fresh_blk("rl_fast_", "", seq, bi, AlMap{});
    const auto fchk_nm = xa_air_opt_loop_fresh_blk("rl_fchk_", "", seq, bi, al_put(AlMap{}, fast_nm, true));
    const auto ftrap_nm = xa_air_opt_loop_fresh_blk(
      "rl_ftrap_",
      "",
      seq,
      bi,
      al_put(al_put(AlMap{}, fast_nm, true), fchk_nm, true)
    );
    const auto slow_nm = xa_air_opt_loop_fresh_blk(
      "rl_slow_",
      "",
      seq,
      bi,
      al_put(al_put(al_put(AlMap{}, fast_nm, true), fchk_nm, true), ftrap_nm, true)
    );
    const auto cont_nm = xa_air_opt_loop_fresh_blk(
      "rl_cont_",
      "",
      seq,
      bi,
      al_put(al_put(al_put(al_put(AlMap{}, fast_nm, true), fchk_nm, true), ftrap_nm, true), slow_nm, true)
    );
    const auto pre_is = al_reverse(xa_air_opt_gvn_prefix(iv, int64_t{0}, idx, nullptr));
    const auto chk_is = [&]() -> AlVal {
      if (al_truthy(vb_p)) {
        return al_list(
          xa_air_mk_inst(
            al_list(al_list(vb_nm, "i64")),
            "l.val.bits",
            al_list(argk),
            nullptr,
            nullptr,
            nullptr
          ),
          xa_air_mk_inst(
            al_list(al_list(cmp_nm, "b1")),
            "l.eq",
            al_list(al_list(al_sym("var"), vb_nm), al_list(al_sym("imm-i"), kval)),
            nullptr,
            nullptr,
            nullptr
          )
        );
      } else {
        return al_list(
          xa_air_mk_inst(
            al_list(al_list(cmp_nm, "b1")),
            "l.eq",
            al_list(argk, al_list(al_sym("imm-i"), kval)),
            nullptr,
            nullptr,
            nullptr
          )
        );
      }
    }();
    const auto nb_head = xa_air_mk_blk(
      bid,
      xa_air_blk_name(blk),
      xa_air_blk_params(blk),
      xa_air_list_to_vec(xa_append_fast(pre_is, chk_is)),
      xa_air_mk_term(
        "br",
        al_list(
          al_list(al_sym("var"), cmp_nm),
          al_list(al_sym("blk-ref"), fast_nm, nullptr),
          al_list(al_sym("blk-ref"), slow_nm, nullptr)
        ),
        nullptr,
        nullptr
      ),
      xa_air_blk_attrs(blk)
    );
    const auto post_is = xa_air_r1_vec_slice(iv, al_fx_add(idx, int64_t{1}), ni, nullptr);
    const auto cdst_p = al_if(al_is_null(xa_air_inst_facts(cins)), [&]() { return al_list(xa_air_v_dst_name(cdst), rty); }, [&]() { return al_list(xa_air_v_dst_name(cdst), rty, xa_air_inst_facts(cins)); });
    const auto nb_cont = xa_air_mk_blk(
      int64_t{-1},
      cont_nm,
      al_list(cdst_p),
      post_is,
      xa_air_blk_term(blk),
      xa_air_r2u_strip_lh(xa_air_blk_attrs(blk), nullptr)
    );
    const auto cins2 = xa_air_mk_inst(
      al_list(al_list(rsl_nm, rty)),
      xa_air_inst_op(cins),
      xa_air_inst_args(cins),
      xa_air_inst_facts(cins),
      xa_air_inst_src(cins),
      xa_air_inst_attrs(cins)
    );
    const auto nb_slow = xa_air_mk_blk(
      int64_t{-1},
      slow_nm,
      nullptr,
      xa_air_list_to_vec(al_list(cins2)),
      xa_air_mk_term(
        "jump",
        al_list(al_list(al_sym("blk-ref"), cont_nm, al_list(al_list(al_sym("var"), rsl_nm)))),
        nullptr,
        nullptr
      ),
      nullptr
    );
    const auto rv_r = al_head(xa_air_opt_subst_ops(
      xa_air_r2u_ren_ops(al_list(rv), vren, lset_n, "", "", sfx, nullptr),
      pmap,
      nullptr
    ));
    const auto i0_r = xa_air_r2rl_sub_insts(
      xa_air_r2u_ren_insts(
        xa_air_blk_insts(b0),
        int64_t{0},
        al_len(xa_air_blk_insts(b0)),
        vren,
        lset_n,
        "",
        "",
        sfx,
        nullptr
      ),
      pmap
    );
    const auto ib_r = xa_air_r2rl_sub_insts(
      xa_air_r2u_ren_insts(
        xa_air_blk_insts(bbase),
        int64_t{0},
        al_len(xa_air_blk_insts(bbase)),
        vren,
        lset_n,
        "",
        "",
        sfx,
        nullptr
      ),
      pmap
    );
    const auto extra = [&]() -> AlVal {
      if (chk_bid == int64_t{0}) {
        const auto fi = xa_air_list_to_vec(
          xa_append_fast(
            al_reverse(xa_air_opt_gvn_prefix(i0_r, int64_t{0}, al_len(i0_r), nullptr)),
            al_reverse(xa_air_opt_gvn_prefix(ib_r, int64_t{0}, al_len(ib_r), nullptr))
          )
        );
        const auto nb_fast = xa_air_mk_blk(
          int64_t{-1},
          fast_nm,
          nullptr,
          fi,
          xa_air_mk_term(
            "jump",
            al_list(al_list(al_sym("blk-ref"), cont_nm, al_list(rv_r))),
            nullptr,
            nullptr
          ),
          nullptr
        );
        return al_list(nb_fast, nb_slow, nb_cont);
      } else {
        const auto ic_r = xa_air_r2rl_sub_insts(
          xa_air_r2u_ren_insts(
            xa_air_blk_insts(bchk),
            int64_t{0},
            al_len(xa_air_blk_insts(bchk)),
            vren,
            lset_n,
            "",
            "",
            sfx,
            nullptr
          ),
          pmap
        );
        const auto c0_op = al_head(xa_air_opt_subst_ops(
          xa_air_r2u_ren_ops(
            al_list(al_nth(int64_t{0}, xa_air_term_args(xa_air_blk_term(b0)))),
            vren,
            lset_n,
            "",
            "",
            sfx,
            nullptr
          ),
          pmap,
          nullptr
        ));
        const auto nb_fast = xa_air_mk_blk(
          int64_t{-1},
          fast_nm,
          nullptr,
          i0_r,
          xa_air_mk_term(
            "br",
            [&]() -> AlVal {
              if (al_truthy(t_is_chk)) {
                return al_list(
                  c0_op,
                  al_list(al_sym("blk-ref"), fchk_nm, nullptr),
                  al_list(al_sym("blk-ref"), ftrap_nm, nullptr)
                );
              } else {
                return al_list(
                  c0_op,
                  al_list(al_sym("blk-ref"), ftrap_nm, nullptr),
                  al_list(al_sym("blk-ref"), fchk_nm, nullptr)
                );
              }
            }(),
            nullptr,
            nullptr
          ),
          nullptr
        );
        const auto fc_is = xa_air_list_to_vec(
          xa_append_fast(
            al_reverse(xa_air_opt_gvn_prefix(ic_r, int64_t{0}, al_len(ic_r), nullptr)),
            al_reverse(xa_air_opt_gvn_prefix(ib_r, int64_t{0}, al_len(ib_r), nullptr))
          )
        );
        const auto nb_fchk = xa_air_mk_blk(
          int64_t{-1},
          fchk_nm,
          nullptr,
          fc_is,
          xa_air_mk_term(
            "jump",
            al_list(al_list(al_sym("blk-ref"), cont_nm, al_list(rv_r))),
            nullptr,
            nullptr
          ),
          nullptr
        );
        const auto btr = al_vec_ref(blocks, trap_bid);
        const auto tr_tm = xa_air_blk_term(btr);
        const auto tr_is = xa_air_r2rl_sub_insts(
          xa_air_r2u_ren_insts(
            xa_air_blk_insts(btr),
            int64_t{0},
            al_len(xa_air_blk_insts(btr)),
            vren,
            lset_n,
            "",
            "",
            sfx,
            nullptr
          ),
          pmap
        );
        const auto tr_tm1 = xa_air_mk_term(
          xa_air_term_op(tr_tm),
          xa_air_opt_subst_ops(
            xa_air_r2u_ren_ops(xa_air_term_args(tr_tm), vren, lset_n, "", "", sfx, nullptr),
            pmap,
            nullptr
          ),
          xa_air_term_src(tr_tm),
          xa_air_term_attrs(tr_tm)
        );
        const auto nb_ftrap = xa_air_mk_blk(int64_t{-1}, ftrap_nm, nullptr, tr_is, tr_tm1, al_list("cold"));
        return al_list(nb_fast, nb_fchk, nb_ftrap, nb_slow, nb_cont);
      }
    }();
    const auto blks1 = xa_air_r2_apply_edits(blocks, int64_t{0}, nb, al_put(AlMap{}, bid, nb_head), nullptr);
    const auto blks2 = xa_air_opt_l_append_blks(blks1, int64_t{0}, nb, extra, nullptr);
    return xa_air_opt_rebuild_fn(fn, blks2);
  }
}

[[nodiscard]] AlVal xa_air_r2rl_sub_insts(std::vector<AlVal> insts, auto sm) {
  return xa_air_r2rl_sub_loop(insts, int64_t{0}, al_len(insts), sm, nullptr);
}

// local
[[nodiscard]] AlVal xa_air_r2rl_sub_loop(std::vector<AlVal> insts, int64_t i, int64_t n, auto sm, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto ins = al_vec_ref(insts, i);
    return xa_air_r2rl_sub_loop(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      sm,
      al_cons(xa_air_mk_inst(
        xa_air_inst_dsts(ins),
        xa_air_inst_op(ins),
        xa_air_opt_subst_ops(xa_air_inst_args(ins), sm, nullptr),
        xa_air_inst_facts(ins),
        xa_air_inst_src(ins),
        xa_air_inst_attrs(ins)
      ), acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r2rl_rounds(auto fn, auto spec, int64_t orig_nb, int64_t seq, int64_t rem) {
  if (rem <= int64_t{0}) {
    return fn;
  } else {
    const auto blocks = xa_air_fn_blocks(fn);
    const auto skip_m = al_put(al_put(al_put(al_put(AlMap{}, int64_t{0}, true), al_nth(int64_t{2}, spec), true), al_nth(int64_t{3}, spec), true), al_nth(int64_t{4}, spec), true);
    const auto inst_tgts = xa_air_dbp_inst_tgts_blks(blocks, int64_t{0}, al_len(blocks), AlMap{});
    const auto site = xa_air_r2rl_find_site(
      blocks,
      int64_t{1},
      orig_nb,
      al_str(xa_air_fn_name(fn)),
      xa_list_len(xa_air_fn_params(fn)),
      skip_m,
      inst_tgts
    );
    if (al_is_null(site)) {
      return fn;
    } else {
      const auto fn1 = xa_air_r2rl_apply(fn, spec, site, seq);
      if (al_eq(fn1, fn)) {
        return fn;
      } else {
        return xa_air_r2rl_rounds(
          fn1,
          spec,
          orig_nb,
          al_fx_add(seq, int64_t{1}),
          al_fx_sub(rem, int64_t{1})
        );
      }
    }
  }
}

[[nodiscard]] AlVal xa_air_opt_r2_rec_leaf_fn(auto fn) {
  const auto at = xa_air_fn_attrs(fn);
  if ((!al_truthy(xa_air_opt_loop_enabled_p(fn))) ||
    al_truthy(xa_air_v_has_attr_p(at, "opt-size")) ||
    al_truthy(xa_air_v_has_attr_p(at, "wproof-body"))) {
    return fn;
  } else {
    const auto spec = xa_air_r2rl_match_base(fn);
    if (al_is_null(spec)) {
      return fn;
    } else {
      const auto f1 = xa_air_r2rl_rounds(fn, spec, al_len(xa_air_fn_blocks(fn)), int64_t{0}, int64_t{3});
      if (al_eq(f1, fn)) {
        return fn;
      } else {
        return xa_air_opt_l_fn_core(f1);
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r2eq_reach(auto wl, auto blocks, auto blkidx, auto seen) {
  if (al_is_null(wl)) {
    return seen;
  } else {
    const auto b = al_head(wl);
    if (al_has(seen, b)) {
      return xa_air_r2eq_reach(al_tail(wl), blocks, blkidx, seen);
    } else {
      const auto tm = xa_air_blk_term(al_vec_ref(blocks, b));
      const auto nx = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_r2eq_targs(xa_air_term_args(tm), blkidx, nullptr); });
      return xa_air_r2eq_reach(
        xa_rev_prepend(nx, al_tail(wl)),
        blocks,
        blkidx,
        al_put(seen, b, true)
      );
    }
  }
}

[[nodiscard]] AlVal xa_air_r2eq_targs(auto ops, auto bi, auto acc) {
  if (al_is_null(ops)) {
    return acc;
  } else {
    const auto a = al_head(ops);
    const auto tg = xa_air_v_op_tag(a);
    if (al_eq(tg, al_sym("blk-ref"))) {
      const auto id = al_get(bi, al_str(xa_air_v_op_arg1(a)));
      return xa_air_r2eq_targs(
        al_tail(ops),
        bi,
        al_if(al_is_null(id), [&]() { return acc; }, [&]() { return al_cons(id, acc); })
      );
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      const auto br = al_nth(int64_t{2}, a);
      const auto id = al_if(al_eq(xa_air_v_op_tag(br), al_sym("blk-ref")), [&]() { return al_get(bi, al_str(xa_air_v_op_arg1(br))); }, [&]() { return nullptr; });
      return xa_air_r2eq_targs(
        al_tail(ops),
        bi,
        al_if(al_is_null(id), [&]() { return acc; }, [&]() { return al_cons(id, acc); })
      );
    } else {
      return xa_air_r2eq_targs(al_tail(ops), bi, acc);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r2eq_has_eq(auto bids, auto blocks, auto v, int64_t k) {
  if (al_is_null(bids)) {
    return nullptr;
  } else if (al_truthy(xa_air_r2eq_insts_has(
    xa_air_blk_insts(al_vec_ref(blocks, al_head(bids))),
    int64_t{0},
    al_len(xa_air_blk_insts(al_vec_ref(blocks, al_head(bids)))),
    v,
    k
  ))) {
    return true;
  } else {
    return xa_air_r2eq_has_eq(al_tail(bids), blocks, v, k);
  }
}

// local
[[nodiscard]] AlVal xa_air_r2eq_insts_has(std::vector<AlVal> insts, int64_t i, int64_t n, auto v, int64_t k) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto as = xa_air_inst_args(ins);
    if (al_equal(al_str(xa_air_inst_op(ins)), "l.eq") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), v) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), k)) {
      return true;
    } else {
      return xa_air_r2eq_insts_has(insts, al_fx_add(i, int64_t{1}), n, v, k);
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r2eq_find_fast_jmp(int64_t b, auto blocks, auto blkidx, auto pred_cnt, int64_t fuel) {
  if (fuel <= int64_t{0}) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto tm = xa_air_blk_term(blk);
    const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
    if (al_equal(top, "jump")) {
      const auto jid = al_get(blkidx, al_str(xa_air_v_op_arg1(al_head(xa_air_term_args(tm)))));
      if ((!al_is_null(jid)) && (!(al_equal(al_get(pred_cnt, jid), int64_t{1})))) {
        return al_cons(b, jid);
      } else {
        return nullptr;
      }
    } else if (al_equal(top, "br")) {
      const auto tas = xa_air_term_args(tm);
      const auto t1 = al_get(blkidx, al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, tas))));
      const auto f1 = al_get(blkidx, al_str(xa_air_v_op_arg1(al_nth(int64_t{2}, tas))));
      if ((!al_is_null(t1)) &&
        (!al_is_null(f1)) &&
        al_truthy(xa_air_r2rl_cold_trap_p(al_vec_ref(blocks, f1))) &&
        al_equal(al_get(pred_cnt, t1), int64_t{1})) {
        return xa_air_r2eq_find_fast_jmp(t1, blocks, blkidx, pred_cnt, al_fx_sub(fuel, int64_t{1}));
      } else if ((!al_is_null(t1)) &&
        (!al_is_null(f1)) &&
        al_truthy(xa_air_r2rl_cold_trap_p(al_vec_ref(blocks, t1))) &&
        al_equal(al_get(pred_cnt, f1), int64_t{1})) {
        return xa_air_r2eq_find_fast_jmp(f1, blocks, blkidx, pred_cnt, al_fx_sub(fuel, int64_t{1}));
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_r2eq_scan(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto bi, auto pred_cnt, auto def_m) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto tm = xa_air_blk_term(blk);
    if (al_is_null(tm) ||
      (!(al_equal(al_str(xa_air_term_op(tm)), "br"))) ||
      al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "loop-header"))) {
      return xa_air_r2eq_scan(blocks, al_fx_add(b, int64_t{1}), nb, bi, pred_cnt, def_m);
    } else {
      const auto tas = xa_air_term_args(tm);
      const auto ci = [&]() -> AlVal {
        if ((xa_list_len(tas) >= int64_t{3}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, tas)), al_sym("var"))) {
          return al_get(def_m, xa_air_v_op_arg1(al_nth(int64_t{0}, tas)));
        } else {
          return nullptr;
        }
      }();
      const auto cas = al_if(((!al_is_null(ci)) && al_equal(al_str(xa_air_inst_op(ci)), "l.eq")), [&]() { return xa_air_inst_args(ci); }, [&]() { return nullptr; });
      const auto tid = [&]() -> AlVal {
        if ((xa_list_len(cas) == int64_t{2}) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, cas)), al_sym("var")) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, cas)), al_sym("imm-i")) &&
          al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(int64_t{1}, cas)))) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas)), al_sym("blk-ref"))) {
          return al_get(bi, al_str(xa_air_v_op_arg1(al_nth(int64_t{1}, tas))));
        } else {
          return nullptr;
        }
      }();
      const auto fj = al_if(((!al_is_null(tid)) && al_equal(al_get(pred_cnt, tid), int64_t{1})), [&]() { return xa_air_r2eq_find_fast_jmp(tid, blocks, bi, pred_cnt, int64_t{3}); }, [&]() { return nullptr; });
      if (al_is_null(fj)) {
        return xa_air_r2eq_scan(blocks, al_fx_add(b, int64_t{1}), nb, bi, pred_cnt, def_m);
      } else {
        const auto v = xa_air_v_op_arg1(al_nth(int64_t{0}, cas));
        const auto k = xa_air_v_op_arg1(al_nth(int64_t{1}, cas));
        const auto rset = xa_air_r2eq_reach(al_list(al_tail(fj)), blocks, bi, AlMap{});
        const auto rbids = al_map_keys(rset);
        if ((xa_list_len(rbids) <= int64_t{12}) &&
          (!(al_has(rset, b))) &&
          (!(al_has(rset, al_head(fj)))) &&
          al_truthy(xa_air_r2eq_has_eq(rbids, blocks, v, k))) {
          return al_list(al_head(fj), al_tail(fj), v, k, rset, rbids);
        } else {
          return xa_air_r2eq_scan(blocks, al_fx_add(b, int64_t{1}), nb, bi, pred_cnt, def_m);
        }
      }
    }
  }
}

[[nodiscard]] AlVal xa_air_r2eq_dset(auto bids, auto blocks, auto dset, auto bset_n) {
  if (al_is_null(bids)) {
    return al_cons(dset, bset_n);
  } else {
    const auto blk = al_vec_ref(blocks, al_head(bids));
    const auto iv = xa_air_blk_insts(blk);
    const auto d1 = xa_air_opt_loop_dset(
      xa_air_blk_params(blk),
      xa_air_opt_loop_dset_insts(iv, int64_t{0}, al_len(iv), dset)
    );
    return xa_air_r2eq_dset(
      al_tail(bids),
      blocks,
      d1,
      al_put(bset_n, al_str(xa_air_blk_name(blk)), true)
    );
  }
}

// local
[[nodiscard]] AlVal xa_air_r2eq_clone(auto bids, auto blocks, auto vren, auto bset_n, auto sfx, auto v, int64_t k, auto acc) {
  if (al_is_null(bids)) {
    return al_reverse(acc);
  } else {
    const auto blk = al_vec_ref(blocks, al_head(bids));
    const auto bn = al_cat(al_str(xa_air_blk_name(blk)), sfx);
    const auto nps = xa_air_r2u_ren_dsts(xa_air_blk_params(blk), vren, nullptr);
    const auto is0 = xa_air_r2u_ren_insts(
      xa_air_blk_insts(blk),
      int64_t{0},
      al_len(xa_air_blk_insts(blk)),
      vren,
      bset_n,
      "",
      "",
      sfx,
      nullptr
    );
    const auto nis = xa_air_r2rl_sub_insts(is0, al_put(AlMap{}, v, al_list(al_sym("imm-i"), k)));
    const auto tm = xa_air_blk_term(blk);
    const auto ntm = [&]() -> AlVal {
      if (al_is_null(tm)) {
        return nullptr;
      } else {
        return xa_air_mk_term(
          xa_air_term_op(tm),
          xa_air_opt_subst_ops(
            xa_air_r2u_ren_ops(xa_air_term_args(tm), vren, bset_n, "", "", sfx, nullptr),
            al_put(AlMap{}, v, al_list(al_sym("imm-i"), k)),
            nullptr
          ),
          xa_air_term_src(tm),
          xa_air_term_attrs(tm)
        );
      }
    }();
    return xa_air_r2eq_clone(
      al_tail(bids),
      blocks,
      vren,
      bset_n,
      sfx,
      v,
      k,
      al_cons(xa_air_mk_blk(int64_t{-1}, bn, nps, nis, ntm, xa_air_blk_attrs(blk)), acc)
    );
  }
}

[[nodiscard]] AlVal xa_air_r2eq_no_tgts_p(auto ks, auto inst_tgts) {
  if (al_is_null(ks)) {
    return true;
  } else if (al_has(inst_tgts, al_head(ks))) {
    return nullptr;
  } else {
    return xa_air_r2eq_no_tgts_p(al_tail(ks), inst_tgts);
  }
}

[[nodiscard]] AlVal xa_air_opt_r2_split_dom_eq_fn(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  const auto at = xa_air_fn_attrs(fn);
  if ((!al_truthy(xa_air_opt_loop_enabled_p(fn))) ||
    al_truthy(xa_air_v_has_attr_p(at, "opt-size")) ||
    al_truthy(xa_air_v_has_attr_p(at, "wproof-body")) ||
    (nb < int64_t{4}) ||
    (nb > int64_t{24}) ||
    al_truthy(xa_air_opt_has_handler_p(blocks, int64_t{0}, nb))) {
    return fn;
  } else {
    const auto bi = xa_air_fn_blkidx(fn);
    const auto vt = xa_air_fn_valtbl(fn);
    const auto pred_cnt = xa_air_opt_l_dp_pred_counts(blocks, int64_t{0}, nb, bi, AlMap{});
    const auto def_m = al_nth(int64_t{0}, xa_air_r1_scan_blks(blocks, int64_t{0}, nb, AlMap{}, AlMap{}, AlMap{}, AlMap{}));
    const auto inst_tgts = xa_air_dbp_inst_tgts_blks(blocks, int64_t{0}, nb, AlMap{});
    const auto hit = xa_air_r2eq_scan(blocks, int64_t{0}, nb, bi, pred_cnt, def_m);
    if (al_is_null(hit)) {
      return fn;
    } else {
      const auto fbid = al_nth(int64_t{0}, hit);
      const auto jbid = al_nth(int64_t{1}, hit);
      const auto v = al_nth(int64_t{2}, hit);
      const auto k = al_nth(int64_t{3}, hit);
      const auto rset = al_nth(int64_t{4}, hit);
      const auto rbids = al_nth(int64_t{5}, hit);
      const auto db = xa_air_r2eq_dset(rbids, blocks, AlMap{}, AlMap{});
      if ((!(al_equal(al_str(xa_air_v_val_type(v, vt)), "i64"))) ||
        (!(al_truthy(xa_air_r2eq_no_tgts_p(al_map_keys(al_tail(db)), inst_tgts)))) ||
        (!(al_truthy(xa_air_r2u_facts_clean_p(fn, blocks, al_put(al_head(db), v, true)))))) {
        return fn;
      } else {
        const auto sfx = xa_air_r2_pick_sfx(
          "_eq",
          al_map_keys(al_head(db)),
          al_map_keys(al_tail(db)),
          vt,
          bi,
          int64_t{1}
        );
        const auto vren = xa_air_r2u_build_vren(al_map_keys(al_head(db)), sfx, AlMap{});
        const auto clones = xa_air_r2eq_clone(rbids, blocks, vren, al_tail(db), sfx, v, k, nullptr);
        const auto fblk = al_vec_ref(blocks, fbid);
        const auto ftm = xa_air_blk_term(fblk);
        const auto fbref = al_head(xa_air_term_args(ftm));
        const auto nfblk = xa_air_mk_blk(
          fbid,
          xa_air_blk_name(fblk),
          xa_air_blk_params(fblk),
          xa_air_blk_insts(fblk),
          xa_air_mk_term(
            "jump",
            al_list(
              al_list(
                al_sym("blk-ref"),
                al_cat(al_str(xa_air_v_op_arg1(fbref)), sfx),
                al_nth(int64_t{2}, fbref)
              )
            ),
            xa_air_term_src(ftm),
            xa_air_term_attrs(ftm)
          ),
          xa_air_blk_attrs(fblk)
        );
        const auto blks1 = xa_air_r2_apply_edits(blocks, int64_t{0}, nb, al_put(AlMap{}, fbid, nfblk), nullptr);
        return xa_air_opt_l_fn_core(
          xa_air_opt_rebuild_fn(
            fn,
            xa_air_opt_l_append_blks(blks1, int64_t{0}, nb, clones, nullptr)
          )
        );
      }
    }
  }
}

