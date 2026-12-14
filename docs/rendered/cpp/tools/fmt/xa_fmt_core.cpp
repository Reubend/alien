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
template <typename T> inline bool al_is_str(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (std::is_same_v<D, std::string> || std::is_same_v<D, const char*> || std::is_same_v<D, std::string_view>) { (void)x; return true; }
  else if constexpr (requires { x.is_str(); }) return x.is_str();
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_str(*x);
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
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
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
inline int64_t al_bytes_skip_ws(const std::string& s, int64_t i) {
  while (i >= 0 && static_cast<std::size_t>(i) < s.size()) {
    const unsigned char c = static_cast<unsigned char>(s[static_cast<std::size_t>(i)]);
    if (c == 32 || c == 9 || c == 10 || c == 13) ++i; else break;
  }
  return i;
}

/// Shared type aliases for common formatter containers and pure higher-order callbacks.
using XafStrList = std::vector<std::string>;

using XafStrSet = std::unordered_map<std::string, bool>;

using XafStrMap = std::unordered_map<std::string, std::string>;

using XafParseRes = std::pair<bool, AlVal>;

template <typename A = AlVal>
using XafPred = std::function<bool(A)>;

template <typename A = AlVal>
using XafCmp = std::function<bool(A, A)>;

[[nodiscard]] int64_t xaf_find_last_nl(std::string s, int64_t i);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_skip_lit_loop_q(std::string src, int64_t i, int64_t n, int64_t term, int64_t ls, int64_t q0);
[[nodiscard]] AlVal xaf_is_core_fn_p(auto hn);
[[nodiscard]] AlVal xaf_node_struct_eq(auto a, auto b);
[[nodiscard]] bool xaf_t18c_bor_param_p(auto pn);

/// Rebuild CST item replacing its node while preserving lead-triv & eol-cmt (single-eval).
// macro
[[nodiscard]] AlVal xaf_item_with_node(auto it, auto nd) {
  return al_quasiquote(sexp(
    al_sym("let"),
    sexp(sexp(al_sym("it#"), al_unquote(it))),
    sexp(
      al_sym("xaf-mk-item"),
      sexp(al_sym("xaf-item-triv"), al_sym("it#")),
      al_unquote(nd),
      sexp(al_sym("xaf-item-eol"), al_sym("it#"))
    )
  ));
}

/// Return (values t (xaf-mk-list-node items trail)) if chg, else (values nil orig).
// macro
[[nodiscard]] AlVal xaf_ret_list_if(auto chg, auto items, auto trail, auto orig) {
  return al_quasiquote(sexp(
    al_sym("if"),
    al_unquote(chg),
    sexp(
      al_sym("values"),
      sexp(al_sym("not"), nullptr),
      sexp(al_sym("xaf-mk-list-node"), al_unquote(items), al_unquote(trail))
    ),
    sexp(al_sym("values"), nullptr, al_unquote(orig))
  ));
}

/// Eager self-test runner (runs every form without short-circuiting) + unchanged helper.
// macro
[[nodiscard]] AlVal xaf_all_pass(const std::vector<AlVal>& forms) {
  if (al_list_empty(forms)) {
    return al_quasiquote(sexp(al_sym("not"), nullptr));
  } else if (al_list_empty(al_tail(forms))) {
    return al_head(forms);
  } else {
    return al_quasiquote(sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("ok#"), al_unquote(al_head(forms))),
        sexp(al_sym("rest#"), sexp(al_sym("xaf-all-pass"), al_unquote_splice(al_tail(forms))))
      ),
      sexp(al_sym("and"), al_sym("ok#"), al_sym("rest#"))
    ));
  }
}

/// Self-test helper asserting that formatting leaves a source snippet byte-identical.
// macro
[[nodiscard]] AlVal xaf_st_unchanged(auto name, auto src, auto flags) {
  return al_quasiquote(sexp(
    al_sym("let"),
    sexp(sexp(al_sym("s#"), al_unquote(src))),
    sexp(
      al_sym("xaf-st-case"),
      al_unquote(name),
      al_sym("s#"),
      al_sym("s#"),
      al_unquote(flags)
    )
  ));
}

/// Classify ASCII whitespace bytes (space, tab, LF, CR) for tokenization.
[[nodiscard]] bool xaf_ws_p(int64_t cc) {
  return ((cc == int64_t{32}) || (cc == int64_t{9}) || (cc == int64_t{10}) || (cc == int64_t{13}));
}

/// Identify delimiter bytes that terminate plain atoms in the Alien reader grammar.
[[nodiscard]] bool xaf_delim_p(int64_t cc) {
  return (xaf_ws_p(cc) ||
    (cc == int64_t{40}) ||
    (cc == int64_t{41}) ||
    (cc == int64_t{59}) ||
    (cc == int64_t{34}) ||
    (cc == int64_t{39}) ||
    (cc == int64_t{44}) ||
    (cc == int64_t{96}));
}

/// Tail-recursive accumulator measuring list length without stack growth.
template <typename A = AlVal>
[[nodiscard]] int64_t xaf_list_len_loop(std::vector<A> xs, int64_t n) {
  if (al_list_empty(xs)) {
    return n;
  } else {
    return xaf_list_len_loop(al_tail(xs), al_fx_add(n, int64_t{1}));
  }
}

/// Compute proper list length for AST/CST arity and bounds checks.
template <typename A = AlVal>
[[nodiscard]] int64_t xaf_list_len(std::vector<A> xs) {
  return xaf_list_len_loop(xs, int64_t{0});
}

/// Prepend reversed elements onto a tail list in linear time.
template <typename A = AlVal>
[[nodiscard]] std::vector<A> xaf_rev_append(std::vector<A> rxs, std::vector<A> tail) {
  if (al_list_empty(rxs)) {
    return tail;
  } else {
    return xaf_rev_append(al_tail(rxs), al_cons(al_head(rxs), tail));
  }
}

/// Non-destructively concatenate two lists for trivia and AST item splicing.
template <typename A = AlVal>
[[nodiscard]] std::vector<A> xaf_append(std::vector<A> xs, std::vector<A> ys) {
  return xaf_rev_append(al_reverse(xs), ys);
}

/// Check whether a pure predicate holds for at least one element of a list.
template <typename A = AlVal>
[[nodiscard]] bool xaf_any_p(std::vector<A> xs, XafPred<A> pred) {
  if (al_list_empty(xs)) {
    return false;
  } else if (al_truthy(pred(al_head(xs)))) {
    return true;
  } else {
    return xaf_any_p(al_tail(xs), pred);
  }
}

/// Check whether a pure predicate holds for every element of a list.
template <typename A = AlVal>
[[nodiscard]] bool xaf_all_p(std::vector<A> xs, XafPred<A> pred) {
  if (al_list_empty(xs)) {
    return true;
  } else if (al_truthy(pred(al_head(xs)))) {
    return xaf_all_p(al_tail(xs), pred);
  } else {
    return false;
  }
}

/// Build an indentation string using 16-, 4-, and 1-space chunks to cut allocations.
[[nodiscard]] std::string xaf_spaces_loop(int64_t n, XafStrList acc) {
  if (n <= int64_t{0}) {
    return al_bytes_concat(acc);
  } else if (n >= int64_t{16}) {
    return xaf_spaces_loop(al_fx_sub(n, int64_t{16}), al_cons("                ", acc));
  } else if (n >= int64_t{4}) {
    return xaf_spaces_loop(al_fx_sub(n, int64_t{4}), al_cons("    ", acc));
  } else {
    return xaf_spaces_loop(al_fx_sub(n, int64_t{1}), al_cons(" ", acc));
  }
}

/// Produce an indentation prefix of ASCII spaces for emitted lines.
[[nodiscard]] std::string xaf_spaces(int64_t n) {
  if (n <= int64_t{0}) {
    return "";
  } else {
    return xaf_spaces_loop(n, {});
  }
}

/// Scan backward from a byte offset to the preceding newline to find its column.
[[nodiscard]] int64_t xaf_line_col_loop(std::string src, int64_t pos, int64_t i) {
  if (i < int64_t{0}) {
    return pos;
  } else if (al_at(src, i) == int64_t{10}) {
    return al_fx_sub(pos, al_fx_add(i, int64_t{1}));
  } else {
    return xaf_line_col_loop(src, pos, al_fx_sub(i, int64_t{1}));
  }
}

/// Compute the 0-based source column of a token for span-preserving reindentation.
[[nodiscard]] int64_t xaf_line_col(std::string src, int64_t pos) {
  return xaf_line_col_loop(src, pos, al_fx_sub(pos, int64_t{1}));
}

/// Check whether a rendered fragment spans multiple lines to decide inline vs. block layout.
[[nodiscard]] bool xaf_has_nl(std::string s) {
  return (al_bytes_find_byte(s, int64_t{0}, int64_t{10}) >= int64_t{0});
}

/// Strip trailing horizontal whitespace and CR bytes from the end of a comment slice.
[[nodiscard]] std::string xaf_trim_right_loop(std::string s, int64_t i) {
  if (i <= int64_t{0}) {
    return "";
  } else {
    const auto c = al_at(s, al_fx_sub(i, int64_t{1}));
    if ((c == int64_t{32}) || (c == int64_t{9}) || (c == int64_t{13})) {
      return xaf_trim_right_loop(s, al_fx_sub(i, int64_t{1}));
    } else {
      return al_sub(s, int64_t{0}, i);
    }
  }
}

/// Normalize captured comment text by removing trailing spaces, tabs, and CR.
[[nodiscard]] std::string xaf_trim_right(std::string s) {
  return xaf_trim_right_loop(s, al_len(s));
}

/// Locate the first newline byte in a string, or -1 if single-line.
[[nodiscard]] int64_t xaf_first_nl_pos(std::string s) {
  return al_bytes_find_byte(s, int64_t{0}, int64_t{10});
}

/// Scanner state shared by every raw-text scanner below; it mirrors the builtin reader's tokenizer (parse-lisp) exactly.
/// Mode: nil = at a token start (after whitespace, a delimiter or a closed literal), 1 = inside a plain atom (a `|` there is an
/// ordinary byte), 34 = inside "string", 124 = inside |symbol|. Inside a literal a backslash escapes the next byte and only the
/// matching unescaped terminator closes it (`;` `(` `"` ... are ordinary bytes there). `esc` = previous byte was an escaping
/// backslash.
/// Check whether the raw-text scanner is currently inside a string or |symbol| literal.
[[nodiscard]] AlVal xaf_lit_p(auto m) {
  return al_and(m, [&]() -> AlVal { return ((m == int64_t{34}) || (m == int64_t{124})); });
}

/// Advance the raw-text scanner mode on one non-literal, non-comment byte.
[[nodiscard]] AlVal xaf_step_mode(auto c) {
  if (c == int64_t{34}) {
    return int64_t{34};
  } else if (c == int64_t{124}) {
    return int64_t{124};
  } else if (xaf_delim_p(al_narrow<int64_t>(c))) {
    return nullptr;
  } else {
    return int64_t{1};
  }
}

/// True when s[i] starts the two-byte `,@` reader token before `end`. Like parse-lisp, the scanners consume it whole and
/// stay at a token start, so `,@|a b|` opens a |symbol| literal (a lone `@` would instead begin a plain atom).
[[nodiscard]] bool xaf_splice_at_p(std::string s, int64_t i, int64_t end) {
  return ((al_at(s, i) == int64_t{44}) &&
    (al_fx_add(i, int64_t{1}) < end) &&
    (al_at(s, al_fx_add(i, int64_t{1})) == int64_t{64}));
}

/// True when a `|` at offset `lit` in `s[i..end)` starts a `|symbol|` literal rather than sitting mid-atom.
// local
[[nodiscard]] bool xaf_bar_opens_lit_p(std::string s, int64_t i, int64_t lit, AlVal m) {
  if (lit == i) {
    return (!(al_eq(m, int64_t{1})));
  } else {
    return (xaf_delim_p(al_at(s, al_fx_sub(lit, int64_t{1}))) ||
      ((al_fx_sub(lit, int64_t{2}) >= i) &&
        (al_at(s, al_fx_sub(lit, int64_t{2})) == int64_t{44}) &&
        (al_at(s, al_fx_sub(lit, int64_t{1})) == int64_t{64})));
  }
}

/// SIMD-accelerated mode after consuming s[i,end). A `;` outside a literal skips to `\n`; mode 1 never survives `end`.
[[nodiscard]] AlVal xaf_scan_mode(auto s, auto i, auto end, auto m, auto esc) {
  if (i >= end) {
    if (al_eq(m, int64_t{1})) {
      return nullptr;
    } else {
      return m;
    }
  } else if (al_truthy(xaf_lit_p(m))) {
    const auto start = al_if(al_truthy(esc), [&]() { return al_fx_add(i, int64_t{1}); }, [&]() { return i; });
    if (start >= end) {
      return m;
    } else {
      const auto [ok, nxt, _ls] = xaf_skip_lit_loop_q(
        al_narrow<std::string>(s),
        start,
        al_narrow<int64_t>(end),
        al_narrow<int64_t>(m),
        int64_t{-1},
        int64_t{-1}
      );
      if (al_truthy(ok)) {
        return xaf_scan_mode(s, nxt, end, nullptr, nullptr);
      } else {
        return m;
      }
    }
  } else {
    const auto q = bytes_find_byte_in(s, i, end, int64_t{34});
    const auto b = bytes_find_byte_in(s, i, end, int64_t{124});
    if ((q < int64_t{0}) && (b < int64_t{0})) {
      return nullptr;
    } else {
      const auto lit = [&]() -> AlVal {
        if (q < int64_t{0}) {
          return b;
        } else if (b < int64_t{0}) {
          return q;
        } else if (q < b) {
          return q;
        } else {
          return b;
        }
      }();
      const auto sc = bytes_find_byte_in(s, i, lit, int64_t{59});
      if (sc >= int64_t{0}) {
        const auto nl = bytes_find_byte_in(s, sc, end, int64_t{10});
        if (nl < int64_t{0}) {
          return nullptr;
        } else {
          return xaf_scan_mode(s, al_fx_add(nl, int64_t{1}), end, nullptr, nullptr);
        }
      } else if (lit == q) {
        const auto [ok, nxt, _ls] = xaf_skip_lit_loop_q(
          al_narrow<std::string>(s),
          al_fx_add(lit, int64_t{1}),
          al_narrow<int64_t>(end),
          int64_t{34},
          int64_t{-1},
          int64_t{-1}
        );
        if (al_truthy(ok)) {
          return xaf_scan_mode(s, nxt, end, nullptr, nullptr);
        } else {
          return int64_t{34};
        }
      } else if (xaf_bar_opens_lit_p(al_narrow<std::string>(s), al_narrow<int64_t>(i), lit, m)) {
        const auto [ok, nxt, _ls] = xaf_skip_lit_loop_q(
          al_narrow<std::string>(s),
          al_fx_add(lit, int64_t{1}),
          al_narrow<int64_t>(end),
          int64_t{124},
          int64_t{-1},
          int64_t{-1}
        );
        if (al_truthy(ok)) {
          return xaf_scan_mode(s, nxt, end, nullptr, nullptr);
        } else {
          return int64_t{124};
        }
      } else {
        return xaf_scan_mode(s, al_fx_add(lit, int64_t{1}), end, int64_t{1}, nullptr);
      }
    }
  }
}

/// Does s[i,n) (one line, starting in mode m) contain a `;` comment outside any literal?
[[nodiscard]] AlVal xaf_line_has_cmt_loop(auto s, auto i, auto n, auto m, auto esc) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto c = al_at(s, i);
    if (al_truthy(xaf_lit_p(m))) {
      if (al_truthy(esc)) {
        return xaf_line_has_cmt_loop(s, al_fx_add(i, int64_t{1}), n, m, nullptr);
      } else if (c == int64_t{92}) {
        return xaf_line_has_cmt_loop(s, al_fx_add(i, int64_t{1}), n, m, true);
      } else if (c == m) {
        return xaf_line_has_cmt_loop(s, al_fx_add(i, int64_t{1}), n, nullptr, nullptr);
      } else {
        return xaf_line_has_cmt_loop(s, al_fx_add(i, int64_t{1}), n, m, nullptr);
      }
    } else if (c == int64_t{59}) {
      return true;
    } else if (xaf_splice_at_p(al_narrow<std::string>(s), al_narrow<int64_t>(i), al_narrow<int64_t>(n))) {
      return xaf_line_has_cmt_loop(s, al_fx_add(i, int64_t{2}), n, nullptr, nullptr);
    } else if (al_eq(m, int64_t{1}) && (c == int64_t{124})) {
      return xaf_line_has_cmt_loop(s, al_fx_add(i, int64_t{1}), n, int64_t{1}, nullptr);
    } else {
      return xaf_line_has_cmt_loop(s, al_fx_add(i, int64_t{1}), n, xaf_step_mode(c), nullptr);
    }
  }
}

/// Detect a live `;` comment on a rendered block's final line so closing parens break safely.
/// Checks the final line for `;` first so deeply nested forms with earlier `;` bytes stay O(1).
[[nodiscard]] AlVal xaf_has_trailing_line_cmt(auto s) {
  const auto n = al_len(s);
  if (n == int64_t{0}) {
    return nullptr;
  } else {
    const auto ls = xaf_find_last_nl(al_narrow<std::string>(s), al_fx_sub(n, int64_t{1}));
    const auto st = al_fx_add(ls, int64_t{1});
    if ((st >= n) || (al_bytes_find_byte(s, st, int64_t{59}) < int64_t{0})) {
      return nullptr;
    } else {
      const auto m0 = xaf_scan_mode(s, int64_t{0}, st, nullptr, nullptr);
      return xaf_line_has_cmt_loop(s, st, n, m0, nullptr);
    }
  }
}

/// Scan backward for the final newline byte to isolate a string's last line.
[[nodiscard]] int64_t xaf_find_last_nl(std::string s, int64_t i) {
  if (i < int64_t{0}) {
    return int64_t{-1};
  } else if (al_at(s, i) == int64_t{10}) {
    return i;
  } else {
    return xaf_find_last_nl(s, al_fx_sub(i, int64_t{1}));
  }
}

/// Construct a CST item pairing a node with its leading trivia and end-of-line comment.
// macro
[[nodiscard]] AlVal xaf_mk_item(auto triv, auto node, auto eol) {
  return al_quasiquote(sexp(
    al_sym("vec"),
    sexp(al_sym("quote"), al_sym("item")),
    al_unquote(triv),
    al_unquote(node),
    al_unquote(eol)
  ));
}

/// Access the leading comments and blank-line markers attached to a CST item.
// macro
[[nodiscard]] AlVal xaf_item_triv(auto it) {
  return al_quasiquote(sexp(al_sym("at"), al_unquote(it), int64_t{1}));
}

/// Access the underlying CST node wrapped by an item.
// macro
[[nodiscard]] AlVal xaf_item_node(auto it) {
  return al_quasiquote(sexp(al_sym("at"), al_unquote(it), int64_t{2}));
}

/// Access the trailing same-line comment string attached to a CST item.
// macro
[[nodiscard]] AlVal xaf_item_eol(auto it) {
  return al_quasiquote(sexp(al_sym("at"), al_unquote(it), int64_t{3}));
}

/// Read the structural tag ('atom, 'quote, 'list, 'vec, or 'dot) of a CST node.
// macro
[[nodiscard]] AlVal xaf_node_kind(auto nd) {
  return al_quasiquote(sexp(al_sym("at"), al_unquote(nd), int64_t{0}));
}

/// Read a CST node's original source start offset (-1 for rewritten synthetic nodes).
[[nodiscard]] int64_t xaf_node_start(std::vector<AlVal> nd) {
  if (al_eq(al_at_c<0>(nd), al_sym("dot"))) {
    return al_at_c<4>(nd);
  } else {
    return al_at_c<3>(nd);
  }
}

/// Read a CST node's original source end offset for verbatim span emission.
[[nodiscard]] int64_t xaf_node_end(std::vector<AlVal> nd) {
  if (al_eq(al_at_c<0>(nd), al_sym("dot"))) {
    return al_at_c<5>(nd);
  } else {
    return al_at_c<4>(nd);
  }
}

/// Read a CST node's original starting column to compute reindentation deltas.
[[nodiscard]] int64_t xaf_node_col(std::vector<AlVal> nd) {
  if (al_eq(al_at_c<0>(nd), al_sym("dot"))) {
    return al_at_c<6>(nd);
  } else {
    return al_at_c<5>(nd);
  }
}

/// Distinguish symbol atoms (including |...| escapes) from strings and numeric literals.
// macro
[[nodiscard]] AlVal xaf_is_sym_node(auto nd) {
  return al_quasiquote(sexp(
    al_sym("let"),
    sexp(sexp(al_sym("nd#"), al_unquote(nd))),
    sexp(
      al_sym("and"),
      sexp(
        al_sym("eq"),
        sexp(al_sym("at"), al_sym("nd#"), int64_t{0}),
        sexp(al_sym("quote"), al_sym("atom"))
      ),
      sexp(al_sym("at"), al_sym("nd#"), int64_t{6})
    )
  ));
}

/// Exactly parse-lisp's number grammar (xa-std-is-int-str / xa-std-fl-lit-p): an integer is -?DIGITS; an f64 literal is
/// [+-]?DIGITS(.DIGITS)?([eE][+-]?DIGITS)? with a fraction or an exponent and nothing left over. Everything else (`+5`, `1.`,
/// `.5`, `1e`, `1abc`, `0x1f`, `-`) is a symbol.
/// Scan past a contiguous ASCII digit run for reader-exact number classification.
[[nodiscard]] int64_t xaf_digits_end(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return i;
  } else {
    const auto c = al_at(s, i);
    if ((c >= int64_t{48}) && (c <= int64_t{57})) {
      return xaf_digits_end(s, al_fx_add(i, int64_t{1}), n);
    } else {
      return i;
    }
  }
}

/// Validate and advance past an optional float exponent (`e`/`E` with sign and digits).
[[nodiscard]] int64_t xaf_exp_end(std::string s, int64_t i, int64_t n) {
  if ((i < n) &&
    al_truthy([&]() -> AlVal {
      const auto c = al_at(s, i);
      return ((c == int64_t{101}) || (c == int64_t{69}));
    }())) {
    const auto j = [&]() -> AlVal {
      if ((al_fx_add(i, int64_t{1}) < n) &&
        al_truthy([&]() -> AlVal {
          const auto c1 = al_at(s, al_fx_add(i, int64_t{1}));
          return ((c1 == int64_t{45}) || (c1 == int64_t{43}));
        }())) {
        return al_fx_add(i, int64_t{2});
      } else {
        return al_fx_add(i, int64_t{1});
      }
    }();
    const auto k = xaf_digits_end(s, j, n);
    if (k == j) {
      return int64_t{-1};
    } else {
      return k;
    }
  } else {
    return i;
  }
}

/// Classify whether an unquoted atom token parses as an integer or f64 literal in parse-lisp.
[[nodiscard]] bool xaf_atom_is_num_p(std::string raw) {
  const auto n = al_len(raw);
  if (n == int64_t{0}) {
    return false;
  } else {
    const auto c0 = al_at_c<0>(raw);
    if ((c0 > int64_t{57}) ||
      (!((c0 >= int64_t{48}) || (c0 == int64_t{45}) || (c0 == int64_t{43})))) {
      return false;
    } else {
      const auto i1 = (((c0 == int64_t{45}) || (c0 == int64_t{43})) ? int64_t{1} : int64_t{0});
      const auto e1 = xaf_digits_end(raw, i1, n);
      if (e1 == i1) {
        return false;
      } else {
        const auto dot = ((e1 < n) && (al_at(raw, e1) == int64_t{46}));
        const auto e2 = al_if(al_truthy(dot), [&]() { return xaf_digits_end(raw, al_fx_add(e1, int64_t{1}), n); }, [&]() { return e1; });
        if (al_truthy(dot) && (e2 == al_fx_add(e1, int64_t{1}))) {
          return false;
        } else if ((!al_truthy(dot)) && (e1 == n)) {
          return (!(c0 == int64_t{43}));
        } else {
          const auto e3 = xaf_exp_end(raw, e2, n);
          return ((e3 == n) && (al_truthy(dot) || (e3 > e2)));
        }
      }
    }
  }
}

/// Name of a |...| symbol token: the bytes between the bars with `\n` `\t` `\r` unescaped and any other `\x` read as x.
[[nodiscard]] AlVal xaf_bar_name_loop(auto raw, auto i, auto n, auto acc) {
  if (i >= al_fx_sub(n, int64_t{1})) {
    return al_bytes_concat(al_reverse(acc));
  } else if (al_at(raw, i) == int64_t{92}) {
    const auto e = al_at(raw, al_fx_add(i, int64_t{1}));
    return xaf_bar_name_loop(
      raw,
      al_fx_add(i, int64_t{2}),
      n,
      al_cons([&]() -> AlVal {
        if (e == int64_t{110}) {
          return "\n";
        } else if (e == int64_t{116}) {
          return "\t";
        } else if (e == int64_t{114}) {
          return "\r";
        } else {
          return al_sub(raw, al_fx_add(i, int64_t{1}), al_fx_add(i, int64_t{2}));
        }
      }(), acc)
    );
  } else {
    return xaf_bar_name_loop(
      raw,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(al_sub(raw, i, al_fx_add(i, int64_t{1})), acc)
    );
  }
}

/// Matching key of a symbol token. A plain atom is its lower-cased text; |name| is the SAME symbol as the plain atom `name`
/// (so it keys like it, including |t| / |T| -> "t"), except that names the reader would not read back as a symbol (nil,
/// numbers, `.`, `"`-leading names, the empty name) or names already starting with "|" get a "|" prefix so the map is
/// bijective and no plain atom, string literal, or distinct bar symbol can ever alias another.
[[nodiscard]] AlVal xaf_bar_low(auto raw) {
  const auto name = xaf_bar_name_loop(raw, int64_t{1}, al_len(raw), nullptr);
  const auto low = al_string_downcase(name);
  if (al_equal(low, "nil") ||
    al_equal(name, ".") ||
    (al_len(name) == int64_t{0}) ||
    (al_at_c<0>(low) == int64_t{124}) ||
    (al_at_c<0>(low) == int64_t{34}) ||
    xaf_atom_is_num_p(name)) {
    return al_cat("|", low);
  } else {
    return low;
  }
}

/// Return the canonical lowercased matching key of a symbol node, or nil for non-symbols.
// macro
[[nodiscard]] AlVal xaf_sym_low(auto nd) {
  return al_quasiquote(sexp(
    al_sym("let"),
    sexp(sexp(al_sym("nd#"), al_unquote(nd))),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(
          al_sym("eq"),
          sexp(al_sym("at"), al_sym("nd#"), int64_t{0}),
          sexp(al_sym("quote"), al_sym("atom"))
        ),
        sexp(al_sym("at"), al_sym("nd#"), int64_t{6})
      ),
      sexp(al_sym("at"), al_sym("nd#"), int64_t{2}),
      nullptr
    )
  ));
}

/// Extract the lowercased head symbol name of a non-empty list node for form dispatch.
[[nodiscard]] AlVal xaf_list_head_low(std::vector<AlVal> nd) {
  if (al_eq(al_at_c<0>(nd), al_sym("list"))) {
    const auto hd = al_list_head_or(al_at_c<1>(nd), nullptr);
    if (al_is_null(hd)) {
      return nullptr;
    } else {
      return xaf_sym_low(xaf_item_node(hd));
    }
  } else {
    return nullptr;
  }
}

/// Advance line-start offset `ls` to the byte immediately after the last `\n` in `[i, end)` using SIMD byte search.
// local
[[nodiscard]] int64_t xaf_last_nl_in(std::string src, int64_t i, int64_t end, int64_t ls) {
  const auto nl = bytes_find_byte_in(src, i, end, int64_t{10});
  if (nl < int64_t{0}) {
    return ls;
  } else {
    return xaf_last_nl_in(src, al_fx_add(nl, int64_t{1}), end, al_fx_add(nl, int64_t{1}));
  }
}

/// Scan an escaped string or |symbol| using SIMD delimiter/escape search, caching the closing delimiter `q0` across
/// non-delimiter escapes so escape-heavy literals stay O(n) instead of O(n^2).
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_skip_lit_loop_q(std::string src, int64_t i, int64_t n, int64_t term, int64_t ls, int64_t q0) {
  if (i >= n) {
    return std::make_tuple(nullptr, ((term == int64_t{34}) ? "Unterminated string literal" : "Unterminated |symbol|"), ls);
  } else {
    const auto q = al_if((q0 < i), [&]() { return bytes_find_byte_in(src, i, n, term); }, [&]() { return q0; });
    if (q < int64_t{0}) {
      return std::make_tuple(nullptr, ((term == int64_t{34}) ? "Unterminated string literal" : "Unterminated |symbol|"), ls);
    } else {
      const auto bs = bytes_find_byte_in(src, i, q, int64_t{92});
      if (bs < int64_t{0}) {
        return std::make_tuple(true, al_fx_add(q, int64_t{1}), al_if((ls < int64_t{0}), [&]() { return ls; }, [&]() { return xaf_last_nl_in(src, i, q, ls); }));
      } else {
        const auto after = al_fx_add(bs, int64_t{2});
        if (after >= n) {
          return std::make_tuple(nullptr, ((term == int64_t{34}) ? "Unterminated string literal" : "Unterminated |symbol|"), ls);
        } else {
          return xaf_skip_lit_loop_q(
            src,
            after,
            n,
            term,
            al_if((ls < int64_t{0}), [&]() { return ls; }, [&]() { return xaf_last_nl_in(src, i, after, ls); }),
            q
          );
        }
      }
    }
  }
}

/// Scan an escaped string or |symbol| using SIMD delimiter/escape search, carrying the last line start (skip when `ls < 0`).
[[nodiscard]] AlVal xaf_skip_lit_loop(std::string src, int64_t i, int64_t n, int64_t term, int64_t ls) {
  return xaf_skip_lit_loop_q(src, i, n, term, ls, int64_t{-1});
}

/// Return `s` lowercased via the runtime SWAR zero-alloc fast path (returns `s` directly when already lowercase).
// macro
[[nodiscard]] AlVal xaf_fast_downcase(auto s) {
  return al_quasiquote(sexp(al_sym("string-downcase"), al_unquote(s)));
}

/// Advance past contiguous horizontal ASCII whitespace (` `, `\t`, `\r`) in a tight loop.
// local
[[nodiscard]] int64_t xaf_skip_horiz_ws(std::string src, int64_t i, int64_t n) {
  if (i >= n) {
    return n;
  } else {
    const auto c = al_at(src, i);
    if ((c == int64_t{32}) || (c == int64_t{9}) || (c == int64_t{13})) {
      return xaf_skip_horiz_ws(src, al_fx_add(i, int64_t{1}), n);
    } else {
      return i;
    }
  }
}

/// Consume horizontal whitespace and an optional trailing `;` comment on the same line.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_scan_eol_cmt(std::string src, int64_t i, int64_t n) {
  const auto p = xaf_skip_horiz_ws(src, i, n);
  if ((p < n) && (al_at(src, p) == int64_t{59})) {
    const auto nl = al_bytes_find_byte(src, p, int64_t{10});
    const auto end = al_if((nl < int64_t{0}), [&]() { return n; }, [&]() { return nl; });
    const auto txt = xaf_trim_right(al_sub(src, p, end));
    return std::make_tuple(txt, end);
  } else {
    return std::make_tuple("", p);
  }
}

/// Advance past leading trivia, also tracking current line-start offset ls in O(1) via SIMD newline checks.
/// Collect leading comments and blank-line separators preceding the next token.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_scan_trivia_loop(std::string src, int64_t i, int64_t n, int64_t nls, int64_t ls, auto acc) {
  if (i >= n) {
    return std::make_tuple(al_if(al_is_null(acc), [&]() { return nullptr; }, [&]() { return al_reverse(acc); }), i, ls);
  } else {
    const auto c = al_at(src, i);
    if ((c == int64_t{32}) || (c == int64_t{9}) || (c == int64_t{13})) {
      return xaf_scan_trivia_loop(
        src,
        xaf_skip_horiz_ws(src, al_fx_add(i, int64_t{1}), n),
        n,
        nls,
        ls,
        acc
      );
    } else if (c == int64_t{10}) {
      const auto i1 = al_fx_add(i, int64_t{1});
      const auto next = al_bytes_skip_ws(src, i1);
      const auto nl2 = bytes_find_byte_in(src, i1, next, int64_t{10});
      if (nl2 < int64_t{0}) {
        if ((nls == int64_t{0}) &&
          al_is_null(acc) &&
          (next < n) &&
          (!(al_at(src, next) == int64_t{59}))) {
          return std::make_tuple(nullptr, next, i1);
        } else {
          const auto blank = (nls > int64_t{0});
          return xaf_scan_trivia_loop(
            src,
            next,
            n,
            (al_truthy(blank) ? int64_t{2} : int64_t{1}),
            i1,
            al_if((al_truthy(blank) && (nls < int64_t{2})), [&]() { return al_cons(al_cons(al_sym("blank"), int64_t{1}), acc); }, [&]() { return acc; })
          );
        }
      } else {
        const auto ls2 = xaf_last_nl_in(src, al_fx_add(nl2, int64_t{1}), next, al_fx_add(nl2, int64_t{1}));
        return xaf_scan_trivia_loop(
          src,
          next,
          n,
          int64_t{2},
          ls2,
          al_if((nls < int64_t{2}), [&]() { return al_cons(al_cons(al_sym("blank"), int64_t{1}), acc); }, [&]() { return acc; })
        );
      }
    } else if (c == int64_t{59}) {
      const auto nl = al_bytes_find_byte(src, i, int64_t{10});
      const auto end = al_if((nl < int64_t{0}), [&]() { return n; }, [&]() { return nl; });
      const auto txt = xaf_trim_right(al_sub(src, i, end));
      const auto nxt = al_if((nl < int64_t{0}), [&]() { return n; }, [&]() { return al_fx_add(nl, int64_t{1}); });
      const auto ls2 = al_if((nl < int64_t{0}), [&]() { return ls; }, [&]() { return al_fx_add(nl, int64_t{1}); });
      return xaf_scan_trivia_loop(
        src,
        nxt,
        n,
        int64_t{1},
        ls2,
        al_cons(al_cons(al_sym("cmt"), txt), acc)
      );
    } else {
      return std::make_tuple(al_if(al_is_null(acc), [&]() { return nullptr; }, [&]() { return al_reverse(acc); }), i, ls);
    }
  }
}

/// Wrap pending quote prefixes inside-out, scanning for trailing comments only on the complete item.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_attach_node(std::string src, std::vector<AlVal> node, int64_t end_pos, std::vector<std::vector<AlVal>> quotes, std::vector<AlPair> triv) {
  if (al_list_empty(quotes)) {
    const auto [eol, nxt] = xaf_scan_eol_cmt(src, end_pos, al_len(src));
    return std::make_tuple(nxt, xaf_mk_item(triv, node, eol));
  } else {
    const auto q = al_head(quotes);
    const auto inner = xaf_mk_item(triv, node, "");
    const auto wrapped = std::vector<AlVal>{
      al_sym("quote"),
      al_at_c<0>(q),
      inner,
      al_at_c<1>(q),
      end_pos,
      al_at_c<2>(q),
    };
    return xaf_attach_node(src, wrapped, end_pos, al_tail(quotes), al_at_c<3>(q));
  }
}

/// Dotted pairs follow parse-lisp exactly: a bare unquoted `.` token is a normal item until its list closes; it is the
/// dotted-pair marker only when it is the PENULTIMATE item and at least one item precedes it (so `(. a)`, `(a . b c)` and
/// `#(. 1)` keep `.` as an ordinary symbol, while `(a . b)` is dotted and `#(a . b)` is rejected). A quoted dot (`'.`) or
/// the symbol |.| is never a marker (those are quote / bar nodes, not the bare atom ".").
/// Recognize a bare unquoted `.` atom that may serve as a dotted-pair separator on list close.
[[nodiscard]] AlVal xaf_bare_dot_item_p(auto it) {
  const auto nd = xaf_item_node(it);
  return (al_eq(al_at_c<0>(nd), al_sym("atom")) && al_equal(al_at_c<1>(nd), "."));
}

/// Check whether a reversed list's penultimate item is a bare `.` with at least one head element.
[[nodiscard]] AlVal xaf_dot_penult_p(auto ritems) {
  return al_and(
    al_is_pair(ritems),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(al_tail(ritems)),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(al_tail(al_tail(ritems))),
            [&]() -> AlVal {
              return xaf_bare_dot_item_p(al_head(al_tail(ritems)));
            }
          );
        }
      );
    }
  );
}

/// Fold any leading/EOL comments on the `.` separator into the dotted tail item so none are lost.
[[nodiscard]] AlVal xaf_merge_dot_tail(auto dot_it, auto tail_it) {
  const auto eol = xaf_item_eol(dot_it);
  const auto extra = al_if((al_len(eol) > int64_t{0}), [&]() { return al_list(al_cons(al_sym("cmt"), eol)); }, [&]() { return nullptr; });
  return xaf_mk_item(
    xaf_append(xaf_item_triv(dot_it), xaf_append(extra, xaf_item_triv(tail_it))),
    xaf_item_node(tail_it),
    xaf_item_eol(tail_it)
  );
}

/// Constant 94-entry printable ASCII 1-byte string table (bytes 33..126) stored in read-only data so 1-char atoms avoid `sub` and allocation.
// local
[[nodiscard]] std::vector<AlVal> xaf_ascii33() {
  return sexp(
    "!",
    "\"",
    "#",
    "$",
    "%",
    "&",
    "'",
    "(",
    ")",
    "*",
    "+",
    ",",
    "-",
    ".",
    "/",
    "0",
    "1",
    "2",
    "3",
    "4",
    "5",
    "6",
    "7",
    "8",
    "9",
    ":",
    ";",
    "<",
    "=",
    ">",
    "?",
    "@",
    "A",
    "B",
    "C",
    "D",
    "E",
    "F",
    "G",
    "H",
    "I",
    "J",
    "K",
    "L",
    "M",
    "N",
    "O",
    "P",
    "Q",
    "R",
    "S",
    "T",
    "U",
    "V",
    "W",
    "X",
    "Y",
    "Z",
    "[",
    "\\",
    "]",
    "^",
    "_",
    "`",
    "a",
    "b",
    "c",
    "d",
    "e",
    "f",
    "g",
    "h",
    "i",
    "j",
    "k",
    "l",
    "m",
    "n",
    "o",
    "p",
    "q",
    "r",
    "s",
    "t",
    "u",
    "v",
    "w",
    "x",
    "y",
    "z",
    "{",
    "|",
    "}",
    "~"
  );
}

/// Finish one streaming item at top level; otherwise tail-call the specialized reader.
// macro
[[nodiscard]] AlVal xaf_parse_next(auto single, auto loop, auto src, auto pos, auto n, auto ls, auto frames, auto item, auto ritems) {
  const auto resume = al_quasiquote(sexp(
    al_unquote(loop),
    al_unquote(src),
    al_unquote(pos),
    al_unquote(n),
    al_unquote(ls),
    al_unquote(frames),
    nullptr,
    sexp(al_sym("cons"), al_unquote(item), al_unquote(ritems))
  ));
  if (al_truthy(single)) {
    return al_quasiquote(sexp(
      al_sym("if"),
      sexp(al_sym("null"), al_unquote(frames)),
      sexp(
        al_sym("values"),
        sexp(al_sym("quote"), al_sym("ok")),
        al_unquote(item),
        al_unquote(pos),
        al_unquote(ls)
      ),
      al_unquote(resume)
    ));
  } else {
    return resume;
  }
}

/// Preserve the two reader result protocols without branching on mode at runtime.
// macro
[[nodiscard]] AlVal xaf_parse_error(auto single, auto msg, auto pos, auto ls) {
  if (al_truthy(single)) {
    return al_quasiquote(sexp(
      al_sym("values"),
      sexp(al_sym("quote"), al_sym("err")),
      al_unquote(msg),
      al_unquote(pos),
      al_unquote(ls)
    ));
  } else {
    return al_quasiquote(sexp(al_sym("values"), nullptr, al_unquote(msg), nullptr));
  }
}

/// Generate the shared EOL fast path, with the appropriate top-level continuation.
// macro
[[nodiscard]] AlVal xaf_define_parse_add(auto single, auto name, auto loop) {
  return al_quasiquote(sexp(
    al_sym("def-"),
    al_unquote(name),
    sexp(
      sexp(al_sym("src"), al_sym("str")),
      sexp(al_sym("end-pos"), al_sym("i64")),
      sexp(al_sym("n"), al_sym("i64")),
      sexp(al_sym("ls"), al_sym("i64")),
      sexp(al_sym("frames"), sexp(al_sym("list"), al_sym("vec"))),
      sexp(al_sym("quotes"), sexp(al_sym("list"), al_sym("vec"))),
      sexp(al_sym("triv"), sexp(al_sym("list"), al_sym("pair"))),
      sexp(al_sym("ritems"), sexp(al_sym("list"), al_sym("vec"))),
      sexp(al_sym("node"), al_sym("vec"))
    ),
    sexp(
      al_sym("cond"),
      sexp(
        sexp(al_sym("not"), sexp(al_sym("null"), al_sym("quotes"))),
        sexp(
          al_sym("bind"),
          sexp(al_sym("next"), al_sym("item")),
          sexp(
            al_sym("xaf-attach-node"),
            al_sym("src"),
            al_sym("node"),
            al_sym("end-pos"),
            al_sym("quotes"),
            al_sym("triv")
          ),
          sexp(
            al_sym("xaf-parse-next"),
            al_unquote(single),
            al_unquote(loop),
            al_sym("src"),
            al_sym("next"),
            al_sym("n"),
            al_sym("ls"),
            al_sym("frames"),
            al_sym("item"),
            al_sym("ritems")
          )
        )
      ),
      sexp(
        sexp(al_sym("fx>="), al_sym("end-pos"), al_sym("n")),
        sexp(
          al_sym("xaf-parse-next"),
          al_unquote(single),
          al_unquote(loop),
          al_sym("src"),
          al_sym("n"),
          al_sym("n"),
          al_sym("ls"),
          al_sym("frames"),
          sexp(
            al_sym("vec"),
            sexp(al_sym("quote"), al_sym("item")),
            al_sym("triv"),
            al_sym("node"),
            ""
          ),
          al_sym("ritems")
        )
      ),
      sexp(
        true,
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("c1"), sexp(al_sym("byte"), al_sym("src"), al_sym("end-pos")))),
          sexp(
            al_sym("cond"),
            sexp(
              sexp(
                al_sym("or"),
                sexp(al_sym("fx="), al_sym("c1"), int64_t{41}),
                sexp(al_sym("fx="), al_sym("c1"), int64_t{10})
              ),
              sexp(
                al_sym("xaf-parse-next"),
                al_unquote(single),
                al_unquote(loop),
                al_sym("src"),
                al_sym("end-pos"),
                al_sym("n"),
                al_sym("ls"),
                al_sym("frames"),
                sexp(
                  al_sym("vec"),
                  sexp(al_sym("quote"), al_sym("item")),
                  al_sym("triv"),
                  al_sym("node"),
                  ""
                ),
                al_sym("ritems")
              )
            ),
            sexp(
              sexp(
                al_sym("and"),
                sexp(al_sym("fx="), al_sym("c1"), int64_t{32}),
                sexp(al_sym("fx<"), sexp(al_sym("fx+"), al_sym("end-pos"), int64_t{1}), al_sym("n")),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("c2"),
                      sexp(al_sym("byte"), al_sym("src"), sexp(al_sym("fx+"), al_sym("end-pos"), int64_t{1}))
                    )
                  ),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("fx>"), al_sym("c2"), int64_t{32}),
                    sexp(al_sym("not"), sexp(al_sym("fx="), al_sym("c2"), int64_t{59}))
                  )
                )
              ),
              sexp(
                al_sym("xaf-parse-next"),
                al_unquote(single),
                al_unquote(loop),
                al_sym("src"),
                sexp(al_sym("fx+"), al_sym("end-pos"), int64_t{1}),
                al_sym("n"),
                al_sym("ls"),
                al_sym("frames"),
                sexp(
                  al_sym("vec"),
                  sexp(al_sym("quote"), al_sym("item")),
                  al_sym("triv"),
                  al_sym("node"),
                  ""
                ),
                al_sym("ritems")
              )
            ),
            sexp(
              true,
              sexp(
                al_sym("bind"),
                sexp(al_sym("eol"), al_sym("next")),
                sexp(al_sym("xaf-scan-eol-cmt"), al_sym("src"), al_sym("end-pos"), al_sym("n")),
                sexp(
                  al_sym("xaf-parse-next"),
                  al_unquote(single),
                  al_unquote(loop),
                  al_sym("src"),
                  al_sym("next"),
                  al_sym("n"),
                  al_sym("ls"),
                  al_sym("frames"),
                  sexp(
                    al_sym("vec"),
                    sexp(al_sym("quote"), al_sym("item")),
                    al_sym("triv"),
                    al_sym("node"),
                    al_sym("eol")
                  ),
                  al_sym("ritems")
                )
              )
            )
          )
        )
      )
    )
  ));
}

/// Inline common-case attach when `quotes` is nil and next byte is `)` or ` ` + non-comment token, skipping the call to `attach`.
// macro
[[nodiscard]] AlVal xaf_parse_attach_fast(auto single, auto loop, auto attach, auto src, auto end_pos, auto n, auto ls, auto frames, auto quotes, auto triv, auto ritems, auto node) {
  return al_quasiquote(sexp(
    al_sym("let"),
    sexp(sexp(al_sym("ep#"), al_unquote(end_pos)), sexp(al_sym("nd#"), al_unquote(node))),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("null"), al_unquote(quotes)),
        sexp(al_sym("fx<"), al_sym("ep#"), al_unquote(n))
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("c1#"), sexp(al_sym("byte"), al_unquote(src), al_sym("ep#")))),
        sexp(
          al_sym("cond"),
          sexp(
            sexp(
              al_sym("or"),
              sexp(al_sym("fx="), al_sym("c1#"), int64_t{41}),
              sexp(al_sym("fx="), al_sym("c1#"), int64_t{10})
            ),
            sexp(
              al_sym("xaf-parse-next"),
              al_unquote(single),
              al_unquote(loop),
              al_unquote(src),
              al_sym("ep#"),
              al_unquote(n),
              al_unquote(ls),
              al_unquote(frames),
              sexp(
                al_sym("vec"),
                sexp(al_sym("quote"), al_sym("item")),
                al_unquote(triv),
                al_sym("nd#"),
                ""
              ),
              al_unquote(ritems)
            )
          ),
          sexp(
            sexp(
              al_sym("and"),
              sexp(al_sym("fx="), al_sym("c1#"), int64_t{32}),
              sexp(al_sym("fx<"), sexp(al_sym("fx+"), al_sym("ep#"), int64_t{1}), al_unquote(n)),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("c2#"),
                    sexp(al_sym("byte"), al_unquote(src), sexp(al_sym("fx+"), al_sym("ep#"), int64_t{1}))
                  )
                ),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("fx>"), al_sym("c2#"), int64_t{32}),
                  sexp(al_sym("not"), sexp(al_sym("fx="), al_sym("c2#"), int64_t{59}))
                )
              )
            ),
            sexp(
              al_sym("xaf-parse-next"),
              al_unquote(single),
              al_unquote(loop),
              al_unquote(src),
              sexp(al_sym("fx+"), al_sym("ep#"), int64_t{1}),
              al_unquote(n),
              al_unquote(ls),
              al_unquote(frames),
              sexp(
                al_sym("vec"),
                sexp(al_sym("quote"), al_sym("item")),
                al_unquote(triv),
                al_sym("nd#"),
                ""
              ),
              al_unquote(ritems)
            )
          ),
          sexp(
            true,
            sexp(
              al_unquote(attach),
              al_unquote(src),
              al_sym("ep#"),
              al_unquote(n),
              al_unquote(ls),
              al_unquote(frames),
              al_unquote(quotes),
              al_unquote(triv),
              al_unquote(ritems),
              al_sym("nd#")
            )
          )
        )
      ),
      sexp(
        al_unquote(attach),
        al_unquote(src),
        al_sym("ep#"),
        al_unquote(n),
        al_unquote(ls),
        al_unquote(frames),
        al_unquote(quotes),
        al_unquote(triv),
        al_unquote(ritems),
        al_sym("nd#")
      )
    )
  ));
}

/// Generate both readers from one scanner so full and streaming mode recognize identical tokens.
// macro
[[nodiscard]] AlVal xaf_define_parse_loop(auto single, auto loop, auto attach) {
  return al_quasiquote(sexp(
    al_sym("def-"),
    al_unquote(loop),
    sexp(
      sexp(al_sym("src"), al_sym("str")),
      sexp(al_sym("i"), al_sym("i64")),
      sexp(al_sym("n"), al_sym("i64")),
      sexp(al_sym("ls"), al_sym("i64")),
      sexp(al_sym("frames"), sexp(al_sym("list"), al_sym("vec"))),
      sexp(al_sym("quotes"), sexp(al_sym("list"), al_sym("vec"))),
      sexp(al_sym("ritems"), sexp(al_sym("list"), al_sym("vec")))
    ),
    sexp(
      al_sym("bind"),
      sexp(al_sym("triv"), al_sym("p"), al_sym("ls1")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("fx<"), al_sym("i"), al_sym("n")),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("c0"), sexp(al_sym("byte"), al_sym("src"), al_sym("i")))),
            sexp(
              al_sym("and"),
              sexp(al_sym("fx>"), al_sym("c0"), int64_t{32}),
              sexp(al_sym("not"), sexp(al_sym("fx="), al_sym("c0"), int64_t{59}))
            )
          )
        ),
        sexp(al_sym("values"), nullptr, al_sym("i"), al_sym("ls")),
        sexp(
          al_sym("xaf-scan-trivia-loop"),
          al_sym("src"),
          al_sym("i"),
          al_sym("n"),
          int64_t{0},
          al_sym("ls"),
          nullptr
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("fx>="), al_sym("p"), al_sym("n")),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("pairp"), al_sym("frames")),
            sexp(al_sym("pairp"), al_sym("quotes"))
          ),
          sexp(
            al_sym("xaf-parse-error"),
            al_unquote(single),
            "Unclosed '(' or '#(' or dangling quote",
            al_sym("n"),
            al_sym("ls1")
          ),
          al_unquote([&]() -> AlVal {
            if (al_truthy(single)) {
              return sexp(
                al_sym("values"),
                sexp(al_sym("quote"), al_sym("eof")),
                nullptr,
                al_sym("n"),
                al_sym("ls1")
              );
            } else {
              return sexp(
                al_sym("values"),
                true,
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("null"), al_sym("ritems")),
                    sexp(al_sym("null"), sexp(al_sym("cdr"), al_sym("ritems")))
                  ),
                  al_sym("ritems"),
                  sexp(al_sym("reverse"), al_sym("ritems"))
                ),
                al_sym("triv")
              );
            }
          }())
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("c"), sexp(al_sym("byte"), al_sym("src"), al_sym("p")))),
          sexp(
            al_sym("cond"),
            sexp(
              sexp(
                al_sym("or"),
                sexp(al_sym("fx="), al_sym("c"), int64_t{39}),
                sexp(al_sym("fx="), al_sym("c"), int64_t{96}),
                sexp(al_sym("fx="), al_sym("c"), int64_t{44})
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("splice"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("fx="), al_sym("c"), int64_t{44}),
                      sexp(al_sym("fx<"), sexp(al_sym("fx+"), al_sym("p"), int64_t{1}), al_sym("n")),
                      sexp(
                        al_sym("fx="),
                        sexp(al_sym("byte"), al_sym("src"), sexp(al_sym("fx+"), al_sym("p"), int64_t{1})),
                        int64_t{64}
                      )
                    )
                  ),
                  sexp(
                    al_sym("qstr"),
                    sexp(
                      al_sym("cond"),
                      sexp(sexp(al_sym("fx="), al_sym("c"), int64_t{39}), "'"),
                      sexp(sexp(al_sym("fx="), al_sym("c"), int64_t{96}), "`"),
                      sexp(al_sym("splice"), ",@"),
                      sexp(true, ",")
                    )
                  ),
                  sexp(
                    al_sym("next"),
                    sexp(
                      al_sym("fx+"),
                      al_sym("p"),
                      sexp(al_sym("if"), al_sym("splice"), int64_t{2}, int64_t{1})
                    )
                  )
                ),
                sexp(
                  al_unquote(loop),
                  al_sym("src"),
                  al_sym("next"),
                  al_sym("n"),
                  al_sym("ls1"),
                  al_sym("frames"),
                  sexp(
                    al_sym("cons"),
                    sexp(
                      al_sym("vec"),
                      al_sym("qstr"),
                      al_sym("p"),
                      sexp(al_sym("fx-"), al_sym("p"), al_sym("ls1")),
                      al_sym("triv")
                    ),
                    al_sym("quotes")
                  ),
                  al_sym("ritems")
                )
              )
            ),
            sexp(
              sexp(
                al_sym("or"),
                sexp(al_sym("fx="), al_sym("c"), int64_t{40}),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("fx="), al_sym("c"), int64_t{35}),
                  sexp(al_sym("fx<"), sexp(al_sym("fx+"), al_sym("p"), int64_t{1}), al_sym("n")),
                  sexp(
                    al_sym("fx="),
                    sexp(al_sym("byte"), al_sym("src"), sexp(al_sym("fx+"), al_sym("p"), int64_t{1})),
                    int64_t{40}
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("fr"),
                    sexp(
                      al_sym("vec"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("fx="), al_sym("c"), int64_t{40}),
                        sexp(al_sym("quote"), al_sym("list")),
                        sexp(al_sym("quote"), al_sym("vec"))
                      ),
                      al_sym("p"),
                      sexp(al_sym("fx-"), al_sym("p"), al_sym("ls1")),
                      al_sym("ritems"),
                      al_sym("quotes"),
                      al_sym("triv")
                    )
                  )
                ),
                sexp(
                  al_unquote(loop),
                  al_sym("src"),
                  sexp(
                    al_sym("fx+"),
                    al_sym("p"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("fx="), al_sym("c"), int64_t{40}),
                      int64_t{1},
                      int64_t{2}
                    )
                  ),
                  al_sym("n"),
                  al_sym("ls1"),
                  sexp(al_sym("cons"), al_sym("fr"), al_sym("frames")),
                  nullptr,
                  nullptr
                )
              )
            ),
            sexp(
              sexp(al_sym("fx="), al_sym("c"), int64_t{41}),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("null"), al_sym("frames")),
                  sexp(al_sym("pairp"), al_sym("quotes"))
                ),
                sexp(
                  al_sym("xaf-parse-error"),
                  al_unquote(single),
                  "Unexpected ')'",
                  al_sym("p"),
                  al_sym("ls1")
                ),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(al_sym("fr"), sexp(al_sym("car"), al_sym("frames"))),
                    sexp(al_sym("kind"), sexp(al_sym("at"), al_sym("fr"), int64_t{0})),
                    sexp(al_sym("start"), sexp(al_sym("at"), al_sym("fr"), int64_t{1})),
                    sexp(al_sym("col"), sexp(al_sym("at"), al_sym("fr"), int64_t{2})),
                    sexp(al_sym("end-pos"), sexp(al_sym("fx+"), al_sym("p"), int64_t{1})),
                    sexp(
                      al_sym("dotted"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("pairp"), al_sym("ritems")),
                        sexp(al_sym("pairp"), sexp(al_sym("cdr"), al_sym("ritems"))),
                        sexp(al_sym("pairp"), sexp(al_sym("cddr"), al_sym("ritems"))),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("dnd"),
                              sexp(al_sym("at"), sexp(al_sym("cadr"), al_sym("ritems")), int64_t{2})
                            )
                          ),
                          sexp(
                            al_sym("and"),
                            sexp(
                              al_sym("eq"),
                              sexp(al_sym("at"), al_sym("dnd"), int64_t{0}),
                              sexp(al_sym("quote"), al_sym("atom"))
                            ),
                            sexp(
                              al_sym("let"),
                              sexp(sexp(al_sym("draw"), sexp(al_sym("at"), al_sym("dnd"), int64_t{1}))),
                              sexp(
                                al_sym("and"),
                                sexp(al_sym("fx="), sexp(al_sym("len"), al_sym("draw")), int64_t{1}),
                                sexp(al_sym("fx="), sexp(al_sym("byte"), al_sym("draw"), int64_t{0}), int64_t{46})
                              )
                            )
                          )
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      al_sym("dotted"),
                      sexp(al_sym("eq"), al_sym("kind"), sexp(al_sym("quote"), al_sym("vec")))
                    ),
                    sexp(
                      al_sym("xaf-parse-error"),
                      al_unquote(single),
                      "Dotted pair syntax not allowed inside vector literal",
                      al_sym("p"),
                      al_sym("ls1")
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("node"),
                          sexp(
                            al_sym("if"),
                            al_sym("dotted"),
                            sexp(
                              al_sym("vec"),
                              sexp(al_sym("quote"), al_sym("dot")),
                              sexp(al_sym("reverse"), sexp(al_sym("cddr"), al_sym("ritems"))),
                              sexp(
                                al_sym("xaf-merge-dot-tail"),
                                sexp(al_sym("cadr"), al_sym("ritems")),
                                sexp(al_sym("car"), al_sym("ritems"))
                              ),
                              al_sym("triv"),
                              al_sym("start"),
                              al_sym("end-pos"),
                              al_sym("col")
                            ),
                            sexp(
                              al_sym("vec"),
                              al_sym("kind"),
                              sexp(
                                al_sym("if"),
                                sexp(
                                  al_sym("or"),
                                  sexp(al_sym("null"), al_sym("ritems")),
                                  sexp(al_sym("null"), sexp(al_sym("cdr"), al_sym("ritems")))
                                ),
                                al_sym("ritems"),
                                sexp(al_sym("reverse"), al_sym("ritems"))
                              ),
                              al_sym("triv"),
                              al_sym("start"),
                              al_sym("end-pos"),
                              al_sym("col")
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("xaf-parse-attach-fast"),
                        al_unquote(single),
                        al_unquote(loop),
                        al_unquote(attach),
                        al_sym("src"),
                        al_sym("end-pos"),
                        al_sym("n"),
                        al_sym("ls1"),
                        sexp(al_sym("cdr"), al_sym("frames")),
                        sexp(al_sym("at"), al_sym("fr"), int64_t{4}),
                        sexp(al_sym("at"), al_sym("fr"), int64_t{5}),
                        sexp(al_sym("at"), al_sym("fr"), int64_t{3}),
                        al_sym("node")
                      )
                    )
                  )
                )
              )
            ),
            sexp(
              sexp(
                al_sym("or"),
                sexp(al_sym("fx="), al_sym("c"), int64_t{34}),
                sexp(al_sym("fx="), al_sym("c"), int64_t{124})
              ),
              sexp(
                al_sym("bind"),
                sexp(al_sym("ok"), al_sym("end-pos"), al_sym("ls2")),
                sexp(
                  al_sym("xaf-skip-lit-loop"),
                  al_sym("src"),
                  sexp(al_sym("fx+"), al_sym("p"), int64_t{1}),
                  al_sym("n"),
                  al_sym("c"),
                  al_sym("ls1")
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("null"), al_sym("ok")),
                  sexp(
                    al_sym("xaf-parse-error"),
                    al_unquote(single),
                    al_sym("end-pos"),
                    al_sym("p"),
                    al_sym("ls1")
                  ),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(al_sym("raw"), sexp(al_sym("sub"), al_sym("src"), al_sym("p"), al_sym("end-pos"))),
                      sexp(
                        al_sym("node"),
                        sexp(
                          al_sym("vec"),
                          sexp(al_sym("quote"), al_sym("atom")),
                          al_sym("raw"),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("fx="), al_sym("c"), int64_t{34}),
                            al_sym("raw"),
                            sexp(al_sym("xaf-bar-low"), al_sym("raw"))
                          ),
                          al_sym("p"),
                          al_sym("end-pos"),
                          sexp(al_sym("fx-"), al_sym("p"), al_sym("ls1")),
                          sexp(al_sym("not"), sexp(al_sym("fx="), al_sym("c"), int64_t{34}))
                        )
                      )
                    ),
                    sexp(
                      al_unquote(attach),
                      al_sym("src"),
                      al_sym("end-pos"),
                      al_sym("n"),
                      al_sym("ls2"),
                      al_sym("frames"),
                      al_sym("quotes"),
                      al_sym("triv"),
                      al_sym("ritems"),
                      al_sym("node")
                    )
                  )
                )
              )
            ),
            sexp(
              true,
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("end-pos"), sexp(al_sym("bytes-scan-atom"), al_sym("src"), al_sym("p")))),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("fx="), sexp(al_sym("fx-"), al_sym("end-pos"), al_sym("p")), int64_t{1}),
                    sexp(al_sym("fx>="), al_sym("c"), int64_t{33}),
                    sexp(al_sym("fx<="), al_sym("c"), int64_t{126})
                  ),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(al_sym("tbl"), sexp(al_sym("xaf-ascii33"))),
                      sexp(
                        al_sym("raw"),
                        sexp(al_sym("at"), al_sym("tbl"), sexp(al_sym("fx-"), al_sym("c"), int64_t{33}))
                      ),
                      sexp(
                        al_sym("low"),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("and"),
                            sexp(al_sym("fx>="), al_sym("c"), int64_t{65}),
                            sexp(al_sym("fx<="), al_sym("c"), int64_t{90})
                          ),
                          sexp(al_sym("at"), al_sym("tbl"), sexp(al_sym("fx-"), al_sym("c"), int64_t{1})),
                          al_sym("raw")
                        )
                      ),
                      sexp(
                        al_sym("symp"),
                        sexp(
                          al_sym("not"),
                          sexp(
                            al_sym("and"),
                            sexp(al_sym("fx>="), al_sym("c"), int64_t{48}),
                            sexp(al_sym("fx<="), al_sym("c"), int64_t{57})
                          )
                        )
                      ),
                      sexp(
                        al_sym("node"),
                        sexp(
                          al_sym("vec"),
                          sexp(al_sym("quote"), al_sym("atom")),
                          al_sym("raw"),
                          al_sym("low"),
                          al_sym("p"),
                          al_sym("end-pos"),
                          sexp(al_sym("fx-"), al_sym("p"), al_sym("ls1")),
                          al_sym("symp")
                        )
                      )
                    ),
                    sexp(
                      al_sym("xaf-parse-attach-fast"),
                      al_unquote(single),
                      al_unquote(loop),
                      al_unquote(attach),
                      al_sym("src"),
                      al_sym("end-pos"),
                      al_sym("n"),
                      al_sym("ls1"),
                      al_sym("frames"),
                      al_sym("quotes"),
                      al_sym("triv"),
                      al_sym("ritems"),
                      al_sym("node")
                    )
                  ),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(al_sym("raw"), sexp(al_sym("sub"), al_sym("src"), al_sym("p"), al_sym("end-pos"))),
                      sexp(
                        al_sym("numeric"),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("fx<="), al_sym("c"), int64_t{57}),
                          sexp(
                            al_sym("or"),
                            sexp(al_sym("fx>="), al_sym("c"), int64_t{48}),
                            sexp(al_sym("fx="), al_sym("c"), int64_t{45}),
                            sexp(al_sym("fx="), al_sym("c"), int64_t{43})
                          ),
                          sexp(al_sym("xaf-atom-is-num-p"), al_sym("raw"))
                        )
                      ),
                      sexp(
                        al_sym("node"),
                        sexp(
                          al_sym("vec"),
                          sexp(al_sym("quote"), al_sym("atom")),
                          al_sym("raw"),
                          sexp(al_sym("string-downcase"), al_sym("raw")),
                          al_sym("p"),
                          al_sym("end-pos"),
                          sexp(al_sym("fx-"), al_sym("p"), al_sym("ls1")),
                          sexp(al_sym("not"), al_sym("numeric"))
                        )
                      )
                    ),
                    sexp(
                      al_sym("xaf-parse-attach-fast"),
                      al_unquote(single),
                      al_unquote(loop),
                      al_unquote(attach),
                      al_sym("src"),
                      al_sym("end-pos"),
                      al_sym("n"),
                      al_sym("ls1"),
                      al_sym("frames"),
                      al_sym("quotes"),
                      al_sym("triv"),
                      al_sym("ritems"),
                      al_sym("node")
                    )
                  )
                )
              )
            )
          )
        )
      )
    )
  ));
}

[[maybe_unused]] static const int xar_init_67 = []() -> int {
  (void)(xaf_define_parse_add(nullptr, xaf_parse_add_fast, xaf_parse_loop));
  return 0;
}();

[[maybe_unused]] static const int xar_init_68 = []() -> int {
  (void)(xaf_define_parse_loop(nullptr, xaf_parse_loop, xaf_parse_add_fast));
  return 0;
}();

[[maybe_unused]] static const int xar_init_69 = []() -> int {
  (void)(xaf_define_parse_add(true, xaf_parse_one_add, xaf_parse_one_loop));
  return 0;
}();

[[maybe_unused]] static const int xar_init_70 = []() -> int {
  (void)(xaf_define_parse_loop(true, xaf_parse_one_loop, xaf_parse_one_add));
  return 0;
}();

/// Return the byte offset immediately after an optional Unix `#!` shebang line at offset 0 (0 if absent).
[[nodiscard]] int64_t xaf_shebang_end(std::string src) {
  const auto n = al_len(src);
  if ((n >= int64_t{2}) && (al_at_c<0>(src) == int64_t{35}) && (al_at_c<1>(src) == int64_t{33})) {
    const auto nl = al_bytes_find_byte(src, int64_t{2}, int64_t{10});
    if (nl < int64_t{0}) {
      return n;
    } else {
      return al_fx_add(nl, int64_t{1});
    }
  } else {
    return int64_t{0};
  }
}

/// Parse Alien source text into top-level CST items plus trailing end-of-file trivia.
[[nodiscard]] AlVal xaf_parse_cst(auto src) {
  const auto n = al_len(src);
  const auto sb_end = xaf_shebang_end(al_narrow<std::string>(src));
  const auto start = al_if(((sb_end > int64_t{0}) && (al_at(src, al_fx_sub(sb_end, int64_t{1})) == int64_t{10})), [&]() { return al_fx_sub(sb_end, int64_t{1}); }, [&]() { return sb_end; });
  return xaf_parse_loop(src, start, n, sb_end, nullptr, nullptr, nullptr);
}

/// Reject special forms and control constructs that cannot be safely rewritten into `->>` steps.
[[nodiscard]] AlVal xaf_thread_bad_head_p(auto hn) {
  return (al_equal(hn, "quote") ||
    al_equal(hn, "quasiquote") ||
    al_equal(hn, "unquote") ||
    al_equal(hn, "unquote-splicing") ||
    al_equal(hn, "defmacro") ||
    al_equal(hn, "__xa_vec_lit") ||
    al_equal(hn, "if") ||
    al_equal(hn, "cond") ||
    al_equal(hn, "pack-dyn") ||
    al_equal(hn, "case") ||
    al_equal(hn, "match") ||
    al_equal(hn, "recv-match") ||
    al_equal(hn, "if-some") ||
    al_equal(hn, "when-some") ||
    al_equal(hn, "if-match") ||
    al_equal(hn, "when-match") ||
    al_equal(hn, "let") ||
    al_equal(hn, "let*") ||
    al_equal(hn, "par-let") ||
    al_equal(hn, "mv-let") ||
    al_equal(hn, "bind") ||
    al_equal(hn, "lambda") ||
    al_equal(hn, "progn") ||
    al_equal(hn, "and") ||
    al_equal(hn, "or") ||
    al_equal(hn, "def") ||
    al_equal(hn, "defun") ||
    al_equal(hn, "def-") ||
    al_equal(hn, "defun-local") ||
    al_equal(hn, "struct") ||
    al_equal(hn, "defstruct") ||
    al_equal(hn, "data") ||
    al_equal(hn, "newtype") ||
    al_equal(hn, "module") ||
    al_equal(hn, "trait") ||
    al_equal(hn, "impl") ||
    al_equal(hn, "import") ||
    al_equal(hn, "export") ||
    al_equal(hn, "extern-c") ||
    al_equal(hn, "export-c") ||
    al_equal(hn, "ffi-callback") ||
    al_equal(hn, "c-fn") ||
    al_equal(hn, "setq") ||
    al_equal(hn, "defvar") ||
    al_equal(hn, "while") ||
    al_equal(hn, "with-arena") ||
    al_equal(hn, "catch-return") ||
    al_equal(hn, "return-val") ||
    al_equal(hn, "values") ||
    al_equal(hn, "future") ||
    al_equal(hn, "map") ||
    al_equal(hn, "->>"));
}

/// Check whether a node is a colon-prefixed keyword symbol (e.g., `:field`).
[[nodiscard]] AlVal xaf_is_kw_sym_p(auto nd) {
  return al_and(
    xaf_is_sym_node(nd),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto s = al_at_c<2>(nd);
        return ((al_len(s) > int64_t{1}) && (al_at_c<0>(s) == int64_t{58}));
      }();
    }
  );
}

/// Detect keyword arguments in a call so keyword-macro invocations are never threaded.
[[nodiscard]] bool xaf_has_kw_arg_p(std::vector<std::vector<AlVal>> items) {
  return xaf_any_p(
    items,
    [=](auto it) -> AlVal {
      return xaf_is_kw_sym_p(xaf_item_node(it));
    }
  );
}

/// Test whether `name` is registered in `bound`'s macro set without allocating a prefixed lookup key.
// local
[[nodiscard]] bool xaf_has_mac_p(std::string name, AlMap bound) {
  const auto ms = al_map_get_or(bound, al_sym("__xaf_mac_set__"), nullptr);
  return ((!al_is_null(ms)) && al_has(ms, name));
}

/// Record one macro name into `bound`'s `'__xaf_mac_set__` sub-map.
// local
[[nodiscard]] AlMap xaf_put_mac(AlMap bmap, std::string name) {
  const auto ms = al_map_get_or(bmap, al_sym("__xaf_mac_set__"), nullptr);
  return al_put(bmap, al_sym("__xaf_mac_set__"), al_put(al_if(al_is_null(ms), [&]() { return AlMap{}; }, [&]() { return ms; }), name, true));
}

/// Record one local top-level def name into `bound`'s `"__xaf_ldef_set__"` sub-map.
// local
[[nodiscard]] AlMap xaf_put_ldef(AlMap bmap, std::string name) {
  const auto ls = al_get(bmap, "__xaf_ldef_set__");
  return al_put(bmap, "__xaf_ldef_set__", al_put(al_if(al_is_null(ls), [&]() { return AlMap{}; }, [&]() { return ls; }), name, true));
}

/// Identify calls to user-defined, compiler-internal, or opaque imported macros to block unsafe rewrites.
[[nodiscard]] AlVal xaf_is_user_mac_p(auto hn, auto bound) {
  return al_and(
    (!al_is_null(hn)),
    [&]() -> AlVal {
      return al_or(
        ((al_len(hn) > int64_t{2}) &&
          (al_at_c<0>(hn) == int64_t{120}) &&
          (al_equal(hn, "xa-asm") ||
            al_equal(hn, "xa-emit") ||
            al_equal(hn, "xa-cmod-upd") ||
            al_equal(hn, "xa-fnctx-upd"))),
        [&]() -> AlVal {
          return al_or(
            xaf_has_mac_p(al_narrow<std::string>(hn), al_narrow<AlMap>(bound)),
            [&]() -> AlVal {
              return al_and(
                (!(al_is_null(al_map_get_or(bound, al_sym("__xaf_ext_imp__"), nullptr)))),
                [&]() -> AlVal {
                  return al_and(
                    [&]() -> AlVal {
                      const auto ls = al_get(bound, "__xaf_ldef_set__");
                      return (al_is_null(ls) || (!(al_has(ls, hn))));
                    }(),
                    [&]() -> AlVal {
                      return ((!al_truthy(xaf_thread_bad_head_p(hn))) && (!al_truthy(xaf_is_core_fn_p(hn))));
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

/// Whitelist built-in core functions known not to be macros even when opaque imports are present.
[[nodiscard]] AlVal xaf_is_core_fn_p(auto hn) {
  return (al_equal(hn, "+") ||
    al_equal(hn, "-") ||
    al_equal(hn, "*") ||
    al_equal(hn, "/") ||
    al_equal(hn, "mod") ||
    al_equal(hn, "=") ||
    al_equal(hn, "<") ||
    al_equal(hn, ">") ||
    al_equal(hn, "<=") ||
    al_equal(hn, ">=") ||
    al_equal(hn, "fx+") ||
    al_equal(hn, "fx-") ||
    al_equal(hn, "fx*") ||
    al_equal(hn, "fx/") ||
    al_equal(hn, "fxmod") ||
    al_equal(hn, "fx=") ||
    al_equal(hn, "fx<") ||
    al_equal(hn, "fx>") ||
    al_equal(hn, "fx<=") ||
    al_equal(hn, "fx>=") ||
    al_equal(hn, "cons") ||
    al_equal(hn, "car") ||
    al_equal(hn, "cdr") ||
    al_equal(hn, "cadr") ||
    al_equal(hn, "cddr") ||
    al_equal(hn, "list") ||
    al_equal(hn, "null") ||
    al_equal(hn, "not") ||
    al_equal(hn, "eq") ||
    al_equal(hn, "equal") ||
    al_equal(hn, "pairp") ||
    al_equal(hn, "symbolp") ||
    al_equal(hn, "stringp") ||
    al_equal(hn, "numberp") ||
    al_equal(hn, "append") ||
    al_equal(hn, "reverse") ||
    al_equal(hn, "nth") ||
    al_equal(hn, "len") ||
    al_equal(hn, "at") ||
    al_equal(hn, "put") ||
    al_equal(hn, "get") ||
    al_equal(hn, "has") ||
    al_equal(hn, "del") ||
    al_equal(hn, "cat") ||
    al_equal(hn, "sub") ||
    al_equal(hn, "str") ||
    al_equal(hn, "sym") ||
    al_equal(hn, "int") ||
    al_equal(hn, "vec") ||
    al_equal(hn, "map-get-or") ||
    al_equal(hn, "get-or") ||
    al_equal(hn, "vec-get-or") ||
    al_equal(hn, "pvec-get-or") ||
    al_equal(hn, "list-head-or") ||
    al_equal(hn, "try-parse-lisp") ||
    al_equal(hn, "print") ||
    al_equal(hn, "error"));
}

/// Register macro names (bare or module-prefixed) into the lexical bound/macro tracking map.
[[nodiscard]] AlVal xaf_add_mac_names(auto pfx, auto mns, auto acc) {
  if (al_is_null(mns)) {
    return acc;
  } else {
    return xaf_add_mac_names(
      pfx,
      al_tail(mns),
      xaf_put_mac(
        al_narrow<AlMap>(acc),
        (al_is_null(pfx) ? al_str(al_head(mns)) : al_str(al_cat(pfx, "/", al_head(mns))))
      )
    );
  }
}

/// Gather `defmacro` names declared directly inside a `(module ...)` body.
[[nodiscard]] AlVal xaf_collect_mod_macs(auto items, auto acc) {
  if (al_is_null(items)) {
    return acc;
  } else {
    const auto nd = xaf_item_node(al_head(items));
    if (al_eq(al_at_c<0>(nd), al_sym("list")) && al_is_pair(al_at_c<1>(nd))) {
      const auto xs = al_at_c<1>(nd);
      const auto hn = xaf_sym_low(xaf_item_node(al_head(xs)));
      if (al_equal(hn, "defmacro") && al_is_pair(al_tail(xs))) {
        const auto mn = xaf_sym_low(xaf_item_node(al_head(al_tail(xs))));
        return xaf_collect_mod_macs(
          al_tail(items),
          al_if(al_is_null(mn), [&]() { return acc; }, [&]() { return al_cons(mn, acc); })
        );
      } else {
        return xaf_collect_mod_macs(al_tail(items), acc);
      }
    } else {
      return xaf_collect_mod_macs(al_tail(items), acc);
    }
  }
}

/// Collect exported symbol names listed inside an `(export ...)` clause.
[[nodiscard]] AlVal xaf_collect_export_syms(auto items, auto acc) {
  if (al_is_null(items)) {
    return acc;
  } else {
    const auto s = xaf_sym_low(xaf_item_node(al_head(items)));
    return xaf_collect_export_syms(
      al_tail(items),
      al_if(al_is_null(s), [&]() { return acc; }, [&]() { return al_cons(s, acc); })
    );
  }
}

/// Aggregate all symbols exported by a `(module ...)` body for import resolution.
[[nodiscard]] AlVal xaf_collect_mod_exports(auto items, auto acc) {
  if (al_is_null(items)) {
    return acc;
  } else {
    const auto nd = xaf_item_node(al_head(items));
    if (al_eq(al_at_c<0>(nd), al_sym("list")) && al_is_pair(al_at_c<1>(nd))) {
      const auto xs = al_at_c<1>(nd);
      const auto hn = xaf_sym_low(xaf_item_node(al_head(xs)));
      if (al_equal(hn, "export")) {
        return xaf_collect_mod_exports(al_tail(items), xaf_collect_export_syms(al_tail(xs), acc));
      } else {
        return xaf_collect_mod_exports(al_tail(items), acc);
      }
    } else {
      return xaf_collect_mod_exports(al_tail(items), acc);
    }
  }
}

/// First-pass scope scan indexing top-level macros, local defs, and in-file module definitions.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_collect_top_pass1(auto items, auto bmap, auto mmods, auto mexports) {
  if (al_is_null(items)) {
    return std::make_tuple(bmap, mmods, mexports);
  } else {
    const auto nd = xaf_item_node(al_head(items));
    if (al_eq(al_at_c<0>(nd), al_sym("list")) && al_is_pair(al_at_c<1>(nd))) {
      const auto xs = al_at_c<1>(nd);
      const auto hn = xaf_sym_low(xaf_item_node(al_head(xs)));
      if (al_equal(hn, "defmacro") && al_is_pair(al_tail(xs))) {
        const auto mn = xaf_sym_low(xaf_item_node(al_head(al_tail(xs))));
        return xaf_collect_top_pass1(
          al_tail(items),
          al_if(al_is_null(mn), [&]() { return bmap; }, [&]() { return xaf_put_mac(al_narrow<AlMap>(bmap), mn); }),
          mmods,
          mexports
        );
      } else if (al_truthy(xaf_defun_head_p(hn)) && al_is_pair(al_tail(xs))) {
        const auto fn = xaf_type_hdr_name(xaf_item_node(al_head(al_tail(xs))));
        return xaf_collect_top_pass1(
          al_tail(items),
          al_if(al_is_null(fn), [&]() { return bmap; }, [&]() { return xaf_put_ldef(al_narrow<AlMap>(bmap), fn); }),
          mmods,
          mexports
        );
      } else if (al_equal(hn, "module") && al_is_pair(al_tail(xs))) {
        const auto modn = xaf_sym_low(xaf_item_node(al_head(al_tail(xs))));
        if (al_is_null(modn)) {
          return xaf_collect_top_pass1(al_tail(items), bmap, mmods, mexports);
        } else {
          const auto mmacs = xaf_collect_mod_macs(al_tail(al_tail(xs)), nullptr);
          const auto mexps = xaf_collect_mod_exports(al_tail(al_tail(xs)), nullptr);
          const auto b2 = xaf_add_mac_names(modn, mmacs, bmap);
          return xaf_collect_top_pass1(
            al_tail(items),
            b2,
            al_put(mmods, modn, mmacs),
            al_put(mexports, modn, mexps)
          );
        }
      } else {
        return xaf_collect_top_pass1(al_tail(items), bmap, mmods, mexports);
      }
    } else {
      return xaf_collect_top_pass1(al_tail(items), bmap, mmods, mexports);
    }
  }
}

/// Second-pass scan resolving `(import ...)` forms to propagate module macro visibility and external-import flags.
// local
[[nodiscard]] AlVal xaf_collect_imports_pass2_in(auto items, auto mmods, auto bmap, bool in_mod) {
  if (al_is_null(items)) {
    return bmap;
  } else {
    const auto nd = xaf_item_node(al_head(items));
    if (al_eq(al_at_c<0>(nd), al_sym("list")) && al_is_pair(al_at_c<1>(nd))) {
      const auto xs = al_at_c<1>(nd);
      const auto hn = xaf_sym_low(xaf_item_node(al_head(xs)));
      if (al_equal(hn, "import") && al_is_pair(al_tail(xs))) {
        const auto modn = xaf_sym_low(xaf_item_node(al_head(al_tail(xs))));
        if (al_is_null(modn)) {
          return xaf_collect_imports_pass2_in(al_tail(items), mmods, bmap, in_mod);
        } else if (!(al_has(mmods, modn))) {
          return xaf_collect_imports_pass2_in(
            al_tail(items),
            mmods,
            al_put(bmap, al_sym("__xaf_ext_imp__"), true),
            in_mod
          );
        } else {
          const auto mmacs = al_map_get_or(mmods, modn, nullptr);
          const auto rest = al_tail(al_tail(xs));
          const auto r0 = al_list_head_or(rest, nullptr);
          const auto kw = al_if(al_is_null(r0), [&]() { return nullptr; }, [&]() { return xaf_sym_low(xaf_item_node(r0)); });
          const auto b2 = [&]() -> AlVal {
            if (al_equal(kw, ":as") && al_is_pair(al_tail(rest))) {
              const auto al = xaf_sym_low(xaf_item_node(al_head(al_tail(rest))));
              if (al_is_null(al)) {
                return bmap;
              } else {
                return xaf_add_mac_names(al, mmacs, bmap);
              }
            } else {
              return xaf_add_mac_names(nullptr, mmacs, bmap);
            }
          }();
          return xaf_collect_imports_pass2_in(al_tail(items), mmods, b2, in_mod);
        }
      } else if ((!in_mod) &&
        al_equal(hn, "module") &&
        al_is_pair(al_tail(xs)) &&
        al_is_pair(al_tail(al_tail(xs)))) {
        return xaf_collect_imports_pass2_in(
          al_tail(items),
          mmods,
          xaf_collect_imports_pass2_in(al_tail(al_tail(xs)), mmods, bmap, true),
          false
        );
      } else {
        return xaf_collect_imports_pass2_in(al_tail(items), mmods, bmap, in_mod);
      }
    } else {
      return xaf_collect_imports_pass2_in(al_tail(items), mmods, bmap, in_mod);
    }
  }
}

/// Second-pass scan resolving top-level and direct module `(import ...)` forms without unbounded nested-module recursion.
[[nodiscard]] AlVal xaf_collect_imports_pass2(auto items, auto mmods, auto bmap) {
  return xaf_collect_imports_pass2_in(items, mmods, bmap, false);
}

/// Collect direct `(type ...)` alias definitions and nominal `struct`/`data` declarations in one scope.
[[nodiscard]] AlVal xaf_collect_scope_types(auto items, auto owner, auto acc) {
  if (al_is_null(items)) {
    return acc;
  } else {
    const auto nd = xaf_item_node(al_head(items));
    if (al_eq(al_at_c<0>(nd), al_sym("list")) && al_is_pair(al_at_c<1>(nd))) {
      const auto xs = al_at_c<1>(nd);
      const auto hn = xaf_sym_low(xaf_item_node(al_head(xs)));
      if (al_equal(hn, "type") && (xaf_list_len(xs) == int64_t{3})) {
        const auto hdr_nd = xaf_item_node(al_head(al_tail(xs)));
        const auto tname = xaf_type_hdr_name(hdr_nd);
        return xaf_collect_scope_types(
          al_tail(items),
          owner,
          [&]() -> AlVal {
            if (al_is_null(tname)) {
              return acc;
            } else {
              return al_put(acc, tname, std::vector<AlVal>{
                xaf_type_hdr_tparams(hdr_nd),
                xaf_item_node(al_nth(int64_t{2}, xs)),
                owner,
                tname,
              });
            }
          }()
        );
      } else if ((al_equal(hn, "struct") ||
          al_equal(hn, "defstruct") ||
          al_equal(hn, "data") ||
          al_equal(hn, "newtype")) &&
        al_is_pair(al_tail(xs))) {
        const auto hdr_nd = xaf_item_node(al_head(al_tail(xs)));
        const auto sname = xaf_type_hdr_name(hdr_nd);
        const auto tag = [&]() -> AlVal {
          if (al_eq(al_at_c<0>(hdr_nd), al_sym("list")) &&
            al_is_pair(al_at_c<1>(hdr_nd)) &&
            al_is_pair(al_tail(al_at_c<1>(hdr_nd)))) {
            return al_sym("nominal-param");
          } else {
            return al_sym("nominal");
          }
        }();
        return xaf_collect_scope_types(
          al_tail(items),
          owner,
          al_if((al_is_null(sname) || al_has(acc, sname)), [&]() { return acc; }, [&]() { return al_put(acc, sname, tag); })
        );
      } else {
        return xaf_collect_scope_types(al_tail(items), owner, acc);
      }
    } else {
      return xaf_collect_scope_types(al_tail(items), owner, acc);
    }
  }
}

/// Collect raw local type and struct/data tables for every top-level `(module ...)` body in the file.
[[nodiscard]] AlVal xaf_collect_mod_raw_types(auto items, auto acc) {
  if (al_is_null(items)) {
    return acc;
  } else {
    const auto nd = xaf_item_node(al_head(items));
    if (al_eq(al_at_c<0>(nd), al_sym("list")) && al_is_pair(al_at_c<1>(nd))) {
      const auto xs = al_at_c<1>(nd);
      const auto hn = xaf_sym_low(xaf_item_node(al_head(xs)));
      if (al_equal(hn, "module") && al_is_pair(al_tail(xs))) {
        const auto modn = xaf_sym_low(xaf_item_node(al_head(al_tail(xs))));
        if (al_is_null(modn)) {
          return xaf_collect_mod_raw_types(al_tail(items), acc);
        } else {
          const auto mt = xaf_collect_scope_types(al_tail(al_tail(xs)), modn, AlMap{});
          return xaf_collect_mod_raw_types(
            al_tail(items),
            al_if((al_len(mt) > int64_t{0}), [&]() { return al_put(acc, modn, mt); }, [&]() { return acc; })
          );
        }
      } else {
        return xaf_collect_mod_raw_types(al_tail(items), acc);
      }
    } else {
      return xaf_collect_mod_raw_types(al_tail(items), acc);
    }
  }
}

/// Overlay all key-value entries from one scope map onto another.
[[nodiscard]] AlVal xaf_merge_map_keys(auto ks, auto src, auto dst) {
  if (al_is_null(ks)) {
    return dst;
  } else {
    const auto k = al_head(ks);
    return xaf_merge_map_keys(al_tail(ks), src, al_put(dst, k, al_get(src, k)));
  }
}

/// Bind exported module type aliases and nominal types into an importing scope map respecting `:as` and `:only`.
[[nodiscard]] AlVal xaf_bind_imp_types_loop(auto exps, auto mt, auto pfx, auto alias, auto onlymap, auto has_only, auto tmap) {
  if (al_is_null(exps)) {
    return tmap;
  } else {
    const auto tn = al_head(exps);
    if (!(al_has(mt, tn))) {
      return xaf_bind_imp_types_loop(al_tail(exps), mt, pfx, alias, onlymap, has_only, tmap);
    } else {
      const auto ent = al_get(mt, tn);
      const auto in_only = ((!al_truthy(has_only)) || al_has(onlymap, tn));
      const auto t1 = al_if((al_is_null(alias) || al_truthy(in_only)), [&]() { return al_put(tmap, al_cat(pfx, "/", tn), ent); }, [&]() { return tmap; });
      const auto t2 = al_if((al_is_null(alias) && al_truthy(in_only)), [&]() { return al_put(t1, tn, ent); }, [&]() { return t1; });
      return xaf_bind_imp_types_loop(al_tail(exps), mt, pfx, alias, onlymap, has_only, t2);
    }
  }
}

/// Apply in-file `(import ...)` clauses in one scope to bring exported module type aliases into view.
[[nodiscard]] AlVal xaf_apply_type_imports(auto items, auto raw_mtypes, auto mexports, auto tmap) {
  if (al_is_null(items)) {
    return tmap;
  } else {
    const auto nd = xaf_item_node(al_head(items));
    if (al_eq(al_at_c<0>(nd), al_sym("list")) && al_is_pair(al_at_c<1>(nd))) {
      const auto xs = al_at_c<1>(nd);
      const auto hn = xaf_sym_low(xaf_item_node(al_head(xs)));
      if (al_equal(hn, "import") && al_is_pair(al_tail(xs))) {
        const auto modn = xaf_sym_low(xaf_item_node(al_head(al_tail(xs))));
        if (al_is_null(modn) || (!(al_has(raw_mtypes, modn)))) {
          return xaf_apply_type_imports(al_tail(items), raw_mtypes, mexports, tmap);
        } else {
          const auto [ok, alias, onlymap, onlykeys, has_only] = xaf_parse_macros_imp_opts(al_tail(al_tail(xs)), nullptr, AlMap{}, nullptr, nullptr);
          if (al_is_null(ok)) {
            return xaf_apply_type_imports(al_tail(items), raw_mtypes, mexports, tmap);
          } else {
            const auto pfx = al_if(al_is_null(alias), [&]() { return modn; }, [&]() { return alias; });
            const auto exps = al_map_get_or(mexports, modn, nullptr);
            const auto mt = al_get(raw_mtypes, modn);
            return xaf_apply_type_imports(
              al_tail(items),
              raw_mtypes,
              mexports,
              xaf_bind_imp_types_loop(exps, mt, pfx, alias, onlymap, has_only, tmap)
            );
          }
        }
      } else {
        return xaf_apply_type_imports(al_tail(items), raw_mtypes, mexports, tmap);
      }
    } else {
      return xaf_apply_type_imports(al_tail(items), raw_mtypes, mexports, tmap);
    }
  }
}

/// Build per-module effective type maps combining top-level types, module imports, and local overrides.
[[nodiscard]] AlVal xaf_build_mod_type_maps(auto items, auto top_raw, auto raw_mtypes, auto mexports, auto acc) {
  if (al_is_null(items)) {
    return acc;
  } else {
    const auto nd = xaf_item_node(al_head(items));
    if (al_eq(al_at_c<0>(nd), al_sym("list")) && al_is_pair(al_at_c<1>(nd))) {
      const auto xs = al_at_c<1>(nd);
      const auto hn = xaf_sym_low(xaf_item_node(al_head(xs)));
      if (al_equal(hn, "module") && al_is_pair(al_tail(xs))) {
        const auto modn = xaf_sym_low(xaf_item_node(al_head(al_tail(xs))));
        if (al_is_null(modn)) {
          return xaf_build_mod_type_maps(al_tail(items), top_raw, raw_mtypes, mexports, acc);
        } else {
          const auto m_raw = al_map_get_or(raw_mtypes, modn, AlMap{});
          const auto m_imp = xaf_apply_type_imports(al_tail(al_tail(xs)), raw_mtypes, mexports, top_raw);
          const auto m_tmap = xaf_merge_map_keys(al_map_keys(m_raw), m_raw, m_imp);
          return xaf_build_mod_type_maps(
            al_tail(items),
            top_raw,
            raw_mtypes,
            mexports,
            al_put(acc, modn, m_tmap)
          );
        }
      } else {
        return xaf_build_mod_type_maps(al_tail(items), top_raw, raw_mtypes, mexports, acc);
      }
    } else {
      return xaf_build_mod_type_maps(al_tail(items), top_raw, raw_mtypes, mexports, acc);
    }
  }
}

/// Collect the `!`-prefixed effect-variable names of one parameterized header `(Name !e ...)`.
[[nodiscard]] AlVal xaf_collect_hdr_evars(auto pitems, auto acc) {
  if (al_is_null(pitems)) {
    return acc;
  } else {
    const auto pn = xaf_item_node(al_head(pitems));
    if (al_truthy(xaf_is_sym_node(pn)) &&
      al_truthy([&]() -> AlVal {
        const auto s = al_at_c<2>(pn);
        return ((al_len(s) > int64_t{1}) && (al_at_c<0>(s) == int64_t{33}));
      }())) {
      return xaf_collect_hdr_evars(al_tail(pitems), al_put(acc, al_at_c<2>(pn), true));
    } else {
      return xaf_collect_hdr_evars(al_tail(pitems), acc);
    }
  }
}

/// Scan a scope's `type`/`struct`/`data`/`def` headers (descending into inline modules) for declared
/// effect variables, so `!e` in a type argument is never mistaken for a unique `!Type` marker.
[[nodiscard]] AlVal xaf_collect_evars_items(auto items, auto acc) {
  if (al_is_null(items)) {
    return acc;
  } else {
    const auto nd = xaf_item_node(al_head(items));
    if (!(al_eq(al_at_c<0>(nd), al_sym("list")) && al_is_pair(al_at_c<1>(nd)))) {
      return xaf_collect_evars_items(al_tail(items), acc);
    } else {
      const auto xs = al_at_c<1>(nd);
      const auto hn = xaf_sym_low(xaf_item_node(al_head(xs)));
      if (al_equal(hn, "module") && al_is_pair(al_tail(xs))) {
        return xaf_collect_evars_items(
          al_tail(items),
          xaf_collect_evars_items(al_tail(al_tail(xs)), acc)
        );
      } else if (al_truthy(xaf_trait_impl_head_p(hn)) && al_is_pair(al_tail(xs))) {
        const auto [hdr, members] = xaf_split_trait_impl_hdr(hn, al_tail(xs));
        const auto h0 = xaf_item_node(al_head(hdr));
        const auto acc1 = [&]() -> AlVal {
          if (al_equal(hn, "trait") &&
            al_eq(al_at_c<0>(h0), al_sym("list")) &&
            al_is_pair(al_at_c<1>(h0))) {
            return xaf_collect_hdr_evars(al_tail(al_at_c<1>(h0)), acc);
          } else if (al_equal(hn, "impl") &&
            al_is_pair(al_tail(hdr)) &&
            al_eq(al_at_c<0>(h0), al_sym("list")) &&
            al_is_pair(al_at_c<1>(h0))) {
            return xaf_collect_hdr_evars(al_at_c<1>(h0), acc);
          } else {
            return acc;
          }
        }();
        return xaf_collect_evars_items(al_tail(items), xaf_collect_evars_items(members, acc1));
      } else if ((al_equal(hn, "type") ||
          al_equal(hn, "struct") ||
          al_equal(hn, "defstruct") ||
          al_equal(hn, "data") ||
          al_equal(hn, "newtype") ||
          al_equal(hn, "def") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "defun-local")) &&
        al_is_pair(al_tail(xs))) {
        const auto hdr = xaf_item_node(al_head(al_tail(xs)));
        return xaf_collect_evars_items(
          al_tail(items),
          al_if((al_eq(al_at_c<0>(hdr), al_sym("list")) && al_is_pair(al_at_c<1>(hdr))), [&]() { return xaf_collect_hdr_evars(al_tail(al_at_c<1>(hdr)), acc); }, [&]() { return acc; })
        );
      } else {
        return xaf_collect_evars_items(al_tail(items), acc);
      }
    }
  }
}

/// Attach top-level and per-module type-alias maps onto the scope map when any type declarations exist.
[[nodiscard]] AlVal xaf_attach_type_maps(auto items, auto mexports, auto bmap) {
  const auto top_raw = xaf_collect_scope_types(items, "", AlMap{});
  const auto raw_mtypes = xaf_collect_mod_raw_types(items, AlMap{});
  if ((al_len(top_raw) == int64_t{0}) && (al_len(raw_mtypes) == int64_t{0})) {
    return bmap;
  } else {
    const auto top_tmap = xaf_apply_type_imports(items, raw_mtypes, mexports, top_raw);
    const auto all_tmaps = xaf_build_mod_type_maps(
      items,
      top_raw,
      raw_mtypes,
      mexports,
      al_put(AlMap{}, "", top_tmap)
    );
    return al_put(al_put(bmap, "__xaf_types__", top_tmap), "__xaf_mtypes__", all_tmaps);
  }
}

/// Run both collection passes to build the macro/def/type-alias map alongside per-module macro and export tables.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_collect_macros_with_mods(auto items, auto acc) {
  const auto [b1, mmods, mexports] = xaf_collect_top_pass1(items, acc, AlMap{}, AlMap{});
  const auto b2 = xaf_collect_imports_pass2(items, mmods, b1);
  const auto evars = xaf_collect_evars_items(items, AlMap{});
  const auto b2e = al_if((al_len(evars) == int64_t{0}), [&]() { return b2; }, [&]() { return al_put(b2, "__xaf_evars__", evars); });
  const auto b3 = xaf_attach_type_maps(items, mexports, b2e);
  return std::make_tuple(b3, mmods, mexports);
}

/// Convenience wrapper returning the collected macro map and per-module macro table.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_collect_macros_with_mmods(auto items, auto acc) {
  const auto [b2, mmods, mexports] = xaf_collect_macros_with_mods(items, acc);
  return std::make_tuple(b2, mmods);
}

/// Convenience wrapper returning only the collected macro/def visibility map.
[[nodiscard]] AlVal xaf_collect_macros_loop(auto items, auto acc) {
  const auto [b2, mmods, mexports] = xaf_collect_macros_with_mods(items, acc);
  return b2;
}

/// Push the CST nodes of an item list onto an explicit traversal stack.
[[nodiscard]] AlVal xaf_push_item_nodes(auto items, auto stk) {
  if (al_is_null(items)) {
    return stk;
  } else {
    return xaf_push_item_nodes(al_tail(items), al_cons(xaf_item_node(al_head(items)), stk));
  }
}

/// Push CST nodes paired with their current quasiquote nesting depth onto a traversal stack.
[[nodiscard]] AlVal xaf_push_item_nodes_qq(auto items, auto qq, auto stk) {
  if (al_is_null(items)) {
    return stk;
  } else {
    return xaf_push_item_nodes_qq(
      al_tail(items),
      qq,
      al_cons(al_cons(xaf_item_node(al_head(items)), qq), stk)
    );
  }
}

/// Expand a compound CST node onto the mention-search stack while updating quasiquote depth accurately.
[[nodiscard]] AlVal xaf_mentions_push_children(auto nd, auto qq, auto rem) {
  const auto k = al_at_c<0>(nd);
  if (al_eq(k, al_sym("quote"))) {
    const auto qstr = al_at_c<1>(nd);
    const auto inner = xaf_item_node(al_at_c<2>(nd));
    if (al_equal(qstr, "'")) {
      if (qq == int64_t{0}) {
        return rem;
      } else {
        return al_cons(al_cons(inner, qq), rem);
      }
    } else if (al_equal(qstr, "`")) {
      return al_cons(al_cons(inner, al_fx_add(qq, int64_t{1})), rem);
    } else if (al_equal(qstr, ",") || al_equal(qstr, ",@")) {
      return al_cons(al_cons(inner, al_if((qq > int64_t{0}), [&]() { return al_fx_sub(qq, int64_t{1}); }, [&]() { return int64_t{0}; })), rem);
    } else {
      return al_cons(al_cons(inner, qq), rem);
    }
  } else if (al_eq(k, al_sym("vec"))) {
    return xaf_push_item_nodes_qq(al_at_c<1>(nd), qq, rem);
  } else if (al_eq(k, al_sym("dot"))) {
    return al_cons(al_cons(xaf_item_node(al_at_c<2>(nd)), qq), xaf_push_item_nodes_qq(al_at_c<1>(nd), qq, rem));
  } else if (al_eq(k, al_sym("list"))) {
    const auto items = al_at_c<1>(nd);
    if (al_is_null(items)) {
      return rem;
    } else {
      const auto hn = xaf_sym_low(xaf_item_node(al_head(items)));
      if (al_equal(hn, "quote")) {
        if (qq == int64_t{0}) {
          return rem;
        } else {
          return xaf_push_item_nodes_qq(al_tail(items), qq, rem);
        }
      } else if (al_equal(hn, "quasiquote")) {
        return xaf_push_item_nodes_qq(al_tail(items), al_fx_add(qq, int64_t{1}), rem);
      } else if (al_equal(hn, "unquote") || al_equal(hn, "unquote-splicing")) {
        return xaf_push_item_nodes_qq(
          al_tail(items),
          al_if((qq > int64_t{0}), [&]() { return al_fx_sub(qq, int64_t{1}); }, [&]() { return int64_t{0}; }),
          rem
        );
      } else {
        return xaf_push_item_nodes_qq(items, qq, rem);
      }
    }
  } else {
    return rem;
  }
}

/// Explicit-stack search checking whether a target symbol appears evaluated (qq=0) in a subtree.
[[nodiscard]] AlVal xaf_mentions_sym_loop(auto stk, auto target) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto ent = al_head(stk);
    const auto nd = al_head(ent);
    const auto qq = al_tail(ent);
    const auto rem = al_tail(stk);
    if (al_eq(al_at_c<0>(nd), al_sym("atom"))) {
      if ((qq == int64_t{0}) && al_truthy(xaf_is_sym_node(nd)) && al_equal(al_at_c<2>(nd), target)) {
        return true;
      } else {
        return xaf_mentions_sym_loop(rem, target);
      }
    } else {
      return xaf_mentions_sym_loop(xaf_mentions_push_children(nd, qq, rem), target);
    }
  }
}

/// Determine if a CST subtree references a symbol in evaluated position (guarding against capture).
[[nodiscard]] AlVal xaf_mentions_sym(auto nd, auto target) {
  return xaf_mentions_sym_loop(al_list(al_cons(nd, int64_t{0})), target);
}

/// Explicit-stack search checking if any symbol from a map appears evaluated in a subtree.
[[nodiscard]] AlVal xaf_mentions_any_loop(auto stk, auto tmap) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto ent = al_head(stk);
    const auto nd = al_head(ent);
    const auto qq = al_tail(ent);
    const auto rem = al_tail(stk);
    if (al_eq(al_at_c<0>(nd), al_sym("atom"))) {
      if ((qq == int64_t{0}) && al_truthy(xaf_is_sym_node(nd)) && al_has(tmap, al_at_c<2>(nd))) {
        return true;
      } else {
        return xaf_mentions_any_loop(rem, tmap);
      }
    } else {
      return xaf_mentions_any_loop(xaf_mentions_push_children(nd, qq, rem), tmap);
    }
  }
}

/// Determine if a CST subtree references any symbol in a set (used for parallel-let safety).
[[nodiscard]] AlVal xaf_mentions_any(auto nd, auto tmap) {
  if (al_len(tmap) == int64_t{0}) {
    return nullptr;
  } else {
    return xaf_mentions_any_loop(al_list(al_cons(nd, int64_t{0})), tmap);
  }
}

/// t if nd contains (at quasiquote depth 0, outside quotes) a call whose head is a user/opaque macro.
/// Such calls may expand to arbitrary symbols, so textual capture checks are unsound.
[[nodiscard]] AlVal xaf_has_user_mac_call_loop(auto stk, auto bound) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto ent = al_head(stk);
    const auto nd = al_head(ent);
    const auto qq = al_tail(ent);
    const auto rem = al_tail(stk);
    const auto k = al_at_c<0>(nd);
    if (al_eq(k, al_sym("list")) && (qq == int64_t{0})) {
      const auto items = al_at_c<1>(nd);
      const auto hn = al_if(al_is_pair(items), [&]() { return xaf_sym_low(xaf_item_node(al_head(items))); }, [&]() { return nullptr; });
      if (al_equal(hn, "quote")) {
        return xaf_has_user_mac_call_loop(rem, bound);
      } else if (al_truthy(xaf_is_user_mac_p(hn, bound))) {
        return true;
      } else {
        return xaf_has_user_mac_call_loop(xaf_mentions_push_children(nd, qq, rem), bound);
      }
    } else if (al_eq(k, al_sym("quote")) ||
      al_eq(k, al_sym("vec")) ||
      al_eq(k, al_sym("dot")) ||
      al_eq(k, al_sym("list"))) {
      return xaf_has_user_mac_call_loop(xaf_mentions_push_children(nd, qq, rem), bound);
    } else {
      return xaf_has_user_mac_call_loop(rem, bound);
    }
  }
}

/// Check whether an expression contains an unquoted user/opaque macro call whose expansion could capture variables.
[[nodiscard]] AlVal xaf_has_user_mac_call_p(auto nd, auto bound) {
  return xaf_has_user_mac_call_loop(al_list(al_cons(nd, int64_t{0})), bound);
}

/// Check whether any item in a list contains an unquoted user or opaque macro call.
[[nodiscard]] AlVal xaf_items_have_user_mac_call_p(auto items, auto bound) {
  if (al_is_null(items)) {
    return nullptr;
  } else if (al_truthy(xaf_has_user_mac_call_p(xaf_item_node(al_head(items)), bound))) {
    return true;
  } else {
    return xaf_items_have_user_mac_call_p(al_tail(items), bound);
  }
}

/// t if nd contains (anywhere, including inside quotes) a compiler-internal __xa*/__xam* symbol.
[[nodiscard]] AlVal xaf_has_internal_sym_loop(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto nd = al_head(stk);
    const auto rem = al_tail(stk);
    const auto k = al_at_c<0>(nd);
    if (al_eq(k, al_sym("atom"))) {
      const auto low = al_at_c<2>(nd);
      if (al_truthy(xaf_is_sym_node(nd)) &&
        (al_len(low) >= int64_t{4}) &&
        al_string_eq_at(low, int64_t{0}, "__xa")) {
        return true;
      } else {
        return xaf_has_internal_sym_loop(rem);
      }
    } else if (al_eq(k, al_sym("quote"))) {
      return xaf_has_internal_sym_loop(al_cons(xaf_item_node(al_at_c<2>(nd)), rem));
    } else if (al_eq(k, al_sym("list")) || al_eq(k, al_sym("vec"))) {
      return xaf_has_internal_sym_loop(xaf_push_item_nodes(al_at_c<1>(nd), rem));
    } else if (al_eq(k, al_sym("dot"))) {
      return xaf_has_internal_sym_loop(al_cons(xaf_item_node(al_at_c<2>(nd)), xaf_push_item_nodes(al_at_c<1>(nd), rem)));
    } else {
      return xaf_has_internal_sym_loop(rem);
    }
  }
}

/// Check whether any item in a list references compiler-internal `__xa*` symbols.
[[nodiscard]] AlVal xaf_items_have_internal_sym_p(auto items) {
  return xaf_has_internal_sym_loop(xaf_push_item_nodes(items, nullptr));
}

/// Test whether any item in a list references a given symbol in evaluated position.
[[nodiscard]] AlVal xaf_items_mention_sym(auto items, auto target) {
  if (al_is_null(items)) {
    return nullptr;
  } else if (al_truthy(xaf_mentions_sym(xaf_item_node(al_head(items)), target))) {
    return true;
  } else {
    return xaf_items_mention_sym(al_tail(items), target);
  }
}

/// Check whether a node is an atom or simple quote that cannot have evaluation side effects.
[[nodiscard]] AlVal xaf_pure_atom_p(auto nd) {
  const auto k = al_at_c<0>(nd);
  if (al_eq(k, al_sym("atom"))) {
    return true;
  } else if (al_eq(k, al_sym("quote"))) {
    return al_equal(al_at_c<1>(nd), "'");
  } else if (al_eq(k, al_sym("list")) &&
    al_equal(xaf_list_head_low(al_narrow<std::vector<AlVal>>(nd)), "quote")) {
    return true;
  } else {
    return nullptr;
  }
}

/// Verify that all intermediate arguments in a nested call are pure atoms so unwrapping preserves evaluation order.
[[nodiscard]] bool xaf_all_pure_atoms_p(std::vector<std::vector<AlVal>> items) {
  return xaf_all_p(
    items,
    [=](auto it) -> AlVal {
      return xaf_pure_atom_p(xaf_item_node(it));
    }
  );
}

/// Recognize pure constant literals (nil, t, numbers, strings, quoted atoms) safe to deduplicate in guards.
[[nodiscard]] AlVal xaf_pure_literal_p(auto nd) {
  const auto k = al_at_c<0>(nd);
  if (al_eq(k, al_sym("atom"))) {
    const auto raw = al_at_c<1>(nd);
    const auto low = al_at_c<2>(nd);
    return (al_equal(low, "nil") ||
      al_equal(low, "t") ||
      ((al_len(raw) > int64_t{0}) && (al_at_c<0>(raw) == int64_t{34})) ||
      xaf_atom_is_num_p(raw));
  } else if (al_eq(k, al_sym("quote"))) {
    return (al_equal(al_at_c<1>(nd), "'") &&
      al_eq(al_at_c<0>(xaf_item_node(al_at_c<2>(nd))), al_sym("atom")));
  } else if (al_eq(k, al_sym("list")) &&
    al_equal(xaf_list_head_low(al_narrow<std::vector<AlVal>>(nd)), "quote") &&
    (xaf_list_len(al_at_c<1>(nd)) == int64_t{2})) {
    return al_eq(al_at_c<0>(xaf_item_node(al_head(al_tail(al_at_c<1>(nd))))), al_sym("atom"));
  } else {
    return nullptr;
  }
}

/// Recursively compare two item lists for structural AST equality ignoring comments and spans.
[[nodiscard]] AlVal xaf_node_struct_eq_list(auto xs, auto ys) {
  if (al_is_null(xs) && al_is_null(ys)) {
    return true;
  } else if (al_is_null(xs) || al_is_null(ys)) {
    return nullptr;
  } else if (al_truthy(xaf_node_struct_eq(xaf_item_node(al_head(xs)), xaf_item_node(al_head(ys))))) {
    return xaf_node_struct_eq_list(al_tail(xs), al_tail(ys));
  } else {
    return nullptr;
  }
}

/// Compare two CST nodes for canonical structural equality (using lowercased symbol keys and atom-kind parity).
[[nodiscard]] AlVal xaf_node_struct_eq(auto a, auto b) {
  const auto ka = al_at_c<0>(a);
  const auto kb = al_at_c<0>(b);
  if (!(al_eq(ka, kb))) {
    return nullptr;
  } else if (al_eq(ka, al_sym("atom"))) {
    return (al_eq(xaf_is_sym_node(a), xaf_is_sym_node(b)) && al_equal(al_at_c<2>(a), al_at_c<2>(b)));
  } else if (al_eq(ka, al_sym("quote"))) {
    return al_and(
      al_equal(al_at_c<1>(a), al_at_c<1>(b)),
      [&]() -> AlVal {
        return xaf_node_struct_eq(xaf_item_node(al_at_c<2>(a)), xaf_item_node(al_at_c<2>(b)));
      }
    );
  } else if (al_eq(ka, al_sym("list")) || al_eq(ka, al_sym("vec"))) {
    return xaf_node_struct_eq_list(al_at_c<1>(a), al_at_c<1>(b));
  } else if (al_eq(ka, al_sym("dot"))) {
    return al_and(
      xaf_node_struct_eq_list(al_at_c<1>(a), al_at_c<1>(b)),
      [&]() -> AlVal {
        return xaf_node_struct_eq(xaf_item_node(al_at_c<2>(a)), xaf_item_node(al_at_c<2>(b)));
      }
    );
  } else {
    return nullptr;
  }
}

/// Extract the bound variable name from either a plain `x` or typed `(x Type)` binding LHS.
[[nodiscard]] AlVal xaf_bnd_lhs_sym(auto bnd_nd) {
  if (al_eq(al_at_c<0>(bnd_nd), al_sym("list")) &&
    (xaf_list_len(al_at_c<1>(bnd_nd)) == int64_t{2})) {
    const auto lhs = xaf_item_node(al_head(al_at_c<1>(bnd_nd)));
    if (al_truthy(xaf_is_sym_node(lhs))) {
      return al_at_c<2>(lhs);
    } else if (al_eq(al_at_c<0>(lhs), al_sym("list")) &&
      al_is_pair(al_at_c<1>(lhs)) &&
      al_truthy(xaf_is_sym_node(xaf_item_node(al_head(al_at_c<1>(lhs)))))) {
      return al_at_c<2>(xaf_item_node(al_head(al_at_c<1>(lhs))));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Extract the bound variable name only when the binding LHS is an untyped plain symbol.
[[nodiscard]] AlVal xaf_bnd_plain_sym(auto bnd_nd) {
  if (al_eq(al_at_c<0>(bnd_nd), al_sym("list")) &&
    (xaf_list_len(al_at_c<1>(bnd_nd)) == int64_t{2})) {
    const auto lhs = xaf_item_node(al_head(al_at_c<1>(bnd_nd)));
    if (al_truthy(xaf_is_sym_node(lhs))) {
      return al_at_c<2>(lhs);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Return the RHS expression item of a two-element `(lhs rhs)` let-binding node.
[[nodiscard]] AlVal xaf_bnd_rhs_item(auto bnd_nd) {
  return al_head(al_tail(al_at_c<1>(bnd_nd)));
}

/// Verify that a let-binding node is a well-formed 2-element list with a recognizable LHS symbol.
[[nodiscard]] AlVal xaf_bnd_valid_p(auto bnd_nd) {
  return (al_eq(al_at_c<0>(bnd_nd), al_sym("list")) &&
    (xaf_list_len(al_at_c<1>(bnd_nd)) == int64_t{2}) &&
    (!al_is_null(xaf_bnd_lhs_sym(bnd_nd))));
}

/// Ensure every binding in a let/let* header is well-formed before attempting flattening.
[[nodiscard]] bool xaf_all_bnds_valid_p(std::vector<std::vector<AlVal>> bitems) {
  return xaf_all_p(
    bitems,
    [=](auto it) -> AlVal {
      return xaf_bnd_valid_p(xaf_item_node(it));
    }
  );
}

/// Walk parallel `let` bindings checking that no RHS or typed-binder annotation mentions an earlier binder in the same header.
[[nodiscard]] AlVal xaf_par_let_seq_safe_loop(auto bitems, auto seen, auto bound) {
  if (al_is_null(bitems)) {
    return true;
  } else {
    const auto bnd = xaf_item_node(al_head(bitems));
    const auto nm = xaf_bnd_lhs_sym(bnd);
    const auto lhs = xaf_item_node(al_head(al_at_c<1>(bnd)));
    const auto lhs_tys = al_if((al_eq(al_at_c<0>(lhs), al_sym("list")) && al_is_pair(al_at_c<1>(lhs))), [&]() { return al_tail(al_at_c<1>(lhs)); }, [&]() { return nullptr; });
    const auto rhs = xaf_item_node(xaf_bnd_rhs_item(bnd));
    if (al_truthy(xaf_mentions_any(rhs, seen)) ||
      xaf_any_p(
        lhs_tys,
        [=](auto it) -> AlVal {
          return xaf_mentions_any(xaf_item_node(it), seen);
        }
      ) ||
      ((al_len(seen) > int64_t{0}) &&
        (al_truthy(xaf_has_user_mac_call_p(rhs, bound)) ||
          al_truthy(xaf_items_have_user_mac_call_p(lhs_tys, bound))))) {
      return nullptr;
    } else {
      return xaf_par_let_seq_safe_loop(
        al_tail(bitems),
        al_if(al_is_null(nm), [&]() { return seen; }, [&]() { return al_put(seen, nm, true); }),
        bound
      );
    }
  }
}

/// Decide whether a parallel `let` can be safely converted to sequential `let*` without changing scoping.
[[nodiscard]] AlVal xaf_par_let_seq_safe_p(auto bitems, auto bound) {
  if (al_is_null(bitems) || al_is_null(al_tail(bitems))) {
    return true;
  } else {
    return xaf_par_let_seq_safe_loop(bitems, AlMap{}, bound);
  }
}

/// Distinguish effect capability markers (`!io`, `!fs`, `!ffi`, etc.) from linear/unique `!Type` annotations.
[[nodiscard]] AlVal xaf_cap_sym_p(auto s) {
  return (al_equal(s, "!io") ||
    al_equal(s, "!fs") ||
    al_equal(s, "!fs-ro") ||
    al_equal(s, "!fs-rw") ||
    al_equal(s, "!net") ||
    al_equal(s, "!exec") ||
    al_equal(s, "!actors") ||
    al_equal(s, "!jit") ||
    al_equal(s, "!try") ||
    al_equal(s, "!dyn") ||
    al_equal(s, "!ffi") ||
    al_equal(s, "!pure"));
}

/// Recognize built-in Alien type names and keywords so unresolved external types can be distinguished.
[[nodiscard]] AlVal xaf_is_builtin_type_name_p(auto s) {
  return (al_equal(s, "any") ||
    al_equal(s, "t") ||
    al_equal(s, "nil") ||
    al_equal(s, "_") ||
    al_equal(s, "i64") ||
    al_equal(s, "int") ||
    al_equal(s, "fixnum") ||
    al_equal(s, "num") ||
    al_equal(s, "number") ||
    al_equal(s, "f64") ||
    al_equal(s, "float") ||
    al_equal(s, "bool") ||
    al_equal(s, "boolean") ||
    al_equal(s, "str") ||
    al_equal(s, "string") ||
    al_equal(s, "sym") ||
    al_equal(s, "symbol") ||
    al_equal(s, "slice") ||
    al_equal(s, "bytes") ||
    al_equal(s, "chan") ||
    al_equal(s, "f64-vec") ||
    al_equal(s, "i64-vec") ||
    al_equal(s, "f32-vec") ||
    al_equal(s, "i32-vec") ||
    al_equal(s, "u8-vec") ||
    al_equal(s, "vec") ||
    al_equal(s, "vector") ||
    al_equal(s, "pvec") ||
    al_equal(s, "map") ||
    al_equal(s, "record") ||
    al_equal(s, "pid") ||
    al_equal(s, "pair") ||
    al_equal(s, "list") ||
    al_equal(s, "?") ||
    al_equal(s, "or") ||
    al_equal(s, "tuple") ||
    al_equal(s, "future") ||
    al_equal(s, "fn") ||
    al_equal(s, "function") ||
    al_equal(s, "values") ||
    al_equal(s, "struct") ||
    al_equal(s, "data") ||
    al_equal(s, "type") ||
    al_equal(s, "module") ||
    al_equal(s, "import"));
}

/// Test whether a symbol string is a non-capability linear/unique `!Type` marker.
[[nodiscard]] AlVal xaf_bang_type_sym_p(auto s) {
  return ((al_len(s) > int64_t{1}) &&
    (al_at_c<0>(s) == int64_t{33}) &&
    (!al_truthy(xaf_cap_sym_p(s))));
}

/// Push type-argument CST nodes onto the uniqueness-resolution worklist under the caller's scope.
[[nodiscard]] AlVal xaf_push_type_items(auto items, auto tmap, auto tps, auto top_p, auto stk) {
  if (al_is_null(items)) {
    return stk;
  } else {
    return xaf_push_type_items(
      al_tail(items),
      tmap,
      tps,
      top_p,
      al_cons(std::vector<AlVal>{xaf_item_node(al_head(items)), tmap, tps, top_p}, stk)
    );
  }
}

/// Recognize nominal `struct`/`data` entries (0-arity or parameterized) in a scope type table.
[[nodiscard]] AlVal xaf_nominal_entry_p(auto ent) {
  return (al_eq(ent, al_sym("nominal")) || al_eq(ent, al_sym("nominal-param")));
}

/// Recognize a singleton symbol literal type (`'ok` or `(quote ok)`).
[[nodiscard]] AlVal xaf_is_singleton_type_p(auto nd) {
  const auto k = al_at_c<0>(nd);
  if (al_eq(k, al_sym("quote"))) {
    return al_and(
      al_equal(al_at_c<1>(nd), "'"),
      [&]() -> AlVal {
        return xaf_is_sym_node(xaf_item_node(al_at_c<2>(nd)));
      }
    );
  } else if (al_eq(k, al_sym("list"))) {
    const auto items = al_at_c<1>(nd);
    return al_and(
      al_is_pair(items),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(al_tail(items)),
          [&]() -> AlVal {
            return al_and(
              al_is_null(al_tail(al_tail(items))),
              [&]() -> AlVal {
                return al_and(
                  al_equal(xaf_sym_low(xaf_item_node(al_head(items))), "quote"),
                  [&]() -> AlVal {
                    return xaf_is_sym_node(xaf_item_node(al_head(al_tail(items))));
                  }
                );
              }
            );
          }
        );
      }
    );
  } else {
    return nullptr;
  }
}

/// Check whether any item in a union type arm list is a singleton symbol literal type.
[[nodiscard]] bool xaf_items_have_singleton_type_p(std::vector<std::vector<AlVal>> items) {
  return xaf_any_p(
    items,
    [=](auto it) -> AlVal {
      return xaf_is_singleton_type_p(xaf_item_node(it));
    }
  );
}

/// Recognize built-in non-parameterized atomic base types valid as refinement bases.
[[nodiscard]] AlVal xaf_is_atomic_base_type_p(auto s) {
  return (al_equal(s, "i64") ||
    al_equal(s, "int") ||
    al_equal(s, "fixnum") ||
    al_equal(s, "f64") ||
    al_equal(s, "float") ||
    al_equal(s, "num") ||
    al_equal(s, "number") ||
    al_equal(s, "str") ||
    al_equal(s, "string") ||
    al_equal(s, "bool") ||
    al_equal(s, "boolean") ||
    al_equal(s, "sym") ||
    al_equal(s, "symbol") ||
    al_equal(s, "bytes") ||
    al_equal(s, "slice") ||
    al_equal(s, "any"));
}

/// Recognize built-in parameterized type constructor heads (used to reject non-predicate type arguments).
[[nodiscard]] AlVal xaf_is_type_ctor_head_p(auto s) {
  return (al_equal(s, "?") ||
    al_equal(s, "list") ||
    al_equal(s, "vec") ||
    al_equal(s, "vector") ||
    al_equal(s, "pvec") ||
    al_equal(s, "map") ||
    al_equal(s, "record") ||
    al_equal(s, "!record") ||
    al_equal(s, "pair") ||
    al_equal(s, "tuple") ||
    al_equal(s, "future") ||
    al_equal(s, "fn") ||
    al_equal(s, "function") ||
    al_equal(s, "values") ||
    al_equal(s, "pid") ||
    al_equal(s, "chan") ||
    al_equal(s, "f64-vec") ||
    al_equal(s, "i64-vec") ||
    al_equal(s, "f32-vec") ||
    al_equal(s, "i32-vec") ||
    al_equal(s, "u8-vec"));
}

/// Reject parameterized type constructors, keywords, and parameterized user types as refinement bases.
[[nodiscard]] AlVal xaf_is_refinement_base_sym_p(auto s, auto tmap) {
  return al_and(
    (!al_is_null(s)),
    [&]() -> AlVal {
      return al_and(
        (al_len(s) > int64_t{0}),
        [&]() -> AlVal {
          return al_and(
            (!(al_at_c<0>(s) == int64_t{58})),
            [&]() -> AlVal {
              return al_and(
                (!(al_at_c<0>(s) == int64_t{33})),
                [&]() -> AlVal {
                  return al_and(
                    (!(al_at_c<0>(s) == int64_t{38})),
                    [&]() -> AlVal {
                      return al_and(
                        (!(al_equal(s, "or") ||
                          al_equal(s, "+") ||
                          al_equal(s, "-") ||
                          al_equal(s, "*") ||
                          al_truthy(xaf_is_type_ctor_head_p(s)) ||
                          al_equal(s, "quote") ||
                          al_equal(s, "quasiquote") ||
                          al_equal(s, "unquote") ||
                          al_equal(s, "unquote-splicing") ||
                          al_equal(s, "struct") ||
                          al_equal(s, "defstruct") ||
                          al_equal(s, "data") ||
                          al_equal(s, "type") ||
                          al_equal(s, "module") ||
                          al_equal(s, "import") ||
                          al_equal(s, "trait") ||
                          al_equal(s, "impl") ||
                          al_equal(s, "->") ||
                          al_equal(s, "nil") ||
                          al_equal(s, "t") ||
                          al_equal(s, "_"))),
                        [&]() -> AlVal {
                          return [&]() -> AlVal {
                            if ((!al_is_null(tmap)) && al_has(tmap, s)) {
                              const auto ent = al_get(tmap, s);
                              if (al_eq(ent, al_sym("nominal"))) {
                                return true;
                              } else if (al_eq(ent, al_sym("nominal-param"))) {
                                return nullptr;
                              } else {
                                return (al_len(al_at_c<0>(ent)) == int64_t{0});
                              }
                            } else {
                              return true;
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
      );
    }
  );
}

/// Disambiguate a Wave-T12 refinement type `(Base b p1 p2 ...)`: length >= 3, allowed base symbol,
/// non-nil symbol binder, and all predicate elements are non-empty pair expressions; unknown imported
/// heads additionally require the binder to occur in the predicates and reject type-constructor arms.
[[nodiscard]] AlVal xaf_is_refinement_type_p(auto nd, auto tmap) {
  return al_and(
    al_eq(al_at_c<0>(nd), al_sym("list")),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto items = al_at_c<1>(nd);
        return al_and(
          al_is_pair(items),
          [&]() -> AlVal {
            return al_and(
              al_is_pair(al_tail(items)),
              [&]() -> AlVal {
                return al_and(
                  al_is_pair(al_tail(al_tail(items))),
                  [&]() -> AlVal {
                    return [&]() -> AlVal {
                      const auto base = xaf_item_node(al_head(items));
                      const auto binder = xaf_item_node(al_head(al_tail(items)));
                      const auto preds = al_tail(al_tail(items));
                      return al_and(
                        xaf_is_sym_node(base),
                        [&]() -> AlVal {
                          return [&]() -> AlVal {
                            const auto bs = al_at_c<2>(base);
                            return al_and(
                              xaf_is_refinement_base_sym_p(bs, tmap),
                              [&]() -> AlVal {
                                return al_and(
                                  xaf_is_sym_node(binder),
                                  [&]() -> AlVal {
                                    return [&]() -> AlVal {
                                      const auto bnm = al_at_c<2>(binder);
                                      return al_and(
                                        (!(al_equal(bnm, "nil"))),
                                        [&]() -> AlVal {
                                          return al_and(
                                            (!al_truthy(xaf_is_kw_sym_p(binder))),
                                            [&]() -> AlVal {
                                              return al_and(
                                                xaf_all_p(
                                                  preds,
                                                  [=](auto it) -> AlVal {
                                                    const auto pnd = xaf_item_node(it);
                                                    return (al_eq(al_at_c<0>(pnd), al_sym("list")) && al_is_pair(al_at_c<1>(pnd)));
                                                  }
                                                ),
                                                [&]() -> AlVal {
                                                  return al_or(
                                                    xaf_is_atomic_base_type_p(bs),
                                                    [&]() -> AlVal {
                                                      return al_or(
                                                        ((!al_is_null(tmap)) && al_has(tmap, bs)),
                                                        [&]() -> AlVal {
                                                          return al_and(
                                                            xaf_items_mention_sym(preds, bnm),
                                                            [&]() -> AlVal {
                                                              return xaf_all_p(
                                                                preds,
                                                                [=](auto it) -> AlVal {
                                                                  const auto ph = xaf_list_head_low(xaf_item_node(it));
                                                                  return (al_is_null(ph) || (!al_truthy(xaf_is_type_ctor_head_p(ph))));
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
                                    }();
                                  }
                                );
                              }
                            );
                          }();
                        }
                      );
                    }();
                  }
                );
              }
            );
          }
        );
      }();
    }
  );
}

/// Check whether an untouched single-line CST node extends past the given column budget.
[[nodiscard]] AlVal xaf_node_over_col_p(auto nd, auto src, auto limit) {
  const auto st = xaf_node_start(al_narrow<std::vector<AlVal>>(nd));
  return al_and(
    (st >= int64_t{0}),
    [&]() -> AlVal {
      return al_and(
        (!al_is_null(src)),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto en = xaf_node_end(al_narrow<std::vector<AlVal>>(nd));
            const auto col = xaf_node_col(al_narrow<std::vector<AlVal>>(nd));
            const auto nl = al_bytes_find_byte(src, st, int64_t{10});
            return (((nl < int64_t{0}) || (nl >= en)) && (al_fx_add(col, al_fx_sub(en, st)) > limit));
          }();
        }
      );
    }
  );
}

/// Return true when a parameterized type alias body can expose a type argument at top-level position.
[[nodiscard]] AlVal xaf_type_alias_arg_top_p(auto ebody, auto etps, auto ntmap) {
  if (al_truthy(xaf_is_sym_node(ebody))) {
    return al_has(etps, al_at_c<2>(ebody));
  } else if (al_eq(al_at_c<0>(ebody), al_sym("list")) && al_is_pair(al_at_c<1>(ebody))) {
    const auto hd = xaf_item_node(al_head(al_at_c<1>(ebody)));
    if (!al_truthy(xaf_is_sym_node(hd))) {
      return nullptr;
    } else {
      const auto hs = al_at_c<2>(hd);
      return (al_equal(hs, "or") ||
        ((!al_truthy(xaf_is_builtin_type_name_p(hs))) &&
          (!((!al_is_null(ntmap)) && al_truthy(xaf_nominal_entry_p(al_get(ntmap, hs)))))));
    }
  } else {
    return nullptr;
  }
}

/// True when a `!`-prefixed type argument names an effect variable declared by a header in this file
/// (`(struct (Router !e) ...)`) rather than a linear/unique `!Type` ownership marker.
[[nodiscard]] bool xaf_evar_sym_p(auto s, auto evars) {
  return ((!al_is_null(evars)) && al_has(evars, s));
}

/// Search a type annotation AST (resolving local and module-scoped `(type ...)` aliases safely
/// with cycle/DAG memoization) for any linear/unique `!Type` ownership marker.
[[nodiscard]] AlVal xaf_node_has_bang_type_loop(auto stk, auto all_tmaps, auto has_ext_imp, auto evars, auto seen) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto fr = al_head(stk);
    const auto rem = al_tail(stk);
    const auto nd = al_at_c<0>(fr);
    const auto tmap = al_at_c<1>(fr);
    const auto tps = al_at_c<2>(fr);
    const auto top_p = al_at_c<3>(fr);
    const auto k = al_at_c<0>(nd);
    if (al_truthy(xaf_is_sym_node(nd))) {
      const auto s = al_at_c<2>(nd);
      if (al_truthy(xaf_bang_type_sym_p(s))) {
        if (xaf_evar_sym_p(s, evars)) {
          return xaf_node_has_bang_type_loop(rem, all_tmaps, has_ext_imp, evars, seen);
        } else {
          return true;
        }
      } else if ((!al_is_null(tps)) && al_has(tps, s)) {
        return xaf_node_has_bang_type_loop(rem, all_tmaps, has_ext_imp, evars, seen);
      } else if ((!al_is_null(tmap)) && al_has(tmap, s)) {
        const auto ent = al_get(tmap, s);
        if (al_truthy(xaf_nominal_entry_p(ent)) || (al_len(al_at_c<0>(ent)) > int64_t{0})) {
          return xaf_node_has_bang_type_loop(rem, all_tmaps, has_ext_imp, evars, seen);
        } else {
          const auto eowner = al_at_c<2>(ent);
          const auto ckey = al_cat(al_str(al_len(eowner)), ":", eowner, ":", al_at_c<3>(ent));
          if (al_has(seen, ckey)) {
            return xaf_node_has_bang_type_loop(rem, all_tmaps, has_ext_imp, evars, seen);
          } else {
            const auto ntmap = al_if(al_is_null(all_tmaps), [&]() { return tmap; }, [&]() { return al_map_get_or(all_tmaps, eowner, tmap); });
            return xaf_node_has_bang_type_loop(
              al_cons(std::vector<AlVal>{al_at_c<1>(ent), ntmap, al_at_c<0>(ent), top_p}, rem),
              all_tmaps,
              has_ext_imp,
              evars,
              al_put(seen, ckey, true)
            );
          }
        }
      } else if (al_truthy(top_p) && al_truthy(has_ext_imp) && (!al_truthy(xaf_is_builtin_type_name_p(s)))) {
        return true;
      } else {
        return xaf_node_has_bang_type_loop(rem, all_tmaps, has_ext_imp, evars, seen);
      }
    } else if (al_eq(k, al_sym("list"))) {
      const auto items = al_at_c<1>(nd);
      if (al_is_null(items)) {
        return xaf_node_has_bang_type_loop(rem, all_tmaps, has_ext_imp, evars, seen);
      } else {
        const auto hd_nd = xaf_item_node(al_head(items));
        const auto args = al_tail(items);
        if (!al_truthy(xaf_is_sym_node(hd_nd))) {
          return xaf_node_has_bang_type_loop(
            xaf_push_type_items(items, tmap, tps, nullptr, rem),
            all_tmaps,
            has_ext_imp,
            evars,
            seen
          );
        } else {
          const auto hs = al_at_c<2>(hd_nd);
          if (al_truthy(xaf_bang_type_sym_p(hs))) {
            return true;
          } else if (al_equal(hs, "struct") ||
            al_equal(hs, "fn") ||
            al_equal(hs, "function") ||
            al_equal(hs, "quote")) {
            return xaf_node_has_bang_type_loop(rem, all_tmaps, has_ext_imp, evars, seen);
          } else if (al_truthy(xaf_is_refinement_type_p(nd, tmap))) {
            return xaf_node_has_bang_type_loop(
              al_cons(std::vector<AlVal>{hd_nd, tmap, tps, top_p}, rem),
              all_tmaps,
              has_ext_imp,
              evars,
              seen
            );
          } else if ((!((!al_is_null(tps)) && al_has(tps, hs))) && (!al_is_null(tmap)) && al_has(tmap, hs)) {
            const auto ent = al_get(tmap, hs);
            if (al_truthy(xaf_nominal_entry_p(ent))) {
              return xaf_node_has_bang_type_loop(
                xaf_push_type_items(args, tmap, tps, nullptr, rem),
                all_tmaps,
                has_ext_imp,
                evars,
                seen
              );
            } else {
              const auto etps = al_at_c<0>(ent);
              const auto ebody = al_at_c<1>(ent);
              const auto eowner = al_at_c<2>(ent);
              const auto ntmap = al_if(al_is_null(all_tmaps), [&]() { return tmap; }, [&]() { return al_map_get_or(all_tmaps, eowner, tmap); });
              const auto arg_top = al_and(top_p, [&]() -> AlVal { return xaf_type_alias_arg_top_p(ebody, etps, ntmap); });
              const auto rem1 = xaf_push_type_items(args, tmap, tps, arg_top, rem);
              const auto ckey = al_cat(al_str(al_len(eowner)), ":", eowner, ":", al_at_c<3>(ent));
              if (al_has(seen, ckey)) {
                return xaf_node_has_bang_type_loop(rem1, all_tmaps, has_ext_imp, evars, seen);
              } else {
                return xaf_node_has_bang_type_loop(
                  al_cons(std::vector<AlVal>{ebody, ntmap, etps, top_p}, rem1),
                  all_tmaps,
                  has_ext_imp,
                  evars,
                  al_put(seen, ckey, true)
                );
              }
            }
          } else if (al_truthy(top_p) &&
            al_truthy(has_ext_imp) &&
            (!((!al_is_null(tps)) && al_has(tps, hs))) &&
            (!al_truthy(xaf_is_builtin_type_name_p(hs)))) {
            return true;
          } else {
            return xaf_node_has_bang_type_loop(
              xaf_push_type_items(
                args,
                tmap,
                tps,
                al_if(al_equal(hs, "or"), [&]() { return top_p; }, [&]() { return nullptr; }),
                rem
              ),
              all_tmaps,
              has_ext_imp,
              evars,
              seen
            );
          }
        }
      }
    } else {
      return xaf_node_has_bang_type_loop(rem, all_tmaps, has_ext_imp, evars, seen);
    }
  }
}

/// Walk the CST list spines to find uniqueness annotations or imports without a work cell per token.
// local
[[nodiscard]] bool xaf_items_have_uq_or_imp_loop(std::vector<std::vector<AlVal>> items, std::vector<std::vector<std::vector<AlVal>>> stack) {
  if (al_list_empty(items)) {
    return (al_is_pair(stack) && xaf_items_have_uq_or_imp_loop(al_head(stack), al_tail(stack)));
  } else {
    const auto nd = xaf_item_node(al_head(items));
    const auto rest = al_tail(items);
    const auto kind = al_at_c<0>(nd);
    if (al_eq(kind, al_sym("list"))) {
      const auto children = al_at_c<1>(nd);
      if (al_is_null(children)) {
        return xaf_items_have_uq_or_imp_loop(rest, stack);
      } else if (al_equal(xaf_sym_low(xaf_item_node(al_head(children))), "import")) {
        return true;
      } else {
        return xaf_items_have_uq_or_imp_loop(
          children,
          al_if(al_list_empty(rest), [&]() { return stack; }, [&]() { return al_cons(rest, stack); })
        );
      }
    } else if (al_eq(kind, al_sym("atom")) &&
      al_truthy(al_at_c<6>(nd)) &&
      al_truthy([&]() -> AlVal {
        const auto name = al_at_c<2>(nd);
        return ((al_len(name) > int64_t{1}) &&
          (al_at_c<0>(name) == int64_t{33}) &&
          (!al_truthy(xaf_cap_sym_p(name))));
      }())) {
      return true;
    } else {
      return xaf_items_have_uq_or_imp_loop(rest, stack);
    }
  }
}

/// Check whether a typed binding or parameter carries (directly or via `(type ...)` aliases) a unique `!Type` annotation.
[[nodiscard]] AlVal xaf_lhs_is_uniq_p(auto lhs_nd, auto bmap) {
  return al_and(
    al_eq(al_at_c<0>(lhs_nd), al_sym("list")),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(al_at_c<1>(lhs_nd)),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(al_tail(al_at_c<1>(lhs_nd))),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                const auto tmap = al_if(al_is_null(bmap), [&]() { return nullptr; }, [&]() { return al_get(bmap, "__xaf_types__"); });
                const auto all_tmaps = al_if(al_is_null(bmap), [&]() { return nullptr; }, [&]() { return al_get(bmap, "__xaf_mtypes__"); });
                const auto fn_tps = al_if(al_is_null(bmap), [&]() { return nullptr; }, [&]() { return al_get(bmap, "__xaf_fn_tparams__"); });
                const auto evars = al_if(al_is_null(bmap), [&]() { return nullptr; }, [&]() { return al_get(bmap, "__xaf_evars__"); });
                const auto has_ext = ((!al_is_null(bmap)) &&
                  (!(al_is_null(al_map_get_or(bmap, al_sym("__xaf_ext_imp__"), nullptr)))));
                return xaf_node_has_bang_type_loop(
                  al_list(
                    std::vector<AlVal>{
                      xaf_item_node(al_head(al_tail(al_at_c<1>(lhs_nd)))),
                      tmap,
                      fn_tps,
                      true,
                    }
                  ),
                  all_tmaps,
                  has_ext,
                  evars,
                  AlMap{}
                );
              }();
            }
          );
        }
      );
    }
  );
}

/// Record function/lambda/bind parameter names (tagging unique `!Type` and Wave-T18 `&` borrow params like unique ones,
/// so no `->>` fold threads through them, and skipping `&rest`) in the lexical scope map.
[[nodiscard]] AlVal xaf_bind_params_map(auto pitems, auto bmap) {
  if (al_is_null(pitems)) {
    return bmap;
  } else {
    const auto pn = xaf_item_node(al_head(pitems));
    if (al_truthy(xaf_is_sym_node(pn))) {
      const auto s = al_at_c<2>(pn);
      return xaf_bind_params_map(
        al_tail(pitems),
        al_if(al_equal(s, "&rest"), [&]() { return bmap; }, [&]() { return al_put(bmap, s, true); })
      );
    } else if (al_eq(al_at_c<0>(pn), al_sym("list")) &&
      al_is_pair(al_at_c<1>(pn)) &&
      al_truthy(xaf_is_sym_node(xaf_item_node(al_head(al_at_c<1>(pn)))))) {
      const auto nm = al_at_c<2>(xaf_item_node(al_head(al_at_c<1>(pn))));
      if (al_equal(nm, "&rest")) {
        return xaf_bind_params_map(al_tail(pitems), bmap);
      } else {
        const auto tag = al_if((al_truthy(xaf_lhs_is_uniq_p(pn, bmap)) || xaf_t18c_bor_param_p(pn)), [&]() { return al_sym("uniq"); }, [&]() { return true; });
        return xaf_bind_params_map(al_tail(pitems), al_put(bmap, nm, tag));
      }
    } else {
      return xaf_bind_params_map(al_tail(pitems), bmap);
    }
  }
}

/// Record let-binding LHS names (tagging unique `!Type` bindings) in the lexical scope map.
[[nodiscard]] AlVal xaf_bind_let_bnds_map(auto bitems, auto bmap) {
  if (al_is_null(bitems)) {
    return bmap;
  } else {
    const auto bnd = xaf_item_node(al_head(bitems));
    const auto nm = xaf_bnd_lhs_sym(bnd);
    if (al_is_null(nm)) {
      return xaf_bind_let_bnds_map(al_tail(bitems), bmap);
    } else {
      const auto lhs_nd = xaf_item_node(al_head(al_at_c<1>(bnd)));
      const auto tag = al_if(al_truthy(xaf_lhs_is_uniq_p(lhs_nd, bmap)), [&]() { return al_sym("uniq"); }, [&]() { return true; });
      return xaf_bind_let_bnds_map(al_tail(bitems), al_put(bmap, nm, tag));
    }
  }
}

/// Record let-binding LHS names as shadowed in the lexical scope map.
[[nodiscard]] AlVal xaf_bind_bnds_map(auto bitems, auto bmap) {
  if (al_is_null(bitems)) {
    return bmap;
  } else {
    const auto nm = xaf_bnd_lhs_sym(xaf_item_node(al_head(bitems)));
    return xaf_bind_bnds_map(
      al_tail(bitems),
      al_if(al_is_null(nm), [&]() { return bmap; }, [&]() { return al_put(bmap, nm, true); })
    );
  }
}

/// Filter blank-line entries out of trivia lists, retaining only actual comment entries.
[[nodiscard]] AlVal xaf_strip_blank_triv(auto triv, auto acc) {
  if (al_is_null(triv)) {
    return al_reverse(acc);
  } else if (al_eq(al_head(al_head(triv)), al_sym("cmt"))) {
    return xaf_strip_blank_triv(al_tail(triv), al_cons(al_head(triv), acc));
  } else {
    return xaf_strip_blank_triv(al_tail(triv), acc);
  }
}

/// Attach relocated comments to the front of a CST item's leading trivia so comments survive rewrites.
[[nodiscard]] AlVal xaf_prepend_triv_to_item(auto extra, auto it) {
  if (al_is_null(extra)) {
    return it;
  } else {
    return xaf_mk_item(xaf_append(extra, xaf_item_triv(it)), xaf_item_node(it), xaf_item_eol(it));
  }
}

/// Collect both leading and EOL comments from an absorbed wrapper item for lossless relocation.
[[nodiscard]] AlVal xaf_item_extra_cmts(auto it) {
  const auto lead = xaf_strip_blank_triv(xaf_item_triv(it), nullptr);
  const auto eol = xaf_item_eol(it);
  if (al_len(eol) > int64_t{0}) {
    return xaf_append(lead, al_list(al_cons(al_sym("cmt"), eol)));
  } else {
    return lead;
  }
}

/// Create a synthetic symbol CST item with no trivia for newly synthesized form heads.
[[nodiscard]] AlVal xaf_mk_sym_item(auto name) {
  return xaf_mk_item(
    nullptr,
    std::vector<AlVal>{
      al_sym("atom"),
      name,
      al_string_downcase(name),
      int64_t{-1},
      int64_t{-1},
      int64_t{-1},
      true,
    },
    ""
  );
}

/// Create a synthetic list CST node (start=-1) that will be formatted by the emitter.
[[nodiscard]] AlVal xaf_mk_list_node(auto items, auto trail) {
  return std::vector<AlVal>{al_sym("list"), items, trail, int64_t{-1}, int64_t{-1}, int64_t{-1}};
}

/// Create a synthetic type-position singleton `(or ...)` list node tagged for 88-column layout.
[[nodiscard]] AlVal xaf_mk_type_or_node(auto items, auto trail) {
  return std::vector<AlVal>{
    al_sym("list"),
    items,
    trail,
    int64_t{-1},
    int64_t{-1},
    int64_t{-1},
    al_sym("type-or"),
  };
}

/// Split a non-empty list into its leading prefix elements and its final element.
template <typename A = AlVal>
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_split_last_loop(std::vector<A> xs, std::vector<A> acc) {
  if (al_list_empty(al_tail(xs))) {
    return std::make_tuple(al_reverse(acc), al_head(xs));
  } else {
    return xaf_split_last_loop(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Check whether a CST item carries any leading or end-of-line comments.
[[nodiscard]] bool xaf_item_has_cmts_p(std::vector<AlVal> it) {
  return ((!(al_is_null(xaf_strip_blank_triv(xaf_item_triv(it), nullptr)))) ||
    (al_len(xaf_item_eol(it)) > int64_t{0}));
}

/// Check whether any item in a list carries comments that would be lost or reordered by a rewrite.
[[nodiscard]] bool xaf_items_have_cmts_p(std::vector<std::vector<AlVal>> items) {
  return xaf_any_p(items, xaf_item_has_cmts_p);
}

/// Match call (fn a1 ... ak target) or nested pure-arg (fn1 a... (fn2 b... target))
/// where target does not occur in intermediate args and comments will not be dropped/reordered.
/// Returns (values t step-pairs-list) in execution order, or (values nil nil).
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_match_thread_step(auto nd, auto target, auto allow_unwrap, auto bound) {
  if ((!(al_eq(al_at_c<0>(nd), al_sym("list")))) ||
    (!(al_is_null(xaf_strip_blank_triv(al_at_c<2>(nd), nullptr))))) {
    return std::make_tuple(nullptr, nullptr);
  } else {
    const auto items = al_at_c<1>(nd);
    if (al_is_null(items) || al_is_null(al_tail(items))) {
      return std::make_tuple(nullptr, nullptr);
    } else {
      const auto hd_it = al_head(items);
      const auto hd_nd = xaf_item_node(hd_it);
      const auto hn = xaf_sym_low(hd_nd);
      if (al_is_null(hn) ||
        al_equal(hn, target) ||
        al_truthy(xaf_thread_bad_head_p(hn)) ||
        al_truthy(xaf_is_user_mac_p(hn, bound)) ||
        xaf_has_kw_arg_p(al_tail(items)) ||
        xaf_item_has_cmts_p(hd_it)) {
        return std::make_tuple(nullptr, nullptr);
      } else {
        const auto [mid, last_it] = xaf_split_last_loop(al_tail(items), {});
        const auto last_nd = xaf_item_node(last_it);
        if (al_truthy(xaf_items_mention_sym(mid, target)) ||
          al_truthy(xaf_items_have_user_mac_call_p(mid, bound)) ||
          xaf_item_has_cmts_p(last_it)) {
          return std::make_tuple(nullptr, nullptr);
        } else if (al_truthy(xaf_is_sym_node(last_nd)) && al_equal(al_at_c<2>(last_nd), target)) {
          const auto step_nd = al_if(al_is_null(mid), [&]() { return hd_nd; }, [&]() { return xaf_mk_list_node(al_cons(xaf_mk_item(nullptr, hd_nd, ""), mid), nullptr); });
          return std::make_tuple(true, al_list(al_cons(nullptr, step_nd)));
        } else if (al_truthy(allow_unwrap) &&
          (!(al_equal(hn, "f64-vec-axpy"))) &&
          al_eq(al_at_c<0>(last_nd), al_sym("list")) &&
          xaf_all_pure_atoms_p(mid) &&
          (!xaf_items_have_cmts_p(mid))) {
          const auto [ok, inner_pairs] = xaf_match_thread_step(last_nd, target, allow_unwrap, bound);
          if (al_is_null(ok)) {
            return std::make_tuple(nullptr, nullptr);
          } else {
            const auto step_nd = al_if(al_is_null(mid), [&]() { return hd_nd; }, [&]() { return xaf_mk_list_node(al_cons(xaf_mk_item(nullptr, hd_nd, ""), mid), nullptr); });
            return std::make_tuple(true, xaf_append(inner_pairs, al_list(al_cons(nullptr, step_nd))));
          }
        } else {
          return std::make_tuple(nullptr, nullptr);
        }
      }
    }
  }
}

/// Convert matched thread-step nodes into CST items, attaching absorbed leading and EOL comments.
[[nodiscard]] AlVal xaf_pairs_to_step_items(auto pairs, auto lead_cmts, auto tail_eol, auto firstp, auto acc) {
  if (al_is_null(pairs)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(pairs);
    const auto extra = al_head(p);
    const auto nd = al_tail(p);
    const auto triv = al_if(al_truthy(firstp), [&]() { return xaf_append(lead_cmts, extra); }, [&]() { return extra; });
    const auto eol = al_if(al_is_null(al_tail(pairs)), [&]() { return tail_eol; }, [&]() { return ""; });
    const auto it = xaf_mk_item(triv, nd, eol);
    return xaf_pairs_to_step_items(al_tail(pairs), lead_cmts, tail_eol, nullptr, al_cons(it, acc));
  }
}

/// Walk bindings backwards from body to find longest sound thread-last suffix.
/// rbitems: reversed list of binding items (b_N, b_{N-1}, ...)
/// cur-step-items: accumulated step items (in forward order)
/// absorbed: number of bindings absorbed so far
/// Returns (values prefix-bitems-rev init-item steps-items absorbed-cnt)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xaf_thread_suffix_loop(auto rbitems, auto cur_var, auto cur_step_items, auto absorbed, auto allow_unwrap, auto bound) {
  if (al_is_null(rbitems)) {
    return std::make_tuple(nullptr, nullptr, cur_step_items, absorbed);
  } else {
    const auto bi = al_head(rbitems);
    const auto bnd = xaf_item_node(bi);
    const auto vnm = xaf_bnd_plain_sym(bnd);
    if (al_is_null(vnm) || (!(al_equal(vnm, cur_var)))) {
      return std::make_tuple(rbitems, nullptr, cur_step_items, absorbed);
    } else {
      const auto lhs_it = al_head(al_at_c<1>(bnd));
      const auto rhs_it = xaf_bnd_rhs_item(bnd);
      const auto rhs_nd = xaf_item_node(rhs_it);
      const auto rem_rb = al_tail(rbitems);
      const auto b_pre = xaf_append(
        xaf_strip_blank_triv(xaf_item_triv(bi), nullptr),
        xaf_item_extra_cmts(lhs_it)
      );
      const auto b_post = xaf_append(
        xaf_strip_blank_triv(al_at_c<2>(bnd), nullptr),
        al_if((al_len(xaf_item_eol(bi)) > int64_t{0}), [&]() { return al_list(al_cons(al_sym("cmt"), xaf_item_eol(bi))); }, [&]() { return nullptr; })
      );
      const auto steps_post = al_if((al_is_pair(cur_step_items) && (!al_list_empty(b_post))), [&]() { return al_cons(xaf_prepend_triv_to_item(b_post, al_head(cur_step_items)), al_tail(cur_step_items)); }, [&]() { return cur_step_items; });
      if (al_is_null(rem_rb)) {
        return std::make_tuple(nullptr, xaf_prepend_triv_to_item(b_pre, rhs_it), steps_post, al_fx_add(absorbed, int64_t{1}));
      } else {
        const auto prev_bnd = xaf_item_node(al_head(rem_rb));
        const auto prev_var = xaf_bnd_plain_sym(prev_bnd);
        if (al_is_null(prev_var)) {
          return std::make_tuple(rem_rb, xaf_prepend_triv_to_item(b_pre, rhs_it), steps_post, al_fx_add(absorbed, int64_t{1}));
        } else {
          const auto [ok, st_pairs] = xaf_match_thread_step(rhs_nd, prev_var, allow_unwrap, bound);
          if (al_is_null(ok) ||
            ((!(al_equal(prev_var, cur_var))) &&
              (al_truthy(xaf_items_mention_sym(steps_post, prev_var)) ||
                al_truthy(xaf_items_have_user_mac_call_p(steps_post, bound))))) {
            return std::make_tuple(rem_rb, xaf_prepend_triv_to_item(b_pre, rhs_it), steps_post, al_fx_add(absorbed, int64_t{1}));
          } else {
            const auto lead = xaf_append(b_pre, xaf_strip_blank_triv(xaf_item_triv(rhs_it), nullptr));
            const auto new_its = xaf_pairs_to_step_items(st_pairs, lead, xaf_item_eol(rhs_it), true, nullptr);
            return xaf_thread_suffix_loop(
              rem_rb,
              prev_var,
              xaf_append(new_its, steps_post),
              al_fx_add(absorbed, int64_t{1}),
              allow_unwrap,
              bound
            );
          }
        }
      }
    }
  }
}

/// Return the peelable leaf symbol key if an initial call peels safely to a non-unique symbol
/// without reordering side effects, borrows, or comments; otherwise nil.
[[nodiscard]] AlVal xaf_peel_leaf_safe_sym(auto nd, auto bound) {
  if (al_truthy(xaf_is_sym_node(nd))) {
    const auto s = al_at_c<2>(nd);
    if (al_eq(al_get(bound, s), al_sym("uniq"))) {
      return nullptr;
    } else {
      return s;
    }
  } else if (al_eq(al_at_c<0>(nd), al_sym("list")) &&
    al_is_null(xaf_strip_blank_triv(al_at_c<2>(nd), nullptr)) &&
    al_is_pair(al_at_c<1>(nd)) &&
    al_is_pair(al_tail(al_at_c<1>(nd)))) {
    const auto items = al_at_c<1>(nd);
    const auto hd_it = al_head(items);
    const auto hn = xaf_sym_low(xaf_item_node(hd_it));
    if (al_is_null(hn) ||
      al_equal(hn, "f64-vec-axpy") ||
      al_truthy(xaf_thread_bad_head_p(hn)) ||
      al_truthy(xaf_is_user_mac_p(hn, bound)) ||
      xaf_has_kw_arg_p(al_tail(items)) ||
      xaf_item_has_cmts_p(hd_it)) {
      return nullptr;
    } else {
      const auto [mid, last_it] = xaf_split_last_loop(al_tail(items), {});
      if (xaf_all_pure_atoms_p(mid) &&
        (!xaf_items_have_cmts_p(mid)) &&
        (!xaf_item_has_cmts_p(last_it))) {
        const auto leaf = xaf_peel_leaf_safe_sym(xaf_item_node(last_it), bound);
        if ((!al_is_null(leaf)) && (!(al_truthy(xaf_items_mention_sym(mid, leaf))))) {
          return leaf;
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }
  } else {
    return nullptr;
  }
}

/// Optionally peel init-item = (fn a1 ... ak init0) -> init0 + (fn a1 ... ak)
/// recursively while evaluation order, borrow/consume order, comment order, and !T uniqueness are preserved.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_maybe_peel_init(auto init_it, auto steps, auto bound, auto allow_nested) {
  const auto nd = xaf_item_node(init_it);
  if ((!(al_eq(al_at_c<0>(nd), al_sym("list")))) ||
    (!(al_is_null(xaf_strip_blank_triv(al_at_c<2>(nd), nullptr))))) {
    return std::make_tuple(init_it, steps);
  } else {
    const auto items = al_at_c<1>(nd);
    if (al_is_null(items) || al_is_null(al_tail(items))) {
      return std::make_tuple(init_it, steps);
    } else {
      const auto hd_it = al_head(items);
      const auto hd_nd = xaf_item_node(hd_it);
      const auto hn = xaf_sym_low(hd_nd);
      if (al_is_null(hn) ||
        al_equal(hn, "f64-vec-axpy") ||
        al_truthy(xaf_thread_bad_head_p(hn)) ||
        al_truthy(xaf_is_user_mac_p(hn, bound)) ||
        xaf_has_kw_arg_p(al_tail(items)) ||
        xaf_item_has_cmts_p(hd_it)) {
        return std::make_tuple(init_it, steps);
      } else {
        const auto [mid, last_it] = xaf_split_last_loop(al_tail(items), {});
        const auto last_nd = xaf_item_node(last_it);
        const auto ok_sym = al_and(
          xaf_is_sym_node(last_nd),
          [&]() -> AlVal {
            return ((!(al_eq(al_get(bound, al_at_c<2>(last_nd)), al_sym("uniq")))) &&
              (!(al_truthy(xaf_items_mention_sym(mid, al_at_c<2>(last_nd))))) &&
              (!(al_truthy(xaf_items_have_user_mac_call_p(mid, bound)))));
          }
        );
        const auto nest_leaf = [&]() -> AlVal {
          if (al_truthy(allow_nested) &&
            al_eq(al_at_c<0>(last_nd), al_sym("list")) &&
            xaf_all_pure_atoms_p(mid)) {
            return xaf_peel_leaf_safe_sym(last_nd, bound);
          } else {
            return nullptr;
          }
        }();
        const auto ok_nest = ((!al_is_null(nest_leaf)) && (!(al_truthy(xaf_items_mention_sym(mid, nest_leaf)))));
        if ((al_truthy(ok_sym) || al_truthy(ok_nest)) &&
          (!xaf_item_has_cmts_p(last_it)) &&
          (!xaf_items_have_cmts_p(mid))) {
          const auto init_cmts = xaf_strip_blank_triv(xaf_item_triv(init_it), nullptr);
          const auto st_nd = al_if(al_is_null(mid), [&]() { return hd_nd; }, [&]() { return xaf_mk_list_node(al_cons(xaf_mk_item(nullptr, hd_nd, ""), mid), nullptr); });
          const auto st_it = xaf_mk_item(nullptr, st_nd, xaf_item_eol(init_it));
          const auto new_init = xaf_mk_item(init_cmts, last_nd, "");
          return xaf_maybe_peel_init(new_init, al_cons(st_it, steps), bound, allow_nested);
        } else {
          return std::make_tuple(init_it, steps);
        }
      }
    }
  }
}

/// Match body against last-var: either a normal call (fn ... last-var) OR an existing (->> init s1 ...)
/// where init is last-var (or matches last-var) and last-var does not occur in s1...
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_match_thread_body(auto body_it, auto last_var, auto allow_unwrap, auto bound) {
  const auto bnd = xaf_item_node(body_it);
  if (al_equal(xaf_list_head_low(bnd), "->>") &&
    al_is_pair(al_tail(al_at_c<1>(bnd))) &&
    (!xaf_item_has_cmts_p(al_head(al_at_c<1>(bnd))))) {
    const auto args = al_tail(al_at_c<1>(bnd));
    const auto init_it = al_head(args);
    const auto init_nd = xaf_item_node(init_it);
    const auto steps = al_tail(args);
    const auto blead = xaf_strip_blank_triv(xaf_item_triv(body_it), nullptr);
    const auto beol = al_if((al_len(xaf_item_eol(body_it)) > int64_t{0}), [&]() { return al_list(al_cons(al_sym("cmt"), xaf_item_eol(body_it))); }, [&]() { return nullptr; });
    const auto btr = xaf_append(xaf_strip_blank_triv(al_at_c<2>(bnd), nullptr), beol);
    if (al_truthy(xaf_items_mention_sym(steps, last_var)) ||
      al_truthy(xaf_items_have_user_mac_call_p(steps, bound))) {
      return std::make_tuple(nullptr, nullptr, nullptr);
    } else if (al_truthy(xaf_is_sym_node(init_nd)) &&
      al_equal(al_at_c<2>(init_nd), last_var) &&
      al_is_pair(steps)) {
      const auto icmts = xaf_append(blead, xaf_item_extra_cmts(init_it));
      const auto steps2 = al_cons(xaf_prepend_triv_to_item(icmts, al_head(steps)), al_tail(steps));
      return std::make_tuple(true, steps2, btr);
    } else {
      const auto [ok, bpairs] = xaf_match_thread_step(init_nd, last_var, allow_unwrap, bound);
      if (al_is_null(ok)) {
        return std::make_tuple(nullptr, nullptr, nullptr);
      } else {
        const auto ilead = xaf_append(blead, xaf_strip_blank_triv(xaf_item_triv(init_it), nullptr));
        const auto psteps = xaf_pairs_to_step_items(bpairs, ilead, xaf_item_eol(init_it), true, nullptr);
        return std::make_tuple(true, xaf_append(psteps, steps), btr);
      }
    }
  } else {
    const auto [ok, bpairs] = xaf_match_thread_step(bnd, last_var, allow_unwrap, bound);
    if (al_is_null(ok)) {
      return std::make_tuple(nullptr, nullptr, nullptr);
    } else {
      const auto blead = xaf_strip_blank_triv(xaf_item_triv(body_it), nullptr);
      const auto first_steps = xaf_pairs_to_step_items(bpairs, blead, xaf_item_eol(body_it), true, nullptr);
      return std::make_tuple(true, first_steps, nullptr);
    }
  }
}

/// Try turning suffix of (let* bnds-it body-it) into (->> ...)
/// Requires >= 2 chained bindings (i.e. >= 3 expressions) so trivial 1-let stays readable.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_try_thread_letstar(auto hd_it, auto bnds_it, auto body_it, auto trail, auto bound) {
  if (al_has(bound, "->>")) {
    return std::make_tuple(nullptr, nullptr);
  } else {
    const auto bnds_nd = xaf_item_node(bnds_it);
    const auto bitems = al_at_c<1>(bnds_nd);
    const auto allow_unwrap = al_is_null(al_get(bound, "__xaf_uq_file__"));
    if (al_is_null(bitems) || al_is_null(al_tail(bitems))) {
      return std::make_tuple(nullptr, nullptr);
    } else {
      const auto rbitems = al_reverse(bitems);
      const auto last_bnd = xaf_item_node(al_head(rbitems));
      const auto last_var = xaf_bnd_plain_sym(last_bnd);
      if (al_is_null(last_var)) {
        return std::make_tuple(nullptr, nullptr);
      } else {
        const auto [ok, first_steps0, btrail] = xaf_match_thread_body(body_it, last_var, allow_unwrap, bound);
        if (al_is_null(ok)) {
          return std::make_tuple(nullptr, nullptr);
        } else {
          const auto b_after = xaf_append(
            xaf_strip_blank_triv(al_at_c<2>(bnds_nd), nullptr),
            al_if((al_len(xaf_item_eol(bnds_it)) > int64_t{0}), [&]() { return al_list(al_cons(al_sym("cmt"), xaf_item_eol(bnds_it))); }, [&]() { return nullptr; })
          );
          const auto first_steps = al_if((al_is_pair(first_steps0) && (!al_list_empty(b_after))), [&]() { return al_cons(xaf_prepend_triv_to_item(b_after, al_head(first_steps0)), al_tail(first_steps0)); }, [&]() { return first_steps0; });
          const auto [rem_rb, init_it, steps, absorbed] = xaf_thread_suffix_loop(rbitems, last_var, first_steps, int64_t{0}, allow_unwrap, bound);
          if (absorbed < int64_t{2}) {
            return std::make_tuple(nullptr, nullptr);
          } else {
            const auto hd_cmts = xaf_append(
              xaf_item_extra_cmts(hd_it),
              xaf_strip_blank_triv(xaf_item_triv(bnds_it), nullptr)
            );
            const auto pfx = al_reverse(rem_rb);
            const auto init_bound = xaf_bind_let_bnds_map(pfx, bound);
            if (al_has(init_bound, "->>") ||
              ((!al_is_null(pfx)) && (!al_is_null(al_tail(pfx))) && al_has(bound, "let*"))) {
              return std::make_tuple(nullptr, nullptr);
            } else {
              const auto [init2, steps2] = xaf_maybe_peel_init(init_it, steps, init_bound, allow_unwrap);
              const auto init3 = al_if((al_is_null(pfx) && (!al_list_empty(hd_cmts))), [&]() { return xaf_prepend_triv_to_item(hd_cmts, init2); }, [&]() { return init2; });
              const auto th_nd = xaf_mk_list_node(
                al_cons(xaf_mk_sym_item("->>"), al_cons(init3, steps2)),
                xaf_append(btrail, trail)
              );
              if (al_is_null(pfx)) {
                return std::make_tuple(true, th_nd);
              } else {
                const auto hd_sym = (al_is_null(al_tail(pfx)) ? "let" : "let*");
                const auto pfx2 = al_if(al_list_empty(hd_cmts), [&]() { return pfx; }, [&]() { return al_cons(xaf_prepend_triv_to_item(hd_cmts, al_head(pfx)), al_tail(pfx)); });
                return std::make_tuple(true, xaf_mk_list_node(
                  al_list(
                    xaf_mk_sym_item(hd_sym),
                    xaf_mk_item(nullptr, xaf_mk_list_node(pfx2, nullptr), ""),
                    xaf_mk_item(nullptr, th_nd, "")
                  ),
                  nullptr
                ));
              }
            }
          }
        }
      }
    }
  }
}

/// Push CST item child nodes at `depth` onto the explicit depth-check worklist.
// local
[[nodiscard]] std::vector<AlPair> xaf_depth_push_items(std::vector<std::vector<AlVal>> items, int64_t depth, std::vector<AlPair> stk) {
  if (al_list_empty(items)) {
    return stk;
  } else {
    return xaf_depth_push_items(
      al_tail(items),
      depth,
      al_cons(al_cons(xaf_item_node(al_head(items)), depth), stk)
    );
  }
}

/// Explicit-stack O(1)-call-stack check returning true when any CST list, vec, dot, or quote nests deeper than `limit`.
// local
[[nodiscard]] bool xaf_depth_gt_loop(std::vector<AlPair> stk, int64_t limit) {
  if (al_list_empty(stk)) {
    return false;
  } else {
    const auto fr = al_head(stk);
    const auto nd = al_head(fr);
    const auto d = al_tail(fr);
    const auto rem = al_tail(stk);
    const auto k = al_at_c<0>(nd);
    if (d > limit) {
      return true;
    } else if (al_eq(k, al_sym("list")) || al_eq(k, al_sym("vec"))) {
      return xaf_depth_gt_loop(
        xaf_depth_push_items(al_at_c<1>(nd), al_fx_add(d, int64_t{1}), rem),
        limit
      );
    } else if (al_eq(k, al_sym("dot"))) {
      return xaf_depth_gt_loop(
        al_cons(al_cons(xaf_item_node(al_at_c<2>(nd)), al_fx_add(d, int64_t{1})), xaf_depth_push_items(al_at_c<1>(nd), al_fx_add(d, int64_t{1}), rem)),
        limit
      );
    } else if (al_eq(k, al_sym("quote"))) {
      return xaf_depth_gt_loop(
        al_cons(al_cons(xaf_item_node(al_at_c<2>(nd)), al_fx_add(d, int64_t{1})), rem),
        limit
      );
    } else {
      return xaf_depth_gt_loop(rem, limit);
    }
  }
}

/// Return true when CST node `nd` exceeds safe recursive transform depth `limit` without using call-stack frames.
[[nodiscard]] bool xaf_node_depth_gt_p(std::vector<AlVal> nd, int64_t limit) {
  return xaf_depth_gt_loop(std::vector<AlPair>{al_cons(nd, int64_t{0})}, limit);
}

/// Transform A: Flatten nested (let ...) / (let* ...) into a single (let* ...) in O(N) time.
/// Accumulates merged bindings in reverse (`racc-bnds`) and preserves every comment in exact source order.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_flatten_let_loop(auto cur_nd, auto racc_bnds, auto acc_trail, auto any_merged, auto bound) {
  const auto items = al_at_c<1>(cur_nd);
  const auto body = al_tail(al_tail(items));
  if (al_is_null(any_merged) &&
    (al_is_null(body) ||
      (!al_is_null(al_tail(body))) ||
      al_truthy([&]() -> AlVal {
        const auto b0_hn = xaf_list_head_low(xaf_item_node(al_head(body)));
        return (!(al_equal(b0_hn, "let") || al_equal(b0_hn, "let*")));
      }()))) {
    return std::make_tuple(nullptr, cur_nd);
  } else {
    const auto hd_it = al_head(items);
    const auto hn = xaf_sym_low(xaf_item_node(hd_it));
    const auto bnds_it = al_head(al_tail(items));
    const auto bnds_nd = xaf_item_node(bnds_it);
    const auto cur_trail = xaf_strip_blank_triv(al_at_c<2>(cur_nd), nullptr);
    if ((!(al_eq(al_at_c<0>(bnds_nd), al_sym("list")))) ||
      al_is_null(body) ||
      (!xaf_all_bnds_valid_p(al_at_c<1>(bnds_nd)))) {
      return std::make_tuple(nullptr, cur_nd);
    } else {
      const auto bitems = al_at_c<1>(bnds_nd);
      const auto is_let = al_equal(hn, "let");
      const auto seq_ok = al_if(al_truthy(is_let), [&]() { return xaf_par_let_seq_safe_p(bitems, bound); }, [&]() { return true; });
      if (al_is_null(any_merged) && (!al_truthy(seq_ok))) {
        return std::make_tuple(nullptr, cur_nd);
      } else {
        const auto pre_bnds = xaf_append(
          xaf_item_extra_cmts(hd_it),
          xaf_strip_blank_triv(xaf_item_triv(bnds_it), nullptr)
        );
        const auto bitems2 = al_if((al_is_pair(bitems) && (!al_list_empty(pre_bnds))), [&]() { return al_cons(xaf_prepend_triv_to_item(pre_bnds, al_head(bitems)), al_tail(bitems)); }, [&]() { return bitems; });
        const auto nacc = xaf_rev_append(bitems2, racc_bnds);
        const auto after_bnds0 = xaf_append(
          al_if(al_is_null(bitems), [&]() { return pre_bnds; }, [&]() { return nullptr; }),
          xaf_strip_blank_triv(al_at_c<2>(bnds_nd), nullptr)
        );
        const auto after_bnds = al_if((al_len(xaf_item_eol(bnds_it)) > int64_t{0}), [&]() { return xaf_append(after_bnds0, al_list(al_cons(al_sym("cmt"), xaf_item_eol(bnds_it)))); }, [&]() { return after_bnds0; });
        const auto ntrail = xaf_append(cur_trail, acc_trail);
        if (al_is_null(al_tail(body))) {
          const auto b0_it = al_head(body);
          const auto b0_nd = xaf_item_node(b0_it);
          const auto b0_hn = xaf_list_head_low(b0_nd);
          if ((al_equal(b0_hn, "let") || al_equal(b0_hn, "let*")) &&
            (xaf_list_len(al_at_c<1>(b0_nd)) >= int64_t{3}) &&
            al_truthy([&]() -> AlVal {
              const auto ib = xaf_item_node(al_head(al_tail(al_at_c<1>(b0_nd))));
              return al_and(
                al_eq(al_at_c<0>(ib), al_sym("list")),
                [&]() -> AlVal {
                  return al_and(
                    xaf_all_bnds_valid_p(al_at_c<1>(ib)),
                    [&]() -> AlVal {
                      return al_or(
                        al_equal(b0_hn, "let*"),
                        [&]() -> AlVal {
                          return xaf_par_let_seq_safe_p(al_at_c<1>(ib), bound);
                        }
                      );
                    }
                  );
                }
              );
            }())) {
            const auto b0_lead = xaf_append(after_bnds, xaf_strip_blank_triv(xaf_item_triv(b0_it), nullptr));
            const auto b0_eol = al_if((al_len(xaf_item_eol(b0_it)) > int64_t{0}), [&]() { return al_list(al_cons(al_sym("cmt"), xaf_item_eol(b0_it))); }, [&]() { return nullptr; });
            const auto iitems = al_at_c<1>(b0_nd);
            const auto ihd_it = xaf_prepend_triv_to_item(b0_lead, al_head(iitems));
            const auto next_nd = xaf_mk_list_node(al_cons(ihd_it, al_tail(iitems)), al_at_c<2>(b0_nd));
            return xaf_flatten_let_loop(next_nd, nacc, xaf_append(b0_eol, ntrail), true, bound);
          } else if (al_truthy(any_merged)) {
            const auto body2 = al_if(al_list_empty(after_bnds), [&]() { return body; }, [&]() { return al_cons(xaf_prepend_triv_to_item(after_bnds, al_head(body)), al_tail(body)); });
            return std::make_tuple(true, xaf_mk_list_node(
              al_cons(xaf_mk_sym_item("let*"), al_cons(xaf_mk_item(nullptr, xaf_mk_list_node(al_reverse(nacc), nullptr), ""), body2)),
              ntrail
            ));
          } else {
            return std::make_tuple(nullptr, cur_nd);
          }
        } else if (al_truthy(any_merged)) {
          const auto body2 = al_if(al_list_empty(after_bnds), [&]() { return body; }, [&]() { return al_cons(xaf_prepend_triv_to_item(after_bnds, al_head(body)), al_tail(body)); });
          return std::make_tuple(true, xaf_mk_list_node(
            al_cons(xaf_mk_sym_item("let*"), al_cons(xaf_mk_item(nullptr, xaf_mk_list_node(al_reverse(nacc), nullptr), ""), body2)),
            ntrail
          ));
        } else {
          return std::make_tuple(nullptr, cur_nd);
        }
      }
    }
  }
}

/// Transform C: Nested else-if chains -> (cond ...)
/// Reject `t`/`else`/`otherwise` as `if` tests when building `cond` so default clauses aren't misread.
[[nodiscard]] AlVal xaf_cond_test_safe_p(auto tst_nd) {
  const auto low = xaf_sym_low(tst_nd);
  return (!(al_equal(low, "t") || al_equal(low, "else") || al_equal(low, "otherwise")));
}

/// Flatten a right-nested chain of 3-arg `if` forms (and trailing `cond`) into `cond` clauses while preserving comments.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_collect_elseif_loop(auto cur_nd, auto acc_cls, auto acc_trail) {
  const auto hn = xaf_list_head_low(al_narrow<std::vector<AlVal>>(cur_nd));
  if (al_equal(hn, "if") && (xaf_list_len(al_at_c<1>(cur_nd)) == int64_t{4})) {
    const auto items = al_at_c<1>(cur_nd);
    const auto hd_it = al_head(items);
    const auto tst_it = al_head(al_tail(items));
    const auto thn_it = al_nth(int64_t{2}, items);
    const auto els_it = al_nth(int64_t{3}, items);
    if (!al_truthy(xaf_cond_test_safe_p(xaf_item_node(tst_it)))) {
      return std::make_tuple(al_reverse(acc_cls), xaf_mk_item(nullptr, cur_nd, ""), acc_trail);
    } else {
      const auto cl_lead = xaf_append(
        xaf_item_extra_cmts(hd_it),
        xaf_strip_blank_triv(xaf_item_triv(tst_it), nullptr)
      );
      const auto cl_nd = xaf_mk_list_node(
        al_list(xaf_mk_item(nullptr, xaf_item_node(tst_it), xaf_item_eol(tst_it)), thn_it),
        nullptr
      );
      const auto cl_it = xaf_mk_item(cl_lead, cl_nd, "");
      const auto els_cmts = xaf_strip_blank_triv(xaf_item_triv(els_it), nullptr);
      const auto els_eol = al_if((al_len(xaf_item_eol(els_it)) > int64_t{0}), [&]() { return al_list(al_cons(al_sym("cmt"), xaf_item_eol(els_it))); }, [&]() { return nullptr; });
      const auto els_nd = xaf_item_node(els_it);
      const auto cur_tr = xaf_strip_blank_triv(al_at_c<2>(cur_nd), nullptr);
      const auto ntrail = xaf_append(cur_tr, acc_trail);
      if (al_equal(xaf_list_head_low(els_nd), "if") &&
        (xaf_list_len(al_at_c<1>(els_nd)) == int64_t{4}) &&
        al_truthy(xaf_cond_test_safe_p(xaf_item_node(al_head(al_tail(al_at_c<1>(els_nd))))))) {
        const auto eitems = al_at_c<1>(els_nd);
        const auto ehd = xaf_prepend_triv_to_item(els_cmts, al_head(eitems));
        const auto nxt = xaf_mk_list_node(al_cons(ehd, al_tail(eitems)), al_at_c<2>(els_nd));
        return xaf_collect_elseif_loop(nxt, al_cons(cl_it, acc_cls), xaf_append(els_eol, ntrail));
      } else if (al_equal(xaf_list_head_low(els_nd), "cond") && al_is_pair(al_tail(al_at_c<1>(els_nd)))) {
        const auto icls = al_tail(al_at_c<1>(els_nd));
        const auto ihd_cmts = xaf_append(els_cmts, xaf_item_extra_cmts(al_head(al_at_c<1>(els_nd))));
        const auto icls2 = al_if(al_list_empty(ihd_cmts), [&]() { return icls; }, [&]() { return al_cons(xaf_prepend_triv_to_item(ihd_cmts, al_head(icls)), al_tail(icls)); });
        const auto all_cls = xaf_append(al_reverse(al_cons(cl_it, acc_cls)), icls2);
        const auto inner_tr = xaf_strip_blank_triv(al_at_c<2>(els_nd), nullptr);
        return std::make_tuple(all_cls, nullptr, xaf_append(inner_tr, xaf_append(els_eol, ntrail)));
      } else {
        return std::make_tuple(al_reverse(al_cons(cl_it, acc_cls)), els_it, ntrail);
      }
    }
  } else {
    return std::make_tuple(al_reverse(acc_cls), xaf_mk_item(nullptr, cur_nd, ""), acc_trail);
  }
}

/// Transform C: rewrite nested else-if chains into `(cond ...)` when `t` and `cond` are unshadowed.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_try_elseif_to_cond(auto nd, auto bound) {
  if (al_has(bound, "t") || al_has(bound, "cond")) {
    return std::make_tuple(nullptr, nd);
  } else {
    const auto items = al_at_c<1>(nd);
    if (!(xaf_list_len(items) == int64_t{4})) {
      return std::make_tuple(nullptr, nd);
    } else {
      const auto els_nd = xaf_item_node(al_nth(int64_t{3}, items));
      const auto ehn = xaf_list_head_low(els_nd);
      if ((al_equal(ehn, "if") && (xaf_list_len(al_at_c<1>(els_nd)) == int64_t{4})) ||
        (al_equal(ehn, "cond") && al_is_pair(al_tail(al_at_c<1>(els_nd))))) {
        const auto [cls, last_els, trail] = xaf_collect_elseif_loop(nd, nullptr, nullptr);
        if (al_is_null(cls) || ((!al_is_null(last_els)) && al_is_null(al_tail(cls)))) {
          return std::make_tuple(nullptr, nd);
        } else {
          const auto all_cls = [&]() -> AlVal {
            if (al_is_null(last_els)) {
              return cls;
            } else {
              const auto t_cl = xaf_mk_item(
                xaf_strip_blank_triv(xaf_item_triv(last_els), nullptr),
                xaf_mk_list_node(
                  al_list(
                    xaf_mk_sym_item("t"),
                    xaf_mk_item(nullptr, xaf_item_node(last_els), xaf_item_eol(last_els))
                  ),
                  nullptr
                ),
                ""
              );
              return xaf_append(cls, al_list(t_cl));
            }
          }();
          return std::make_tuple(true, xaf_mk_list_node(al_cons(xaf_mk_sym_item("cond"), all_cls), trail));
        }
      } else {
        return std::make_tuple(nullptr, nd);
      }
    }
  }
}

/// Transform D: (if c1 (if c2 body alt) alt) -> (if (and c1 c2) body alt)
/// Check that an existing `(and ...)` test has no inner wrapper comments blocking argument splicing.
[[nodiscard]] AlVal xaf_and_splice_ok_p(auto nd) {
  if (al_equal(xaf_list_head_low(al_narrow<std::vector<AlVal>>(nd)), "and") &&
    al_is_pair(al_tail(al_at_c<1>(nd)))) {
    return ((!xaf_item_has_cmts_p(al_head(al_at_c<1>(nd)))) &&
      al_is_null(xaf_strip_blank_triv(al_at_c<2>(nd), nullptr)));
  } else {
    return true;
  }
}

/// Extract the operand list of an `(and ...)` node, or wrap a non-`and` test as a singleton list.
[[nodiscard]] AlVal xaf_and_parts(auto nd) {
  if (al_equal(xaf_list_head_low(al_narrow<std::vector<AlVal>>(nd)), "and") &&
    al_is_pair(al_tail(al_at_c<1>(nd)))) {
    return al_tail(al_at_c<1>(nd));
  } else {
    return al_list(xaf_mk_item(nullptr, nd, ""));
  }
}

/// Transform D: collapse `(if c1 (if c2 body alt) alt)` with identical pure-literal `alt` into `(if (and c1 c2) body alt)`.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_try_then_guard(auto nd, auto bound) {
  if (al_has(bound, "and")) {
    return std::make_tuple(nullptr, nd);
  } else {
    const auto items = al_at_c<1>(nd);
    if (!(xaf_list_len(items) == int64_t{4})) {
      return std::make_tuple(nullptr, nd);
    } else {
      const auto hd1_it = al_head(items);
      const auto tst1_it = al_head(al_tail(items));
      const auto thn1_it = al_nth(int64_t{2}, items);
      const auto els1_it = al_nth(int64_t{3}, items);
      const auto thn1_nd = xaf_item_node(thn1_it);
      const auto els1_nd = xaf_item_node(els1_it);
      if (al_equal(xaf_list_head_low(thn1_nd), "if") &&
        (xaf_list_len(al_at_c<1>(thn1_nd)) == int64_t{4}) &&
        al_truthy(xaf_pure_literal_p(els1_nd)) &&
        al_truthy(xaf_node_struct_eq(els1_nd, xaf_item_node(al_nth(int64_t{3}, al_at_c<1>(thn1_nd)))))) {
        const auto titems = al_at_c<1>(thn1_nd);
        const auto hd2_it = al_head(titems);
        const auto tst2_it = al_head(al_tail(titems));
        const auto body_it = al_nth(int64_t{2}, titems);
        const auto els2_it = al_nth(int64_t{3}, titems);
        if (xaf_item_has_cmts_p(hd1_it) ||
          xaf_item_has_cmts_p(hd2_it) ||
          (al_len(xaf_item_eol(tst1_it)) > int64_t{0}) ||
          (al_len(xaf_item_eol(tst2_it)) > int64_t{0}) ||
          (al_len(xaf_item_eol(thn1_it)) > int64_t{0}) ||
          xaf_item_has_cmts_p(els2_it) ||
          (!(al_is_null(xaf_strip_blank_triv(al_at_c<2>(thn1_nd), nullptr)))) ||
          (!al_truthy(xaf_and_splice_ok_p(xaf_item_node(tst1_it)))) ||
          (!al_truthy(xaf_and_splice_ok_p(xaf_item_node(tst2_it))))) {
          return std::make_tuple(nullptr, nd);
        } else {
          const auto p1 = xaf_and_parts(xaf_item_node(tst1_it));
          const auto p2 = xaf_and_parts(xaf_item_node(tst2_it));
          const auto and_nd = xaf_mk_list_node(al_cons(xaf_mk_sym_item("and"), xaf_append(p1, p2)), nullptr);
          const auto cmts = xaf_append(
            xaf_strip_blank_triv(xaf_item_triv(tst1_it), nullptr),
            xaf_append(
              xaf_strip_blank_triv(xaf_item_triv(thn1_it), nullptr),
              xaf_strip_blank_triv(xaf_item_triv(tst2_it), nullptr)
            )
          );
          return std::make_tuple(true, xaf_mk_list_node(
            al_list(xaf_mk_sym_item("if"), xaf_mk_item(cmts, and_nd, ""), body_it, els1_it),
            al_at_c<2>(nd)
          ));
        }
      } else {
        return std::make_tuple(nullptr, nd);
      }
    }
  }
}

/// True for an exact Wave-T18 borrow head name, never a prefix (`&rest` is not a borrow).
[[nodiscard]] bool xaf_t18c_bor_name_p(auto s) {
  return (al_is_str(s) &&
    al_truthy([&]() -> AlVal {
      const auto l = al_string_downcase(s);
      return (al_equal(l, "&vec") ||
        al_equal(l, "&map") ||
        al_equal(l, "&record") ||
        al_equal(l, "&strbuf") ||
        al_equal(l, "&i64-vec") ||
        al_equal(l, "&f64-vec") ||
        al_equal(l, "&f32-vec") ||
        al_equal(l, "&i32-vec") ||
        al_equal(l, "&u8-vec"));
    }()));
}

/// True when a `(name Type ...)` parameter node's type is a borrow type (`&strbuf` or `(&vec T)`).
[[nodiscard]] bool xaf_t18c_bor_param_p(auto pn) {
  return (al_eq(al_at_c<0>(pn), al_sym("list")) &&
    al_is_pair(al_at_c<1>(pn)) &&
    al_is_pair(al_tail(al_at_c<1>(pn))) &&
    al_truthy([&]() -> AlVal {
      const auto tn = xaf_item_node(al_head(al_tail(al_at_c<1>(pn))));
      if (al_truthy(xaf_is_sym_node(tn))) {
        return xaf_t18c_bor_name_p(al_at_c<2>(tn));
      } else if (al_eq(al_at_c<0>(tn), al_sym("list")) &&
        al_is_pair(al_at_c<1>(tn)) &&
        al_truthy(xaf_is_sym_node(xaf_item_node(al_head(al_at_c<1>(tn)))))) {
        return xaf_t18c_bor_name_p(al_at_c<2>(xaf_item_node(al_head(al_at_c<1>(tn)))));
      } else {
        return nullptr;
      }
    }()));
}

