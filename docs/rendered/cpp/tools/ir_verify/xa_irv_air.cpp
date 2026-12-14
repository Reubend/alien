// [Alien pure view (cpp) | 173 fns, 0 structs | 0 effectful]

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
template <typename F, typename A, typename M> inline auto al_map_fold(F&& fn, A acc, const M& m) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {
    for (const auto& kv : m) acc = fn(acc, kv.first, kv.second);
    return acc;
  } else if constexpr (std::is_same_v<DM, AlVal>) {
    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_map_fold(std::forward<F>(fn), std::move(acc), *mp);
    throw std::runtime_error("Expected map");
  } else { (void)fn; (void)acc; (void)m; throw std::runtime_error("Expected map"); }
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

[[nodiscard]] bool xav_air_list_has_id_p(AlVal xs, std::string key);
[[nodiscard]] XaiStrList xav_air_opnds_vars_loop(AlVal xs, XaiStrList acc);
[[nodiscard]] XaiStrList xav_air_collect_tgts_vars(std::vector<std::pair<std::string, std::vector<AlVal>>> tgts, XaiStrList acc);
[[nodiscard]] XaiIntListMap xav_air_add_preds(XaiIntList sids, int64_t from_b, XaiIntListMap preds_m);
[[nodiscard]] XaiStrSet xav_air_p1_del_dsts(XaiStrPairList dsts, XaiStrSet pois);
[[nodiscard]] XaiIntList xav_air_tgts_to_ids(std::vector<std::pair<std::string, std::vector<AlVal>>> tgts, XaiStrIntMap b2i, XaiIntList acc);
[[nodiscard]] bool xav_air_vec_ty_p(auto ty);
[[nodiscard]] bool xav_air_ty_in_p(auto ty, std::string cls);
[[nodiscard]] bool xav_air_has_ty_p(XaiStrList tys, std::string ty);
[[nodiscard]] std::vector<AlVal> xav_air_order_clauses(auto cls, auto acc);
[[nodiscard]] std::optional<std::string> xav_air_fence_order_err(std::string op, auto args, std::vector<AlVal> orders);
[[nodiscard]] std::optional<std::string> xav_air_check_insts_types(std::vector<AlVal> insts, std::vector<AlVal> env, std::string pfx);
[[nodiscard]] bool xav_air_items_privileged_p(auto items);
[[nodiscard]] XaiStrSet xav_air_p1_add_param_ptrs_all(XaiStrPairList ps, XaiStrSet m);
template <typename K = AlVal, typename A = AlVal, typename V = AlVal>
[[nodiscard]] std::unordered_map<K, V> xav_air_init_fp_map(std::vector<std::pair<K, A>> ps, V val, std::unordered_map<K, V> m);
[[nodiscard]] XaiStrStrMap xav_air_init_fp_ty(XaiStrPairList ps, XaiStrStrMap m);
[[nodiscard]] AlVal xav_air_verify_mod_opts(auto mod_form, bool allow_empty);

/// Normalize symbol/string identifier to lowercase string (nil for non-ident)
[[nodiscard]] AlVal xav_air_id(auto x) {
  if (al_is_sym(x)) {
    return al_str(x);
  } else if (al_is_str(x)) {
    return al_string_downcase(x);
  } else {
    return nullptr;
  }
}

/// Recognized AIR block terminators
[[nodiscard]] bool xav_air_term_op_p(auto op) {
  return (al_is_str(op) &&
    (al_equal(op, "jump") ||
      al_equal(op, "br") ||
      al_equal(op, "switch") ||
      al_equal(op, "ret") ||
      al_equal(op, "tailcall") ||
      al_equal(op, "tailcall.u") ||
      al_equal(op, "tailcall.clo") ||
      al_equal(op, "tailcall.rt") ||
      al_equal(op, "h.catch-ret") ||
      al_equal(op, "trap") ||
      al_equal(op, "unreachable")));
}

/// Tail clauses emitted at end of instructions / terminators by xa-air-print-mod
[[nodiscard]] bool xav_air_tail_clause_p(auto x) {
  return (al_is_pair(x) &&
    al_truthy([&]() -> AlVal {
      const auto h = xav_air_id(al_head(x));
      return ((!al_is_null(h)) &&
        (al_equal(h, "facts") ||
          al_equal(h, "src") ||
          al_equal(h, "ord") ||
          al_equal(h, "reuse") ||
          al_equal(h, "cap") ||
          al_equal(h, "eff") ||
          al_equal(h, "attr") ||
          al_equal(h, "attrs")));
    }()));
}

/// Verify every element of a list of AIR clauses or subforms is either atomic or a proper list.
[[nodiscard]] bool xav_air_clauses_proper_p(auto cls) {
  if (al_is_null(cls)) {
    return true;
  } else if (!al_is_pair(cls)) {
    return false;
  } else if (al_is_pair(al_head(cls)) && (xav_list_len(al_head(cls)) < int64_t{0})) {
    return false;
  } else {
    return xav_air_clauses_proper_p(al_tail(cls));
  }
}

/// Strip trailing (facts ...) / (src ...) / (attr ...) clauses, returning (values ok-p core-args clauses err).
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xav_air_split_clauses_loop(AlVal xs, std::vector<AlVal> args, std::vector<AlVal> cls) {
  if (al_is_null(xs)) {
    return std::make_tuple(true, al_reverse(args), al_reverse(cls), nullptr);
  } else if (!al_is_pair(xs)) {
    return std::make_tuple(nullptr, nullptr, nullptr, "malformed AIR instruction (dotted tail)");
  } else {
    const auto x = al_head(xs);
    if (xav_air_tail_clause_p(x)) {
      if ((xav_list_len(x) < int64_t{1}) || (!xav_air_clauses_proper_p(al_tail(x)))) {
        return std::make_tuple(nullptr, nullptr, nullptr, "malformed AIR tail clause (dotted tail)");
      } else {
        return xav_air_split_clauses_loop(al_tail(xs), args, al_cons(x, cls));
      }
    } else if (al_is_pair(x) &&
      (al_equal(xav_air_id(al_head(x)), "blk") || al_equal(xav_air_id(al_head(x)), "default")) &&
      (xav_list_len(x) < int64_t{2})) {
      return std::make_tuple(nullptr, nullptr, nullptr, "malformed AIR block/default operand (dotted tail)");
    } else {
      return xav_air_split_clauses_loop(al_tail(xs), al_cons(x, args), cls);
    }
  }
}

/// Check whether clause list contains (attr key val) or bare key inside (attrs ...).
[[nodiscard]] bool xav_air_clauses_has_attr_p(AlVal cls, std::string key) {
  if (!al_is_pair(cls)) {
    return false;
  } else {
    const auto c = al_head(cls);
    const auto h = al_if(al_is_pair(c), [&]() { return xav_air_id(al_head(c)); }, [&]() { return nullptr; });
    if (al_equal(h, "attr") &&
      al_is_pair(al_tail(c)) &&
      al_equal(xav_air_id(al_nth(int64_t{1}, c)), key)) {
      if (al_is_pair(al_tail(al_tail(c)))) {
        return (!(al_is_null(al_nth(int64_t{2}, c))));
      } else {
        return true;
      }
    } else if (al_equal(h, "attrs") && al_is_pair(al_tail(c))) {
      if (xav_air_list_has_id_p(al_tail(c), key)) {
        return true;
      } else {
        return xav_air_clauses_has_attr_p(al_tail(cls), key);
      }
    } else {
      return xav_air_clauses_has_attr_p(al_tail(cls), key);
    }
  }
}

/// Check whether an AIR attribute list contains `key` as a bare flag or as a truthy `(key val)` pair.
[[nodiscard]] bool xav_air_list_has_id_p(AlVal xs, std::string key) {
  if (!al_is_pair(xs)) {
    return false;
  } else if (al_equal(xav_air_id(al_head(xs)), key)) {
    return true;
  } else if (al_is_pair(al_head(xs)) && al_equal(xav_air_id(al_head(al_head(xs))), key)) {
    if (al_is_pair(al_tail(al_head(xs)))) {
      return (!(al_is_null(al_nth(int64_t{1}, al_head(xs)))));
    } else {
      return true;
    }
  } else {
    return xav_air_list_has_id_p(al_tail(xs), key);
  }
}

/// Extract effect names from function attrs list ((effects ...) ...).
[[nodiscard]] bool xav_air_fn_has_alloc_eff_p(AlVal attrs) {
  if (!al_is_pair(attrs)) {
    return false;
  } else {
    const auto a = al_head(attrs);
    const auto h = al_if(al_is_pair(a), [&]() { return xav_air_id(al_head(a)); }, [&]() { return nullptr; });
    if (al_equal(h, "effects")) {
      return (xav_air_list_has_id_p(al_tail(a), "alloc") ||
        xav_air_list_has_id_p(al_tail(a), "move") ||
        xav_air_list_has_id_p(al_tail(a), "hp"));
    } else {
      return xav_air_fn_has_alloc_eff_p(al_tail(attrs));
    }
  }
}

/// Parse type forms, preserving lane type and count for vector operations with mixed shapes.
[[nodiscard]] std::string xav_air_type_str(auto ty) {
  if (al_is_sym(ty) || al_is_str(ty)) {
    const auto s = al_if(al_is_sym(ty), [&]() { return al_str(ty); }, [&]() { return al_string_downcase(ty); });
    if (xav_air_vec_ty_p(s)) {
      return "unknown";
    } else {
      return s;
    }
  } else if (al_is_pair(ty) &&
    (xav_list_len(ty) == int64_t{3}) &&
    (al_equal(xav_air_id(al_head(ty)), "v") || al_equal(xav_air_id(al_head(ty)), "vec")) &&
    xav_air_ty_in_p(xav_air_id(al_nth(int64_t{1}, ty)), "scalar") &&
    al_truthy(fixnump(al_nth(int64_t{2}, ty))) &&
    (al_nth(int64_t{2}, ty) > int64_t{0})) {
    return al_cat("vec:", xav_air_id(al_nth(int64_t{1}, ty)), ":", al_str(al_nth(int64_t{2}, ty)));
  } else {
    return "unknown";
  }
}

/// Parse parameter list ((name ty ...) ...) -> (values ok-p ((name . ty-str) ...) err)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_air_parse_params_loop(AlVal ps, XaiStrPairList acc) {
  if (al_is_null(ps)) {
    return std::make_tuple(true, al_reverse(acc), nullptr);
  } else if (!al_is_pair(ps)) {
    return std::make_tuple(nullptr, nullptr, "malformed AIR parameter list (dotted tail)");
  } else {
    const auto p = al_head(ps);
    if (al_is_sym(p) && (!al_is_null(p)) && (!(al_eq(p, true)))) {
      return xav_air_parse_params_loop(al_tail(ps), al_cons(al_cons(al_str(p), "val"), acc));
    } else if (al_is_pair(p) && (xav_list_len(p) >= int64_t{2})) {
      const auto nm = xav_air_id(al_nth(int64_t{0}, p));
      if (al_is_null(nm) || al_equal(nm, "t")) {
        return std::make_tuple(nullptr, nullptr, "invalid AIR parameter name");
      } else {
        return xav_air_parse_params_loop(
          al_tail(ps),
          al_cons(al_cons(nm, xav_air_type_str(al_nth(int64_t{1}, p))), acc)
        );
      }
    } else {
      return std::make_tuple(nullptr, nullptr, "malformed AIR parameter");
    }
  }
}

/// Parse instruction destination spec: either (v ty ...) or ((v1 t1 ...) (v2 t2 ...) ...)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_air_parse_dsts(auto dspec) {
  if (!al_is_pair(dspec)) {
    return std::make_tuple(nullptr, nullptr, "malformed '=' destination");
  } else if (al_is_pair(al_head(dspec))) {
    return xav_air_parse_params_loop(dspec, nullptr);
  } else {
    if (xav_list_len(dspec) < int64_t{2}) {
      return std::make_tuple(nullptr, nullptr, "malformed single '=' destination");
    } else {
      const auto nm = xav_air_id(al_nth(int64_t{0}, dspec));
      if (al_is_null(nm) || al_equal(nm, "t")) {
        return std::make_tuple(nullptr, nullptr, "invalid '=' destination name");
      } else {
        return std::make_tuple(true, al_list(al_cons(nm, xav_air_type_str(al_nth(int64_t{1}, dspec)))), nullptr);
      }
    }
  }
}

/// Validate the 2 leading metadata operands `(sym C_NAME) (i nfixed)` for `call.ext` and `call.ext.raw`.
[[nodiscard]] AlVal xav_air_check_call_ext_args(auto op, auto args) {
  if (!(al_equal(op, "call.ext") || al_equal(op, "call.ext.raw"))) {
    return nullptr;
  } else if (xav_list_len(args) < int64_t{2}) {
    return al_cat(op, " requires at least 2 metadata operands: (sym C_NAME) (i nfixed)");
  } else {
    const auto a0 = al_nth(int64_t{0}, args);
    const auto a1 = al_nth(int64_t{1}, args);
    if (!(al_is_pair(a0) &&
      al_equal(xav_air_id(al_head(a0)), "sym") &&
      al_is_pair(al_tail(a0)) &&
      al_is_null(al_tail(al_tail(a0))) &&
      (al_is_sym(al_nth(int64_t{1}, a0)) || al_is_str(al_nth(int64_t{1}, a0))))) {
      return al_cat(op, " operand 0 must be (sym C_NAME)");
    } else if (!(al_is_pair(a1) &&
      al_equal(xav_air_id(al_head(a1)), "i") &&
      al_is_pair(al_tail(a1)) &&
      al_is_null(al_tail(al_tail(a1))) &&
      al_is_int(al_nth(int64_t{1}, a1)) &&
      (al_nth(int64_t{1}, a1) >= int64_t{0}))) {
      return al_cat(op, " operand 1 must be non-negative (i nfixed)");
    } else {
      return nullptr;
    }
  }
}

/// Parse a single AIR instruction form -> (values ok-p (list dsts op args clauses) err)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_air_parse_inst(auto form) {
  if ((!al_is_pair(form)) || (xav_list_len(form) < int64_t{1})) {
    return std::make_tuple(nullptr, nullptr, "AIR instruction is not a proper list");
  } else {
    const auto hd = xav_air_id(al_head(form));
    if (al_equal(hd, "=")) {
      if (xav_list_len(form) < int64_t{3}) {
        return std::make_tuple(nullptr, nullptr, "malformed '=' instruction");
      } else {
        const auto [ok_d, dsts, err_d] = xav_air_parse_dsts(al_nth(int64_t{1}, form));
        if (al_is_null(ok_d)) {
          return std::make_tuple(nullptr, nullptr, err_d);
        } else {
          const auto rhs = al_nth(int64_t{2}, form);
          const auto tcls = al_tail(al_tail(al_tail(form)));
          if ((!al_is_pair(rhs)) || (xav_list_len(rhs) < int64_t{1})) {
            return std::make_tuple(nullptr, nullptr, "malformed '=' RHS");
          } else if (!xav_air_clauses_proper_p(tcls)) {
            return std::make_tuple(nullptr, nullptr, "malformed '=' trailing clause (dotted tail)");
          } else {
            const auto op = xav_air_id(al_head(rhs));
            if (al_is_null(op)) {
              return std::make_tuple(nullptr, nullptr, "missing op in '=' RHS");
            } else {
              const auto [ok_s, args, cls0, err_s] = xav_air_split_clauses_loop(al_tail(rhs), {}, {});
              if (al_is_null(ok_s)) {
                return std::make_tuple(nullptr, nullptr, err_s);
              } else {
                const auto ce_err = xav_air_check_call_ext_args(op, args);
                if (!al_is_null(ce_err)) {
                  return std::make_tuple(nullptr, nullptr, ce_err);
                } else {
                  return std::make_tuple(true, al_list(dsts, op, args, xav_append_fast(cls0, tcls)), nullptr);
                }
              }
            }
          }
        }
      }
    } else if (al_is_null(hd)) {
      return std::make_tuple(nullptr, nullptr, "missing op in AIR instruction");
    } else {
      const auto [ok_s, args, cls, err_s] = xav_air_split_clauses_loop(al_tail(form), {}, {});
      if (al_is_null(ok_s)) {
        return std::make_tuple(nullptr, nullptr, err_s);
      } else {
        const auto ce_err = xav_air_check_call_ext_args(hd, args);
        if (!al_is_null(ce_err)) {
          return std::make_tuple(nullptr, nullptr, ce_err);
        } else {
          return std::make_tuple(true, al_list(nullptr, hd, args, cls), nullptr);
        }
      }
    }
  }
}

/// Parse block-ref in br/switch: bare sym or (bname arg...) -> (values ok-p (cons bname args) err)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_air_parse_blk_ref(auto x) {
  if (al_is_sym(x) && (!al_is_null(x)) && (!(al_eq(x, true)))) {
    return std::make_tuple(true, al_cons(al_str(x), nullptr), nullptr);
  } else if (al_is_pair(x) && (xav_list_len(x) >= int64_t{1}) && (!al_is_null(xav_air_id(al_head(x))))) {
    return std::make_tuple(true, al_cons(xav_air_id(al_head(x)), al_tail(x)), nullptr);
  } else {
    return std::make_tuple(nullptr, nullptr, "malformed block reference");
  }
}

/// Extract all SSA variable names (strings) referenced by a single AIR operand
[[nodiscard]] XaiStrList xav_air_opnd_vars(auto x, XaiStrList acc) {
  if (al_is_null(x) || al_eq(x, true) || al_is_int(x) || al_is_str(x)) {
    return acc;
  } else if (al_is_sym(x)) {
    return al_cons(al_str(x), acc);
  } else if (al_is_pair(x)) {
    const auto h = xav_air_id(al_head(x));
    if (al_equal(h, "i") ||
      al_equal(h, "f") ||
      al_equal(h, "sym") ||
      al_equal(h, "str") ||
      al_equal(h, "data") ||
      al_equal(h, "type") ||
      al_equal(h, "kind") ||
      al_equal(h, "fact") ||
      al_equal(h, "facts") ||
      al_equal(h, "src") ||
      al_equal(h, "ord") ||
      al_equal(h, "reuse") ||
      al_equal(h, "cap") ||
      al_equal(h, "eff") ||
      al_equal(h, "attr") ||
      al_equal(h, "attrs")) {
      return acc;
    } else if (al_equal(h, "blk")) {
      if (al_is_pair(al_tail(x)) && al_is_pair(al_tail(al_tail(x)))) {
        return xav_air_opnds_vars_loop(al_tail(al_tail(x)), acc);
      } else {
        return acc;
      }
    } else if (al_equal(h, "default")) {
      if (al_is_pair(al_tail(x)) && al_is_pair(al_nth(int64_t{1}, x))) {
        return xav_air_opnds_vars_loop(al_tail(al_nth(int64_t{1}, x)), acc);
      } else {
        return acc;
      }
    } else {
      return acc;
    }
  } else {
    return acc;
  }
}

/// Collect all SSA value-variable names referenced across a list of AIR instruction operands into `acc`.
[[nodiscard]] XaiStrList xav_air_opnds_vars_loop(AlVal xs, XaiStrList acc) {
  if (!al_is_pair(xs)) {
    return acc;
  } else {
    return xav_air_opnds_vars_loop(al_tail(xs), xav_air_opnd_vars(al_head(xs), acc));
  }
}

/// Extract all (blk bname arg...) handler/branch block refs embedded in instruction args
[[nodiscard]] std::vector<std::pair<std::string, std::vector<AlVal>>> xav_air_collect_blk_opnds_loop(AlVal args, std::vector<std::pair<std::string, std::vector<AlVal>>> acc) {
  if (!al_is_pair(args)) {
    return al_reverse(acc);
  } else {
    const auto x = al_head(args);
    if (al_is_pair(x) &&
      al_equal(xav_air_id(al_head(x)), "blk") &&
      (xav_list_len(x) >= int64_t{2})) {
      const auto bn = xav_air_id(al_nth(int64_t{1}, x));
      return xav_air_collect_blk_opnds_loop(
        al_tail(args),
        al_if(al_is_null(bn), [&]() { return acc; }, [&]() { return al_cons(al_cons(bn, al_tail(al_tail(x))), acc); })
      );
    } else {
      return xav_air_collect_blk_opnds_loop(al_tail(args), acc);
    }
  }
}

/// Extract switch arm targets: ((k1 tgt1) ...) -> (values ok-p ((bname . args) ...) err)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_air_parse_sw_arms(AlVal arms, auto acc) {
  if (al_is_null(arms)) {
    return std::make_tuple(true, al_reverse(acc), nullptr);
  } else if (!al_is_pair(arms)) {
    return std::make_tuple(nullptr, nullptr, "malformed switch arms list (dotted tail)");
  } else {
    const auto a = al_head(arms);
    if (!(al_is_pair(a) && (xav_list_len(a) == int64_t{2}))) {
      return std::make_tuple(nullptr, nullptr, "malformed switch arm");
    } else {
      const auto [ok_r, bref, err_r] = xav_air_parse_blk_ref(al_nth(int64_t{1}, a));
      if (al_is_null(ok_r)) {
        return std::make_tuple(nullptr, nullptr, err_r);
      } else {
        return xav_air_parse_sw_arms(al_tail(arms), al_cons(bref, acc));
      }
    }
  }
}

/// Extract terminator CFG targets and value operands:
/// Returns (values ok-p targets-list val-vars err)
/// where targets-list is list of (cons bname arg-list)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xav_air_term_info(auto term) {
  const auto op = al_nth(int64_t{1}, term);
  const auto args = al_nth(int64_t{2}, term);
  if (al_equal(op, "jump")) {
    if (al_is_null(args)) {
      return std::make_tuple(nullptr, nullptr, nullptr, "jump missing target block");
    } else {
      const auto bn = xav_air_id(al_head(args));
      const auto bargs = al_tail(args);
      if (al_is_null(bn)) {
        return std::make_tuple(nullptr, nullptr, nullptr, "jump target must be block name");
      } else {
        return std::make_tuple(true, al_list(al_cons(bn, bargs)), xav_air_opnds_vars_loop(bargs, nullptr), nullptr);
      }
    }
  } else if (al_equal(op, "br")) {
    if (!(xav_list_len(args) == int64_t{3})) {
      return std::make_tuple(nullptr, nullptr, nullptr, "br requires (br cond then-tgt else-tgt)");
    } else {
      const auto [ok1, r1, e1] = xav_air_parse_blk_ref(al_nth(int64_t{1}, args));
      if (al_is_null(ok1)) {
        return std::make_tuple(nullptr, nullptr, nullptr, al_cat("br then target: ", e1));
      } else {
        const auto [ok2, r2, e2] = xav_air_parse_blk_ref(al_nth(int64_t{2}, args));
        if (al_is_null(ok2)) {
          return std::make_tuple(nullptr, nullptr, nullptr, al_cat("br else target: ", e2));
        } else {
          const auto v0 = xav_air_opnd_vars(al_nth(int64_t{0}, args), nullptr);
          const auto v1 = xav_air_opnds_vars_loop(al_tail(r1), v0);
          const auto v2 = xav_air_opnds_vars_loop(al_tail(r2), v1);
          return std::make_tuple(true, al_list(r1, r2), v2, nullptr);
        }
      }
    }
  } else if (al_equal(op, "switch")) {
    if (xav_list_len(args) < int64_t{3}) {
      return std::make_tuple(nullptr, nullptr, nullptr, "switch requires val, arms, and default");
    } else {
      const auto val_op = al_nth(int64_t{0}, args);
      const auto arms_form = al_nth(int64_t{1}, args);
      const auto def_form = al_nth(int64_t{2}, args);
      if (!(al_is_pair(def_form) &&
        al_equal(xav_air_id(al_head(def_form)), "default") &&
        al_is_pair(al_tail(def_form)))) {
        return std::make_tuple(nullptr, nullptr, nullptr, "switch missing (default <blk>)");
      } else {
        const auto [ok_a, arefs, err_a] = [&]() -> std::tuple<AlVal, AlVal, AlVal> {
          if (al_is_null(arms_form)) {
            return std::make_tuple(true, nullptr, nullptr);
          } else {
            return xav_air_parse_sw_arms(arms_form, nullptr);
          }
        }();
        if (al_is_null(ok_a)) {
          return std::make_tuple(nullptr, nullptr, nullptr, err_a);
        } else {
          const auto [ok_d, dref, err_d] = xav_air_parse_blk_ref(al_nth(int64_t{1}, def_form));
          if (al_is_null(ok_d)) {
            return std::make_tuple(nullptr, nullptr, nullptr, al_cat("switch default target: ", err_d));
          } else {
            const auto tgts = al_cons(dref, arefs);
            const auto v0 = xav_air_opnd_vars(val_op, nullptr);
            const auto vs = xav_air_collect_tgts_vars(tgts, v0);
            return std::make_tuple(true, tgts, vs, nullptr);
          }
        }
      }
    }
  } else if (al_equal(op, "ret") ||
    al_equal(op, "tailcall") ||
    al_equal(op, "tailcall.u") ||
    al_equal(op, "tailcall.clo") ||
    al_equal(op, "tailcall.rt") ||
    al_equal(op, "h.catch-ret") ||
    al_equal(op, "trap") ||
    al_equal(op, "unreachable")) {
    return std::make_tuple(true, nullptr, xav_air_opnds_vars_loop(args, nullptr), nullptr);
  } else {
    return std::make_tuple(nullptr, nullptr, nullptr, al_cat("invalid terminator op: ", op));
  }
}

/// Collect all SSA argument variables passed along a terminator's list of `(target-block . args)` jump edges.
[[nodiscard]] XaiStrList xav_air_collect_tgts_vars(std::vector<std::pair<std::string, std::vector<AlVal>>> tgts, XaiStrList acc) {
  if (al_list_empty(tgts)) {
    return acc;
  } else {
    return xav_air_collect_tgts_vars(
      al_tail(tgts),
      xav_air_opnds_vars_loop(al_tail(al_head(tgts)), acc)
    );
  }
}

/// Parse all blocks of a function:
/// Returns (values ok-p blks-list bname->id bname->arity err)
/// Each parsed block is: (list bid bname bparams insts-list term)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xav_air_parse_blk_body(AlVal forms, std::vector<AlVal> insts_acc, std::string fn_name, std::string bname) {
  if (al_is_null(forms)) {
    return std::make_tuple(nullptr, nullptr, nullptr, al_cat(fn_name, "/", bname, ": empty block missing terminator"));
  } else if (!al_is_pair(forms)) {
    return std::make_tuple(nullptr, nullptr, nullptr, al_cat(fn_name, "/", bname, ": malformed block body (dotted tail)"));
  } else {
    const auto f = al_head(forms);
    const auto rem = al_tail(forms);
    const auto [ok_i, pi, err_i] = xav_air_parse_inst(f);
    if (al_is_null(ok_i)) {
      return std::make_tuple(nullptr, nullptr, nullptr, al_cat(fn_name, "/", bname, ": ", err_i));
    } else {
      const auto op = al_nth(int64_t{1}, pi);
      const auto has_dsts = (!(al_is_null(al_nth(int64_t{0}, pi))));
      if (al_is_null(rem)) {
        if (al_truthy(has_dsts) || (!xav_air_term_op_p(op))) {
          return std::make_tuple(nullptr, nullptr, nullptr, al_cat(fn_name, "/", bname, ": block does not end in a valid terminator (got ", op, ")"));
        } else {
          return std::make_tuple(true, al_reverse(insts_acc), pi, nullptr);
        }
      } else if (!al_is_pair(rem)) {
        return std::make_tuple(nullptr, nullptr, nullptr, al_cat(fn_name, "/", bname, ": malformed block body (dotted tail)"));
      } else if ((!al_truthy(has_dsts)) && xav_air_term_op_p(op)) {
        return std::make_tuple(nullptr, nullptr, nullptr, al_cat(fn_name, "/", bname, ": terminator '", op, "' in middle of block"));
      } else {
        return xav_air_parse_blk_body(rem, al_cons(pi, insts_acc), fn_name, bname);
      }
    }
  }
}

/// Return true when a block's `(attrs ...)` clause list contains the `handler` attribute.
[[nodiscard]] bool xav_air_battrs_has_handler_p(std::vector<AlVal> xs) {
  if (al_list_empty(xs)) {
    return false;
  } else if (al_truthy([&]() -> AlVal {
    const auto a = al_head(xs);
    return (al_equal(xav_air_id(a), "handler") ||
      (al_is_pair(a) && al_equal(xav_air_id(al_head(a)), "handler")));
  }())) {
    return true;
  } else {
    return xav_air_battrs_has_handler_p(al_tail(xs));
  }
}

/// Return true when every parsed block parameter `(name . ty-str)` has type `"val"`.
[[nodiscard]] bool xav_air_all_val_params_p(XaiStrPairList ps) {
  if (al_is_null(ps)) {
    return true;
  } else if (al_equal(al_tail(al_head(ps)), "val")) {
    return xav_air_all_val_params_p(al_tail(ps));
  } else {
    return false;
  }
}

/// Parse an AIR function's `(block <name> (<params>...) ...)` list, rejecting duplicate names or empty functions
/// while populating block ID, arity, and `(is-handler . all-val-p)` metadata maps.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal, AlVal> xav_air_parse_blocks_loop(AlVal forms, int64_t bid, std::vector<AlVal> blks, XaiStrIntMap b2i, XaiStrIntMap b2a, XaiBlkMetaMap b2h, std::string fn_name) {
  if (al_is_null(forms)) {
    if (bid == int64_t{0}) {
      return std::make_tuple(nullptr, nullptr, nullptr, nullptr, nullptr, al_cat(fn_name, ": function has zero blocks"));
    } else {
      return std::make_tuple(true, al_reverse(blks), b2i, b2a, b2h, nullptr);
    }
  } else if (!al_is_pair(forms)) {
    return std::make_tuple(nullptr, nullptr, nullptr, nullptr, nullptr, al_cat(fn_name, ": malformed block list (dotted tail)"));
  } else {
    const auto f = al_head(forms);
    if (!(al_is_pair(f) &&
      al_equal(xav_air_id(al_head(f)), "block") &&
      al_is_pair(al_tail(f)) &&
      al_is_pair(al_tail(al_tail(f))))) {
      return std::make_tuple(nullptr, nullptr, nullptr, nullptr, nullptr, al_cat(fn_name, ": expected (block <name> (<params>...) ...)"));
    } else {
      const auto bname = xav_air_id(al_nth(int64_t{1}, f));
      const auto pform = al_nth(int64_t{2}, f);
      const auto body0 = al_tail(al_tail(al_tail(f)));
      if (al_is_null(bname)) {
        return std::make_tuple(nullptr, nullptr, nullptr, nullptr, nullptr, al_cat(fn_name, ": invalid block name"));
      } else if (al_has(b2i, bname)) {
        return std::make_tuple(nullptr, nullptr, nullptr, nullptr, nullptr, al_cat(fn_name, ": duplicate block name ", bname));
      } else {
        const auto [ok_p, bparams, err_p] = [&]() -> std::tuple<AlVal, AlVal, AlVal> {
          if (al_is_null(pform)) {
            return std::make_tuple(true, nullptr, nullptr);
          } else {
            return xav_air_parse_params_loop(pform, nullptr);
          }
        }();
        if (al_is_null(ok_p)) {
          return std::make_tuple(nullptr, nullptr, nullptr, nullptr, nullptr, al_cat(fn_name, "/", bname, ": ", err_p));
        } else {
          const auto has_battrs = (al_is_pair(body0) &&
            al_is_pair(al_head(body0)) &&
            al_equal(xav_air_id(al_head(al_head(body0))), "attrs"));
          if (al_truthy(has_battrs) &&
            ((xav_list_len(al_head(body0)) < int64_t{1}) ||
              (!xav_air_clauses_proper_p(al_tail(al_head(body0)))))) {
            return std::make_tuple(nullptr, nullptr, nullptr, nullptr, nullptr, al_cat(fn_name, "/", bname, ": malformed block (attrs ...)"));
          } else {
            const auto is_hnd = al_if(al_truthy(has_battrs), [&]() { return xav_air_battrs_has_handler_p(al_tail(al_head(body0))); }, [&]() { return nullptr; });
            const auto all_val = xav_air_all_val_params_p(bparams);
            const auto body = al_if(al_truthy(has_battrs), [&]() { return al_tail(body0); }, [&]() { return body0; });
            const auto [ok_b, insts, term, err_b] = xav_air_parse_blk_body(body, {}, fn_name, bname);
            if (al_is_null(ok_b)) {
              return std::make_tuple(nullptr, nullptr, nullptr, nullptr, nullptr, err_b);
            } else {
              return xav_air_parse_blocks_loop(
                al_tail(forms),
                al_fx_add(bid, int64_t{1}),
                al_cons(al_list(bid, bname, bparams, insts, term), blks),
                al_put(b2i, bname, bid),
                al_put(b2a, bname, xav_list_len(bparams)),
                al_put(b2h, bname, al_cons(is_hnd, all_val)),
                fn_name
              );
            }
          }
        }
      }
    }
  }
}

/// Check all block targets in a block (terminator or embedded `(blk ...)` ops) & build succs/preds.
/// When `allow-omit-p` is true (`h.catch.enter` handler targets), the target must carry `(attrs handler)`
/// and an empty argument list is accepted only when every target block parameter has type `val`.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_air_check_tgt_list(std::vector<std::pair<std::string, std::vector<AlVal>>> tgts, XaiStrIntMap b2i, XaiStrIntMap b2a, XaiBlkMetaMap b2h, std::string fn_name, std::string bname, bool allow_omit_p, XaiIntList succs_acc) {
  if (al_list_empty(tgts)) {
    return std::make_tuple(true, al_reverse(succs_acc), nullptr);
  } else {
    const auto t1 = al_head(tgts);
    const auto tn = al_head(t1);
    const auto targs = al_tail(t1);
    if (!(al_has(b2i, tn))) {
      return std::make_tuple(nullptr, nullptr, al_cat(fn_name, "/", bname, ": branch/jump to non-existent block '", tn, "'"));
    } else {
      const auto hm = al_map_get_or(b2h, tn, al_cons(nullptr, nullptr));
      if (allow_omit_p && (!al_truthy(al_head(hm)))) {
        return std::make_tuple(nullptr, nullptr, al_cat(fn_name, "/", bname, ": h.catch.enter target '", tn, "' must carry (attrs handler)"));
      } else if ((!(allow_omit_p && al_is_null(targs) && al_truthy(al_tail(hm)))) &&
        (!(xav_list_len(targs) == al_get(b2a, tn)))) {
        return std::make_tuple(nullptr, nullptr, al_cat(fn_name, "/", bname, ": block arg arity mismatch to '", tn, "' (got ", al_str(xav_list_len(targs)), ", want ", al_str(al_get(b2a, tn)), ")"));
      } else {
        return xav_air_check_tgt_list(
          al_tail(tgts),
          b2i,
          b2a,
          b2h,
          fn_name,
          bname,
          allow_omit_p,
          al_cons(al_get(b2i, tn), succs_acc)
        );
      }
    }
  }
}

/// Extract all block-reference operands (e.g. exception/catch handler targets) embedded inside a block's non-terminator instructions.
[[nodiscard]] std::vector<std::pair<std::string, std::vector<AlVal>>> xav_air_collect_inst_blk_refs(std::vector<AlVal> insts, std::vector<std::pair<std::string, std::vector<AlVal>>> acc) {
  if (al_list_empty(insts)) {
    return acc;
  } else {
    return xav_air_collect_inst_blk_refs(
      al_tail(insts),
      xav_append_fast(
        xav_air_collect_blk_opnds_loop(al_nth(int64_t{2}, al_head(insts)), {}),
        acc
      )
    );
  }
}

/// Partition embedded `(blk ...)` operands in non-terminator instructions into `(catch-targets . other-targets)`.
[[nodiscard]] std::pair<std::vector<std::pair<std::string, std::vector<AlVal>>>, std::vector<std::pair<std::string, std::vector<AlVal>>>> xav_air_partition_inst_blk_refs(std::vector<AlVal> insts, std::vector<std::pair<std::string, std::vector<AlVal>>> hacc, std::vector<std::pair<std::string, std::vector<AlVal>>> oacc) {
  if (al_list_empty(insts)) {
    return std::pair<std::vector<std::pair<std::string, std::vector<AlVal>>>, std::vector<std::pair<std::string, std::vector<AlVal>>>>{hacc, oacc};
  } else {
    const auto ins = al_head(insts);
    const auto op = al_nth(int64_t{1}, ins);
    const auto refs = xav_air_collect_blk_opnds_loop(al_nth(int64_t{2}, ins), {});
    if (al_equal(op, "h.catch.enter")) {
      return xav_air_partition_inst_blk_refs(al_tail(insts), xav_append_fast(refs, hacc), oacc);
    } else {
      return xav_air_partition_inst_blk_refs(al_tail(insts), hacc, xav_append_fast(refs, oacc));
    }
  }
}

/// Validate every block's terminator and instruction block-references against `b2i`/`b2a`/`b2h` and build the CFG successor and predecessor maps.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xav_air_build_cfg_loop(std::vector<AlVal> blks, XaiStrIntMap b2i, XaiStrIntMap b2a, XaiBlkMetaMap b2h, std::string fn_name, XaiIntListMap succs_m, XaiIntListMap preds_m) {
  if (al_list_empty(blks)) {
    return std::make_tuple(true, succs_m, preds_m, nullptr);
  } else {
    const auto blk = al_head(blks);
    const auto bid = al_nth(int64_t{0}, blk);
    const auto bname = al_nth(int64_t{1}, blk);
    const auto insts = al_nth(int64_t{3}, blk);
    const auto term = al_nth(int64_t{4}, blk);
    const auto [ok_t, ttgts, _tv, err_t] = xav_air_term_info(term);
    if (al_is_null(ok_t)) {
      return std::make_tuple(nullptr, succs_m, preds_m, al_cat(fn_name, "/", bname, ": ", err_t));
    } else {
      const auto irefs = xav_air_partition_inst_blk_refs(insts, {}, {});
      const auto htgts = al_head(irefs);
      const auto otgts = al_tail(irefs);
      const auto [ok_s, sids1, err_s] = xav_air_check_tgt_list(
        xav_append_fast(ttgts, otgts),
        b2i,
        b2a,
        b2h,
        fn_name,
        bname,
        false,
        nullptr
      );
      if (al_is_null(ok_s)) {
        return std::make_tuple(nullptr, succs_m, preds_m, err_s);
      } else {
        const auto [ok_h, sids2, err_h] = xav_air_check_tgt_list(htgts, b2i, b2a, b2h, fn_name, bname, true, nullptr);
        if (al_is_null(ok_h)) {
          return std::make_tuple(nullptr, succs_m, preds_m, err_h);
        } else {
          const auto sids = xav_append_fast(sids1, sids2);
          const auto pm2 = xav_air_add_preds(sids, bid, preds_m);
          return xav_air_build_cfg_loop(
            al_tail(blks),
            b2i,
            b2a,
            b2h,
            fn_name,
            al_put(succs_m, bid, sids),
            pm2
          );
        }
      }
    }
  }
}

/// Record `from-b` as a CFG predecessor for each successor block ID in `sids`.
[[nodiscard]] XaiIntListMap xav_air_add_preds(XaiIntList sids, int64_t from_b, XaiIntListMap preds_m) {
  if (al_is_null(sids)) {
    return preds_m;
  } else {
    const auto sb = al_head(sids);
    const auto cur = al_map_get_or(preds_m, sb, nullptr);
    return xav_air_add_preds(al_tail(sids), from_b, al_put(preds_m, sb, al_cons(from_b, cur)));
  }
}

/// `small` minus the keys absent from the other dominator set `big`, reusing unchanged trie nodes: an unordered
/// zero-allocation traversal (map-fold), since a set intersection does not depend on the visiting order.
// local
[[nodiscard]] XaiIntSet xav_air_inter_set(XaiIntSet small, XaiIntSet big) {
  return al_map_fold([=](XaiIntSet acc, int64_t k, [[maybe_unused]] auto _v) -> XaiIntSet {
    if (al_has(big, k)) {
      return acc;
    } else {
      return al_del(acc, k);
    }
  }, small, small);
}

/// Intersect the smaller dominator set with the larger one without rebuilding it.
[[nodiscard]] XaiIntSet xav_air_map_inter(XaiIntSet a, XaiIntSet b) {
  if (al_eq(a, b)) {
    return a;
  } else if (al_len(a) <= al_len(b)) {
    return xav_air_inter_set(a, b);
  } else {
    return xav_air_inter_set(b, a);
  }
}

/// Initialize dominator sets for iterative dataflow: `{0}` for the entry block and the full reachable block set for all other blocks.
[[nodiscard]] XaiDomMap xav_air_init_dom_loop(XaiIntList rblks, XaiIntSet all_reach, XaiDomMap dom_m) {
  if (al_is_null(rblks)) {
    return dom_m;
  } else {
    const auto b = al_head(rblks);
    return xav_air_init_dom_loop(
      al_tail(rblks),
      all_reach,
      al_put(dom_m, b, al_if((b == int64_t{0}), [&]() { return al_put(AlMap{}, int64_t{0}, true); }, [&]() { return all_reach; }))
    );
  }
}

/// Intersect the current dominator sets of all reachable predecessors of a block during dominator analysis.
[[nodiscard]] AlVal xav_air_inter_preds(XaiIntList preds, XaiIntSet reach, XaiDomMap dom_m, auto acc) {
  if (al_is_null(preds)) {
    return acc;
  } else {
    const auto p = al_head(preds);
    if (!(al_has(reach, p))) {
      return xav_air_inter_preds(al_tail(preds), reach, dom_m, acc);
    } else {
      const auto dp = al_get(dom_m, p);
      return xav_air_inter_preds(
        al_tail(preds),
        reach,
        dom_m,
        al_if(al_is_null(acc), [&]() { return dp; }, [&]() { return xav_air_map_inter(al_narrow<XaiIntSet>(acc), dp); })
      );
    }
  }
}

/// Run one iterative dominator update pass over reachable blocks in RPO order and report whether any block's dominator set shrank.
[[nodiscard]] std::tuple<AlVal, AlVal> xav_air_dom_pass(XaiIntList rblks, XaiIntSet reach, XaiIntListMap preds_m, XaiDomMap dom_m, bool changed) {
  if (al_is_null(rblks)) {
    return std::make_tuple(dom_m, changed);
  } else {
    const auto b = al_head(rblks);
    if (b == int64_t{0}) {
      return xav_air_dom_pass(al_tail(rblks), reach, preds_m, dom_m, changed);
    } else {
      const auto inter = xav_air_inter_preds(
        al_narrow<XaiIntList>(al_map_get_or(preds_m, b, nullptr)),
        reach,
        dom_m,
        nullptr
      );
      const auto nd = al_put(al_if(al_is_null(inter), [&]() { return AlMap{}; }, [&]() { return inter; }), b, true);
      const auto od = al_get(dom_m, b);
      if (al_truthy(xav_set_eq_p(od, nd))) {
        return xav_air_dom_pass(al_tail(rblks), reach, preds_m, dom_m, changed);
      } else {
        return xav_air_dom_pass(al_tail(rblks), reach, preds_m, al_put(dom_m, b, nd), true);
      }
    }
  }
}

/// Iterative DFS to compute Reverse Postorder (RPO) over reachable blocks from entry 0.
/// Stack frame: (cons bid succs-rem). Returns (values rpo-list reach-map).
[[nodiscard]] std::tuple<AlVal, AlVal> xav_air_rpo_loop(std::vector<XaiRpoFrame> stk, XaiIntListMap succs_m, XaiIntSet vis, XaiIntList po) {
  if (al_list_empty(stk)) {
    return std::make_tuple(po, vis);
  } else {
    const auto top = al_head(stk);
    const auto b = al_head(top);
    const auto srem = al_tail(top);
    if (al_is_null(srem)) {
      return xav_air_rpo_loop(al_tail(stk), succs_m, vis, al_cons(b, po));
    } else {
      const auto s = al_head(srem);
      const auto stk1 = al_cons(al_cons(b, al_tail(srem)), al_tail(stk));
      if (al_has(vis, s)) {
        return xav_air_rpo_loop(stk1, succs_m, vis, po);
      } else {
        return xav_air_rpo_loop(
          al_cons(al_cons(s, al_map_get_or(succs_m, s, nullptr)), stk1),
          succs_m,
          al_put(vis, s, true),
          po
        );
      }
    }
  }
}

/// Iterate `xav-air-dom-pass` until the AIR CFG dominator sets converge or fail closed if the iteration bound is exhausted.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_air_dom_fixpt(XaiIntList rpo, XaiIntSet reach, XaiIntListMap preds_m, XaiDomMap dom_m, int64_t iters, std::string fn_name) {
  if (iters <= int64_t{0}) {
    return std::make_tuple(nullptr, dom_m, al_cat(fn_name, ": AIR dominator fixed-point did not converge"));
  } else {
    const auto [dm2, ch] = xav_air_dom_pass(rpo, reach, preds_m, dom_m, false);
    if (al_is_null(ch)) {
      return std::make_tuple(true, dm2, nullptr);
    } else {
      return xav_air_dom_fixpt(rpo, reach, preds_m, dm2, al_fx_sub(iters, int64_t{1}), fn_name);
    }
  }
}

/// Collect SSA defs across the function & reject duplicate defs.
/// Entry block params may mirror function params (exact same names).
/// Returns (values ok-p def-blk def-pos val-ty err)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> xav_air_reg_defs_loop(XaiStrPairList defs, int64_t bid, int64_t pos, XaiStrIntMap def_blk, XaiStrIntMap def_pos, XaiStrStrMap val_ty, std::string fn_name, XaiStrSet allow_dup_m) {
  if (al_is_null(defs)) {
    return std::make_tuple(true, def_blk, def_pos, val_ty, nullptr);
  } else {
    const auto d = al_head(defs);
    const auto nm = al_head(d);
    const auto ty = al_tail(d);
    if (al_has(def_blk, nm) && (!(al_has(allow_dup_m, nm)))) {
      return std::make_tuple(nullptr, def_blk, def_pos, val_ty, al_cat(fn_name, ": duplicate SSA definition of '", nm, "'"));
    } else {
      return xav_air_reg_defs_loop(
        al_tail(defs),
        bid,
        pos,
        al_put(def_blk, nm, bid),
        al_put(def_pos, nm, pos),
        al_put(val_ty, nm, ty),
        fn_name,
        allow_dup_m
      );
    }
  }
}

/// Register every instruction destination in a block into the SSA definition block/position/type maps, rejecting duplicate SSA definitions.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> xav_air_reg_insts_defs(std::vector<AlVal> insts, int64_t bid, int64_t idx, XaiStrIntMap def_blk, XaiStrIntMap def_pos, XaiStrStrMap val_ty, std::string fn_name) {
  if (al_list_empty(insts)) {
    return std::make_tuple(true, def_blk, def_pos, val_ty, nullptr);
  } else {
    const auto dsts = al_nth(int64_t{0}, al_head(insts));
    const auto [ok, db, dp, vt, err] = xav_air_reg_defs_loop(dsts, bid, idx, def_blk, def_pos, val_ty, fn_name, AlMap{});
    if (al_is_null(ok)) {
      return std::make_tuple(nullptr, db, dp, vt, err);
    } else {
      return xav_air_reg_insts_defs(
        al_tail(insts),
        bid,
        al_fx_add(idx, int64_t{1}),
        db,
        dp,
        vt,
        fn_name
      );
    }
  }
}

/// Register all block-parameter and instruction SSA definitions across a function (allowing entry block params to match function params).
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> xav_air_collect_all_defs(std::vector<AlVal> blks, XaiStrSet fn_params_m, XaiStrIntMap def_blk, XaiStrIntMap def_pos, XaiStrStrMap val_ty, std::string fn_name) {
  if (al_list_empty(blks)) {
    return std::make_tuple(true, def_blk, def_pos, val_ty, nullptr);
  } else {
    const auto blk = al_head(blks);
    const auto bid = al_nth(int64_t{0}, blk);
    const auto bparams = al_nth(int64_t{2}, blk);
    const auto insts = al_nth(int64_t{3}, blk);
    const auto allow_m = al_if((bid == int64_t{0}), [&]() { return fn_params_m; }, [&]() { return AlMap{}; });
    const auto [ok1, db1, dp1, vt1, e1] = xav_air_reg_defs_loop(
      bparams,
      bid,
      int64_t{-1},
      def_blk,
      def_pos,
      val_ty,
      fn_name,
      allow_m
    );
    if (al_is_null(ok1)) {
      return std::make_tuple(nullptr, db1, dp1, vt1, e1);
    } else {
      const auto [ok2, db2, dp2, vt2, e2] = xav_air_reg_insts_defs(insts, bid, int64_t{0}, db1, dp1, vt1, fn_name);
      if (al_is_null(ok2)) {
        return std::make_tuple(nullptr, db2, dp2, vt2, e2);
      } else {
        return xav_air_collect_all_defs(al_tail(blks), fn_params_m, db2, dp2, vt2, fn_name);
      }
    }
  }
}

/// Check strict dominance of every SSA variable use in reachable blocks
[[nodiscard]] AlVal xav_air_check_uses_list(XaiStrList vars, int64_t bid, int64_t pos, XaiIntSet dom_b, XaiStrIntMap def_blk, XaiStrIntMap def_pos, std::string fn_name, std::string bname) {
  if (al_is_null(vars)) {
    return nullptr;
  } else {
    const auto v = al_head(vars);
    if (!(al_has(def_blk, v))) {
      return al_cat(fn_name, "/", bname, ": use of undefined SSA value '", v, "'");
    } else {
      const auto db = al_get(def_blk, v);
      const auto dp = al_get(def_pos, v);
      if ((db == bid) && (dp < pos)) {
        return xav_air_check_uses_list(
          al_tail(vars),
          bid,
          pos,
          dom_b,
          def_blk,
          def_pos,
          fn_name,
          bname
        );
      } else if ((!(db == bid)) && al_has(dom_b, db)) {
        return xav_air_check_uses_list(
          al_tail(vars),
          bid,
          pos,
          dom_b,
          def_blk,
          def_pos,
          fn_name,
          bname
        );
      } else {
        return al_cat(fn_name, "/", bname, ": non-dominating SSA use of '", v, "' (defined in blk#", al_str(db), ")");
      }
    }
  }
}

/// Verify that every SSA variable used by each instruction in a block is strictly dominated by its definition.
[[nodiscard]] AlVal xav_air_check_blk_dom_insts(std::vector<AlVal> insts, int64_t bid, int64_t idx, XaiIntSet dom_b, XaiStrIntMap def_blk, XaiStrIntMap def_pos, std::string fn_name, std::string bname) {
  if (al_list_empty(insts)) {
    return nullptr;
  } else {
    const auto ins = al_head(insts);
    const auto uvs = al_if(al_equal(al_nth(int64_t{1}, ins), "l.fence"), [&]() { return nullptr; }, [&]() { return xav_air_opnds_vars_loop(al_nth(int64_t{2}, ins), nullptr); });
    const auto e1 = xav_air_check_uses_list(uvs, bid, idx, dom_b, def_blk, def_pos, fn_name, bname);
    if (!al_is_null(e1)) {
      return e1;
    } else {
      return xav_air_check_blk_dom_insts(
        al_tail(insts),
        bid,
        al_fx_add(idx, int64_t{1}),
        dom_b,
        def_blk,
        def_pos,
        fn_name,
        bname
      );
    }
  }
}

/// Verify strict SSA dominance for all instruction and terminator uses across every reachable block in an AIR function.
[[nodiscard]] AlVal xav_air_check_all_dom(std::vector<AlVal> blks, XaiIntSet reach, XaiDomMap dom_m, XaiStrIntMap def_blk, XaiStrIntMap def_pos, std::string fn_name) {
  if (al_list_empty(blks)) {
    return nullptr;
  } else {
    const auto blk = al_head(blks);
    const auto bid = al_nth(int64_t{0}, blk);
    const auto bname = al_nth(int64_t{1}, blk);
    const auto insts = al_nth(int64_t{3}, blk);
    const auto term = al_nth(int64_t{4}, blk);
    if (!(al_has(reach, bid))) {
      return xav_air_check_all_dom(al_tail(blks), reach, dom_m, def_blk, def_pos, fn_name);
    } else {
      const auto dom_b = al_get(dom_m, bid);
      const auto e1 = xav_air_check_blk_dom_insts(
        insts,
        bid,
        int64_t{0},
        dom_b,
        def_blk,
        def_pos,
        fn_name,
        bname
      );
      if (!al_is_null(e1)) {
        return e1;
      } else {
        const auto [_ok, _tgts, tvs, _et] = xav_air_term_info(term);
        const auto e2 = xav_air_check_uses_list(
          tvs,
          bid,
          int64_t{1000000},
          dom_b,
          def_blk,
          def_pos,
          fn_name,
          bname
        );
        if (!al_is_null(e2)) {
          return e2;
        } else {
          return xav_air_check_all_dom(al_tail(blks), reach, dom_m, def_blk, def_pos, fn_name);
        }
      }
    }
  }
}

/// These operations safepoint independently of their operands, attributes and callees.
// local
[[nodiscard]] bool xav_air_op_always_sp_p(std::string op) {
  return (al_equal(op, "call.clo") ||
    al_equal(op, "h.mv.call") ||
    al_equal(op, "tailcall.clo") ||
    al_equal(op, "call.ext") ||
    al_equal(op, "l.alloc") ||
    al_equal(op, "l.alloc.fill") ||
    al_equal(op, "h.cons") ||
    al_equal(op, "h.clo.new") ||
    al_equal(op, "h.add") ||
    al_equal(op, "h.sub") ||
    al_equal(op, "h.mul") ||
    al_equal(op, "h.div") ||
    al_equal(op, "h.mod") ||
    al_equal(op, "h.f64.box") ||
    al_equal(op, "h.map.put") ||
    al_equal(op, "h.map.put.reuse") ||
    al_equal(op, "h.rev.reuse") ||
    al_equal(op, "h.str.cat") ||
    al_equal(op, "h.struct.new") ||
    al_equal(op, "h.vec.new") ||
    al_equal(op, "h.vec.set") ||
    al_equal(op, "h.vec.set.reuse") ||
    al_equal(op, "h.arena.exit") ||
    al_equal(op, "h.catch.exit"));
}

/// Classify safepointing AIR instructions (matches src/xa_air.aln xa-air-v-is-safepoint-p for the unprivileged modules
/// alien-ir-verify accepts: a `nogc` attribute is honored only in privileged modules, so every call.rt is a safepoint).
[[nodiscard]] bool xav_air_inst_is_safepoint_p(std::vector<AlVal> ins, XaiStrSet fn_eff_map) {
  const auto op = al_nth(int64_t{1}, ins);
  const auto args = al_nth(int64_t{2}, ins);
  const auto cls = al_nth(int64_t{3}, ins);
  if (al_equal(op, "call") || al_equal(op, "call.u")) {
    const auto c0 = al_list_head_or(args, nullptr);
    if (al_is_pair(c0) && al_equal(xav_air_id(al_head(c0)), "sym") && al_is_pair(al_tail(c0))) {
      const auto cn = xav_air_id(al_nth(int64_t{1}, c0));
      if ((!al_is_null(cn)) && al_has(fn_eff_map, cn)) {
        return (al_truthy(al_get(fn_eff_map, cn)) || xav_air_clauses_has_attr_p(cls, "safepoint"));
      } else {
        return true;
      }
    } else {
      return true;
    }
  } else if (al_equal(op, "call.clo") ||
    al_equal(op, "h.mv.call") ||
    al_equal(op, "call.rt") ||
    al_equal(op, "call.ext")) {
    return true;
  } else if (al_equal(op, "call.ext.raw")) {
    return false;
  } else {
    return xav_air_op_always_sp_p(op);
  }
}

/// Return true when an AIR opcode is any call instruction (`call`, `call.u`, `call.clo`, `call.rt`, `call.ext`, `call.ext.raw`, `h.mv.call`) subject to Rule P1 call-argument checks.
[[nodiscard]] bool xav_air_is_any_call_p(std::string op) {
  return (al_equal(op, "call") ||
    al_equal(op, "call.u") ||
    al_equal(op, "call.clo") ||
    al_equal(op, "call.rt") ||
    al_equal(op, "call.ext") ||
    al_equal(op, "call.ext.raw") ||
    al_equal(op, "h.mv.call"));
}

/// Rule P1 + Alloc->Init->Tag Forward CFG Dataflow
/// State at each block: (list defd-ptrs poisoned-ptrs untagged-allocs)
[[nodiscard]] AlVal xav_air_p1_check_poisoned(XaiStrList vars, XaiStrSet pois, std::string fn_name, std::string bname) {
  if (al_is_null(vars)) {
    return nullptr;
  } else if (al_has(pois, al_head(vars))) {
    return al_cat(fn_name, "/", bname, ": Rule P1 violation: derived ptr '", al_head(vars), "' used after safepoint");
  } else {
    return xav_air_p1_check_poisoned(al_tail(vars), pois, fn_name, bname);
  }
}

/// Enforce Rule P1 by rejecting any live raw heap `ptr` passed directly as an argument to a safepointing call or tailcall.
[[nodiscard]] AlVal xav_air_p1_check_call_args(XaiStrList vars, XaiStrSet defd, std::string op, std::string fn_name, std::string bname) {
  if (al_is_null(vars)) {
    return nullptr;
  } else if (al_has(defd, al_head(vars))) {
    return al_cat(fn_name, "/", bname, ": Rule P1 violation: live heap ptr '", al_head(vars), "' passed to safepointing ", op);
  } else {
    return xav_air_p1_check_call_args(al_tail(vars), defd, op, fn_name, bname);
  }
}

/// Record newly defined heap `ptr` results (excluding stack `l.alloca`) in `defd` and mark `l.alloc`/`l.alloc.fill` pointers as untagged until `l.tag`.
[[nodiscard]] std::pair<XaiStrSet, XaiStrSet> xav_air_p1_add_dsts(XaiStrPairList dsts, std::string op, XaiStrSet defd, XaiStrSet untag) {
  if (al_is_null(dsts)) {
    return std::pair<XaiStrSet, XaiStrSet>{defd, untag};
  } else {
    const auto d = al_head(dsts);
    const auto nm = al_head(d);
    const auto ty = al_tail(d);
    const auto is_ptr = (al_equal(ty, "ptr") && (!(al_equal(op, "l.alloca"))));
    const auto is_alloc = (al_equal(op, "l.alloc") || al_equal(op, "l.alloc.fill"));
    return xav_air_p1_add_dsts(
      al_tail(dsts),
      op,
      al_if(al_truthy(is_ptr), [&]() { return al_put(defd, nm, true); }, [&]() { return defd; }),
      al_if((al_truthy(is_ptr) && al_truthy(is_alloc)), [&]() { return al_put(untag, nm, true); }, [&]() { return untag; })
    );
  }
}

/// Abstractly step a block's instructions for Rule P1 and Alloc-Init-Tag: reject poisoned ptr uses, ptr call args, and untagged allocs at safepoints, poisoning live ptrs on GC.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_air_p1_step_insts(std::vector<AlVal> insts, XaiStrSet defd, XaiStrSet pois, XaiStrSet untag, XaiStrSet fn_eff_map, std::string fn_name, std::string bname) {
  if (al_list_empty(insts)) {
    return std::make_tuple(true, al_list(defd, pois, untag), nullptr);
  } else {
    const auto ins = al_head(insts);
    const auto dsts = al_nth(int64_t{0}, ins);
    const auto op = al_nth(int64_t{1}, ins);
    const auto args = al_nth(int64_t{2}, ins);
    const auto sp_p = (((al_len(defd) > int64_t{0}) || (al_len(untag) > int64_t{0})) &&
      xav_air_inst_is_safepoint_p(ins, fn_eff_map));
    const auto check_call = al_and(
      sp_p,
      [&]() -> AlVal {
        return (xav_air_is_any_call_p(op) && (al_len(defd) > int64_t{0}));
      }
    );
    const auto uvs = al_if((al_truthy(check_call) || (al_len(pois) > int64_t{0})), [&]() { return xav_air_opnds_vars_loop(args, nullptr); }, [&]() { return nullptr; });
    const auto e1 = xav_air_p1_check_poisoned(uvs, pois, fn_name, bname);
    if (!al_is_null(e1)) {
      return std::make_tuple(nullptr, nullptr, e1);
    } else {
      const auto e2 = al_if(al_truthy(check_call), [&]() { return xav_air_p1_check_call_args(uvs, defd, op, fn_name, bname); }, [&]() { return nullptr; });
      if (!al_is_null(e2)) {
        return std::make_tuple(nullptr, nullptr, e2);
      } else if (al_truthy(sp_p) && (al_len(untag) > int64_t{0})) {
        return std::make_tuple(nullptr, nullptr, al_cat(fn_name, "/", bname, ": Alloc-Init-Tag violation: untagged l.alloc ptr '", al_head(al_map_keys(untag)), "' live at safepoint ", op));
      } else {
        const auto untag1 = [&]() -> AlVal {
          if (al_equal(op, "l.tag") && al_is_pair(args) && al_is_sym(al_head(args))) {
            const auto vn = al_str(al_head(args));
            if (al_has(untag, vn)) {
              return al_del(untag, vn);
            } else {
              return untag;
            }
          } else {
            return untag;
          }
        }();
        const auto pois1 = al_if(al_truthy(sp_p), [&]() { return xav_map_union(pois, defd); }, [&]() { return pois; });
        const auto pois2 = xav_air_p1_del_dsts(dsts, pois1);
        const auto defd1 = al_if(al_truthy(sp_p), [&]() { return AlMap{}; }, [&]() { return defd; });
        const auto du2 = xav_air_p1_add_dsts(dsts, op, defd1, untag1);
        return xav_air_p1_step_insts(
          al_tail(insts),
          al_head(du2),
          pois2,
          al_tail(du2),
          fn_eff_map,
          fn_name,
          bname
        );
      }
    }
  }
}

/// Clear poison bits for SSA names being freshly (re)defined by an instruction or block parameter list.
[[nodiscard]] XaiStrSet xav_air_p1_del_dsts(XaiStrPairList dsts, XaiStrSet pois) {
  if (al_is_null(dsts)) {
    return pois;
  } else {
    const auto nm = al_head(al_head(dsts));
    return xav_air_p1_del_dsts(
      al_tail(dsts),
      al_if(al_has(pois, nm), [&]() { return al_del(pois, nm); }, [&]() { return pois; })
    );
  }
}

/// Join two Rule P1 abstract states at a CFG merge by unioning their live-ptr, poisoned-ptr, and untagged-alloc sets.
[[nodiscard]] XaiP1State xav_air_p1_st_merge(XaiP1State s1, XaiP1State s2) {
  return al_list(
    xav_map_union(al_nth(int64_t{0}, s1), al_nth(int64_t{0}, s2)),
    xav_map_union(al_nth(int64_t{1}, s1), al_nth(int64_t{1}, s2)),
    xav_map_union(al_nth(int64_t{2}, s1), al_nth(int64_t{2}, s2))
  );
}

/// Check exact equality of two Rule P1 3-set abstract states to detect fixed-point convergence.
[[nodiscard]] bool xav_air_p1_st_eq_p(XaiP1State s1, XaiP1State s2) {
  return (al_truthy(xav_set_eq_p(al_nth(int64_t{0}, s1), al_nth(int64_t{0}, s2))) &&
    al_truthy(xav_set_eq_p(al_nth(int64_t{1}, s1), al_nth(int64_t{1}, s2))) &&
    al_truthy(xav_set_eq_p(al_nth(int64_t{2}, s1), al_nth(int64_t{2}, s2))));
}

/// Insert any `ptr`-typed block parameters into the active live-heap-pointer set at block entry.
[[nodiscard]] XaiStrSet xav_air_p1_add_param_ptrs(XaiStrPairList bparams, XaiStrSet defd) {
  if (al_is_null(bparams)) {
    return defd;
  } else {
    const auto p = al_head(bparams);
    return xav_air_p1_add_param_ptrs(
      al_tail(bparams),
      al_if(al_equal(al_tail(p), "ptr"), [&]() { return al_put(defd, al_head(p), true); }, [&]() { return defd; })
    );
  }
}

/// Propagate a block's Rule P1 exit state into successor blocks (poisoning live ptrs along exception-handler edges) and enqueue changed successors.
[[nodiscard]] std::tuple<AlVal, AlVal> xav_air_p1_prop_succs(XaiIntList sids, XaiP1State out_st, bool is_handler_p, XaiP1StateMap in_m, XaiIntList wl) {
  if (al_is_null(sids)) {
    return std::make_tuple(in_m, wl);
  } else {
    const auto sb = al_head(sids);
    const auto est = [&]() -> AlVal {
      if (is_handler_p) {
        return al_list(
          AlMap{},
          xav_map_union(al_nth(int64_t{1}, out_st), al_nth(int64_t{0}, out_st)),
          al_nth(int64_t{2}, out_st)
        );
      } else {
        return out_st;
      }
    }();
    if (!(al_has(in_m, sb))) {
      return xav_air_p1_prop_succs(
        al_tail(sids),
        out_st,
        is_handler_p,
        al_put(in_m, sb, est),
        al_cons(sb, wl)
      );
    } else {
      const auto old = al_get(in_m, sb);
      const auto mrg = xav_air_p1_st_merge(old, est);
      if (xav_air_p1_st_eq_p(old, mrg)) {
        return xav_air_p1_prop_succs(al_tail(sids), out_st, is_handler_p, in_m, wl);
      } else {
        return xav_air_p1_prop_succs(
          al_tail(sids),
          out_st,
          is_handler_p,
          al_put(in_m, sb, mrg),
          al_cons(sb, wl)
        );
      }
    }
  }
}

/// Determine whether an AIR terminator (`tailcall*`) can trigger GC using transitive callee effects and explicit
/// `safepoint` attributes; as for call.rt, a `nogc` tailcall.rt still safepoints in an unprivileged module.
[[nodiscard]] bool xav_air_term_is_safepoint_p(std::vector<AlVal> term, XaiStrSet fn_eff_map) {
  const auto op = al_nth(int64_t{1}, term);
  const auto args = al_nth(int64_t{2}, term);
  const auto cls = al_nth(int64_t{3}, term);
  if (al_equal(op, "tailcall") || al_equal(op, "tailcall.u")) {
    const auto c0 = al_list_head_or(args, nullptr);
    if (al_is_pair(c0) && al_equal(xav_air_id(al_head(c0)), "sym") && al_is_pair(al_tail(c0))) {
      const auto cn = xav_air_id(al_nth(int64_t{1}, c0));
      if ((!al_is_null(cn)) && al_has(fn_eff_map, cn)) {
        return (al_truthy(al_get(fn_eff_map, cn)) || xav_air_clauses_has_attr_p(cls, "safepoint"));
      } else {
        return true;
      }
    } else {
      return true;
    }
  } else if (al_equal(op, "tailcall.clo") || al_equal(op, "tailcall.rt")) {
    return true;
  } else {
    return false;
  }
}

/// Worklist step budget for the Rule P1 dataflow of an `nblks`-block function holding `nptr` ptr-typed values. The
/// union lattice is monotone (a block's in-state grows at most 3 x `nptr` times), so the budget only guards against
/// runaway input: per block, the larger of 64 visits (a 1047-block recv-match-heavy `xa-cli-main` converges in about
/// 25k) and 2 + 3 x `nptr`, instead of a flat 20000 that falsely rejected valid large functions.
[[nodiscard]] int64_t xav_air_p1_step_bound(int64_t nblks, int64_t nptr) {
  const auto per = al_fx_add(int64_t{2}, al_fx_mul(int64_t{3}, nptr));
  return al_fx_add(int64_t{20000}, al_fx_mul(nblks, al_if((per > int64_t{64}), [&]() { return per; }, [&]() { return int64_t{64}; })));
}

/// Worklist dataflow driver verifying Rule P1 and Alloc-Init-Tag across all reachable blocks, terminators, and handler edges of an AIR function.
[[nodiscard]] AlVal xav_air_p1_wl_loop(XaiIntList wl, XaiInstMap blk_m, XaiStrIntMap b2i, XaiStrSet fn_eff_map, XaiP1StateMap in_m, std::string fn_name, int64_t steps) {
  if (al_is_null(wl)) {
    return nullptr;
  } else if (steps <= int64_t{0}) {
    return al_cat(fn_name, ": AIR P1 fixed-point exceeded iteration bound");
  } else {
    const auto bid = al_head(wl);
    const auto rem = al_tail(wl);
    const auto blk = al_get(blk_m, bid);
    const auto bname = al_nth(int64_t{1}, blk);
    const auto bparams = al_nth(int64_t{2}, blk);
    const auto insts = al_nth(int64_t{3}, blk);
    const auto term = al_nth(int64_t{4}, blk);
    const auto ist = al_get(in_m, bid);
    const auto defd0 = xav_air_p1_add_param_ptrs(bparams, al_nth(int64_t{0}, ist));
    const auto pois0 = xav_air_p1_del_dsts(bparams, al_nth(int64_t{1}, ist));
    const auto [ok_s, out_st, err_s] = xav_air_p1_step_insts(
      insts,
      defd0,
      pois0,
      al_nth(int64_t{2}, ist),
      fn_eff_map,
      fn_name,
      bname
    );
    if (al_is_null(ok_s)) {
      return err_s;
    } else {
      const auto [_ok, ttgts, tvs, _et] = xav_air_term_info(term);
      const auto e_tv = xav_air_p1_check_poisoned(tvs, al_nth(int64_t{1}, out_st), fn_name, bname);
      const auto t_sp = xav_air_term_is_safepoint_p(term, fn_eff_map);
      const auto e_tc = [&]() -> AlVal {
        if (!al_is_null(e_tv)) {
          return e_tv;
        } else if (!al_truthy(t_sp)) {
          return nullptr;
        } else if (!(al_is_null(xav_air_p1_check_call_args(
          tvs,
          al_nth(int64_t{0}, out_st),
          al_nth(int64_t{1}, term),
          fn_name,
          bname
        )))) {
          return xav_air_p1_check_call_args(
            tvs,
            al_nth(int64_t{0}, out_st),
            al_nth(int64_t{1}, term),
            fn_name,
            bname
          );
        } else if (al_len(al_nth(int64_t{2}, out_st)) > int64_t{0}) {
          return al_cat(fn_name, "/", bname, ": Alloc-Init-Tag violation: untagged l.alloc ptr '", al_head(al_map_keys(al_nth(int64_t{2}, out_st))), "' live at safepointing ", al_nth(int64_t{1}, term));
        } else {
          return nullptr;
        }
      }();
      if (!al_is_null(e_tc)) {
        return e_tc;
      } else {
        const auto tsids = xav_air_tgts_to_ids(ttgts, b2i, nullptr);
        const auto hsids = xav_air_tgts_to_ids(xav_air_collect_inst_blk_refs(insts, {}), b2i, nullptr);
        const auto [im1, wl1] = xav_air_p1_prop_succs(tsids, out_st, false, in_m, rem);
        const auto [im2, wl2] = xav_air_p1_prop_succs(hsids, out_st, true, im1, wl1);
        return xav_air_p1_wl_loop(
          wl2,
          blk_m,
          b2i,
          fn_eff_map,
          im2,
          fn_name,
          al_fx_sub(steps, int64_t{1})
        );
      }
    }
  }
}

/// Map a list of `(block-name . args)` edge targets to their numeric block IDs via `b2i`.
[[nodiscard]] XaiIntList xav_air_tgts_to_ids(std::vector<std::pair<std::string, std::vector<AlVal>>> tgts, XaiStrIntMap b2i, XaiIntList acc) {
  if (al_list_empty(tgts)) {
    return al_reverse(acc);
  } else {
    return xav_air_tgts_to_ids(
      al_tail(tgts),
      b2i,
      al_cons(al_get(b2i, al_head(al_head(tgts))), acc)
    );
  }
}

/// Build a block-ID-to-block-record lookup map for O(1) block access during worklist verification.
[[nodiscard]] XaiInstMap xav_air_index_blks_m(std::vector<AlVal> blks, XaiInstMap m) {
  if (al_list_empty(blks)) {
    return m;
  } else {
    return xav_air_index_blks_m(
      al_tail(blks),
      al_put(m, al_nth(int64_t{0}, al_head(blks)), al_head(blks))
    );
  }
}

/// Count the SSA values declared `ptr` (an unordered map-fold: a count needs no sorted key list). The P1 merge only
/// unions the live, poisoned and untagged sets (all ptr names), so each block's in-state grows at most 3x this many
/// times: the worklist budget scales with it.
[[nodiscard]] int64_t xav_air_count_ptr_vals(XaiStrStrMap val_ty) {
  return al_map_fold([=](int64_t acc, [[maybe_unused]] auto _k, auto v) -> int64_t {
    if (al_equal(v, "ptr")) {
      return al_fx_add(acc, int64_t{1});
    } else {
      return acc;
    }
  }, int64_t{0}, val_ty);
}

/// AIR op table mirrored from xa-air-op-info (src/xa_air.aln): (name min-args max-args privileged-p); max -1 = unbounded.
/// One deliberate difference: the C calls call.ext and call.ext.raw (privileged in the compiler, whose FFI lowering
/// marks its module privileged) are admitted with the C callee trusted, typed by xav-air-ext-call-typing-err.
[[nodiscard]] std::vector<AlVal> xav_air_op_rows() {
  return sexp(
    sexp("h.fx.add", int64_t{2}, int64_t{2}, nullptr),
    sexp("h.fx.sub", int64_t{2}, int64_t{2}, nullptr),
    sexp("h.fx.mul", int64_t{2}, int64_t{2}, nullptr),
    sexp("h.fx.div", int64_t{2}, int64_t{2}, nullptr),
    sexp("h.fx.mod", int64_t{2}, int64_t{2}, nullptr),
    sexp("h.fx.and", int64_t{2}, int64_t{2}, nullptr),
    sexp("h.fx.or", int64_t{2}, int64_t{2}, nullptr),
    sexp("h.fx.xor", int64_t{2}, int64_t{2}, nullptr),
    sexp("h.fx.shl", int64_t{2}, int64_t{2}, nullptr),
    sexp("h.fx.shr", int64_t{2}, int64_t{2}, nullptr),
    sexp("h.fx.eq", int64_t{2}, int64_t{2}, nullptr),
    sexp("h.fx.lt", int64_t{2}, int64_t{2}, nullptr),
    sexp("h.fx.le", int64_t{2}, int64_t{2}, nullptr),
    sexp("h.fx.gt", int64_t{2}, int64_t{2}, nullptr),
    sexp("h.fx.ge", int64_t{2}, int64_t{2}, nullptr),
    sexp("h.const", int64_t{1}, int64_t{1}, nullptr),
    sexp("h.check", int64_t{2}, int64_t{2}, nullptr),
    sexp("h.cons", int64_t{2}, int64_t{2}, nullptr),
    sexp("h.car", int64_t{1}, int64_t{1}, nullptr),
    sexp("h.cdr", int64_t{1}, int64_t{1}, nullptr),
    sexp("h.clo.new", int64_t{1}, int64_t{-1}, nullptr),
    sexp("h.catch.enter", int64_t{1}, int64_t{1}, nullptr),
    sexp("h.catch.exit", int64_t{0}, int64_t{-1}, nullptr),
    sexp("h.catch-ret", int64_t{0}, int64_t{-1}, nullptr),
    sexp("h.case", int64_t{2}, int64_t{-1}, nullptr),
    sexp("h.add", int64_t{2}, int64_t{2}, nullptr),
    sexp("h.arena.enter", int64_t{0}, int64_t{0}, nullptr),
    sexp("h.arena.exit", int64_t{1}, int64_t{-1}, nullptr),
    sexp("h.div", int64_t{2}, int64_t{2}, nullptr),
    sexp("h.eq", int64_t{2}, int64_t{2}, nullptr),
    sexp("h.equal", int64_t{2}, int64_t{2}, nullptr),
    sexp("h.f64.box", int64_t{1}, int64_t{1}, nullptr),
    sexp("h.f64.unbox", int64_t{1}, int64_t{1}, nullptr),
    sexp("h.fuel", int64_t{0}, int64_t{1}, nullptr),
    sexp("h.ge", int64_t{2}, int64_t{2}, nullptr),
    sexp("h.gt", int64_t{2}, int64_t{2}, nullptr),
    sexp("h.is", int64_t{2}, int64_t{2}, nullptr),
    sexp("h.le", int64_t{2}, int64_t{2}, nullptr),
    sexp("h.lt", int64_t{2}, int64_t{2}, nullptr),
    sexp("h.mul", int64_t{2}, int64_t{2}, nullptr),
    sexp("h.mod", int64_t{2}, int64_t{2}, nullptr),
    sexp("h.map.get", int64_t{2}, int64_t{2}, nullptr),
    sexp("h.map.put", int64_t{3}, int64_t{3}, nullptr),
    sexp("h.map.put.reuse", int64_t{3}, int64_t{3}, nullptr),
    sexp("h.mv.call", int64_t{1}, int64_t{-1}, nullptr),
    sexp("h.null?", int64_t{1}, int64_t{1}, nullptr),
    sexp("h.num.eq", int64_t{2}, int64_t{2}, nullptr),
    sexp("h.ne", int64_t{2}, int64_t{2}, nullptr),
    sexp("h.refine", int64_t{2}, int64_t{2}, nullptr),
    sexp("h.rev.reuse", int64_t{1}, int64_t{2}, nullptr),
    sexp("h.sub", int64_t{2}, int64_t{2}, nullptr),
    sexp("h.str.len", int64_t{1}, int64_t{1}, nullptr),
    sexp("h.str.byte", int64_t{2}, int64_t{2}, nullptr),
    sexp("h.str.cat", int64_t{2}, int64_t{-1}, nullptr),
    sexp("h.struct.new", int64_t{1}, int64_t{-1}, nullptr),
    sexp("h.struct.get", int64_t{2}, int64_t{3}, nullptr),
    sexp("h.vec.new", int64_t{0}, int64_t{-1}, nullptr),
    sexp("h.vec.ref", int64_t{2}, int64_t{2}, nullptr),
    sexp("h.vec.len", int64_t{1}, int64_t{1}, nullptr),
    sexp("h.vec.set", int64_t{3}, int64_t{3}, nullptr),
    sexp("h.vec.set.reuse", int64_t{3}, int64_t{3}, nullptr),
    sexp("l.add", int64_t{2}, int64_t{2}, nullptr),
    sexp("l.add.ovf", int64_t{2}, int64_t{2}, nullptr),
    sexp("l.add.c", int64_t{2}, int64_t{2}, nullptr),
    sexp("l.and", int64_t{2}, int64_t{2}, nullptr),
    sexp("l.alloc", int64_t{2}, int64_t{2}, nullptr),
    sexp("l.alloc.fill", int64_t{3}, int64_t{3}, nullptr),
    sexp("l.addr", int64_t{1}, int64_t{1}, nullptr),
    sexp("l.alloca", int64_t{1}, int64_t{1}, true),
    sexp("l.bitcast", int64_t{1}, int64_t{2}, nullptr),
    sexp("l.bswap", int64_t{1}, int64_t{1}, nullptr),
    sexp("l.cas", int64_t{5}, int64_t{5}, nullptr),
    sexp("l.clz", int64_t{1}, int64_t{1}, nullptr),
    sexp("l.ctz", int64_t{1}, int64_t{1}, nullptr),
    sexp("l.cycles", int64_t{0}, int64_t{0}, nullptr),
    sexp("l.clo.self", int64_t{0}, int64_t{0}, nullptr),
    sexp("l.cpu.has", int64_t{1}, int64_t{1}, nullptr),
    sexp("l.cvt.i64.f64", int64_t{1}, int64_t{1}, nullptr),
    sexp("l.cvt.f64.i64", int64_t{1}, int64_t{1}, nullptr),
    sexp("l.cvt.f32.f64", int64_t{1}, int64_t{1}, nullptr),
    sexp("l.cvt.f64.f32", int64_t{1}, int64_t{1}, nullptr),
    sexp("l.eq", int64_t{2}, int64_t{2}, nullptr),
    sexp("l.fadd", int64_t{2}, int64_t{2}, nullptr),
    sexp("l.fsub", int64_t{2}, int64_t{2}, nullptr),
    sexp("l.fmul", int64_t{2}, int64_t{2}, nullptr),
    sexp("l.fdiv", int64_t{2}, int64_t{2}, nullptr),
    sexp("l.fsqrt", int64_t{1}, int64_t{1}, nullptr),
    sexp("l.ffloor", int64_t{1}, int64_t{1}, nullptr),
    sexp("l.fceil", int64_t{1}, int64_t{1}, nullptr),
    sexp("l.ftrunc", int64_t{1}, int64_t{1}, nullptr),
    sexp("l.fma", int64_t{3}, int64_t{3}, nullptr),
    sexp("l.fmsub", int64_t{3}, int64_t{3}, nullptr),
    sexp("l.fmin", int64_t{2}, int64_t{2}, nullptr),
    sexp("l.fmax", int64_t{2}, int64_t{2}, nullptr),
    sexp("l.fcmp", int64_t{2}, int64_t{3}, nullptr),
    sexp("l.fence", int64_t{0}, int64_t{1}, nullptr),
    sexp("l.fp.get", int64_t{0}, int64_t{0}, true),
    sexp("l.fix.word", int64_t{1}, int64_t{1}, nullptr),
    sexp("l.ge", int64_t{2}, int64_t{2}, nullptr),
    sexp("l.gt", int64_t{2}, int64_t{2}, nullptr),
    sexp("l.hp.get", int64_t{0}, int64_t{0}, true),
    sexp("l.hp.set", int64_t{1}, int64_t{1}, true),
    sexp("l.hl.get", int64_t{0}, int64_t{0}, true),
    sexp("l.hl.set", int64_t{1}, int64_t{1}, true),
    sexp("l.i64.to.ptr", int64_t{1}, int64_t{1}, true),
    sexp("l.icache.flush", int64_t{2}, int64_t{2}, true),
    sexp("l.isa", int64_t{0}, int64_t{4}, true),
    sexp("l.le", int64_t{2}, int64_t{2}, nullptr),
    sexp("l.lt", int64_t{2}, int64_t{2}, nullptr),
    sexp("l.load", int64_t{3}, int64_t{3}, nullptr),
    sexp("l.load.imm", int64_t{3}, int64_t{3}, nullptr),
    sexp("l.load.vol", int64_t{3}, int64_t{3}, nullptr),
    sexp("l.loadx", int64_t{4}, int64_t{5}, nullptr),
    sexp("l.load.acq", int64_t{3}, int64_t{3}, nullptr),
    sexp("l.load.sc", int64_t{3}, int64_t{3}, nullptr),
    sexp("l.memcpy", int64_t{3}, int64_t{3}, nullptr),
    sexp("l.memset", int64_t{3}, int64_t{3}, nullptr),
    sexp("l.mul", int64_t{2}, int64_t{2}, nullptr),
    sexp("l.mul.ovf", int64_t{2}, int64_t{2}, nullptr),
    sexp("l.mulh", int64_t{2}, int64_t{2}, nullptr),
    sexp("l.ne", int64_t{2}, int64_t{2}, nullptr),
    sexp("l.neg", int64_t{1}, int64_t{1}, nullptr),
    sexp("l.not", int64_t{1}, int64_t{1}, nullptr),
    sexp("l.or", int64_t{2}, int64_t{2}, nullptr),
    sexp("l.popcnt", int64_t{1}, int64_t{1}, nullptr),
    sexp("l.ptr.to.i64", int64_t{1}, int64_t{1}, true),
    sexp("l.ptr.add", int64_t{2}, int64_t{2}, true),
    sexp("l.rotr32", int64_t{2}, int64_t{2}, nullptr),
    sexp("l.sar", int64_t{2}, int64_t{2}, nullptr),
    sexp("l.sdiv", int64_t{2}, int64_t{2}, nullptr),
    sexp("l.select", int64_t{3}, int64_t{3}, nullptr),
    sexp("l.sext", int64_t{1}, int64_t{2}, nullptr),
    sexp("l.shl", int64_t{2}, int64_t{2}, nullptr),
    sexp("l.shr", int64_t{2}, int64_t{2}, nullptr),
    sexp("l.spin-hint", int64_t{0}, int64_t{0}, nullptr),
    sexp("l.srem", int64_t{2}, int64_t{2}, nullptr),
    sexp("l.store", int64_t{4}, int64_t{4}, nullptr),
    sexp("l.storex", int64_t{5}, int64_t{6}, nullptr),
    sexp("l.store.wb", int64_t{3}, int64_t{4}, nullptr),
    sexp("l.store.rel", int64_t{4}, int64_t{4}, nullptr),
    sexp("l.store.sc", int64_t{4}, int64_t{4}, nullptr),
    sexp("l.store.vol", int64_t{4}, int64_t{4}, nullptr),
    sexp("l.sub", int64_t{2}, int64_t{2}, nullptr),
    sexp("l.sub.ovf", int64_t{2}, int64_t{2}, nullptr),
    sexp("l.sub.c", int64_t{2}, int64_t{2}, nullptr),
    sexp("l.sym.addr", int64_t{1}, int64_t{1}, true),
    sexp("l.sys", int64_t{1}, int64_t{7}, nullptr),
    sexp("l.tag", int64_t{2}, int64_t{2}, nullptr),
    sexp("l.tc.load", int64_t{1}, int64_t{3}, nullptr),
    sexp("l.tc.store", int64_t{2}, int64_t{4}, nullptr),
    sexp("l.trunc", int64_t{1}, int64_t{2}, nullptr),
    sexp("l.udiv", int64_t{2}, int64_t{2}, nullptr),
    sexp("l.uge", int64_t{2}, int64_t{2}, nullptr),
    sexp("l.ugt", int64_t{2}, int64_t{2}, nullptr),
    sexp("l.ule", int64_t{2}, int64_t{2}, nullptr),
    sexp("l.ult", int64_t{2}, int64_t{2}, nullptr),
    sexp("l.umulh", int64_t{2}, int64_t{2}, nullptr),
    sexp("l.urem", int64_t{2}, int64_t{2}, nullptr),
    sexp("l.val.bits", int64_t{1}, int64_t{1}, nullptr),
    sexp("l.val.from.i64", int64_t{1}, int64_t{1}, true),
    sexp("l.xadd", int64_t{4}, int64_t{4}, nullptr),
    sexp("l.xchg", int64_t{4}, int64_t{4}, nullptr),
    sexp("l.xor", int64_t{2}, int64_t{2}, nullptr),
    sexp("l.zext", int64_t{1}, int64_t{2}, nullptr),
    sexp("v.load", int64_t{3}, int64_t{3}, nullptr),
    sexp("v.store", int64_t{4}, int64_t{4}, nullptr),
    sexp("v.add", int64_t{2}, int64_t{2}, nullptr),
    sexp("v.sub", int64_t{2}, int64_t{2}, nullptr),
    sexp("v.mul", int64_t{2}, int64_t{2}, nullptr),
    sexp("v.min", int64_t{2}, int64_t{2}, nullptr),
    sexp("v.max", int64_t{2}, int64_t{2}, nullptr),
    sexp("v.div", int64_t{2}, int64_t{2}, nullptr),
    sexp("v.sqrt", int64_t{1}, int64_t{1}, nullptr),
    sexp("v.sdot", int64_t{3}, int64_t{3}, nullptr),
    sexp("v.f16.widen", int64_t{2}, int64_t{2}, nullptr),
    sexp("v.f16.narrow", int64_t{2}, int64_t{2}, nullptr),
    sexp("l.f16.widen", int64_t{1}, int64_t{1}, nullptr),
    sexp("l.f16.narrow", int64_t{1}, int64_t{1}, nullptr),
    sexp("v.or", int64_t{2}, int64_t{2}, nullptr),
    sexp("v.and", int64_t{2}, int64_t{2}, nullptr),
    sexp("v.xor", int64_t{2}, int64_t{2}, nullptr),
    sexp("v.fma", int64_t{3}, int64_t{3}, nullptr),
    sexp("v.broadcast", int64_t{1}, int64_t{2}, nullptr),
    sexp("v.pack", int64_t{3}, int64_t{3}, nullptr),
    sexp("v.packh", int64_t{3}, int64_t{3}, nullptr),
    sexp("v.cmpeq", int64_t{2}, int64_t{2}, nullptr),
    sexp("v.cmpgt", int64_t{2}, int64_t{2}, nullptr),
    sexp("v.movemask", int64_t{1}, int64_t{2}, nullptr),
    sexp("v.reduce", int64_t{1}, int64_t{3}, nullptr),
    sexp("v.widen", int64_t{1}, int64_t{2}, nullptr),
    sexp("v.extract", int64_t{3}, int64_t{3}, nullptr),
    sexp("v.zeroupper", int64_t{0}, int64_t{0}, nullptr),
    sexp("call", int64_t{1}, int64_t{-1}, nullptr),
    sexp("call.u", int64_t{1}, int64_t{-1}, nullptr),
    sexp("call.clo", int64_t{1}, int64_t{-1}, nullptr),
    sexp("call.rt", int64_t{1}, int64_t{-1}, nullptr),
    sexp("call.ext", int64_t{2}, int64_t{-1}, nullptr),
    sexp("call.ext.raw", int64_t{2}, int64_t{-1}, nullptr),
    sexp("jump", int64_t{1}, int64_t{-1}, nullptr),
    sexp("br", int64_t{3}, int64_t{3}, nullptr),
    sexp("switch", int64_t{2}, int64_t{-1}, nullptr),
    sexp("ret", int64_t{0}, int64_t{-1}, nullptr),
    sexp("tailcall", int64_t{1}, int64_t{-1}, nullptr),
    sexp("tailcall.u", int64_t{1}, int64_t{-1}, nullptr),
    sexp("tailcall.clo", int64_t{1}, int64_t{-1}, nullptr),
    sexp("tailcall.rt", int64_t{1}, int64_t{-1}, nullptr),
    sexp("trap", int64_t{1}, int64_t{-1}, nullptr),
    sexp("unreachable", int64_t{0}, int64_t{0}, nullptr)
  );
}

/// Build the op-name -> (vec min-args max-args privileged-p) lookup map used by the type-discipline pass.
[[nodiscard]] std::unordered_map<std::string, std::vector<AlVal>> xav_air_build_op_map(std::vector<AlVal> rows, std::unordered_map<std::string, std::vector<AlVal>> m) {
  if (al_list_empty(rows)) {
    return m;
  } else {
    const auto r = al_head(rows);
    return xav_air_build_op_map(
      al_tail(rows),
      al_put(m, al_head(r), std::vector<AlVal>{al_nth(int64_t{1}, r), al_nth(int64_t{2}, r), al_nth(int64_t{3}, r)})
    );
  }
}

/// TC slot table mirrored from xa-air-tc-slot-info, xa-air-tc-slot-qwords and xa-air-tc-slot-public-p
/// (src/xa_air.aln): (name gc-scanned-p qwords public-p).
[[nodiscard]] std::vector<AlVal> xav_air_tc_slot_rows() {
  return sexp(
    sexp("arena-base", nullptr, int64_t{1}, nullptr),
    sexp("arena-depth", nullptr, int64_t{1}, nullptr),
    sexp("arena-epoch", nullptr, int64_t{1}, nullptr),
    sexp("arena-epoch-gen", nullptr, int64_t{1}, nullptr),
    sexp("arena-epochs", nullptr, int64_t{64}, nullptr),
    sexp("arena-stack", nullptr, int64_t{256}, nullptr),
    sexp("base", nullptr, int64_t{1}, nullptr),
    sexp("caps-mask", nullptr, int64_t{1}, nullptr),
    sexp("catch-records", nullptr, int64_t{6836}, nullptr),
    sexp("catch-top", nullptr, int64_t{1}, nullptr),
    sexp("efw", nullptr, int64_t{8}, nullptr),
    sexp("equal-depth", nullptr, int64_t{1}, nullptr),
    sexp("errbuf", nullptr, int64_t{128}, nullptr),
    sexp("extra-argc", nullptr, int64_t{1}, true),
    sexp("extra-args", true, int64_t{1024}, true),
    sexp("ffi-cleanup-top", nullptr, int64_t{1}, nullptr),
    sexp("ffi-depth", nullptr, int64_t{1}, nullptr),
    sexp("ffi-host-gs", nullptr, int64_t{1}, nullptr),
    sexp("ffi-last-err", nullptr, int64_t{1}, nullptr),
    sexp("ffi-saved-fp", nullptr, int64_t{1}, nullptr),
    sexp("ffi-saved-hl", nullptr, int64_t{1}, nullptr),
    sexp("ffi-saved-hp", nullptr, int64_t{1}, nullptr),
    sexp("ffi-tramp-prev", nullptr, int64_t{1}, nullptr),
    sexp("fmt-depth", nullptr, int64_t{1}, nullptr),
    sexp("gc-bytes-alloc", nullptr, int64_t{1}, nullptr),
    sexp("gc-bytes-live", nullptr, int64_t{1}, nullptr),
    sexp("gc-major-cnt", nullptr, int64_t{1}, nullptr),
    sexp("gc-minor-cnt", nullptr, int64_t{1}, nullptr),
    sexp("is-major", nullptr, int64_t{1}, nullptr),
    sexp("jit-chain", true, int64_t{1}, nullptr),
    sexp("jit-roots", true, int64_t{2}, nullptr),
    sexp("mv-count", nullptr, int64_t{1}, true),
    sexp("mv-marker", nullptr, int64_t{1}, true),
    sexp("mv-roots", true, int64_t{4}, true),
    sexp("non-main", nullptr, int64_t{1}, nullptr),
    sexp("nursery-end", nullptr, int64_t{1}, nullptr),
    sexp("nursery-size", nullptr, int64_t{1}, nullptr),
    sexp("nursery-start", nullptr, int64_t{1}, nullptr),
    sexp("old-alt-end", nullptr, int64_t{1}, nullptr),
    sexp("old-alt-start", nullptr, int64_t{1}, nullptr),
    sexp("old-bump", nullptr, int64_t{1}, nullptr),
    sexp("old-end", nullptr, int64_t{1}, nullptr),
    sexp("old-start", nullptr, int64_t{1}, nullptr),
    sexp("remset-buf", nullptr, int64_t{1}, nullptr),
    sexp("remset-cap", nullptr, int64_t{1}, nullptr),
    sexp("remset-count", nullptr, int64_t{1}, nullptr),
    sexp("root-stash", true, int64_t{1}, nullptr),
    sexp("sandbox", nullptr, int64_t{10}, nullptr),
    sexp("sb-stack-limit", nullptr, int64_t{1}, nullptr),
    sexp("semi-size", nullptr, int64_t{1}, nullptr),
    sexp("stack-limit", nullptr, int64_t{1}, nullptr),
    sexp("thread-kind", nullptr, int64_t{1}, nullptr),
    sexp("weak-sym-dirty", nullptr, int64_t{1}, nullptr),
    sexp("weak-sym-head", nullptr, int64_t{1}, nullptr)
  );
}

/// Find the TC slot row named `name` in `rows`, or nil for an unknown slot.
[[nodiscard]] AlVal xav_air_tc_slot_row(std::string name, std::vector<AlVal> rows) {
  if (al_list_empty(rows)) {
    return nullptr;
  } else if (al_equal(al_head(al_head(rows)), name)) {
    return al_head(rows);
  } else {
    return xav_air_tc_slot_row(name, al_tail(rows));
  }
}

/// Static builtin closure names, covering every xa-builtin-info entry (src/xa_comp_mac.aln) whose closure label
/// xa-air-rt-bclo-table (src/xa_air_rt_link.aln) defines, plus the xa-air-l-builtin-sym-p helper tables
/// (src/xa_air_lower.aln); every entry is a 0-capture runtime closure taking and returning tagged vals.
[[nodiscard]] XaiStrList xav_air_builtin_clo_names() {
  return sexp(
    "*",
    "+",
    "-",
    "/",
    "<",
    "<=",
    "=",
    ">",
    ">=",
    "__xa_contract_fail",
    "__xa_contract_nonnegative",
    "__xa_fixp",
    "__xa_future",
    "__xa_map_get_str_range",
    "__xa_par_ref",
    "__xa_par_run",
    "__xa_par_vec",
    "__xa_recv_deadline",
    "__xa_recv_mbox_raw",
    "__xa_recv_stash_put",
    "__xa_recv_stash_take",
    "__xa_slice_chk",
    "__xa_str_range_eq",
    "__xa_str_range_to_str",
    "__xa_str_range_to_sym",
    "adler32-combine",
    "adler32-update",
    "append",
    "append-file",
    "apply",
    "assoc",
    "at",
    "bits->f64",
    "byte",
    "bytes-ascii-downcase",
    "bytes-ascii-upcase",
    "bytes-byte",
    "bytes-concat",
    "bytes-f32-at",
    "bytes-f64-at",
    "bytes-f64be-at",
    "bytes-find-byte",
    "bytes-find-byte-in",
    "bytes-find-html-special",
    "bytes-find-json-special",
    "bytes-find-non-ascii",
    "bytes-i64-at",
    "bytes-patch-u32",
    "bytes-scan-atom",
    "bytes-sha256-from-midstate",
    "bytes-sha256-midstate",
    "bytes-sha256-slice",
    "bytes-skip-json-ws",
    "bytes-skip-ws",
    "bytes-span-eq",
    "bytes-u16-at",
    "bytes-u16be-at",
    "bytes-u32",
    "bytes-u32-at",
    "bytes-u32be-at",
    "bytes-u56-at",
    "bytes-u64",
    "bytes-u64-at",
    "bytes-write-file",
    "bytes-xxh32",
    "bytes-xxh64",
    "bytes-xxh64-low",
    "caar",
    "cadr",
    "car",
    "cat",
    "cdar",
    "cddr",
    "cdr",
    "char-code",
    "char-code-at",
    "cli-args",
    "cons",
    "crc32-ieee-str",
    "crc32-ieee-u8-vec",
    "crc32c-str",
    "crc32c-u8-vec",
    "del",
    "elt",
    "eq",
    "equal",
    "error",
    "f16-bits->f32",
    "f32->f16-bits",
    "f32-fma",
    "f32-vec-add",
    "f32-vec-dot",
    "f32-vec-from-list",
    "f32-vec-len",
    "f32-vec-make",
    "f32-vec-ref",
    "f32-vec-scale",
    "f32-vec-set",
    "f32-vec-sum",
    "f32-vecp",
    "f64",
    "f64*",
    "f64+",
    "f64-",
    "f64->bits",
    "f64->int",
    "f64->str",
    "f64-fma",
    "f64-vec-add",
    "f64-vec-axpy",
    "f64-vec-dot",
    "f64-vec-from-list",
    "f64-vec-len",
    "f64-vec-make",
    "f64-vec-mul",
    "f64-vec-ref",
    "f64-vec-scale",
    "f64-vec-set",
    "f64-vec-sum",
    "f64-vecp",
    "f64/",
    "f64<",
    "f64=",
    "f64>",
    "f64p",
    "f64sqrt",
    "f64-floor",
    "f64-ceil",
    "f64-trunc",
    "fd-close",
    "fd-fallocate",
    "fd-fallocate-keep-size",
    "fd-fdatasync",
    "fd-flock",
    "fd-fsync-dir",
    "fd-ftruncate",
    "fd-mmap-len",
    "fd-mmap-read-f64-vec",
    "fd-mmap-read-i64",
    "fd-mmap-read-i64-vec",
    "fd-mmap-read-u8",
    "fd-mmap-ro",
    "fd-munmap",
    "fd-open",
    "fd-pread",
    "fd-pread-u8",
    "fd-pwrite",
    "fd-pwrite-u8",
    "fd-pwrite-u8-slice",
    "fd-size",
    "fd-write-append",
    "ffi-alloc-buf",
    "ffi-copy-at",
    "ffi-f64-dot-norm-ptr",
    "ffi-f64-dot-ptr",
    "ffi-find-json-special",
    "ffi-free-buf",
    "ffi-handle-free",
    "ffi-handle-get",
    "ffi-handle-new",
    "ffi-handle-poison",
    "ffi-handle-put",
    "ffi-handle-set",
    "ffi-handle-take",
    "ffi-handle-valid-p",
    "ext-bytes-cmp-str-range",
    "ext-bytes-crc32c",
    "ext-bytes-eq",
    "ext-bytes-eq-str-at",
    "ext-bytes-f32-beam-search",
    "ext-bytes-f32-certify-slab",
    "ext-bytes-f32-dot-at",
    "ext-bytes-f32-dot-batch",
    "ext-bytes-f32-l2-at",
    "ext-bytes-from-str",
    "ext-bytes-i64-at",
    "ext-bytes-len",
    "ext-bytes-p",
    "ext-bytes-slice",
    "ext-bytes-to-str",
    "ext-bytes-u16-at",
    "ext-bytes-u32-at",
    "ext-bytes-u64-at",
    "ext-bytes-u8-at",
    "ffi-ext-bytes-wrap",
    "mut-bytes-color-conv!",
    "mut-bytes-copy-from!",
    "mut-bytes-fill!",
    "mut-bytes-i64-at",
    "mut-bytes-len",
    "mut-bytes-p",
    "mut-bytes-png-unfilter-row!",
    "mut-bytes-set-i64!",
    "mut-bytes-set-u16!",
    "mut-bytes-set-u32!",
    "mut-bytes-set-u8!",
    "mut-bytes-swizzle4!",
    "mut-bytes-u16-at",
    "mut-bytes-u32-at",
    "mut-bytes-u8-at",
    "mut-bytes-yuv420-to-rgba!",
    "ffi-memcpy",
    "ffi-memeq",
    "ffi-memset",
    "ffi-parse-f64-to",
    "ffi-parse-i64-to",
    "ffi-read-i32",
    "ffi-read-i64-fx",
    "ffi-read-leb128-to",
    "ffi-read-u32",
    "ffi-read-zigzag-array",
    "ffi-read-zigzag-to",
    "ffi-scan-copy-json-str",
    "ffi-secret-alloc",
    "ffi-skip-json-ws",
    "ffi-span-eq",
    "ffi-state-get",
    "ffi-state-set",
    "ffi-write-i32",
    "ffi-write-i64-dec",
    "ffi-write-leb128",
    "ffi-write-zigzag",
    "ffi-write-zigzag-array",
    "ffi-write-zigzag-from",
    "ffi-null-ptr",
    "ffi-ptr-add",
    "ffi-ptr-null?",
    "ffi-read-bytes",
    "ffi-read-cstr",
    "ffi-read-f32",
    "ffi-read-f64",
    "ffi-read-f64-vec",
    "ffi-read-f64-vec-into!",
    "ffi-read-i64",
    "ffi-read-i64-vec",
    "ffi-read-str",
    "ffi-read-u32-be",
    "ffi-read-u64-be",
    "ffi-read-u8",
    "ffi-write-bytes",
    "ffi-write-f32",
    "ffi-write-f64",
    "ffi-write-f64-vec",
    "ffi-write-i64",
    "ffi-write-i64-vec",
    "ffi-write-u32-be",
    "ffi-write-u64-be",
    "ffi-write-u8",
    "ffi-zeroize!",
    "ffi-aes128-gcm-seal",
    "ffi-aes128-gcm-open",
    "ffi-aes256-gcm-seal",
    "ffi-aes256-gcm-open",
    "ffi-chacha20-poly1305-seal",
    "ffi-chacha20-poly1305-open",
    "ffi-sha256",
    "ffi-hmac-sha256",
    "force",
    "format-program",
    "format-sexp",
    "funcall",
    "functionp",
    "futurep",
    "fx*",
    "fx+",
    "fx-",
    "fx/",
    "fx<",
    "fx<=",
    "fx=",
    "fx>",
    "fx>=",
    "fxand",
    "fxmod",
    "fxmulhi",
    "fxor",
    "fxshl",
    "fxshr",
    "fxxor",
    "get",
    "has",
    "hmac-sha256",
    "i32-vec-add",
    "i32-vec-dot",
    "i32-vec-from-list",
    "i32-vec-jpeg-idct8x8",
    "i32-vec-len",
    "i32-vec-make",
    "i32-vec-ref",
    "i32-vec-set",
    "i32-vec-sum",
    "i32-vec-vp8l-xform",
    "i32-vecp",
    "i64-clz",
    "i64-ctz",
    "i64-popcnt",
    "i64-vec-from-list",
    "i64-vec-jpeg-fdct8x8",
    "i64-vec-len",
    "i64-vec-make",
    "i64-vec-ref",
    "i64-vec-set",
    "i64-vec-sum",
    "i64-vecp",
    "int",
    "integerp",
    "len",
    "length",
    "list",
    "make-map",
    "make-pid",
    "map",
    "map-del",
    "map-fold",
    "map-from-pairs",
    "map-get",
    "map-has",
    "map-keys",
    "map-len",
    "map-merge",
    "map-put",
    "mapp",
    "member",
    "mmap-file",
    "mod",
    "monitor",
    "node-connect",
    "node-listen",
    "not",
    "nth",
    "null",
    "number-to-string",
    "numberp",
    "pairp",
    "parse-lisp",
    "pfold",
    "pidp",
    "pmap",
    "pmap-vec",
    "print",
    "print-err",
    "proc-read-line",
    "proc-spawn",
    "proc-wait",
    "proc-write",
    "put",
    "read-file",
    "read-line",
    "recv",
    "recv-timeout",
    "reverse",
    "secret-slot-from-ffi",
    "self",
    "send",
    "sha256",
    "shm-ring-attach",
    "shm-ring-call",
    "shm-ring-close",
    "slice",
    "slice-eq",
    "slice-len",
    "slice-ref",
    "slice-to-string",
    "slice-to-symbol",
    "slicep",
    "spawn",
    "str",
    "strbuf-clear!",
    "strbuf-len",
    "strbuf-new",
    "strbuf-push-backref!",
    "strbuf-push-byte!",
    "strbuf-push-f32!",
    "strbuf-push-f64!",
    "strbuf-push-i64!",
    "strbuf-push-slice!",
    "strbuf-push-str!",
    "strbuf-push-u16!",
    "strbuf-push-u32!",
    "strbuf-push-u56!",
    "strbuf-push-u64!",
    "strbuf-to-str",
    "strbufp",
    "string-append",
    "string-downcase",
    "string-eq-at",
    "string-find",
    "string-join",
    "string-length",
    "string-ref",
    "string-to-number",
    "string-to-symbol",
    "stringp",
    "sub",
    "substring",
    "sym",
    "symbol-to-string",
    "symbolp",
    "sys-argv",
    "sys-exec",
    "sys-fd-read-bytes",
    "sys-fd-read-exact-ptr",
    "sys-fd-read-ptr",
    "sys-fd-write-bytes",
    "sys-fd-write-ptr",
    "sys-getcwd",
    "sys-lstat",
    "sys-mkdir",
    "sys-readdir",
    "sys-readlink",
    "sys-rename",
    "sys-stat",
    "sys-time-ns",
    "sys-unlink",
    "sys-wall-seconds",
    "u8-vec-byte-op",
    "u8-vec-copy-str",
    "u8-vec-deinterleave",
    "u8-vec-find",
    "u8-vec-from-list",
    "u8-vec-interleave",
    "u8-vec-len",
    "u8-vec-lut256",
    "u8-vec-macc-u8",
    "u8-vec-make",
    "u8-vec-png-unfilter-row",
    "u8-vec-ref",
    "u8-vec-resample-h",
    "u8-vec-resample-v16",
    "u8-vec-swizzle4",
    "u8-vec-vp8-lpf",
    "u8-vec-set",
    "u8-vec-sum",
    "u8-vecp",
    "unix-accept",
    "unix-close",
    "unix-connect",
    "unix-listen",
    "unix-read-line",
    "unix-read-line-bounded",
    "unix-write",
    "unix-write-bounded",
    "uring-batch-pread-u8",
    "uring-batch-pwrite-sync",
    "uring-probe",
    "vec",
    "vec-len",
    "vec-make",
    "vec-ref",
    "vec-set",
    "vecp",
    "write-file",
    "write-stdout",
    "xa-jit-call",
    "xa-jit-sandbox",
    "xa-jit-sandbox-isolated",
    "xa-jit-sandbox-stats",
    "xa-try",
    "xa-write-elf-raw",
    "bytes-aes128-cbc-mac",
    "bytes-aes128-ctr32be",
    "bytes-aes128-ecb-block",
    "bytes-aes128-ecb-decrypt-block",
    "bytes-aes256-ecb-block",
    "bytes-aes256-ecb-decrypt-block",
    "bytes-crc32c",
    "bytes-from-tvec",
    "bytes-to-f32-vec",
    "bytes-to-f64-vec",
    "bytes-to-i32-vec",
    "bytes-to-i64-vec",
    "f16-bits->f32",
    "f32->f16-bits",
    "f32-fma",
    "f64-fma",
    "f32-beam-search",
    "f32-beam-step",
    "f32-vec-dot-at",
    "f32-vec-dot-batch",
    "f32-vec-dot-rows",
    "f32-vec-rng-select",
    "f64-beam-merge",
    "f64-beam-pop",
    "f64-beam-reset",
    "f64-beam-sort",
    "f64-vec-dot-sel",
    "f64-vec-filter-sel",
    "f64-vec-mask-dot",
    "f64-vec-mask-filter",
    "f64-vec-mul-add1",
    "f64-vec-scatter-add",
    "f64-vec-scatter-add2",
    "fd-mmap-read-f32-vec",
    "fd-mmap-read-i32-vec",
    "i32-vec-filter-range",
    "i32-vec-filter-sel",
    "i32-vec-hist",
    "i32-vec-mask-range",
    "i32-vec-pack-cond",
    "i32-vec-argon2-fill-block",
    "i64-vec-count-distinct-sel",
    "i64-vec-ecc",
    "i64-vec-hash-sum",
    "i64-vec-ntt",
    "i64-vec-pqmul",
    "i64-vec-radix-part8",
    "u8-vec-adc-rows",
    "u8-vec-blit-2d",
    "u8-vec-copy",
    "u8-vec-copy-str-2d",
    "u8-vec-fill",
    "u8-vec-eq-range",
    "u8-vec-hamming-rows",
    "u8-vec-set-u16",
    "u8-vec-set-u32",
    "u8-vec-set-u56",
    "secret-slot-aead-seal-into",
    "secret-slot-aead-open-into",
    "secret-slot-quic-1rtt-seal-into",
    "secret-slot-quic-1rtt-open-into",
    "u64",
    "u64->i64",
    "u64-not",
    "u64-bswap",
    "u64+",
    "u64-",
    "u64*",
    "u64-mulhi",
    "u64-div",
    "u64-rem",
    "u64-add-carry",
    "u64-sub-borrow",
    "u64-and",
    "u64-or",
    "u64-xor",
    "u64-shl",
    "u64-shr",
    "u64-sar",
    "u64-rotl",
    "u64-rotr",
    "u64=",
    "u64<",
    "u64<=",
    "u64>",
    "u64>=",
    "u8-vec-u16-at",
    "u8-vec-u32-at",
    "u8-vec-u56-at",
    "i32-vec-jpeg-idct8x8",
    "i32-vec-vp8l-xform",
    "i64-vec-jpeg-fdct8x8",
    "u8-vec-png-unfilter-row",
    "u8-vec-vp8-lpf",
    "ext-bytes-f32-dot-at",
    "ext-bytes-f32-dot-batch",
    "ext-bytes-f32-l2-at",
    "uring-close",
    "uring-open",
    "uring-ring-pread-u8",
    "uring-ring-pwrite-sync",
    "vec-append",
    "vec-drop",
    "vec-push",
    "vec-sub",
    "vec-tail",
    "vec-take"
  );
}

/// Build a string lookup set from a list of names.
[[nodiscard]] XaiStrSet xav_air_build_str_set(XaiStrList xs, XaiStrSet m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    return xav_air_build_str_set(al_tail(xs), al_put(m, al_head(xs), true));
  }
}

/// Tests whether `cn` uses the `__xa_b_` builtin-closure alias prefix.
[[nodiscard]] bool xav_air_bi_alias_p(std::string cn) {
  return ((al_len(cn) >= int64_t{7}) && al_equal(al_sub(cn, int64_t{0}, int64_t{7}), "__xa_b_"));
}

/// Tests whether an AIR operand names an SSA variable (a non-nil, non-t symbol).
[[nodiscard]] bool xav_air_var_opnd_p(auto x) {
  return (al_is_sym(x) && (!al_is_null(x)) && (!(al_eq(x, true))));
}

/// Recognize canonical lane-typed vectors, excluding malformed vector type forms.
// local
[[nodiscard]] bool xav_air_vec_ty_p(auto ty) {
  return (al_is_str(ty) && al_truthy(xav_str_starts_with_p(ty, "vec:")));
}

/// Canonical AIR value types: scalar machine types, boxed values, pointers and lane-typed vectors.
[[nodiscard]] bool xav_air_valid_ty_p(auto ty) {
  return (al_is_str(ty) &&
    (al_equal(ty, "val") ||
      al_equal(ty, "ptr") ||
      al_equal(ty, "i64") ||
      al_equal(ty, "i32") ||
      al_equal(ty, "i16") ||
      al_equal(ty, "i8") ||
      al_equal(ty, "b1") ||
      al_equal(ty, "f64") ||
      al_equal(ty, "f32") ||
      xav_air_vec_ty_p(ty)));
}

/// Unboxed raw integer types i8..i64 (xa-air-v-raw-int-type-p).
[[nodiscard]] bool xav_air_raw_int_ty_p(auto ty) {
  return (al_equal(ty, "i64") || al_equal(ty, "i32") || al_equal(ty, "i16") || al_equal(ty, "i8"));
}

/// Byte width of a type that l.bitcast may reinterpret (i8..i64, f32, f64), or -1 for val, ptr, b1, vec and unknowns.
[[nodiscard]] int64_t xav_air_bitcast_bytes(auto ty) {
  if (al_equal(ty, "i64") || al_equal(ty, "f64")) {
    return int64_t{8};
  } else if (al_equal(ty, "i32") || al_equal(ty, "f32")) {
    return int64_t{4};
  } else if (al_equal(ty, "i16")) {
    return int64_t{2};
  } else if (al_equal(ty, "i8")) {
    return int64_t{1};
  } else {
    return int64_t{-1};
  }
}

/// Whether type `ty` is in class `cls`: an exact type name, or "raw-int" (i8..i64), "float" (f32/f64), "scalar" (a raw
/// integer or float), "mem-base" (val/ptr), "int-or-ptr", "i64-or-ptr", "val-or-i64", "val-or-raw-int",
/// "b1-or-raw-int" or "i64-or-i8".
[[nodiscard]] bool xav_air_ty_in_p(auto ty, std::string cls) {
  if (!al_is_str(ty)) {
    return false;
  } else if (al_equal(cls, "vec")) {
    return xav_air_vec_ty_p(ty);
  } else if (al_equal(cls, "raw-int")) {
    return xav_air_raw_int_ty_p(ty);
  } else if (al_equal(cls, "float")) {
    return (al_equal(ty, "f64") || al_equal(ty, "f32"));
  } else if (al_equal(cls, "scalar")) {
    return (xav_air_raw_int_ty_p(ty) || al_equal(ty, "f64") || al_equal(ty, "f32"));
  } else if (al_equal(cls, "mem-base")) {
    return (al_equal(ty, "val") || al_equal(ty, "ptr"));
  } else if (al_equal(cls, "int-or-ptr")) {
    return (xav_air_raw_int_ty_p(ty) || al_equal(ty, "ptr"));
  } else if (al_equal(cls, "i64-or-ptr")) {
    return (al_equal(ty, "i64") || al_equal(ty, "ptr"));
  } else if (al_equal(cls, "val-or-i64")) {
    return (al_equal(ty, "val") || al_equal(ty, "i64"));
  } else if (al_equal(cls, "val-or-raw-int")) {
    return (al_equal(ty, "val") || xav_air_raw_int_ty_p(ty));
  } else if (al_equal(cls, "b1-or-raw-int")) {
    return (al_equal(ty, "b1") || xav_air_raw_int_ty_p(ty));
  } else if (al_equal(cls, "i64-or-i8")) {
    return (al_equal(ty, "i64") || al_equal(ty, "i8"));
  } else {
    return al_equal(ty, cls);
  }
}

/// Printable name of a possibly missing type.
[[nodiscard]] std::string xav_air_ty_name(auto ty) {
  if (al_is_str(ty)) {
    return al_narrow<std::string>(ty);
  } else {
    return "none";
  }
}

/// Type of an operand as xa-air-v-op-type infers it: an SSA variable's declared type, i64 for (i N), f64 for (f X),
/// val for nil, t, (sym S), (str S), (data D) and string literals, and nil for non-value forms ((type T), blocks).
[[nodiscard]] std::optional<std::string> xav_air_opnd_ty(auto x, XaiStrStrMap val_ty) {
  if (xav_air_var_opnd_p(x)) {
    return al_narrow<std::optional<std::string>>(al_map_get_or(val_ty, al_str(x), nullptr));
  } else if (al_is_null(x) || al_eq(x, true) || al_is_str(x)) {
    return "val";
  } else if (al_is_f64(x)) {
    return "f64";
  } else if (al_is_int(x)) {
    return "i64";
  } else if (al_is_pair(x)) {
    const auto h = xav_air_id(al_head(x));
    if (al_equal(h, "i")) {
      return "i64";
    } else if (al_equal(h, "f")) {
      return "f64";
    } else if (al_equal(h, "sym") || al_equal(h, "str") || al_equal(h, "data")) {
      return "val";
    } else {
      return std::nullopt;
    }
  } else {
    return std::nullopt;
  }
}

/// The i-th operand of `xs`, or an empty-vector placeholder (typed nil by xav-air-opnd-ty) when `xs` is too short, so a
/// missing operand is never mistaken for the nil literal, which is a val.
[[nodiscard]] AlVal xav_air_nth_opnd(auto xs, int64_t i) {
  if (!al_is_pair(xs)) {
    return std::vector<AlVal>{};
  } else if (i <= int64_t{0}) {
    return al_head(xs);
  } else {
    return xav_air_nth_opnd(al_tail(xs), al_fx_sub(i, int64_t{1}));
  }
}

/// Error unless operand `x` (described by `what`) has a type in class `cls`.
[[nodiscard]] std::optional<std::string> xav_air_opnd_in_err(auto x, std::string cls, XaiStrStrMap val_ty, std::string what) {
  const auto ty = xav_air_opnd_ty(x, val_ty);
  if (xav_air_ty_in_p(ty, cls)) {
    return std::nullopt;
  } else {
    return al_cat(what, " must be ", cls, " (got ", xav_air_ty_name(ty), ")");
  }
}

/// Error for the first operand of `xs` (numbered from `i`) whose type is outside class `cls`, or nil.
[[nodiscard]] std::optional<std::string> xav_air_opnds_in_err(auto xs, std::string cls, XaiStrStrMap val_ty, std::string op, int64_t i) {
  if (!al_is_pair(xs)) {
    return std::nullopt;
  } else if (xav_air_ty_in_p(xav_air_opnd_ty(al_head(xs), val_ty), cls)) {
    return xav_air_opnds_in_err(al_tail(xs), cls, val_ty, op, al_fx_add(i, int64_t{1}));
  } else {
    return xav_air_opnd_in_err(al_head(xs), cls, val_ty, al_cat(op, " operand ", al_str(i)));
  }
}

/// Error unless the instruction has exactly one destination and its type is in class `cls`.
[[nodiscard]] std::optional<std::string> xav_air_dst1_err(XaiStrPairList dsts, std::string cls, std::string op) {
  if (al_is_pair(dsts) &&
    al_is_null(al_tail(dsts)) &&
    xav_air_ty_in_p(al_tail(al_head(dsts)), cls)) {
    return std::nullopt;
  } else {
    return al_cat(op, " must produce exactly 1 ", cls, " destination");
  }
}

/// Error for the first destination whose declared type is outside class `cls`, or nil.
[[nodiscard]] std::optional<std::string> xav_air_dsts_in_err(XaiStrPairList dsts, std::string cls, std::string op) {
  if (al_is_null(dsts)) {
    return std::nullopt;
  } else if (xav_air_ty_in_p(al_tail(al_head(dsts)), cls)) {
    return xav_air_dsts_in_err(al_tail(dsts), cls, op);
  } else {
    return al_cat(op, " destination '", al_head(al_head(dsts)), "' must be ", cls, " (got ", al_tail(al_head(dsts)), ")");
  }
}

/// Error unless the instruction has no destinations.
[[nodiscard]] std::optional<std::string> xav_air_no_dst_err(XaiStrPairList dsts, std::string op) {
  if (al_is_null(dsts)) {
    return std::nullopt;
  } else {
    return al_cat(op, " cannot have destinations");
  }
}

/// Error for the first destination whose declared type is not a valid AIR type, or nil.
[[nodiscard]] std::optional<std::string> xav_air_dsts_valid_err(XaiStrPairList dsts, std::string op) {
  if (al_is_null(dsts)) {
    return std::nullopt;
  } else if (xav_air_valid_ty_p(al_tail(al_head(dsts)))) {
    return xav_air_dsts_valid_err(al_tail(dsts), op);
  } else {
    return al_cat(op, " destination '", al_head(al_head(dsts)), "' has invalid AIR type ", al_tail(al_head(dsts)));
  }
}

/// Tests whether any parsed `(name . type)` destination has type `ptr`.
[[nodiscard]] bool xav_air_has_ptr_dst_p(XaiStrPairList dsts) {
  if (al_is_null(dsts)) {
    return false;
  } else if (al_equal(al_tail(al_head(dsts)), "ptr")) {
    return true;
  } else {
    return xav_air_has_ptr_dst_p(al_tail(dsts));
  }
}

/// The type of a leading (type T) operand (canonicalized by xav-air-type-str), or nil when there is none.
[[nodiscard]] std::optional<std::string> xav_air_lead_ty(auto args) {
  if (al_is_pair(args) &&
    al_is_pair(al_head(args)) &&
    al_equal(xav_air_id(al_head(al_head(args))), "type") &&
    al_is_pair(al_tail(al_head(args)))) {
    return xav_air_type_str(al_nth(int64_t{1}, al_head(args)));
  } else {
    return std::nullopt;
  }
}

/// The operands that follow an optional leading (type T).
[[nodiscard]] AlVal xav_air_after_ty(auto args) {
  if (al_is_null(xav_air_lead_ty(args))) {
    return args;
  } else {
    return al_tail(args);
  }
}

/// Tests whether an operand is a (kind K) guard-kind immediate (the optional first operand of h.is and h.check).
[[nodiscard]] bool xav_air_kind_opnd_p(auto x) {
  return (al_is_pair(x) && al_equal(xav_air_id(al_head(x)), "kind"));
}

/// Extract an optional leading struct kind from `(kind K)` or a bare kind symbol not bound as an SSA variable.
[[nodiscard]] std::optional<std::string> xav_air_struct_kind(auto x, XaiStrStrMap val_ty) {
  if (xav_air_kind_opnd_p(x) && al_is_pair(al_tail(x))) {
    return xav_air_id(al_nth(int64_t{1}, x));
  } else if (al_is_sym(x) && (!al_is_null(x)) && (!(al_eq(x, true))) && (!(al_has(val_ty, al_str(x))))) {
    const auto k = al_str(x);
    if (al_equal(k, "raw-i64-struct") ||
      al_equal(k, "raw-f64-struct") ||
      al_equal(k, "vec") ||
      al_equal(k, "struct")) {
      return k;
    } else {
      return std::nullopt;
    }
  } else {
    return std::nullopt;
  }
}

/// Tests whether an operand is a (sym S) immediate.
[[nodiscard]] bool xav_air_sym_opnd_p(auto x) {
  return (al_is_pair(x) && al_equal(xav_air_id(al_head(x)), "sym") && al_is_pair(al_tail(x)));
}

/// Tests whether an operand is an integer (i N) immediate.
[[nodiscard]] bool xav_air_int_imm_p(auto x) {
  return (al_is_pair(x) &&
    al_equal(xav_air_id(al_head(x)), "i") &&
    al_is_pair(al_tail(x)) &&
    al_is_int(al_nth(int64_t{1}, x)) &&
    (!(al_is_f64(al_nth(int64_t{1}, x)))));
}

/// Tests whether `op` starts with the two-character family prefix `pfx` ("h." or "v.").
[[nodiscard]] bool xav_air_op_family_p(std::string op, std::string pfx) {
  return ((al_len(op) >= int64_t{2}) && al_equal(al_sub(op, int64_t{0}, int64_t{2}), pfx));
}

/// Memory and atomic ops whose first operand is a mandatory (type T) (xa-air-op-takes-type0-p).
[[nodiscard]] bool xav_air_type0_op_p(std::string op) {
  return (al_equal(op, "l.load") ||
    al_equal(op, "l.load.imm") ||
    al_equal(op, "l.load.vol") ||
    al_equal(op, "l.loadx") ||
    al_equal(op, "l.store") ||
    al_equal(op, "l.store.vol") ||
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

/// Load ops whose first operand after the (type T) is the memory base.
[[nodiscard]] bool xav_air_mem_load_op_p(std::string op) {
  return (al_equal(op, "l.load") ||
    al_equal(op, "l.load.imm") ||
    al_equal(op, "l.load.vol") ||
    al_equal(op, "l.load.acq") ||
    al_equal(op, "l.load.sc") ||
    al_equal(op, "l.loadx") ||
    al_equal(op, "v.load"));
}

/// Memory ops (loads, stores and atomics) whose base operand must be a `val` or `ptr`.
[[nodiscard]] bool xav_air_mem_base_op_p(std::string op) {
  return (xav_air_mem_load_op_p(op) ||
    al_equal(op, "l.store") ||
    al_equal(op, "l.store.vol") ||
    al_equal(op, "l.storex") ||
    al_equal(op, "l.store.wb") ||
    al_equal(op, "l.store.rel") ||
    al_equal(op, "l.store.sc") ||
    al_equal(op, "l.cas") ||
    al_equal(op, "l.xadd") ||
    al_equal(op, "l.xchg") ||
    al_equal(op, "v.store"));
}

/// Raw-integer ALU ops taking and producing i8..i64 only (never a val or ptr, so neither can be laundered).
[[nodiscard]] bool xav_air_raw_int_op_p(std::string op) {
  return (al_equal(op, "l.add") ||
    al_equal(op, "l.sub") ||
    al_equal(op, "l.mul") ||
    al_equal(op, "l.and") ||
    al_equal(op, "l.or") ||
    al_equal(op, "l.xor") ||
    al_equal(op, "l.shl") ||
    al_equal(op, "l.shr") ||
    al_equal(op, "l.sar") ||
    al_equal(op, "l.sdiv") ||
    al_equal(op, "l.udiv") ||
    al_equal(op, "l.srem") ||
    al_equal(op, "l.urem") ||
    al_equal(op, "l.mulh") ||
    al_equal(op, "l.umulh") ||
    al_equal(op, "l.not") ||
    al_equal(op, "l.neg") ||
    al_equal(op, "l.popcnt") ||
    al_equal(op, "l.clz") ||
    al_equal(op, "l.ctz") ||
    al_equal(op, "l.bswap") ||
    al_equal(op, "l.rotr32"));
}

/// Overflow and carry ops producing (i64 b1) from i64 operands.
[[nodiscard]] bool xav_air_ovf_op_p(std::string op) {
  return (al_equal(op, "l.add.ovf") ||
    al_equal(op, "l.sub.ovf") ||
    al_equal(op, "l.mul.ovf") ||
    al_equal(op, "l.add.c") ||
    al_equal(op, "l.sub.c"));
}

/// Integer and pointer comparisons producing a b1.
[[nodiscard]] bool xav_air_int_cmp_op_p(std::string op) {
  return (al_equal(op, "l.eq") ||
    al_equal(op, "l.ne") ||
    al_equal(op, "l.lt") ||
    al_equal(op, "l.le") ||
    al_equal(op, "l.gt") ||
    al_equal(op, "l.ge") ||
    al_equal(op, "l.ult") ||
    al_equal(op, "l.ule") ||
    al_equal(op, "l.ugt") ||
    al_equal(op, "l.uge"));
}

/// AIR-H predicates producing a b1 from val operands.
[[nodiscard]] bool xav_air_h_pred_op_p(std::string op) {
  return (al_equal(op, "h.is") ||
    al_equal(op, "h.null?") ||
    al_equal(op, "h.fx.eq") ||
    al_equal(op, "h.fx.lt") ||
    al_equal(op, "h.fx.le") ||
    al_equal(op, "h.fx.gt") ||
    al_equal(op, "h.fx.ge") ||
    al_equal(op, "h.num.eq") ||
    al_equal(op, "h.lt") ||
    al_equal(op, "h.le") ||
    al_equal(op, "h.gt") ||
    al_equal(op, "h.ge") ||
    al_equal(op, "h.eq") ||
    al_equal(op, "h.ne") ||
    al_equal(op, "h.equal"));
}

/// AIR-H value ops producing one val from val operands.
[[nodiscard]] bool xav_air_h_val_op_p(std::string op) {
  return (al_equal(op, "h.check") ||
    al_equal(op, "h.add") ||
    al_equal(op, "h.sub") ||
    al_equal(op, "h.mul") ||
    al_equal(op, "h.div") ||
    al_equal(op, "h.mod") ||
    al_equal(op, "h.fx.add") ||
    al_equal(op, "h.fx.sub") ||
    al_equal(op, "h.fx.mul") ||
    al_equal(op, "h.fx.div") ||
    al_equal(op, "h.fx.mod") ||
    al_equal(op, "h.fx.and") ||
    al_equal(op, "h.fx.or") ||
    al_equal(op, "h.fx.xor") ||
    al_equal(op, "h.fx.shl") ||
    al_equal(op, "h.fx.shr") ||
    al_equal(op, "h.cons") ||
    al_equal(op, "h.car") ||
    al_equal(op, "h.cdr") ||
    al_equal(op, "h.vec.new") ||
    al_equal(op, "h.vec.len") ||
    al_equal(op, "h.str.len") ||
    al_equal(op, "h.str.cat") ||
    al_equal(op, "h.map.get") ||
    al_equal(op, "h.map.put") ||
    al_equal(op, "h.map.put.reuse") ||
    al_equal(op, "h.rev.reuse"));
}

/// Tests whether an instruction carries a `(type ptr)` operand: a raw pointer stored to and reloaded from memory or
/// the TC block leaves SSA, so Rule P1 could not see it cross a safepoint.
[[nodiscard]] bool xav_air_has_ptr_type_arg_p(auto args) {
  if (!al_is_pair(args)) {
    return false;
  } else if (al_is_pair(al_head(args)) &&
    al_equal(xav_air_id(al_head(al_head(args))), "type") &&
    al_is_pair(al_tail(al_head(args))) &&
    al_equal(xav_air_type_str(al_nth(int64_t{1}, al_head(args))), "ptr")) {
    return true;
  } else {
    return xav_air_has_ptr_type_arg_p(al_tail(args));
  }
}

/// Destination and stored-value typing of a memory op (xa-air-v-check-inst-typing) given its (type T) name `mty`
/// ("none" if absent) and the operands `rem` after it: loads and l.xchg/l.xadd define exactly one value of type T,
/// stores define nothing and store a T value (a val for l.store.wb, a vector for v.store), and l.cas swaps T values.
[[nodiscard]] std::optional<std::string> xav_air_mem_value_err(XaiStrPairList dsts, std::string op, std::string mty, auto rem, XaiStrStrMap val_ty) {
  const auto d0 = al_if(al_is_pair(dsts), [&]() { return al_tail(al_head(dsts)); }, [&]() { return nullptr; });
  if (xav_air_mem_load_op_p(op)) {
    if (!(al_is_pair(dsts) && al_is_null(al_tail(dsts)))) {
      return al_cat(op, " requires exactly 1 destination");
    } else if (al_equal(op, "v.load") && (!xav_air_vec_ty_p(d0))) {
      return "v.load must produce a vec destination";
    } else if (!(al_equal(d0, mty))) {
      return al_cat(op, " destination type ", xav_air_ty_name(d0), " mismatches (type ", mty, ")");
    } else {
      return std::nullopt;
    }
  } else if (al_equal(op, "l.store") ||
    al_equal(op, "l.store.vol") ||
    al_equal(op, "l.store.rel") ||
    al_equal(op, "l.store.sc")) {
    return al_or(
      xav_air_no_dst_err(dsts, op),
      [&]() -> AlVal {
        return xav_air_opnd_in_err(
          xav_air_nth_opnd(rem, int64_t{2}),
          mty,
          val_ty,
          al_cat(op, " stored value")
        );
      }
    );
  } else if (al_equal(op, "l.storex")) {
    return al_or(
      xav_air_no_dst_err(dsts, op),
      [&]() -> AlVal {
        return xav_air_opnd_in_err(
          xav_air_nth_opnd(rem, al_fx_sub(xav_list_len(rem), int64_t{1})),
          mty,
          val_ty,
          "l.storex stored value"
        );
      }
    );
  } else if (al_equal(op, "l.store.wb")) {
    if (!al_is_null(dsts)) {
      return "l.store.wb cannot have destinations";
    } else if (!(al_equal(mty, "none") || al_equal(mty, "val"))) {
      return "l.store.wb (type T) must be val";
    } else if (!(xav_list_len(rem) == int64_t{3})) {
      return "l.store.wb expects base, offset and value operands";
    } else {
      return xav_air_opnd_in_err(
        xav_air_nth_opnd(rem, int64_t{2}),
        "val",
        val_ty,
        "l.store.wb value"
      );
    }
  } else if (al_equal(op, "v.store")) {
    return al_or(
      xav_air_no_dst_err(dsts, op),
      [&]() -> AlVal {
        return al_or(
          al_if(xav_air_vec_ty_p(mty), [&]() { return nullptr; }, [&]() { return "v.store (type T) must be a vector type"; }),
          [&]() -> AlVal {
            return xav_air_opnd_in_err(xav_air_nth_opnd(rem, int64_t{2}), "vec", val_ty, "v.store value");
          }
        );
      }
    );
  } else if (al_equal(op, "l.cas")) {
    if (!((xav_list_len(dsts) == int64_t{1}) || (xav_list_len(dsts) == int64_t{2}))) {
      return "l.cas must have 1 or 2 destinations";
    } else if (!(al_equal(d0, mty))) {
      return "l.cas old-value destination must match its (type T)";
    } else if (al_is_pair(al_tail(dsts)) &&
      (!(xav_air_ty_in_p(al_tail(al_nth(int64_t{1}, dsts)), "b1-or-raw-int")))) {
      return "l.cas success destination must be b1 or a raw integer";
    } else {
      return al_or(
        xav_air_opnd_in_err(
          xav_air_nth_opnd(rem, int64_t{2}),
          mty,
          val_ty,
          "l.cas expected value"
        ),
        [&]() -> AlVal {
          return xav_air_opnd_in_err(xav_air_nth_opnd(rem, int64_t{3}), mty, val_ty, "l.cas new value");
        }
      );
    }
  } else if (al_equal(op, "l.xchg") || al_equal(op, "l.xadd")) {
    if (al_is_pair(dsts) && al_is_null(al_tail(dsts)) && al_equal(d0, mty)) {
      return xav_air_opnd_in_err(
        xav_air_nth_opnd(rem, int64_t{2}),
        mty,
        val_ty,
        al_cat(op, " value")
      );
    } else {
      return al_cat(op, " must produce exactly 1 destination of its (type T)");
    }
  } else {
    return std::nullopt;
  }
}

/// True when `op` writes memory (store or atomic RMW), forbidding static read-only `(data ...)` as its base.
// local
[[nodiscard]] bool xav_air_mem_write_op_p(std::string op) {
  return (al_equal(op, "l.store") ||
    al_equal(op, "l.store.vol") ||
    al_equal(op, "l.store.rel") ||
    al_equal(op, "l.store.sc") ||
    al_equal(op, "l.storex") ||
    al_equal(op, "l.store.wb") ||
    al_equal(op, "v.store") ||
    al_equal(op, "l.cas") ||
    al_equal(op, "l.xchg") ||
    al_equal(op, "l.xadd"));
}

/// True when `x` is a static `(data ...)` operand.
// local
[[nodiscard]] bool xav_air_data_opnd_p(auto x) {
  return (al_is_pair(x) && al_equal(xav_air_id(al_head(x)), "data"));
}

/// Validate optional `scale` and `off` operands of `l.loadx` / `l.storex` are i64.
// local
[[nodiscard]] std::optional<std::string> xav_air_idx_tail_err(std::string op, auto rem, XaiStrStrMap val_ty) {
  const auto st_p = al_equal(op, "l.storex");
  const auto nrem = xav_list_len(rem);
  const auto sc_err = [&]() -> AlVal {
    if (nrem >= (al_truthy(st_p) ? int64_t{4} : int64_t{3})) {
      return xav_air_opnd_in_err(
        xav_air_nth_opnd(rem, int64_t{2}),
        "i64",
        val_ty,
        al_cat(op, " scale")
      );
    } else {
      return nullptr;
    }
  }();
  return al_or(
    sc_err,
    [&]() -> AlVal {
      return [&]() -> AlVal {
        if (nrem >= (al_truthy(st_p) ? int64_t{5} : int64_t{4})) {
          return xav_air_opnd_in_err(
            xav_air_nth_opnd(rem, int64_t{3}),
            "i64",
            val_ty,
            al_cat(op, " offset")
          );
        } else {
          return nullptr;
        }
      }();
    }
  );
}

/// Typing of memory and atomic ops (xa-air-v-check-inst-typing): a valid leading (type T) on every typed access (never
/// ptr: a raw pointer that leaves SSA escapes Rule P1), T equal to the loaded or stored value type, a val/ptr base
/// (never immutable `(data ...)` on writes), and i64 offset/index/scale operands.
[[nodiscard]] std::optional<std::string> xav_air_mem_typing_err(XaiStrPairList dsts, std::string op, auto args, XaiStrStrMap val_ty) {
  const auto mty = xav_air_lead_ty(args);
  const auto rem = xav_air_after_ty(args);
  const auto base_op = xav_air_nth_opnd(rem, int64_t{0});
  if (xav_air_type0_op_p(op) && al_is_null(mty)) {
    return al_cat(op, " requires a leading (type T) operand");
  } else if ((!al_is_null(mty)) && (!xav_air_valid_ty_p(mty))) {
    return al_cat(op, " has an invalid (type ", mty, ")");
  } else if (xav_air_mem_write_op_p(op) && xav_air_data_opnd_p(base_op)) {
    return al_cat(op, " illegal on immutable static data base");
  } else {
    return al_or(
      xav_air_opnd_in_err(base_op, "mem-base", val_ty, al_cat(op, " memory base")),
      [&]() -> AlVal {
        return al_or(
          xav_air_opnd_in_err(
            xav_air_nth_opnd(rem, int64_t{1}),
            "i64",
            val_ty,
            al_cat(op, ((al_equal(op, "l.loadx") || al_equal(op, "l.storex")) ? " index" : " offset"))
          ),
          [&]() -> AlVal {
            return al_or(
              al_if((al_equal(op, "l.loadx") || al_equal(op, "l.storex")), [&]() { return xav_air_idx_tail_err(op, rem, val_ty); }, [&]() { return nullptr; }),
              [&]() -> AlVal {
                return xav_air_mem_value_err(dsts, op, xav_air_ty_name(mty), rem, val_ty);
              }
            );
          }
        );
      }
    );
  }
}

/// The slot name a TC operand denotes ((sym S), (str S), (kind K) or a string literal, as xa-air-v-tc-slot-name).
[[nodiscard]] std::optional<std::string> xav_air_tc_slot_name(auto x) {
  if (al_is_str(x)) {
    return al_narrow<std::optional<std::string>>(x);
  } else if (al_is_pair(x) &&
    al_is_pair(al_tail(x)) &&
    (al_equal(xav_air_id(al_head(x)), "sym") ||
      al_equal(xav_air_id(al_head(x)), "str") ||
      al_equal(xav_air_id(al_head(x)), "kind"))) {
    const auto v = al_nth(int64_t{1}, x);
    if (al_is_sym(v)) {
      return al_str(v);
    } else if (al_is_str(v)) {
      return v;
    } else {
      return std::nullopt;
    }
  } else {
    return std::nullopt;
  }
}

/// Index check of an indexed TC access in an unprivileged module (xa-air-v-check-tc-idx): an i64 immediate (a dynamic
/// index needs a privileged module) within an array slot of `qwords` words.
[[nodiscard]] std::optional<std::string> xav_air_tc_idx_err(auto x, std::string op, std::string sname, int64_t qwords, XaiStrStrMap val_ty) {
  if (!(al_equal(xav_air_opnd_ty(x, val_ty), "i64"))) {
    return al_cat(op, " index must have type i64");
  } else if (qwords == int64_t{1}) {
    return al_cat(op, " indexed form not allowed on scalar slot ", sname);
  } else if (!xav_air_int_imm_p(x)) {
    return al_cat(op, " dynamic TC index requires privileged module");
  } else if ((al_nth(int64_t{1}, x) < int64_t{0}) || (al_nth(int64_t{1}, x) >= qwords)) {
    return al_cat(op, " index out of bounds for TC slot ", sname, ": ", al_str(al_nth(int64_t{1}, x)));
  } else {
    return std::nullopt;
  }
}

/// Typing of l.tc.store's value operand `vx`: a (type T) match, never a raw ptr, and a val for a GC-scanned slot.
[[nodiscard]] std::optional<std::string> xav_air_tc_store_val_err(auto vx, std::optional<std::string> mty, bool scanned_p, std::string sname, XaiStrStrMap val_ty) {
  const auto vty = xav_air_opnd_ty(vx, val_ty);
  if (al_is_null(vty) || ((!al_is_null(mty)) && (!(al_equal(vty, mty))))) {
    return "l.tc.store value type mismatches (type T)";
  } else if (al_equal(vty, "ptr")) {
    return "l.tc.store cannot store a raw ptr (it would leave SSA and escape Rule P1)";
  } else if (scanned_p && (!(al_equal(vty, "val")))) {
    return al_cat("Cannot store non-val type ", vty, " into GC-scanned TC slot ", sname);
  } else {
    return std::nullopt;
  }
}

/// TC op typing in an unprivileged module (xa-air-v-check-tc-op): a known slot, public unless reading the sandbox mode
/// into one i64, a (type T) matching the loaded or stored value, val values for GC-scanned slots, in-range immediate
/// indices on array slots only, and never a raw ptr in or out of the TC block.
[[nodiscard]] std::optional<std::string> xav_air_tc_typing_err(XaiStrPairList dsts, std::string op, auto args, XaiStrStrMap val_ty) {
  const auto mty = xav_air_lead_ty(args);
  const auto rem = xav_air_after_ty(args);
  const auto nrem = xav_list_len(rem);
  const auto sname = xav_air_ty_name(xav_air_tc_slot_name(xav_air_nth_opnd(rem, int64_t{0})));
  const auto row = xav_air_tc_slot_row(sname, xav_air_tc_slot_rows());
  const auto load_p = al_equal(op, "l.tc.load");
  const auto d0 = al_if(al_is_pair(dsts), [&]() { return al_tail(al_head(dsts)); }, [&]() { return nullptr; });
  if ((!al_is_null(mty)) && (!xav_air_valid_ty_p(mty))) {
    return al_cat(op, " has an invalid (type ", mty, ")");
  } else if (al_is_null(row)) {
    return al_cat("Unknown or invalid TC slot in ", op);
  } else if ((!(al_truthy(al_nth(int64_t{3}, row)))) &&
    (!(al_truthy(load_p) &&
      al_equal(sname, "sandbox") &&
      (nrem == int64_t{1}) &&
      al_is_pair(dsts) &&
      al_is_null(al_tail(dsts)) &&
      al_equal(d0, "i64")))) {
    return al_cat(op, " on privileged TC slot requires privileged module: ", sname);
  } else if (al_truthy(load_p)) {
    if (!(al_is_pair(dsts) && al_is_null(al_tail(dsts)))) {
      return "l.tc.load must have 1 destination";
    } else if ((!al_is_null(mty)) && (!(al_equal(d0, mty)))) {
      return "l.tc.load destination type mismatches (type T)";
    } else if (al_equal(d0, "ptr")) {
      return "l.tc.load cannot define a ptr destination (a raw ptr never crosses the TC block)";
    } else if (al_truthy(al_nth(int64_t{1}, row)) && (!(al_equal(d0, "val")))) {
      return al_cat("GC-scanned TC slot ", sname, " requires a val destination");
    } else if (nrem == int64_t{1}) {
      return std::nullopt;
    } else if (nrem == int64_t{2}) {
      return xav_air_tc_idx_err(al_nth(int64_t{1}, rem), op, sname, al_nth(int64_t{2}, row), val_ty);
    } else {
      return "Malformed l.tc.load operands";
    }
  } else if (!al_is_null(dsts)) {
    return "l.tc.store cannot have destinations";
  } else if (nrem == int64_t{2}) {
    return xav_air_tc_store_val_err(
      al_nth(int64_t{1}, rem),
      mty,
      al_truthy(al_nth(int64_t{1}, row)),
      sname,
      val_ty
    );
  } else if (nrem == int64_t{3}) {
    return al_or(
      xav_air_tc_idx_err(al_nth(int64_t{1}, rem), op, sname, al_nth(int64_t{2}, row), val_ty),
      [&]() -> AlVal {
        return xav_air_tc_store_val_err(
          al_nth(int64_t{2}, rem),
          mty,
          al_truthy(al_nth(int64_t{1}, row)),
          sname,
          val_ty
        );
      }
    );
  } else {
    return "Malformed l.tc.store operands";
  }
}

/// Typing of the AIR-L conversion ops l.zext/l.sext/l.trunc and l.bitcast (xa-air-v-check-inst-typing): integer
/// widening and narrowing stays among raw integers (b1 may be zero-extended), and l.bitcast reinterprets only between
/// equal-width i8..i64/f32/f64 types, never a val, ptr, b1 or vector.
[[nodiscard]] std::optional<std::string> xav_air_conv_typing_err(XaiStrPairList dsts, std::string op, auto args, XaiStrStrMap val_ty) {
  const auto mty = xav_air_lead_ty(args);
  const auto d0 = al_if(al_is_pair(dsts), [&]() { return al_tail(al_head(dsts)); }, [&]() { return nullptr; });
  const auto sty = xav_air_opnd_ty(xav_air_nth_opnd(xav_air_after_ty(args), int64_t{0}), val_ty);
  if (!(al_is_pair(dsts) && al_is_null(al_tail(dsts)))) {
    return al_cat(op, " requires exactly 1 destination");
  } else if ((!al_is_null(mty)) && (!(al_equal(d0, mty)))) {
    return al_cat(op, " destination type mismatches (type ", mty, ")");
  } else if (al_equal(op, "l.bitcast")) {
    if ((xav_air_bitcast_bytes(d0) > int64_t{0}) &&
      (xav_air_bitcast_bytes(d0) == xav_air_bitcast_bytes(sty))) {
      return std::nullopt;
    } else {
      return al_cat("Illegal l.bitcast between ", xav_air_ty_name(sty), " and ", xav_air_ty_name(d0));
    }
  } else if (!xav_air_raw_int_ty_p(d0)) {
    return al_cat(op, " must produce exactly 1 raw-int destination");
  } else if (xav_air_raw_int_ty_p(sty) || (al_equal(op, "l.zext") && al_equal(sty, "b1"))) {
    return std::nullopt;
  } else {
    return al_cat(op, " invalid source type ", xav_air_ty_name(sty));
  }
}

/// Typing of the AIR-L float, select, pointer and system ops (xa-air-v-check-inst-typing), plus fixed raw
/// destinations for l.cycles and l.cpu.has, which the compiler leaves unchecked.
[[nodiscard]] std::optional<std::string> xav_air_l_misc_typing_err(XaiStrPairList dsts, std::string op, auto args, XaiStrStrMap val_ty) {
  const auto d0 = al_if(al_is_pair(dsts), [&]() { return al_tail(al_head(dsts)); }, [&]() { return nullptr; });
  const auto a0 = xav_air_nth_opnd(args, int64_t{0});
  const auto a1 = xav_air_nth_opnd(args, int64_t{1});
  const auto a2 = xav_air_nth_opnd(args, int64_t{2});
  if (al_equal(op, "l.select")) {
    if (!(al_is_pair(dsts) && al_is_null(al_tail(dsts)))) {
      return "l.select requires exactly 1 destination";
    } else if (!(al_equal(xav_air_opnd_ty(a0, val_ty), "b1"))) {
      return "l.select condition must be b1";
    } else if (al_equal(xav_air_opnd_ty(a1, val_ty), d0) && al_equal(xav_air_opnd_ty(a2, val_ty), d0)) {
      return std::nullopt;
    } else {
      return "l.select arm types must match its destination type";
    }
  } else if (al_equal(op, "l.fcmp")) {
    const auto has_p = xav_air_sym_opnd_p(a0);
    const auto rem = al_if(al_truthy(has_p), [&]() { return al_tail(args); }, [&]() { return args; });
    const auto p0 = al_if(al_truthy(has_p), [&]() { return al_string_downcase(al_str(al_nth(int64_t{1}, a0))); }, [&]() { return "eq"; });
    const auto pok = (al_equal(p0, "eq") ||
      al_equal(p0, "ne") ||
      al_equal(p0, "lt") ||
      al_equal(p0, "le") ||
      al_equal(p0, "gt") ||
      al_equal(p0, "ge") ||
      al_equal(p0, "oeq") ||
      al_equal(p0, "one") ||
      al_equal(p0, "olt") ||
      al_equal(p0, "ole") ||
      al_equal(p0, "ogt") ||
      al_equal(p0, "oge") ||
      al_equal(p0, "ueq") ||
      al_equal(p0, "une") ||
      al_equal(p0, "ult") ||
      al_equal(p0, "ule") ||
      al_equal(p0, "ugt") ||
      al_equal(p0, "uge") ||
      al_equal(p0, "ord") ||
      al_equal(p0, "uno") ||
      al_equal(p0, "==") ||
      al_equal(p0, "!=") ||
      al_equal(p0, "<") ||
      al_equal(p0, "<=") ||
      al_equal(p0, ">") ||
      al_equal(p0, ">="));
    const auto t0 = xav_air_opnd_ty(xav_air_nth_opnd(rem, int64_t{0}), val_ty);
    const auto t1 = xav_air_opnd_ty(xav_air_nth_opnd(rem, int64_t{1}), val_ty);
    return al_or(
      al_if(al_truthy(pok), [&]() { return nullptr; }, [&]() { return al_cat("l.fcmp unknown predicate: ", p0); }),
      [&]() -> AlVal {
        return al_or(
          xav_air_dst1_err(dsts, "b1", op),
          [&]() -> AlVal {
            return al_if((xav_air_ty_in_p(t0, "float") && al_equal(t0, t1)), [&]() { return nullptr; }, [&]() { return "l.fcmp expects matching float operands"; });
          }
        );
      }
    );
  } else if (al_equal(op, "l.fadd") ||
    al_equal(op, "l.fsub") ||
    al_equal(op, "l.fmul") ||
    al_equal(op, "l.fdiv") ||
    al_equal(op, "l.fsqrt") ||
    al_equal(op, "l.fma") ||
    al_equal(op, "l.fmsub")) {
    return al_or(
      xav_air_dst1_err(dsts, "float", op),
      [&]() -> AlVal {
        return xav_air_opnds_in_err(args, d0, val_ty, op, int64_t{0});
      }
    );
  } else if (al_equal(op, "l.fmin") ||
    al_equal(op, "l.fmax") ||
    al_equal(op, "l.ffloor") ||
    al_equal(op, "l.fceil") ||
    al_equal(op, "l.ftrunc")) {
    return al_or(
      xav_air_dst1_err(dsts, "f64", op),
      [&]() -> AlVal {
        return xav_air_opnds_in_err(args, "f64", val_ty, op, int64_t{0});
      }
    );
  } else if (al_equal(op, "l.cvt.i64.f64")) {
    return al_or(
      xav_air_dst1_err(dsts, "i64", op),
      [&]() -> AlVal {
        return xav_air_opnds_in_err(args, "f64", val_ty, op, int64_t{0});
      }
    );
  } else if (al_equal(op, "l.cvt.f64.i64")) {
    return al_or(
      xav_air_dst1_err(dsts, "f64", op),
      [&]() -> AlVal {
        return xav_air_opnds_in_err(args, "i64", val_ty, op, int64_t{0});
      }
    );
  } else if (al_equal(op, "l.cvt.f32.f64")) {
    return al_or(
      xav_air_dst1_err(dsts, "f32", op),
      [&]() -> AlVal {
        return xav_air_opnds_in_err(args, "f64", val_ty, op, int64_t{0});
      }
    );
  } else if (al_equal(op, "l.cvt.f64.f32")) {
    return al_or(
      xav_air_dst1_err(dsts, "f64", op),
      [&]() -> AlVal {
        return xav_air_opnds_in_err(args, "f32", val_ty, op, int64_t{0});
      }
    );
  } else if (al_equal(op, "l.val.bits")) {
    return al_or(
      xav_air_dst1_err(dsts, "i64", op),
      [&]() -> AlVal {
        return xav_air_opnd_in_err(a0, "val", val_ty, "l.val.bits operand");
      }
    );
  } else if (al_equal(op, "l.fix.word")) {
    return al_or(
      xav_air_dst1_err(dsts, "val", op),
      [&]() -> AlVal {
        return xav_air_opnd_in_err(a0, "i64", val_ty, "l.fix.word operand");
      }
    );
  } else if (al_equal(op, "l.addr")) {
    return al_or(
      xav_air_dst1_err(dsts, "ptr", op),
      [&]() -> AlVal {
        return xav_air_opnd_in_err(a0, "val", val_ty, "l.addr operand");
      }
    );
  } else if (al_equal(op, "l.i64.to.ptr")) {
    return al_or(
      xav_air_dst1_err(dsts, "ptr", op),
      [&]() -> AlVal {
        return xav_air_opnd_in_err(a0, "i64", val_ty, "l.i64.to.ptr operand");
      }
    );
  } else if (al_equal(op, "l.ptr.to.i64")) {
    return al_or(
      xav_air_dst1_err(dsts, "i64", op),
      [&]() -> AlVal {
        return xav_air_opnd_in_err(a0, "ptr", val_ty, "l.ptr.to.i64 operand");
      }
    );
  } else if (al_equal(op, "l.ptr.add")) {
    return al_or(
      xav_air_dst1_err(dsts, "ptr", op),
      [&]() -> AlVal {
        return al_or(
          xav_air_opnd_in_err(a0, "ptr", val_ty, "l.ptr.add base"),
          [&]() -> AlVal {
            return xav_air_opnd_in_err(a1, "i64", val_ty, "l.ptr.add offset");
          }
        );
      }
    );
  } else if (al_equal(op, "l.alloca")) {
    return al_or(
      xav_air_dst1_err(dsts, "ptr", op),
      [&]() -> AlVal {
        return [&]() -> AlVal {
          if (xav_air_int_imm_p(a0) &&
            (al_nth(int64_t{1}, a0) >= int64_t{1}) &&
            (al_nth(int64_t{1}, a0) <= int64_t{65536})) {
            return nullptr;
          } else {
            return "l.alloca size must be (i N) in 1..65536";
          }
        }();
      }
    );
  } else if (al_equal(op, "l.sym.addr")) {
    return al_or(
      xav_air_dst1_err(dsts, "i64", op),
      [&]() -> AlVal {
        return al_if(xav_air_sym_opnd_p(a0), [&]() { return nullptr; }, [&]() { return "l.sym.addr expects a (sym NAME)"; });
      }
    );
  } else if (al_equal(op, "l.alloc") || al_equal(op, "l.alloc.fill")) {
    return al_or(
      xav_air_dst1_err(dsts, "ptr", op),
      [&]() -> AlVal {
        return al_or(
          xav_air_opnd_in_err(a0, "i64", val_ty, al_cat(op, " size")),
          [&]() -> AlVal {
            return al_or(
              xav_air_opnd_in_err(a1, "i64", val_ty, al_cat(op, " header")),
              [&]() -> AlVal {
                return [&]() -> AlVal {
                  if (al_equal(op, "l.alloc.fill") &&
                    (!(xav_air_ty_in_p(xav_air_opnd_ty(a2, val_ty), "scalar") ||
                      al_equal(xav_air_opnd_ty(a2, val_ty), "val") ||
                      al_equal(xav_air_opnd_ty(a2, val_ty), "b1")))) {
                    return "l.alloc.fill fill operand must be a non-ptr scalar or val";
                  } else {
                    return nullptr;
                  }
                }();
              }
            );
          }
        );
      }
    );
  } else if (al_equal(op, "l.tag")) {
    return al_or(
      xav_air_dst1_err(dsts, "val", op),
      [&]() -> AlVal {
        return al_or(
          xav_air_opnd_in_err(a0, "ptr", val_ty, "l.tag operand"),
          [&]() -> AlVal {
            return [&]() -> AlVal {
              if (xav_air_int_imm_p(a1) &&
                (al_nth(int64_t{1}, a1) >= int64_t{1}) &&
                (al_nth(int64_t{1}, a1) <= int64_t{6})) {
                return nullptr;
              } else {
                return "l.tag tag must be an (i N) in 1..6";
              }
            }();
          }
        );
      }
    );
  } else if (al_equal(op, "l.clo.self")) {
    return xav_air_dst1_err(dsts, "val", op);
  } else if (al_equal(op, "l.cycles")) {
    return xav_air_dst1_err(dsts, "i64", op);
  } else if (al_equal(op, "l.cpu.has")) {
    return al_or(
      xav_air_dst1_err(dsts, "b1-or-raw-int", op),
      [&]() -> AlVal {
        return al_if(xav_air_sym_opnd_p(a0), [&]() { return nullptr; }, [&]() { return "l.cpu.has expects a (sym FEATURE)"; });
      }
    );
  } else if (al_equal(op, "l.sys")) {
    return al_or(
      xav_air_dst1_err(dsts, "i64", op),
      [&]() -> AlVal {
        return al_or(
          al_if(xav_air_sym_opnd_p(a0), [&]() { return nullptr; }, [&]() { return "l.sys operand 0 must be a (sym SYSCALL)"; }),
          [&]() -> AlVal {
            return xav_air_opnds_in_err(al_tail(args), "i64-or-ptr", val_ty, op, int64_t{1});
          }
        );
      }
    );
  } else if (al_equal(op, "l.memcpy")) {
    return al_or(
      xav_air_no_dst_err(dsts, op),
      [&]() -> AlVal {
        return al_or(
          xav_air_opnd_in_err(a0, "ptr", val_ty, "l.memcpy destination"),
          [&]() -> AlVal {
            return al_or(
              xav_air_opnd_in_err(a1, "ptr", val_ty, "l.memcpy source"),
              [&]() -> AlVal {
                return xav_air_opnd_in_err(a2, "i64", val_ty, "l.memcpy size");
              }
            );
          }
        );
      }
    );
  } else if (al_equal(op, "l.memset")) {
    return al_or(
      xav_air_no_dst_err(dsts, op),
      [&]() -> AlVal {
        return al_or(
          xav_air_opnd_in_err(a0, "ptr", val_ty, "l.memset destination"),
          [&]() -> AlVal {
            return al_or(
              xav_air_opnd_in_err(a1, "i64-or-i8", val_ty, "l.memset byte"),
              [&]() -> AlVal {
                return xav_air_opnd_in_err(a2, "i64", val_ty, "l.memset size");
              }
            );
          }
        );
      }
    );
  } else if (al_equal(op, "l.fence") || al_equal(op, "l.spin-hint")) {
    return xav_air_no_dst_err(dsts, op);
  } else {
    return std::nullopt;
  }
}

/// Typing of the AIR-L integer ops (xa-air-v-check-inst-typing): raw-integer ALU ops, (i64 b1) overflow and carry ops
/// on i64 operands, and b1 integer/pointer comparisons; the remaining AIR-L ops dispatch to the conversion and misc
/// rules.
[[nodiscard]] std::optional<std::string> xav_air_l_typing_err(XaiStrPairList dsts, std::string op, auto args, XaiStrStrMap val_ty) {
  if (xav_air_raw_int_op_p(op)) {
    return al_or(
      xav_air_dst1_err(dsts, "raw-int", op),
      [&]() -> AlVal {
        return xav_air_opnds_in_err(args, "raw-int", val_ty, op, int64_t{0});
      }
    );
  } else if (xav_air_ovf_op_p(op)) {
    if (al_is_pair(dsts) &&
      al_is_pair(al_tail(dsts)) &&
      al_is_null(al_tail(al_tail(dsts))) &&
      al_equal(al_tail(al_head(dsts)), "i64") &&
      al_equal(al_tail(al_nth(int64_t{1}, dsts)), "b1")) {
      return xav_air_opnds_in_err(args, "i64", val_ty, op, int64_t{0});
    } else {
      return al_cat(op, " must have destinations (i64 b1)");
    }
  } else if (xav_air_int_cmp_op_p(op)) {
    return al_or(
      xav_air_dst1_err(dsts, "b1", op),
      [&]() -> AlVal {
        return xav_air_opnds_in_err(args, "int-or-ptr", val_ty, op, int64_t{0});
      }
    );
  } else if (al_equal(op, "l.zext") ||
    al_equal(op, "l.sext") ||
    al_equal(op, "l.trunc") ||
    al_equal(op, "l.bitcast")) {
    return xav_air_conv_typing_err(dsts, op, args, val_ty);
  } else {
    return xav_air_l_misc_typing_err(dsts, op, args, val_ty);
  }
}

/// Typing of AIR-H ops (xa-air-v-check-inst-typing): val operands and destinations for the generic value ops, b1 for
/// predicates, the f64 box/unbox pair, refine preserving its input type, val/i64 indices, arena exits passing vals
/// through both operands and destinations, typed struct construction/field access, val h.case dispatch, a (blk HANDLER)
/// catch entry, a val result for h.clo.new, and no result for the void catch, arena-entry and fuel ops.
[[nodiscard]] std::optional<std::string> xav_air_h_typing_err(XaiStrPairList dsts, std::string op, auto args, XaiStrStrMap val_ty) {
  const auto d0 = al_if(al_is_pair(dsts), [&]() { return al_tail(al_head(dsts)); }, [&]() { return nullptr; });
  if (al_equal(op, "h.refine")) {
    if (al_is_pair(dsts) &&
      al_is_null(al_tail(dsts)) &&
      al_is_str(d0) &&
      al_equal(d0, xav_air_opnd_ty(xav_air_nth_opnd(args, int64_t{0}), val_ty))) {
      return std::nullopt;
    } else {
      return "h.refine destination type must match its input type";
    }
  } else if (al_equal(op, "h.f64.unbox")) {
    return al_or(
      xav_air_dst1_err(dsts, "f64", op),
      [&]() -> AlVal {
        return xav_air_opnds_in_err(args, "val", val_ty, op, int64_t{0});
      }
    );
  } else if (al_equal(op, "h.f64.box")) {
    return al_or(
      xav_air_dst1_err(dsts, "val", op),
      [&]() -> AlVal {
        return xav_air_opnds_in_err(args, "f64", val_ty, op, int64_t{0});
      }
    );
  } else if (xav_air_h_pred_op_p(op)) {
    return al_or(
      xav_air_dst1_err(dsts, "b1", op),
      [&]() -> AlVal {
        return xav_air_opnds_in_err(
          al_if((al_equal(op, "h.is") && xav_air_kind_opnd_p(al_head(args))), [&]() { return al_tail(args); }, [&]() { return args; }),
          "val",
          val_ty,
          op,
          int64_t{0}
        );
      }
    );
  } else if (al_equal(op, "h.const")) {
    return xav_air_dst1_err(dsts, "val", op);
  } else if (xav_air_h_val_op_p(op)) {
    return al_or(
      xav_air_dst1_err(dsts, "val", op),
      [&]() -> AlVal {
        return xav_air_opnds_in_err(
          al_if((al_equal(op, "h.check") && xav_air_kind_opnd_p(al_head(args))), [&]() { return al_tail(args); }, [&]() { return args; }),
          "val",
          val_ty,
          op,
          int64_t{0}
        );
      }
    );
  } else if (al_equal(op, "h.vec.ref") ||
    al_equal(op, "h.vec.set") ||
    al_equal(op, "h.vec.set.reuse") ||
    al_equal(op, "h.str.byte")) {
    return al_or(
      xav_air_dst1_err(dsts, "val", op),
      [&]() -> AlVal {
        return al_or(
          xav_air_opnd_in_err(
            xav_air_nth_opnd(args, int64_t{0}),
            "val",
            val_ty,
            al_cat(op, " operand 0")
          ),
          [&]() -> AlVal {
            return al_or(
              xav_air_opnd_in_err(
                xav_air_nth_opnd(args, int64_t{1}),
                "val-or-i64",
                val_ty,
                al_cat(op, " index")
              ),
              [&]() -> AlVal {
                return [&]() -> AlVal {
                  if (al_equal(op, "h.vec.set") || al_equal(op, "h.vec.set.reuse")) {
                    return xav_air_opnd_in_err(
                      xav_air_nth_opnd(args, int64_t{2}),
                      "val",
                      val_ty,
                      al_cat(op, " element")
                    );
                  } else {
                    return nullptr;
                  }
                }();
              }
            );
          }
        );
      }
    );
  } else if (al_equal(op, "h.arena.exit")) {
    if (xav_list_len(dsts) == xav_list_len(args)) {
      return al_or(
        xav_air_dsts_in_err(dsts, "val", op),
        [&]() -> AlVal {
          return xav_air_opnds_in_err(args, "val", val_ty, op, int64_t{0});
        }
      );
    } else {
      return "h.arena.exit destination count must equal its operand count";
    }
  } else if (al_equal(op, "h.clo.new")) {
    return xav_air_dst1_err(dsts, "val", op);
  } else if (al_equal(op, "h.struct.new")) {
    const auto k = al_if(al_is_pair(args), [&]() { return xav_air_struct_kind(al_head(args), val_ty); }, [&]() { return nullptr; });
    const auto rem = al_if(al_is_null(k), [&]() { return args; }, [&]() { return al_tail(args); });
    const auto fcls = [&]() -> AlVal {
      if (al_equal(k, "raw-i64-struct")) {
        return "i64";
      } else if (al_equal(k, "raw-f64-struct")) {
        return "f64";
      } else {
        return "val";
      }
    }();
    return al_or(
      xav_air_dst1_err(dsts, "val", op),
      [&]() -> AlVal {
        return xav_air_opnds_in_err(rem, fcls, val_ty, op, (al_is_null(k) ? int64_t{0} : int64_t{1}));
      }
    );
  } else if (al_equal(op, "h.struct.get")) {
    const auto nargs = xav_list_len(args);
    const auto k = al_if((nargs == int64_t{3}), [&]() { return xav_air_struct_kind(al_head(args), val_ty); }, [&]() { return nullptr; });
    const auto rem = al_if((nargs == int64_t{3}), [&]() { return al_tail(args); }, [&]() { return args; });
    const auto dcls = [&]() -> AlVal {
      if (al_equal(k, "raw-i64-struct")) {
        return "i64";
      } else if (al_equal(k, "raw-f64-struct")) {
        return "f64";
      } else {
        return "val";
      }
    }();
    if ((nargs == int64_t{3}) && al_is_null(k)) {
      return "h.struct.get 3-operand form requires a valid struct kind";
    } else {
      return al_or(
        xav_air_dst1_err(dsts, dcls, op),
        [&]() -> AlVal {
          return al_or(
            xav_air_opnd_in_err(
              xav_air_nth_opnd(rem, int64_t{0}),
              "val",
              val_ty,
              "h.struct.get struct"
            ),
            [&]() -> AlVal {
              return xav_air_opnd_in_err(
                xav_air_nth_opnd(rem, int64_t{1}),
                "val-or-i64",
                val_ty,
                "h.struct.get index"
              );
            }
          );
        }
      );
    }
  } else if (al_equal(op, "h.case")) {
    return al_or(
      xav_air_dsts_in_err(dsts, "val", op),
      [&]() -> AlVal {
        return xav_air_opnd_in_err(
          xav_air_nth_opnd(args, int64_t{0}),
          "val",
          val_ty,
          "h.case scrutinee"
        );
      }
    );
  } else if (al_equal(op, "h.catch.enter")) {
    return al_or(
      xav_air_no_dst_err(dsts, op),
      [&]() -> AlVal {
        return [&]() -> AlVal {
          if (al_is_pair(args) &&
            al_is_null(al_tail(args)) &&
            al_is_pair(al_head(args)) &&
            al_equal(xav_air_id(al_head(al_head(args))), "blk")) {
            return nullptr;
          } else {
            return "h.catch.enter requires exactly 1 (blk HANDLER) argument";
          }
        }();
      }
    );
  } else if (al_equal(op, "h.catch.exit") || al_equal(op, "h.arena.enter") || al_equal(op, "h.fuel")) {
    return xav_air_no_dst_err(dsts, op);
  } else {
    return std::nullopt;
  }
}

/// Check the mixed-shape signed dot and binary16 forms without relying on a compiler-side type check.
// local
[[nodiscard]] std::optional<std::string> xav_air_fpx_typing_err(XaiStrPairList dsts, std::string op, auto args, XaiStrStrMap val_ty) {
  const auto a = xav_air_nth_opnd(args, int64_t{0});
  const auto b = xav_air_nth_opnd(args, int64_t{1});
  const auto ty = xav_air_opnd_ty(b, val_ty);
  if (al_equal(op, "l.f16.widen")) {
    return al_or(
      xav_air_dst1_err(dsts, "f32", op),
      [&]() -> AlVal {
        return xav_air_opnd_in_err(a, "i64", val_ty, op);
      }
    );
  } else if (al_equal(op, "l.f16.narrow")) {
    return al_or(
      xav_air_dst1_err(dsts, "i64", op),
      [&]() -> AlVal {
        return xav_air_opnd_in_err(a, "f32", val_ty, op);
      }
    );
  } else if (al_equal(op, "v.f16.widen")) {
    return al_or(
      xav_air_dst1_err(dsts, "vec:f32:4", op),
      [&]() -> AlVal {
        return al_or(
          xav_air_opnd_in_err(a, "vec:i16:8", val_ty, op),
          [&]() -> AlVal {
            return [&]() -> AlVal {
              if (xav_air_int_imm_p(b) &&
                (xav_list_len(b) == int64_t{2}) &&
                (al_equal(al_nth(int64_t{1}, b), int64_t{0}) || al_equal(al_nth(int64_t{1}, b), int64_t{1}))) {
                return nullptr;
              } else {
                return "v.f16.widen requires an (i 0) or (i 1) half selector";
              }
            }();
          }
        );
      }
    );
  } else if (al_equal(op, "v.f16.narrow")) {
    return al_or(
      xav_air_dst1_err(dsts, "vec:i16:8", op),
      [&]() -> AlVal {
        return xav_air_opnds_in_err(args, "vec:f32:4", val_ty, op, int64_t{0});
      }
    );
  } else {
    return al_or(
      xav_air_dst1_err(dsts, "vec:i32:4", op),
      [&]() -> AlVal {
        return al_or(
          xav_air_opnd_in_err(a, "vec:i32:4", val_ty, op),
          [&]() -> AlVal {
            return [&]() -> AlVal {
              if ((al_equal(ty, "vec:i16:8") || al_equal(ty, "vec:i8:16")) &&
                al_equal(ty, xav_air_opnd_ty(xav_air_nth_opnd(args, int64_t{2}), val_ty))) {
                return nullptr;
              } else {
                return "v.sdot requires matching i8x16 or i16x8 operands";
              }
            }();
          }
        );
      }
    );
  }
}

/// Typing of the SIMD ops: vector operands and destinations, scalar lanes in and out, and an i64 movemask.
[[nodiscard]] std::optional<std::string> xav_air_v_typing_err(XaiStrPairList dsts, std::string op, auto args, XaiStrStrMap val_ty) {
  const auto mty = xav_air_lead_ty(args);
  const auto rem = xav_air_after_ty(args);
  const auto d0 = al_if(al_is_pair(dsts), [&]() { return al_tail(al_head(dsts)); }, [&]() { return nullptr; });
  if (al_equal(op, "v.add") ||
    al_equal(op, "v.sub") ||
    al_equal(op, "v.mul") ||
    al_equal(op, "v.min") ||
    al_equal(op, "v.max") ||
    al_equal(op, "v.fma") ||
    al_equal(op, "v.cmpeq") ||
    al_equal(op, "v.cmpgt") ||
    al_equal(op, "v.or") ||
    al_equal(op, "v.and") ||
    al_equal(op, "v.xor") ||
    al_equal(op, "v.div") ||
    al_equal(op, "v.sqrt")) {
    return al_or(
      xav_air_dst1_err(dsts, "vec", op),
      [&]() -> AlVal {
        return xav_air_opnds_in_err(args, "vec", val_ty, op, int64_t{0});
      }
    );
  } else if (al_equal(op, "v.broadcast")) {
    return al_or(
      xav_air_dst1_err(dsts, "vec", op),
      [&]() -> AlVal {
        return xav_air_opnd_in_err(
          xav_air_nth_opnd(rem, int64_t{0}),
          "scalar",
          val_ty,
          "v.broadcast lane"
        );
      }
    );
  } else if (al_equal(op, "v.pack") || al_equal(op, "v.packh")) {
    const auto t0 = xav_air_opnd_ty(xav_air_nth_opnd(rem, int64_t{0}), val_ty);
    const auto t1 = xav_air_opnd_ty(xav_air_nth_opnd(rem, int64_t{1}), val_ty);
    if (!(al_is_str(mty) &&
      (al_equal(mty, "vec:f64:2") || (al_equal(op, "v.pack") && al_equal(mty, "vec:f64:4"))))) {
      return al_cat(op, " needs a leading (type (vec f64 2|4))");
    } else if (!(al_is_pair(dsts) && al_is_null(al_tail(dsts)) && al_equal(d0, mty))) {
      return al_cat(op, " needs one destination matching its (type T)");
    } else if (al_equal(op, "v.packh") || al_equal(mty, "vec:f64:4")) {
      if (al_equal(t0, "vec:f64:2") && al_equal(t1, "vec:f64:2")) {
        return std::nullopt;
      } else {
        return al_cat(op, " requires two (vec f64 2) operands");
      }
    } else {
      if ((al_equal(t0, "f64") && al_equal(t1, "f64")) ||
        (al_equal(t0, "vec:f64:2") && al_equal(t1, "vec:f64:2"))) {
        return std::nullopt;
      } else {
        return "v.pack (vec f64 2) requires two f64 or two (vec f64 2) operands";
      }
    }
  } else if (al_equal(op, "v.widen")) {
    return al_or(
      xav_air_dst1_err(dsts, "vec", op),
      [&]() -> AlVal {
        return xav_air_opnd_in_err(xav_air_nth_opnd(rem, int64_t{0}), "vec", val_ty, "v.widen operand");
      }
    );
  } else if (al_equal(op, "v.movemask")) {
    return al_or(
      xav_air_dst1_err(dsts, "i64", op),
      [&]() -> AlVal {
        return xav_air_opnd_in_err(
          xav_air_nth_opnd(rem, int64_t{0}),
          "vec",
          val_ty,
          "v.movemask operand"
        );
      }
    );
  } else if (al_equal(op, "v.extract")) {
    if (!(al_is_str(mty) && (xav_air_vec_ty_p(mty) || xav_air_ty_in_p(mty, "scalar")))) {
      return "v.extract needs a leading lane or vector (type T)";
    } else if (!(al_is_pair(dsts) && al_is_null(al_tail(dsts)) && al_equal(d0, mty))) {
      return "v.extract needs one destination of its (type T)";
    } else if (!(xav_air_int_imm_p(xav_air_nth_opnd(rem, int64_t{1})) &&
      (al_nth(int64_t{1}, xav_air_nth_opnd(rem, int64_t{1})) >= int64_t{0}))) {
      return "v.extract expects a vector and an immediate index";
    } else {
      return xav_air_opnd_in_err(
        xav_air_nth_opnd(rem, int64_t{0}),
        "vec",
        val_ty,
        "v.extract operand"
      );
    }
  } else if (al_equal(op, "v.reduce")) {
    const auto r1 = al_if(xav_air_sym_opnd_p(al_head(args)), [&]() { return al_tail(args); }, [&]() { return args; });
    const auto r2 = xav_air_after_ty(r1);
    return al_or(
      xav_air_dst1_err(dsts, "scalar", op),
      [&]() -> AlVal {
        return xav_air_opnd_in_err(xav_air_nth_opnd(r2, int64_t{0}), "vec", val_ty, "v.reduce operand");
      }
    );
  } else if (al_equal(op, "v.zeroupper")) {
    if (al_is_null(dsts) && al_is_null(args)) {
      return std::nullopt;
    } else {
      return "v.zeroupper takes no operands and no destinations";
    }
  } else {
    return std::nullopt;
  }
}

/// Check a list of operands against expected types for a call, edge or return, also requiring equal counts (a
/// `var-results` return may stop early, as in xa-air-v-check-ret-types).
[[nodiscard]] std::optional<std::string> xav_air_opnds_match_err(auto xs, XaiStrList tys, XaiStrStrMap val_ty, std::string what, int64_t i, bool short_ok) {
  if (al_is_null(xs) && (short_ok || al_is_null(tys))) {
    return std::nullopt;
  } else if (al_is_null(xs) || al_is_null(tys)) {
    return al_cat(what, " operand count mismatch");
  } else {
    return al_or(
      xav_air_opnd_in_err(
        al_head(xs),
        al_head(tys),
        val_ty,
        al_cat(what, " operand ", al_str(i))
      ),
      [&]() -> AlVal {
        return xav_air_opnds_match_err(
          al_tail(xs),
          al_tail(tys),
          val_ty,
          what,
          al_fx_add(i, int64_t{1}),
          short_ok
        );
      }
    );
  }
}

/// Check call destinations against a callee's declared result types (count and order).
[[nodiscard]] std::optional<std::string> xav_air_dsts_match_err(XaiStrPairList dsts, XaiStrList tys, std::string what) {
  if (al_is_null(dsts) && al_is_null(tys)) {
    return std::nullopt;
  } else if (al_is_null(dsts) || al_is_null(tys)) {
    return al_cat(what, " result count mismatch");
  } else if (!(al_equal(al_tail(al_head(dsts)), al_head(tys)))) {
    return al_cat(what, " result '", al_head(al_head(dsts)), "' must have type ", al_head(tys), " (got ", al_tail(al_head(dsts)), ")");
  } else {
    return xav_air_dsts_match_err(al_tail(dsts), al_tail(tys), what);
  }
}

/// The callee name of a call or tail call whose first operand is (sym F) or a string, or nil.
[[nodiscard]] std::optional<std::string> xav_air_callee_name(auto args) {
  const auto c0 = xav_air_nth_opnd(args, int64_t{0});
  if (al_is_str(c0)) {
    return c0;
  } else if (xav_air_sym_opnd_p(c0)) {
    return xav_air_id(al_nth(int64_t{1}, c0));
  } else {
    return std::nullopt;
  }
}

/// Resolve the module signature `(param-types . result-types)` of a direct call or tail call callee, or nil.
[[nodiscard]] AlVal xav_air_direct_sig(auto op, auto args, std::unordered_map<std::string, AlVal> sigm) {
  if (al_equal(op, "call") ||
    al_equal(op, "call.u") ||
    al_equal(op, "tailcall") ||
    al_equal(op, "tailcall.u")) {
    const auto cn = xav_air_callee_name(args);
    if (al_is_null(cn)) {
      return nullptr;
    } else {
      return al_map_get_or(sigm, cn, nullptr);
    }
  } else {
    return nullptr;
  }
}

/// Tests whether every type of a type list is val.
[[nodiscard]] bool xav_air_all_val_tys_p(XaiStrList tys) {
  if (al_is_null(tys)) {
    return true;
  } else if (al_equal(al_head(tys), "val")) {
    return xav_air_all_val_tys_p(al_tail(tys));
  } else {
    return false;
  }
}

/// Check call.ext C arguments from index `i`: raw i64, ptr, f64 or f32 only (never a val), and no f32 at or past
/// `nfixed` when `nfixed` > 0 (variadic arguments are promoted), as xa-air-v-check-ext-args.
[[nodiscard]] std::optional<std::string> xav_air_ext_args_err(auto xs, int64_t i, int64_t nfixed, std::string op, XaiStrStrMap val_ty) {
  if (!al_is_pair(xs)) {
    return std::nullopt;
  } else {
    const auto ty = xav_air_opnd_ty(al_head(xs), val_ty);
    if (!(al_equal(ty, "i64") || al_equal(ty, "ptr") || al_equal(ty, "f64") || al_equal(ty, "f32"))) {
      return al_cat(op, " C argument ", al_str(i), " must be raw i64/ptr/f64/f32 (got ", xav_air_ty_name(ty), ")");
    } else if ((nfixed > int64_t{0}) && (i >= nfixed) && al_equal(ty, "f32")) {
      return al_cat(op, " variadic C argument ", al_str(i), " must be promoted to i64/ptr/f64 (got f32)");
    } else {
      return xav_air_ext_args_err(al_tail(xs), al_fx_add(i, int64_t{1}), nfixed, op, val_ty);
    }
  }
}

/// Typing of call.ext / call.ext.raw after the `(sym C_NAME) (i nfixed)` metadata the parser checks
/// (xa-air-v-check-ext-call): raw C arguments and at most one raw i64, f64 or f32 result. Unlike the compiler, no ptr
/// result: a C return value is unchecked, so a ptr (and through l.tag a val) minted from it would forge provenance.
[[nodiscard]] std::optional<std::string> xav_air_ext_call_typing_err(XaiStrPairList dsts, std::string op, auto args, XaiStrStrMap val_ty) {
  const auto nf = xav_air_nth_opnd(args, int64_t{1});
  const auto nfixed = al_if(xav_air_int_imm_p(nf), [&]() { return al_nth(int64_t{1}, nf); }, [&]() { return int64_t{0}; });
  const auto d0 = al_if(al_is_pair(dsts), [&]() { return al_tail(al_head(dsts)); }, [&]() { return nullptr; });
  if (al_is_pair(dsts) && al_is_pair(al_tail(dsts))) {
    return al_cat(op, " supports at most 1 return value");
  } else if (al_equal(d0, "ptr")) {
    return al_cat(op, " cannot define a ptr destination (a C result is unchecked)");
  } else if (al_is_pair(dsts) && (!(al_equal(d0, "i64") || al_equal(d0, "f64") || al_equal(d0, "f32")))) {
    return al_cat(op, " return must be raw i64/f64/f32 (got ", xav_air_ty_name(d0), ")");
  } else {
    return xav_air_ext_args_err(
      al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return al_tail(al_tail(args)); }, [&]() { return nullptr; }),
      int64_t{0},
      nfixed,
      op,
      val_ty
    );
  }
}

/// Typing of calls: a direct call must name a module function and match its signature (xa-air-v-check-call-sig-*),
/// closure calls (call.clo and h.mv.call) take val callee/arguments and define only val destinations, C calls follow
/// xav-air-ext-call-typing-err, and no call.rt whose result types are unchecked may define a raw ptr.
[[nodiscard]] std::optional<std::string> xav_air_call_typing_err(XaiStrPairList dsts, std::string op, auto args, XaiStrStrMap val_ty, std::unordered_map<std::string, AlVal> sigm) {
  if (al_equal(op, "call.ext") || al_equal(op, "call.ext.raw")) {
    return xav_air_ext_call_typing_err(dsts, op, args, val_ty);
  } else if (al_equal(op, "call") || al_equal(op, "call.u")) {
    const auto sig = xav_air_direct_sig(op, args, sigm);
    if (al_is_null(sig)) {
      return al_cat(op, " target must be a function of this module (got ", xav_air_ty_name(xav_air_callee_name(args)), ")");
    } else {
      return al_or(
        xav_air_opnds_match_err(
          al_tail(args),
          al_head(sig),
          val_ty,
          al_cat(op, " argument"),
          int64_t{0},
          false
        ),
        [&]() -> AlVal {
          return xav_air_dsts_match_err(dsts, al_tail(sig), op);
        }
      );
    }
  } else if (al_equal(op, "call.clo") || al_equal(op, "h.mv.call")) {
    return al_or(
      xav_air_dsts_in_err(dsts, "val", op),
      [&]() -> AlVal {
        return xav_air_opnds_in_err(args, "val", val_ty, op, int64_t{0});
      }
    );
  } else if (xav_air_has_ptr_dst_p(dsts)) {
    return al_cat(op, " cannot define a ptr destination (its result types are unchecked)");
  } else {
    return std::nullopt;
  }
}

/// The ptr provenance and closure rules for h.clo.new: the target must be a module function whose parameters and
/// results are all val or (with zero captures) a known static builtin closure (matching xa-be-x64-clo-lbl), and
/// every captured env operand must be a val so no raw word or ptr enters the GC-scanned closure env.
[[nodiscard]] std::optional<std::string> xav_air_clo_new_err(auto args, XaiStrStrMap val_ty, std::unordered_map<std::string, AlVal> sigm, XaiStrSet bclos) {
  const auto cn = xav_air_callee_name(args);
  const auto caps = al_if(al_is_pair(args), [&]() { return al_tail(args); }, [&]() { return nullptr; });
  const auto sig = al_if(al_is_null(cn), [&]() { return nullptr; }, [&]() { return al_map_get_or(sigm, cn, nullptr); });
  if (al_is_null(cn)) {
    return "h.clo.new target must be a (sym FN)";
  } else if (xav_air_bi_alias_p((*cn))) {
    if (al_is_null(caps) && al_has(bclos, al_sub(cn, int64_t{7}, al_len(cn)))) {
      return std::nullopt;
    } else {
      return al_cat("h.clo.new target must be a module function or 0-capture builtin closure (got ", cn, ")");
    }
  } else if (!al_is_null(sig)) {
    if (xav_air_all_val_tys_p(al_head(sig)) && xav_air_all_val_tys_p(al_tail(sig))) {
      return xav_air_opnds_in_err(caps, "val", val_ty, "h.clo.new", int64_t{1});
    } else {
      return al_cat("h.clo.new target ", cn, " must have an all-val signature (closure calls are untyped)");
    }
  } else if (al_is_null(caps) && al_has(bclos, cn)) {
    return std::nullopt;
  } else {
    return al_cat("h.clo.new target must be a module function or 0-capture builtin closure (got ", cn, ")");
  }
}

/// Per-op typing dispatch (memory/atomic, TC, call, SIMD, AIR-H, AIR-L), or nil for ops with no typing rule.
[[nodiscard]] std::optional<std::string> xav_air_op_typing_err(XaiStrPairList dsts, std::string op, auto args, XaiStrStrMap val_ty, std::unordered_map<std::string, AlVal> sigm, XaiStrSet bclos) {
  if (xav_air_mem_base_op_p(op)) {
    return xav_air_mem_typing_err(dsts, op, args, val_ty);
  } else if (al_equal(op, "l.tc.load") || al_equal(op, "l.tc.store")) {
    return xav_air_tc_typing_err(dsts, op, args, val_ty);
  } else if (xav_air_is_any_call_p(op)) {
    return xav_air_call_typing_err(dsts, op, args, val_ty, sigm);
  } else if (al_equal(op, "h.clo.new")) {
    return al_or(
      xav_air_h_typing_err(dsts, op, args, val_ty),
      [&]() -> AlVal {
        return xav_air_clo_new_err(args, val_ty, sigm, bclos);
      }
    );
  } else if (al_equal(op, "v.sdot") ||
    al_equal(op, "v.f16.widen") ||
    al_equal(op, "v.f16.narrow") ||
    al_equal(op, "l.f16.widen") ||
    al_equal(op, "l.f16.narrow")) {
    return xav_air_fpx_typing_err(dsts, op, args, val_ty);
  } else if (xav_air_op_family_p(op, "v.")) {
    return xav_air_v_typing_err(dsts, op, args, val_ty);
  } else if (xav_air_op_family_p(op, "h.")) {
    return xav_air_h_typing_err(dsts, op, args, val_ty);
  } else {
    return xav_air_l_typing_err(dsts, op, args, val_ty);
  }
}

/// Whether operand position `i` of `op` may hold a raw ptr: a memory base, the l.tag, l.memcpy and l.memset pointer
/// operands, a comparison, a select arm, refine, an l.sys argument, or a call argument (typed by the callee signature,
/// or refused at the call's safepoint by Rule P1).
[[nodiscard]] bool xav_air_ptr_opnd_pos_ok_p(std::string op, auto args, int64_t i) {
  if (xav_air_mem_base_op_p(op)) {
    return (i == (al_is_null(xav_air_lead_ty(args)) ? int64_t{0} : int64_t{1}));
  } else if (al_equal(op, "l.tag") ||
    al_equal(op, "l.memset") ||
    al_equal(op, "h.refine") ||
    al_equal(op, "l.ptr.to.i64") ||
    al_equal(op, "l.ptr.add")) {
    return (i == int64_t{0});
  } else if (al_equal(op, "l.memcpy")) {
    return (i < int64_t{2});
  } else if (xav_air_int_cmp_op_p(op)) {
    return true;
  } else if (al_equal(op, "l.select")) {
    return (i > int64_t{0});
  } else if (al_equal(op, "l.sys") || xav_air_is_any_call_p(op)) {
    return (i > int64_t{0});
  } else {
    return false;
  }
}

/// Error for the first ptr-typed SSA operand of `xs` (numbered from `i`) at a position that cannot hold a raw ptr.
[[nodiscard]] std::optional<std::string> xav_air_ptr_opnds_err(std::string op, auto args, AlVal xs, XaiStrStrMap val_ty, int64_t i) {
  if (!al_is_pair(xs)) {
    return std::nullopt;
  } else if (xav_air_var_opnd_p(al_head(xs)) &&
    al_equal(al_map_get_or(val_ty, al_str(al_head(xs)), nullptr), "ptr") &&
    (!(xav_air_ptr_opnd_pos_ok_p(op, args, i)))) {
    return al_cat(op, " operand ", al_str(i), " cannot be a raw ptr ('", al_str(al_head(xs)), "' would escape Rule P1 tracking)");
  } else {
    return xav_air_ptr_opnds_err(op, args, al_tail(xs), val_ty, al_fx_add(i, int64_t{1}));
  }
}

/// Ops that may define a raw ptr destination: l.addr, l.alloc and l.alloc.fill (the privileged producers never
/// verify) and a select or refine of ptrs (each typed above). No call may: xav-air-fn-sig-err bars ptr results.
[[nodiscard]] bool xav_air_ptr_dst_ok_p(std::string op, bool ffi_i2p_p, bool priv_p) {
  return (al_equal(op, "l.addr") ||
    al_equal(op, "l.alloc") ||
    al_equal(op, "l.alloc.fill") ||
    al_equal(op, "l.select") ||
    al_equal(op, "h.refine") ||
    ffi_i2p_p ||
    (priv_p &&
      (al_equal(op, "l.alloca") || al_equal(op, "l.i64.to.ptr") || al_equal(op, "l.ptr.add"))));
}

/// True when clause list carries `(cap ffi)` / `(cap "ffi")` / `(attr cap "ffi")` (inline FFI ptr cast).
[[nodiscard]] bool xav_air_clauses_ffi_cap_p(auto cls) {
  if (!al_is_pair(cls)) {
    return false;
  } else {
    const auto c = al_head(cls);
    const auto h = al_if(al_is_pair(c), [&]() { return xav_air_id(al_head(c)); }, [&]() { return nullptr; });
    if (al_equal(h, "cap") &&
      al_is_pair(al_tail(c)) &&
      al_equal(xav_air_id(al_nth(int64_t{1}, c)), "ffi")) {
      return true;
    } else if (al_equal(h, "attr") &&
      al_is_pair(al_tail(c)) &&
      al_is_pair(al_tail(al_tail(c))) &&
      al_equal(xav_air_id(al_nth(int64_t{1}, c)), "cap") &&
      al_equal(xav_air_id(al_nth(int64_t{2}, c)), "ffi")) {
      return true;
    } else if (al_equal(h, "attrs") && al_is_pair(al_tail(c)) && xav_air_clauses_ffi_cap_p(al_tail(c))) {
      return true;
    } else {
      return xav_air_clauses_ffi_cap_p(al_tail(cls));
    }
  }
}

/// True when function attrs carry `(caps ... ffi ...)` allowing inline `(cap ffi)` `l.i64.to.ptr`.
[[nodiscard]] bool xav_air_fn_has_ffi_cap_p(auto attrs) {
  if (!al_is_pair(attrs)) {
    return false;
  } else {
    const auto a = al_head(attrs);
    const auto h = al_if(al_is_pair(a), [&]() { return xav_air_id(al_head(a)); }, [&]() { return nullptr; });
    if (al_equal(h, "caps") && xav_air_list_has_id_p(al_tail(a), "ffi")) {
      return true;
    } else {
      return xav_air_fn_has_ffi_cap_p(al_tail(attrs));
    }
  }
}

/// Check one non-terminator instruction: a known non-terminator op of the right arity needing no privilege
/// (except `(cap ffi)` `l.i64.to.ptr` inside an `ffi`-capable fn, mirroring `src/xa_air_verify.aln`), no
/// (type ptr) operand, valid destination types, its per-op typing, and the raw ptr operand and destination rules;
/// `env` is (vec op-map sig-map val-ty block-param-types fn-results var-results-p builtin-clo-set fn-ffi-p).
[[nodiscard]] std::optional<std::string> xav_air_check_inst_types(auto ins, std::vector<AlVal> env, std::string pfx) {
  const auto dsts = al_nth(int64_t{0}, ins);
  const auto op = al_nth(int64_t{1}, ins);
  const auto args = al_nth(int64_t{2}, ins);
  const auto cls = al_nth(int64_t{3}, ins);
  const auto val_ty = al_at_c<2>(env);
  const auto info = al_map_get_or(al_at_c<0>(env), op, nullptr);
  const auto nargs = xav_list_len(args);
  const auto priv_p = al_and((al_len(env) > int64_t{8}), [&]() -> AlVal { return al_at_c<8>(env); });
  const auto ffi_i2p_p = al_and(
    al_equal(op, "l.i64.to.ptr"),
    [&]() -> AlVal {
      return al_and(al_at_c<7>(env), [&]() -> AlVal { return xav_air_clauses_ffi_cap_p(cls); });
    }
  );
  const auto e = [&]() -> AlVal {
    if (al_is_null(info)) {
      return al_cat("unknown AIR op '", op, "'");
    } else if (xav_air_term_op_p(op)) {
      return al_cat("terminator '", op, "' used as an instruction");
    } else if ((nargs < al_at_c<0>(info)) ||
      ((al_at_c<1>(info) >= int64_t{0}) && (nargs > al_at_c<1>(info)))) {
      return al_cat("AIR op '", op, "' arity mismatch (got ", al_str(nargs), " operands)");
    } else if (al_truthy(al_at_c<2>(info)) && (!al_truthy(ffi_i2p_p)) && (!al_truthy(priv_p))) {
      return al_cat("privileged AIR op '", op, "' requires a privileged module");
    } else if (xav_air_has_ptr_type_arg_p(args)) {
      return al_cat(op, " moves a raw ptr through memory or the TC block, which Rule P1 cannot track");
    } else {
      return al_or(
        xav_air_dsts_valid_err(dsts, op),
        [&]() -> AlVal {
          return al_or(
            al_if((al_is_pair(cls) || al_equal(op, "l.fence")), [&]() { return xav_air_fence_order_err(op, args, xav_air_order_clauses(cls, nullptr)); }, [&]() { return nullptr; }),
            [&]() -> AlVal {
              return al_or(
                xav_air_op_typing_err(dsts, op, args, val_ty, al_at_c<1>(env), al_at_c<6>(env)),
                [&]() -> AlVal {
                  return al_or(
                    xav_air_ptr_opnds_err(op, args, args, val_ty, int64_t{0}),
                    [&]() -> AlVal {
                      return [&]() -> AlVal {
                        if (xav_air_has_ptr_dst_p(dsts) &&
                          (!(xav_air_ptr_dst_ok_p(op, al_truthy(ffi_i2p_p), al_truthy(priv_p))))) {
                          return al_cat(op, " cannot define a ptr destination");
                        } else {
                          return nullptr;
                        }
                      }();
                    }
                  );
                }
              );
            }
          );
        }
      );
    }
  }();
  if (al_is_null(e)) {
    return std::nullopt;
  } else {
    return al_cat(pfx, e);
  }
}

/// Check the argument list of every CFG edge against the target block's parameter types. A handler edge is entered
/// after the unwind safepoint, so its target takes no raw ptr parameter, and it may omit its arguments only when every
/// target parameter is a val (the unwinder delivers vals, as xa-air-v-check-edge-args).
[[nodiscard]] std::optional<std::string> xav_air_edges_types_err(std::vector<std::pair<std::string, std::vector<AlVal>>> tgts, std::unordered_map<std::string, AlVal> b2p, bool allow_omit, XaiStrStrMap val_ty, std::string pfx) {
  if (al_list_empty(tgts)) {
    return std::nullopt;
  } else {
    const auto tg = al_head(tgts);
    const auto ptys = al_map_get_or(b2p, al_head(tg), nullptr);
    return al_or(
      [&]() -> AlVal {
        if (allow_omit && xav_air_has_ty_p(ptys, "ptr")) {
          return al_cat(pfx, "handler block '", al_head(tg), "' cannot take a raw ptr parameter (it is entered after a safepoint)");
        } else if (allow_omit && al_is_null(al_tail(tg))) {
          if (xav_air_all_val_tys_p(ptys)) {
            return nullptr;
          } else {
            return al_cat(pfx, "handler edge to '", al_head(tg), "' omits its arguments but the target has non-val parameters");
          }
        } else {
          return xav_air_opnds_match_err(
            al_tail(tg),
            ptys,
            val_ty,
            al_cat(pfx, "edge to '", al_head(tg), "'"),
            int64_t{0},
            false
          );
        }
      }(),
      [&]() -> AlVal {
        return xav_air_edges_types_err(al_tail(tgts), b2p, allow_omit, val_ty, pfx);
      }
    );
  }
}

/// Tests whether a type list contains `ty`.
[[nodiscard]] bool xav_air_has_ty_p(XaiStrList tys, std::string ty) {
  if (al_is_null(tys)) {
    return false;
  } else if (al_equal(al_head(tys), ty)) {
    return true;
  } else {
    return xav_air_has_ty_p(al_tail(tys), ty);
  }
}

/// Tests whether a tail-call `ret-guard` kind is one the runtime guards support (xa-air-v-ret-guard-kind-valid-p).
[[nodiscard]] bool xav_air_ret_guard_kind_p(auto k) {
  return (al_is_str(k) &&
    (al_equal(k, "any") ||
      al_equal(k, "fix") ||
      al_equal(k, "f64") ||
      al_equal(k, "string") ||
      al_equal(k, "symbol") ||
      al_equal(k, "pair") ||
      al_equal(k, "list") ||
      al_equal(k, "vec") ||
      al_equal(k, "map") ||
      al_equal(k, "closure") ||
      al_equal(k, "slice") ||
      al_equal(k, "pid") ||
      al_equal(k, "i64-vec") ||
      al_equal(k, "f64-vec") ||
      al_equal(k, "f32-vec") ||
      al_equal(k, "i32-vec") ||
      al_equal(k, "u8-vec") ||
      al_equal(k, "number") ||
      al_equal(k, "bigint") ||
      al_equal(k, "future") ||
      al_equal(k, "raw-f64-struct") ||
      al_equal(k, "raw-i64-struct") ||
      al_equal(k, "ext-bytes") ||
      al_equal(k, "mut-bytes")));
}

/// The value of the first `(attr KEY V)` clause as `(found-p . V)`, with V nil when the key is absent.
[[nodiscard]] std::pair<bool, AlVal> xav_air_clause_attr(auto cls, std::string key) {
  if (!al_is_pair(cls)) {
    return std::pair<bool, AlVal>{nullptr, nullptr};
  } else if (al_truthy([&]() -> AlVal {
    const auto c = al_head(cls);
    return (al_is_pair(c) &&
      al_equal(xav_air_id(al_head(c)), "attr") &&
      al_is_pair(al_tail(c)) &&
      al_equal(xav_air_id(al_nth(int64_t{1}, c)), key));
  }())) {
    return std::pair<bool, AlVal>{true, al_if(al_is_pair(al_tail(al_tail(al_head(cls)))), [&]() { return al_nth(int64_t{2}, al_head(cls)); }, [&]() { return nullptr; })};
  } else {
    return xav_air_clause_attr(al_tail(cls), key);
  }
}

/// Collect explicit order clauses, preserving missing values so malformed input cannot hide duplicates.
// local
[[nodiscard]] std::vector<AlVal> xav_air_order_clauses(auto cls, auto acc) {
  if (!al_is_pair(cls)) {
    return al_narrow<std::vector<AlVal>>(acc);
  } else {
    const auto c = al_head(cls);
    const auto hd = al_if(al_is_pair(c), [&]() { return xav_air_id(al_head(c)); }, [&]() { return nullptr; });
    const auto k = al_if((al_equal(hd, "attr") && al_is_pair(al_tail(c))), [&]() { return xav_air_id(al_nth(int64_t{1}, c)); }, [&]() { return nullptr; });
    if (al_equal(hd, "ord") && al_is_pair(al_tail(c)) && al_is_null(al_tail(al_tail(c)))) {
      return xav_air_order_clauses(al_tail(cls), al_cons(al_nth(int64_t{1}, c), acc));
    } else if ((al_equal(k, "ord") || al_equal(k, "ordering")) &&
      al_is_pair(al_tail(al_tail(c))) &&
      al_is_null(al_tail(al_tail(al_tail(c))))) {
      return xav_air_order_clauses(al_tail(cls), al_cons(al_nth(int64_t{2}, c), acc));
    } else if (al_equal(hd, "ord") || al_equal(k, "ord") || al_equal(k, "ordering")) {
      return xav_air_order_clauses(al_tail(cls), al_cons(nullptr, acc));
    } else {
      return xav_air_order_clauses(al_tail(cls), acc);
    }
  }
}

/// Validate fence syntax and reserve I/O order names for fences, not atomics or plain ops.
// local
[[nodiscard]] std::optional<std::string> xav_air_fence_order_err(std::string op, auto args, std::vector<AlVal> orders) {
  const auto fence_p = al_equal(op, "l.fence");
  const auto raw = [&]() -> AlVal {
    if (al_is_pair(orders)) {
      return al_head(orders);
    } else if (al_truthy(fence_p) && al_is_pair(args)) {
      return al_head(args);
    } else {
      return nullptr;
    }
  }();
  const auto ord = [&]() -> AlVal {
    if (al_truthy(fence_p) &&
      al_list_empty(orders) &&
      al_is_pair(raw) &&
      al_is_pair(al_tail(raw)) &&
      al_is_null(al_tail(al_tail(raw))) &&
      al_truthy(al_member(xav_air_id(al_head(raw)), sexp("sym", "str")))) {
      return xav_air_id(al_nth(int64_t{1}, raw));
    } else {
      return xav_air_id(raw);
    }
  }();
  const auto io_p = al_member(ord, sexp("io-acq", "io-rel", "io-seq"));
  if (al_is_pair(orders) &&
    (al_is_pair(al_tail(orders)) || (al_truthy(fence_p) && al_is_pair(args)))) {
    return "multiple ordering clauses";
  } else if (al_truthy(fence_p)) {
    if (al_truthy(io_p) || al_truthy(al_member(ord, sexp("acq", "rel", "acqrel", "sc")))) {
      return std::nullopt;
    } else {
      return "invalid or missing l.fence ordering";
    }
  } else if (al_truthy(io_p)) {
    return "I/O ordering is only valid on l.fence";
  } else if (al_is_pair(orders) &&
    (!(al_truthy(al_member(op, sexp(
      "l.load.acq",
      "l.load.sc",
      "l.store.rel",
      "l.store.sc",
      "l.cas",
      "l.xchg",
      "l.xadd"
    )))))) {
    return "ordering attributes are only valid on atomic ops and l.fence";
  } else {
    return std::nullopt;
  }
}

/// Whether a tailcall.rt ret-guard target returns a tagged val (xa-air-v-rt-returns-val-p): an all-val module
/// function, rt_call_clo(_vec), or an rt_b_* builtin.
[[nodiscard]] bool xav_air_rt_returns_val_p(std::optional<std::string> cn, std::unordered_map<std::string, AlVal> sigm) {
  if (al_is_null(cn)) {
    return false;
  } else if (al_has(sigm, cn)) {
    return xav_air_all_val_tys_p(al_tail(al_get(sigm, cn)));
  } else if (al_equal(cn, "rt_call_clo") || al_equal(cn, "rt_call_clo_vec")) {
    return true;
  } else {
    return ((al_len(cn) >= int64_t{5}) && al_equal(al_sub(cn, int64_t{0}, int64_t{5}), "rt_b_"));
  }
}

/// Whether a tailcall.rt target outside the module returns tagged values (xa-air-v-rt-tagged-val-name-p): a closure
/// dispatcher or an rt_b_* builtin other than rt_b_error, which never returns.
// local
[[nodiscard]] bool xav_air_rt_tagged_val_name_p(std::optional<std::string> cn) {
  return (al_is_str(cn) &&
    (!(al_equal(cn, "rt_b_error"))) &&
    (al_equal(cn, "rt_call_clo") ||
      al_equal(cn, "rt_call_clo_vec") ||
      ((al_len(cn) >= int64_t{5}) && al_equal(al_sub(cn, int64_t{0}, int64_t{5}), "rt_b_"))));
}

/// Results `crets` of an unguarded tail callee (a direct or module-defined tailcall.rt target) the caller can hand back
/// unchanged (xa-air-v-check-tailcall-rets): identical types, or no more vals than an all-val caller returns.
// local
[[nodiscard]] std::optional<std::string> xav_air_tail_rets_err(std::string op, auto cn, auto crets, auto frets) {
  if (xav_air_all_val_tys_p(al_narrow<XaiStrList>(crets)) &&
    xav_air_all_val_tys_p(al_narrow<XaiStrList>(frets)) &&
    (xav_list_len(crets) <= xav_list_len(frets))) {
    return std::nullopt;
  } else if (al_equal(crets, frets)) {
    return std::nullopt;
  } else {
    return al_cat(op, " to ", xav_air_ty_name(cn), " return types do not match the caller's result types");
  }
}

/// Error for a closure or tagged-val runtime tail call unless the caller returns one or more vals.
// local
[[nodiscard]] std::optional<std::string> xav_air_tail_val_ret_err(std::string head, auto frets) {
  if (al_is_pair(frets) && xav_air_all_val_tys_p(al_narrow<XaiStrList>(frets))) {
    return std::nullopt;
  } else if (al_is_null(frets)) {
    return al_cat(head, " requires an all-val caller return signature (the caller returns no values)");
  } else {
    return al_cat(head, " requires an all-val caller return signature");
  }
}

/// Tail-call typing (xa-air-v-check-term-struct): a direct tail call names a module function, passes its parameter
/// types and returns the caller's result types (an all-val callee may return fewer than an all-val caller), as does an
/// unguarded tailcall.rt to a module function; a closure tail call takes val callee/arguments and needs a caller that
/// returns one or more vals, as does a tailcall.rt to a tagged-val runtime target; a `ret-guard` needs a valid kind, a
/// single-val caller and a val-returning target.
[[nodiscard]] std::optional<std::string> xav_air_tailcall_types_err(std::string op, auto args, auto cls, std::vector<AlVal> env) {
  const auto val_ty = al_at_c<2>(env);
  const auto frets = al_at_c<4>(env);
  const auto rg = xav_air_clause_attr(cls, "ret-guard");
  const auto direct_p = (al_equal(op, "tailcall") || al_equal(op, "tailcall.u"));
  const auto sig = xav_air_direct_sig(op, args, al_at_c<1>(env));
  const auto cn = xav_air_callee_name(args);
  const auto rt_sig = al_if((al_equal(op, "tailcall.rt") && (!al_is_null(cn))), [&]() { return al_map_get_or(al_at_c<1>(env), cn, nullptr); }, [&]() { return nullptr; });
  if (al_truthy(al_head(rg)) && (!xav_air_ret_guard_kind_p(al_tail(rg)))) {
    return al_cat("Invalid ret-guard kind on ", op);
  } else if (al_truthy(al_head(rg)) &&
    (al_truthy(al_at_c<5>(env)) ||
      (!(al_is_pair(frets) && al_is_null(al_tail(frets)) && al_equal(al_head(frets), "val"))))) {
    return al_cat(op, " ret-guard requires single val return signature");
  } else if (al_truthy(direct_p) && al_is_null(sig)) {
    return al_cat(op, " target must be a function of this module (got ", xav_air_ty_name(cn), ")");
  } else if (al_truthy(direct_p)) {
    return al_or(
      xav_air_opnds_match_err(
        al_tail(args),
        al_head(sig),
        val_ty,
        al_cat(op, " argument"),
        int64_t{0},
        false
      ),
      [&]() -> AlVal {
        return [&]() -> AlVal {
          if (al_truthy(al_head(rg))) {
            if (xav_air_all_val_tys_p(al_tail(sig))) {
              return nullptr;
            } else {
              return al_cat(op, " to ", xav_air_ty_name(cn), " ret-guard callee must return val results");
            }
          } else {
            return xav_air_tail_rets_err(op, cn, al_tail(sig), frets);
          }
        }();
      }
    );
  } else if (al_equal(op, "tailcall.clo")) {
    return al_or(
      xav_air_opnds_in_err(args, "val", val_ty, op, int64_t{0}),
      [&]() -> AlVal {
        return al_if(al_truthy(al_head(rg)), [&]() { return nullptr; }, [&]() { return xav_air_tail_val_ret_err(op, frets); });
      }
    );
  } else if (al_truthy(al_head(rg)) &&
    al_equal(op, "tailcall.rt") &&
    (!(xav_air_rt_returns_val_p(cn, al_at_c<1>(env))))) {
    return al_cat("tailcall.rt ret-guard target must return tagged val: ", xav_air_ty_name(cn));
  } else if (al_truthy(al_head(rg)) || (!(al_equal(op, "tailcall.rt")))) {
    return std::nullopt;
  } else if (!al_is_null(rt_sig)) {
    return xav_air_tail_rets_err(op, cn, al_tail(rt_sig), frets);
  } else if (xav_air_rt_tagged_val_name_p(cn)) {
    return xav_air_tail_val_ret_err(al_cat("tailcall.rt to ", xav_air_ty_name(cn)), frets);
  } else {
    return std::nullopt;
  }
}

/// Normalize one trap-kind operand over every accepted spelling (bare string or symbol, `(sym k)`, `(kind k)`,
/// `(str "k")`), returning the lower-case kind string or nil.
[[nodiscard]] std::optional<std::string> xav_air_trap_kind_norm(auto a) {
  if (al_is_str(a) || al_is_sym(a)) {
    return xav_air_id(a);
  } else if (al_is_pair(a) &&
    al_is_pair(al_tail(a)) &&
    al_truthy(al_member(xav_air_id(al_head(a)), sexp("sym", "kind", "str")))) {
    const auto k = al_nth(int64_t{1}, a);
    if (al_is_str(k) || al_is_sym(k)) {
      return xav_air_id(k);
    } else {
      return std::nullopt;
    }
  } else {
    return std::nullopt;
  }
}

/// alien-ir-verify never accepts the compiler-internal leaf-clone bailout trap kind `leaf_bail` (in any spelling):
/// it is legal only inside a verified backend leaf clone, never in user/module AIR (ALIEN-LEAF-CABI-DESIGN 5.1).
[[nodiscard]] std::optional<std::string> xav_air_leaf_bail_err(AlVal args) {
  if (al_is_pair(args) && al_equal(xav_air_trap_kind_norm(al_head(args)), "leaf_bail")) {
    return "trap kind leaf_bail is reserved for compiler leaf clones";
  } else {
    return std::nullopt;
  }
}

/// Function attributes reserved for privileged runtime modules: alien-ir-verify checks unprivileged modules only, so
/// `noguard` and `no-tc` are each rejected unconditionally (ALIEN-LEAF-CABI-DESIGN Section 5.1).
[[nodiscard]] std::optional<std::string> xav_air_fn_priv_attr_err(std::string fn_name, auto fn_attrs) {
  if (xav_air_list_has_id_p(fn_attrs, "noguard")) {
    return al_cat(fn_name, ": function attr noguard requires a privileged module");
  } else if (xav_air_list_has_id_p(fn_attrs, "no-tc")) {
    return al_cat(fn_name, ": function attr no-tc requires a privileged module");
  } else {
    return std::nullopt;
  }
}

/// Check a terminator (xa-air-v-check-term-struct): a known terminator op of the right arity, a b1 br condition, a val
/// or raw-integer switch scrutinee, val-only h.catch-ret values (the unwinder delivers them as vals), returns against
/// the function results (a var-results function may return fewer), tail-call typing, no raw ptr outside a typed
/// return, tail-call or jump position, and typed CFG edges.
[[nodiscard]] std::optional<std::string> xav_air_check_term_types(auto term, std::vector<AlVal> env, std::string pfx) {
  const auto op = al_nth(int64_t{1}, term);
  const auto args = al_nth(int64_t{2}, term);
  const auto val_ty = al_at_c<2>(env);
  const auto info = al_map_get_or(al_at_c<0>(env), op, nullptr);
  const auto nargs = xav_list_len(args);
  const auto e = [&]() -> AlVal {
    if (al_is_null(info)) {
      return al_cat("unknown AIR terminator '", op, "'");
    } else if (al_is_pair(al_nth(int64_t{3}, term)) &&
      al_is_pair(xav_air_order_clauses(al_nth(int64_t{3}, term), nullptr))) {
      return "ordering attributes are not valid on terminators";
    } else if ((nargs < al_at_c<0>(info)) ||
      ((al_at_c<1>(info) >= int64_t{0}) && (nargs > al_at_c<1>(info)))) {
      return al_cat("AIR terminator '", op, "' arity mismatch (got ", al_str(nargs), " operands)");
    } else if (al_equal(op, "br")) {
      return xav_air_opnd_in_err(xav_air_nth_opnd(args, int64_t{0}), "b1", val_ty, "br condition");
    } else if (al_equal(op, "switch")) {
      return xav_air_opnd_in_err(
        xav_air_nth_opnd(args, int64_t{0}),
        "val-or-raw-int",
        val_ty,
        "switch scrutinee"
      );
    } else if (al_equal(op, "h.catch-ret")) {
      return xav_air_opnds_in_err(args, "val", val_ty, op, int64_t{0});
    } else if (al_equal(op, "ret")) {
      return xav_air_opnds_match_err(
        args,
        al_at_c<4>(env),
        val_ty,
        "ret",
        int64_t{0},
        al_truthy(al_at_c<5>(env))
      );
    } else if (al_equal(op, "tailcall") ||
      al_equal(op, "tailcall.u") ||
      al_equal(op, "tailcall.clo") ||
      al_equal(op, "tailcall.rt")) {
      return xav_air_tailcall_types_err(op, args, al_nth(int64_t{3}, term), env);
    } else if (al_equal(op, "jump")) {
      return nullptr;
    } else if (al_equal(op, "trap") && (!al_is_null(xav_air_leaf_bail_err(args)))) {
      return xav_air_leaf_bail_err(args);
    } else {
      return xav_air_ptr_opnds_err(op, args, args, val_ty, int64_t{0});
    }
  }();
  if (!al_is_null(e)) {
    return al_cat(pfx, e);
  } else {
    const auto [ok, tgts, _vs, _e] = xav_air_term_info(term);
    if (al_truthy(ok)) {
      return xav_air_edges_types_err(tgts, al_at_c<3>(env), false, val_ty, pfx);
    } else {
      return std::nullopt;
    }
  }
}

/// Check every instruction, embedded block reference and terminator of every block (including unreachable blocks, so
/// dead code cannot hide privileged ops, unknown ops, arity mismatches or type violations); first error or nil.
[[nodiscard]] std::optional<std::string> xav_air_check_blks_types(std::vector<AlVal> blks, std::vector<AlVal> env, std::string fn_name) {
  if (al_list_empty(blks)) {
    return std::nullopt;
  } else {
    const auto blk = al_head(blks);
    const auto pfx = al_cat(fn_name, "/", al_nth(int64_t{1}, blk), ": ");
    const auto insts = al_nth(int64_t{3}, blk);
    const auto irefs = xav_air_partition_inst_blk_refs(insts, {}, {});
    const auto e1 = xav_air_check_insts_types(insts, env, pfx);
    return al_or(
      e1,
      [&]() -> AlVal {
        return al_or(
          xav_air_edges_types_err(al_tail(irefs), al_at_c<3>(env), false, al_at_c<2>(env), pfx),
          [&]() -> AlVal {
            return al_or(
              xav_air_edges_types_err(al_head(irefs), al_at_c<3>(env), true, al_at_c<2>(env), pfx),
              [&]() -> AlVal {
                return al_or(
                  xav_air_check_term_types(al_nth(int64_t{4}, blk), env, pfx),
                  [&]() -> AlVal {
                    return xav_air_check_blks_types(al_tail(blks), env, fn_name);
                  }
                );
              }
            );
          }
        );
      }
    );
  }
}

/// Check each instruction of a block in order, returning the first type-discipline violation or nil.
[[nodiscard]] std::optional<std::string> xav_air_check_insts_types(std::vector<AlVal> insts, std::vector<AlVal> env, std::string pfx) {
  if (al_list_empty(insts)) {
    return std::nullopt;
  } else {
    return al_or(
      xav_air_check_inst_types(al_head(insts), env, pfx),
      [&]() -> AlVal {
        return xav_air_check_insts_types(al_tail(insts), env, pfx);
      }
    );
  }
}

/// Project the type strings out of parsed `(name . type)` parameter pairs, preserving their order.
[[nodiscard]] XaiStrList xav_air_pair_tys(XaiStrPairList ps, XaiStrList acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    return xav_air_pair_tys(al_tail(ps), al_cons(al_tail(al_head(ps)), acc));
  }
}

/// Map every block name of a parsed function to the list of its parameter type strings.
[[nodiscard]] std::unordered_map<std::string, AlVal> xav_air_blk_param_tys(std::vector<AlVal> blks, std::unordered_map<std::string, AlVal> m) {
  if (al_list_empty(blks)) {
    return m;
  } else {
    const auto blk = al_head(blks);
    return xav_air_blk_param_tys(
      al_tail(blks),
      al_put(m, al_nth(int64_t{1}, blk), xav_air_pair_tys(al_nth(int64_t{2}, blk), nullptr))
    );
  }
}

/// Parse a `(func ...)` result-type list into canonical type strings.
[[nodiscard]] XaiStrList xav_air_result_tys(auto rform, XaiStrList acc) {
  if (al_is_pair(rform)) {
    return xav_air_result_tys(al_tail(rform), al_cons(xav_air_type_str(al_head(rform)), acc));
  } else {
    return al_reverse(acc);
  }
}

[[nodiscard]] std::optional<std::string> xav_air_sig_tys_err_opts(XaiStrList tys, std::string what, bool priv_p) {
  if (al_is_null(tys)) {
    return std::nullopt;
  } else if (!xav_air_valid_ty_p(al_head(tys))) {
    return al_cat(what, " has invalid AIR type ", al_head(tys));
  } else if ((!priv_p) && al_equal(al_head(tys), "ptr")) {
    return al_cat(what, " cannot be a raw ptr (Rule P1 tracks ptrs within one function only)");
  } else {
    return xav_air_sig_tys_err_opts(al_tail(tys), what, priv_p);
  }
}

/// Error for the first type of `tys` that is invalid or a raw `ptr` (a function boundary is no place for a derived
/// pointer: closure and runtime calls are untyped), naming the signature part `what`.
[[nodiscard]] std::optional<std::string> xav_air_sig_tys_err(XaiStrList tys, std::string what) {
  return xav_air_sig_tys_err_opts(tys, what, false);
}

/// Error for the first block whose parameter list holds an invalid AIR type, or nil.
[[nodiscard]] std::optional<std::string> xav_air_blk_params_valid_err(std::vector<AlVal> blks, std::string fn_name) {
  if (al_list_empty(blks)) {
    return std::nullopt;
  } else {
    const auto e = xav_air_dsts_valid_err(al_nth(int64_t{2}, al_head(blks)), "block parameter");
    if (al_is_null(e)) {
      return xav_air_blk_params_valid_err(al_tail(blks), fn_name);
    } else {
      return al_cat(fn_name, "/", al_nth(int64_t{1}, al_head(blks)), ": ", e);
    }
  }
}

[[nodiscard]] std::optional<std::string> xav_air_fn_sig_err_opts(std::string fn_name, XaiStrList ptys, XaiStrList frets, bool vr_p, bool priv_p) {
  const auto e = al_or(
    xav_air_sig_tys_err_opts(ptys, "function parameter", priv_p),
    [&]() -> AlVal {
      return al_or(
        xav_air_sig_tys_err_opts(frets, "function result", priv_p),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            if (vr_p &&
              (!(al_equal(frets, al_list("val", "val", "val", "val", "val", "val", "val", "val"))))) {
              return "var-results requires eight val result slots";
            } else {
              return nullptr;
            }
          }();
        }
      );
    }
  );
  if (al_is_null(e)) {
    return std::nullopt;
  } else {
    return al_cat(fn_name, ": ", e);
  }
}

/// Signature checks of one function: valid, ptr-free parameter and result types, and a var-results attribute only on
/// the eight-val result signature the multiple-value protocol pads (xa-air-v-verify-fn-opts).
[[nodiscard]] std::optional<std::string> xav_air_fn_sig_err(std::string fn_name, XaiStrList ptys, XaiStrList frets, bool vr_p) {
  return xav_air_fn_sig_err_opts(fn_name, ptys, frets, vr_p, false);
}

/// Collect each module function's `(param-types . result-types)` signature, rejecting duplicate function names.
[[nodiscard]] std::tuple<bool, std::unordered_map<std::string, AlVal>, std::optional<std::string>> xav_air_collect_sigs(std::vector<AlVal> fns, std::unordered_map<std::string, AlVal> m) {
  if (al_list_empty(fns)) {
    return std::make_tuple(true, m, std::nullopt);
  } else {
    const auto f = al_head(fns);
    const auto nm = xav_air_id(al_nth(int64_t{1}, f));
    if (al_is_null(nm)) {
      return xav_air_collect_sigs(al_tail(fns), m);
    } else if (al_has(m, nm)) {
      return std::make_tuple(false, m, al_cat("duplicate AIR function '", nm, "'"));
    } else {
      const auto [ok, ps, _e] = [&]() -> std::tuple<AlVal, AlVal, AlVal> {
        if (al_is_null(al_nth(int64_t{2}, f))) {
          return std::make_tuple(true, nullptr, nullptr);
        } else {
          return xav_air_parse_params_loop(al_nth(int64_t{2}, f), nullptr);
        }
      }();
      if (al_is_null(ok)) {
        return xav_air_collect_sigs(al_tail(fns), m);
      } else {
        return xav_air_collect_sigs(
          al_tail(fns),
          al_put(m, nm, al_cons(xav_air_pair_tys(ps, nullptr), xav_air_result_tys(al_nth(int64_t{4}, f), nullptr)))
        );
      }
    }
  }
}

/// Does any module-level `(attrs ...)` item of an air-module carry the `privileged` attribute (runtime modules only)?
[[nodiscard]] bool xav_air_mod_privileged_p(auto mod_form) {
  return xav_air_items_privileged_p(al_tail(al_tail(mod_form)));
}

/// Scan module items for an `(attrs ... privileged ...)` item.
[[nodiscard]] bool xav_air_items_privileged_p(auto items) {
  if (!al_is_pair(items)) {
    return false;
  } else if (al_is_pair(al_head(items)) &&
    al_equal(xav_air_id(al_head(al_head(items))), "attrs") &&
    xav_air_list_has_id_p(al_tail(al_head(items)), "privileged")) {
    return true;
  } else {
    return xav_air_items_privileged_p(al_tail(items));
  }
}

/// Verify a single parsed AIR (func ...) form; `menv` is (vec op-map sig-map builtin-clo-set) for the type-discipline pass.
[[nodiscard]] std::tuple<AlVal, AlVal> xav_air_verify_fn_form(auto fform, XaiStrSet fn_eff_map, std::vector<AlVal> menv) {
  if (!(al_is_pair(fform) &&
    al_equal(xav_air_id(al_head(fform)), "func") &&
    al_is_pair(al_tail(fform)) &&
    al_is_pair(al_tail(al_tail(fform))) &&
    al_is_pair(al_tail(al_tail(al_tail(fform)))) &&
    al_is_pair(al_tail(al_tail(al_tail(al_tail(fform))))) &&
    al_is_pair(al_tail(al_tail(al_tail(al_tail(al_tail(fform)))))))) {
    return std::make_tuple(nullptr, "malformed (func ...) form");
  } else {
    const auto fn_name = xav_air_id(al_nth(int64_t{1}, fform));
    const auto pform = al_nth(int64_t{2}, fform);
    const auto arr = xav_air_id(al_nth(int64_t{3}, fform));
    const auto body0 = al_tail(al_tail(al_tail(al_tail(al_tail(fform)))));
    if (al_is_null(fn_name)) {
      return std::make_tuple(nullptr, "invalid AIR function name");
    } else if (!(al_equal(arr, "->"))) {
      return std::make_tuple(nullptr, al_cat(fn_name, ": expected '->' in func signature"));
    } else {
      const auto [ok_fp, fparams, err_fp] = [&]() -> std::tuple<AlVal, AlVal, AlVal> {
        if (al_is_null(pform)) {
          return std::make_tuple(true, nullptr, nullptr);
        } else {
          return xav_air_parse_params_loop(pform, nullptr);
        }
      }();
      if (al_is_null(ok_fp)) {
        return std::make_tuple(nullptr, al_cat(fn_name, ": ", err_fp));
      } else {
        const auto bforms = [&]() -> AlVal {
          if (al_is_pair(body0) &&
            al_is_pair(al_head(body0)) &&
            al_equal(xav_air_id(al_head(al_head(body0))), "attrs")) {
            return al_tail(body0);
          } else {
            return body0;
          }
        }();
        const auto [ok_bs, blks, b2i, b2a, b2h, err_bs] = xav_air_parse_blocks_loop(bforms, int64_t{0}, {}, AlMap{}, AlMap{}, AlMap{}, fn_name);
        if (al_is_null(ok_bs)) {
          return std::make_tuple(nullptr, err_bs);
        } else if (!(al_is_null(al_nth(int64_t{2}, al_head(blks))) ||
          al_equal(al_nth(int64_t{2}, al_head(blks)), fparams))) {
          return std::make_tuple(nullptr, al_cat(fn_name, ": entry block parameters must be empty or mirror the function parameters"));
        } else {
          const auto [ok_cfg, succs_m, preds_m, err_cfg] = xav_air_build_cfg_loop(blks, b2i, b2a, b2h, fn_name, AlMap{}, AlMap{});
          if (al_is_null(ok_cfg)) {
            return std::make_tuple(nullptr, err_cfg);
          } else {
            const auto fp_m = xav_air_p1_add_param_ptrs_all(fparams, AlMap{});
            const auto init_db = xav_air_init_fp_map(fparams, int64_t{0}, AlMap{});
            const auto init_dp = xav_air_init_fp_map(fparams, int64_t{-1}, AlMap{});
            const auto init_vt = xav_air_init_fp_ty(fparams, AlMap{});
            const auto [ok_d, def_blk, def_pos, val_ty, err_d] = xav_air_collect_all_defs(blks, fp_m, init_db, init_dp, init_vt, fn_name);
            if (al_is_null(ok_d)) {
              return std::make_tuple(nullptr, err_d);
            } else {
              const auto [rpo, reach] = xav_air_rpo_loop(
                std::vector<XaiRpoFrame>{al_cons(int64_t{0}, al_map_get_or(succs_m, int64_t{0}, nullptr))},
                succs_m,
                al_put(AlMap{}, int64_t{0}, true),
                nullptr
              );
              const auto dom0 = xav_air_init_dom_loop(rpo, reach, AlMap{});
              const auto max_it = al_fx_add(al_fx_mul(int64_t{4}, xav_list_len(rpo)), int64_t{64});
              const auto [ok_dom, dom_m, dom_conv_err] = xav_air_dom_fixpt(rpo, reach, preds_m, dom0, max_it, fn_name);
              if (al_is_null(ok_dom)) {
                return std::make_tuple(nullptr, dom_conv_err);
              } else {
                const auto dom_err = xav_air_check_all_dom(blks, reach, dom_m, def_blk, def_pos, fn_name);
                const auto frets = xav_air_result_tys(al_nth(int64_t{4}, fform), nullptr);
                const auto fn_attrs = [&]() -> AlVal {
                  if (al_is_pair(body0) &&
                    al_is_pair(al_head(body0)) &&
                    al_equal(xav_air_id(al_head(al_head(body0))), "attrs")) {
                    return al_tail(al_head(body0));
                  } else {
                    return nullptr;
                  }
                }();
                const auto vr_p = xav_air_list_has_id_p(fn_attrs, "var-results");
                const auto fn_ffi_p = xav_air_fn_has_ffi_cap_p(fn_attrs);
                const auto priv_p = al_and((al_len(menv) > int64_t{3}), [&]() -> AlVal { return al_at_c<3>(menv); });
                const auto no_tc_p = al_and(priv_p, [&]() -> AlVal { return xav_air_list_has_id_p(fn_attrs, "no-tc"); });
                const auto tenv = std::vector<AlVal>{
                  al_at_c<0>(menv),
                  al_at_c<1>(menv),
                  val_ty,
                  xav_air_blk_param_tys(blks, {}),
                  frets,
                  vr_p,
                  al_at_c<2>(menv),
                  fn_ffi_p,
                  priv_p,
                };
                const auto ty_err = [&]() -> AlVal {
                  if (al_is_null(dom_err)) {
                    return al_or(
                      al_if(al_truthy(priv_p), [&]() { return nullptr; }, [&]() { return xav_air_fn_priv_attr_err(fn_name, fn_attrs); }),
                      [&]() -> AlVal {
                        return al_or(
                          xav_air_fn_sig_err_opts(
                            fn_name,
                            xav_air_pair_tys(fparams, nullptr),
                            frets,
                            al_truthy(vr_p),
                            al_truthy(priv_p)
                          ),
                          [&]() -> AlVal {
                            return al_or(
                              xav_air_blk_params_valid_err(blks, fn_name),
                              [&]() -> AlVal {
                                return xav_air_check_blks_types(blks, tenv, fn_name);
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
                if (!al_is_null(dom_err)) {
                  return std::make_tuple(nullptr, dom_err);
                } else if (!al_is_null(ty_err)) {
                  return std::make_tuple(nullptr, ty_err);
                } else if (al_truthy(no_tc_p)) {
                  return std::make_tuple(true, "OK");
                } else {
                  const auto nptrs = xav_air_count_ptr_vals(val_ty);
                  if (nptrs == int64_t{0}) {
                    return std::make_tuple(true, "OK");
                  } else {
                    const auto blk_m = xav_air_index_blks_m(blks, AlMap{});
                    const auto e_defd = xav_air_p1_add_param_ptrs(fparams, AlMap{});
                    const auto in0 = al_put(AlMap{}, int64_t{0}, al_list(e_defd, AlMap{}, AlMap{}));
                    const auto p1_steps = xav_air_p1_step_bound(xav_list_len(blks), nptrs);
                    const auto p1_err = xav_air_p1_wl_loop(al_list(int64_t{0}), blk_m, b2i, fn_eff_map, in0, fn_name, p1_steps);
                    if (!al_is_null(p1_err)) {
                      return std::make_tuple(nullptr, p1_err);
                    } else {
                      return std::make_tuple(true, "OK");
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
}

/// Mark every parameter name in `ps` in a lookup set (used to identify entry function parameters).
[[nodiscard]] XaiStrSet xav_air_p1_add_param_ptrs_all(XaiStrPairList ps, XaiStrSet m) {
  return xav_list_fold(
    [=](XaiStrSet acc, XaiStrPair p) -> XaiStrSet {
      return al_put(acc, al_head(p), true);
    },
    m,
    ps
  );
}

/// Initialize an SSA metadata map (`def-blk` or `def-pos`) with a uniform value `val` for all function parameters.
template <typename K, typename A, typename V>
[[nodiscard]] std::unordered_map<K, V> xav_air_init_fp_map(std::vector<std::pair<K, A>> ps, V val, std::unordered_map<K, V> m) {
  return xav_list_fold(
    [=](std::unordered_map<K, V> acc, std::pair<K, A> p) -> std::unordered_map<K, V> {
      return al_put(acc, al_head(p), val);
    },
    m,
    ps
  );
}

/// Seed the SSA value-type map with the declared types of all function parameters.
[[nodiscard]] XaiStrStrMap xav_air_init_fp_ty(XaiStrPairList ps, XaiStrStrMap m) {
  return xav_list_fold(
    [=](XaiStrStrMap acc, XaiStrPair p) -> XaiStrStrMap {
      return al_put(acc, al_head(p), al_tail(p));
    },
    m,
    ps
  );
}

/// Collect function effect summary map (fname -> alloc/move/hp-p) and list of func forms, rejecting dotted tails.
[[nodiscard]] std::tuple<bool, std::vector<AlVal>, XaiStrSet, std::optional<std::string>> xav_air_scan_mod_items(AlVal items, std::vector<AlVal> fns, XaiStrSet fn_eff_map) {
  if (al_is_null(items)) {
    return std::make_tuple(true, al_reverse(fns), fn_eff_map, std::nullopt);
  } else if (!al_is_pair(items)) {
    return std::make_tuple(false, {}, fn_eff_map, "malformed air-module item list (dotted tail)");
  } else {
    const auto it = al_head(items);
    if (al_is_pair(it) && al_equal(xav_air_id(al_head(it)), "func")) {
      if (xav_list_len(it) < int64_t{6}) {
        return std::make_tuple(false, {}, fn_eff_map, "malformed (func ...) form");
      } else {
        const auto fn_name = xav_air_id(al_nth(int64_t{1}, it));
        const auto body0 = al_tail(al_tail(al_tail(al_tail(al_tail(it)))));
        const auto has_attrs = (al_is_pair(body0) &&
          al_is_pair(al_head(body0)) &&
          al_equal(xav_air_id(al_head(al_head(body0))), "attrs"));
        if (al_is_null(fn_name)) {
          return std::make_tuple(false, {}, fn_eff_map, "invalid AIR function name");
        } else if (al_has(fn_eff_map, fn_name)) {
          return std::make_tuple(false, {}, fn_eff_map, al_cat("duplicate AIR function name: ", fn_name));
        } else if (al_truthy(has_attrs) &&
          ((xav_list_len(al_head(body0)) < int64_t{1}) ||
            (!xav_air_clauses_proper_p(al_tail(al_head(body0)))))) {
          return std::make_tuple(false, {}, fn_eff_map, "malformed function (attrs ...) form");
        } else {
          const auto alloc_p = al_if(al_truthy(has_attrs), [&]() { return xav_air_fn_has_alloc_eff_p(al_tail(al_head(body0))); }, [&]() { return nullptr; });
          return xav_air_scan_mod_items(
            al_tail(items),
            al_cons(it, fns),
            al_put(fn_eff_map, fn_name, alloc_p)
          );
        }
      }
    } else if (al_is_pair(it) &&
      (al_equal(xav_air_id(al_head(it)), "attrs") || al_equal(xav_air_id(al_head(it)), "data"))) {
      return xav_air_scan_mod_items(al_tail(items), fns, fn_eff_map);
    } else {
      return std::make_tuple(false, {}, fn_eff_map, al_cat("unknown air-module item: ", xav_trunc(al_format_sexp(it), int64_t{80})));
    }
  }
}

/// Verify every AIR `(func ...)` form in a module against `fn-eff-map`, stopping on the first failure and counting verified functions.
[[nodiscard]] std::tuple<bool, std::string, int64_t> xav_air_verify_fns_loop(std::vector<AlVal> fns, XaiStrSet fn_eff_map, int64_t cnt, std::vector<AlVal> menv) {
  if (al_list_empty(fns)) {
    return std::make_tuple(true, "OK", cnt);
  } else {
    const auto [ok, err] = xav_air_verify_fn_form(al_head(fns), fn_eff_map, menv);
    if (al_is_null(ok)) {
      return std::make_tuple(false, err, cnt);
    } else {
      return xav_air_verify_fns_loop(al_tail(fns), fn_eff_map, al_fx_add(cnt, int64_t{1}), menv);
    }
  }
}

/// The effect pass only needs to parse operands and clauses for calls that may or may not safepoint.
/// The later structural pass still parses and validates every statement, including faulting shapes here.
[[nodiscard]] bool xav_air_eff_raw_inst_sp_p(auto form, XaiStrSet fn_eff_map) {
  if (!al_is_pair(form)) {
    return false;
  } else {
    const auto head = xav_air_id(al_head(form));
    const auto rhs = al_if(al_equal(head, "="), [&]() { return al_nth(int64_t{2}, form); }, [&]() { return nullptr; });
    const auto op = [&]() -> AlVal {
      if (al_equal(head, "=")) {
        if (al_is_pair(rhs)) {
          return xav_air_id(al_head(rhs));
        } else {
          return nullptr;
        }
      } else {
        return head;
      }
    }();
    if (al_is_null(op)) {
      return false;
    } else if (xav_air_op_always_sp_p(op)) {
      return true;
    } else if (al_equal(op, "call") || al_equal(op, "call.u") || al_equal(op, "call.rt")) {
      const auto [ok, ins, _e] = xav_air_parse_inst(form);
      return (al_truthy(ok) && xav_air_inst_is_safepoint_p(ins, fn_eff_map));
    } else if (al_equal(op, "tailcall") || al_equal(op, "tailcall.u") || al_equal(op, "tailcall.rt")) {
      const auto [ok, ins, _e] = xav_air_parse_inst(form);
      return (al_truthy(ok) && xav_air_term_is_safepoint_p(ins, fn_eff_map));
    } else {
      return false;
    }
  }
}

/// Scan a block's raw statements to detect whether any instruction or terminator may reach a GC safepoint under `fn-eff-map`.
[[nodiscard]] bool xav_air_eff_scan_stmts(AlVal stmts, XaiStrSet fn_eff_map) {
  if (!al_is_pair(stmts)) {
    return false;
  } else if (xav_air_eff_raw_inst_sp_p(al_head(stmts), fn_eff_map)) {
    return true;
  } else {
    return xav_air_eff_scan_stmts(al_tail(stmts), fn_eff_map);
  }
}

/// Scan all `(block ...)` forms of a function to test whether its body contains any direct or transitive safepoint.
[[nodiscard]] bool xav_air_eff_scan_blks(AlVal blks, XaiStrSet fn_eff_map) {
  if (!al_is_pair(blks)) {
    return false;
  } else if (al_is_pair(al_head(blks)) &&
    al_equal(xav_air_id(al_head(al_head(blks))), "block") &&
    (xav_list_len(al_head(blks)) >= int64_t{4}) &&
    xav_air_eff_scan_stmts(al_tail(al_tail(al_tail(al_head(blks)))), fn_eff_map)) {
    return true;
  } else {
    return xav_air_eff_scan_blks(al_tail(blks), fn_eff_map);
  }
}

/// Skip optional function `(attrs ...)` and check whether an AIR function's body can trigger a safepoint under the current effect map.
[[nodiscard]] bool xav_air_eff_fn_body_sp_p(auto fn_form, XaiStrSet fn_eff_map) {
  if (!(al_is_pair(fn_form) && (xav_list_len(fn_form) >= int64_t{6}))) {
    return false;
  } else {
    const auto body0 = al_tail(al_tail(al_tail(al_tail(al_tail(fn_form)))));
    const auto blks = [&]() -> AlVal {
      if (al_is_pair(body0) &&
        al_is_pair(al_head(body0)) &&
        al_equal(xav_air_id(al_head(al_head(body0))), "attrs")) {
        return al_tail(body0);
      } else {
        return body0;
      }
    }();
    return xav_air_eff_scan_blks(blks, fn_eff_map);
  }
}

/// Run one monotone pass marking AIR functions as safepointing whenever their bodies call an already-marked callee or allocating op.
[[nodiscard]] std::tuple<AlVal, AlVal> xav_air_eff_pass(std::vector<AlVal> fns, XaiStrSet fn_eff_map, bool changed) {
  if (al_list_empty(fns)) {
    return std::make_tuple(fn_eff_map, changed);
  } else {
    const auto fn_form = al_head(fns);
    const auto fname = xav_air_id(al_nth(int64_t{1}, fn_form));
    if (al_is_null(fname) || al_truthy(al_map_get_or(fn_eff_map, fname, nullptr))) {
      return xav_air_eff_pass(al_tail(fns), fn_eff_map, changed);
    } else if (xav_air_eff_fn_body_sp_p(fn_form, fn_eff_map)) {
      return xav_air_eff_pass(al_tail(fns), al_put(fn_eff_map, fname, true), true);
    } else {
      return xav_air_eff_pass(al_tail(fns), fn_eff_map, changed);
    }
  }
}

/// Compute the transitive safepoint effect closure across all functions in an AIR module so callees cannot lie about `nogc`/purity.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_air_eff_fixpt(std::vector<AlVal> fns, XaiStrSet fn_eff_map, int64_t iters) {
  if (iters <= int64_t{0}) {
    return std::make_tuple(nullptr, fn_eff_map, "AIR transitive safepoint effect closure did not converge");
  } else {
    const auto [m2, ch] = xav_air_eff_pass(fns, fn_eff_map, false);
    if (al_is_null(ch)) {
      return std::make_tuple(true, m2, nullptr);
    } else {
      return xav_air_eff_fixpt(fns, m2, al_fx_sub(iters, int64_t{1}));
    }
  }
}

/// Verify a parsed (air-module ...) S-expression. Like xa-air-verify-str, only unprivileged modules verify: a module
/// declaring the `privileged` attribute could otherwise use raw pointer ops the type discipline never admits.
[[nodiscard]] AlVal xav_air_verify_mod(auto mod_form) {
  return xav_air_verify_mod_opts(mod_form, false);
}

/// Verify a parsed (air-module ...) S-expression; `allow-empty` accepts zero functions and `allow-priv` (strictly
/// opt-in for `--ct-rt` runtime audits) admits privileged runtime modules while enforcing all CFG/SSA/typing checks.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_air_verify_mod_ex(auto mod_form, bool allow_empty, bool allow_priv) {
  if ((!al_is_pair(mod_form)) ||
    (!(al_equal(xav_air_id(al_head(mod_form)), "air-module"))) ||
    (xav_list_len(mod_form) < int64_t{2})) {
    return std::make_tuple(nullptr, "expected (air-module <name> ...)", int64_t{0});
  } else {
    const auto [ok_s, fns, fn_eff0, err_s] = xav_air_scan_mod_items(al_tail(al_tail(mod_form)), {}, AlMap{});
    if (al_is_null(ok_s)) {
      return std::make_tuple(nullptr, err_s, int64_t{0});
    } else if ((!allow_priv) && xav_air_mod_privileged_p(mod_form)) {
      return std::make_tuple(nullptr, "air-module declares the privileged attr: alien-ir-verify checks unprivileged modules only", int64_t{0});
    } else if (al_is_null(fns) && allow_empty) {
      return std::make_tuple(true, "OK", int64_t{0});
    } else if (al_is_null(fns)) {
      return std::make_tuple(nullptr, "air-module contains zero functions", int64_t{0});
    } else {
      const auto [ok_e, fn_eff_map, err_e] = xav_air_eff_fixpt(fns, fn_eff0, al_fx_add(xav_list_len(fns), int64_t{4}));
      if (al_is_null(ok_e)) {
        return std::make_tuple(nullptr, err_e, int64_t{0});
      } else {
        const auto [ok_g, sigm, err_g] = xav_air_collect_sigs(fns, {});
        if (al_is_null(ok_g)) {
          return std::make_tuple(nullptr, err_g, int64_t{0});
        } else {
          const auto [ok_f, msg_f, nf] = xav_air_verify_fns_loop(
            fns,
            fn_eff_map,
            int64_t{0},
            std::vector<AlVal>{
              xav_air_build_op_map(xav_air_op_rows(), {}),
              sigm,
              xav_air_build_str_set(xav_air_builtin_clo_names(), AlMap{}),
              allow_priv,
            }
          );
          if (al_is_null(ok_f)) {
            return std::make_tuple(nullptr, msg_f, nf);
          } else if (allow_priv) {
            return std::make_tuple(true, "OK", nf);
          } else {
            const auto [ok_a, msg_a] = xav_t2_check_air_abi_mod(mod_form);
            if (al_is_null(ok_a)) {
              return std::make_tuple(nullptr, msg_a, nf);
            } else {
              return std::make_tuple(true, "OK", nf);
            }
          }
        }
      }
    }
  }
}

/// Verify a parsed (air-module ...) S-expression; `allow-empty` accepts a well-formed module with zero functions (a
/// macro-only source whose dump has no MIR either, so nothing is left unverified) instead of rejecting it.
[[nodiscard]] AlVal xav_air_verify_mod_opts(auto mod_form, bool allow_empty) {
  return xav_air_verify_mod_ex(mod_form, allow_empty, false);
}

