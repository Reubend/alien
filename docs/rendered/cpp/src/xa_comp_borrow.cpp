// [Alien pure view (cpp) | 74 fns, 0 structs | 0 effectful]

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

[[nodiscard]] AlVal xa_bor_uniq_only_loop(auto pu, auto acc);
[[nodiscard]] AlVal xa_bor_exp_param_tys(auto ps, auto ctx, auto acc);

/// True for the exact borrow head names (lowercased). Matching is by whole name, never by prefix, so `&rest`,
/// `&open` and other `&` markers are never mistaken for a borrow type.
[[nodiscard]] AlVal xa_bor_head_p(auto s) {
  return xa_str_in(
    s,
    "&vec",
    "&map",
    "&record",
    "&strbuf",
    "&i64-vec",
    "&f64-vec",
    "&f32-vec",
    "&i32-vec",
    "&u8-vec"
  );
}

/// True when a raw type expression is a borrow type: a bare borrow symbol (`&strbuf`) or an application headed by
/// one (`(&vec i64)`).
[[nodiscard]] AlVal xa_bor_type_p(auto typ) {
  if (al_truthy(xa_nt_ntb_p(typ))) {
    return true;
  } else if (al_is_sym(typ) && (!al_is_null(typ))) {
    return xa_bor_head_p(al_string_downcase(al_str(typ)));
  } else if (al_is_pair(typ) && al_is_sym(al_head(typ)) && (!al_is_null(al_head(typ)))) {
    return xa_bor_head_p(al_string_downcase(al_str(al_head(typ))));
  } else {
    return nullptr;
  }
}

/// Name of a borrow head with its leading `&` removed (`&vec` -> `vec`).
[[nodiscard]] AlVal xa_bor_tail(auto s) {
  const auto n = al_str(s);
  return al_sub(n, int64_t{1}, al_len(n));
}

/// The base type a borrow type erases to: `(&vec T)` -> `(vec T)`, `&strbuf` -> `strbuf`, `(&record ...)` ->
/// `(record ...)`. Any other type is returned unchanged.
[[nodiscard]] AlVal xa_bor_erase(auto typ) {
  if (al_truthy(xa_nt_ntb_p(typ))) {
    return al_nth(int64_t{1}, typ);
  } else if (al_is_null(xa_bor_type_p(typ))) {
    return typ;
  } else if (al_is_pair(typ)) {
    return al_cons(al_sym(xa_bor_tail(al_head(typ))), al_tail(typ));
  } else {
    return al_sym(xa_bor_tail(typ));
  }
}

/// The `!` spelling of a borrow type, whose shape rules `xa-type-unique-base` already enforces.
[[nodiscard]] AlVal xa_bor_to_bang(auto typ) {
  if (al_is_pair(typ)) {
    return al_cons(al_sym(al_cat("!", xa_bor_tail(al_head(typ)))), al_tail(typ));
  } else {
    return al_sym(al_cat("!", xa_bor_tail(typ)));
  }
}

/// True when the `!` spelling of a borrow type is a well-formed unique type (the same arities `!` accepts), so
/// `xa-type-unique-base` on it cannot fail.
[[nodiscard]] AlVal xa_bor_valid_bang_p(auto bang) {
  if (al_is_pair(bang)) {
    return al_and(
      xa_asm_proper_list_p(bang),
      [&]() -> AlVal {
        return [&]() -> AlVal {
          const auto s = al_string_downcase(al_str(al_head(bang)));
          const auto base = al_sub(s, int64_t{1}, al_len(s));
          const auto argc = xa_list_len(al_tail(bang));
          if (al_equal(base, "record")) {
            return true;
          } else if (al_equal(base, "vec")) {
            return (al_equal(argc, int64_t{1}) ||
              (al_equal(argc, int64_t{2}) && (!al_is_null(xa_vecn_parse(bang)))));
          } else if (al_equal(base, "map")) {
            return al_equal(argc, int64_t{2});
          } else if (al_truthy(xa_vecn_packed_kind_p(base))) {
            return (al_equal(argc, int64_t{1}) && (!al_is_null(xa_vecn_parse(bang))));
          } else {
            return nullptr;
          }
        }();
      }
    );
  } else {
    const auto s = al_string_downcase(al_str(bang));
    return xa_type_fbip_base_p(al_sub(s, int64_t{1}, al_len(s)));
  }
}

/// Container base code of a borrow type (`"vec"`, `"map"`, `"strbuf"`, a packed kind), raising
/// `Type error: invalid borrow type <t>` for a malformed one.
[[nodiscard]] AlVal xa_bor_base(auto typ) {
  const auto bang = al_if(al_truthy(xa_nt_ntb_p(typ)), [&]() { return xa_bor_to_bang(al_nth(int64_t{2}, typ)); }, [&]() { return xa_bor_to_bang(typ); });
  if (al_truthy(xa_bor_valid_bang_p(bang))) {
    return xa_type_unique_base(bang);
  } else {
    throw std::runtime_error(al_str(al_cat("Type error: invalid borrow type ", al_str(typ))));
  }
}

/// Message for a borrow type outside the top level of a `def` parameter.
[[nodiscard]] AlVal xa_bor_pos_msg() {
  return "Type error: borrow annotation & is only allowed at the top level of a def parameter";
}

/// Rejects a borrow type in a non-parameter position (a return, binder, field or `&rest` type): returns `t`
/// when `typ` is not a borrow type.
[[nodiscard]] AlVal xa_bor_chk_not_here(auto typ) {
  if (al_truthy(xa_bor_type_p(typ))) {
    throw std::runtime_error(al_str(xa_bor_pos_msg()));
  } else {
    return true;
  }
}

/// Rejects a borrow type on a lambda or `bind` parameter.
[[nodiscard]] AlVal xa_bor_chk_lambda_param(auto typ) {
  if (al_truthy(xa_bor_type_p(typ))) {
    throw std::runtime_error(al_str("Type error: borrow annotation & is not supported in lambda/bind"));
  } else {
    return true;
  }
}

/// True for a borrow slot: `(bor . base)` in a uniqueness table or `(bor base fname)` in a checker environment.
[[nodiscard]] AlVal xa_bor_slot_p(auto x) {
  return (al_is_pair(x) && al_eq(al_head(x), al_sym("bor")));
}

/// Uniqueness-table slot for a borrow parameter of container base `base`.
[[nodiscard]] AlVal xa_bor_mk_slot(auto base) {
  return al_cons(al_sym("bor"), base);
}

/// Uniqueness-table slot of one parameter's raw type: a base string for `!`, `(bor . base)` for `&`, else nil.
[[nodiscard]] AlVal xa_bor_param_slot(auto rawt) {
  if (al_truthy(xa_type_is_unique_p(rawt))) {
    return xa_type_unique_base(rawt);
  } else if (al_truthy(xa_bor_type_p(rawt))) {
    return xa_bor_mk_slot(xa_bor_base(rawt));
  } else {
    return nullptr;
  }
}

/// 60-bit borrow mask of a uniqueness list: bit `i` set for a borrow slot at parameter index `i < 60`. A borrow at
/// index 60 or above is checked inside its unit but never published (a cross-unit caller then consumes, which is
/// sound).
[[nodiscard]] AlVal xa_bor_mask(auto pu, auto idx, auto acc) {
  if (al_is_null(pu) || (idx >= int64_t{60})) {
    return acc;
  } else if (al_truthy(xa_bor_slot_p(al_head(pu)))) {
    return xa_bor_mask(al_tail(pu), (idx + int64_t{1}), (acc | al_shl(int64_t{1}, idx)));
  } else {
    return xa_bor_mask(al_tail(pu), (idx + int64_t{1}), acc);
  }
}

/// Decodes a cross-unit borrow mask into a uniqueness list of arity `ar`, keeping every slot `pu0` already gives
/// and turning a set bit over a nil slot into `(bor . "!any")`.
[[nodiscard]] AlVal xa_bor_mask_merge(auto bmask, auto pu0, auto idx, auto ar, auto acc) {
  if (idx >= ar) {
    return al_reverse(acc);
  } else {
    const auto s0 = al_if(al_is_pair(pu0), [&]() { return al_head(pu0); }, [&]() { return nullptr; });
    const auto bit = ((idx < int64_t{60}) && (!(al_equal((bmask & al_shl(int64_t{1}, idx)), int64_t{0}))));
    const auto s1 = al_if((al_truthy(bit) && al_is_null(s0)), [&]() { return xa_bor_mk_slot("!any"); }, [&]() { return s0; });
    return xa_bor_mask_merge(
      bmask,
      al_if(al_is_pair(pu0), [&]() { return al_tail(pu0); }, [&]() { return nullptr; }),
      (idx + int64_t{1}),
      ar,
      al_cons(s1, acc)
    );
  }
}

/// Checker-environment form of a function's uniqueness list: every borrow slot `(bor . base)` becomes
/// `(bor base fname)` so later diagnostics can name the borrowing function.
[[nodiscard]] AlVal xa_bor_env_pu(auto pu, auto fname, auto acc) {
  if (al_is_null(pu)) {
    return al_reverse(acc);
  } else {
    const auto s = al_head(pu);
    return xa_bor_env_pu(
      al_tail(pu),
      fname,
      al_cons(al_if(al_truthy(xa_bor_slot_p(s)), [&]() { return al_list(al_sym("bor"), al_tail(s), fname); }, [&]() { return s; }), acc)
    );
  }
}

/// True for a `ubor` checker value (a borrowed container read outside a borrow position).
[[nodiscard]] AlVal xa_bor_val_p(auto v) {
  return (al_is_pair(v) && al_eq(al_head(v), al_sym("ubor")));
}

/// Raises the borrow-escape diagnostic for value `v` with `verb` (`be returned`, `be stored in vec` ...).
[[nodiscard]] AlVal xa_bor_err(auto v, auto verb) {
  throw std::runtime_error(al_str(al_cat("Borrow error: borrowed parameter ", al_cat(al_nth(int64_t{3}, v), al_cat(" of ", al_cat(al_nth(int64_t{4}, v), al_cat(" cannot ", verb)))))));
}

/// Raises the borrow-escape diagnostic for a borrowed environment entry slot `(bor base fname)` read as `nm`.
[[nodiscard]] AlVal xa_bor_err_slot(auto nm, auto slot, auto verb) {
  return xa_bor_err(
    al_list(
      al_sym("ubor"),
      al_nth(int64_t{1}, slot),
      int64_t{0},
      nm,
      al_nth(int64_t{2}, slot)
    ),
    verb
  );
}

/// Reads a borrowed variable: a read inside a closure body is a capture (checked first, so even a borrow position
/// inside a `lambda` is rejected); a borrow position yields `'shared`; anything else yields a `ubor` value.
[[nodiscard]] AlVal xa_bor_read(auto nm, auto slot, auto vuid, auto borrow_p, auto env) {
  if (vuid < xa_uq_env_lamfloor(env)) {
    return xa_bor_err_slot(nm, slot, "be captured by a closure");
  } else if (al_truthy(borrow_p)) {
    return al_sym("shared");
  } else {
    return al_list(al_sym("ubor"), al_nth(int64_t{1}, slot), vuid, nm, al_nth(int64_t{2}, slot));
  }
}

/// Environment slot 0 of a borrowed alias bound from `ubor` value `v`: the alias obeys the same rules.
[[nodiscard]] AlVal xa_bor_alias_slot(auto v) {
  return al_list(al_sym("bor"), al_nth(int64_t{1}, v), al_nth(int64_t{4}, v));
}

/// Binds every name of `pnames` as a borrowed alias with slot `slot` (an `mv-let` destructuring a borrowed value).
[[nodiscard]] AlVal xa_bor_bind_alias_list(auto pnames, auto vars, auto ld, auto ad, auto uid, auto slot) {
  if (al_is_null(pnames)) {
    return al_cons(vars, uid);
  } else {
    return xa_bor_bind_alias_list(
      al_tail(pnames),
      xa_avl_put(al_str(al_head(pnames)), al_list(slot, ld, ad, uid), vars),
      ld,
      ad,
      (uid + int64_t{1}),
      slot
    );
  }
}

/// Builtins that store an argument inside the container they build or update.
[[nodiscard]] AlVal xa_bor_store_ctor_p(auto fname) {
  return al_and(
    al_is_str(fname),
    [&]() -> AlVal {
      return xa_str_in(
        fname,
        "cons",
        "list",
        "list*",
        "vec",
        "map",
        "make-map",
        "pvec",
        "pvec-conj",
        "pvec-set",
        "append",
        "put",
        "map-put",
        "vec-set",
        "vec-set!",
        "vec-push",
        "vec-make",
        "__xa_par_vec",
        "make-vec",
        "hash-set",
        "send",
        "spawn",
        "atom",
        "reset!",
        "box",
        "set-box!"
      );
    }
  );
}

/// Decides a `ubor` value reaching a call argument of `fname` at 1-based index `i` with uniqueness slot `pt`:
/// a borrow slot re-lends (accepted, `t`); a result-position form (`return-val`, `values`, `catch-return`)
/// returns it; a constructor stores it; any other slot passes it to a non-borrowing parameter.
[[nodiscard]] AlVal xa_bor_call_arg(auto v, auto pt, auto i, auto fname) {
  if (al_truthy(xa_bor_slot_p(pt))) {
    return true;
  } else if (al_truthy(xa_str_in(
    al_if(al_is_str(fname), [&]() { return fname; }, [&]() { return ""; }),
    "return-val",
    "values",
    "catch-return"
  ))) {
    return xa_bor_err(v, "be returned");
  } else if (al_is_null(pt) && al_truthy(xa_bor_store_ctor_p(fname))) {
    return xa_bor_err(v, al_cat("be stored in ", fname));
  } else {
    return xa_bor_err(
      v,
      al_cat("be passed to non-borrowing parameter ", al_cat(al_str(i), al_cat(" of ", al_if(al_is_str(fname), [&]() { return fname; }, [&]() { return "funcall"; }))))
    );
  }
}

/// Collects `(vuid . name)` for every bare-symbol `!T` variable an argument list lends to a borrow slot of `pu`,
/// so the call's `chk-borrows` frame rejects a sibling argument that consumes or updates it.
[[nodiscard]] AlVal xa_bor_collect_lent(auto args, auto pu, auto env, auto acc) {
  if (al_is_null(args) || al_is_null(pu)) {
    return acc;
  } else {
    const auto a0 = al_head(args);
    if (al_truthy(xa_bor_slot_p(al_head(pu))) && al_is_sym(a0) && (!al_is_null(a0))) {
      const auto hit = xa_avl_get(al_str(a0), xa_uq_env_vars(env));
      if ((!al_is_null(hit)) && al_is_str(al_nth(int64_t{0}, al_tail(hit)))) {
        return xa_bor_collect_lent(
          al_tail(args),
          al_tail(pu),
          env,
          al_cons(al_cons(al_nth(int64_t{3}, al_tail(hit)), al_str(a0)), acc)
        );
      } else {
        return xa_bor_collect_lent(al_tail(args), al_tail(pu), env, acc);
      }
    } else {
      return xa_bor_collect_lent(al_tail(args), al_tail(pu), env, acc);
    }
  }
}

/// Binder name of the `let` / `let*` frame directly under a `uniq-cast` frame, for the unique-binder diagnostic.
[[nodiscard]] AlVal xa_bor_cast_binder(auto rem) {
  if (al_is_null(rem)) {
    return "?";
  } else {
    const auto fr = al_head(rem);
    if (al_eq(al_head(fr), al_sym("let-bnd")) || al_eq(al_head(fr), al_sym("letstar-bnd"))) {
      return al_str(xa_mac_bnd_var(al_nth(int64_t{1}, fr)));
    } else if (al_eq(al_head(fr), al_sym("par-branch"))) {
      return al_cat("par-let branch ", al_str(al_nth(int64_t{1}, fr)));
    } else {
      return "?";
    }
  }
}

/// Uniqueness-table update for the cross-unit borrow masks ` ?xb <name>` the linker seeded into `globs`: a callee
/// without a local entry in `utbl0` (no XIF1 stub) gets `(bor . "!any")` slots, merged with any ` ?xu` slots
/// `utbl` already holds for it, so a caller lends rather than consumes.
[[nodiscard]] AlVal xa_bor_build_ext(auto ks, auto globs, auto funs, auto utbl0, auto utbl) {
  if (al_is_null(ks)) {
    return utbl;
  } else {
    const auto k = al_head(ks);
    if (al_is_str(k) && (al_len(k) >= int64_t{6}) && al_string_eq_at(k, int64_t{0}, " ?xb ")) {
      const auto nm = al_sub(k, int64_t{5}, al_len(k));
      const auto vhit = xa_sb_get(k, globs);
      const auto bmask = al_if(al_is_null(vhit), [&]() { return int64_t{0}; }, [&]() { return al_tail(vhit); });
      const auto fhit = xa_sb_get(nm, funs);
      if (al_is_int(bmask) &&
        (bmask > int64_t{0}) &&
        (!al_is_null(fhit)) &&
        al_is_null(xa_sb_has_p(nm, utbl0)) &&
        (al_nth(int64_t{1}, al_tail(fhit)) > int64_t{0})) {
        const auto old = xa_sb_get_val(nm, utbl);
        const auto pu0 = al_if(al_is_pair(old), [&]() { return al_head(old); }, [&]() { return nullptr; });
        const auto pu = xa_bor_mask_merge(bmask, pu0, int64_t{0}, al_nth(int64_t{1}, al_tail(fhit)), nullptr);
        const auto ut1 = xa_sb_put(
          " ?has_uniq",
          true,
          xa_sb_put(
            nm,
            al_cons(pu, al_if(al_is_pair(old), [&]() { return al_tail(old); }, [&]() { return nullptr; })),
            utbl
          )
        );
        return xa_bor_build_ext(al_tail(ks), globs, funs, utbl0, ut1);
      } else {
        return xa_bor_build_ext(al_tail(ks), globs, funs, utbl0, utbl);
      }
    } else {
      return xa_bor_build_ext(al_tail(ks), globs, funs, utbl0, utbl);
    }
  }
}

/// Value of a `drop-shared` frame tagged `tag`: a `ubor` value assigned by `__xa_setq` escapes (`be stored by
/// assignment`), one that is the value arm of `and` / `or` stays borrowed for the enclosing join, and every other
/// dropped value is `'shared`.
[[nodiscard]] AlVal xa_bor_drop(auto val, auto tag) {
  if (al_is_null(xa_bor_val_p(val))) {
    return al_sym("shared");
  } else if (al_eq(tag, al_sym("setq"))) {
    return xa_bor_err(val, "be stored by assignment");
  } else if (al_eq(tag, al_sym("andor"))) {
    return val;
  } else {
    return al_sym("shared");
  }
}

/// Value a body-less `cond` clause contributes: its test value when that is borrowed (the clause returns it), else
/// `'shared`.
[[nodiscard]] AlVal xa_bor_tv(auto val) {
  if (al_truthy(xa_bor_val_p(val))) {
    return val;
  } else {
    return al_sym("shared");
  }
}

/// Explicit-stack scan: true when any symbol inside a type tree is a borrow head, for positions such as trait method
/// signatures where a borrow may appear at no depth.
[[nodiscard]] AlVal xa_bor_tree_has_loop(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto x = al_head(stk);
    if (al_is_sym(x) && (!al_is_null(x))) {
      if (al_truthy(xa_bor_head_p(al_string_downcase(al_str(x))))) {
        return true;
      } else {
        return xa_bor_tree_has_loop(al_tail(stk));
      }
    } else if (al_is_pair(x)) {
      return xa_bor_tree_has_loop(al_cons(al_head(x), al_cons(al_tail(x), al_tail(stk))));
    } else {
      return xa_bor_tree_has_loop(al_tail(stk));
    }
  }
}

/// Rejects a borrow type anywhere in a trait method's parameter or return types.
[[nodiscard]] AlVal xa_bor_chk_trait_sig(auto ps, auto ret, auto mdisp, auto tdisp) {
  if (al_truthy(xa_bor_tree_has_loop(al_list(ps, ret)))) {
    throw std::runtime_error(al_str(al_cat("Trait error: borrow annotation & is not supported in the signature of method ", al_cat(mdisp, al_cat(" of trait ", tdisp)))));
  } else {
    return true;
  }
}

/// Rejects a user type name beginning with `&` (borrow heads are reserved spellings).
[[nodiscard]] AlVal xa_bor_chk_type_name(auto nm) {
  if (al_is_str(nm) && (al_len(nm) > int64_t{0}) && al_equal(al_at_c<0>(nm), int64_t{38})) {
    throw std::runtime_error(al_str("Struct error: type names may not begin with &"));
  } else {
    return true;
  }
}

/// The `!T` part of a uniqueness list: borrow slots become nil, and a list with no `!T` slot left becomes nil, for
/// consumers (contract pre-state copies) that only track owned parameters.
[[nodiscard]] AlVal xa_bor_uniq_only(auto pu) {
  if (al_is_null(xa_uq_any_nonnull_p(pu))) {
    return nullptr;
  } else {
    return xa_bor_uniq_only_loop(pu, nullptr);
  }
}

/// Worker of `xa-bor-uniq-only`.
[[nodiscard]] AlVal xa_bor_uniq_only_loop(auto pu, auto acc) {
  if (al_is_null(pu)) {
    return al_reverse(acc);
  } else {
    return xa_bor_uniq_only_loop(
      al_tail(pu),
      al_cons(al_if(al_is_str(al_head(pu)), [&]() { return al_head(pu); }, [&]() { return nullptr; }), acc)
    );
  }
}

/// `(name . bmask)` pairs of every public function `names` whose uniqueness slots carry a borrow (`UNIQ_BORROW`).
[[nodiscard]] AlVal xa_bor_collect_bexp(auto names, auto utbl, auto acc) {
  if (al_is_null(names) || al_is_null(utbl)) {
    return acc;
  } else {
    const auto fname = al_head(names);
    const auto uhit = [&]() -> AlVal {
      const auto h1 = xa_sb_get(fname, utbl);
      if (al_is_null(h1)) {
        return xa_sb_get(al_string_downcase(fname), utbl);
      } else {
        return h1;
      }
    }();
    const auto bm = al_if((al_is_null(uhit) || al_is_null(al_tail(uhit))), [&]() { return int64_t{0}; }, [&]() { return xa_bor_mask(al_head(al_tail(uhit)), int64_t{0}, int64_t{0}); });
    return xa_bor_collect_bexp(
      al_tail(names),
      utbl,
      al_if((bm > int64_t{0}), [&]() { return al_cons(al_cons(al_string_downcase(fname), bm), acc); }, [&]() { return acc; })
    );
  }
}

/// `(name . bmask)` pairs of the ` ?xb <name>` extern borrow masks this unit's callers were checked against
/// (`UNIQ_BORROW_CHECKED`).
[[nodiscard]] AlVal xa_bor_collect_bchk(auto ks, auto globs, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    if (al_is_str(k) && (al_len(k) >= int64_t{6}) && al_string_eq_at(k, int64_t{0}, " ?xb ")) {
      const auto vhit = xa_sb_get(k, globs);
      const auto bm = al_if(al_is_null(vhit), [&]() { return int64_t{0}; }, [&]() { return al_tail(vhit); });
      return xa_bor_collect_bchk(
        al_tail(ks),
        globs,
        al_if((al_is_int(bm) && (bm > int64_t{0})), [&]() { return al_cons(al_cons(al_sub(k, int64_t{5}, al_len(k)), bm), acc); }, [&]() { return acc; })
      );
    } else {
      return xa_bor_collect_bchk(al_tail(ks), globs, acc);
    }
  }
}

/// Checked borrow pairs of a module (empty without globals).
[[nodiscard]] AlVal xa_bor_mod_bchk(auto mod) {
  const auto globs = xa_cmod_xcmglobs(mod);
  if (al_is_null(globs)) {
    return nullptr;
  } else {
    return xa_bor_collect_bchk(al_map_keys(globs), globs, nullptr);
  }
}

/// Prepends one `<tag> <name> <mask>` XAO1 line per pair (sorted by name) onto `acc`.
[[nodiscard]] AlVal xa_bor_emit_lines(auto tag, auto pairs, auto acc) {
  if (al_is_null(pairs)) {
    return acc;
  } else {
    const auto p = al_head(pairs);
    return xa_bor_emit_lines(
      tag,
      al_tail(pairs),
      al_cons(xa_cat5(tag, xa_xao_esc(al_head(p)), " ", al_str(al_tail(p)), "\n"), acc)
    );
  }
}

/// XAO1 borrow lines of a unit: `UNIQ_BORROW` for public borrowing functions, `UNIQ_BORROW_CHECKED` for checked
/// externs, each only for a non-zero mask (a borrow-free unit's XAO1 text is unchanged).
[[nodiscard]] AlVal xa_bor_fmt_xao(auto pubs, auto mod, auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = xa_bor_emit_lines(
    "UNIQ_BORROW ",
    xa_xao_sort_pairs(xa_bor_collect_bexp(pubs, xa_cmod_utbl(mod), nullptr), nullptr),
    _x_th_1
  );
  return xa_bor_emit_lines(
    "UNIQ_BORROW_CHECKED ",
    xa_xao_sort_pairs(xa_bor_mod_bchk(mod), nullptr),
    _x_th_2
  );
}

/// Records an imported sibling's published borrow mask under ` ?xb <name>` (from its XIF1 stub), so this unit's
/// `UNIQ_BORROW_CHECKED` names every borrow its callers relied on. A `&` at index 60 or above has no bit: the stub's
/// slot is dropped to an ordinary parameter by `xa-bor-cap60`.
[[nodiscard]] AlVal xa_bor_record_xb(auto name, auto pu, auto mod) {
  const auto bm = xa_bor_mask(pu, int64_t{0}, int64_t{0});
  if (bm > int64_t{0}) {
    return xa_cmod_upd(
      mod,
      al_sym(":globs"),
      xa_sb_put(al_cat(" ?xb ", al_string_downcase(name)), bm, xa_cmod_xcmglobs(mod))
    );
  } else {
    return mod;
  }
}

/// A cross-unit uniqueness list with every borrow slot at index 60 or above turned into an ordinary parameter: such a
/// borrow is never published, so a caller in another unit must consume rather than lend (sound, only less precise).
[[nodiscard]] AlVal xa_bor_cap60(auto pu, auto idx, auto acc) {
  if (al_is_null(pu)) {
    return al_reverse(acc);
  } else {
    return xa_bor_cap60(
      al_tail(pu),
      (idx + int64_t{1}),
      al_cons(al_if(((idx >= int64_t{60}) && al_truthy(xa_bor_slot_p(al_head(pu)))), [&]() { return nullptr; }, [&]() { return al_head(pu); }), acc)
    );
  }
}

/// Alias-expanded twin of `xa-bor-chk-trait-sig` over a parsed trait method record `(mlow mdisp params ret ...)`
/// (`params` as `(name . type)` pairs): Pass A runs before alias expansion, so a `(type BV (&vec i64))` alias in a
/// method signature is expanded through the trait context's alias table before the borrow ban is applied.
[[nodiscard]] AlVal xa_bor_chk_trait_rec(auto rec, auto tdisp, auto ctx) {
  return xa_bor_chk_trait_sig(
    xa_bor_exp_param_tys(al_nth(int64_t{2}, rec), ctx, nullptr),
    xa_tr_exp_ty(al_nth(int64_t{3}, rec), nullptr, ctx),
    al_nth(int64_t{1}, rec),
    tdisp
  );
}

/// Alias-expanded types of `(name . type)` parameter pairs.
[[nodiscard]] AlVal xa_bor_exp_param_tys(auto ps, auto ctx, auto acc) {
  if (!al_is_pair(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    return xa_bor_exp_param_tys(
      al_tail(ps),
      ctx,
      al_if(al_is_pair(p), [&]() { return al_cons(xa_tr_exp_ty(al_tail(p), nullptr, ctx), acc); }, [&]() { return acc; })
    );
  }
}

/// 60-bit borrow mask of `fname` in uniqueness table `ut` (0 when `ut` is nil or `fname` has no `&` parameters).
[[nodiscard]] AlVal xa_bor_utbl_bmask(auto fname, auto ut) {
  if (al_is_null(ut)) {
    return int64_t{0};
  } else {
    const auto uhit = xa_uq_utbl_get(fname, ut);
    if (al_is_pair(uhit) && al_is_pair(al_tail(uhit)) && al_is_pair(al_head(al_tail(uhit)))) {
      return xa_bor_mask(al_head(al_tail(uhit)), int64_t{0}, int64_t{0});
    } else {
      return int64_t{0};
    }
  }
}

/// Returns `cmod` with cross-unit ` ?xu`/` ?xb` masks merged into its uniqueness table (a no-op when absent).
[[nodiscard]] AlVal xa_bor_cmod_with_ext(auto cmod) {
  const auto ut0 = xa_cmod_utbl(cmod);
  const auto ut1 = xa_uq_build_tbl(xa_cmod_xcmfuns(cmod), ut0, xa_cmod_xcmglobs(cmod));
  if (al_eq(ut1, ut0)) {
    return cmod;
  } else {
    return xa_cmod_set_utbl(cmod, ut1);
  }
}

/// True when `th` is a zero-arg compiler-generated `par-let` thunk `(lambda () body)`.
[[nodiscard]] AlVal xa_borp_thunk_p(auto th) {
  return (al_is_pair(th) &&
    al_is_sym(al_head(th)) &&
    al_equal(al_str(al_head(th)), "lambda") &&
    al_is_pair(al_tail(th)) &&
    al_is_null(al_nth(int64_t{1}, th)) &&
    al_is_pair(al_tail(al_tail(th))) &&
    al_is_null(al_tail(al_tail(al_tail(th)))));
}

/// True when every element of `ths` is a `(lambda () body)` thunk.
[[nodiscard]] AlVal xa_borp_thunks_p(auto ths) {
  if (al_is_null(ths)) {
    return true;
  } else if (al_is_null(al_is_pair(ths))) {
    return nullptr;
  } else if (al_truthy(xa_borp_thunk_p(al_head(ths)))) {
    return xa_borp_thunks_p(al_tail(ths));
  } else {
    return nullptr;
  }
}

/// True when `args` of `__xa_par_run` is the compiler-generated shape `((__xa_par_vec (lambda () body) ...))`.
[[nodiscard]] AlVal xa_borp_shape_p(auto args) {
  return al_and(
    al_is_pair(args),
    [&]() -> AlVal {
      return al_and(
        al_is_null(al_tail(args)),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto v = al_head(args);
            return al_and(
              al_is_pair(v),
              [&]() -> AlVal {
                return al_and(
                  al_is_sym(al_head(v)),
                  [&]() -> AlVal {
                    return al_and(
                      al_equal(al_str(al_head(v)), "__xa_par_vec"),
                      [&]() -> AlVal {
                        return al_and(al_is_pair(al_tail(v)), [&]() -> AlVal { return xa_borp_thunks_p(al_tail(v)); });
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
}

/// True when `kstk` contains an enclosing `par-branch` frame (lexically nested `par-let`).
[[nodiscard]] AlVal xa_borp_in_branch_p(auto kstk) {
  if (al_is_null(kstk)) {
    return nullptr;
  } else if (al_is_pair(al_head(kstk)) && al_eq(al_head(al_head(kstk)), al_sym("par-branch"))) {
    return true;
  } else {
    return xa_borp_in_branch_p(al_tail(kstk));
  }
}

/// Raises one of the exact Pillar B diagnostics (B1, B2, B3) for a branch index.
[[nodiscard]] AlVal xa_borp_err(auto kind, auto ctx, auto vnm) {
  throw std::runtime_error(al_str([&]() -> AlVal {
  if (al_eq(kind, al_sym("b1"))) {
    return al_cat("Borrow error: par-let branch ", al_cat(al_str(ctx), al_cat(" cannot return the borrowed variable ", vnm)));
  } else if (al_eq(kind, al_sym("b2"))) {
    return al_cat("Borrow error: par-let branch ", al_cat(al_str(ctx), al_cat(" cannot consume or update the outer unique variable ", al_cat(vnm, "; par-let branches may only read it"))));
  } else {
    return al_cat("Borrow error: par-let branch ", al_cat(al_str(ctx), al_cat(" cannot assign the outer variable ", vnm)));
  }
}()));
}

/// Enters a compiler-generated `par-let` under the outer lambda floor, or falls back to closure capture when lexically nested.
[[nodiscard]] AlVal xa_borp_eval(auto args, auto env, auto dead, auto uid, auto kstk, auto state) {
  if (al_truthy(xa_borp_in_branch_p(kstk))) {
    return xa_uq_eval_fn_args(
      args,
      int64_t{0},
      nullptr,
      "__xa_par_run",
      env,
      dead,
      uid,
      al_cons(al_list(al_sym("ret-shared")), kstk),
      state
    );
  } else {
    const auto bodies = xa_mpat_field_subs(al_tail(al_head(args)), nullptr);
    return xa_uq_eval(
      al_head(bodies),
      nullptr,
      env,
      dead,
      uid,
      al_cons(al_list(al_sym("par-branch"), int64_t{1}, al_tail(bodies), dead, uid, env), kstk),
      state
    );
  }
}

/// Rejects a `par-let` branch result that is a borrowed `ubor` or an outer `!T` owner (`vuid < floor`) with B1.
[[nodiscard]] AlVal xa_borp_chk_result(auto i, auto val, auto floor) {
  if (al_truthy(xa_bor_val_p(val))) {
    return xa_borp_err(al_sym("b1"), i, al_nth(int64_t{3}, val));
  } else if (al_is_pair(val) &&
    al_eq(al_head(val), al_sym("uvar")) &&
    (al_nth(int64_t{2}, val) < floor)) {
    return xa_borp_err(al_sym("b1"), i, al_nth(int64_t{3}, val));
  } else {
    return true;
  }
}

/// Finds the outer variable name bound to `target-uid` in `vars` (or `"?"` if absent).
[[nodiscard]] AlVal xa_borp_uid_name(auto ks, auto vars, auto target_uid) {
  if (al_is_null(ks)) {
    return "?";
  } else {
    const auto k = al_head(ks);
    const auto ent = al_get(vars, k);
    if (al_is_pair(ent) && al_equal(al_nth(int64_t{3}, ent), target_uid)) {
      return k;
    } else {
      return xa_borp_uid_name(al_tail(ks), vars, target_uid);
    }
  }
}

/// Rejects any outer unique variable (`uid < floor` live before `par-let`) consumed inside branch `i` with B2.
[[nodiscard]] AlVal xa_borp_outer_dead(auto i, auto us, auto stop, auto pre_dead, auto floor, auto env, auto found) {
  if (al_is_null(us) || al_eq(us, stop)) {
    if (al_is_null(found)) {
      return true;
    } else {
      const auto vars = xa_uq_env_vars(env);
      return xa_borp_err(
        al_sym("b2"),
        i,
        xa_borp_uid_name(
          al_if(al_is_null(vars), [&]() { return nullptr; }, [&]() { return al_map_keys(vars); }),
          vars,
          found
        )
      );
    }
  } else {
    const auto u = al_head(us);
    const auto hit = ((u < floor) && al_is_null(xa_uq_dead_has_p(u, pre_dead)));
    return xa_borp_outer_dead(
      i,
      al_tail(us),
      stop,
      pre_dead,
      floor,
      env,
      al_if(al_truthy(hit), [&]() { return u; }, [&]() { return found; })
    );
  }
}

/// Continuation for a `par-branch` frame: enforces B1/B2 on branch `i`, then advances to the next branch or exits with `'shared`.
[[nodiscard]] AlVal xa_borp_cont(auto fr, auto val, auto dead, auto uid, auto rem, auto state) {
  const auto i = al_nth(int64_t{1}, fr);
  const auto bodies = al_nth(int64_t{2}, fr);
  const auto pre_dead = al_nth(int64_t{3}, fr);
  const auto floor = al_nth(int64_t{4}, fr);
  const auto env = al_nth(int64_t{5}, fr);
  [[maybe_unused]] const auto _rchk = xa_borp_chk_result(i, val, floor);
  [[maybe_unused]] const auto _dchk = xa_borp_outer_dead(i, al_tail(dead), al_tail(pre_dead), pre_dead, floor, env, nullptr);
  if (al_is_null(bodies)) {
    return xa_uq_cont(al_sym("shared"), pre_dead, uid, rem, state);
  } else {
    return xa_uq_eval(
      al_head(bodies),
      nullptr,
      env,
      pre_dead,
      uid,
      al_cons(al_list(al_sym("par-branch"), (i + int64_t{1}), al_tail(bodies), pre_dead, uid, env), rem),
      state
    );
  }
}

/// Rejects `__xa_setq` of a global (`hit` nil) or outer local (`vuid < floor`) inside any enclosing `par-branch` with B3.
[[nodiscard]] AlVal xa_borp_chk_setq(auto vn, auto hit, auto kstk) {
  if (al_is_null(kstk)) {
    return true;
  } else if (al_is_pair(al_head(kstk)) && al_eq(al_head(al_head(kstk)), al_sym("par-branch"))) {
    const auto fr = al_head(kstk);
    const auto i = al_nth(int64_t{1}, fr);
    const auto floor = al_nth(int64_t{4}, fr);
    if (al_is_null(hit) || (al_nth(int64_t{3}, al_tail(hit)) < floor)) {
      return xa_borp_err(al_sym("b3"), i, vn);
    } else {
      return xa_borp_chk_setq(vn, hit, al_tail(kstk));
    }
  } else {
    return xa_borp_chk_setq(vn, hit, al_tail(kstk));
  }
}

/// True when `sk` holds at least one valid PTW container kind (single kind symbol or non-empty `pidx -> kind` map).
[[nodiscard]] AlVal xa_air_ptw_sk_nonempty_p(auto sk) {
  if (al_is_null(sk)) {
    return nullptr;
  } else if (al_is_sym(sk)) {
    return xa_air_ptw_kind_ok_p(sk);
  } else if (al_is_map(sk)) {
    return (al_len(sk) > int64_t{0});
  } else {
    return nullptr;
  }
}

/// Uniform kind symbol when every entry in `kmap` shares one kind, else nil (heterogeneous `'mix` or empty).
// local
[[nodiscard]] AlVal xa_air_ptw_kmap_uniform(auto ks, auto kmap, auto cur) {
  if (al_is_null(ks)) {
    return cur;
  } else {
    const auto k = al_get(kmap, al_head(ks));
    if (al_is_null(k)) {
      return nullptr;
    } else if (al_is_null(cur)) {
      return xa_air_ptw_kmap_uniform(al_tail(ks), kmap, k);
    } else if (al_eq(k, cur)) {
      return xa_air_ptw_kmap_uniform(al_tail(ks), kmap, cur);
    } else {
      return nullptr;
    }
  }
}

/// Return the single uniform kind symbol of `sk` (for GFP return-kind seeding), or nil for heterogeneous `'mix` maps.
[[nodiscard]] AlVal xa_air_ptw_sk_uniform(auto sk) {
  if (al_is_null(sk)) {
    return nullptr;
  } else if (al_is_sym(sk)) {
    if (al_truthy(xa_air_ptw_kind_ok_p(sk))) {
      return sk;
    } else {
      return nullptr;
    }
  } else if (al_is_map(sk)) {
    return xa_air_ptw_kmap_uniform(al_map_keys(sk), sk, nullptr);
  } else {
    return nullptr;
  }
}

/// True when at least two entries of `plist` require the same container kind `want-k` (requiring disjoint provenance roots).
[[nodiscard]] AlVal xa_air_ptw_kind_dup_p(auto plist, auto sk, auto want_k, auto seen) {
  if (al_is_null(plist)) {
    return nullptr;
  } else if (al_eq(xa_air_ptw_param_kind(sk, al_head(al_head(plist))), want_k)) {
    if (al_truthy(seen)) {
      return true;
    } else {
      return xa_air_ptw_kind_dup_p(al_tail(plist), sk, want_k, true);
    }
  } else {
    return xa_air_ptw_kind_dup_p(al_tail(plist), sk, want_k, seen);
  }
}

/// Seed entry provenance state `pnm -> ('any . pidx)` for local demand-driven writable-param discovery.
// local
[[nodiscard]] AlVal xa_air_ptw_seed_prov(auto vps, auto acc) {
  if (al_is_null(vps)) {
    return acc;
  } else {
    const auto p = al_head(vps);
    return xa_air_ptw_seed_prov(
      al_tail(vps),
      al_put(acc, al_tail(p), al_cons(al_sym("any"), al_head(p)))
    );
  }
}

/// Transfer one block's instructions for local provenance discovery (propagates entry param index across copies and FBIP sets).
// local
[[nodiscard]] AlVal xa_air_ptw_prov_xfer(auto insts, auto i, auto n, auto st) {
  if (i >= n) {
    return st;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = xa_air_pwf_op(ins);
    const auto args = xa_air_inst_args(ins);
    const auto dst = xa_air_pwf_dst(ins);
    if (al_equal(op, "l.copy") || al_equal(op, "h.refine")) {
      const auto v = al_if(al_is_pair(args), [&]() { return xa_air_pwf_var(al_head(args)); }, [&]() { return nullptr; });
      const auto vk = al_if(al_is_null(v), [&]() { return nullptr; }, [&]() { return al_get(st, v); });
      const auto st1 = [&]() -> AlVal {
        if (al_is_null(dst)) {
          return st;
        } else if (al_is_null(vk)) {
          return xa_air_pwf_kill(st, dst);
        } else {
          return al_put(st, dst, vk);
        }
      }();
      return xa_air_ptw_prov_xfer(insts, al_fx_add(i, int64_t{1}), n, st1);
    } else if (al_equal(op, "call.rt") && al_truthy(xa_air_ptw_fbip_rt_p(xa_air_v_callee_name(args)))) {
      const auto v = al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return xa_air_pwf_var(al_nth(int64_t{1}, args)); }, [&]() { return nullptr; });
      const auto ve = al_if(al_is_null(v), [&]() { return nullptr; }, [&]() { return al_get(st, v); });
      const auto st1 = al_if(((!al_is_null(ve)) && (!al_is_null(dst))), [&]() { return al_put(st, dst, ve); }, [&]() { return xa_air_ptw_kill_dsts(xa_air_inst_dsts(ins), st); });
      return xa_air_ptw_prov_xfer(insts, al_fx_add(i, int64_t{1}), n, st1);
    } else {
      return xa_air_ptw_prov_xfer(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        xa_air_ptw_kill_dsts(xa_air_inst_dsts(ins), st)
      );
    }
  }
}

/// Single RPO pass for local entry-parameter provenance discovery.
// local
[[nodiscard]] AlVal xa_air_ptw_prov_pass(auto rpo, auto blocks, auto preds, auto deadf, auto exits, auto entry_st, auto strict_p) {
  if (al_is_null(rpo)) {
    return exits;
  } else {
    const auto b = al_head(rpo);
    if (al_has(deadf, b)) {
      return xa_air_ptw_prov_pass(al_tail(rpo), blocks, preds, deadf, exits, entry_st, strict_p);
    } else {
      const auto blk = al_vec_ref(blocks, b);
      const auto es = al_get(preds, b);
      const auto bps = xa_air_blk_params(blk);
      const auto st0 = [&]() -> AlVal {
        if ((b == int64_t{0}) && al_is_null(es)) {
          return entry_st;
        } else if (b == int64_t{0}) {
          return al_tail(xa_air_ptw_join_edges(es, exits, bps, entry_st, AlMap{}, nullptr, strict_p, deadf));
        } else {
          const auto jr = xa_air_ptw_join_edges(es, exits, bps, AlMap{}, AlMap{}, true, strict_p, deadf);
          return xa_air_r2m_merge_map(
            al_map_keys(al_tail(jr)),
            al_tail(jr),
            xa_air_ptw_kill_params(bps, al_head(jr))
          );
        }
      }();
      const auto insts = xa_air_blk_insts(blk);
      const auto st1 = xa_air_ptw_prov_xfer(insts, int64_t{0}, xa_air_v_ninsts(insts), st0);
      return xa_air_ptw_prov_pass(
        al_tail(rpo),
        blocks,
        preds,
        deadf,
        al_put(exits, b, st1),
        entry_st,
        strict_p
      );
    }
  }
}

/// Bounded fixpoint for local entry-parameter provenance discovery.
// local
[[nodiscard]] AlVal xa_air_ptw_prov_fp(auto rpo, auto blocks, auto preds, auto deadf, auto est, auto exits, auto prev, auto rounds) {
  if (rounds <= int64_t{0}) {
    return nullptr;
  } else {
    const auto nex = xa_air_ptw_prov_pass(rpo, blocks, preds, deadf, exits, est, (!al_is_null(prev)));
    if ((!al_is_null(prev)) && al_equal(nex, prev)) {
      return nex;
    } else {
      return xa_air_ptw_prov_fp(
        rpo,
        blocks,
        preds,
        deadf,
        est,
        nex,
        nex,
        al_fx_sub(rounds, int64_t{1})
      );
    }
  }
}

/// Flatten per-block provenance exits `ex` into a `var -> pidx` map for caller-to-callee argument resolution.
// local
[[nodiscard]] AlVal xa_air_ptw_flat_st(auto ks, auto st, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    const auto r = xa_air_ptw_vroot(al_get(st, k));
    return xa_air_ptw_flat_st(
      al_tail(ks),
      st,
      al_if(al_is_int(r), [&]() { return al_put(acc, k, r); }, [&]() { return acc; })
    );
  }
}

/// Collect `var -> pidx` across all converged blocks in `ex` (seeded with direct entry params `vps`).
// local
[[nodiscard]] AlVal xa_air_ptw_flat_exits(auto bs, auto ex, auto acc) {
  if (al_is_null(bs)) {
    return acc;
  } else {
    const auto st = al_get(ex, al_head(bs));
    return xa_air_ptw_flat_exits(
      al_tail(bs),
      ex,
      al_if(al_is_null(st), [&]() { return acc; }, [&]() { return xa_air_ptw_flat_st(al_map_keys(st), st, acc); })
    );
  }
}

/// Map each local setter site's container root to its required kind in `kmap`; returns `(kmap . unmatched-p)` or `'conflict`.
// local
[[nodiscard]] AlVal xa_air_ptw_sites_kmap(auto sites, auto ex, auto kmap, auto unm) {
  if (al_is_null(sites)) {
    return al_cons(kmap, unm);
  } else {
    const auto s = al_head(sites);
    const auto st = al_get(ex, al_nth(int64_t{0}, s));
    const auto ve = al_if(al_is_null(st), [&]() { return nullptr; }, [&]() { return al_get(st, al_nth(int64_t{4}, s)); });
    const auto pidx = xa_air_ptw_vroot(ve);
    const auto sk = al_nth(int64_t{5}, s);
    if (!al_is_int(pidx)) {
      return xa_air_ptw_sites_kmap(al_tail(sites), ex, kmap, true);
    } else {
      const auto old = al_get(kmap, pidx);
      if ((!al_is_null(old)) && (!(al_eq(old, sk)))) {
        return al_sym("conflict");
      } else if (al_is_null(old) && (al_len(kmap) >= int64_t{4})) {
        return al_sym("conflict");
      } else {
        return xa_air_ptw_sites_kmap(al_tail(sites), ex, al_put(kmap, pidx, sk), unm);
      }
    }
  }
}

/// Take at most `n` entries from list `xs` in order.
// local
[[nodiscard]] AlVal xa_air_ptw_take_n(auto xs, int64_t n, auto acc) {
  if (al_is_null(xs) || (n <= int64_t{0})) {
    return al_reverse(acc);
  } else {
    return xa_air_ptw_take_n(al_tail(xs), al_fx_sub(n, int64_t{1}), al_cons(al_head(xs), acc));
  }
}

/// Build a uniform `pidx -> sk` map for every `(pidx . _)` in `plist`.
// local
[[nodiscard]] AlVal xa_air_ptw_uniform_kmap(auto plist, auto sk, auto acc) {
  if (al_is_null(plist)) {
    return acc;
  } else {
    return xa_air_ptw_uniform_kmap(al_tail(plist), sk, al_put(acc, al_head(al_head(plist)), sk));
  }
}

/// Try uniform-kind prefixes of `vps` of lengths `k..4` in ascending order so unannotated non-container tail params stay out.
// local
[[nodiscard]] AlVal xa_air_ptw_try_uniform_prefix(auto k, auto rpo, auto blocks, auto preds, auto deadf, auto sites, auto vps, auto sk0) {
  if (k > int64_t{4}) {
    return nullptr;
  } else {
    const auto vk = xa_air_ptw_take_n(vps, al_narrow<int64_t>(k), nullptr);
    if (al_truthy(xa_air_ptw_local_sites_ok_p(rpo, blocks, preds, deadf, sites, vk, sk0))) {
      return al_list(vk, xa_air_ptw_uniform_kmap(vk, sk0, AlMap{}));
    } else if (xa_list_len(vk) < k) {
      return nullptr;
    } else {
      return xa_air_ptw_try_uniform_prefix(
        al_fx_add(k, int64_t{1}),
        rpo,
        blocks,
        preds,
        deadf,
        sites,
        vps,
        sk0
      );
    }
  }
}

/// Discover exact `(plist kmap prov-m)` for one PTW candidate (supports `'mix` kinds and up to 4 writable params), or nil.
/// Uses forward RPO pass `ex1` to seed `prov-m` (and callee-rejoined loop-param sites) so back-edges fed by callee twin
/// returns do not erase entry-param provenance before `prop-kinds`; `xa-air-ptw-verify-fp` enforces full strict soundness.
[[nodiscard]] AlVal xa_air_ptw_infer_local(auto rpo, auto blocks, auto preds, auto deadf, auto sites, auto vps, auto callees) {
  const auto est = xa_air_ptw_seed_prov(vps, AlMap{});
  const auto ex1 = xa_air_ptw_prov_pass(rpo, blocks, preds, deadf, AlMap{}, est, nullptr);
  const auto ex = xa_air_ptw_prov_fp(rpo, blocks, preds, deadf, est, ex1, ex1, int64_t{7});
  const auto pm0 = xa_air_ptw_flat_st(al_map_keys(est), est, AlMap{});
  const auto pm1 = xa_air_ptw_flat_exits(al_map_keys(ex1), ex1, pm0);
  const auto prov_m = al_if(al_is_null(ex), [&]() { return pm1; }, [&]() { return xa_air_ptw_flat_exits(al_map_keys(ex), ex, pm1); });
  if (al_is_null(sites)) {
    return al_list(nullptr, AlMap{}, prov_m);
  } else if (al_is_null(ex)) {
    return nullptr;
  } else {
    const auto kr0 = xa_air_ptw_sites_kmap(sites, ex, AlMap{}, nullptr);
    const auto kr = al_if((al_is_pair(kr0) && al_truthy(al_tail(kr0)) && al_is_pair(callees)), [&]() { return xa_air_ptw_sites_kmap(sites, ex1, AlMap{}, nullptr); }, [&]() { return kr0; });
    if (al_eq(kr, al_sym("conflict"))) {
      return nullptr;
    } else if (!al_truthy(al_tail(kr))) {
      const auto km = al_head(kr);
      if (al_len(km) == int64_t{0}) {
        return nullptr;
      } else {
        return al_list(xa_air_ptw_filter_vps(vps, km, nullptr), km, prov_m);
      }
    } else if (al_is_pair(callees)) {
      return al_list(xa_air_ptw_filter_vps(vps, al_head(kr), nullptr), al_head(kr), prov_m);
    } else {
      const auto sk0 = xa_air_ptw_sites_kind(sites, nullptr);
      if (al_is_null(sk0) || al_eq(sk0, al_sym("mix"))) {
        return nullptr;
      } else {
        const auto pr = xa_air_ptw_try_uniform_prefix(int64_t{1}, rpo, blocks, preds, deadf, sites, vps, sk0);
        if (al_is_null(pr)) {
          return nullptr;
        } else {
          return al_list(al_nth(int64_t{0}, pr), al_nth(int64_t{1}, pr), prov_m);
        }
      }
    }
  }
}

/// Merge callee `cplist`/`csk` parameter demands for call args `cargs` into caller `kmap`, or return `'conflict`.
// local
[[nodiscard]] AlVal xa_air_ptw_prop_merge_args(auto cplist, auto cargs, auto csk, auto prov_m, auto kmap) {
  if (al_is_null(cplist) || al_eq(kmap, al_sym("conflict"))) {
    return kmap;
  } else {
    const auto cidx = al_head(al_head(cplist));
    const auto ck = xa_air_ptw_param_kind(csk, cidx);
    const auto ca = al_nth(cidx, cargs);
    const auto cv = al_if(al_is_null(ca), [&]() { return nullptr; }, [&]() { return xa_air_pwf_var(ca); });
    const auto pidx = al_if(al_is_null(cv), [&]() { return nullptr; }, [&]() { return al_get(prov_m, cv); });
    if (al_is_null(ck) || (!al_is_int(pidx))) {
      return xa_air_ptw_prop_merge_args(al_tail(cplist), cargs, csk, prov_m, kmap);
    } else {
      const auto old = al_get(kmap, pidx);
      if ((!al_is_null(old)) && (!(al_eq(old, ck)))) {
        return al_sym("conflict");
      } else if (al_is_null(old) && (al_len(kmap) >= int64_t{4})) {
        return al_sym("conflict");
      } else {
        return xa_air_ptw_prop_merge_args(al_tail(cplist), cargs, csk, prov_m, al_put(kmap, pidx, ck));
      }
    }
  }
}

/// Propagate per-param writable kind demands from candidate callees `cs` into caller `kmap` (up to 4 writable params).
[[nodiscard]] AlVal xa_air_ptw_prop_callees(auto cs, auto cands, auto prov_m, auto kmap) {
  if (al_is_null(cs) || al_eq(kmap, al_sym("conflict"))) {
    return kmap;
  } else {
    const auto c = al_head(cs);
    const auto cr = al_get(cands, al_head(al_tail(c)));
    if (al_is_null(cr) || (!al_truthy(xa_air_ptw_sk_nonempty_p(al_at_c<3>(cr))))) {
      return xa_air_ptw_prop_callees(al_tail(cs), cands, prov_m, kmap);
    } else {
      return xa_air_ptw_prop_callees(
        al_tail(cs),
        cands,
        prov_m,
        xa_air_ptw_prop_merge_args(
          al_at_c<1>(cr),
          al_tail(al_tail(c)),
          al_at_c<3>(cr),
          prov_m,
          kmap
        )
      );
    }
  }
}

/// Self-test helper verifying 3-param same-kind pairwise aliasing rejection (`0==1`, `0==2`, `1==2`) and heterogeneous
/// `'mix` kind-map validation (including mixed `{i64, f64, f64}` aliasing rejection) in `xa-air-ptw-call-args-ok-p`.
[[nodiscard]] AlVal xa_air_ptw_st_mix3_ok_p() {
  const auto st = al_put(al_put(al_put(al_put(al_put(AlMap{}, "a", al_cons(al_sym("f64"), "ra")), "b", al_cons(al_sym("f64"), "rb")), "c", al_cons(al_sym("f64"), "rc")), "iv", al_cons(al_sym("i64"), "ri")), "uv", al_cons(al_sym("u8"), "ru"));
  const auto pl3 = al_list(al_cons(int64_t{0}, "p0"), al_cons(int64_t{1}, "p1"), al_cons(int64_t{2}, "p2"));
  const auto km3 = al_put(al_put(al_put(AlMap{}, int64_t{0}, al_sym("i64")), int64_t{1}, al_sym("f64")), int64_t{2}, al_sym("u8"));
  const auto km_dup = al_put(al_put(al_put(AlMap{}, int64_t{0}, al_sym("i64")), int64_t{1}, al_sym("f64")), int64_t{2}, al_sym("f64"));
  return al_and(
    xa_air_ptw_call_args_ok_p(
      pl3,
      al_list(
        al_list(al_sym("var"), "a"),
        al_list(al_sym("var"), "b"),
        al_list(al_sym("var"), "c")
      ),
      st,
      al_sym("f64")
    ),
    [&]() -> AlVal {
      return al_and(
        (!(al_truthy(xa_air_ptw_call_args_ok_p(
          pl3,
          al_list(
            al_list(al_sym("var"), "a"),
            al_list(al_sym("var"), "a"),
            al_list(al_sym("var"), "c")
          ),
          st,
          al_sym("f64")
        )))),
        [&]() -> AlVal {
          return al_and(
            (!(al_truthy(xa_air_ptw_call_args_ok_p(
              pl3,
              al_list(
                al_list(al_sym("var"), "a"),
                al_list(al_sym("var"), "b"),
                al_list(al_sym("var"), "a")
              ),
              st,
              al_sym("f64")
            )))),
            [&]() -> AlVal {
              return al_and(
                (!(al_truthy(xa_air_ptw_call_args_ok_p(
                  pl3,
                  al_list(
                    al_list(al_sym("var"), "a"),
                    al_list(al_sym("var"), "b"),
                    al_list(al_sym("var"), "b")
                  ),
                  st,
                  al_sym("f64")
                )))),
                [&]() -> AlVal {
                  return al_and(
                    xa_air_ptw_call_args_ok_p(
                      pl3,
                      al_list(
                        al_list(al_sym("var"), "iv"),
                        al_list(al_sym("var"), "a"),
                        al_list(al_sym("var"), "uv")
                      ),
                      st,
                      km3
                    ),
                    [&]() -> AlVal {
                      return al_and(
                        (!(al_truthy(xa_air_ptw_call_args_ok_p(
                          pl3,
                          al_list(
                            al_list(al_sym("var"), "a"),
                            al_list(al_sym("var"), "iv"),
                            al_list(al_sym("var"), "uv")
                          ),
                          st,
                          km3
                        )))),
                        [&]() -> AlVal {
                          return al_and(
                            xa_air_ptw_call_args_ok_p(
                              pl3,
                              al_list(
                                al_list(al_sym("var"), "iv"),
                                al_list(al_sym("var"), "a"),
                                al_list(al_sym("var"), "b")
                              ),
                              st,
                              km_dup
                            ),
                            [&]() -> AlVal {
                              return (!(al_truthy(xa_air_ptw_call_args_ok_p(
                                pl3,
                                al_list(
                                  al_list(al_sym("var"), "iv"),
                                  al_list(al_sym("var"), "a"),
                                  al_list(al_sym("var"), "a")
                                ),
                                st,
                                km_dup
                              ))));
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

