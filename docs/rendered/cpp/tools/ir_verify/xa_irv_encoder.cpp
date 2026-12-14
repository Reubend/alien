// [Alien pure view (cpp) | 64 fns, 0 structs | 12 effectful]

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
inline AlVal al_values() { return {}; }
template <typename First, typename... Rest> inline std::decay_t<First> al_values(First&& first, Rest&&...) { return std::forward<First>(first); }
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
inline AlVal al_print(const AlVal&) { return nullptr; }
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }
inline int64_t al_bytes_find_byte(const std::string& s, int64_t start, int64_t b) {
  if (start < 0 || static_cast<std::size_t>(start) >= s.size()) return -1;
  const auto pos = s.find(static_cast<char>(b & 255), static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
inline std::string al_read_file(const std::string&) { return {}; }
inline AlVal al_write_file(const std::string&, const std::string&) { return nullptr; }

[[nodiscard]] std::vector<AlVal> xav_gen_mov_ri_for_reg(int64_t r, std::vector<AlVal> imms, std::vector<AlVal> acc);
[[nodiscard]] std::vector<AlVal> xav_gen_aluri_regs(int64_t op, XaiIntList regs, XaiIntList imms, std::vector<AlVal> acc);
[[nodiscard]] std::vector<AlVal> xav_gen_aluri_imms(int64_t op, int64_t r, XaiIntList imms, std::vector<AlVal> acc);
[[nodiscard]] std::vector<AlVal> xav_gen_rr_pairs(int64_t op, XaiIntPairList pairs, std::vector<AlVal> acc);
[[nodiscard]] std::vector<AlVal> xav_gen_sse_mem_bases(int64_t op, int64_t xr, XaiIntList bases, XaiIntList disps, std::vector<AlVal> acc);
[[nodiscard]] std::vector<AlVal> xav_gen_sse_mem_disps(int64_t op, int64_t xr, int64_t base, XaiIntList disps, std::vector<AlVal> acc);
[[nodiscard]] std::vector<std::vector<AlVal>> xav_cross_ext_vals(std::vector<AlVal> p, std::vector<AlVal> vals, std::vector<std::vector<AlVal>> acc);
[[nodiscard]] std::vector<AlVal> xav_gen_fpx_ops(std::vector<AlVal> acc);

/// Format a single raw IR instruction as S-expression text (tail-recursive, zero-overhead)
/// Escape quotes, backslashes, and newlines when serializing IR string operands.
[[nodiscard]] std::string xav_esc_str_loop(std::string s, int64_t i, int64_t n, XaiStrList acc) {
  if (i >= n) {
    return al_bytes_concat(al_cons("\"", al_reverse(al_cons("\"", acc))));
  } else {
    const auto cc = al_at(s, i);
    if (cc == int64_t{34}) {
      return xav_esc_str_loop(s, al_fx_add(i, int64_t{1}), n, al_cons("\\\"", acc));
    } else if (cc == int64_t{92}) {
      return xav_esc_str_loop(s, al_fx_add(i, int64_t{1}), n, al_cons("\\\\", acc));
    } else if (cc == int64_t{10}) {
      return xav_esc_str_loop(s, al_fx_add(i, int64_t{1}), n, al_cons("\\n", acc));
    } else {
      return xav_esc_str_loop(s, al_fx_add(i, int64_t{1}), n, al_cons(al_bytes_byte(cc), acc));
    }
  }
}

/// Format a single IR operand atom as S-expression text.
[[nodiscard]] std::string xav_fmt_atom(auto x) {
  if (al_is_str(x)) {
    return xav_esc_str_loop(al_narrow<std::string>(x), int64_t{0}, al_len(x), nullptr);
  } else if (al_is_int(x)) {
    return al_str(x);
  } else if (al_is_null(x)) {
    return "nil";
  } else if (al_eq(x, true)) {
    return "t";
  } else {
    return al_str(x);
  }
}

/// Format one raw IR instruction list as a parenthesized S-expression line.
[[nodiscard]] std::string xav_fmt_inst_args(std::vector<AlVal> xs, XaiStrList acc) {
  if (al_list_empty(xs)) {
    return al_bytes_concat(al_cons("(", al_reverse(al_cons(")\n", acc))));
  } else {
    const auto acc1 = al_if(al_is_null(acc), [&]() { return acc; }, [&]() { return al_cons(" ", acc); });
    return xav_fmt_inst_args(al_tail(xs), al_cons(xav_fmt_atom(al_head(xs)), acc1));
  }
}

/// Serialize a list of raw IR instructions into S-expression text for encoder testing.
[[nodiscard]] std::string xav_fmt_ir_loop(std::vector<AlVal> insts, XaiStrList acc) {
  if (al_list_empty(insts)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xav_fmt_ir_loop(
      al_tail(insts),
      al_cons(xav_fmt_inst_args(al_head(insts), nullptr), acc)
    );
  }
}

/// Exhaustive generator helpers (all 177 active opcodes in 0..179, tricky REX/ModRM/SIB/VEX edge cases!)
/// Emit mov-rm, mov-mr, and lea-rm test cases across displacements for one base register.
[[nodiscard]] std::vector<AlVal> xav_gen_mov_rm_mr_disps(int64_t base, XaiIntList disps, std::vector<AlVal> acc) {
  if (al_is_null(disps)) {
    return acc;
  } else {
    const auto d = al_head(disps);
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{0}, base, d), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{2}, int64_t{15}, base, d), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{3}, base, d, int64_t{0}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{3}, base, d, int64_t{15}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{14}, int64_t{8}, base, d), _x_th_5);
    return xav_gen_mov_rm_mr_disps(base, al_tail(disps), _x_th_6);
  }
}

/// Sweep mov/lea memory encodings across all tricky base registers (rsp/rbp/r12/r13) and displacements.
[[nodiscard]] std::vector<AlVal> xav_gen_mov_mem_bases(XaiIntList bases, XaiIntList disps, std::vector<AlVal> acc) {
  if (al_is_null(bases)) {
    return acc;
  } else {
    return xav_gen_mov_mem_bases(
      al_tail(bases),
      disps,
      xav_gen_mov_rm_mr_disps(al_head(bases), disps, acc)
    );
  }
}

/// Generate mov-ri encoding tests across registers and 8/32/64-bit signed/unsigned immediate classes.
[[nodiscard]] std::vector<AlVal> xav_gen_mov_ri_imms(XaiIntList regs, std::vector<AlVal> imms, std::vector<AlVal> acc) {
  if (al_is_null(regs)) {
    return acc;
  } else {
    return xav_gen_mov_ri_imms(
      al_tail(regs),
      imms,
      xav_gen_mov_ri_for_reg(al_head(regs), imms, acc)
    );
  }
}

/// Emit mov-ri test instructions for one destination register over all immediate values.
[[nodiscard]] std::vector<AlVal> xav_gen_mov_ri_for_reg(int64_t r, std::vector<AlVal> imms, std::vector<AlVal> acc) {
  if (al_list_empty(imms)) {
    return acc;
  } else {
    return xav_gen_mov_ri_for_reg(
      r,
      al_tail(imms),
      al_cons(al_list(int64_t{4}, r, al_head(imms)), acc)
    );
  }
}

/// Emit conditional jump instructions (short or near) across all 14 x86-64 condition codes.
[[nodiscard]] std::vector<AlVal> xav_gen_jcc_all(int64_t op, XaiStrList ccs, std::string lbl, std::vector<AlVal> acc) {
  if (al_is_null(ccs)) {
    return acc;
  } else {
    return xav_gen_jcc_all(op, al_tail(ccs), lbl, al_cons(al_list(op, al_head(ccs), lbl), acc));
  }
}

/// Emit low- and high-register cmovcc instructions across all 14 condition codes.
[[nodiscard]] std::vector<AlVal> xav_gen_cmov_all(XaiStrList ccs, std::vector<AlVal> acc) {
  if (al_is_null(ccs)) {
    return acc;
  } else {
    const auto cc = al_head(ccs);
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{76}, cc, int64_t{0}, int64_t{3}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{76}, cc, int64_t{15}, int64_t{8}), _x_th_2);
    return xav_gen_cmov_all(al_tail(ccs), _x_th_3);
  }
}

/// Emit 1/4/8-byte SIB indexed load and store tests for one base register across valid index registers.
[[nodiscard]] std::vector<AlVal> xav_gen_sib_for_base(int64_t base, XaiIntList idxs, std::vector<AlVal> acc) {
  if (al_is_null(idxs)) {
    return acc;
  } else {
    const auto idx = al_head(idxs);
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{40}, int64_t{0}, base, idx), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{40}, int64_t{15}, base, idx), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{41}, base, idx, int64_t{7}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{41}, base, idx, int64_t{15}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{42}, int64_t{0}, base, idx), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{42}, int64_t{12}, base, idx), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{43}, base, idx, int64_t{1}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{43}, base, idx, int64_t{14}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{44}, int64_t{0}, base, idx), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(int64_t{44}, int64_t{13}, base, idx), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(int64_t{45}, base, idx, int64_t{2}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(int64_t{45}, base, idx, int64_t{15}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(al_list(int64_t{187}, int64_t{0}, base, idx), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(al_list(int64_t{187}, int64_t{13}, base, idx), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(al_list(int64_t{188}, base, idx, int64_t{2}), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(al_list(int64_t{188}, base, idx, int64_t{15}), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = al_cons(al_list(int64_t{246}, int64_t{0}, base, idx), _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = al_cons(al_list(int64_t{246}, int64_t{15}, base, idx), _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = al_cons(al_list(int64_t{247}, int64_t{0}, base, idx), _x_th_19);
    [[maybe_unused]] const auto _x_th_21 = al_cons(al_list(int64_t{247}, int64_t{12}, base, idx), _x_th_20);
    [[maybe_unused]] const auto _x_th_22 = al_cons(al_list(int64_t{248}, base, idx, int64_t{1}), _x_th_21);
    [[maybe_unused]] const auto _x_th_23 = al_cons(al_list(int64_t{248}, base, idx, int64_t{14}), _x_th_22);
    [[maybe_unused]] const auto _x_th_24 = al_cons(al_list(int64_t{190}, base, idx, int64_t{3}, int64_t{0}, int64_t{26}), _x_th_23);
    [[maybe_unused]] const auto _x_th_25 = al_cons(al_list(int64_t{190}, base, idx, int64_t{14}, int64_t{0}, int64_t{23}), _x_th_24);
    [[maybe_unused]] const auto _x_th_26 = al_cons(al_list(int64_t{196}, int64_t{0}, base, idx, int64_t{0}, int64_t{0}), _x_th_25);
    [[maybe_unused]] const auto _x_th_27 = al_cons(al_list(int64_t{196}, int64_t{15}, base, idx, int64_t{0}, int64_t{3}), _x_th_26);
    [[maybe_unused]] const auto _x_th_28 = al_cons(al_list(int64_t{197}, int64_t{8}, base, idx, int64_t{0}, int64_t{2}), _x_th_27);
    [[maybe_unused]] const auto _x_th_29 = al_cons(al_list(int64_t{197}, int64_t{7}, base, idx, int64_t{0}, int64_t{1}), _x_th_28);
    return xav_gen_sib_for_base(base, al_tail(idxs), _x_th_29);
  }
}

/// Sweep all SIB indexed load/store opcodes (40..45, 187, 188, 190, 196, 197) across tricky bases and non-rsp indices.
[[nodiscard]] std::vector<AlVal> xav_gen_sib_all(XaiIntList bases, XaiIntList idxs, std::vector<AlVal> acc) {
  if (al_is_null(bases)) {
    return acc;
  } else {
    return xav_gen_sib_all(al_tail(bases), idxs, xav_gen_sib_for_base(al_head(bases), idxs, acc));
  }
}

/// Generate register-immediate ALU/shift encoder tests across opcodes, registers, and immediates.
[[nodiscard]] std::vector<AlVal> xav_gen_aluri_ops(XaiIntList ops, XaiIntList regs, XaiIntList imms, std::vector<AlVal> acc) {
  if (al_is_null(ops)) {
    return acc;
  } else {
    return xav_gen_aluri_ops(
      al_tail(ops),
      regs,
      imms,
      xav_gen_aluri_regs(al_head(ops), regs, imms, acc)
    );
  }
}

/// The integers lo, lo+1, ..., hi-1 in increasing order (operand sweeps for the encoder cross-check).
[[nodiscard]] XaiIntList xav_int_range(int64_t lo, int64_t hi, XaiIntList acc) {
  if (lo >= hi) {
    return al_reverse(acc);
  } else {
    return xav_int_range(al_fx_add(lo, int64_t{1}), hi, al_cons(lo, acc));
  }
}

/// Emit register-immediate tests for one ALU opcode across a list of target registers.
[[nodiscard]] std::vector<AlVal> xav_gen_aluri_regs(int64_t op, XaiIntList regs, XaiIntList imms, std::vector<AlVal> acc) {
  if (al_is_null(regs)) {
    return acc;
  } else {
    return xav_gen_aluri_regs(
      op,
      al_tail(regs),
      imms,
      xav_gen_aluri_imms(op, al_head(regs), imms, acc)
    );
  }
}

/// Emit register-immediate tests for one opcode/register pair over all immediate classes.
[[nodiscard]] std::vector<AlVal> xav_gen_aluri_imms(int64_t op, int64_t r, XaiIntList imms, std::vector<AlVal> acc) {
  if (al_is_null(imms)) {
    return acc;
  } else {
    return xav_gen_aluri_imms(op, r, al_tail(imms), al_cons(al_list(op, r, al_head(imms)), acc));
  }
}

/// Generate register-register encoder tests across a list of opcodes and register pairs.
[[nodiscard]] std::vector<AlVal> xav_gen_rr_ops(XaiIntList ops, XaiIntPairList pairs, std::vector<AlVal> acc) {
  if (al_is_null(ops)) {
    return acc;
  } else {
    return xav_gen_rr_ops(al_tail(ops), pairs, xav_gen_rr_pairs(al_head(ops), pairs, acc));
  }
}

/// Emit one register-register opcode across low/high REX-boundary register pairs.
[[nodiscard]] std::vector<AlVal> xav_gen_rr_pairs(int64_t op, XaiIntPairList pairs, std::vector<AlVal> acc) {
  if (al_is_null(pairs)) {
    return acc;
  } else {
    const auto p = al_head(pairs);
    return xav_gen_rr_pairs(op, al_tail(pairs), al_cons(al_list(op, al_head(p), al_tail(p)), acc));
  }
}

/// Generate SSE2/AVX2/32-bit memory-operand encoder tests across registers, bases, and displacements.
[[nodiscard]] std::vector<AlVal> xav_gen_sse_mem(int64_t op, XaiIntList xregs, XaiIntList bases, XaiIntList disps, std::vector<AlVal> acc) {
  if (al_is_null(xregs)) {
    return acc;
  } else {
    return xav_gen_sse_mem(
      op,
      al_tail(xregs),
      bases,
      disps,
      xav_gen_sse_mem_bases(op, al_head(xregs), bases, disps, acc)
    );
  }
}

/// Sweep one SSE/AVX memory opcode for a fixed vector/GPR register across tricky base registers.
[[nodiscard]] std::vector<AlVal> xav_gen_sse_mem_bases(int64_t op, int64_t xr, XaiIntList bases, XaiIntList disps, std::vector<AlVal> acc) {
  if (al_is_null(bases)) {
    return acc;
  } else {
    return xav_gen_sse_mem_bases(
      op,
      xr,
      al_tail(bases),
      disps,
      xav_gen_sse_mem_disps(op, xr, al_head(bases), disps, acc)
    );
  }
}

/// Emit load or store memory-operand test instructions across displacements for one reg/base pair.
[[nodiscard]] std::vector<AlVal> xav_gen_sse_mem_disps(int64_t op, int64_t xr, int64_t base, XaiIntList disps, std::vector<AlVal> acc) {
  if (al_is_null(disps)) {
    return acc;
  } else {
    const auto d = al_head(disps);
    const auto ins = [&]() -> AlVal {
      if ((op == int64_t{96}) ||
        (op == int64_t{98}) ||
        (op == int64_t{107}) ||
        (op == int64_t{136}) ||
        (op == int64_t{115}) ||
        (op == int64_t{122}) ||
        (op == int64_t{128}) ||
        (op == int64_t{151})) {
        return al_list(op, base, d, xr);
      } else {
        return al_list(op, xr, base, d);
      }
    }();
    return xav_gen_sse_mem_disps(op, xr, base, al_tail(disps), al_cons(ins, acc));
  }
}

/// Emit k 1-byte push-rax instructions to step alignment offset before testing align16 padding.
[[nodiscard]] std::vector<AlVal> xav_push_rax_n(int64_t k, std::vector<AlVal> acc) {
  if (k <= int64_t{0}) {
    return acc;
  } else {
    return xav_push_rax_n(al_fx_sub(k, int64_t{1}), al_cons(al_list(int64_t{18}, int64_t{0}), acc));
  }
}

/// Loop over alignment shifts 1..15 to cover every multi-byte NOP length emitted by align16.
[[nodiscard]] std::vector<AlVal> xav_gen_align16_shifts_loop(int64_t k, std::vector<AlVal> acc) {
  if (k > int64_t{15}) {
    return acc;
  } else {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = xav_push_rax_n(k, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{51}), _x_th_2);
    return xav_gen_align16_shifts_loop(al_fx_add(k, int64_t{1}), _x_th_3);
  }
}

/// Exercise all 15 16-byte alignment residues (testing all 7 NOP lengths 1..7 in xa-push-nops-raw!)
[[nodiscard]] std::vector<AlVal> xav_gen_align16_shifts(std::vector<AlVal> acc) {
  return xav_gen_align16_shifts_loop(int64_t{1}, al_cons(al_list(int64_t{51}), acc));
}

/// Exercise all 31 32-byte alignment residues of align32 (191), covering pads of 1..31 bytes.
[[nodiscard]] std::vector<AlVal> xav_gen_align32_shifts_loop(int64_t k, std::vector<AlVal> acc) {
  if (k > int64_t{31}) {
    return acc;
  } else {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = xav_push_rax_n(k, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{191}), _x_th_2);
    return xav_gen_align32_shifts_loop(al_fx_add(k, int64_t{1}), _x_th_3);
  }
}

/// Exercise all 63 64-byte alignment residues of align64 (267), covering pads of 1..63 bytes.
[[nodiscard]] std::vector<AlVal> xav_gen_align64_shifts_loop(int64_t k, std::vector<AlVal> acc) {
  if (k > int64_t{63}) {
    return acc;
  } else {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = xav_push_rax_n(k, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{267}), _x_th_2);
    return xav_gen_align64_shifts_loop(al_fx_add(k, int64_t{1}), _x_th_3);
  }
}

/// Cross product helpers for the R5 opcodes 140..150 and indexed-with-displacement forms:
/// (xav-gen-cross op (list vals1 vals2 ...) acc) conses (op v1 v2 ...) for every combination.
/// Extend every accumulated operand prefix tuple with each candidate value for Cartesian test generation.
[[nodiscard]] std::vector<std::vector<AlVal>> xav_cross_ext(std::vector<std::vector<AlVal>> prefixes, std::vector<AlVal> vals, std::vector<std::vector<AlVal>> acc) {
  if (al_list_empty(prefixes)) {
    return acc;
  } else {
    return xav_cross_ext(al_tail(prefixes), vals, xav_cross_ext_vals(al_head(prefixes), vals, acc));
  }
}

/// Append each value in a domain list onto a single operand prefix tuple.
[[nodiscard]] std::vector<std::vector<AlVal>> xav_cross_ext_vals(std::vector<AlVal> p, std::vector<AlVal> vals, std::vector<std::vector<AlVal>> acc) {
  if (al_list_empty(vals)) {
    return acc;
  } else {
    return xav_cross_ext_vals(p, al_tail(vals), al_cons(al_cons(al_head(vals), p), acc));
  }
}

/// Build the full Cartesian product of operand value lists for exhaustive encoder matrix tests.
[[nodiscard]] std::vector<std::vector<AlVal>> xav_cross_loop(std::vector<std::vector<AlVal>> prefixes, std::vector<AlVal> lists) {
  if (al_list_empty(lists)) {
    return prefixes;
  } else {
    return xav_cross_loop(xav_cross_ext(prefixes, al_head(lists), {}), al_tail(lists));
  }
}

/// Prepend an opcode onto each generated operand tuple and push onto the IR accumulator.
[[nodiscard]] std::vector<AlVal> xav_cross_emit(int64_t op, std::vector<std::vector<AlVal>> tuples, std::vector<AlVal> acc) {
  if (al_list_empty(tuples)) {
    return acc;
  } else {
    return xav_cross_emit(
      op,
      al_tail(tuples),
      al_cons(al_cons(op, al_reverse(al_head(tuples))), acc)
    );
  }
}

/// Emit instructions for the Cartesian product of operand lists under one opcode.
[[nodiscard]] std::vector<AlVal> xav_gen_cross(int64_t op, std::vector<AlVal> lists, std::vector<AlVal> acc) {
  return xav_cross_emit(op, xav_cross_loop(std::vector<std::vector<AlVal>>{nullptr}, lists), acc);
}

/// Sweep extended encodings over their register, displacement, and immediate boundaries.
[[nodiscard]] std::vector<AlVal> xav_gen_r5_ops(XaiStrList ccs, std::vector<AlVal> a0) {
  const auto regs16 = al_list(
    int64_t{0},
    int64_t{1},
    int64_t{2},
    int64_t{3},
    int64_t{4},
    int64_t{5},
    int64_t{6},
    int64_t{7},
    int64_t{8},
    int64_t{9},
    int64_t{10},
    int64_t{11},
    int64_t{12},
    int64_t{13},
    int64_t{14},
    int64_t{15}
  );
  const auto dst = al_list(int64_t{0}, int64_t{15});
  const auto tb = al_list(
    int64_t{0},
    int64_t{3},
    int64_t{4},
    int64_t{5},
    int64_t{8},
    int64_t{12},
    int64_t{13},
    int64_t{15}
  );
  const auto ti = al_list(int64_t{0}, int64_t{1}, int64_t{5}, int64_t{12}, int64_t{13}, int64_t{15});
  const auto ds = al_list(
    int64_t{0},
    int64_t{1},
    int64_t{-1},
    int64_t{127},
    int64_t{-128},
    int64_t{128},
    int64_t{-129},
    int64_t{65536},
    int64_t{-65536}
  );
  const auto ids = al_list(
    int64_t{0},
    int64_t{-128},
    int64_t{127},
    int64_t{128},
    int64_t{-129},
    int64_t{70000}
  );
  const auto vds = al_list(
    int64_t{0},
    int64_t{8},
    int64_t{127},
    int64_t{128},
    int64_t{-128},
    int64_t{-129},
    int64_t{4096}
  );
  [[maybe_unused]] const auto _x_th_1 = a0;
  [[maybe_unused]] const auto _x_th_2 = xav_gen_cross(int64_t{140}, std::vector<AlVal>{ccs, regs16}, _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xav_gen_cross(int64_t{141}, std::vector<AlVal>{regs16}, _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xav_gen_cross(
    int64_t{142},
    std::vector<AlVal>{
      tb,
      ds,
      al_list(
        int64_t{-1},
        int64_t{-2147483648},
        int64_t{0},
        int64_t{127},
        int64_t{2147483647}
      ),
    },
    _x_th_3
  );
  [[maybe_unused]] const auto _x_th_5 = xav_gen_cross(
    int64_t{143},
    std::vector<AlVal>{al_list(int64_t{0}, int64_t{8}, int64_t{15}), tb, ds},
    _x_th_4
  );
  [[maybe_unused]] const auto _x_th_6 = xav_gen_cross(
    int64_t{245},
    std::vector<AlVal>{al_list(int64_t{0}, int64_t{8}, int64_t{15}), tb, ds},
    _x_th_5
  );
  [[maybe_unused]] const auto _x_th_7 = xav_gen_cross(
    int64_t{144},
    std::vector<AlVal>{
      tb,
      ds,
      al_list(
        int64_t{0},
        int64_t{3},
        int64_t{4},
        int64_t{5},
        int64_t{8},
        int64_t{12},
        int64_t{15}
      ),
    },
    _x_th_6
  );
  [[maybe_unused]] const auto _x_th_8 = xav_gen_cross(
    int64_t{145},
    std::vector<AlVal>{
      al_list(int64_t{8}, int64_t{16}, int64_t{32}),
      al_list(int64_t{0}, int64_t{5}, int64_t{8}, int64_t{15}),
      regs16,
    },
    _x_th_7
  );
  [[maybe_unused]] const auto _x_th_9 = xav_gen_cross(
    int64_t{148},
    std::vector<AlVal>{
      dst,
      al_list(int64_t{0}, int64_t{3}, int64_t{4}, int64_t{5}, int64_t{12}, int64_t{13}),
      ti,
      al_list(int64_t{0}, int64_t{1}, int64_t{2}, int64_t{3}),
      ids,
    },
    _x_th_8
  );
  [[maybe_unused]] const auto _x_th_10 = xav_gen_cross(
    int64_t{150},
    std::vector<AlVal>{
      al_list(
        int64_t{0},
        int64_t{8},
        int64_t{4096},
        int64_t{65496},
        int64_t{63424},
        int64_t{2147483647}
      ),
      al_list(int64_t{-1}, int64_t{-2147483648}, int64_t{0}, int64_t{2147483647}, int64_t{7}),
    },
    _x_th_9
  );
  [[maybe_unused]] const auto _x_th_11 = xav_gen_cross(
    int64_t{40},
    std::vector<AlVal>{
      dst,
      al_list(int64_t{0}, int64_t{4}, int64_t{5}, int64_t{12}, int64_t{13}),
      al_list(int64_t{1}, int64_t{5}, int64_t{12}, int64_t{15}),
      ids,
    },
    _x_th_10
  );
  [[maybe_unused]] const auto _x_th_12 = xav_gen_cross(
    int64_t{41},
    std::vector<AlVal>{
      al_list(int64_t{0}, int64_t{4}, int64_t{5}, int64_t{12}, int64_t{13}),
      al_list(int64_t{1}, int64_t{5}, int64_t{12}, int64_t{15}),
      dst,
      ids,
    },
    _x_th_11
  );
  [[maybe_unused]] const auto _x_th_13 = xav_gen_cross(
    int64_t{42},
    std::vector<AlVal>{
      dst,
      al_list(int64_t{0}, int64_t{4}, int64_t{5}, int64_t{12}, int64_t{13}),
      al_list(int64_t{1}, int64_t{5}, int64_t{12}, int64_t{15}),
      ids,
    },
    _x_th_12
  );
  [[maybe_unused]] const auto _x_th_14 = xav_gen_cross(
    int64_t{43},
    std::vector<AlVal>{
      al_list(int64_t{0}, int64_t{4}, int64_t{5}, int64_t{12}, int64_t{13}),
      al_list(int64_t{1}, int64_t{5}, int64_t{12}, int64_t{15}),
      dst,
      ids,
    },
    _x_th_13
  );
  [[maybe_unused]] const auto _x_th_15 = xav_gen_cross(
    int64_t{44},
    std::vector<AlVal>{
      dst,
      al_list(int64_t{0}, int64_t{4}, int64_t{5}, int64_t{12}, int64_t{13}),
      al_list(int64_t{1}, int64_t{5}, int64_t{12}, int64_t{15}),
      ids,
    },
    _x_th_14
  );
  [[maybe_unused]] const auto _x_th_16 = xav_gen_cross(
    int64_t{45},
    std::vector<AlVal>{
      al_list(int64_t{0}, int64_t{4}, int64_t{5}, int64_t{12}, int64_t{13}),
      al_list(int64_t{1}, int64_t{5}, int64_t{12}, int64_t{15}),
      dst,
      ids,
    },
    _x_th_15
  );
  [[maybe_unused]] const auto _x_th_17 = xav_gen_cross(
    int64_t{187},
    std::vector<AlVal>{
      dst,
      al_list(int64_t{0}, int64_t{4}, int64_t{5}, int64_t{12}, int64_t{13}),
      al_list(int64_t{1}, int64_t{5}, int64_t{12}, int64_t{15}),
      ids,
    },
    _x_th_16
  );
  [[maybe_unused]] const auto _x_th_18 = xav_gen_cross(
    int64_t{188},
    std::vector<AlVal>{
      al_list(int64_t{0}, int64_t{4}, int64_t{5}, int64_t{12}, int64_t{13}),
      al_list(int64_t{1}, int64_t{5}, int64_t{12}, int64_t{15}),
      dst,
      ids,
    },
    _x_th_17
  );
  [[maybe_unused]] const auto _x_th_19 = xav_gen_cross(
    int64_t{246},
    std::vector<AlVal>{
      dst,
      al_list(int64_t{0}, int64_t{4}, int64_t{5}, int64_t{12}, int64_t{13}),
      al_list(int64_t{1}, int64_t{5}, int64_t{12}, int64_t{15}),
      ids,
    },
    _x_th_18
  );
  [[maybe_unused]] const auto _x_th_20 = xav_gen_cross(
    int64_t{247},
    std::vector<AlVal>{
      dst,
      al_list(int64_t{0}, int64_t{4}, int64_t{5}, int64_t{12}, int64_t{13}),
      al_list(int64_t{1}, int64_t{5}, int64_t{12}, int64_t{15}),
      ids,
    },
    _x_th_19
  );
  [[maybe_unused]] const auto _x_th_21 = xav_gen_cross(
    int64_t{248},
    std::vector<AlVal>{
      al_list(int64_t{0}, int64_t{4}, int64_t{5}, int64_t{12}, int64_t{13}),
      al_list(int64_t{1}, int64_t{5}, int64_t{12}, int64_t{15}),
      dst,
      ids,
    },
    _x_th_20
  );
  [[maybe_unused]] const auto _x_th_22 = xav_gen_cross(
    int64_t{190},
    std::vector<AlVal>{
      al_list(int64_t{0}, int64_t{4}, int64_t{5}, int64_t{12}, int64_t{13}),
      al_list(int64_t{1}, int64_t{5}, int64_t{12}, int64_t{15}),
      dst,
      ids,
      al_list(int64_t{23}, int64_t{24}, int64_t{25}, int64_t{26}, int64_t{27}),
    },
    _x_th_21
  );
  [[maybe_unused]] const auto _x_th_23 = xav_gen_cross(
    int64_t{120},
    std::vector<AlVal>{
      dst,
      al_list(int64_t{0}, int64_t{4}, int64_t{5}, int64_t{12}, int64_t{13}),
      al_list(int64_t{1}, int64_t{5}, int64_t{12}, int64_t{15}),
      ids,
    },
    _x_th_22
  );
  [[maybe_unused]] const auto _x_th_24 = xav_gen_cross(
    int64_t{196},
    std::vector<AlVal>{
      al_list(int64_t{0}, int64_t{7}, int64_t{8}, int64_t{15}),
      al_list(int64_t{0}, int64_t{4}, int64_t{5}, int64_t{12}, int64_t{13}),
      al_list(int64_t{1}, int64_t{5}, int64_t{12}, int64_t{15}),
      ids,
      al_list(int64_t{0}, int64_t{1}, int64_t{2}, int64_t{3}),
    },
    _x_th_23
  );
  [[maybe_unused]] const auto _x_th_25 = xav_gen_cross(
    int64_t{197},
    std::vector<AlVal>{
      al_list(int64_t{0}, int64_t{7}, int64_t{8}, int64_t{15}),
      al_list(int64_t{0}, int64_t{4}, int64_t{5}, int64_t{12}, int64_t{13}),
      al_list(int64_t{1}, int64_t{5}, int64_t{12}, int64_t{15}),
      ids,
      al_list(int64_t{0}, int64_t{1}, int64_t{2}, int64_t{3}),
    },
    _x_th_24
  );
  [[maybe_unused]] const auto _x_th_26 = xav_gen_cross(
    int64_t{210},
    std::vector<AlVal>{
      al_list(int64_t{0}, int64_t{7}, int64_t{8}, int64_t{15}),
      al_list(int64_t{0}, int64_t{4}, int64_t{5}, int64_t{8}, int64_t{12}, int64_t{13}),
      al_list(int64_t{0}, int64_t{1}, int64_t{5}, int64_t{8}, int64_t{12}, int64_t{13}),
      vds,
      al_list(int64_t{0}, int64_t{3}),
      al_list(int64_t{0}, int64_t{1}, int64_t{2}, int64_t{3}),
    },
    _x_th_25
  );
  [[maybe_unused]] const auto _x_th_27 = xav_gen_cross(
    int64_t{211},
    std::vector<AlVal>{
      al_list(int64_t{0}, int64_t{4}, int64_t{5}, int64_t{8}, int64_t{12}, int64_t{13}),
      al_list(int64_t{0}, int64_t{1}, int64_t{5}, int64_t{8}, int64_t{12}, int64_t{13}),
      al_list(int64_t{0}, int64_t{7}, int64_t{8}, int64_t{15}),
      vds,
      al_list(int64_t{0}, int64_t{3}),
      al_list(int64_t{0}, int64_t{1}, int64_t{2}, int64_t{3}),
    },
    _x_th_26
  );
  [[maybe_unused]] const auto _x_th_28 = xav_gen_sse_mem(
    int64_t{151},
    al_list(int64_t{0}, int64_t{7}, int64_t{8}, int64_t{12}, int64_t{15}),
    al_list(int64_t{0}, int64_t{4}, int64_t{5}, int64_t{12}, int64_t{13}),
    al_list(int64_t{0}, int64_t{16}, int64_t{-16}, int64_t{256}),
    _x_th_27
  );
  [[maybe_unused]] const auto _x_th_29 = xav_gen_rr_ops(
    al_list(
      int64_t{152},
      int64_t{153},
      int64_t{154},
      int64_t{156},
      int64_t{158},
      int64_t{159},
      int64_t{160},
      int64_t{179},
      int64_t{181},
      int64_t{184},
      int64_t{185},
      int64_t{192},
      int64_t{193},
      int64_t{194},
      int64_t{195},
      int64_t{198},
      int64_t{199},
      int64_t{200},
      int64_t{201},
      int64_t{202},
      int64_t{203},
      int64_t{204},
      int64_t{205},
      int64_t{206},
      int64_t{208},
      int64_t{209},
      int64_t{240},
      int64_t{241},
      int64_t{242}
    ),
    al_list(
      al_cons(int64_t{0}, int64_t{1}),
      al_cons(int64_t{0}, int64_t{7}),
      al_cons(int64_t{7}, int64_t{8}),
      al_cons(int64_t{8}, int64_t{12}),
      al_cons(int64_t{12}, int64_t{15}),
      al_cons(int64_t{15}, int64_t{0})
    ),
    _x_th_28
  );
  [[maybe_unused]] const auto _x_th_30 = xav_gen_cross(
    int64_t{239},
    std::vector<AlVal>{
      al_list(int64_t{0}, int64_t{7}, int64_t{8}, int64_t{15}),
      al_list(int64_t{0}, int64_t{7}, int64_t{8}, int64_t{15}),
      al_list(int64_t{0}, int64_t{1}, int64_t{2}, int64_t{3}),
    },
    _x_th_29
  );
  [[maybe_unused]] const auto _x_th_31 = xav_gen_cross(
    int64_t{155},
    std::vector<AlVal>{
      al_list(int64_t{0}, int64_t{7}, int64_t{8}, int64_t{15}),
      al_list(int64_t{0}, int64_t{7}, int64_t{8}, int64_t{15}),
      al_list(int64_t{0}, int64_t{14}, int64_t{27}, int64_t{177}, int64_t{255}),
    },
    _x_th_30
  );
  [[maybe_unused]] const auto _x_th_32 = xav_gen_cross(
    int64_t{157},
    std::vector<AlVal>{
      al_list(int64_t{0}, int64_t{7}, int64_t{8}, int64_t{15}),
      al_list(int64_t{0}, int64_t{7}, int64_t{8}, int64_t{15}),
      al_list(int64_t{0}, int64_t{4}, int64_t{8}, int64_t{12}, int64_t{16}, int64_t{255}),
    },
    _x_th_31
  );
  [[maybe_unused]] const auto _x_th_33 = xav_gen_cross(
    int64_t{161},
    std::vector<AlVal>{
      al_list(int64_t{0}, int64_t{7}, int64_t{8}, int64_t{15}),
      al_list(int64_t{0}, int64_t{7}, int64_t{8}, int64_t{15}),
      al_list(int64_t{0}, int64_t{7}, int64_t{8}, int64_t{15}),
    },
    _x_th_32
  );
  [[maybe_unused]] const auto _x_th_34 = xav_gen_cross(
    int64_t{162},
    std::vector<AlVal>{
      al_list(int64_t{0}, int64_t{7}, int64_t{8}, int64_t{15}),
      al_list(int64_t{0}, int64_t{7}, int64_t{8}, int64_t{15}),
      al_list(int64_t{0}, int64_t{7}, int64_t{8}, int64_t{15}),
    },
    _x_th_33
  );
  [[maybe_unused]] const auto _x_th_35 = xav_gen_cross(int64_t{163}, std::vector<AlVal>{regs16, regs16}, _x_th_34);
  [[maybe_unused]] const auto _x_th_36 = xav_gen_rr_ops(
    al_list(
      int64_t{164},
      int64_t{165},
      int64_t{166},
      int64_t{167},
      int64_t{168},
      int64_t{169},
      int64_t{170},
      int64_t{173}
    ),
    al_list(
      al_cons(int64_t{0}, int64_t{1}),
      al_cons(int64_t{0}, int64_t{7}),
      al_cons(int64_t{7}, int64_t{8}),
      al_cons(int64_t{8}, int64_t{12}),
      al_cons(int64_t{12}, int64_t{15}),
      al_cons(int64_t{15}, int64_t{0})
    ),
    _x_th_35
  );
  [[maybe_unused]] const auto _x_th_37 = xav_gen_sse_mem(
    int64_t{171},
    al_list(int64_t{0}, int64_t{7}, int64_t{8}, int64_t{12}, int64_t{15}),
    al_list(int64_t{0}, int64_t{4}, int64_t{5}, int64_t{12}, int64_t{13}),
    al_list(int64_t{0}, int64_t{16}, int64_t{-16}, int64_t{256}),
    _x_th_36
  );
  [[maybe_unused]] const auto _x_th_38 = xav_gen_cross(
    int64_t{172},
    std::vector<AlVal>{
      al_list(int64_t{0}, int64_t{8}, int64_t{15}),
      al_list(int64_t{0}, int64_t{7}, int64_t{12}),
      al_list(int64_t{0}, int64_t{8}, int64_t{15}),
    },
    _x_th_37
  );
  [[maybe_unused]] const auto _x_th_39 = xav_gen_cross(
    int64_t{174},
    std::vector<AlVal>{
      al_list(int64_t{0}, int64_t{8}, int64_t{15}),
      al_list(int64_t{0}, int64_t{7}, int64_t{12}),
      al_list(int64_t{0}, int64_t{8}, int64_t{15}),
    },
    _x_th_38
  );
  [[maybe_unused]] const auto _x_th_40 = xav_gen_cross(
    int64_t{175},
    std::vector<AlVal>{
      al_list(int64_t{0}, int64_t{8}, int64_t{15}),
      al_list(int64_t{0}, int64_t{7}, int64_t{12}),
      al_list(int64_t{0}, int64_t{8}, int64_t{15}),
    },
    _x_th_39
  );
  [[maybe_unused]] const auto _x_th_41 = xav_gen_cross(
    int64_t{176},
    std::vector<AlVal>{
      al_list(int64_t{0}, int64_t{8}, int64_t{15}),
      al_list(int64_t{0}, int64_t{7}, int64_t{12}),
      al_list(int64_t{0}, int64_t{8}, int64_t{15}),
    },
    _x_th_40
  );
  [[maybe_unused]] const auto _x_th_42 = xav_gen_cross(
    int64_t{212},
    std::vector<AlVal>{
      al_list(int64_t{0}, int64_t{7}, int64_t{8}, int64_t{15}),
      al_list(int64_t{0}, int64_t{7}, int64_t{8}, int64_t{15}),
      al_list(int64_t{0}, int64_t{7}, int64_t{8}, int64_t{15}),
    },
    _x_th_41
  );
  [[maybe_unused]] const auto _x_th_43 = xav_gen_cross(
    int64_t{213},
    std::vector<AlVal>{
      al_list(int64_t{0}, int64_t{7}, int64_t{8}, int64_t{15}),
      al_list(int64_t{0}, int64_t{7}, int64_t{8}, int64_t{15}),
      al_list(int64_t{0}, int64_t{7}, int64_t{8}, int64_t{15}),
    },
    _x_th_42
  );
  [[maybe_unused]] const auto _x_th_44 = xav_gen_rr_ops(
    al_list(int64_t{214}),
    al_list(
      al_cons(int64_t{0}, int64_t{1}),
      al_cons(int64_t{0}, int64_t{7}),
      al_cons(int64_t{7}, int64_t{8}),
      al_cons(int64_t{8}, int64_t{12}),
      al_cons(int64_t{12}, int64_t{15}),
      al_cons(int64_t{15}, int64_t{0}),
      al_cons(int64_t{9}, int64_t{9})
    ),
    _x_th_43
  );
  [[maybe_unused]] const auto _x_th_45 = xav_gen_fpx_ops(_x_th_44);
  [[maybe_unused]] const auto _x_th_46 = xav_gen_cross(int64_t{177}, std::vector<AlVal>{regs16}, _x_th_45);
  return xav_gen_cross(int64_t{178}, std::vector<AlVal>{regs16}, _x_th_46);
}

/// Exercise both REX/VEX extension bits and each VEX.vvvv extension independently.
// local
[[nodiscard]] std::vector<AlVal> xav_gen_fpx_ops(std::vector<AlVal> acc) {
  const auto r = sexp(int64_t{0}, int64_t{7}, int64_t{8}, int64_t{15});
  const auto rr = al_list(r, r);
  const auto rrr = al_list(r, r, r);
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = xav_gen_cross(int64_t{215}, rrr, _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xav_gen_cross(int64_t{216}, rrr, _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xav_gen_cross(int64_t{217}, rr, _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xav_gen_cross(int64_t{218}, rr, _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xav_gen_cross(int64_t{219}, rr, _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xav_gen_cross(
    int64_t{220},
    std::vector<AlVal>{r, sexp(int64_t{0}, int64_t{8}, int64_t{15})},
    _x_th_6
  );
  [[maybe_unused]] const auto _x_th_8 = xav_gen_cross(
    int64_t{221},
    std::vector<AlVal>{r, r, sexp(int64_t{0}, int64_t{136}, int64_t{221}, int64_t{255})},
    _x_th_7
  );
  [[maybe_unused]] const auto _x_th_9 = xav_gen_cross(int64_t{222}, rr, _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = xav_gen_cross(
    int64_t{223},
    std::vector<AlVal>{r, r, sexp(int64_t{0}, int64_t{3}, int64_t{7})},
    _x_th_9
  );
  [[maybe_unused]] const auto _x_th_11 = xav_gen_cross(int64_t{224}, rr, _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = xav_gen_cross(int64_t{225}, rr, _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = xav_gen_cross(int64_t{226}, std::vector<AlVal>{r, r, sexp(int64_t{0})}, _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = xav_gen_cross(
    int64_t{235},
    std::vector<AlVal>{sexp(int64_t{0}, int64_t{3}, int64_t{7}, int64_t{8}, int64_t{11}, int64_t{15})},
    _x_th_13
  );
  [[maybe_unused]] const auto _x_th_15 = xav_gen_cross(
    int64_t{236},
    std::vector<AlVal>{sexp(int64_t{0}, int64_t{3}, int64_t{7}, int64_t{8}, int64_t{11}, int64_t{15})},
    _x_th_14
  );
  [[maybe_unused]] const auto _x_th_16 = xav_gen_cross(
    int64_t{238},
    std::vector<AlVal>{
      sexp(
        int64_t{0},
        int64_t{3},
        int64_t{6},
        int64_t{7},
        int64_t{8},
        int64_t{11},
        int64_t{15}
      ),
    },
    _x_th_15
  );
  [[maybe_unused]] const auto _x_th_17 = xav_gen_cross(int64_t{249}, rrr, _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = xav_gen_cross(int64_t{250}, rrr, _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = xav_gen_cross(int64_t{251}, rrr, _x_th_18);
  [[maybe_unused]] const auto _x_th_20 = xav_gen_cross(int64_t{252}, rrr, _x_th_19);
  [[maybe_unused]] const auto _x_th_21 = xav_gen_cross(
    int64_t{253},
    std::vector<AlVal>{
      r,
      r,
      sexp(
        int64_t{0},
        int64_t{1},
        int64_t{27},
        int64_t{30},
        int64_t{31},
        int64_t{32},
        int64_t{63},
        int64_t{255}
      ),
    },
    _x_th_20
  );
  [[maybe_unused]] const auto _x_th_22 = xav_gen_cross(
    int64_t{254},
    std::vector<AlVal>{
      r,
      r,
      sexp(
        int64_t{0},
        int64_t{1},
        int64_t{27},
        int64_t{30},
        int64_t{31},
        int64_t{32},
        int64_t{63},
        int64_t{255}
      ),
    },
    _x_th_21
  );
  [[maybe_unused]] const auto _x_th_23 = xav_gen_cross(
    int64_t{255},
    std::vector<AlVal>{r, r, sexp(int64_t{0}, int64_t{177}, int64_t{238}, int64_t{255})},
    _x_th_22
  );
  [[maybe_unused]] const auto _x_th_24 = xav_gen_cross(int64_t{256}, rr, _x_th_23);
  [[maybe_unused]] const auto _x_th_25 = xav_gen_cross(
    int64_t{257},
    std::vector<AlVal>{r, r, r, sexp(int64_t{0}, int64_t{1})},
    _x_th_24
  );
  [[maybe_unused]] const auto _x_th_26 = xav_gen_cross(
    int64_t{258},
    std::vector<AlVal>{r, r, sexp(int64_t{0}, int64_t{1})},
    _x_th_25
  );
  [[maybe_unused]] const auto _x_th_27 = xav_gen_cross(int64_t{259}, rr, _x_th_26);
  [[maybe_unused]] const auto _x_th_28 = xav_gen_cross(int64_t{260}, rr, _x_th_27);
  [[maybe_unused]] const auto _x_th_29 = xav_gen_cross(
    int64_t{262},
    std::vector<AlVal>{
      r,
      r,
      sexp(
        int64_t{0},
        int64_t{1},
        int64_t{2},
        int64_t{3},
        int64_t{8},
        int64_t{9},
        int64_t{10},
        int64_t{11}
      ),
    },
    _x_th_28
  );
  [[maybe_unused]] const auto _x_th_30 = xav_gen_cross(int64_t{264}, rrr, _x_th_29);
  [[maybe_unused]] const auto _x_th_31 = xav_gen_cross(
    int64_t{265},
    std::vector<AlVal>{
      r,
      r,
      sexp(
        int64_t{0},
        int64_t{1},
        int64_t{7},
        int64_t{31},
        int64_t{63},
        int64_t{128},
        int64_t{255}
      ),
    },
    _x_th_30
  );
  [[maybe_unused]] const auto _x_th_32 = xav_gen_cross(int64_t{268}, rrr, _x_th_31);
  [[maybe_unused]] const auto _x_th_33 = xav_gen_cross(int64_t{269}, rrr, _x_th_32);
  [[maybe_unused]] const auto _x_th_34 = xav_gen_cross(
    int64_t{270},
    std::vector<AlVal>{
      r,
      r,
      r,
      sexp(
        int64_t{0},
        int64_t{1},
        int64_t{2},
        int64_t{14},
        int64_t{17},
        int64_t{30},
        int64_t{31}
      ),
    },
    _x_th_33
  );
  [[maybe_unused]] const auto _x_th_35 = xav_gen_cross(
    int64_t{271},
    std::vector<AlVal>{
      sexp(
        int64_t{0},
        int64_t{4},
        int64_t{5},
        int64_t{7},
        int64_t{8},
        int64_t{12},
        int64_t{13},
        int64_t{15}
      ),
      r,
    },
    _x_th_34
  );
  [[maybe_unused]] const auto _x_th_36 = xav_gen_cross(
    int64_t{272},
    std::vector<AlVal>{
      sexp(
        int64_t{0},
        int64_t{4},
        int64_t{5},
        int64_t{7},
        int64_t{8},
        int64_t{12},
        int64_t{13},
        int64_t{15}
      ),
      r,
    },
    _x_th_35
  );
  return al_append(sexp(
    sexp(int64_t{227}),
    sexp(int64_t{228}),
    sexp(int64_t{229}),
    sexp(int64_t{230}),
    sexp(int64_t{231}),
    sexp(int64_t{232}),
    sexp(int64_t{233}),
    sexp(int64_t{234}),
    sexp(int64_t{237}),
    sexp(int64_t{243}),
    sexp(int64_t{244})
  ), _x_th_36);
}

/// Build exhaustive executable IR covering all 172 executable opcodes in 0..179 (excluding data pseudos 46..50 and
/// reserved 146, 147, 149) plus indexed-with-displacement forms (40..45, 120, 148).
[[nodiscard]] std::vector<AlVal> xav_build_enc_code_ir() {
  const auto ccs = al_list("e", "ne", "l", "le", "g", "ge", "b", "be", "a", "ae", "o", "no", "s", "ns");
  const auto tricky_bases = al_list(
    int64_t{0},
    int64_t{3},
    int64_t{4},
    int64_t{5},
    int64_t{8},
    int64_t{12},
    int64_t{13},
    int64_t{15}
  );
  const auto tricky_idxs = al_list(int64_t{0}, int64_t{1}, int64_t{5}, int64_t{12}, int64_t{13}, int64_t{15});
  const auto disps = al_list(
    int64_t{0},
    int64_t{1},
    int64_t{-1},
    int64_t{127},
    int64_t{-128},
    int64_t{128},
    int64_t{-129},
    int64_t{65536},
    int64_t{-65536}
  );
  const auto movri_imms = al_list(
    int64_t{0},
    int64_t{1},
    int64_t{-1},
    int64_t{127},
    int64_t{-128},
    int64_t{128},
    int64_t{2147483647},
    int64_t{-2147483648},
    int64_t{4294967295LL},
    int64_t{-4294967296LL},
    int64_t{1152921504606846975LL},
    int64_t{-1152921504606846976LL},
    int64_t{-9223372036854775807LL-1}
  );
  const auto rr_pairs = al_list(
    al_cons(int64_t{0}, int64_t{1}),
    al_cons(int64_t{3}, int64_t{4}),
    al_cons(int64_t{5}, int64_t{12}),
    al_cons(int64_t{8}, int64_t{13}),
    al_cons(int64_t{14}, int64_t{15}),
    al_cons(int64_t{15}, int64_t{0})
  );
  const auto x_pairs = al_list(
    al_cons(int64_t{0}, int64_t{1}),
    al_cons(int64_t{0}, int64_t{7}),
    al_cons(int64_t{7}, int64_t{8}),
    al_cons(int64_t{8}, int64_t{12}),
    al_cons(int64_t{12}, int64_t{15}),
    al_cons(int64_t{15}, int64_t{0})
  );
  const auto xregs = al_list(int64_t{0}, int64_t{7}, int64_t{8}, int64_t{12}, int64_t{15});
  const auto m_bases = al_list(int64_t{0}, int64_t{4}, int64_t{5}, int64_t{12}, int64_t{13});
  const auto m_disps = al_list(int64_t{0}, int64_t{16}, int64_t{-16}, int64_t{256});
  const auto a = xav_push_insts(nullptr, int64_t{0}(".Lstart"), int64_t{0}("_start"));
  const auto a_2 = xav_gen_rr_pairs(int64_t{1}, rr_pairs, a);
  const auto a_3 = xav_gen_mov_mem_bases(tricky_bases, disps, a_2);
  const auto a_4 = xav_gen_mov_ri_imms(
    al_list(
      int64_t{0},
      int64_t{3},
      int64_t{4},
      int64_t{5},
      int64_t{8},
      int64_t{12},
      int64_t{13},
      int64_t{15}
    ),
    movri_imms,
    a_3
  );
  const auto a_5 = xav_gen_jcc_all(int64_t{5}, ccs, ".Lfar", a_4);
  const auto a_6 = xav_push_insts(a_5, int64_t{7}(".Lfar"));
  const auto a_7 = xav_push_insts(a_6, int64_t{9}(".Lfar"));
  const auto a_8 = xav_push_insts(a_7, int64_t{0}(".Lsh_bwd"));
  const auto a_9 = xav_gen_jcc_all(int64_t{6}, ccs, ".Lsh_fwd", a_8);
  const auto a_10 = xav_push_insts(a_9, int64_t{8}(".Lsh_fwd"));
  const auto a_11 = xav_push_insts(a_10, int64_t{6}("e", ".Lsh_bwd"));
  const auto a_12 = xav_push_insts(a_11, int64_t{8}(".Lsh_bwd"));
  const auto a_13 = xav_push_insts(a_12, int64_t{0}(".Lsh_fwd"));
  const auto a_14 = xav_gen_aluri_ops(
    al_list(int64_t{10}, int64_t{11}, int64_t{12}, int64_t{31}, int64_t{32}, int64_t{33}),
    al_list(int64_t{0}, int64_t{4}, int64_t{5}, int64_t{8}, int64_t{12}, int64_t{15}),
    al_list(
      int64_t{0},
      int64_t{1},
      int64_t{-1},
      int64_t{127},
      int64_t{-128},
      int64_t{128},
      int64_t{-1000},
      int64_t{100000}
    ),
    a_13
  );
  const auto a_15 = xav_gen_aluri_regs(
    int64_t{13},
    al_list(
      int64_t{0},
      int64_t{1},
      int64_t{3},
      int64_t{4},
      int64_t{5},
      int64_t{7},
      int64_t{8},
      int64_t{12},
      int64_t{15}
    ),
    al_list(int64_t{0}, int64_t{7}, int64_t{127}, int64_t{128}, int64_t{65535}, int64_t{-1}),
    a_14
  );
  const auto a_16 = xav_push_insts(
    a_15,
    int64_t{15}(int64_t{0}, ".Lfar"),
    int64_t{15}(int64_t{12}, ".Lfar"),
    int64_t{15}(int64_t{15}, ".Lstart")
  );
  const auto a_17 = xav_push_insts(
    a_16,
    int64_t{16}(int64_t{0}, ".Lfar"),
    int64_t{16}(int64_t{13}, ".Lfar"),
    int64_t{16}(int64_t{15}, ".Lstart")
  );
  const auto a_18 = xav_push_insts(
    a_17,
    int64_t{17}(".Lfar", int64_t{0}),
    int64_t{17}(".Lfar", int64_t{12}),
    int64_t{17}(".Lstart", int64_t{15})
  );
  const auto a_19 = xav_push_insts(
    a_18,
    int64_t{180}(int64_t{0}, ".Lfar"),
    int64_t{180}(int64_t{7}, ".Lfar"),
    int64_t{180}(int64_t{8}, ".Lfar"),
    int64_t{180}(int64_t{15}, ".Lstart")
  );
  const auto a_20 = xav_push_insts(
    a_19,
    int64_t{18}(int64_t{0}),
    int64_t{18}(int64_t{5}),
    int64_t{18}(int64_t{8}),
    int64_t{18}(int64_t{15})
  );
  const auto a_21 = xav_push_insts(
    a_20,
    int64_t{19}(int64_t{15}),
    int64_t{19}(int64_t{8}),
    int64_t{19}(int64_t{5}),
    int64_t{19}(int64_t{0})
  );
  const auto a_22 = xav_push_insts(
    a_21,
    int64_t{20}(int64_t{0}),
    int64_t{20}(int64_t{7}),
    int64_t{20}(int64_t{-128}),
    int64_t{20}(int64_t{127}),
    int64_t{20}(int64_t{128}),
    int64_t{20}(int64_t{100000}),
    int64_t{20}(int64_t{-100000})
  );
  const auto a_23 = xav_gen_rr_ops(
    al_list(
      int64_t{22},
      int64_t{23},
      int64_t{24},
      int64_t{25},
      int64_t{26},
      int64_t{27},
      int64_t{28},
      int64_t{29},
      int64_t{30},
      int64_t{37},
      int64_t{263}
    ),
    rr_pairs,
    a_22
  );
  const auto a_24 = xav_gen_aluri_ops(
    al_list(int64_t{34}, int64_t{35}, int64_t{36}),
    al_list(int64_t{0}, int64_t{1}, int64_t{8}, int64_t{12}, int64_t{15}),
    al_list(int64_t{1}, int64_t{3}, int64_t{7}, int64_t{31}, int64_t{63}),
    a_23
  );
  const auto a_25 = xav_push_insts(
    a_24,
    int64_t{57}(int64_t{0}),
    int64_t{57}(int64_t{12}),
    int64_t{58}(int64_t{1}),
    int64_t{58}(int64_t{15}),
    int64_t{67}(int64_t{8}),
    int64_t{67}(int64_t{13})
  );
  const auto a_26 = xav_push_insts(
    a_25,
    int64_t{38}(int64_t{0}, int64_t{0}, int64_t{0}),
    int64_t{38}(int64_t{15}, int64_t{4}, int64_t{0}),
    int64_t{38}(int64_t{8}, int64_t{5}, int64_t{0}),
    int64_t{38}(int64_t{12}, int64_t{12}, int64_t{16}),
    int64_t{38}(int64_t{13}, int64_t{13}, int64_t{128})
  );
  const auto a_27 = xav_push_insts(
    a_26,
    int64_t{39}(int64_t{0}, int64_t{0}, int64_t{0}),
    int64_t{39}(int64_t{4}, int64_t{0}, int64_t{4}),
    int64_t{39}(int64_t{5}, int64_t{0}, int64_t{7}),
    int64_t{39}(int64_t{12}, int64_t{16}, int64_t{12}),
    int64_t{39}(int64_t{13}, int64_t{128}, int64_t{15})
  );
  const auto a_28 = xav_gen_sib_all(
    al_list(int64_t{0}, int64_t{4}, int64_t{5}, int64_t{12}, int64_t{13}),
    tricky_idxs,
    a_27
  );
  const auto a_29 = xav_gen_align16_shifts(a_28);
  const auto a_30 = xav_gen_align32_shifts_loop(int64_t{1}, al_cons(al_list(int64_t{191}), a_29));
  const auto a_31 = xav_gen_align64_shifts_loop(int64_t{1}, al_cons(al_list(int64_t{267}), a_30));
  const auto a_32 = xav_push_insts(a_31, int64_t{52}(), int64_t{53}(), int64_t{54}(), int64_t{55}());
  const auto a_33 = xav_gen_rr_pairs(int64_t{56}, rr_pairs, a_32);
  const auto a_34 = xav_push_insts(
    a_33,
    int64_t{59}(int64_t{0}),
    int64_t{59}(int64_t{11}),
    int64_t{59}(int64_t{15}),
    int64_t{60}(int64_t{2}),
    int64_t{60}(int64_t{11}),
    int64_t{60}(int64_t{12})
  );
  const auto a_35 = xav_push_insts(
    a_34,
    int64_t{61}(int64_t{0}),
    int64_t{61}(int64_t{12}),
    int64_t{62}(int64_t{3}),
    int64_t{62}(int64_t{15}),
    int64_t{63}(int64_t{1}),
    int64_t{63}(int64_t{13}),
    int64_t{64}(int64_t{2}),
    int64_t{64}(int64_t{14}),
    int64_t{65}(int64_t{6}),
    int64_t{65}(int64_t{11}),
    int64_t{66}(int64_t{7}),
    int64_t{66}(int64_t{15}),
    int64_t{238}(int64_t{6}),
    int64_t{238}(int64_t{11})
  );
  const auto a_36 = xav_push_insts(a_35, int64_t{68}(), int64_t{75}());
  const auto a_37 = xav_gen_rr_ops(
    al_list(int64_t{69}, int64_t{78}, int64_t{139}, int64_t{189}),
    rr_pairs,
    a_36
  );
  const auto a_38 = xav_push_insts(
    a_37,
    int64_t{70}(int64_t{0}, int64_t{0}),
    int64_t{70}(int64_t{9}, int64_t{224}),
    int64_t{70}(int64_t{15}, int64_t{65496}),
    int64_t{71}(int64_t{0}, int64_t{0}),
    int64_t{71}(int64_t{216}, int64_t{9}),
    int64_t{71}(int64_t{65496}, int64_t{15})
  );
  const auto a_39 = xav_push_insts(
    a_38,
    int64_t{72}(int64_t{3}, int64_t{0}, int64_t{0}),
    int64_t{72}(int64_t{4}, int64_t{8}, int64_t{12}),
    int64_t{72}(int64_t{13}, int64_t{0}, int64_t{15}),
    int64_t{73}(int64_t{0}, int64_t{0}, int64_t{1}),
    int64_t{73}(int64_t{12}, int64_t{16}, int64_t{14}),
    int64_t{73}(int64_t{5}, int64_t{0}, int64_t{9}),
    int64_t{74}(int64_t{3}, int64_t{0}, int64_t{2}),
    int64_t{74}(int64_t{12}, int64_t{128}, int64_t{15}),
    int64_t{74}(int64_t{13}, int64_t{0}, int64_t{8})
  );
  const auto a_40 = xav_gen_cmov_all(ccs, a_39);
  const auto a_41 = xav_push_insts(
    a_40,
    int64_t{77}(int64_t{0}, int64_t{3}, int64_t{8}),
    int64_t{77}(int64_t{8}, int64_t{15}, int64_t{-128}),
    int64_t{77}(int64_t{12}, int64_t{13}, int64_t{100000})
  );
  const auto a_42 = xav_gen_rr_ops(
    al_list(int64_t{79}, int64_t{80}, int64_t{84}, int64_t{92}, int64_t{93}),
    x_pairs,
    a_41
  );
  const auto a_43 = xav_gen_sse_mem(int64_t{81}, xregs, m_bases, m_disps, a_42);
  const auto a_44 = xav_gen_rr_ops(
    al_list(
      int64_t{82},
      int64_t{83},
      int64_t{85},
      int64_t{86},
      int64_t{87},
      int64_t{88},
      int64_t{89},
      int64_t{90},
      int64_t{91},
      int64_t{94},
      int64_t{99},
      int64_t{100},
      int64_t{101},
      int64_t{102}
    ),
    x_pairs,
    a_43
  );
  const auto a_45 = xav_gen_sse_mem(int64_t{95}, xregs, m_bases, m_disps, a_44);
  const auto a_46 = xav_gen_sse_mem(int64_t{96}, xregs, m_bases, m_disps, a_45);
  const auto a_47 = xav_gen_sse_mem(int64_t{97}, xregs, m_bases, m_disps, a_46);
  const auto a_48 = xav_gen_sse_mem(int64_t{98}, xregs, m_bases, m_disps, a_47);
  const auto a_49 = xav_push_insts(a_48, int64_t{103}(), int64_t{104}(), int64_t{105}());
  const auto a_50 = xav_gen_sse_mem(int64_t{106}, xregs, m_bases, m_disps, a_49);
  const auto a_51 = xav_gen_sse_mem(int64_t{107}, xregs, m_bases, m_disps, a_50);
  const auto a_52 = xav_push_insts(
    a_51,
    int64_t{108}(int64_t{0}, int64_t{7}, int64_t{8}),
    int64_t{108}(int64_t{8}, int64_t{12}, int64_t{15}),
    int64_t{108}(int64_t{15}, int64_t{0}, int64_t{12})
  );
  const auto a_53 = xav_push_insts(
    a_52,
    int64_t{109}(int64_t{0}, int64_t{7}, int64_t{8}),
    int64_t{109}(int64_t{12}, int64_t{15}, int64_t{0}),
    int64_t{109}(int64_t{8}, int64_t{8}, int64_t{15})
  );
  const auto a_54 = xav_push_insts(
    a_53,
    int64_t{110}(int64_t{0}, int64_t{7}, int64_t{8}),
    int64_t{110}(int64_t{8}, int64_t{12}, int64_t{15}),
    int64_t{110}(int64_t{15}, int64_t{8}, int64_t{0}),
    int64_t{110}(int64_t{15}, int64_t{8}, int64_t{12}, int64_t{0})
  );
  const auto a_55 = xav_gen_sse_mem(int64_t{111}, xregs, m_bases, m_disps, a_54);
  const auto a_56 = xav_push_insts(
    a_55,
    int64_t{112}(int64_t{0}, int64_t{7}, int64_t{0}),
    int64_t{112}(int64_t{0}, int64_t{7}, int64_t{1}),
    int64_t{112}(int64_t{8}, int64_t{15}, int64_t{0}),
    int64_t{112}(int64_t{15}, int64_t{12}, int64_t{1})
  );
  const auto a_57 = xav_push_insts(
    a_56,
    int64_t{113}(int64_t{0}, int64_t{0}, int64_t{0}),
    int64_t{113}(int64_t{8}, int64_t{12}, int64_t{15}),
    int64_t{113}(int64_t{15}, int64_t{15}, int64_t{15})
  );
  const auto a_58 = xav_gen_sse_mem(int64_t{114}, xregs, m_bases, m_disps, a_57);
  const auto a_59 = xav_gen_sse_mem(int64_t{115}, xregs, m_bases, m_disps, a_58);
  const auto a_60 = xav_gen_rr_ops(
    al_list(
      int64_t{116},
      int64_t{117},
      int64_t{118},
      int64_t{119},
      int64_t{132},
      int64_t{133}
    ),
    x_pairs,
    a_59
  );
  const auto a_61 = xav_push_insts(
    a_60,
    int64_t{132}(int64_t{4}, int64_t{0}),
    int64_t{132}(int64_t{5}, int64_t{8}),
    int64_t{132}(int64_t{13}, int64_t{15})
  );
  const auto a_62 = xav_push_insts(
    a_61,
    int64_t{120}(int64_t{0}, int64_t{0}, int64_t{1}),
    int64_t{120}(int64_t{15}, int64_t{4}, int64_t{5}),
    int64_t{120}(int64_t{8}, int64_t{5}, int64_t{12}),
    int64_t{120}(int64_t{12}, int64_t{12}, int64_t{13}),
    int64_t{120}(int64_t{14}, int64_t{13}, int64_t{15})
  );
  const auto a_63 = xav_gen_sse_mem(int64_t{121}, xregs, m_bases, m_disps, a_62);
  const auto a_64 = xav_gen_sse_mem(int64_t{134}, xregs, m_bases, m_disps, a_63);
  const auto a_65 = xav_gen_sse_mem(int64_t{135}, xregs, m_bases, m_disps, a_64);
  const auto a_66 = xav_gen_sse_mem(int64_t{261}, xregs, m_bases, m_disps, a_65);
  const auto a_67 = xav_gen_sse_mem(int64_t{136}, xregs, m_bases, m_disps, a_66);
  const auto a_68 = xav_gen_aluri_ops(
    al_list(int64_t{137}),
    al_list(int64_t{0}, int64_t{1}, int64_t{3}, int64_t{8}, int64_t{12}, int64_t{15}),
    al_list(int64_t{0}, int64_t{1}, int64_t{7}, int64_t{13}, int64_t{16}, int64_t{31}),
    a_67
  );
  const auto a_69 = xav_gen_aluri_ops(
    al_list(int64_t{266}),
    al_list(int64_t{0}, int64_t{1}, int64_t{3}, int64_t{8}, int64_t{12}, int64_t{15}),
    al_list(
      int64_t{-128},
      int64_t{-1},
      int64_t{0},
      int64_t{1},
      int64_t{127},
      int64_t{1000},
      int64_t{-1000}
    ),
    a_68
  );
  const auto a_70 = xav_gen_aluri_ops(
    al_list(int64_t{183}),
    xav_int_range(int64_t{0}, int64_t{16}, nullptr),
    xav_int_range(int64_t{1}, int64_t{64}, nullptr),
    a_69
  );
  const auto a_71 = xav_push_insts(
    a_70,
    int64_t{186}(int64_t{0}),
    int64_t{186}(int64_t{1}),
    int64_t{186}(int64_t{2})
  );
  const auto a_72 = xav_push_insts(
    a_71,
    int64_t{138}(int64_t{0}),
    int64_t{138}(int64_t{1}),
    int64_t{138}(int64_t{3}),
    int64_t{138}(int64_t{7}),
    int64_t{138}(int64_t{8}),
    int64_t{138}(int64_t{12}),
    int64_t{138}(int64_t{15})
  );
  const auto a_73 = xav_push_insts(
    a_72,
    int64_t{207}(int64_t{0}),
    int64_t{207}(int64_t{1}),
    int64_t{207}(int64_t{3}),
    int64_t{207}(int64_t{4}),
    int64_t{207}(int64_t{5}),
    int64_t{207}(int64_t{7}),
    int64_t{207}(int64_t{8}),
    int64_t{207}(int64_t{12}),
    int64_t{207}(int64_t{13}),
    int64_t{207}(int64_t{15})
  );
  const auto a_74 = xav_gen_sse_mem(int64_t{122}, xregs, m_bases, m_disps, a_73);
  const auto a_75 = xav_push_insts(
    a_74,
    int64_t{123}(int64_t{0}, int64_t{7}, int64_t{8}),
    int64_t{123}(int64_t{8}, int64_t{12}, int64_t{15}),
    int64_t{123}(int64_t{15}, int64_t{0}, int64_t{12})
  );
  const auto a_76 = xav_push_insts(
    a_75,
    int64_t{124}(int64_t{0}, int64_t{7}, int64_t{8}),
    int64_t{124}(int64_t{12}, int64_t{15}, int64_t{0}),
    int64_t{124}(int64_t{8}, int64_t{8}, int64_t{15})
  );
  const auto a_77 = xav_push_insts(
    a_76,
    int64_t{125}(int64_t{0}, int64_t{7}, int64_t{8}),
    int64_t{125}(int64_t{8}, int64_t{12}, int64_t{15}),
    int64_t{125}(int64_t{15}, int64_t{8}, int64_t{0}),
    int64_t{125}(int64_t{0}, int64_t{15}, int64_t{8}, int64_t{0})
  );
  const auto a_78 = xav_gen_sse_mem(int64_t{126}, xregs, m_bases, m_disps, a_77);
  const auto a_79 = xav_gen_sse_mem(int64_t{127}, xregs, m_bases, m_disps, a_78);
  const auto a_80 = xav_gen_sse_mem(int64_t{128}, xregs, m_bases, m_disps, a_79);
  const auto a_81 = xav_push_insts(
    a_80,
    int64_t{129}(int64_t{0}, int64_t{7}, int64_t{8}),
    int64_t{129}(int64_t{8}, int64_t{12}, int64_t{15}),
    int64_t{129}(int64_t{15}, int64_t{0}, int64_t{12})
  );
  const auto a_82 = xav_push_insts(
    a_81,
    int64_t{130}(int64_t{0}, int64_t{7}, int64_t{8}),
    int64_t{130}(int64_t{12}, int64_t{15}, int64_t{0}),
    int64_t{130}(int64_t{8}, int64_t{8}, int64_t{15})
  );
  const auto a_83 = xav_push_insts(
    a_82,
    int64_t{131}(int64_t{0}, int64_t{7}, int64_t{8}),
    int64_t{131}(int64_t{8}, int64_t{12}, int64_t{15}),
    int64_t{131}(int64_t{15}, int64_t{8}, int64_t{0})
  );
  const auto a_84 = xav_gen_r5_ops(ccs, a_83);
  const auto a_85 = xav_push_insts(a_84, int64_t{21}(), int64_t{0}(".Lfar"));
  return al_reverse(a_85);
}

/// Build IR for xa-check-enc-sizes covering all 177 active opcodes in 0..179 (adds data pseudos 46..50).
[[nodiscard]] std::vector<AlVal> xav_build_enc_all114_ir() {
  const std::vector<AlVal> tail = std::vector<AlVal>{
    al_list(int64_t{50}),
    al_list(int64_t{46}, int64_t{123456789}),
    al_list(int64_t{47}, "_start"),
    al_list(int64_t{48}, "hello_alien"),
    al_list(int64_t{49}, int64_t{13}),
    al_list(int64_t{50}),
    al_list(int64_t{51}),
  };
  return xav_append_fast(xav_build_enc_code_ir(), tail);
}

/// Skip one horizontal whitespace run without constructing a list of individual bytes.
// local
[[nodiscard]] int64_t xav_skip_hws(std::string s, int64_t i, int64_t n) {
  if ((i < n) &&
    al_truthy([&]() -> AlVal {
      const auto b = al_at(s, i);
      return ((b == int64_t{32}) || (b == int64_t{9}));
    }())) {
    return xav_skip_hws(s, al_fx_add(i, int64_t{1}), n);
  } else {
    return i;
  }
}

/// Preserve existing single spaces and slice only at tabs or runs that actually need normalizing.
// local
[[nodiscard]] std::string xav_collapse_ws_loop(std::string s, int64_t i, int64_t n, int64_t start, XaiStrList acc) {
  if (i >= n) {
    if (al_is_null(acc)) {
      return s;
    } else {
      return al_bytes_concat(al_reverse(al_cons(al_sub(s, start, n), acc)));
    }
  } else {
    const auto b = al_at(s, i);
    if ((b == int64_t{32}) || (b == int64_t{9})) {
      const auto end = xav_skip_hws(s, al_fx_add(i, int64_t{1}), n);
      if ((b == int64_t{32}) && (end == al_fx_add(i, int64_t{1}))) {
        return xav_collapse_ws_loop(s, end, n, start, acc);
      } else {
        return xav_collapse_ws_loop(s, end, n, end, al_cons(" ", al_cons(al_sub(s, start, i), acc)));
      }
    } else {
      return xav_collapse_ws_loop(s, al_fx_add(i, int64_t{1}), n, start, acc);
    }
  }
}

/// Trim and normalize horizontal whitespace without changing instruction boundaries or operands.
[[nodiscard]] std::string xav_collapse_ws(std::string s) {
  const auto t1 = xav_trim(s);
  return xav_collapse_ws_loop(t1, int64_t{0}, al_len(t1), int64_t{0}, nullptr);
}

/// Truncate a disassembly line at the first occurrence of a delimiter byte (e.g. '#' or '<').
[[nodiscard]] std::string xav_strip_from_char(std::string s, int64_t ch_byte) {
  const auto p = al_bytes_find_byte(s, int64_t{0}, ch_byte);
  if (p < int64_t{0}) {
    return s;
  } else {
    return al_sub(s, int64_t{0}, p);
  }
}

/// Extract the resolved hex target address from an objdump '# <hex>' RIP-relative comment.
[[nodiscard]] AlVal xav_extract_comment_addr(std::string raw) {
  const auto h = al_bytes_find_byte(raw, int64_t{0}, int64_t{35});
  if (h < int64_t{0}) {
    return nullptr;
  } else {
    const auto after = xav_trim(al_sub(raw, al_fx_add(h, int64_t{1}), al_len(raw)));
    const auto sp = al_bytes_find_byte(after, int64_t{0}, int64_t{32});
    const auto tok = al_if((sp < int64_t{0}), [&]() { return after; }, [&]() { return al_sub(after, int64_t{0}, sp); });
    return xav_parse_hex(tok);
  }
}

/// Strip objdump comments, symbol tags, extra whitespace, and redundant bare 'rex ' prefixes.
[[nodiscard]] std::string xav_pre_clean_disasm(std::string raw) {
  const auto s0 = xav_strip_from_char(raw, int64_t{35});
  const auto s1 = xav_strip_from_char(s0, int64_t{60});
  const auto s2 = xav_collapse_ws(s1);
  if (al_truthy(xav_str_starts_with_p(s2, "rex "))) {
    return al_sub(s2, int64_t{4}, al_len(s2));
  } else {
    return s2;
  }
}

/// Replace [rip+...] / [rip-...] with exact resolved target index TGT#<idx> or offset OFF#<off>!
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_norm_rip_expr(std::string s, auto rip_tgt, XaiIntIntMap a2i, auto base_addr) {
  const auto p0 = al_string_find(s, "[rip+", int64_t{0});
  const auto p = al_if((p0 >= int64_t{0}), [&]() { return p0; }, [&]() { return al_string_find(s, "[rip-", int64_t{0}); });
  if (p < int64_t{0}) {
    return std::make_tuple(true, s, nullptr);
  } else {
    const auto rb = al_bytes_find_byte(s, p, int64_t{93});
    if (rb < int64_t{0}) {
      return std::make_tuple(nullptr, s, "malformed [rip...] operand");
    } else if (al_is_null(rip_tgt)) {
      return std::make_tuple(nullptr, s, al_cat("missing resolved target address for RIP-relative insn: ", s));
    } else {
      const auto rep = al_if(al_has(a2i, rip_tgt), [&]() { return al_cat("[rip->TGT#", al_str(al_get(a2i, rip_tgt)), "]"); }, [&]() { return al_cat("[rip->OFF#", al_str((rip_tgt - base_addr)), "]"); });
      return std::make_tuple(true, al_cat(al_sub(s, int64_t{0}, p), rep, al_sub(s, al_fx_add(rb, int64_t{1}), al_len(s))), nullptr);
    }
  }
}

/// Canonicalize 32-bit GPR names to 64-bit names when comparing zero-extending mov-u32 encodings.
[[nodiscard]] std::string xav_reg32_to_64(std::string r) {
  if (al_equal(r, "eax")) {
    return "rax";
  } else if (al_equal(r, "ecx")) {
    return "rcx";
  } else if (al_equal(r, "edx")) {
    return "rdx";
  } else if (al_equal(r, "ebx")) {
    return "rbx";
  } else if (al_equal(r, "esp")) {
    return "rsp";
  } else if (al_equal(r, "ebp")) {
    return "rbp";
  } else if (al_equal(r, "esi")) {
    return "rsi";
  } else if (al_equal(r, "edi")) {
    return "rdi";
  } else if (al_equal(r, "r8d")) {
    return "r8";
  } else if (al_equal(r, "r9d")) {
    return "r9";
  } else if (al_equal(r, "r10d")) {
    return "r10";
  } else if (al_equal(r, "r11d")) {
    return "r11";
  } else if (al_equal(r, "r12d")) {
    return "r12";
  } else if (al_equal(r, "r13d")) {
    return "r13";
  } else if (al_equal(r, "r14d")) {
    return "r14";
  } else if (al_equal(r, "r15d")) {
    return "r15";
  } else {
    return r;
  }
}

/// Canonicalize 8-bit GPR names to 64-bit names when comparing short test-imm7 encodings.
[[nodiscard]] std::string xav_reg8_to_64(std::string r) {
  if (al_equal(r, "al")) {
    return "rax";
  } else if (al_equal(r, "cl")) {
    return "rcx";
  } else if (al_equal(r, "dl")) {
    return "rdx";
  } else if (al_equal(r, "bl")) {
    return "rbx";
  } else if (al_equal(r, "spl")) {
    return "rsp";
  } else if (al_equal(r, "bpl")) {
    return "rbp";
  } else if (al_equal(r, "sil")) {
    return "rsi";
  } else if (al_equal(r, "dil")) {
    return "rdi";
  } else if (al_equal(r, "r8b")) {
    return "r8";
  } else if (al_equal(r, "r9b")) {
    return "r9";
  } else if (al_equal(r, "r10b")) {
    return "r10";
  } else if (al_equal(r, "r11b")) {
    return "r11";
  } else if (al_equal(r, "r12b")) {
    return "r12";
  } else if (al_equal(r, "r13b")) {
    return "r13";
  } else if (al_equal(r, "r14b")) {
    return "r14";
  } else if (al_equal(r, "r15b")) {
    return "r15";
  } else {
    return r;
  }
}

/// Return true if a disassembled mnemonic is an x86-64 direct jump, call, or conditional branch.
[[nodiscard]] bool xav_is_branch_mnem_p(std::string m) {
  return (al_equal(m, "jmp") ||
    al_equal(m, "call") ||
    al_equal(m, "je") ||
    al_equal(m, "jne") ||
    al_equal(m, "jl") ||
    al_equal(m, "jle") ||
    al_equal(m, "jg") ||
    al_equal(m, "jge") ||
    al_equal(m, "jb") ||
    al_equal(m, "jbe") ||
    al_equal(m, "ja") ||
    al_equal(m, "jae") ||
    al_equal(m, "jo") ||
    al_equal(m, "jno") ||
    al_equal(m, "js") ||
    al_equal(m, "jns"));
}

/// Tight NOP filter: match ONLY genuine NOP encodings (never arbitrary "data16 ..." instructions!)
[[nodiscard]] bool xav_is_nop_line_p(std::string s) {
  return (al_equal(s, "nop") ||
    al_truthy(xav_str_starts_with_p(s, "nop ")) ||
    al_truthy(xav_str_starts_with_p(s, "cs nop")) ||
    al_truthy(xav_str_starts_with_p(s, "data16 cs nop")) ||
    al_truthy(xav_str_starts_with_p(s, "data16 nop")) ||
    al_equal(s, "data16 xchg ax,ax") ||
    al_equal(s, "xchg ax,ax"));
}

/// Canonicalize one objdump Intel-syntax instruction, resolving exact branch and RIP targets to indices.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_norm_disasm_insn(std::string raw, XaiIntIntMap a2i, auto base_addr) {
  const auto rip_tgt = xav_extract_comment_addr(raw);
  const auto s3 = xav_pre_clean_disasm(raw);
  const auto s4 = al_if(al_truthy(xav_str_starts_with_p(s3, "movabs ")), [&]() { return al_cat("mov ", al_sub(s3, int64_t{7}, al_len(s3))); }, [&]() { return s3; });
  const auto [ok_r, s5, err_r] = xav_norm_rip_expr(s4, rip_tgt, a2i, base_addr);
  if (al_is_null(ok_r)) {
    return std::make_tuple(nullptr, s5, err_r);
  } else {
    const auto sp = al_bytes_find_byte(s5, int64_t{0}, int64_t{32});
    if (sp < int64_t{0}) {
      return std::make_tuple(true, s5, nullptr);
    } else {
      const auto mnem = al_sub(s5, int64_t{0}, sp);
      const auto ops = al_sub(s5, al_fx_add(sp, int64_t{1}), al_len(s5));
      const auto cm = al_bytes_find_byte(ops, int64_t{0}, int64_t{44});
      if (xav_is_branch_mnem_p(mnem) &&
        al_truthy(xav_all_hex_p(al_if(al_truthy(xav_str_starts_with_p(ops, "0x")), [&]() { return al_sub(ops, int64_t{2}, al_len(ops)); }, [&]() { return ops; })))) {
        const auto btgt = xav_parse_hex(ops);
        if ((!al_is_null(btgt)) && al_has(a2i, btgt)) {
          return std::make_tuple(true, al_cat(mnem, " TGT#", al_str(al_get(a2i, btgt))), nullptr);
        } else {
          return std::make_tuple(nullptr, s5, al_cat("branch/call target address ", ops, " does not land on an instruction boundary"));
        }
      } else if ((al_equal(mnem, "shl") ||
          al_equal(mnem, "shr") ||
          al_equal(mnem, "sar") ||
          al_equal(mnem, "ror")) &&
        al_truthy(xav_str_ends_with_p(ops, ",1"))) {
        return std::make_tuple(true, al_cat(mnem, " ", al_sub(ops, int64_t{0}, al_fx_sub(al_len(ops), int64_t{2})), ",0x1"), nullptr);
      } else if (al_equal(mnem, "mov") && (cm > int64_t{0})) {
        const auto lhs = al_sub(ops, int64_t{0}, cm);
        const auto rhs = al_sub(ops, al_fx_add(cm, int64_t{1}), al_len(ops));
        if (al_truthy(xav_str_starts_with_p(rhs, "0x")) && (al_len(rhs) <= int64_t{10})) {
          return std::make_tuple(true, al_cat("mov ", xav_reg32_to_64(lhs), ",", rhs), nullptr);
        } else {
          return std::make_tuple(true, s5, nullptr);
        }
      } else if (al_equal(mnem, "test") && (cm > int64_t{0})) {
        const auto lhs = al_sub(ops, int64_t{0}, cm);
        const auto rhs = al_sub(ops, al_fx_add(cm, int64_t{1}), al_len(ops));
        if (al_truthy(xav_str_starts_with_p(rhs, "0x"))) {
          const auto v = xav_parse_hex(rhs);
          if ((!al_is_null(v)) && (v >= int64_t{0}) && (v <= int64_t{127})) {
            return std::make_tuple(true, al_cat("test ", xav_reg8_to_64(lhs), ",", rhs), nullptr);
          } else {
            return std::make_tuple(true, s5, nullptr);
          }
        } else {
          return std::make_tuple(true, s5, nullptr);
        }
      } else {
        return std::make_tuple(true, s5, nullptr);
      }
    }
  }
}

/// Pass 1: collect (addr . body) for non-NOP insns, build addr->next-real-idx map, reject "(bad)"!
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> xav_parse_objdump_p1(XaiStrList lines, int64_t cur_idx, auto base_addr, XaiIntIntMap a2i, std::vector<std::pair<int64_t, std::string>> acc) {
  if (al_is_null(lines)) {
    return std::make_tuple(true, al_reverse(acc), a2i, base_addr, nullptr);
  } else {
    const auto ln = al_head(lines);
    const auto tab = al_bytes_find_byte(ln, int64_t{0}, int64_t{9});
    if (tab < int64_t{0}) {
      return xav_parse_objdump_p1(al_tail(lines), cur_idx, base_addr, a2i, acc);
    } else {
      const auto pfx = xav_trim(al_sub(ln, int64_t{0}, tab));
      const auto plen = al_len(pfx);
      if ((plen == int64_t{0}) || (!(al_at(pfx, al_fx_sub(plen, int64_t{1})) == int64_t{58}))) {
        return xav_parse_objdump_p1(al_tail(lines), cur_idx, base_addr, a2i, acc);
      } else {
        const auto addr = xav_parse_hex(al_sub(pfx, int64_t{0}, al_fx_sub(plen, int64_t{1})));
        const auto body = xav_trim(al_sub(ln, al_fx_add(tab, int64_t{1}), al_len(ln)));
        if (al_is_null(addr) || (al_len(body) == int64_t{0})) {
          return xav_parse_objdump_p1(al_tail(lines), cur_idx, base_addr, a2i, acc);
        } else if (al_truthy(xav_str_contains_p(body, "(bad)"))) {
          return std::make_tuple(nullptr, nullptr, a2i, base_addr, al_cat("illegal/bad x86-64 encoding at ", pfx, " ", body));
        } else {
          const auto base2 = al_if(al_is_null(base_addr), [&]() { return addr; }, [&]() { return base_addr; });
          const auto a2i2 = al_put(a2i, addr, cur_idx);
          const auto clean = xav_pre_clean_disasm(body);
          if (xav_is_nop_line_p(clean)) {
            return xav_parse_objdump_p1(al_tail(lines), cur_idx, base2, a2i2, acc);
          } else {
            return xav_parse_objdump_p1(
              al_tail(lines),
              al_fx_add(cur_idx, int64_t{1}),
              base2,
              a2i2,
              al_cons(al_cons(addr, body), acc)
            );
          }
        }
      }
    }
  }
}

/// Pass 2: normalize every instruction resolving exact branch & RIP target indices!
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_parse_objdump_p2(std::vector<std::pair<int64_t, std::string>> raw_list, XaiIntIntMap a2i, auto base_addr, XaiStrList acc) {
  if (al_list_empty(raw_list)) {
    return std::make_tuple(true, al_reverse(acc), nullptr);
  } else {
    const auto body = al_tail(al_head(raw_list));
    const auto [ok, norm, err] = xav_norm_disasm_insn(body, a2i, base_addr);
    if (al_is_null(ok)) {
      return std::make_tuple(nullptr, nullptr, err);
    } else {
      return xav_parse_objdump_p2(al_tail(raw_list), a2i, base_addr, al_cons(norm, acc));
    }
  }
}

/// Parse objdump output into normalized instruction list with exact branch/RIP target verification!
/// Returns (values ok-p norm-insts err-msg)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_parse_objdump(XaiStrList lines) {
  const auto [ok1, raw_list, a2i, base_addr, err1] = xav_parse_objdump_p1(lines, int64_t{0}, nullptr, AlMap{}, {});
  if (al_is_null(ok1)) {
    return std::make_tuple(nullptr, nullptr, err1);
  } else {
    return xav_parse_objdump_p2(raw_list, a2i, base_addr, nullptr);
  }
}

/// Compare normalized direct-ELF64 and GNU-as disassembly streams 1-to-1 and report the first divergence.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_cmp_disasm_loop(XaiStrList xs, XaiStrList ys, int64_t idx) {
  if (al_is_null(xs) && al_is_null(ys)) {
    return std::make_tuple(true, idx, nullptr);
  } else if (al_is_null(xs) || al_is_null(ys)) {
    return std::make_tuple(nullptr, idx, al_cat("instruction count mismatch at #", al_str(idx), " (ELF=", al_if(al_is_null(xs), [&]() { return "<EOF>"; }, [&]() { return al_head(xs); }), ", GAS=", al_if(al_is_null(ys), [&]() { return "<EOF>"; }, [&]() { return al_head(ys); }), ")"));
  } else if (!(al_equal(al_head(xs), al_head(ys)))) {
    return std::make_tuple(nullptr, idx, al_cat("disassembly mismatch at #", al_str(idx), ": ELF='", al_head(xs), "' vs GAS='", al_head(ys), "'"));
  } else {
    return xav_cmp_disasm_loop(al_tail(xs), al_tail(ys), al_fx_add(idx, int64_t{1}));
  }
}

/// Disassemble an ELF64 binary (handles sectionless Alien ELF64 via PT_LOAD[0] p_filesz!)
// effects: (!fs-ro !exec)
[[nodiscard]] AlVal xav_disasm_elf(std::string objdump, std::string elf_path) {
  return xav_bind_ok(
    xav_fail3,
    (ok1(out1)(xav_run_cmd(
      al_list(objdump, "-d", "-M", "intel", "--no-show-raw-insn", elf_path),
      "objdump ELF"
    ), out1))((pok1(ins1, err1))(xav_parse_objdump(xav_split_lines(out1)))),
    [&]() -> AlVal {
      if (!al_is_null(ins1)) {
        return al_values(true, ins1, nullptr);
      } else {
        const auto raw = al_read_file(elf_path);
        const auto rlen = al_len(raw);
        if (rlen < int64_t{192}) {
          return al_values(nullptr, nullptr, "ELF binary smaller than 192 bytes");
        } else {
          const auto entry = bytes_u64_at(raw, int64_t{24});
          const auto code_off = (entry - int64_t{4194304});
          const auto code_end = bytes_u64_at(raw, int64_t{96});
          if ((code_off < int64_t{176}) ||
            (!((code_off & int64_t{31}) == int64_t{0})) ||
            (code_end < code_off) ||
            (code_end > rlen)) {
            return al_values(nullptr, nullptr, al_cat("invalid ELF entry/PT_LOAD[0] code-off=", al_str(code_off), " filesz=", al_str(code_end)));
          } else {
            return xav_bind_ok(
              xav_fail3,
              (ok2(out2)(xav_run_cmd(
                al_list(
                  objdump,
                  "-D",
                  "-b",
                  "binary",
                  "-m",
                  "i386:x86-64",
                  "-M",
                  "intel",
                  "--no-show-raw-insn",
                  al_cat("--start-address=", al_str(code_off)),
                  al_cat("--stop-address=", al_str(code_end)),
                  elf_path
                ),
                "objdump binary ELF"
              ), out2))(),
              xav_parse_objdump(xav_split_lines(out2))
            );
          }
        }
      }
    }()
  );
}

/// Full Part B encoder cross-checker
/// Returns (values ok-p summary-msg)
/// Fallback encoder gate returning (values ok msg skip-line) without stdout I/O so workers never interleave output.
// effects: (!fs !exec)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_run_check_sizes_only_quiet(std::string comp, std::string td) {
  const auto p_all = xav_path_join(td, "enc_all114.ir");
  const auto skip_msg = "[SKIP] encoder ELF64-vs-objdump (and GAS) cross-check: objdump not found";
  (void)(al_write_file(p_all, xav_fmt_ir_loop(xav_build_enc_all114_ir(), nullptr)));
  const auto [ok_sz, out_sz] = xav_run_cmd(
    al_list(comp, "--call", "xa-check-enc-sizes", "--aln-file-arg", p_all),
    "xa-check-enc-sizes"
  );
  if (al_is_null(ok_sz)) {
    return std::make_tuple(nullptr, out_sz, skip_msg);
  } else {
    const auto s_sz = xav_trim(out_sz);
    if (!(al_truthy(xav_str_contains_p(s_sz, "OK:")))) {
      return std::make_tuple(nullptr, al_cat("xa-check-enc-sizes did not report OK:<N>: ", s_sz), skip_msg);
    } else {
      return std::make_tuple(true, al_cat("sizes=", s_sz, " elf_vs_gas=SKIPPED(objdump not found)"), skip_msg);
    }
  }
}

/// Compare exact bytes at a fixed ELF offset without depending on a host disassembler.
// local
[[nodiscard]] bool xav_enc_hex_at_p(std::string raw, int64_t off, std::string hex, int64_t i) {
  return ((i == al_len(hex)) ||
    al_truthy([&]() -> AlVal {
      const auto want = al_fx_add(al_shl(xav_hex_val(al_at(hex, i)), int64_t{4}), xav_hex_val(al_at(hex, al_fx_add(i, int64_t{1}))));
      return ((al_at(raw, off) == want) &&
        xav_enc_hex_at_p(raw, al_fx_add(off, int64_t{1}), hex, al_fx_add(i, int64_t{2})));
    }()));
}

/// Pin the compact encodings, including the rel8 cutoffs and the label that blocks TC-store reuse.
// local
// effects: (!fs !exec)
[[nodiscard]] std::tuple<bool, std::string> xav_check_compact_encoding(std::string comp, std::string td) {
  const auto path = xav_path_join(td, "enc_compact.elf");
  const auto args = al_cat("(((0 \"_start\") (10 0 127) (10 0 128) (34 13 1) (163 0 0) (150 224 0) (0 42) (150 224 0) ", "(7 1) (49 127) (0 1) (5 \"e\" 2) (49 128) (0 2) (49 126) (7 2) ", "(0 3) (49 127) (5 \"ne\" 3) (21)) ((46 1)) 0)");
  const auto [ok, msg] = xav_run_cmd(
    al_list(comp, "--call", "xa-emit-elf-packed", "--args", args, "--out-elf", path),
    "compact x86 encoder fixture"
  );
  if (al_is_null(ok)) {
    return std::make_tuple(false, msg);
  } else {
    const auto raw = al_read_file(path);
    if ((al_len(raw) >= int64_t{754}) &&
      (bytes_u64_at(raw, int64_t{24}) == int64_t{4194496}) &&
      (bytes_u64_at(raw, int64_t{96}) == int64_t{754}) &&
      xav_enc_hex_at_p(raw, int64_t{176}, "00000000000000000000000000000000", int64_t{0}) &&
      xav_enc_hex_at_p(
        raw,
        int64_t{192},
        al_cat("4883f87f483d8000000049d1e531c0", "6548890425e0000000", "6548c70425e000000000000000eb7f"),
        int64_t{0}
      ) &&
      xav_enc_hex_at_p(raw, int64_t{358}, "0f8480000000", int64_t{0}) &&
      xav_enc_hex_at_p(raw, int64_t{618}, "eb80", int64_t{0}) &&
      xav_enc_hex_at_p(raw, int64_t{747}, "0f857bffffffc3", int64_t{0})) {
      return std::make_tuple(true, "compact_bytes=OK");
    } else {
      return std::make_tuple(false, "compact x86 encoding fixture: text bytes or rel8 cutoffs differ");
    }
  }
}

/// Part B encoder cross-checker returning (values ok msg skip-line) for race-free worker execution.
// local
// effects: (!fs !exec !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_run_check_enc_vs_gas_quiet(std::string comp, std::string td) {
  const auto objdump = xav_resolve_tool("objdump");
  const auto gas = xav_resolve_tool("as");
  if (al_is_null(objdump)) {
    return xav_run_check_sizes_only_quiet(comp, td);
  } else {
    const auto ir114 = xav_build_enc_all114_ir();
    const auto ircode = xav_build_enc_code_ir();
    const auto p_all = xav_path_join(td, "enc_all114.ir");
    const auto p_code = xav_path_join(td, "enc_code.ir");
    const auto p_elf = xav_path_join(td, "enc_direct.elf");
    const auto p_gas = xav_path_join(td, "enc_gas.s");
    const auto p_obj = xav_path_join(td, "enc_gas.o");
    (void)(al_write_file(p_all, xav_fmt_ir_loop(ir114, nullptr)));
    (void)(al_write_file(p_code, xav_fmt_ir_loop(ircode, nullptr)));
    const auto [ok_sz, out_sz] = xav_run_cmd(
      al_list(comp, "--call", "xa-check-enc-sizes", "--aln-file-arg", p_all),
      "xa-check-enc-sizes"
    );
    if (al_is_null(ok_sz)) {
      return std::make_tuple(nullptr, out_sz, nullptr);
    } else {
      const auto s_sz = xav_trim(out_sz);
      if (!(al_truthy(xav_str_contains_p(s_sz, "OK:")))) {
        return std::make_tuple(nullptr, al_cat("xa-check-enc-sizes did not report OK:<N>: ", s_sz), nullptr);
      } else {
        const auto [ok_elf, out_elf] = xav_run_cmd(
          al_list(
            comp,
            "--call",
            "xa-assemble-raw-ir-elf",
            "--aln-file-arg",
            p_code,
            "--out-elf",
            p_elf
          ),
          "xa-assemble-raw-ir-elf"
        );
        if (al_is_null(ok_elf)) {
          return std::make_tuple(nullptr, out_elf, nullptr);
        } else {
          const auto [ok_de, elf_ins, err_de] = xav_disasm_elf(objdump, p_elf);
          if (al_is_null(ok_de)) {
            return std::make_tuple(nullptr, err_de, nullptr);
          } else {
            const auto n_elf = xav_list_len(elf_ins);
            if (n_elf == int64_t{0}) {
              return std::make_tuple(nullptr, "ELF disassembly produced 0 instructions", nullptr);
            } else if (al_is_null(gas)) {
              return std::make_tuple(true, al_cat("sizes=", s_sz, " elf_insns=", al_str(n_elf), " elf_vs_gas=SKIPPED(as not found)"), "[SKIP] encoder ELF64-vs-GAS cross-check: as not found");
            } else {
              const auto [ok_g, out_g] = xav_run_cmd(
                al_list(
                  comp,
                  "--call",
                  "xa-emit-raw-ir-gas-to",
                  "--aln-file-arg",
                  p_code,
                  "--arg",
                  p_gas
                ),
                "xa-emit-raw-ir-gas-to"
              );
              if (al_is_null(ok_g)) {
                return std::make_tuple(nullptr, out_g, nullptr);
              } else {
                const auto [ok_as, out_as] = xav_run_cmd(al_list(gas, "--64", p_gas, "-o", p_obj), "gnu-as");
                if (al_is_null(ok_as)) {
                  return std::make_tuple(nullptr, out_as, nullptr);
                } else {
                  const auto [ok_dg, out_dg] = xav_run_cmd(
                    al_list(objdump, "-d", "-M", "intel", "--no-show-raw-insn", p_obj),
                    "objdump GAS .o"
                  );
                  if (al_is_null(ok_dg)) {
                    return std::make_tuple(nullptr, out_dg, nullptr);
                  } else {
                    const auto [pok_g, gas_ins, err_g] = xav_parse_objdump(xav_split_lines(out_dg));
                    if (al_is_null(pok_g)) {
                      return std::make_tuple(nullptr, err_g, nullptr);
                    } else {
                      const auto [ok_cmp, cnt, cerr] = xav_cmp_disasm_loop(elf_ins, gas_ins, int64_t{0});
                      if (al_is_null(ok_cmp)) {
                        return std::make_tuple(nullptr, cerr, nullptr);
                      } else {
                        return std::make_tuple(true, al_cat("sizes=", s_sz, " elf_vs_gas=", al_str(cnt), "/", al_str(cnt), " exact_match=100%"), nullptr);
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
}

/// Pin every W13-D opcode against independently assembled bytes, including reversed F16C narrow ModRM operands.
// local
// effects: (!fs !exec)
[[nodiscard]] std::tuple<bool, std::string> xav_check_fpx_encoding(std::string comp, std::string td) {
  const auto path = xav_path_join(td, "enc_fpx.elf");
  const auto args = al_cat("(((0 \"_start\") (215 15 8 12) (216 0 15 8) (217 15 8) (218 0 15) (219 8 0) (220 15 8) ", "(221 8 15 136) (222 12 0) (223 15 8 3) (224 0 8) (225 15 8) (226 15 0 0) ", "(110 15 8 12 0) (125 0 15 8 0) (21)) ((46 1)) 0)");
  const auto hex = al_cat("c442b9bdfcc4c201bdc066450ff5f866410f60c766440f68c066410f71e708", "450fc6c78866440f6be0450fc2f80366410fdfc0c4427913f8c4c3791dc700c442b9b8fcc4c201b8c0c3");
  const auto [ok, msg] = xav_run_cmd(
    al_list(comp, "--call", "xa-emit-elf-packed", "--args", args, "--out-elf", path),
    "numeric SIMD x86 encoder fixture"
  );
  if (al_is_null(ok)) {
    return std::make_tuple(false, msg);
  } else {
    const auto raw = al_read_file(path);
    if ((al_len(raw) >= int64_t{255}) && xav_enc_hex_at_p(raw, int64_t{192}, hex, int64_t{0})) {
      return std::make_tuple(true, "fpx_bytes=OK");
    } else {
      return std::make_tuple(false, "numeric SIMD x86 fixture: text bytes differ");
    }
  }
}

/// Pin every 256-bit AVX/AVX2 integer/compare/movemask & VEX.128 vmovq opcode 249..260, 268..272 against exact VEX bytes.
// local
// effects: (!fs !exec)
[[nodiscard]] std::tuple<bool, std::string> xav_check_avx2_int_encoding(std::string comp, std::string td) {
  const auto path = xav_path_join(td, "enc_avx2_int.elf");
  const auto args = al_cat("(((0 \"_start\") (249 15 8 12) (250 0 15 8) (251 8 15 0) (252 15 0 8) ", "(253 15 8 30) (254 0 15 32) (255 8 15 177) (256 15 8) ", "(257 15 8 7 1) (258 8 15 1) (259 15 8) (260 8 15) ", "(268 15 8 12) (269 0 15 8) (270 10 4 10 1) (271 13 10) (272 13 10) (21)) ((46 1)) 0)");
  const auto hex = al_cat("c4413dfbfcc4c105dbc0c46105f4c0c4417d6cf8c4c10573d01ec4c17d73f720", "c4417d70c7b1c4427d59f8c4633d38ff01c4437d39f801c441f96ef8c441f97ef8", "c4413d64fcc4c10566c0c4415dc2d201c4417c50eac4417d50eac3");
  const auto [ok, msg] = xav_run_cmd(
    al_list(comp, "--call", "xa-emit-elf-packed", "--args", args, "--out-elf", path),
    "AVX2 integer x86 encoder fixture"
  );
  if (al_is_null(ok)) {
    return std::make_tuple(false, msg);
  } else {
    const auto raw = al_read_file(path);
    if ((al_len(raw) >= int64_t{284}) && xav_enc_hex_at_p(raw, int64_t{192}, hex, int64_t{0})) {
      return std::make_tuple(true, "avx2_int_bytes=OK");
    } else {
      return std::make_tuple(false, "AVX2 integer x86 fixture: text bytes differ");
    }
  }
}

/// Check exact bytes and code size before disassembly comparison, even on hosts without assembler tools.
// effects: (!fs !exec !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_run_check_encoder_quiet(std::string comp, std::string td) {
  const auto [ok, msg] = xav_check_compact_encoding(comp, td);
  if (al_is_null(ok)) {
    return std::make_tuple(nullptr, msg, nullptr);
  } else {
    const auto [ok_f, fpx_msg] = xav_check_fpx_encoding(comp, td);
    if (al_is_null(ok_f)) {
      return std::make_tuple(nullptr, fpx_msg, nullptr);
    } else {
      const auto [ok_a, avx_msg] = xav_check_avx2_int_encoding(comp, td);
      if (al_is_null(ok_a)) {
        return std::make_tuple(nullptr, avx_msg, nullptr);
      } else {
        const auto [ok_g, gas_msg, skip_msg] = xav_run_check_enc_vs_gas_quiet(comp, td);
        if (al_truthy(ok_g)) {
          return std::make_tuple(true, al_cat(msg, " ", fpx_msg, " ", avx_msg, " ", gas_msg), skip_msg);
        } else {
          return std::make_tuple(nullptr, gas_msg, skip_msg);
        }
      }
    }
  }
}

/// Part B driver: verify opcode size predictions, direct ELF64 disassembly, and 1-to-1 ELF64 vs GNU-as parity.
// effects: (!io !fs !exec !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xav_run_check_encoder(std::string comp, std::string td) {
  const auto [ok, msg, skip_msg] = xav_run_check_encoder_quiet(comp, td);
  if (!al_is_null(skip_msg)) {
    (void)(al_print(skip_msg));
  }
  return std::make_tuple(ok, msg);
}

/// Print a list of buffered diagnostic lines in canonical order.
// effects: !io
[[nodiscard]] AlVal xav_print_lines(XaiStrList lines) {
  if (al_is_null(lines)) {
    return nullptr;
  } else {
    (void)(al_print(al_head(lines)));
    return xav_print_lines(al_tail(lines));
  }
}

/// Write the N-22 AIR multi-value `(return-val (values ...))` regression source file into `td` and return its path.
// effects: !fs
[[nodiscard]] std::string xav_write_n22_reg(std::string td) {
  const auto lp = al_cat(td, "/reg_n22.aln");
  [[maybe_unused]] const auto _w = al_write_file(lp, al_cat("(def throw2 () (return-val (values 10 20)))\n", "(def throw3 () (return-val (values 10 20 30)))\n", "(def throw8 () (return-val (values 1 2 3 4 5 6 7 8)))\n", "(def throw-loop ((i i64) (n i64))\n", "  (if (>= i n)\n", "    (return-val (values i (+ i 1) (+ i 2)))\n", "    (if (= i 3)\n", "      (return-val (values 100 200))\n", "      (throw-loop (+ i 1) n))))\n", "(def throw-arena ((x i64))\n", "  (with-arena\n", "    (let ((xs (list x (+ x 1))))\n", "      (return-val (values (car xs) (car (cdr xs)))))))\n", "(def main ()\n", "  (list\n", "    (mv-let (a b) (catch-return (throw2)) (list a b))\n", "    (mv-let (a b c) (catch-return (throw3)) (list a b c))\n", "    (mv-let (a b c d e f g h) (catch-return (throw8)) (list a b c d e f g h))\n", "    (mv-let (a b) (catch-return (throw-loop 0 5)) (list a b))\n", "    (mv-let (a b c) (catch-return (throw-loop 4 6)) (list a b c))\n", "    (mv-let (a b) (catch-return (throw-arena 41)) (list a b))))\n"));
  return lp;
}

/// Write the Opus-3 R3 AIR MIR false-positive regression source into `td` and return its path: two case jump tables in
/// one loop whose edge-copy trampolines see different register state (one table also has an `xjtd_` default and the
/// outer join has no direct arm), and fixnum lengths scaled by non-multiple-of-8 immediates live across allocations.
/// Each was reported as an R1 violation before per-table .data jump-table targets, referenced-only `xjta_b_` aliases,
/// and immediate-multiplier imul kinds.
// effects: !fs
[[nodiscard]] std::string xav_write_r3_reg(std::string td) {
  const auto lp = al_cat(td, "/reg_r3.aln");
  [[maybe_unused]] const auto _w = al_write_file(lp, al_cat("(def lp0 (i acc a b)\n", "  (if (<= i 0) acc\n", "    (lp0 (- i 1) (case acc ((2 7) i) (1 (len (list 0 (case b (2 b) (10 a) (5 a) (11 b) (8 a) (6 a) (else b)))))\n", "                   (10 i) (else 0)) a b)))\n", "(def g (y) (cons y y))\n", "(def scaled (x y) (let ((n (* (len x) 3))) (list n (g y))))\n", "(def scaled-neg (x y) (let ((n (* (len x) -7))) (vec n (g y) (g n))))\n", "(def main () (list (lp0 5 1 2 3) (lp0 7 1 6 8) (scaled \"abc\" 2) (scaled-neg (list 1 2) 3)))\n"));
  return lp;
}

/// Write the tail-call regression source into `td` and return its path: adjacent mutually recursive typed functions,
/// an AIR tail call that the x64 backend folds into a conditional tail jcc to another function's entry, MV values
/// returned through rt_b_funcall inside with-arena (re-tagged only by the gs:[224]/gs:[216] cmovle clamp), and a
/// first-class `xa-try` builtin closure reference (`h.clo.new (sym xa-try)`).
// effects: !fs
[[nodiscard]] std::string xav_write_tailfall_reg(std::string td) {
  const auto lp = al_cat(td, "/reg_tailfall.aln");
  [[maybe_unused]] const auto _w = al_write_file(lp, al_cat("(def tf-even ((n i64)) -> i64 (if (fx= n 0) 1 (tf-odd (fx- n 1))))\n", "(def tf-odd ((n i64)) -> i64 (if (fx= n 0) 0 (tf-even (fx- n 1))))\n", "(def tf-ping ((n i64)) -> i64 (if (= n 0) 0 (tf-pong (- n 1))))\n", "(def tf-pong ((n i64)) -> i64 (tf-ping n))\n", "(def tf-arena (x) (with-arena (funcall (lambda (y) (values (list y) (list y y))) x)))\n", "(def tf-try-clo () (!try !dyn) (let ((f xa-try)) (funcall f (lambda () 42))))\n", "(def main () (!try !dyn) (list (tf-even 10) (tf-odd 7) (tf-ping 5) (mv-let (a b) (tf-arena 3) (list a b)) (tf-try-clo)))\n"));
  return lp;
}

