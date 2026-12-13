// [Alien pure view (cpp) | 232 fns, 0 structs | 0 effectful]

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
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}

[[nodiscard]] bool xao_rest_kw_p(auto x);
[[nodiscard]] AlVal xao_collect_match_subpat_vars(auto pat, auto acc);
[[nodiscard]] AlVal xao_collect_match_pat_vars_list(auto pats, auto acc);
[[nodiscard]] AlVal xao_push_vec_or_pair(auto xs, auto stk);
[[nodiscard]] AlVal xao_tyuse_bind(auto aparams, auto args, auto subst, auto acc);
[[nodiscard]] bool xao_refine_type_form_p(auto expr, auto cur_al, auto visiting);
[[nodiscard]] bool xao_decl_generic_head_p(std::string s, auto cur_al);
[[nodiscard]] bool xao_refine_base_known_p(std::string s, auto tpset, auto cur_al);
[[nodiscard]] AlVal xao_builtin_type_ctor_p(auto s);
[[nodiscard]] AlVal xao_tctx_aliases(auto tctx);
[[nodiscard]] bool xao_valid_fn_eff_spec_ctx_p(auto eff, auto epset, auto subst, int64_t depth);
[[nodiscard]] AlVal xao_type_expr_sym_step(auto expr, auto intarg, auto subst, auto visiting, auto depth, auto cur_al, auto rem, auto tpset, auto epset, auto allow_user, auto aliases);
[[nodiscard]] AlVal xao_type_expr_app_step(auto expr, auto intarg, auto subst, auto visiting, auto depth, auto cur_al, auto rem, auto tpset, auto epset, auto allow_user, auto aliases);
[[nodiscard]] AlVal xao_collect_and_validate_aliases_with(auto forms, auto base_aliases, auto mod_tdecls);
[[nodiscard]] AlVal xao_ret_pred_head_p(auto p0);
[[nodiscard]] bool xao_type_hdr_valid_p(auto hdr);
[[nodiscard]] AlVal xao_type_hdr_name(auto hdr);
[[nodiscard]] AlVal xao_type_hdr_params(auto hdr);
[[nodiscard]] AlVal xao_prefix_ret_type(auto prefix);
[[nodiscard]] AlVal xao_defun_head_p(auto sym);
[[nodiscard]] bool xao_valid_cap_sym_p(auto sym);
template <typename A = AlVal, typename B = AlVal>
[[nodiscard]] std::vector<std::pair<A, B>> xao_push_exprs_sh(std::vector<A> exprs, B sh, std::vector<std::pair<A, B>> stk);
[[nodiscard]] AlVal xao_build_ctors_from_aliases(auto aliases);

/// Conservative pure (non-effectful) allowlist: ops with no side effects,
/// I/O, actor, JIT, or mutation. Totality / trap-freedom is tracked separately
/// by xao-total-expr-p so partial pure ops (car, f32-vec-ref, *-get-or,
/// list-head-or, try-parse-lisp, etc.) are never dropped or reordered across traps.
[[nodiscard]] AlVal xao_pure_op_p(auto sym) {
  const auto xar_case_k = sym;
  if (al_equal(xar_case_k, al_sym("+"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("-"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("*"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fx+"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fx-"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fx*"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fxand"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fxor"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fxxor"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fxshl"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fxshr"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fx<"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fx>"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fx<="))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fx>="))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("fx="))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("<"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym(">"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("<="))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym(">="))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("="))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("eq"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("equal"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("not"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("null"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("pairp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("numberp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("stringp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("symbolp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("vecp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("mapp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("pidp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("cons"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("list"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("vec"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("vec-make"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("car"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("cdr"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("len"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("length"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("string-length"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("vec-len"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("vec-append"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("vec-push"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("vec-sub"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("vec-take"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("vec-drop"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("vec-tail"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("map-len"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("map-get-or"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("get-or"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("vec-get-or"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("pvec-get-or"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("list-head-or"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("try-parse-lisp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f64"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("%f64"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f64+"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f64-"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f64*"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f64<"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f64>"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f64="))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f64-floor"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f64-ceil"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f64-trunc"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f64-vec-make"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f32-vec-make"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f32-vec-from-list"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f32-vecp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f64-vecp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f32-vec-len"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f32-vec-ref"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f32-vec-set"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f32-vec-dot"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f32-vec-add"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f32-vec-scale"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f32-vec-sum"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("i32-vec-make"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("i32-vec-from-list"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("i32-vecp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("i32-vec-len"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("i32-vec-ref"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("i32-vec-set"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("i32-vec-add"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("i32-vec-dot"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("i32-vec-sum"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("u8-vec-make"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("u8-vec-from-list"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("u8-vecp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("u8-vec-len"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("u8-vec-ref"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("u8-vec-set"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("u8-vec-u16-at"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("u8-vec-u32-at"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("u8-vec-u56-at"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("u8-vec-set-u16"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("u8-vec-set-u32"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("u8-vec-set-u56"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("u8-vec-copy"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("u8-vec-fill"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("u8-vec-eq-range"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("u8-vec-find"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("u8-vec-sum"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("crc32-ieee-str"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("crc32-ieee-u8-vec"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("adler32-update"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("adler32-combine"))) {
    return true;
  } else {
    return nullptr;
  }
}

/// Return true if a symbol starts with '!' (capability tag or linear type sigil).
[[nodiscard]] AlVal xao_sym_bang_p(auto x) {
  return al_and(
    al_is_sym(x),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto s = al_str(x);
        return ((al_len(s) > int64_t{0}) && (al_at_c<0>(s) == int64_t{33}));
      }();
    }
  );
}

/// Check whether a type annotation names the fixnum-backed machine integer (i64 or fixnum): the only integer type
/// whose values are known to carry the 61-bit fix61 range the fixnum-only rewrite families assume.
[[nodiscard]] AlVal xao_i64_type_p(auto ty) {
  return al_and(
    al_is_sym(ty),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto s = al_string_downcase(al_str(ty));
        return (al_equal(s, "i64") || al_equal(s, "fixnum"));
      }();
    }
  );
}

/// Check whether a type annotation names the exact arbitrary-precision integer `int` (alias `integer`). It carries no
/// fix61 range, so wrap-or-trap fixnum reasoning is unavailable on it even though its values are exact integers.
[[nodiscard]] AlVal xao_exact_int_type_p(auto ty) {
  return al_and(
    al_is_sym(ty),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto s = al_string_downcase(al_str(ty));
        return (al_equal(s, "int") || al_equal(s, "integer"));
      }();
    }
  );
}

/// Check whether a type annotation names the numeric union `num` (alias `number`), which widens from i64, int and
/// f64; a `num` value may be a float, so arithmetic over it is unmodelled here and every such rewrite fails closed.
[[nodiscard]] AlVal xao_num_type_p(auto ty) {
  return al_and(
    al_is_sym(ty),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto s = al_string_downcase(al_str(ty));
        return (al_equal(s, "num") || al_equal(s, "number"));
      }();
    }
  );
}

/// Check whether a type annotation names an exact integer type: the fixnum-backed i64/fixnum or the
/// arbitrary-precision int/integer. Exactness alone never licenses a fixnum-only rewrite (see xao-i64-type-p).
[[nodiscard]] AlVal xao_int_type_p(auto ty) {
  return al_or(xao_i64_type_p(ty), [&]() -> AlVal { return xao_exact_int_type_p(ty); });
}

/// Unwrap a Wave-T12 refinement type `(Base binder pred ...)` to its base, bounded so a malformed or cyclic
/// annotation cannot loop; any other annotation is returned unchanged.
// local
[[nodiscard]] AlVal xao_decl_type_base(auto ty, int64_t depth) {
  if ((depth < int64_t{32}) && xao_refine_type_form_p(ty, nullptr, nullptr)) {
    return xao_decl_type_base(al_head(ty), al_fx_add(depth, int64_t{1}));
  } else {
    return ty;
  }
}

/// Map a declared binder or parameter annotation to the type-environment kind it forces, or nil when the annotation
/// decides nothing: `int` binds the exact-integer kind (no fix61 facts) and `num` the fail-closed numeric kind, so
/// neither can ever be refined into a fixnum fact by the surrounding RHS or call-site inference. A Wave-T12
/// refinement is classified by its base, so `(int p (>= p 0))` keeps the exact-integer kind of `int`.
[[nodiscard]] AlVal xao_declared_type_kind(auto ty) {
  const auto base = xao_decl_type_base(ty, int64_t{0});
  if (al_truthy(xao_exact_int_type_p(base))) {
    return al_sym("exact-int");
  } else if (al_truthy(xao_num_type_p(base))) {
    return al_sym("num");
  } else {
    return xao_t15_decl_kind(base, nullptr, nullptr);
  }
}

/// Resolve a declared annotation to the fail-closed kind it forces, following `(type ...)` aliases (0-parameter and
/// generic, substituting the arguments at the use site) and unwrapping Wave-T12 refinements, with the usual cycle
/// and depth guards, so `(type PosInt (int p (>= p 0)))`, a plain `(type MyInt int)` and `(type (Id a) a)` applied
/// as `(Id num)` all keep the fail-closed kind of their base instead of looking like an unknown type.
// local
[[nodiscard]] AlVal xao_decl_kind_resolve(auto ty, auto subst, auto aliases, auto visiting, int64_t depth) {
  const auto base = xao_decl_type_base(ty, int64_t{0});
  if (al_truthy(xao_exact_int_type_p(base))) {
    return al_sym("exact-int");
  } else if (al_truthy(xao_num_type_p(base))) {
    return al_sym("num");
  } else if (!(al_is_null(xao_t15_decl_kind(base, subst, aliases)))) {
    return al_sym("num");
  } else if (depth >= int64_t{24}) {
    return nullptr;
  } else if (al_truthy(xao_non_nil_sym_p(base))) {
    const auto s = al_string_downcase(al_str(base));
    if ((!al_is_null(subst)) && al_has(subst, s)) {
      return xao_decl_kind_resolve(
        al_get(subst, s),
        nullptr,
        aliases,
        visiting,
        al_fx_add(depth, int64_t{1})
      );
    } else if (al_is_null(aliases) || al_has(visiting, s) || (!(al_has(aliases, s)))) {
      return nullptr;
    } else {
      const auto entry = al_get(aliases, s);
      if (al_eq(al_at_c<0>(entry), al_sym("alias")) && al_is_null(al_at_c<1>(entry))) {
        const auto eal = al_if(((al_len(entry) > int64_t{3}) && (!al_is_null(al_at_c<3>(entry)))), [&]() { return al_at_c<3>(entry); }, [&]() { return aliases; });
        return xao_decl_kind_resolve(
          al_at_c<2>(entry),
          nullptr,
          eal,
          al_put(visiting, s, true),
          al_fx_add(depth, int64_t{1})
        );
      } else {
        return nullptr;
      }
    }
  } else if (al_is_pair(base) &&
    al_truthy(xao_proper_list_p(base)) &&
    al_truthy(xao_non_nil_sym_p(al_head(base))) &&
    (!al_is_null(aliases))) {
    const auto s = al_string_downcase(al_str(al_head(base)));
    const auto args = al_tail(base);
    if (al_has(visiting, s) || (!(al_has(aliases, s)))) {
      return nullptr;
    } else {
      const auto entry = al_get(aliases, s);
      if (al_eq(al_at_c<0>(entry), al_sym("alias")) &&
        (!al_is_null(al_at_c<1>(entry))) &&
        (xao_proper_list_len(args) == xao_proper_list_len(al_at_c<1>(entry)))) {
        const auto eal = al_if(((al_len(entry) > int64_t{3}) && (!al_is_null(al_at_c<3>(entry)))), [&]() { return al_at_c<3>(entry); }, [&]() { return aliases; });
        return xao_decl_kind_resolve(
          al_at_c<2>(entry),
          xao_tyuse_bind(al_at_c<1>(entry), args, subst, AlMap{}),
          eal,
          al_put(visiting, s, true),
          al_fx_add(depth, int64_t{1})
        );
      } else {
        return nullptr;
      }
    }
  } else {
    return nullptr;
  }
}

/// Alias-aware declared kind: same contract as xao-declared-type-kind, but an annotation naming a declared alias is
/// followed to its target first, so an `int` or `num` reached through an alias still fails closed.
[[nodiscard]] AlVal xao_declared_type_kind_al(auto ty, auto aliases) {
  if (al_is_null(aliases)) {
    return xao_declared_type_kind(ty);
  } else {
    return xao_decl_kind_resolve(ty, nullptr, aliases, AlMap{}, int64_t{0});
  }
}

/// Check whether a type annotation names a list type (bare list or parameterized (list T)).
[[nodiscard]] AlVal xao_list_type_p(auto ty) {
  return ((al_is_sym(ty) && al_equal(al_string_downcase(al_str(ty)), "list")) ||
    (al_is_pair(ty) &&
      al_is_sym(al_head(ty)) &&
      al_equal(al_string_downcase(al_str(al_head(ty))), "list")));
}

/// Extract the bound variable symbol from an untyped or typed let/let* binding pair (rejecting `&rest` and malformed shapes).
[[nodiscard]] AlVal xao_bind_var_sym(auto b) {
  if (!al_is_pair(b)) {
    return nullptr;
  } else if (al_is_null(al_head(b))) {
    return al_sym("__xa_nil_sym");
  } else if (al_is_sym(al_head(b)) && (!xao_rest_kw_p(al_head(b)))) {
    return al_head(b);
  } else if (al_is_pair(al_head(b)) &&
    al_truthy(xao_list_len_eq(al_head(b), int64_t{2})) &&
    al_is_null(al_head(al_head(b)))) {
    return al_sym("__xa_nil_sym");
  } else if (al_is_pair(al_head(b)) &&
    al_truthy(xao_list_len_eq(al_head(b), int64_t{2})) &&
    al_is_sym(al_head(al_head(b))) &&
    (!xao_rest_kw_p(al_head(al_head(b))))) {
    return al_head(al_head(b));
  } else {
    return nullptr;
  }
}

/// Extract the optional type annotation from a typed let/let* binding pair.
[[nodiscard]] AlVal xao_bind_var_type(auto b) {
  if (al_is_pair(b) &&
    al_is_pair(al_head(b)) &&
    al_is_pair(al_tail(al_head(b))) &&
    al_is_null(al_tail(al_tail(al_head(b))))) {
    return al_head(al_tail(al_head(b)));
  } else {
    return nullptr;
  }
}

/// Return true if a form is the `&rest` variadic parameter keyword symbol.
[[nodiscard]] bool xao_rest_kw_p(auto x) {
  return (al_truthy(xao_non_nil_sym_p(x)) && al_equal(al_string_downcase(al_str(x)), "&rest"));
}

/// Return true if a declared type annotation is non-empty and names no exact integer type (so neither i64/fixnum nor
/// int/integer); such a binder gets no integer facts at all.
[[nodiscard]] bool xao_non_int_type_p(auto ty) {
  return ((!al_is_null(ty)) && (!al_truthy(xao_int_type_p(ty))));
}

/// Extract the parameter symbol from a bare, typed, or refined function parameter spec, skipping `&rest`.
[[nodiscard]] AlVal xao_param_sym(auto p) {
  if (al_is_null(p)) {
    return al_sym("__xa_nil_sym");
  } else if (xao_rest_kw_p(p)) {
    return nullptr;
  } else if (al_is_sym(p)) {
    return p;
  } else if (al_is_pair(p) &&
    (al_is_null(al_head(p)) || al_is_sym(al_head(p))) &&
    (!xao_rest_kw_p(al_head(p))) &&
    al_is_pair(al_tail(p)) &&
    (al_is_null(al_tail(al_tail(p))) ||
      (al_is_pair(al_tail(al_tail(p))) && al_is_null(al_tail(al_tail(al_tail(p))))))) {
    if (al_is_null(al_head(p))) {
      return al_sym("__xa_nil_sym");
    } else {
      return al_head(p);
    }
  } else {
    return nullptr;
  }
}

/// Extract the optional type annotation from a typed or refined function parameter spec.
[[nodiscard]] AlVal xao_param_type(auto p) {
  if (al_is_pair(p) &&
    (al_is_null(al_head(p)) || al_is_sym(al_head(p))) &&
    (!xao_rest_kw_p(al_head(p))) &&
    al_is_pair(al_tail(p)) &&
    (al_is_null(al_tail(al_tail(p))) ||
      (al_is_pair(al_tail(al_tail(p))) && al_is_null(al_tail(al_tail(al_tail(p))))))) {
    return al_head(al_tail(p));
  } else {
    return nullptr;
  }
}

/// Record all parameter names from a parameter list into the lexical shadow map.
[[nodiscard]] XaoShadowSet xao_shadow_add_params(std::vector<AlVal> params, XaoShadowSet shadow) {
  if (al_list_empty(params)) {
    return shadow;
  } else {
    const auto ps = xao_param_sym(al_head(params));
    if (al_is_null(ps)) {
      return xao_shadow_add_params(al_tail(params), shadow);
    } else {
      return xao_shadow_add_params(al_tail(params), al_put(shadow, ps, true));
    }
  }
}

/// Record a list of bound variable symbols (including nil sentinel) into the lexical shadow map.
[[nodiscard]] XaoShadowSet xao_shadow_add_syms(std::vector<AlVal> syms, XaoShadowSet shadow) {
  if (al_list_empty(syms)) {
    return shadow;
  } else {
    const auto s = al_head(syms);
    if (al_is_null(s)) {
      return xao_shadow_add_syms(al_tail(syms), al_put(shadow, al_sym("__xa_nil_sym"), true));
    } else if (al_is_sym(s)) {
      return xao_shadow_add_syms(al_tail(syms), al_put(shadow, s, true));
    } else {
      return xao_shadow_add_syms(al_tail(syms), shadow);
    }
  }
}

/// Remove shadowed symbols from the known integer/list/non-int type environment.
[[nodiscard]] XaoSymAnyMap xao_intvars_del_syms(std::vector<AlVal> syms, XaoSymAnyMap iv) {
  if (al_list_empty(syms)) {
    return iv;
  } else {
    const auto s = al_head(syms);
    if (al_is_sym(s)) {
      return xao_intvars_del_syms(al_tail(syms), al_del(iv, s));
    } else {
      return xao_intvars_del_syms(al_tail(syms), iv);
    }
  }
}

/// Mark setq-mutated symbols as `'non-int` so mutation invalidates integer/list facts and blocks i64 laws on reassigned variables.
/// A variable whose kind came from an `int` or `num` type keeps a fail-closed numeric kind instead: its value is no
/// longer a known exact integer, but it may still be one, so no fixnum-only or custom rewrite may observe it.
[[nodiscard]] XaoSymAnyMap xao_intvars_del_mut_syms(std::vector<AlVal> syms, XaoSymAnyMap iv) {
  if (al_list_empty(syms)) {
    return iv;
  } else {
    const auto s = al_head(syms);
    if (al_is_sym(s)) {
      return xao_intvars_del_mut_syms(
        al_tail(syms),
        al_put(iv, s, (al_truthy(xao_var_is_nonfix_typed_p(s, iv)) ? al_sym("num") : al_sym("non-int")))
      );
    } else {
      return xao_intvars_del_mut_syms(al_tail(syms), iv);
    }
  }
}

/// Mark a list of newly bound pattern or binder symbols as `'non-int` in the type environment.
[[nodiscard]] XaoSymAnyMap xao_intvars_mark_non_int_syms(std::vector<AlVal> syms, XaoSymAnyMap iv) {
  if (al_list_empty(syms)) {
    return iv;
  } else {
    const auto s = al_head(syms);
    if (al_is_sym(s)) {
      return xao_intvars_mark_non_int_syms(al_tail(syms), al_put(iv, s, al_sym("non-int")));
    } else {
      return xao_intvars_mark_non_int_syms(al_tail(syms), iv);
    }
  }
}

/// Remove parameter names from the known integer/list type environment on inner binder entry.
[[nodiscard]] XaoSymAnyMap xao_intvars_del_params(std::vector<AlVal> params, XaoSymAnyMap iv) {
  if (al_list_empty(params)) {
    return iv;
  } else {
    const auto ps = xao_param_sym(al_head(params));
    if (al_is_null(ps)) {
      return xao_intvars_del_params(al_tail(params), iv);
    } else {
      return xao_intvars_del_params(al_tail(params), al_del(iv, ps));
    }
  }
}

/// Build a typed `'non-int` type-env entry carrying the declared type and its defining alias map for match-binder resolution.
[[nodiscard]] AlVal xao_mk_non_int_iv(auto ty, auto aliases) {
  if (al_is_null(ty)) {
    return al_sym("non-int");
  } else {
    return al_cons(al_sym("non-int"), al_cons(ty, aliases));
  }
}

/// Build a typed `'list` type-env entry carrying the declared list type and its defining alias map.
[[nodiscard]] AlVal xao_mk_list_iv(auto ty, auto aliases) {
  if (al_is_null(ty)) {
    return al_sym("list");
  } else {
    return al_cons(al_sym("list"), al_cons(ty, aliases));
  }
}

/// Return true if a type-environment entry represents a non-integer value (bare `'non-int` or typed `('non-int . (ty . al))`).
[[nodiscard]] bool xao_ivk_non_int_p(auto k) {
  return (al_eq(k, al_sym("non-int")) || (al_is_pair(k) && al_eq(al_head(k), al_sym("non-int"))));
}

/// Return true if a type-environment entry represents a list value (bare `'list` or typed `('list . (ty . al))`).
[[nodiscard]] bool xao_ivk_list_p(auto k) {
  return (al_eq(k, al_sym("list")) || (al_is_pair(k) && al_eq(al_head(k), al_sym("list"))));
}

/// Extract the `(ty . aliases)` pair from a typed `'non-int` or `'list` type-environment entry, or nil if untyped.
[[nodiscard]] AlVal xao_ivk_type_env(auto k) {
  if (al_is_pair(k) &&
    (al_eq(al_head(k), al_sym("non-int")) || al_eq(al_head(k), al_sym("list"))) &&
    al_is_pair(al_tail(k))) {
    return al_tail(k);
  } else {
    return nullptr;
  }
}

/// Tail-recursive binder parameter environment updater tracking `&rest` so both typed and bare rest params are marked `'non-int`;
/// a declared `int` or `num` binder takes its fail-closed kind instead of inheriting any outer fixnum fact.
[[nodiscard]] XaoSymAnyMap xao_intvars_update_binder_params_loop(std::vector<AlVal> params, XaoSymAnyMap iv, bool after_rest, auto aliases) {
  if (al_list_empty(params)) {
    return iv;
  } else {
    const auto p = al_head(params);
    if (xao_rest_kw_p(p)) {
      return xao_intvars_update_binder_params_loop(al_tail(params), iv, true, aliases);
    } else {
      const auto ps = xao_param_sym(p);
      const auto pt = xao_param_type(p);
      const auto dk = xao_declared_type_kind_al(pt, aliases);
      if (al_is_null(ps)) {
        return xao_intvars_update_binder_params_loop(al_tail(params), iv, after_rest, aliases);
      } else {
        return xao_intvars_update_binder_params_loop(
          al_tail(params),
          [&]() -> AlVal {
            if (after_rest) {
              return al_put(iv, ps, al_sym("non-int"));
            } else if (!al_is_null(dk)) {
              return al_put(iv, ps, dk);
            } else if (xao_non_int_type_p(pt)) {
              return al_put(iv, ps, xao_mk_non_int_iv(pt, aliases));
            } else {
              return al_del(iv, ps);
            }
          }(),
          after_rest,
          aliases
        );
      }
    }
  }
}

/// Update the type environment on lambda or bind/mv-let entry: drop outer facts and mark rest or non-int binders as `'non-int`.
[[nodiscard]] XaoSymAnyMap xao_intvars_update_binder_params(std::vector<AlVal> params, XaoSymAnyMap iv) {
  return xao_intvars_update_binder_params_loop(params, iv, false, nullptr);
}

/// Alias-aware lambda binder environment update: a binder annotated with a declared alias of `int` or `num` keeps
/// that fail-closed kind instead of reading as an unknown, non-integer type.
[[nodiscard]] XaoSymAnyMap xao_intvars_update_binder_params_al(std::vector<AlVal> params, XaoSymAnyMap iv, auto aliases) {
  return xao_intvars_update_binder_params_loop(params, iv, false, aliases);
}

/// Collect variable symbols bound by a match/recv-match pattern, skipping wildcards and literals. A bare
/// top-level `else` clause head is the catch-all and binds nothing; an `else` nested in a pattern is a variable.
[[nodiscard]] AlVal xao_collect_match_pat_vars(auto pat, auto acc) {
  if (al_eq(pat, al_sym("else"))) {
    return acc;
  } else {
    return xao_collect_match_subpat_vars(pat, acc);
  }
}

/// Collect variable symbols bound by a (sub-)pattern, where every symbol except `_`, `nil` and `t` binds.
[[nodiscard]] AlVal xao_collect_match_subpat_vars(auto pat, auto acc) {
  if (al_is_null(pat) || al_eq(pat, true) || al_is_int(pat) || al_is_str(pat)) {
    return acc;
  } else if (al_is_sym(pat)) {
    if (al_eq(pat, al_sym("_"))) {
      return acc;
    } else {
      return al_cons(pat, acc);
    }
  } else if (al_is_pair(pat)) {
    if (al_is_sym(al_head(pat)) &&
      (al_eq(al_head(pat), al_sym("quote")) || al_eq(al_head(pat), al_sym("__xa_vec_lit")))) {
      return acc;
    } else if (al_truthy(xao_t18_ty_pat_p(pat))) {
      if (al_is_pair(al_tail(pat)) && al_is_pair(al_tail(al_tail(pat)))) {
        return xao_collect_match_subpat_vars(al_head(al_tail(pat)), acc);
      } else {
        return acc;
      }
    } else if (al_truthy(xao_t18_rec_pat_p(pat))) {
      return xao_t18_collect_rec_pat_vars(al_tail(pat), acc);
    } else {
      return xao_collect_match_pat_vars_list(al_tail(pat), acc);
    }
  } else {
    return acc;
  }
}

/// Collect bound pattern variables across a proper or dotted list of sub-patterns.
[[nodiscard]] AlVal xao_collect_match_pat_vars_list(auto pats, auto acc) {
  if (al_is_null(pats)) {
    return acc;
  } else if (al_is_pair(pats)) {
    return xao_collect_match_pat_vars_list(
      al_tail(pats),
      xao_collect_match_subpat_vars(al_head(pats), acc)
    );
  } else {
    return xao_collect_match_subpat_vars(pats, acc);
  }
}

/// Iteratively scan expressions (skipping quote) for variables mutated by setq so type facts are invalidated.
[[nodiscard]] AlVal xao_collect_setq_vars_loop(auto stk, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto e = al_head(stk);
    const auto rem = al_tail(stk);
    if (!al_is_pair(e)) {
      return xao_collect_setq_vars_loop(rem, acc);
    } else {
      const auto hd = al_head(e);
      if (!al_is_sym(hd)) {
        return xao_collect_setq_vars_loop(xao_push_vec_or_pair(e, rem), acc);
      } else if (al_eq(hd, al_sym("pack-dyn")) && al_is_pair(al_tail(e))) {
        return xao_collect_setq_vars_loop(xao_push_vec_or_pair(al_tail(al_tail(e)), rem), acc);
      } else if (al_eq(hd, al_sym("setq")) && al_is_pair(al_tail(e)) && al_is_sym(al_head(al_tail(e)))) {
        return xao_collect_setq_vars_loop(
          xao_push_vec_or_pair(al_tail(al_tail(e)), rem),
          al_cons(al_head(al_tail(e)), acc)
        );
      } else {
        return xao_collect_setq_vars_loop(xao_push_vec_or_pair(al_tail(e), rem), acc);
      }
    }
  }
}

/// Push elements of a list or dotted pair onto an iterative traversal stack.
[[nodiscard]] AlVal xao_push_vec_or_pair(auto xs, auto stk) {
  if (al_is_null(xs)) {
    return stk;
  } else if (al_is_pair(xs)) {
    return xao_push_vec_or_pair(al_tail(xs), al_cons(al_head(xs), stk));
  } else {
    return al_cons(xs, stk);
  }
}

/// Collect all variable symbols targeted by setq anywhere within a single expression.
[[nodiscard]] AlVal xao_collect_setq_vars(auto expr, auto acc) {
  return xao_collect_setq_vars_loop(al_list(expr), acc);
}

/// Collect all variable symbols targeted by setq across a sequence of expressions.
[[nodiscard]] AlVal xao_collect_setq_vars_list(auto exprs, auto acc) {
  return xao_collect_setq_vars_loop(xao_push_vec_or_pair(exprs, nullptr), acc);
}

/// Recognize built-in Alien type names to distinguish them from user-defined structs.
[[nodiscard]] AlVal xao_builtin_type_name_p(auto s) {
  return (al_equal(s, "any") ||
    al_equal(s, "val") ||
    al_equal(s, "t") ||
    al_equal(s, "nil") ||
    al_equal(s, "i64") ||
    al_equal(s, "int") ||
    al_equal(s, "fixnum") ||
    al_equal(s, "f64") ||
    al_equal(s, "float") ||
    al_equal(s, "bool") ||
    al_equal(s, "boolean") ||
    al_equal(s, "str") ||
    al_equal(s, "string") ||
    al_equal(s, "sym") ||
    al_equal(s, "symbol") ||
    al_equal(s, "slice") ||
    al_equal(s, "f64-vec") ||
    al_equal(s, "i64-vec") ||
    al_equal(s, "f32-vec") ||
    al_equal(s, "i32-vec") ||
    al_equal(s, "u8-vec") ||
    al_equal(s, "vec") ||
    al_equal(s, "vector") ||
    al_equal(s, "pvec") ||
    al_equal(s, "map") ||
    al_equal(s, "pid") ||
    al_equal(s, "pair") ||
    al_equal(s, "list") ||
    al_equal(s, "fn") ||
    al_equal(s, "function") ||
    al_equal(s, "values") ||
    al_equal(s, "struct") ||
    al_equal(s, "future") ||
    al_equal(s, "tuple") ||
    al_equal(s, "?") ||
    al_equal(s, "or"));
}

/// Recognize container base types eligible for the ! uniqueness prefix.
[[nodiscard]] AlVal xao_type_fbip_base_p(auto s) {
  return (al_equal(s, "vec") ||
    al_equal(s, "map") ||
    al_equal(s, "i64-vec") ||
    al_equal(s, "f64-vec") ||
    al_equal(s, "f32-vec") ||
    al_equal(s, "i32-vec") ||
    al_equal(s, "u8-vec"));
}

/// Recognize specialized typed-vector constructors eligible for a length literal argument N.
// local
[[nodiscard]] bool xao_typed_vec_ctor_p(std::string s) {
  return (al_equal(s, "i64-vec") ||
    al_equal(s, "f64-vec") ||
    al_equal(s, "f32-vec") ||
    al_equal(s, "i32-vec") ||
    al_equal(s, "u8-vec"));
}

/// Recognize unique (!-prefixed) specialized typed-vector constructors eligible for a length literal argument N.
// local
[[nodiscard]] bool xao_uniq_typed_vec_ctor_p(std::string s) {
  return (al_equal(s, "!i64-vec") ||
    al_equal(s, "!f64-vec") ||
    al_equal(s, "!f32-vec") ||
    al_equal(s, "!i32-vec") ||
    al_equal(s, "!u8-vec"));
}

/// Return true if a form is an exact non-negative integer literal within the length-indexed vector bound (0..1048576).
// local
[[nodiscard]] bool xao_valid_vec_len_p(auto x) {
  return (al_is_int(x) && (!al_is_f64(x)) && (x >= int64_t{0}) && (x <= int64_t{1048576}));
}

/// Wave-T12 #5 / Wave-T21 Pillar C: a vector length slot is a literal, header length variable, or bounded linear length expression.
// local
[[nodiscard]] bool xao_vec_len_ctx_p(auto x, auto tpset, auto subst, int64_t depth) {
  return al_truthy(xao_t21_vec_len_ctx_p(x, tpset, subst, depth));
}

/// Position legality for a vector length slot (compound lengths allowed at top-level, `(? ...)`, and `fn`; atomic in record fields).
// local
[[nodiscard]] bool xao_vec_len_pos_ok_p(auto x, auto intarg) {
  return al_truthy(xao_t21_len_pos_ok_p(x, intarg));
}

/// One header binder is either the element type or a length variable of a vector type, never both.
// local
[[nodiscard]] bool xao_vec_elem_len_clash_p(auto elem, auto lenx) {
  return al_truthy(xao_t21_len_mentions_p(elem, lenx));
}

/// Record a header binder occurrence; only names bound by the enclosing generic header matter, since a free symbol
/// is rejected elsewhere.
// local
[[nodiscard]] AlVal xao_tyuse_note(std::string s, auto tpset, auto acc) {
  if ((!al_is_null(tpset)) && al_has(tpset, s)) {
    return al_put(acc, s, true);
  } else {
    return acc;
  }
}

/// Follow a symbol through the alias-argument substitution so a binder passed into a generic alias is scored in the
/// position the alias actually uses it in, not the position it was written in.
// local
[[nodiscard]] AlVal xao_tyuse_resolve(auto ty, auto subst, int64_t depth) {
  if ((depth < int64_t{16}) &&
    al_truthy(xao_non_nil_sym_p(ty)) &&
    (!al_is_null(subst)) &&
    al_has(subst, al_string_downcase(al_str(ty)))) {
    return xao_tyuse_resolve(
      al_get(subst, al_string_downcase(al_str(ty))),
      subst,
      al_fx_add(depth, int64_t{1})
    );
  } else {
    return ty;
  }
}

/// Score a vector length slot (atomic or compound linear expression), resolving through alias substitutions.
// local
[[nodiscard]] AlVal xao_tyuse_len_note(auto x, auto subst, auto tpset, auto lset) {
  return xao_t21_tyuse_len_note(x, subst, tpset, lset);
}

/// Queue every argument of an applied type for scanning in the enclosing substitution scope.
// local
[[nodiscard]] AlVal xao_tyuse_push(auto args, auto subst, int64_t depth, auto stk) {
  if (!al_is_pair(args)) {
    return stk;
  } else {
    return xao_tyuse_push(
      al_tail(args),
      subst,
      depth,
      al_cons(std::vector<AlVal>{al_head(args), subst, depth}, stk)
    );
  }
}

/// Bind a generic alias's parameters to the concrete arguments at this use site, resolving each argument in the
/// caller's own substitution so nested alias applications stay accurate.
// local
[[nodiscard]] AlVal xao_tyuse_bind(auto aparams, auto args, auto subst, auto acc) {
  if ((!al_is_pair(aparams)) || (!al_is_pair(args))) {
    return acc;
  } else {
    return xao_tyuse_bind(
      al_tail(aparams),
      al_tail(args),
      subst,
      al_put(acc, al_head(aparams), xao_tyuse_resolve(al_head(args), subst, int64_t{0}))
    );
  }
}

/// Explicit-stack scan of a signature's surface types collecting, per header binder, whether it is used as a vector
/// LENGTH index and whether it is used as an element or ordinary type, expanding declared generic aliases on the
/// way. Returns `(lset . eset)`, or nil when the fuel runs out so the caller can fail safe.
// local
[[nodiscard]] AlVal xao_tyuse_loop(auto stk, auto tpset, auto aliases, int64_t fuel, auto lset, auto eset) {
  if (fuel <= int64_t{0}) {
    return nullptr;
  } else if (al_is_null(stk)) {
    return al_cons(lset, eset);
  } else {
    const auto it = al_head(stk);
    const auto ty = al_at_c<0>(it);
    const auto subst = al_at_c<1>(it);
    const auto depth = al_at_c<2>(it);
    const auto rem = al_tail(stk);
    if (al_truthy(xao_non_nil_sym_p(ty))) {
      const auto s = al_string_downcase(al_str(ty));
      if ((!al_is_null(subst)) && al_has(subst, s) && (depth < int64_t{24})) {
        return xao_tyuse_loop(
          al_cons(std::vector<AlVal>{al_get(subst, s), nullptr, al_fx_add(depth, int64_t{1})}, rem),
          tpset,
          aliases,
          al_fx_sub(fuel, int64_t{1}),
          lset,
          eset
        );
      } else {
        return xao_tyuse_loop(
          rem,
          tpset,
          aliases,
          al_fx_sub(fuel, int64_t{1}),
          lset,
          xao_tyuse_note(s, tpset, eset)
        );
      }
    } else if (al_is_pair(ty) &&
      al_truthy(xao_proper_list_p(ty)) &&
      al_truthy(xao_non_nil_sym_p(al_head(ty)))) {
      const auto s = al_string_downcase(al_str(al_head(ty)));
      const auto args = al_tail(ty);
      const auto argc = xao_proper_list_len(args);
      const auto entry = al_if(((!al_is_null(aliases)) && al_has(aliases, s)), [&]() { return al_get(aliases, s); }, [&]() { return nullptr; });
      if (al_equal(s, "quote")) {
        return xao_tyuse_loop(rem, tpset, aliases, al_fx_sub(fuel, int64_t{1}), lset, eset);
      } else if ((al_equal(s, "vec") || al_equal(s, "!vec") || al_equal(s, "&vec")) && (argc == int64_t{2})) {
        return xao_tyuse_loop(
          al_cons(std::vector<AlVal>{al_head(args), subst, depth}, rem),
          tpset,
          aliases,
          al_fx_sub(fuel, int64_t{1}),
          xao_tyuse_len_note(al_head(al_tail(args)), subst, tpset, lset),
          eset
        );
      } else if (al_truthy(xao_t21_any_packed_vec_ctor_p(s)) && (argc == int64_t{1})) {
        return xao_tyuse_loop(
          rem,
          tpset,
          aliases,
          al_fx_sub(fuel, int64_t{1}),
          xao_tyuse_len_note(al_head(args), subst, tpset, lset),
          eset
        );
      } else if ((!al_is_null(entry)) &&
        al_eq(al_at_c<0>(entry), al_sym("alias")) &&
        (depth < int64_t{24}) &&
        (argc == xao_proper_list_len(al_at_c<1>(entry)))) {
        return xao_tyuse_loop(
          al_cons(std::vector<AlVal>{
            al_at_c<2>(entry),
            xao_tyuse_bind(al_at_c<1>(entry), args, subst, AlMap{}),
            al_fx_add(depth, int64_t{1}),
          }, rem),
          tpset,
          aliases,
          al_fx_sub(fuel, int64_t{1}),
          lset,
          eset
        );
      } else {
        return xao_tyuse_loop(
          xao_tyuse_push(args, subst, depth, rem),
          tpset,
          aliases,
          al_fx_sub(fuel, int64_t{1}),
          lset,
          xao_tyuse_note(s, tpset, eset)
        );
      }
    } else {
      return xao_tyuse_loop(rem, tpset, aliases, al_fx_sub(fuel, int64_t{1}), lset, eset);
    }
  }
}

/// Return true when any scanned binder is used both ways.
// local
[[nodiscard]] bool xao_tyuse_clash_loop(std::vector<std::string> ks, auto eset) {
  if (al_list_empty(ks)) {
    return false;
  } else if (al_has(eset, al_head(ks))) {
    return true;
  } else {
    return xao_tyuse_clash_loop(al_tail(ks), eset);
  }
}

/// Collect the declared type of every parameter spec (bare, typed or refined) for the signature scan.
// local
[[nodiscard]] AlVal xao_tyuse_param_types(auto params, auto acc) {
  if (!al_is_pair(params)) {
    return acc;
  } else {
    const auto pt = xao_param_type(al_head(params));
    return xao_tyuse_param_types(
      al_tail(params),
      al_if(al_is_null(pt), [&]() { return acc; }, [&]() { return al_cons(pt, acc); })
    );
  }
}

/// A header binder that is both a vector length index and an element or ordinary type makes the whole signature
/// unclassifiable (`alien-verify` rejects it), so alien-opt must keep such a def verbatim rather than optimize
/// around an annotation it cannot read. Fails safe: an exhausted scan budget also reports a clash.
[[nodiscard]] bool xao_def_length_clash_p(auto params, auto rawret, auto tpset, auto aliases) {
  if (al_is_null(tpset) || al_list_empty(al_map_keys(tpset))) {
    return false;
  } else {
    const auto tys = xao_tyuse_param_types(
      params,
      al_if(al_is_null(rawret), [&]() { return nullptr; }, [&]() { return al_list(rawret); })
    );
    const auto r = xao_tyuse_loop(
      xao_tyuse_push(tys, nullptr, int64_t{0}, nullptr),
      tpset,
      aliases,
      int64_t{4096},
      AlMap{},
      AlMap{}
    );
    if (al_is_null(r)) {
      return true;
    } else {
      return xao_tyuse_clash_loop(al_map_keys(al_head(r)), al_tail(r));
    }
  }
}

/// Wave-T12 #4: a singleton symbol literal type `'ok` reads as `(quote ok)`; only a real symbol qualifies, so
/// `'nil`, `'t`, `'3`, `'"s"` and `'(a b)` are not singleton symbol types.
// local
[[nodiscard]] bool xao_sym_lit_type_p(auto x) {
  return (al_is_pair(x) &&
    al_truthy(xao_list_len_eq(x, int64_t{2})) &&
    al_eq(al_head(x), al_sym("quote")) &&
    al_truthy(xao_non_nil_sym_p(al_head(al_tail(x)))) &&
    (!(al_eq(al_head(al_tail(x)), true))) &&
    (al_len(al_str(al_head(al_tail(x)))) > int64_t{0}));
}

/// A singleton symbol type declares one exact symbol value, so it is legal only in parameter, return, union member
/// and struct or ADT field positions, never nested inside a container type argument.
// local
[[nodiscard]] bool xao_sym_lit_type_pos_p(auto intarg) {
  return (al_is_null(intarg) || al_eq(intarg, al_sym("or")) || al_eq(intarg, al_sym("field")));
}

/// Membership test for one quoted symbol among the remaining members of a union type.
// local
[[nodiscard]] bool xao_sym_lit_member_p(auto s, auto rest) {
  if (!al_is_pair(rest)) {
    return false;
  } else if (xao_sym_lit_type_p(al_head(rest)) && al_eq(al_head(al_tail(al_head(rest))), s)) {
    return true;
  } else {
    return xao_sym_lit_member_p(s, al_tail(rest));
  }
}

/// Does this union member tree contain a singleton symbol literal? A nested union carrying one cannot be checked
/// for coverage or duplicates by a flat scan, so a union mixing nesting with singletons is treated as malformed.
// local
[[nodiscard]] bool xao_union_has_sym_lit_p(auto args, int64_t depth) {
  if ((!al_is_pair(args)) || (depth >= int64_t{16})) {
    return false;
  } else if (xao_sym_lit_type_p(al_head(args))) {
    return true;
  } else if (al_is_pair(al_head(args)) &&
    al_truthy(xao_proper_list_p(al_head(args))) &&
    al_truthy(xao_non_nil_sym_p(al_head(al_head(args)))) &&
    al_equal(al_string_downcase(al_str(al_head(al_head(args)))), "or") &&
    xao_union_has_sym_lit_p(al_tail(al_head(args)), al_fx_add(depth, int64_t{1}))) {
    return true;
  } else {
    return xao_union_has_sym_lit_p(al_tail(args), depth);
  }
}

/// A nested union inside a union whose members include singleton symbol literals is rejected, matching the
/// verifier, which only reads a FLAT closed union of singleton symbols.
// local
[[nodiscard]] bool xao_union_nested_sym_p(auto args) {
  if (!al_is_pair(args)) {
    return false;
  } else if (al_is_pair(al_head(args)) &&
    al_truthy(xao_proper_list_p(al_head(args))) &&
    al_truthy(xao_non_nil_sym_p(al_head(al_head(args)))) &&
    al_equal(al_string_downcase(al_str(al_head(al_head(args)))), "or") &&
    xao_union_has_sym_lit_p(al_tail(al_head(args)), int64_t{0})) {
    return true;
  } else {
    return xao_union_nested_sym_p(al_tail(args));
  }
}

/// A union repeating one singleton symbol literal is rejected by the Wave-T12 grammar, so alien-opt treats it as
/// malformed and keeps the declaration verbatim rather than optimizing around it.
// local
[[nodiscard]] bool xao_or_dup_sym_lit_p(auto args) {
  if (!al_is_pair(args)) {
    return false;
  } else if (xao_sym_lit_type_p(al_head(args)) &&
    xao_sym_lit_member_p(al_head(al_tail(al_head(args))), al_tail(args))) {
    return true;
  } else {
    return xao_or_dup_sym_lit_p(al_tail(args));
  }
}

/// Wave-T12 #6: every predicate of a refinement type is a contract form, so a non-pair in the predicate tail means
/// the form is an ordinary applied type rather than a refinement.
// local
[[nodiscard]] bool xao_refine_preds_p(auto ps) {
  if (al_is_null(ps)) {
    return true;
  } else if (!al_is_pair(ps)) {
    return false;
  } else if (al_is_pair(al_head(ps)) && (!al_truthy(xao_fl_form_p(al_head(ps))))) {
    return xao_refine_preds_p(al_tail(ps));
  } else {
    return false;
  }
}

/// A refinement binder names the refined value itself, so it must be a fresh plain symbol: `t`, an effect sigil, a
/// qualified name, a builtin type name or a declared nominal `struct`/`data` name would make the form an ordinary
/// applied type instead. Type aliases are per-declaration and do not block binders in other aliases, so
/// `(type P (i64 p (>= p 1)))` and `(type Q (i64 p (<= p 10)))` coexist cleanly.
// local
[[nodiscard]] bool xao_refine_binder_p(auto b, auto cur_al, auto visiting) {
  return (al_truthy(xao_non_nil_sym_p(b)) &&
    (!(al_eq(b, true))) &&
    (!al_truthy(xao_sym_bang_p(b))) &&
    al_truthy([&]() -> AlVal {
      const auto s = al_string_downcase(al_str(b));
      return ((al_len(s) > int64_t{0}) &&
        (!al_truthy(xao_str_has_slash(s))) &&
        (!(al_equal(s, "_"))) &&
        (!al_truthy(xao_builtin_type_name_p(s))) &&
        (!al_truthy(xao_builtin_type_ctor_p(s))) &&
        (al_is_null(cur_al) ||
          (!(al_has(cur_al, s))) ||
          (!(al_eq(al_at_c<0>(al_get(cur_al, s)), al_sym("nominal")))) ||
          ((!al_is_null(visiting)) && al_has(visiting, s))));
    }()));
}

/// A refinement type expression is `(Base binder pred ...)` of length >= 3; alien-opt recognizes the shape only to
/// accept it, keeps every predicate verbatim and never reasons about any of them.
// local
[[nodiscard]] bool xao_refine_type_form_p(auto expr, auto cur_al, auto visiting) {
  return (al_is_pair(expr) &&
    al_truthy(xao_proper_list_p(expr)) &&
    (xao_proper_list_len(expr) >= int64_t{3}) &&
    (xao_proper_list_len(al_tail(al_tail(expr))) <= int64_t{64}) &&
    al_truthy(xao_non_nil_sym_p(al_head(expr))) &&
    xao_refine_binder_p(al_head(al_tail(expr)), cur_al, visiting) &&
    xao_refine_preds_p(al_tail(al_tail(expr))));
}

/// A refinement TYPE is confined to an alias target and to struct or ADT fields. Written directly as a parameter
/// or return type it is shape-identical to a parameterized type application, so alien-verify and alien-lean reject
/// it and alien-opt must treat the def carrying one as unclassifiable and keep it verbatim. No declaration target
/// is being read at a parameter or return position, so no binder is exempt from the shadowing rule here.
[[nodiscard]] bool xao_inline_refine_type_p(auto ty, auto tpset, auto tctx) {
  const auto al = xao_tctx_aliases(tctx);
  return (al_is_pair(ty) &&
    al_truthy(xao_proper_list_p(ty)) &&
    al_truthy(xao_non_nil_sym_p(al_head(ty))) &&
    xao_refine_type_form_p(ty, al, nullptr) &&
    al_truthy([&]() -> AlVal {
      const auto s = al_string_downcase(al_str(al_head(ty)));
      return al_and(
        (!(xao_decl_generic_head_p(s, al))),
        [&]() -> AlVal {
          return al_or(
            xao_refine_base_known_p(s, tpset, al),
            [&]() -> AlVal {
              return xao_builtin_type_ctor_p(s);
            }
          );
        }
      );
    }()));
}

/// A refinement rides on a parameter, return or field declaration; a nested container position cannot discharge the
/// predicate, so refinements stay rejected there exactly as a length index is.
// local
[[nodiscard]] bool xao_refine_type_pos_p(auto intarg) {
  return (al_is_null(intarg) || al_eq(intarg, al_sym("field")));
}

/// A head naming a declared generic alias or nominal type is an ordinary type application with arguments, never a
/// refinement over a 0-arity base.
// local
[[nodiscard]] bool xao_decl_generic_head_p(std::string s, auto cur_al) {
  return ((!al_is_null(cur_al)) &&
    al_has(cur_al, s) &&
    (!(al_is_null(al_at_c<1>(al_get(cur_al, s))))));
}

/// A refinement base is 0-arity: a builtin type name, an in-scope type parameter, or a declared 0-arity alias or
/// nominal type. Anything else is only a base when the file may name user types at all.
// local
[[nodiscard]] bool xao_refine_base_known_p(std::string s, auto tpset, auto cur_al) {
  return (al_truthy(xao_builtin_type_name_p(s)) ||
    ((!al_is_null(tpset)) && al_has(tpset, s)) ||
    ((!al_is_null(cur_al)) && al_has(cur_al, s) && al_is_null(al_at_c<1>(al_get(cur_al, s)))));
}

/// Every predicate heads with a comparison, boolean or type-test operator. Required only of a refinement over an
/// UNDECLARED user base, where the shape is otherwise indistinguishable from a malformed applied type, so a
/// previously rejected form such as `(MyType a (!vec i64))` keeps failing closed.
// local
[[nodiscard]] bool xao_refine_preds_strict_p(auto ps) {
  if (al_is_null(ps)) {
    return true;
  } else if (!al_is_pair(ps)) {
    return false;
  } else if (al_truthy(xao_ret_pred_head_p(al_head(ps)))) {
    return xao_refine_preds_strict_p(al_tail(ps));
  } else {
    return false;
  }
}

/// Guard the refinement reading of an applied form: a known 0-arity base accepts any contract predicate, while an
/// undeclared user base must neither be an expression, effect or definition head nor carry non-predicate arguments.
// local
[[nodiscard]] bool xao_refine_head_ok_p(std::string s, auto tpset, auto cur_al) {
  return xao_refine_base_known_p(s, tpset, cur_al);
}

/// Recognize built-in parameterized type constructors including length-indexed typed vectors.
[[nodiscard]] AlVal xao_builtin_type_ctor_p(auto s) {
  return al_or(
    al_equal(s, "vec"),
    [&]() -> AlVal {
      return al_or(
        al_equal(s, "!vec"),
        [&]() -> AlVal {
          return al_or(
            al_equal(s, "&vec"),
            [&]() -> AlVal {
              return al_or(
                al_equal(s, "list"),
                [&]() -> AlVal {
                  return al_or(
                    al_equal(s, "pvec"),
                    [&]() -> AlVal {
                      return al_or(
                        al_equal(s, "map"),
                        [&]() -> AlVal {
                          return al_or(
                            al_equal(s, "!map"),
                            [&]() -> AlVal {
                              return al_or(
                                al_equal(s, "pair"),
                                [&]() -> AlVal {
                                  return al_or(
                                    al_equal(s, "values"),
                                    [&]() -> AlVal {
                                      return al_or(
                                        al_equal(s, "fn"),
                                        [&]() -> AlVal {
                                          return al_or(
                                            al_equal(s, "struct"),
                                            [&]() -> AlVal {
                                              return al_or(
                                                al_equal(s, "?"),
                                                [&]() -> AlVal {
                                                  return al_or(
                                                    al_equal(s, "tuple"),
                                                    [&]() -> AlVal {
                                                      return al_or(
                                                        al_equal(s, "future"),
                                                        [&]() -> AlVal {
                                                          return al_or(
                                                            al_equal(s, "pid"),
                                                            [&]() -> AlVal {
                                                              return al_or(al_equal(s, "or"), [&]() -> AlVal { return xao_t21_any_packed_vec_ctor_p(s); });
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
  );
}

/// Extract the effect-parameter set from a bare `epset` map, a `(epset . aliases)` pair, or a `#(tctx epset aliases tpset [ctors])` vector.
[[nodiscard]] AlVal xao_tctx_epset(auto tctx) {
  if (al_is_vec(tctx) && (al_len(tctx) >= int64_t{4}) && al_eq(al_at_c<0>(tctx), al_sym("tctx"))) {
    return al_at_c<1>(tctx);
  } else if (al_is_pair(tctx)) {
    return al_head(tctx);
  } else {
    return tctx;
  }
}

/// Extract the type-declaration map from a type context pair or vector, or nil for a bare `epset` map.
[[nodiscard]] AlVal xao_tctx_aliases(auto tctx) {
  if (al_is_vec(tctx) && (al_len(tctx) >= int64_t{4}) && al_eq(al_at_c<0>(tctx), al_sym("tctx"))) {
    return al_at_c<2>(tctx);
  } else if (al_is_pair(tctx)) {
    return al_tail(tctx);
  } else {
    return nullptr;
  }
}

/// Extract the enclosing value type-parameter set from a `#(tctx epset aliases tpset [ctors])` vector, or nil otherwise.
// local
[[nodiscard]] AlVal xao_tctx_tpset(auto tctx) {
  if (al_is_vec(tctx) && (al_len(tctx) >= int64_t{4}) && al_eq(al_at_c<0>(tctx), al_sym("tctx"))) {
    return al_at_c<3>(tctx);
  } else {
    return nullptr;
  }
}

/// Remove every key in `ks` from an alias map so generic function type parameters shadow same-named top-level aliases.
// local
[[nodiscard]] AlVal xao_del_str_keys_loop(std::vector<AlVal> ks, auto al) {
  if (al_list_empty(ks)) {
    return al;
  } else {
    return xao_del_str_keys_loop(al_tail(ks), al_del(al, al_head(ks)));
  }
}

/// Return `aliases` with any names bound by `tpset` removed (O(1) no-op when `tpset` is empty).
[[nodiscard]] AlVal xao_aliases_without_tpset(auto aliases, auto tpset) {
  if (al_is_null(aliases) || al_is_null(tpset) || (al_len(tpset) == int64_t{0})) {
    return aliases;
  } else {
    return xao_del_str_keys_loop(al_map_keys(tpset), aliases);
  }
}

/// Extract the caller-scoped alias map from `tctx` with any enclosing generic type parameters shadowed out.
[[nodiscard]] AlVal xao_tctx_caller_aliases(auto tctx) {
  return xao_aliases_without_tpset(xao_tctx_aliases(tctx), xao_tctx_tpset(tctx));
}

/// Extract the cached ADT/struct constructor index from `tctx`, building it from `aliases` on demand when absent.
[[nodiscard]] AlVal xao_tctx_ctors(auto tctx) {
  if (al_is_vec(tctx) &&
    (al_len(tctx) >= int64_t{5}) &&
    al_eq(al_at_c<0>(tctx), al_sym("tctx")) &&
    (!al_is_null(al_at_c<4>(tctx)))) {
    return al_at_c<4>(tctx);
  } else {
    const auto al = xao_tctx_aliases(tctx);
    if (al_is_null(al)) {
      return AlMap{};
    } else {
      return xao_build_ctors_from_aliases(al);
    }
  }
}

/// Build a compact `(epset . aliases)` type context pair (nil when both components are absent).
[[nodiscard]] AlVal xao_make_tctx(auto epset, auto aliases) {
  if (al_is_null(epset) && al_is_null(aliases)) {
    return nullptr;
  } else {
    return al_cons(epset, aliases);
  }
}

/// Build a full type context carrying effect params, top-level type declarations, and enclosing value type params.
// local
[[nodiscard]] AlVal xao_make_tctx_full(auto epset, auto aliases, auto tpset) {
  if (al_is_null(epset) && al_is_null(aliases) && al_is_null(tpset)) {
    return nullptr;
  } else if (al_is_null(tpset)) {
    return al_cons(epset, aliases);
  } else {
    return std::vector<AlVal>{al_sym("tctx"), epset, aliases, tpset};
  }
}

/// Build a full type context also carrying the precomputed ADT/struct constructor index for match-binder typing.
// local
[[nodiscard]] AlVal xao_make_tctx_full_ctors(auto epset, auto aliases, auto tpset, auto ctors) {
  if (al_is_null(ctors)) {
    return xao_make_tctx_full(epset, aliases, tpset);
  } else {
    return std::vector<AlVal>{al_sym("tctx"), epset, aliases, tpset, ctors};
  }
}

/// Iterative worklist checking that an `(or ...)` union contains at least one non-nil member after flattening nested `(or ...)`.
[[nodiscard]] bool xao_or_has_non_nil_loop(auto stk) {
  if (al_is_null(stk)) {
    return false;
  } else {
    const auto e = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_null(e)) {
      return xao_or_has_non_nil_loop(rem);
    } else if (al_is_pair(e) &&
      al_truthy(xao_proper_list_p(e)) &&
      al_is_sym(al_head(e)) &&
      (!al_is_null(al_head(e))) &&
      al_equal(al_string_downcase(al_str(al_head(e))), "or")) {
      return xao_or_has_non_nil_loop(xao_append_fast(al_tail(e), rem));
    } else {
      return true;
    }
  }
}

/// Return true if a union member list contains at least one non-nil type member (rejecting all-nil `(or nil nil)`).
[[nodiscard]] bool xao_or_has_non_nil_p(auto args) {
  return xao_or_has_non_nil_loop(args);
}

/// Lowercase a list of type-parameter symbols into a string list for generic alias instantiation.
[[nodiscard]] AlVal xao_lower_syms_loop(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xao_lower_syms_loop(al_tail(xs), al_cons(al_string_downcase(al_str(al_head(xs))), acc));
  }
}

/// Push type arguments onto an explicit validation worklist tagged with inner-argument context.
template <typename A = AlVal, typename B = AlVal>
[[nodiscard]] std::vector<std::pair<A, B>> xao_push_targs_tag(std::vector<A> xs, B tag, std::vector<std::pair<A, B>> stk) {
  if (al_list_empty(xs)) {
    return stk;
  } else {
    return xao_push_targs_tag(al_tail(xs), tag, al_cons(al_cons(al_head(xs), tag), stk));
  }
}

/// Push type arguments onto the alias-aware validation worklist, preserving each item's subst, visiting set, depth, and active decl table.
[[nodiscard]] AlVal xao_push_targs_ctx(auto xs, auto tag, auto subst, auto visiting, int64_t depth, auto stk) {
  if (al_is_null(xs)) {
    return stk;
  } else {
    return xao_push_targs_ctx(
      al_tail(xs),
      tag,
      subst,
      visiting,
      depth,
      al_cons(std::vector<AlVal>{al_head(xs), tag, subst, visiting, depth, nullptr}, stk)
    );
  }
}

/// Push type arguments onto the alias-aware worklist with an explicit active declaration table `cur-al`.
// local
[[nodiscard]] AlVal xao_push_targs_ctx_al(auto xs, auto tag, auto subst, auto visiting, int64_t depth, auto cur_al, auto stk) {
  if (al_is_null(xs)) {
    return stk;
  } else {
    return xao_push_targs_ctx_al(
      al_tail(xs),
      tag,
      subst,
      visiting,
      depth,
      cur_al,
      al_cons(std::vector<AlVal>{al_head(xs), tag, subst, visiting, depth, cur_al}, stk)
    );
  }
}

/// Convert a legacy `(expr . intarg)` stack list into alias-aware worklist entries.
[[nodiscard]] AlVal xao_lift_targs_stk(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto it = al_head(xs);
    return xao_lift_targs_stk(
      al_tail(xs),
      al_cons(std::vector<AlVal>{al_head(it), al_tail(it), nullptr, AlMap{}, int64_t{0}, nullptr}, acc)
    );
  }
}

/// Validate a single effect symbol (concrete cap or in-scope/substituted effect variable) under `epset` and alias `subst`.
// local
[[nodiscard]] bool xao_valid_eff_sym_ctx_p(auto sym, auto epset, auto subst, int64_t depth) {
  if (xao_valid_cap_sym_p(sym)) {
    return true;
  } else if (!al_truthy(xao_eparam_sym_p(sym))) {
    return false;
  } else {
    const auto low = al_string_downcase(al_str(sym));
    if ((!al_is_null(subst)) && al_has(subst, low)) {
      if (depth >= int64_t{32}) {
        return false;
      } else {
        const auto bnd = al_get(subst, low);
        if (al_eq(al_at_c<3>(bnd), al_sym("eff"))) {
          return xao_valid_fn_eff_spec_ctx_p(
            al_at_c<0>(bnd),
            epset,
            al_at_c<1>(bnd),
            al_fx_add(depth, int64_t{1})
          );
        } else {
          return false;
        }
      }
    } else if ((!al_is_null(epset)) && al_has(epset, low)) {
      return true;
    } else {
      return false;
    }
  }
}

/// Validate every entry of a parenthesized effect list `(!io !e ...)` under `epset` and alias `subst`.
// local
[[nodiscard]] bool xao_valid_eff_list_ctx_p(auto xs, auto epset, auto subst, int64_t depth) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs) && xao_valid_eff_sym_ctx_p(al_head(xs), epset, subst, depth)) {
    return xao_valid_eff_list_ctx_p(al_tail(xs), epset, subst, depth);
  } else {
    return false;
  }
}

/// Validate an effect spec (`()`, `!pure`, `!cap`, in-scope/substituted `!e`, or `(!c1 !e ...)`) under `epset` and alias `subst`.
// local
[[nodiscard]] bool xao_valid_fn_eff_spec_ctx_p(auto eff, auto epset, auto subst, int64_t depth) {
  if (al_is_null(eff)) {
    return true;
  } else if (al_is_sym(eff) && al_equal(al_string_downcase(al_str(eff)), "!pure")) {
    return true;
  } else if (xao_valid_eff_sym_ctx_p(eff, epset, subst, depth)) {
    return true;
  } else if (al_is_pair(eff) && xao_valid_eff_list_ctx_p(eff, epset, subst, depth)) {
    return true;
  } else {
    return false;
  }
}

/// Push union arguments onto the substitution-aware non-nil union checker worklist.
// local
[[nodiscard]] AlVal xao_push_or_ctx_args(auto xs, auto subst, auto visiting, int64_t depth, auto aliases, auto stk) {
  if (al_is_null(xs)) {
    return stk;
  } else {
    return xao_push_or_ctx_args(
      al_tail(xs),
      subst,
      visiting,
      depth,
      aliases,
      al_cons(std::vector<AlVal>{al_head(xs), subst, visiting, depth, aliases}, stk)
    );
  }
}

/// Bind alias parameters for substitution-aware union non-nil checking without mutating caller state.
// local
[[nodiscard]] AlVal xao_bind_or_subst(auto aparams, auto args, auto caller_subst, auto caller_vis, auto caller_al, auto acc) {
  if (al_is_null(aparams) || al_is_null(args)) {
    return acc;
  } else {
    const auto ap = al_head(aparams);
    const auto kind = (((al_len(ap) > int64_t{0}) && (al_at_c<0>(ap) == int64_t{33})) ? al_sym("eff") : al_sym("val"));
    return xao_bind_or_subst(
      al_tail(aparams),
      al_tail(args),
      caller_subst,
      caller_vis,
      caller_al,
      al_put(acc, ap, std::vector<AlVal>{al_head(args), caller_subst, caller_vis, kind, caller_al})
    );
  }
}

/// Iterative worklist checking that an `(or ...)` union contains at least one non-nil member after alias and subst expansion.
// local
[[nodiscard]] bool xao_or_has_non_nil_ctx_loop(auto stk) {
  if (al_is_null(stk)) {
    return false;
  } else {
    const auto it = al_head(stk);
    const auto e = al_at_c<0>(it);
    const auto subst = al_at_c<1>(it);
    const auto visiting = al_at_c<2>(it);
    const auto depth = al_at_c<3>(it);
    const auto aliases = al_at_c<4>(it);
    const auto rem = al_tail(stk);
    if (al_is_null(e)) {
      return xao_or_has_non_nil_ctx_loop(rem);
    } else if (al_is_sym(e) && (!al_is_null(e))) {
      const auto s = al_string_downcase(al_str(e));
      if ((!al_is_null(subst)) && al_has(subst, s)) {
        if (depth >= int64_t{32}) {
          return false;
        } else {
          const auto bnd = al_get(subst, s);
          return xao_or_has_non_nil_ctx_loop(
            al_cons(std::vector<AlVal>{
              al_at_c<0>(bnd),
              al_at_c<1>(bnd),
              al_at_c<2>(bnd),
              al_fx_add(depth, int64_t{1}),
              al_at_c<4>(bnd),
            }, rem)
          );
        }
      } else if ((!al_is_null(aliases)) && al_has(aliases, s)) {
        const auto entry = al_get(aliases, s);
        if (al_eq(al_at_c<0>(entry), al_sym("alias")) && al_is_null(al_at_c<1>(entry))) {
          if ((depth >= int64_t{32}) || al_has(visiting, s)) {
            return false;
          } else {
            const auto eal = al_if(((al_len(entry) > int64_t{3}) && (!al_is_null(al_at_c<3>(entry)))), [&]() { return al_at_c<3>(entry); }, [&]() { return aliases; });
            return xao_or_has_non_nil_ctx_loop(
              al_cons(std::vector<AlVal>{
                al_at_c<2>(entry),
                nullptr,
                al_put(visiting, s, true),
                al_fx_add(depth, int64_t{1}),
                eal,
              }, rem)
            );
          }
        } else {
          return true;
        }
      } else {
        return true;
      }
    } else if (al_is_pair(e) &&
      al_truthy(xao_proper_list_p(e)) &&
      al_is_sym(al_head(e)) &&
      (!al_is_null(al_head(e)))) {
      const auto s = al_string_downcase(al_str(al_head(e)));
      const auto args = al_tail(e);
      if (al_equal(s, "or")) {
        return xao_or_has_non_nil_ctx_loop(xao_push_or_ctx_args(al_reverse(args), subst, visiting, depth, aliases, rem));
      } else if ((!al_is_null(aliases)) && al_has(aliases, s)) {
        const auto entry = al_get(aliases, s);
        if (al_eq(al_at_c<0>(entry), al_sym("alias")) &&
          (!al_is_null(al_at_c<1>(entry))) &&
          (xao_proper_list_len(args) == xao_proper_list_len(al_at_c<1>(entry)))) {
          if ((depth >= int64_t{32}) || al_has(visiting, s)) {
            return false;
          } else {
            const auto bs = xao_bind_or_subst(al_at_c<1>(entry), args, subst, visiting, aliases, AlMap{});
            const auto eal = al_if(((al_len(entry) > int64_t{3}) && (!al_is_null(al_at_c<3>(entry)))), [&]() { return al_at_c<3>(entry); }, [&]() { return aliases; });
            return xao_or_has_non_nil_ctx_loop(
              al_cons(std::vector<AlVal>{
                al_at_c<2>(entry),
                bs,
                al_put(visiting, s, true),
                al_fx_add(depth, int64_t{1}),
                eal,
              }, rem)
            );
          }
        } else {
          return true;
        }
      } else {
        return true;
      }
    } else {
      return true;
    }
  }
}

/// Return true if a union member list contains at least one non-nil member after expanding aliases and generic substitutions.
// local
[[nodiscard]] bool xao_or_has_non_nil_ctx_p(auto args, auto subst, auto visiting, int64_t depth, auto aliases) {
  return xao_or_has_non_nil_ctx_loop(xao_push_or_ctx_args(al_reverse(args), subst, visiting, depth, aliases, nullptr));
}

/// Bind generic alias parameters to concrete arguments, validating `!e` slots as effect specs and queueing value slots for eager validation in the caller's scope.
// local
[[nodiscard]] AlVal xao_bind_alias_subst_eff(auto aparams, auto args, auto epset, auto caller_subst, auto caller_vis, auto caller_al, int64_t depth, auto acc, auto stk) {
  if (al_is_null(aparams) && al_is_null(args)) {
    return std::vector<AlVal>{true, acc, stk};
  } else if (al_is_null(aparams) || al_is_null(args)) {
    return std::vector<AlVal>{nullptr, acc, stk};
  } else {
    const auto ap = al_head(aparams);
    const auto arg = al_head(args);
    if ((al_len(ap) > int64_t{0}) && (al_at_c<0>(ap) == int64_t{33})) {
      if (xao_valid_fn_eff_spec_ctx_p(arg, epset, caller_subst, depth)) {
        return xao_bind_alias_subst_eff(
          al_tail(aparams),
          al_tail(args),
          epset,
          caller_subst,
          caller_vis,
          caller_al,
          depth,
          al_put(acc, ap, std::vector<AlVal>{arg, caller_subst, caller_vis, al_sym("eff"), caller_al}),
          stk
        );
      } else {
        return std::vector<AlVal>{nullptr, acc, stk};
      }
    } else {
      return xao_bind_alias_subst_eff(
        al_tail(aparams),
        al_tail(args),
        epset,
        caller_subst,
        caller_vis,
        caller_al,
        depth,
        al_put(acc, ap, std::vector<AlVal>{arg, caller_subst, caller_vis, al_sym("val"), caller_al}),
        al_cons(std::vector<AlVal>{
          arg,
          true,
          caller_subst,
          caller_vis,
          al_fx_add(depth, int64_t{1}),
          caller_al,
        }, stk)
      );
    }
  }
}

/// Validate concrete arguments against a declared struct/data parameter list, checking `!e` slots as effect specs and queueing value slots.
// local
[[nodiscard]] AlVal xao_push_nominal_args(auto aparams, auto args, auto epset, auto subst, auto visiting, auto cur_al, int64_t depth, auto stk) {
  if (al_is_null(aparams) && al_is_null(args)) {
    return al_cons(true, stk);
  } else if (al_is_null(aparams) || al_is_null(args)) {
    return al_cons(nullptr, stk);
  } else {
    const auto ap = al_head(aparams);
    const auto arg = al_head(args);
    if ((al_len(ap) > int64_t{0}) && (al_at_c<0>(ap) == int64_t{33})) {
      if (xao_valid_fn_eff_spec_ctx_p(arg, epset, subst, depth)) {
        return xao_push_nominal_args(
          al_tail(aparams),
          al_tail(args),
          epset,
          subst,
          visiting,
          cur_al,
          depth,
          stk
        );
      } else {
        return al_cons(nullptr, stk);
      }
    } else {
      return xao_push_nominal_args(
        al_tail(aparams),
        al_tail(args),
        epset,
        subst,
        visiting,
        cur_al,
        depth,
        al_cons(std::vector<AlVal>{arg, true, subst, visiting, depth, cur_al}, stk)
      );
    }
  }
}

/// Bind generic alias parameters to their concrete argument expressions, capturing the caller's substitution map per arg.
[[nodiscard]] AlVal xao_bind_alias_subst(auto aparams, auto args, auto caller_subst, auto acc) {
  const auto r = xao_bind_alias_subst_eff(
    aparams,
    args,
    nullptr,
    caller_subst,
    AlMap{},
    nullptr,
    int64_t{0},
    acc,
    nullptr
  );
  return al_cons(al_at_c<0>(r), al_at_c<1>(r));
}

/// Follow top-level `(type ...)` aliases (with cycle and depth guard) to test whether a type resolves to `list` or `(list T)`.
[[nodiscard]] bool xao_expand_alias_for_list_loop(auto ty, auto aliases, auto visiting, int64_t depth) {
  if (al_truthy(xao_list_type_p(ty))) {
    return true;
  } else if (al_is_null(aliases) || (depth >= int64_t{32})) {
    return false;
  } else if (al_is_sym(ty) && (!al_is_null(ty))) {
    const auto s = al_string_downcase(al_str(ty));
    if (al_has(visiting, s) || (!(al_has(aliases, s)))) {
      return false;
    } else {
      const auto entry = al_get(aliases, s);
      if (al_eq(al_at_c<0>(entry), al_sym("alias")) && al_is_null(al_at_c<1>(entry))) {
        const auto eal = al_if(((al_len(entry) > int64_t{3}) && (!al_is_null(al_at_c<3>(entry)))), [&]() { return al_at_c<3>(entry); }, [&]() { return aliases; });
        return xao_expand_alias_for_list_loop(
          al_at_c<2>(entry),
          eal,
          al_put(visiting, s, true),
          al_fx_add(depth, int64_t{1})
        );
      } else {
        return false;
      }
    }
  } else if (al_is_pair(ty) &&
    al_truthy(xao_proper_list_p(ty)) &&
    al_is_sym(al_head(ty)) &&
    (!al_is_null(al_head(ty)))) {
    const auto s = al_string_downcase(al_str(al_head(ty)));
    const auto argc = xao_proper_list_len(al_tail(ty));
    if (al_has(visiting, s) || (!(al_has(aliases, s)))) {
      return false;
    } else {
      const auto entry = al_get(aliases, s);
      if (al_eq(al_at_c<0>(entry), al_sym("alias")) &&
        (argc == xao_proper_list_len(al_at_c<1>(entry)))) {
        const auto eal = al_if(((al_len(entry) > int64_t{3}) && (!al_is_null(al_at_c<3>(entry)))), [&]() { return al_at_c<3>(entry); }, [&]() { return aliases; });
        return xao_expand_alias_for_list_loop(
          al_at_c<2>(entry),
          eal,
          al_put(visiting, s, true),
          al_fx_add(depth, int64_t{1})
        );
      } else {
        return false;
      }
    }
  } else {
    return false;
  }
}

/// Return true when `ty` is directly a list type or expands via `aliases` to `list` or `(list T)`.
[[nodiscard]] bool xao_expand_alias_for_list_p(auto ty, auto aliases) {
  return xao_expand_alias_for_list_loop(ty, aliases, AlMap{}, int64_t{0});
}

/// Return true if a lowercased name is reserved and cannot be redefined by `(type ...)`, `(struct ...)`, or `(data ...)`.
[[nodiscard]] bool xao_reserved_type_alias_name_p(std::string s) {
  return (al_truthy(xao_builtin_type_name_p(s)) ||
    al_truthy(xao_builtin_type_ctor_p(s)) ||
    al_equal(s, "_") ||
    al_equal(s, "data") ||
    al_equal(s, "module") ||
    al_equal(s, "import") ||
    al_equal(s, "type") ||
    al_equal(s, "record") ||
    al_equal(s, "dyn") ||
    al_equal(s, "pack-dyn") ||
    al_truthy(xao_t15_space_name_p(s)));
}

/// Explicit-stack validator checking well-formedness, arity, effect specs, length-indexed vectors, and declaration-aware expansion.
[[nodiscard]] AlVal xao_type_expr_loop_eff_ctx(auto stk, auto tpset, auto epset, auto allow_user, auto aliases) {
  if (al_is_null(stk)) {
    return true;
  } else {
    const auto item = al_head(stk);
    const auto expr = al_at_c<0>(item);
    const auto intarg = al_at_c<1>(item);
    const auto subst = al_at_c<2>(item);
    const auto visiting = al_at_c<3>(item);
    const auto depth = al_at_c<4>(item);
    const auto cur_al = al_if(((al_len(item) > int64_t{5}) && (!al_is_null(al_at_c<5>(item)))), [&]() { return al_at_c<5>(item); }, [&]() { return aliases; });
    const auto rem = al_tail(stk);
    if (al_truthy(xao_fl_form_p(expr))) {
      return nullptr;
    } else if (al_is_null(expr)) {
      if (al_eq(intarg, al_sym("or")) ||
        al_eq(intarg, al_sym("or-nested")) ||
        al_eq(intarg, al_sym("uarg")) ||
        al_eq(intarg, al_sym("field"))) {
        return xao_type_expr_loop_eff_ctx(rem, tpset, epset, allow_user, aliases);
      } else {
        return nullptr;
      }
    } else if (al_is_sym(expr) && (!al_is_null(expr))) {
      return xao_type_expr_sym_step(
        expr,
        intarg,
        subst,
        visiting,
        depth,
        cur_al,
        rem,
        tpset,
        epset,
        allow_user,
        aliases
      );
    } else if (al_is_pair(expr) &&
      al_truthy(xao_proper_list_p(expr)) &&
      al_is_sym(al_head(expr)) &&
      (!al_is_null(al_head(expr)))) {
      return xao_type_expr_app_step(
        expr,
        intarg,
        subst,
        visiting,
        depth,
        cur_al,
        rem,
        tpset,
        epset,
        allow_user,
        aliases
      );
    } else {
      return nullptr;
    }
  }
}

/// Validates one symbol type atom popped by xao-type-expr-loop-eff-ctx (substitution, effect var, builtin,
/// type param, alias or user type) and continues with the remaining stack, or returns nil.
[[nodiscard]] AlVal xao_type_expr_sym_step(auto expr, auto intarg, auto subst, auto visiting, auto depth, auto cur_al, auto rem, auto tpset, auto epset, auto allow_user, auto aliases) {
  const auto s = al_string_downcase(al_str(expr));
  if ((!al_is_null(subst)) && al_has(subst, s)) {
    if (depth >= int64_t{32}) {
      return nullptr;
    } else {
      const auto bnd = al_get(subst, s);
      const auto bkind = al_at_c<3>(bnd);
      const auto eff_intarg = [&]() -> AlVal {
        if (al_eq(bkind, al_sym("val")) && al_eq(intarg, al_sym("uarg"))) {
          return true;
        } else if (al_eq(bkind, al_sym("eff")) && (!(al_eq(intarg, al_sym("uarg"))))) {
          return al_sym("bad");
        } else {
          return intarg;
        }
      }();
      if (al_eq(eff_intarg, al_sym("bad"))) {
        return nullptr;
      } else {
        return xao_type_expr_loop_eff_ctx(
          al_cons(std::vector<AlVal>{
            al_at_c<0>(bnd),
            eff_intarg,
            al_at_c<1>(bnd),
            al_at_c<2>(bnd),
            al_fx_add(depth, int64_t{1}),
            al_at_c<4>(bnd),
          }, rem),
          tpset,
          epset,
          allow_user,
          aliases
        );
      }
    }
  } else if ((al_len(s) >= int64_t{1}) && (al_at_c<0>(s) == int64_t{33})) {
    if (al_is_null(intarg) &&
      (((al_len(s) > int64_t{1}) &&
          al_truthy(xao_type_fbip_base_p(al_sub(s, int64_t{1}, al_len(s))))) ||
        al_truthy(xao_t21a_bang_newtype_p(s, cur_al)))) {
      return xao_type_expr_loop_eff_ctx(rem, tpset, epset, allow_user, aliases);
    } else if (al_eq(intarg, al_sym("uarg")) &&
      xao_valid_fn_eff_spec_ctx_p(expr, epset, subst, al_narrow<int64_t>(depth))) {
      return xao_type_expr_loop_eff_ctx(rem, tpset, epset, allow_user, aliases);
    } else {
      return nullptr;
    }
  } else if (al_is_null(intarg) && (al_equal(s, "&vec") || al_truthy(xao_t21_bor_typed_vec_ctor_p(s)))) {
    return xao_type_expr_loop_eff_ctx(rem, tpset, epset, allow_user, aliases);
  } else if (al_truthy(xao_builtin_type_name_p(s))) {
    if (al_equal(s, "values") ||
      al_equal(s, "struct") ||
      al_equal(s, "t") ||
      al_equal(s, "nil") ||
      al_equal(s, "?") ||
      al_equal(s, "tuple") ||
      al_equal(s, "or")) {
      return nullptr;
    } else {
      return xao_type_expr_loop_eff_ctx(rem, tpset, epset, allow_user, aliases);
    }
  } else if ((!al_is_null(tpset)) && al_has(tpset, s)) {
    return xao_type_expr_loop_eff_ctx(rem, tpset, epset, allow_user, aliases);
  } else if ((!al_is_null(cur_al)) && al_has(cur_al, s)) {
    const auto entry = al_get(cur_al, s);
    if (!al_is_null(al_at_c<1>(entry))) {
      return nullptr;
    } else if (al_eq(al_at_c<0>(entry), al_sym("alias"))) {
      if ((depth >= int64_t{32}) || al_has(visiting, s)) {
        return nullptr;
      } else {
        const auto eal = al_if(((al_len(entry) > int64_t{3}) && (!al_is_null(al_at_c<3>(entry)))), [&]() { return al_at_c<3>(entry); }, [&]() { return cur_al; });
        return xao_type_expr_loop_eff_ctx(
          al_cons(std::vector<AlVal>{
            al_at_c<2>(entry),
            intarg,
            nullptr,
            al_put(visiting, s, true),
            al_fx_add(depth, int64_t{1}),
            eal,
          }, rem),
          tpset,
          epset,
          allow_user,
          aliases
        );
      }
    } else {
      return xao_type_expr_loop_eff_ctx(rem, tpset, epset, allow_user, aliases);
    }
  } else if (al_truthy(allow_user) &&
    (al_len(s) > int64_t{0}) &&
    (!al_truthy(xao_str_has_slash(s))) &&
    (!(al_equal(s, "_"))) &&
    (!(al_equal(s, "record"))) &&
    (!al_truthy(xao_t15_space_name_p(s))) &&
    (!(al_equal(s, "data"))) &&
    (!(al_equal(s, "module"))) &&
    (!(al_equal(s, "import"))) &&
    (!(al_equal(s, "type")))) {
    return xao_type_expr_loop_eff_ctx(rem, tpset, epset, allow_user, aliases);
  } else {
    return nullptr;
  }
}

/// Validates one applied type form popped by xao-type-expr-loop-eff-ctx (effect spec, container ctor, fn,
/// or alias/nominal/user application) and continues with its args pushed, or returns nil.
[[nodiscard]] AlVal xao_type_expr_app_step(auto expr, auto intarg, auto subst, auto visiting, auto depth, auto cur_al, auto rem, auto tpset, auto epset, auto allow_user, auto aliases) {
  const auto hd = al_head(expr);
  const auto s = al_string_downcase(al_str(hd));
  const auto args = al_tail(expr);
  const auto argc = xao_proper_list_len(args);
  if (al_eq(intarg, al_sym("uarg")) &&
    al_truthy(xao_sym_bang_p(hd)) &&
    (!(al_equal(s, "!vec"))) &&
    (!(al_equal(s, "!map"))) &&
    (!xao_uniq_typed_vec_ctor_p(s))) {
    if (xao_valid_fn_eff_spec_ctx_p(expr, epset, subst, al_narrow<int64_t>(depth))) {
      return xao_type_expr_loop_eff_ctx(rem, tpset, epset, allow_user, aliases);
    } else {
      return nullptr;
    }
  } else if (al_equal(s, "quote")) {
    if (xao_sym_lit_type_pos_p(intarg) && xao_sym_lit_type_p(expr)) {
      return xao_type_expr_loop_eff_ctx(rem, tpset, epset, allow_user, aliases);
    } else {
      return nullptr;
    }
  } else if (al_equal(s, "dyn")) {
    const auto payload = xao_t18b_dyn_types(args);
    return al_and(
      (!(al_eq(payload, al_sym("bad")))),
      [&]() -> AlVal {
        return xao_type_expr_loop_eff_ctx(
          xao_push_targs_ctx_al(
            payload,
            al_sym("field"),
            subst,
            visiting,
            al_narrow<int64_t>(depth),
            cur_al,
            rem
          ),
          tpset,
          epset,
          allow_user,
          aliases
        );
      }
    );
  } else if (al_truthy(xao_t15_rec_head_p(hd))) {
    const auto fts = xao_t15_rec_app_fields(expr, intarg, tpset);
    if (al_eq(fts, al_sym("bad"))) {
      return nullptr;
    } else {
      return xao_type_expr_loop_eff_ctx(
        xao_push_targs_ctx_al(
          al_reverse(fts),
          al_sym("field"),
          subst,
          visiting,
          al_narrow<int64_t>(depth),
          cur_al,
          rem
        ),
        tpset,
        epset,
        allow_user,
        aliases
      );
    }
  } else if (xao_refine_type_pos_p(intarg) &&
    al_truthy(xao_builtin_type_ctor_p(s)) &&
    xao_refine_type_form_p(expr, cur_al, visiting) &&
    xao_refine_preds_strict_p(al_tail(al_tail(expr)))) {
    return xao_type_expr_loop_eff_ctx(
      al_cons(std::vector<AlVal>{hd, intarg, subst, visiting, depth, cur_al}, rem),
      tpset,
      epset,
      allow_user,
      aliases
    );
  } else if (al_equal(s, "!vec") || al_equal(s, "&vec")) {
    if (al_is_null(intarg) && (argc == int64_t{1})) {
      return xao_type_expr_loop_eff_ctx(
        xao_push_targs_ctx_al(
          al_reverse(args),
          true,
          subst,
          visiting,
          al_narrow<int64_t>(depth),
          cur_al,
          rem
        ),
        tpset,
        epset,
        allow_user,
        aliases
      );
    } else if (al_is_null(intarg) &&
      (argc == int64_t{2}) &&
      xao_vec_len_ctx_p(al_head(al_tail(args)), tpset, subst, int64_t{0}) &&
      (!(xao_vec_elem_len_clash_p(al_head(args), al_head(al_tail(args)))))) {
      return xao_type_expr_loop_eff_ctx(
        al_cons(std::vector<AlVal>{al_head(args), true, subst, visiting, depth, cur_al}, rem),
        tpset,
        epset,
        allow_user,
        aliases
      );
    } else {
      return nullptr;
    }
  } else if (al_equal(s, "!map")) {
    if (al_is_null(intarg) && (argc == int64_t{2})) {
      return xao_type_expr_loop_eff_ctx(
        xao_push_targs_ctx_al(
          al_reverse(args),
          true,
          subst,
          visiting,
          al_narrow<int64_t>(depth),
          cur_al,
          rem
        ),
        tpset,
        epset,
        allow_user,
        aliases
      );
    } else {
      return nullptr;
    }
  } else if (xao_uniq_typed_vec_ctor_p(s) || al_truthy(xao_t21_bor_typed_vec_ctor_p(s))) {
    if (al_is_null(intarg) &&
      (argc == int64_t{1}) &&
      xao_vec_len_ctx_p(al_head(args), tpset, subst, int64_t{0})) {
      return xao_type_expr_loop_eff_ctx(rem, tpset, epset, allow_user, aliases);
    } else {
      return nullptr;
    }
  } else if (al_equal(s, "vec")) {
    if (argc == int64_t{1}) {
      return xao_type_expr_loop_eff_ctx(
        xao_push_targs_ctx_al(
          al_reverse(args),
          true,
          subst,
          visiting,
          al_narrow<int64_t>(depth),
          cur_al,
          rem
        ),
        tpset,
        epset,
        allow_user,
        aliases
      );
    } else if ((argc == int64_t{2}) &&
      xao_vec_len_ctx_p(al_head(al_tail(args)), tpset, subst, int64_t{0}) &&
      xao_vec_len_pos_ok_p(al_head(al_tail(args)), intarg) &&
      (!(xao_vec_elem_len_clash_p(al_head(args), al_head(al_tail(args)))))) {
      return xao_type_expr_loop_eff_ctx(
        al_cons(std::vector<AlVal>{al_head(args), true, subst, visiting, depth, cur_al}, rem),
        tpset,
        epset,
        allow_user,
        aliases
      );
    } else {
      return nullptr;
    }
  } else if (xao_typed_vec_ctor_p(s)) {
    if ((argc == int64_t{1}) &&
      xao_vec_len_ctx_p(al_head(args), tpset, subst, int64_t{0}) &&
      xao_vec_len_pos_ok_p(al_head(args), intarg)) {
      return xao_type_expr_loop_eff_ctx(rem, tpset, epset, allow_user, aliases);
    } else {
      return nullptr;
    }
  } else if (al_equal(s, "list") ||
    al_equal(s, "pvec") ||
    al_equal(s, "?") ||
    al_equal(s, "future") ||
    al_equal(s, "pid")) {
    if (argc == int64_t{1}) {
      return xao_type_expr_loop_eff_ctx(
        xao_push_targs_ctx_al(
          al_reverse(args),
          al_if((al_equal(s, "?") && al_is_null(intarg)), [&]() { return al_sym("opt"); }, [&]() { return true; }),
          subst,
          visiting,
          al_narrow<int64_t>(depth),
          cur_al,
          rem
        ),
        tpset,
        epset,
        allow_user,
        aliases
      );
    } else {
      return nullptr;
    }
  } else if (al_equal(s, "or")) {
    if ((argc >= int64_t{2}) &&
      ((argc <= int64_t{512}) || (!(xao_union_has_sym_lit_p(args, int64_t{0})))) &&
      (!xao_or_dup_sym_lit_p(args)) &&
      (!xao_union_nested_sym_p(args)) &&
      xao_or_has_non_nil_ctx_p(args, subst, visiting, al_narrow<int64_t>(depth), cur_al)) {
      return xao_type_expr_loop_eff_ctx(
        xao_push_targs_ctx_al(
          al_reverse(args),
          (xao_sym_lit_type_pos_p(intarg) ? al_sym("or") : al_sym("or-nested")),
          subst,
          visiting,
          al_narrow<int64_t>(depth),
          cur_al,
          rem
        ),
        tpset,
        epset,
        allow_user,
        aliases
      );
    } else {
      return nullptr;
    }
  } else if (al_equal(s, "map") || al_equal(s, "pair")) {
    if (argc == int64_t{2}) {
      return xao_type_expr_loop_eff_ctx(
        xao_push_targs_ctx_al(
          al_reverse(args),
          true,
          subst,
          visiting,
          al_narrow<int64_t>(depth),
          cur_al,
          rem
        ),
        tpset,
        epset,
        allow_user,
        aliases
      );
    } else {
      return nullptr;
    }
  } else if (al_equal(s, "values")) {
    if (al_is_null(intarg) && (argc >= int64_t{1})) {
      return xao_type_expr_loop_eff_ctx(
        xao_push_targs_ctx_al(
          al_reverse(args),
          true,
          subst,
          visiting,
          al_narrow<int64_t>(depth),
          cur_al,
          rem
        ),
        tpset,
        epset,
        allow_user,
        aliases
      );
    } else {
      return nullptr;
    }
  } else if (al_equal(s, "tuple")) {
    if (argc >= int64_t{1}) {
      return xao_type_expr_loop_eff_ctx(
        xao_push_targs_ctx_al(
          al_reverse(args),
          true,
          subst,
          visiting,
          al_narrow<int64_t>(depth),
          cur_al,
          rem
        ),
        tpset,
        epset,
        allow_user,
        aliases
      );
    } else {
      return nullptr;
    }
  } else if (al_equal(s, "struct")) {
    if ((argc == int64_t{1}) &&
      al_is_sym(al_head(args)) &&
      (!al_is_null(al_head(args))) &&
      (al_len(al_str(al_head(args))) > int64_t{0}) &&
      (!al_truthy(xao_sym_bang_p(al_head(args))))) {
      return xao_type_expr_loop_eff_ctx(rem, tpset, epset, allow_user, aliases);
    } else {
      return nullptr;
    }
  } else if (al_equal(s, "fn")) {
    if ((argc == int64_t{2}) && al_truthy(xao_proper_list_p(al_head(args)))) {
      return xao_type_expr_loop_eff_ctx(
        xao_push_targs_ctx_al(
          al_reverse(al_head(args)),
          al_if(al_is_null(intarg), [&]() { return al_sym("fn"); }, [&]() { return true; }),
          subst,
          visiting,
          al_narrow<int64_t>(depth),
          cur_al,
          al_cons(std::vector<AlVal>{
            al_head(al_tail(args)),
            al_if(al_is_null(intarg), [&]() { return al_sym("fn"); }, [&]() { return true; }),
            subst,
            visiting,
            depth,
            cur_al,
          }, rem)
        ),
        tpset,
        epset,
        allow_user,
        aliases
      );
    } else if ((argc == int64_t{3}) &&
      al_truthy(xao_proper_list_p(al_head(args))) &&
      xao_valid_fn_eff_spec_ctx_p(
        al_nth(int64_t{2}, args),
        epset,
        subst,
        al_narrow<int64_t>(depth)
      )) {
      return xao_type_expr_loop_eff_ctx(
        xao_push_targs_ctx_al(
          al_reverse(al_head(args)),
          al_if(al_is_null(intarg), [&]() { return al_sym("fn"); }, [&]() { return true; }),
          subst,
          visiting,
          al_narrow<int64_t>(depth),
          cur_al,
          al_cons(std::vector<AlVal>{
            al_head(al_tail(args)),
            al_if(al_is_null(intarg), [&]() { return al_sym("fn"); }, [&]() { return true; }),
            subst,
            visiting,
            depth,
            cur_al,
          }, rem)
        ),
        tpset,
        epset,
        allow_user,
        aliases
      );
    } else {
      return nullptr;
    }
  } else if (xao_refine_type_pos_p(intarg) &&
    xao_refine_type_form_p(expr, cur_al, visiting) &&
    (!(xao_decl_generic_head_p(s, cur_al))) &&
    xao_refine_head_ok_p(s, tpset, cur_al)) {
    return xao_type_expr_loop_eff_ctx(
      al_cons(std::vector<AlVal>{hd, intarg, subst, visiting, depth, cur_al}, rem),
      tpset,
      epset,
      allow_user,
      aliases
    );
  } else if ((!al_is_null(cur_al)) && al_has(cur_al, s)) {
    const auto entry = al_get(cur_al, s);
    const auto aparams = al_at_c<1>(entry);
    if (al_is_null(aparams)) {
      return nullptr;
    } else if (al_eq(al_at_c<0>(entry), al_sym("alias"))) {
      if ((depth >= int64_t{32}) || al_has(visiting, s)) {
        return nullptr;
      } else {
        const auto bs = xao_bind_alias_subst_eff(
          aparams,
          args,
          epset,
          subst,
          visiting,
          cur_al,
          al_narrow<int64_t>(depth),
          AlMap{},
          rem
        );
        if (al_is_null(al_at_c<0>(bs))) {
          return nullptr;
        } else {
          const auto eal = al_if(((al_len(entry) > int64_t{3}) && (!al_is_null(al_at_c<3>(entry)))), [&]() { return al_at_c<3>(entry); }, [&]() { return cur_al; });
          return xao_type_expr_loop_eff_ctx(
            al_cons(std::vector<AlVal>{
              al_at_c<2>(entry),
              intarg,
              al_at_c<1>(bs),
              al_put(visiting, s, true),
              al_fx_add(depth, int64_t{1}),
              eal,
            }, al_at_c<2>(bs)),
            tpset,
            epset,
            allow_user,
            aliases
          );
        }
      }
    } else {
      const auto nr = xao_push_nominal_args(
        aparams,
        args,
        epset,
        subst,
        visiting,
        cur_al,
        al_narrow<int64_t>(depth),
        rem
      );
      if (al_is_null(al_head(nr))) {
        return nullptr;
      } else {
        return xao_type_expr_loop_eff_ctx(al_tail(nr), tpset, epset, allow_user, aliases);
      }
    }
  } else if (al_truthy(allow_user) &&
    (argc >= int64_t{1}) &&
    (al_len(s) > int64_t{0}) &&
    (!al_truthy(xao_str_has_slash(s))) &&
    (!(al_at_c<0>(s) == int64_t{33})) &&
    (!al_truthy(xao_t15_space_name_p(s))) &&
    (!al_truthy(xao_builtin_type_name_p(s))) &&
    (!(al_equal(s, "_"))) &&
    (!(al_equal(s, "data"))) &&
    (!(al_equal(s, "module"))) &&
    (!(al_equal(s, "import"))) &&
    (!(al_equal(s, "type"))) &&
    (!al_truthy(xao_ret_pred_head_p(expr))) &&
    (!al_truthy(xao_pure_op_p(hd))) &&
    (!al_truthy(xao_special_opaque_head_p(hd))) &&
    (!al_truthy(xao_defun_head_p(hd))) &&
    (!(al_eq(hd, al_sym("if"))))) {
    return xao_type_expr_loop_eff_ctx(
      xao_push_targs_ctx_al(
        al_reverse(args),
        al_sym("uarg"),
        subst,
        visiting,
        al_narrow<int64_t>(depth),
        cur_al,
        rem
      ),
      tpset,
      epset,
      allow_user,
      aliases
    );
  } else {
    return nullptr;
  }
}

/// Explicit-stack validator checking syntactic well-formedness, arity, and effect specs of surface type expressions (accepting bare `epset`, `(epset . aliases)`, or full `tctx`).
[[nodiscard]] AlVal xao_type_expr_loop_eff(auto stk, auto tpset, auto tctx, auto allow_user) {
  const auto eff_tpset = al_if(al_is_null(tpset), [&]() { return xao_tctx_tpset(tctx); }, [&]() { return tpset; });
  return xao_type_expr_loop_eff_ctx(
    xao_lift_targs_stk(stk, nullptr),
    eff_tpset,
    xao_tctx_epset(tctx),
    allow_user,
    xao_tctx_aliases(tctx)
  );
}

/// Explicit-stack validator checking syntactic well-formedness and arity of surface type expressions without effect vars.
[[nodiscard]] AlVal xao_type_expr_loop(auto stk, auto tpset, auto allow_user) {
  return xao_type_expr_loop_eff(stk, tpset, nullptr, allow_user);
}

/// Check whether an expression is a well-formed surface type within type-parameter scope `tpset` and effect/alias context `tctx`.
[[nodiscard]] AlVal xao_type_expr_p_with_eff(auto expr, auto tpset, auto tctx, auto allow_user) {
  return xao_type_expr_loop_eff(al_list(al_cons(expr, nullptr)), tpset, tctx, allow_user);
}

/// Check whether an expression is a well-formed built-in/parameterized type within type-parameter scope `tpset`.
[[nodiscard]] AlVal xao_type_expr_p_with(auto expr, auto tpset, auto allow_user) {
  return xao_type_expr_loop_eff(al_list(al_cons(expr, nullptr)), tpset, nullptr, allow_user);
}

/// Split a list of lowercased header parameter strings into `(tpset . epset)` string sets.
// local
[[nodiscard]] AlVal xao_split_param_sets_loop(auto ps, auto tpset, auto epset) {
  if (al_is_null(ps)) {
    return al_cons(tpset, epset);
  } else {
    const auto p = al_head(ps);
    if ((al_len(p) > int64_t{0}) && (al_at_c<0>(p) == int64_t{33})) {
      return xao_split_param_sets_loop(al_tail(ps), tpset, al_put(epset, p, true));
    } else {
      return xao_split_param_sets_loop(al_tail(ps), al_put(tpset, p, true), epset);
    }
  }
}

/// Extract struct field specs while recognizing declared type aliases and nominal types in single-field forms.
// local
[[nodiscard]] AlVal xao_extract_struct_fields_with_aliases(auto r2, XaoStrSet tpset, auto aliases) {
  if (al_is_null(r2)) {
    return nullptr;
  } else if (al_is_null(al_tail(r2)) && al_is_null(al_head(r2))) {
    return nullptr;
  } else if (al_is_null(al_tail(r2)) && al_is_pair(al_head(r2))) {
    const auto f0 = al_head(r2);
    if (al_is_pair(al_head(f0))) {
      return f0;
    } else if (al_truthy(xao_list_len_eq(f0, int64_t{2})) &&
      (al_truthy(xao_known_field_type_p(al_head(al_tail(f0)))) ||
        (al_is_sym(al_head(al_tail(f0))) &&
          al_truthy([&]() -> AlVal {
            const auto low = al_string_downcase(al_str(al_head(al_tail(f0))));
            return (al_has(tpset, low) || ((!al_is_null(aliases)) && al_has(aliases, low)));
          }())))) {
      return r2;
    } else {
      return f0;
    }
  } else {
    return r2;
  }
}

/// Validate every field spec in a struct or ADT variant under `(tpset, epset)` and `aliases`, rejecting duplicates and unique fields.
// local
[[nodiscard]] bool xao_validate_field_specs_loop(auto fields, auto tpset, auto epset, auto aliases, auto seen) {
  if (al_is_null(fields)) {
    return true;
  } else if (!al_is_pair(fields)) {
    return false;
  } else {
    const auto sp = al_head(fields);
    if (al_truthy(xao_non_nil_sym_p(sp))) {
      const auto fnm = al_string_downcase(al_str(sp));
      if ((al_len(fnm) == int64_t{0}) || al_has(seen, fnm)) {
        return false;
      } else {
        return xao_validate_field_specs_loop(
          al_tail(fields),
          tpset,
          epset,
          aliases,
          al_put(seen, fnm, true)
        );
      }
    } else if (al_is_pair(sp) &&
      al_truthy(xao_list_len_eq(sp, int64_t{2})) &&
      al_truthy(xao_non_nil_sym_p(al_head(sp)))) {
      const auto fnm = al_string_downcase(al_str(al_head(sp)));
      if ((al_len(fnm) == int64_t{0}) || al_has(seen, fnm)) {
        return false;
      } else if (al_truthy(xao_type_expr_loop_eff_ctx(
        al_list(
          std::vector<AlVal>{
            al_head(al_tail(sp)),
            al_sym("field"),
            nullptr,
            AlMap{},
            int64_t{0},
            nullptr,
          }
        ),
        tpset,
        epset,
        true,
        aliases
      ))) {
        return xao_validate_field_specs_loop(
          al_tail(fields),
          tpset,
          epset,
          aliases,
          al_put(seen, fnm, true)
        );
      } else {
        return false;
      }
    } else {
      return false;
    }
  }
}

/// Validate every variant and its field type annotations in a `(data ...)` declaration, rejecting reserved, duplicate, or >64 variants.
// local
[[nodiscard]] AlVal xao_validate_data_variants_loop(auto vs, auto tpset, auto epset, auto aliases, auto seen_vars, int64_t idx) {
  if (al_is_null(vs)) {
    return al_cons(true, seen_vars);
  } else if ((!al_is_pair(vs)) || (idx >= int64_t{64})) {
    return al_cons(nullptr, seen_vars);
  } else {
    const auto v = al_head(vs);
    if (al_truthy(xao_non_nil_sym_p(v))) {
      const auto vname = al_string_downcase(al_str(v));
      if ((al_len(vname) == int64_t{0}) ||
        al_equal(vname, "nil") ||
        al_equal(vname, "t") ||
        al_equal(vname, "_") ||
        al_has(seen_vars, vname)) {
        return al_cons(nullptr, seen_vars);
      } else {
        return xao_validate_data_variants_loop(
          al_tail(vs),
          tpset,
          epset,
          aliases,
          al_put(seen_vars, vname, true),
          al_fx_add(idx, int64_t{1})
        );
      }
    } else if (al_is_pair(v) &&
      al_truthy(xao_proper_list_p(v)) &&
      al_truthy(xao_non_nil_sym_p(al_head(v)))) {
      const auto vname = al_string_downcase(al_str(al_head(v)));
      if ((al_len(vname) == int64_t{0}) ||
        al_equal(vname, "nil") ||
        al_equal(vname, "t") ||
        al_equal(vname, "_") ||
        al_has(seen_vars, vname)) {
        return al_cons(nullptr, seen_vars);
      } else if (xao_validate_field_specs_loop(al_tail(v), tpset, epset, aliases, AlMap{})) {
        return xao_validate_data_variants_loop(
          al_tail(vs),
          tpset,
          epset,
          aliases,
          al_put(seen_vars, vname, true),
          al_fx_add(idx, int64_t{1})
        );
      } else {
        return al_cons(nullptr, seen_vars);
      }
    } else {
      return al_cons(nullptr, seen_vars);
    }
  }
}

/// Collect local `(type ...)`, `(struct ...)`, `(defstruct ...)`, and `(data ...)` declarations in one scope, rejecting duplicate names per scope.
// local
[[nodiscard]] AlVal xao_collect_type_decls_loop(auto forms, auto aliases, auto decls, auto seen) {
  if (al_is_null(forms)) {
    return std::vector<AlVal>{true, aliases, al_reverse(decls), seen};
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_is_sym(al_head(f))) {
      const auto hd = al_head(f);
      if (al_eq(hd, al_sym("type"))) {
        if (!(al_truthy(xao_proper_list_p(f)) &&
          al_truthy(xao_list_len_eq(f, int64_t{3})) &&
          xao_type_hdr_valid_p(al_head(al_tail(f))))) {
          return std::vector<AlVal>{nullptr, aliases, nullptr, seen};
        } else {
          const auto hdr = al_head(al_tail(f));
          const auto name = al_string_downcase(al_str(xao_type_hdr_name(hdr)));
          const auto aps = xao_lower_syms_loop(xao_type_hdr_params(hdr), nullptr);
          const auto ent = std::vector<AlVal>{al_sym("alias"), aps, al_nth(int64_t{2}, f)};
          if (xao_reserved_type_alias_name_p(name) ||
            al_truthy(xao_str_has_slash(name)) ||
            al_has(seen, name)) {
            return std::vector<AlVal>{nullptr, aliases, nullptr, seen};
          } else {
            return xao_collect_type_decls_loop(
              al_tail(forms),
              al_put(aliases, name, ent),
              al_cons(al_cons(name, ent), decls),
              al_put(seen, name, true)
            );
          }
        }
      } else if (al_eq(hd, al_sym("struct")) || al_eq(hd, al_sym("defstruct"))) {
        if (!(al_truthy(xao_proper_list_p(f)) &&
          (xao_proper_list_len(f) >= int64_t{2}) &&
          xao_type_hdr_valid_p(al_head(al_tail(f))))) {
          return std::vector<AlVal>{nullptr, aliases, nullptr, seen};
        } else {
          const auto hdr = al_head(al_tail(f));
          const auto name = al_string_downcase(al_str(xao_type_hdr_name(hdr)));
          const auto aps = xao_lower_syms_loop(xao_type_hdr_params(hdr), nullptr);
          const auto ent = std::vector<AlVal>{al_sym("nominal"), aps, al_tail(al_tail(f)), al_sym("struct")};
          if (xao_reserved_type_alias_name_p(name) ||
            al_truthy(xao_str_has_slash(name)) ||
            al_has(seen, name)) {
            return std::vector<AlVal>{nullptr, aliases, nullptr, seen};
          } else {
            return xao_collect_type_decls_loop(
              al_tail(forms),
              al_put(aliases, name, ent),
              al_cons(al_cons(name, ent), decls),
              al_put(seen, name, true)
            );
          }
        }
      } else if (al_eq(hd, al_sym("newtype"))) {
        const auto nr = xao_t21a_collect_entry(f, seen);
        if (al_is_null(al_at_c<0>(nr))) {
          return std::vector<AlVal>{nullptr, aliases, nullptr, seen};
        } else {
          const auto nm = al_at_c<1>(nr);
          const auto ent = al_at_c<2>(nr);
          return xao_collect_type_decls_loop(
            al_tail(forms),
            al_put(aliases, nm, ent),
            al_cons(al_cons(nm, ent), decls),
            al_put(seen, nm, true)
          );
        }
      } else if (al_eq(hd, al_sym("data"))) {
        if (!(al_truthy(xao_proper_list_p(f)) &&
          (xao_proper_list_len(f) >= int64_t{2}) &&
          xao_type_hdr_valid_p(al_head(al_tail(f))))) {
          return std::vector<AlVal>{nullptr, aliases, nullptr, seen};
        } else {
          const auto hdr = al_head(al_tail(f));
          const auto name = al_string_downcase(al_str(xao_type_hdr_name(hdr)));
          const auto aps = xao_lower_syms_loop(xao_type_hdr_params(hdr), nullptr);
          const auto ent = std::vector<AlVal>{al_sym("nominal"), aps, al_tail(al_tail(f)), al_sym("data")};
          if (xao_reserved_type_alias_name_p(name) ||
            al_truthy(xao_str_has_slash(name)) ||
            al_has(seen, name)) {
            return std::vector<AlVal>{nullptr, aliases, nullptr, seen};
          } else {
            return xao_collect_type_decls_loop(
              al_tail(forms),
              al_put(aliases, name, ent),
              al_cons(al_cons(name, ent), decls),
              al_put(seen, name, true)
            );
          }
        }
      } else {
        return xao_collect_type_decls_loop(al_tail(forms), aliases, decls, seen);
      }
    } else {
      return xao_collect_type_decls_loop(al_tail(forms), aliases, decls, seen);
    }
  }
}

/// Collect top-level `(type ...)`, `(struct ...)`, `(defstruct ...)`, and `(data ...)` declarations into a declaration map.
[[nodiscard]] AlVal xao_collect_type_aliases_loop(auto forms, auto aliases) {
  const auto r = xao_collect_type_decls_loop(forms, aliases, nullptr, AlMap{});
  return al_cons(al_at_c<0>(r), al_at_c<1>(r));
}

/// Build a lowercased string set from a list of lowercased type-parameter names.
[[nodiscard]] AlVal xao_str_list_to_set(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xao_str_list_to_set(al_tail(xs), al_put(acc, al_head(xs), true));
  }
}

/// Validate every collected `(type ...)`, `(struct ...)`, `(defstruct ...)`, and `(data ...)` body under its own `(tpset, epset)` and per-scope variant tracking.
// local
[[nodiscard]] bool xao_validate_type_decls_loop(auto decls, auto aliases, auto seen_vars) {
  if (al_is_null(decls)) {
    return true;
  } else {
    const auto d = al_head(decls);
    const auto k = al_head(d);
    const auto entry = al_tail(d);
    const auto psets = xao_split_param_sets_loop(al_at_c<1>(entry), AlMap{}, AlMap{});
    const auto tpset = al_head(psets);
    const auto epset = al_tail(psets);
    if (al_eq(al_at_c<0>(entry), al_sym("alias"))) {
      if (al_truthy(xao_type_expr_loop_eff_ctx(
        al_list(
          std::vector<AlVal>{
            al_at_c<2>(entry),
            nullptr,
            nullptr,
            al_put(AlMap{}, k, true),
            int64_t{0},
            nullptr,
          }
        ),
        tpset,
        epset,
        true,
        aliases
      ))) {
        return xao_validate_type_decls_loop(al_tail(decls), aliases, seen_vars);
      } else {
        return false;
      }
    } else if (al_eq(al_at_c<3>(entry), al_sym("newtype"))) {
      if (al_truthy(xao_t21a_validate_base(al_at_c<2>(entry), tpset, epset, aliases))) {
        return xao_validate_type_decls_loop(al_tail(decls), aliases, seen_vars);
      } else {
        return false;
      }
    } else if (al_eq(al_at_c<3>(entry), al_sym("struct"))) {
      const auto fields = xao_extract_struct_fields_with_aliases(al_at_c<2>(entry), tpset, aliases);
      if (xao_validate_field_specs_loop(fields, tpset, epset, aliases, AlMap{})) {
        return xao_validate_type_decls_loop(al_tail(decls), aliases, seen_vars);
      } else {
        return false;
      }
    } else {
      const auto vr = xao_validate_data_variants_loop(
        al_at_c<2>(entry),
        tpset,
        epset,
        aliases,
        seen_vars,
        int64_t{0}
      );
      if (al_truthy(al_head(vr))) {
        return xao_validate_type_decls_loop(al_tail(decls), aliases, al_tail(vr));
      } else {
        return false;
      }
    }
  }
}

/// Validate every collected declaration entry in `aliases` by key list.
[[nodiscard]] bool xao_validate_type_aliases_loop(auto ks, auto aliases) {
  if (al_is_null(ks)) {
    return true;
  } else {
    const auto k = al_head(ks);
    const auto entry = al_get(aliases, k);
    if (xao_validate_type_decls_loop(al_list(al_cons(k, entry)), aliases, AlMap{})) {
      return xao_validate_type_aliases_loop(al_tail(ks), aliases);
    } else {
      return false;
    }
  }
}

/// Project one module's validated local type declarations onto its export set, capturing local alias scope on exported aliases.
// local
[[nodiscard]] AlVal xao_project_exported_tdecls_loop(auto ks, auto al, auto has_exp, auto exp_map, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    const auto ok = (al_is_null(has_exp) || al_has(exp_map, al_sym(k)));
    if (!al_truthy(ok)) {
      return xao_project_exported_tdecls_loop(al_tail(ks), al, has_exp, exp_map, acc);
    } else {
      const auto ent = al_get(al, k);
      const auto e2 = [&]() -> AlVal {
        if (al_eq(al_at_c<0>(ent), al_sym("alias"))) {
          return std::vector<AlVal>{al_sym("alias"), al_at_c<1>(ent), al_at_c<2>(ent), al};
        } else if (al_eq(al_at_c<0>(ent), al_sym("nominal"))) {
          return std::vector<AlVal>{
            al_sym("nominal"),
            al_at_c<1>(ent),
            al_at_c<2>(ent),
            al_at_c<3>(ent),
            al,
          };
        } else {
          return ent;
        }
      }();
      return xao_project_exported_tdecls_loop(al_tail(ks), al, has_exp, exp_map, al_put(acc, k, e2));
    }
  }
}

/// Insert qualified `pfx/tname` entries for every exported type declaration in `tmap` into `aliases`.
// local
[[nodiscard]] AlVal xao_put_prefixed_tdecls_loop(auto ks, auto tmap, std::string pfx, auto aliases) {
  if (al_is_null(ks)) {
    return aliases;
  } else {
    const auto k = al_head(ks);
    return xao_put_prefixed_tdecls_loop(
      al_tail(ks),
      tmap,
      pfx,
      al_put(aliases, al_cat(pfx, "/", k), al_get(tmap, k))
    );
  }
}

/// Insert unqualified entries for every exported type declaration in `tmap` into `aliases`.
// local
[[nodiscard]] AlVal xao_put_unqual_tdecls_loop(auto ks, auto tmap, auto aliases) {
  if (al_is_null(ks)) {
    return aliases;
  } else {
    const auto k = al_head(ks);
    return xao_put_unqual_tdecls_loop(al_tail(ks), tmap, al_put(aliases, k, al_get(tmap, k)));
  }
}

/// Insert unqualified entries only for names listed in an `(import M :only (...))` list.
// local
[[nodiscard]] AlVal xao_put_only_tdecls_loop(auto xs, auto tmap, auto aliases) {
  if (al_is_null(xs)) {
    return aliases;
  } else if (al_is_sym(al_head(xs))) {
    const auto k = al_string_downcase(al_str(al_head(xs)));
    if (al_has(tmap, k)) {
      return xao_put_only_tdecls_loop(al_tail(xs), tmap, al_put(aliases, k, al_get(tmap, k)));
    } else {
      return xao_put_only_tdecls_loop(al_tail(xs), tmap, aliases);
    }
  } else {
    return xao_put_only_tdecls_loop(al_tail(xs), tmap, aliases);
  }
}

/// Register qualified `mname/tname` entries for all modules present in `mod-tdecls`.
// local
[[nodiscard]] AlVal xao_seed_mod_qualified_tdecls_loop(auto mks, auto mod_tdecls, auto aliases) {
  if (al_is_null(mks)) {
    return aliases;
  } else {
    const auto mn = al_head(mks);
    const auto tm = al_get(mod_tdecls, mn);
    return xao_seed_mod_qualified_tdecls_loop(
      al_tail(mks),
      mod_tdecls,
      xao_put_prefixed_tdecls_loop(al_map_keys(tm), tm, mn, aliases)
    );
  }
}

/// Apply all `(import ...)` forms in `forms` against `mod-tdecls` to bring imported type declarations into `aliases`.
// local
[[nodiscard]] AlVal xao_apply_imports_tdecls_loop(auto forms, auto mod_tdecls, auto aliases) {
  if (al_is_null(forms)) {
    return aliases;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_eq(al_head(f), al_sym("import")) &&
      al_is_pair(al_tail(f)) &&
      al_is_sym(al_head(al_tail(f)))) {
      const auto mname = al_string_downcase(al_str(al_head(al_tail(f))));
      const auto opts = al_if(al_truthy(xao_proper_list_p(al_tail(al_tail(f)))), [&]() { return xao_parse_import_opts_strict(al_tail(al_tail(f)), nullptr, nullptr, nullptr); }, [&]() { return std::vector<AlVal>{nullptr, nullptr, nullptr, nullptr}; });
      const auto opts_ok = al_at_c<0>(opts);
      const auto alias = al_at_c<1>(opts);
      const auto has_only = al_at_c<2>(opts);
      const auto only_list = al_at_c<3>(opts);
      if (al_is_null(opts_ok) || al_is_null(mod_tdecls) || (!(al_has(mod_tdecls, mname)))) {
        return xao_apply_imports_tdecls_loop(al_tail(forms), mod_tdecls, aliases);
      } else {
        const auto tm = al_get(mod_tdecls, mname);
        const auto ks = al_map_keys(tm);
        const auto al1 = [&]() -> AlVal {
          if (!al_is_null(alias)) {
            return xao_put_prefixed_tdecls_loop(ks, tm, alias, aliases);
          } else if (al_truthy(has_only)) {
            return xao_put_only_tdecls_loop(only_list, tm, aliases);
          } else {
            return xao_put_unqual_tdecls_loop(ks, tm, aliases);
          }
        }();
        return xao_apply_imports_tdecls_loop(al_tail(forms), mod_tdecls, al1);
      }
    } else {
      return xao_apply_imports_tdecls_loop(al_tail(forms), mod_tdecls, aliases);
    }
  }
}

/// Collect and validate exported type declarations for every in-file `(module M ...)` form into `mod-tdecls`.
// local
[[nodiscard]] AlVal xao_collect_in_file_mod_tdecls_loop(auto forms, auto base_aliases, auto mod_tdecls) {
  if (al_is_null(forms)) {
    return al_cons(true, mod_tdecls);
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_eq(al_head(f), al_sym("module")) &&
      (xao_proper_list_len(f) >= int64_t{2}) &&
      al_is_sym(al_head(al_tail(f)))) {
      const auto mname = al_string_downcase(al_str(al_head(al_tail(f))));
      const auto mbody = al_tail(al_tail(f));
      const auto mr = xao_collect_and_validate_aliases_with(mbody, base_aliases, mod_tdecls);
      if (al_is_null(al_at_c<0>(mr))) {
        return al_cons(nullptr, mod_tdecls);
      } else {
        const auto mal = al_at_c<1>(mr);
        const auto mseen = al_at_c<3>(mr);
        const auto er = xao_collect_mod_body_exps(mbody, AlMap{}, nullptr);
        const auto exptm = xao_project_exported_tdecls_loop(
          al_map_keys(mseen),
          mal,
          al_head(er),
          al_tail(er),
          AlMap{}
        );
        return xao_collect_in_file_mod_tdecls_loop(
          al_tail(forms),
          base_aliases,
          al_put(mod_tdecls, mname, exptm)
        );
      }
    } else {
      return xao_collect_in_file_mod_tdecls_loop(al_tail(forms), base_aliases, mod_tdecls);
    }
  }
}

/// Collect and validate all `(type ...)`, `(struct ...)`, `(defstruct ...)`, `(data ...)`, and module-exported declarations over `base-aliases` and `mod-tdecls`,
/// with every Wave-T15 associated type name registered first so projections taint.
// local
[[nodiscard]] AlVal xao_collect_and_validate_aliases_with(auto forms, auto base_aliases, auto mod_tdecls) {
  const auto base_al = xao_t15_reg_assoc(
    forms,
    "",
    al_if(al_is_null(base_aliases), [&]() { return AlMap{}; }, [&]() { return base_aliases; })
  );
  const auto mt0 = al_if(al_is_null(mod_tdecls), [&]() { return AlMap{}; }, [&]() { return mod_tdecls; });
  const auto mr = xao_collect_in_file_mod_tdecls_loop(forms, base_al, mt0);
  if (al_is_null(al_head(mr))) {
    return std::vector<AlVal>{nullptr, base_al, mt0, AlMap{}};
  } else {
    const auto mt1 = al_tail(mr);
    const auto al0 = xao_seed_mod_qualified_tdecls_loop(al_map_keys(mt1), mt1, base_al);
    const auto al1 = xao_apply_imports_tdecls_loop(forms, mt1, al0);
    const auto r = xao_collect_type_decls_loop(forms, al1, nullptr, AlMap{});
    if (al_is_null(al_at_c<0>(r))) {
      return std::vector<AlVal>{nullptr, al_at_c<1>(r), mt1, al_at_c<3>(r)};
    } else {
      const auto al2 = al_at_c<1>(r);
      const auto decls = al_at_c<2>(r);
      const auto seen = al_at_c<3>(r);
      if (xao_validate_type_decls_loop(decls, al2, AlMap{})) {
        return std::vector<AlVal>{true, al2, mt1, seen};
      } else {
        return std::vector<AlVal>{nullptr, al2, mt1, seen};
      }
    }
  }
}

/// Collect and validate all `(type ...)`, `(struct ...)`, `(defstruct ...)`, and `(data ...)` declarations in `forms` over `base-aliases`, returning `(ok-p . aliases)`.
[[nodiscard]] AlVal xao_collect_and_validate_aliases(auto forms, auto base_aliases) {
  const auto r = xao_collect_and_validate_aliases_with(forms, base_aliases, AlMap{});
  return al_cons(al_at_c<0>(r), al_at_c<1>(r));
}

/// Explicit-stack walk checking whether an expression contains an unquoted reference to `result` (excluding `(Result T ...)` ADT type heads under `tpset`/`epset`).
// local
[[nodiscard]] AlVal xao_ret_mentions_result_loop_with(auto stk, auto tpset, auto epset) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto expr = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(expr) && (!al_is_null(expr))) {
      if (al_equal(al_string_downcase(al_str(expr)), "result")) {
        return true;
      } else {
        return xao_ret_mentions_result_loop_with(rem, tpset, epset);
      }
    } else if (al_is_pair(expr)) {
      const auto hd = al_head(expr);
      if (al_is_sym(hd) &&
        (!al_is_null(hd)) &&
        al_truthy([&]() -> AlVal {
          const auto hs = al_string_downcase(al_str(hd));
          return (al_equal(hs, "quote") || al_equal(hs, "__xa_vec_lit") || al_equal(hs, "%f64"));
        }())) {
        return xao_ret_mentions_result_loop_with(rem, tpset, epset);
      } else if (al_is_sym(hd) &&
        (!al_is_null(hd)) &&
        al_equal(al_string_downcase(al_str(hd)), "result") &&
        al_is_pair(al_tail(expr)) &&
        al_truthy(xao_proper_list_p(al_tail(expr))) &&
        al_truthy(xao_type_expr_loop_eff(
          xao_push_targs_tag(al_reverse(al_tail(expr)), true, {}),
          tpset,
          epset,
          true
        ))) {
        return xao_ret_mentions_result_loop_with(al_cons(al_tail(expr), rem), tpset, epset);
      } else {
        return xao_ret_mentions_result_loop_with(
          al_cons(al_head(expr), al_cons(al_tail(expr), rem)),
          tpset,
          epset
        );
      }
    } else {
      return xao_ret_mentions_result_loop_with(rem, tpset, epset);
    }
  }
}

/// Explicit-stack walk checking whether an expression contains an unquoted reference to `result` (excluding `(Result T ...)` ADT type heads).
[[nodiscard]] AlVal xao_ret_mentions_result_loop(auto stk) {
  return xao_ret_mentions_result_loop_with(stk, nullptr, nullptr);
}

/// Return true when a return-annotation subform mentions `result` unquoted under `tpset`/`epset` (indicating a refinement predicate).
// local
[[nodiscard]] AlVal xao_ret_mentions_result_with_p(auto expr, auto tpset, auto epset) {
  return xao_ret_mentions_result_loop_with(al_list(expr), tpset, epset);
}

/// Return true when a return-annotation subform mentions `result` unquoted (indicating a refinement predicate).
[[nodiscard]] AlVal xao_ret_mentions_result_p(auto expr) {
  return xao_ret_mentions_result_loop_with(al_list(expr), nullptr, nullptr);
}

/// Recognize known refinement predicate heads to distinguish refinements from nested parameterized types.
[[nodiscard]] AlVal xao_ret_pred_head_p(auto p0) {
  return al_and(
    al_is_pair(p0),
    [&]() -> AlVal {
      return al_and(
        al_is_sym(al_head(p0)),
        [&]() -> AlVal {
          return al_and(
            (!al_is_null(al_head(p0))),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                const auto s = al_string_downcase(al_str(al_head(p0)));
                return (al_equal(s, "=") ||
                  al_equal(s, "<") ||
                  al_equal(s, ">") ||
                  al_equal(s, "<=") ||
                  al_equal(s, ">=") ||
                  al_equal(s, "fx=") ||
                  al_equal(s, "fx<") ||
                  al_equal(s, "fx>") ||
                  al_equal(s, "fx<=") ||
                  al_equal(s, "fx>=") ||
                  al_equal(s, "f64=") ||
                  al_equal(s, "f64<") ||
                  al_equal(s, "f64>") ||
                  al_equal(s, "and") ||
                  al_equal(s, "or") ||
                  al_equal(s, "not") ||
                  al_equal(s, "eq") ||
                  al_equal(s, "equal") ||
                  al_equal(s, "null") ||
                  al_equal(s, "pairp") ||
                  al_equal(s, "vecp") ||
                  al_equal(s, "pvecp") ||
                  al_equal(s, "mapp") ||
                  al_equal(s, "pidp") ||
                  al_equal(s, "futurep") ||
                  al_equal(s, "numberp") ||
                  al_equal(s, "stringp") ||
                  al_equal(s, "symbolp") ||
                  al_equal(s, "->>"));
              }();
            }
          );
        }
      );
    }
  );
}

/// Tail-recursive check whether an `(or ...)` form contains an expression/predicate branch (including nested call arguments or defined functions in `val-env`) rather than type arguments.
[[nodiscard]] bool xao_or_looks_like_pred_loop(auto stk, auto val_env) {
  if (al_is_null(stk)) {
    return false;
  } else {
    const auto e = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_int(e) || al_is_str(e) || al_eq(e, true) || al_truthy(xao_fl_form_p(e))) {
      return true;
    } else if (al_is_null(e)) {
      return xao_or_looks_like_pred_loop(rem, val_env);
    } else if (al_is_sym(e)) {
      if (al_equal(al_string_downcase(al_str(e)), "result")) {
        return true;
      } else {
        return xao_or_looks_like_pred_loop(rem, val_env);
      }
    } else if (al_is_pair(e) &&
      al_truthy(xao_proper_list_p(e)) &&
      al_is_sym(al_head(e)) &&
      (!al_is_null(al_head(e)))) {
      const auto hd = al_head(e);
      const auto hs = al_string_downcase(al_str(hd));
      if (al_equal(hs, "or")) {
        return xao_or_looks_like_pred_loop(xao_append_fast(al_tail(e), rem), val_env);
      } else if (al_truthy(xao_t21_any_packed_vec_ctor_p(hs)) &&
        (!((!al_is_null(val_env)) && al_eq(al_map_get_or(val_env, hd, nullptr), true)))) {
        return xao_or_looks_like_pred_loop(rem, val_env);
      } else if ((al_equal(hs, "vec") || al_equal(hs, "!vec") || al_equal(hs, "&vec")) &&
        al_truthy(xao_list_len_eq(al_tail(e), int64_t{2})) &&
        al_truthy(xao_t21_len_shape_p(al_nth(int64_t{2}, e)))) {
        return xao_or_looks_like_pred_loop(al_cons(al_head(al_tail(e)), rem), val_env);
      } else if (xao_sym_lit_type_p(e)) {
        return xao_or_looks_like_pred_loop(rem, val_env);
      } else if (al_truthy(xao_ret_pred_head_p(e)) ||
        al_truthy(xao_pure_op_p(hd)) ||
        al_truthy(xao_special_opaque_head_p(hd)) ||
        al_truthy(xao_defun_head_p(hd)) ||
        al_eq(hd, al_sym("if"))) {
        return true;
      } else if (al_equal(hs, "fn")) {
        return xao_or_looks_like_pred_loop(rem, val_env);
      } else if ((!al_is_null(val_env)) &&
        ((!al_truthy(xao_builtin_type_ctor_p(hs))) || xao_typed_vec_ctor_p(hs)) &&
        al_eq(al_map_get_or(val_env, hd, nullptr), true)) {
        return true;
      } else {
        return xao_or_looks_like_pred_loop(xao_append_fast(al_tail(e), rem), val_env);
      }
    } else {
      return true;
    }
  }
}

/// Return true when an `(or ...)` return subform looks like a boolean refinement predicate rather than a union type.
[[nodiscard]] bool xao_or_looks_like_pred_with_p(auto p0, auto val_env) {
  return xao_or_looks_like_pred_loop(al_tail(p0), val_env);
}

/// Return true when an `(or ...)` return subform looks like a boolean refinement predicate without value-scope lookup.
[[nodiscard]] bool xao_or_looks_like_pred_p(auto p0) {
  return xao_or_looks_like_pred_loop(al_tail(p0), nullptr);
}

/// Distinguish a refinement predicate from a nested type argument using optional `val-env` for defined predicate functions.
[[nodiscard]] bool xao_ret_is_pred_with_p(auto p0, auto tpset, auto epset, auto val_env) {
  if (al_truthy(xao_ret_mentions_result_with_p(p0, tpset, epset))) {
    return true;
  } else if (al_is_pair(p0) &&
    al_truthy(xao_proper_list_p(p0)) &&
    al_is_sym(al_head(p0)) &&
    (!al_is_null(al_head(p0))) &&
    al_equal(al_string_downcase(al_str(al_head(p0))), "or")) {
    return xao_or_looks_like_pred_with_p(p0, val_env);
  } else {
    return al_truthy(xao_ret_pred_head_p(p0));
  }
}

/// Distinguish a refinement predicate from a nested type argument, treating type-like `(or ...)` forms as union types so invalid unions stay in the base type.
[[nodiscard]] bool xao_ret_is_pred_p(auto p0, auto tpset, auto epset) {
  return xao_ret_is_pred_with_p(p0, tpset, epset, nullptr);
}

/// Validate generic type and effect parameters in a struct, data, or type header, rejecting empty, slash-containing, reserved, duplicate, and invalid `!` names.
[[nodiscard]] bool xao_type_hdr_params_valid_loop(auto xs, auto seen) {
  if (al_is_null(xs)) {
    return true;
  } else if (!al_is_pair(xs)) {
    return false;
  } else {
    const auto p = al_head(xs);
    if (!al_truthy(xao_non_nil_sym_p(p))) {
      return false;
    } else {
      const auto low = al_string_downcase(al_str(p));
      if (al_len(low) == int64_t{0}) {
        return false;
      } else if (al_truthy(xao_str_has_slash(low))) {
        return false;
      } else if (al_has(seen, low)) {
        return false;
      } else if (al_at_c<0>(low) == int64_t{33}) {
        if (al_truthy(xao_eparam_sym_p(p))) {
          return xao_type_hdr_params_valid_loop(al_tail(xs), al_put(seen, low, true));
        } else {
          return false;
        }
      } else if (xao_reserved_type_alias_name_p(low)) {
        return false;
      } else {
        return xao_type_hdr_params_valid_loop(al_tail(xs), al_put(seen, low, true));
      }
    }
  }
}

/// Validate a struct, data, or type declaration header (accepting type vars and valid `!e` effect binders, rejecting invalid binders and duplicates).
[[nodiscard]] bool xao_type_hdr_valid_p(auto hdr) {
  if (al_truthy(xao_non_nil_sym_p(hdr)) &&
    (al_len(al_str(hdr)) > int64_t{0}) &&
    (!al_truthy(xao_sym_bang_p(hdr)))) {
    return true;
  } else if (al_is_pair(hdr) &&
    al_truthy(xao_proper_list_p(hdr)) &&
    al_truthy(xao_non_nil_sym_p(al_head(hdr))) &&
    (al_len(al_str(al_head(hdr))) > int64_t{0}) &&
    (!al_truthy(xao_sym_bang_p(al_head(hdr)))) &&
    al_is_pair(al_tail(hdr)) &&
    xao_type_hdr_params_valid_loop(al_tail(hdr), AlMap{})) {
    return true;
  } else {
    return false;
  }
}

/// Extract the type name symbol from a valid plain or generic struct/data/type header, or nil if invalid.
[[nodiscard]] AlVal xao_type_hdr_name(auto hdr) {
  if (xao_type_hdr_valid_p(hdr)) {
    if (al_is_pair(hdr)) {
      return al_head(hdr);
    } else {
      return hdr;
    }
  } else {
    return nullptr;
  }
}

/// Extract all header parameters (value type params and `!e` effect params in positional order) from a valid parameterized struct/data/type header.
[[nodiscard]] AlVal xao_type_hdr_params(auto hdr) {
  if (al_is_pair(hdr) && xao_type_hdr_valid_p(hdr)) {
    return al_tail(hdr);
  } else {
    return nullptr;
  }
}

/// Extract value type parameters (excluding `!e` effect params) from a valid parameterized struct/data/type header, or nil.
[[nodiscard]] AlVal xao_type_hdr_tparams(auto hdr) {
  if (al_is_pair(hdr) && xao_type_hdr_valid_p(hdr)) {
    return xao_fn_hdr_filter_params_loop(al_tail(hdr), nullptr, nullptr);
  } else {
    return nullptr;
  }
}

/// Extract `!e` effect parameters from a valid parameterized struct/data/type header, or nil.
[[nodiscard]] AlVal xao_type_hdr_eparams(auto hdr) {
  if (al_is_pair(hdr) && xao_type_hdr_valid_p(hdr)) {
    return xao_fn_hdr_filter_params_loop(al_tail(hdr), true, nullptr);
  } else {
    return nullptr;
  }
}

/// Split a return spec into (base-type . pred-or-nil), decoding reader float atoms and respecting parameterized containers, length-indexed vectors, effect-parameterized types, unions, pids, type/effect scopes, aliases, and defined predicate functions in `val-env`.
[[nodiscard]] AlVal xao_split_ret_refinement_with_ctx(auto rawret, auto tpset, auto epset, auto val_env) {
  if (al_is_pair(rawret) &&
    al_truthy(xao_list_len_eq(rawret, int64_t{2})) &&
    al_is_pair(al_head(al_tail(rawret))) &&
    (!al_truthy(xao_fl_form_p(al_head(al_tail(rawret)))))) {
    const auto t0 = al_head(rawret);
    const auto p0 = al_head(al_tail(rawret));
    if (xao_sym_lit_type_p(p0)) {
      return al_cons(rawret, nullptr);
    } else if (al_is_sym(t0) && (!al_is_null(t0))) {
      const auto ts = al_string_downcase(al_str(t0));
      if (al_equal(ts, "values") ||
        al_equal(ts, "fn") ||
        al_equal(ts, "struct") ||
        al_equal(ts, "?") ||
        al_equal(ts, "tuple") ||
        al_equal(ts, "or") ||
        al_truthy(xao_t15_rec_head_p(t0))) {
        return al_cons(rawret, nullptr);
      } else if (al_equal(ts, "list") ||
        al_equal(ts, "vec") ||
        al_equal(ts, "pvec") ||
        al_equal(ts, "!vec") ||
        al_equal(ts, "&vec") ||
        al_equal(ts, "future") ||
        al_equal(ts, "pid")) {
        if (xao_ret_is_pred_with_p(p0, tpset, epset, val_env)) {
          return al_cons(t0, p0);
        } else {
          return al_cons(rawret, nullptr);
        }
      } else if (al_truthy(xao_t21_any_packed_vec_ctor_p(ts)) &&
        al_truthy(xao_t21_len_head_p(p0, tpset, epset))) {
        return al_cons(rawret, nullptr);
      } else if (al_truthy(xao_sym_bang_p(t0)) ||
        al_truthy(xao_builtin_type_name_p(ts)) ||
        ((!al_is_null(tpset)) && al_has(tpset, ts))) {
        return al_cons(t0, p0);
      } else if (xao_ret_is_pred_with_p(p0, tpset, epset, val_env)) {
        return al_cons(t0, p0);
      } else if (al_is_pair(p0) &&
        al_is_sym(al_head(p0)) &&
        (!al_is_null(al_head(p0))) &&
        (al_equal(al_string_downcase(al_str(al_head(p0))), "or") ||
          xao_valid_cap_sym_p(al_head(p0)) ||
          al_truthy(xao_eparam_sym_p(al_head(p0))))) {
        return al_cons(rawret, nullptr);
      } else if (al_truthy(xao_type_expr_loop_eff(al_list(al_cons(p0, true)), tpset, epset, true))) {
        return al_cons(rawret, nullptr);
      } else {
        return al_cons(t0, p0);
      }
    } else {
      return al_cons(t0, p0);
    }
  } else {
    return al_cons(rawret, nullptr);
  }
}

/// Split a return spec into (base-type . pred-or-nil), respecting parameterized containers, unions, pids, type params, and effect params.
[[nodiscard]] AlVal xao_split_ret_refinement_with_eff(auto rawret, auto tpset, auto epset) {
  return xao_split_ret_refinement_with_ctx(rawret, tpset, epset, nullptr);
}

/// Split a return spec into (base-type . pred-or-nil), respecting parameterized containers and in-scope type params.
[[nodiscard]] AlVal xao_split_ret_refinement_with(auto rawret, auto tpset) {
  return xao_split_ret_refinement_with_eff(rawret, tpset, nullptr);
}

/// Strip a refinement predicate from a return-type spec within type- and effect-parameter scopes.
[[nodiscard]] AlVal xao_split_ret_base_type_with_eff(auto rawret, auto tpset, auto epset) {
  return al_head(xao_split_ret_refinement_with_eff(rawret, tpset, epset));
}

/// Strip a refinement predicate from a return-type spec within type-parameter scope `tpset`.
[[nodiscard]] AlVal xao_split_ret_base_type_with(auto rawret, auto tpset) {
  return al_head(xao_split_ret_refinement_with_eff(rawret, tpset, nullptr));
}

/// Strip a refinement predicate from a return-type spec to obtain its underlying base type.
[[nodiscard]] AlVal xao_split_ret_base_type(auto rawret) {
  return al_head(xao_split_ret_refinement_with_eff(rawret, nullptr, nullptr));
}

/// Detect user-defined struct (or unresolved type-param) return types within type- and effect-parameter scopes.
[[nodiscard]] AlVal xao_user_struct_ret_p_with_eff(auto ret_ty, auto tpset, auto epset) {
  const auto base = xao_split_ret_base_type_with_eff(ret_ty, tpset, epset);
  if (al_is_null(base) || al_truthy(xao_fl_form_p(base))) {
    return nullptr;
  } else if (al_truthy(xao_sym_bang_p(base))) {
    return nullptr;
  } else if (al_is_sym(base)) {
    return (!al_truthy(xao_builtin_type_name_p(al_string_downcase(al_str(base)))));
  } else if (al_is_pair(base) && al_is_sym(al_head(base))) {
    const auto hs = al_string_downcase(al_str(al_head(base)));
    return (al_equal(hs, "struct") || (!al_truthy(xao_builtin_type_ctor_p(hs))));
  } else {
    return nullptr;
  }
}

/// Detect user-defined struct (or unresolved type-param) return types whose i64 params may carry BigInts.
[[nodiscard]] AlVal xao_user_struct_ret_p_with(auto ret_ty, auto tpset) {
  return xao_user_struct_ret_p_with_eff(ret_ty, tpset, nullptr);
}

/// Detect user-defined struct return types without enclosing function type parameters.
[[nodiscard]] AlVal xao_user_struct_ret_p(auto ret_ty) {
  return xao_user_struct_ret_p_with_eff(ret_ty, nullptr, nullptr);
}

/// True when a def header prefix carries an (ensures ...) contract.
[[nodiscard]] bool xao_prefix_has_ensures_p(auto prefix) {
  if (!al_is_pair(prefix)) {
    return false;
  } else if (al_is_pair(al_head(prefix)) &&
    al_is_sym(al_head(al_head(prefix))) &&
    al_equal(al_string_downcase(al_str(al_head(al_head(prefix)))), "ensures")) {
    return true;
  } else {
    return xao_prefix_has_ensures_p(al_tail(prefix));
  }
}

/// Declared return class enabling the root exception: a plain i64/fixnum, str/string, f64/float or sym/symbol
/// return type on a non-generic def with a single body form and no ensures clause; nil otherwise. An exact `int`
/// or a `num` return yields nil, so the i64-only root folds and narrowing rewrites fail closed there.
[[nodiscard]] AlVal xao_def_root_class(auto fhdr, auto prefix, auto body) {
  const auto rt = xao_prefix_ret_type(prefix);
  if (al_is_null(rt) ||
    (!al_is_sym(rt)) ||
    al_is_pair(fhdr) ||
    (!(al_truthy(xao_list_len_eq(body, int64_t{1})))) ||
    xao_prefix_has_ensures_p(prefix)) {
    return nullptr;
  } else {
    const auto s = al_string_downcase(al_str(rt));
    if (al_equal(s, "i64") || al_equal(s, "fixnum")) {
      return al_sym("i64");
    } else if (al_equal(s, "str") || al_equal(s, "string")) {
      return al_sym("str");
    } else if (al_equal(s, "f64") || al_equal(s, "float")) {
      return al_sym("f64");
    } else if (al_equal(s, "sym") || al_equal(s, "symbol")) {
      return al_sym("sym");
    } else {
      return nullptr;
    }
  }
}

/// Optimize a single-form def body as the return-position root with declared class root-k; same result shape as
/// xao-opt-expr-list.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xao_opt_root_body(auto e, auto laws, auto max_iters, auto node_cap, auto impure_fns, auto shadow, auto int_vars, auto has_setq, auto epset, auto root_k) {
  const auto [oe, _steps, ok, chg, pcert] = xao_optimize_expr_rec_k(
    e,
    laws,
    max_iters,
    node_cap,
    impure_fns,
    shadow,
    int_vars,
    has_setq,
    epset,
    root_k
  );
  return std::make_tuple(al_list(oe), ok, chg, al_list(pcert));
}

/// Extract the declared return type after '->' from a parsed def/defun header prefix.
[[nodiscard]] AlVal xao_prefix_ret_type(auto prefix) {
  if (al_is_pair(prefix) &&
    al_is_sym(al_head(prefix)) &&
    al_equal(al_string_downcase(al_str(al_head(prefix))), "->") &&
    al_is_pair(al_tail(prefix))) {
    return al_head(al_tail(prefix));
  } else {
    return nullptr;
  }
}

/// Tail-recursive parameter info collector tracking `&rest` so both typed and bare rest params are marked `'non-int`;
/// `int` parameters bind the exact-integer kind and `num` parameters the fail-closed numeric kind, never a fixnum fact.
[[nodiscard]] std::tuple<AlVal, AlVal> xao_split_param_info_loop(auto params, auto shadow, auto iv, auto allow_big, bool after_rest, auto aliases) {
  if (al_is_null(params)) {
    return std::make_tuple(shadow, iv);
  } else {
    const auto p = al_head(params);
    if (xao_rest_kw_p(p)) {
      return xao_split_param_info_loop(al_tail(params), shadow, iv, allow_big, true, aliases);
    } else {
      const auto ps = xao_param_sym(p);
      const auto pt = xao_param_type(p);
      const auto dk = xao_declared_type_kind_al(pt, aliases);
      if (al_is_null(ps)) {
        return xao_split_param_info_loop(al_tail(params), shadow, iv, allow_big, after_rest, aliases);
      } else {
        const auto sh1 = al_put(shadow, ps, true);
        const auto iv1 = [&]() -> AlVal {
          if (after_rest) {
            return al_put(iv, ps, al_sym("non-int"));
          } else if (!al_is_null(dk)) {
            return al_put(iv, ps, dk);
          } else if (al_truthy(xao_i64_type_p(pt))) {
            return al_put(iv, ps, (al_truthy(allow_big) ? al_sym("int") : al_sym("fix")));
          } else if (xao_non_int_type_p(pt)) {
            return al_put(iv, ps, xao_mk_non_int_iv(pt, aliases));
          } else {
            return al_del(iv, ps);
          }
        }();
        return xao_split_param_info_loop(al_tail(params), sh1, iv1, allow_big, after_rest, aliases);
      }
    }
  }
}

/// Extend lexical shadow and known integer/non-int type maps from a defun's parameter list, following declared
/// `(type ...)` aliases so an `int` or `num` parameter spelled through an alias keeps its fail-closed kind.
[[nodiscard]] AlVal xao_split_param_info_al(auto params, auto shadow, auto iv, auto allow_big, auto aliases) {
  return xao_split_param_info_loop(params, shadow, iv, allow_big, false, aliases);
}

/// Extend lexical shadow and known integer/non-int type maps from a defun's parameter list (skipping `&rest`).
[[nodiscard]] AlVal xao_split_param_info(auto params, auto shadow, auto iv, auto allow_big) {
  return xao_split_param_info_loop(params, shadow, iv, allow_big, false, nullptr);
}

/// Return true if a form head introduces a top-level function definition (defun, defun-local, def, def-).
[[nodiscard]] AlVal xao_defun_head_p(auto sym) {
  return (al_eq(sym, al_sym("defun")) ||
    al_eq(sym, al_sym("defun-local")) ||
    al_eq(sym, al_sym("def")) ||
    al_eq(sym, al_sym("def-")));
}

/// Separate leading (requires ...), (ensures ...), and (decreases ...) clauses from a function body.
[[nodiscard]] std::tuple<AlVal, AlVal> xao_split_contracts_loop(auto rem, auto prefix) {
  if (al_is_pair(rem) &&
    al_is_pair(al_tail(rem)) &&
    al_is_pair(al_head(rem)) &&
    al_is_sym(al_head(al_head(rem)))) {
    const auto hn = al_string_downcase(al_str(al_head(al_head(rem))));
    if (al_equal(hn, "requires") || al_equal(hn, "ensures") || al_equal(hn, "decreases")) {
      return xao_split_contracts_loop(al_tail(rem), al_cons(al_head(rem), prefix));
    } else {
      return std::make_tuple(al_reverse(prefix), rem);
    }
  } else {
    return std::make_tuple(al_reverse(prefix), rem);
  }
}

/// Check whether a lowercased capability name after '!' is a valid Alien effect capability.
[[nodiscard]] AlVal xao_cap_name_valid_p(auto low) {
  return (al_equal(low, "io") ||
    al_equal(low, "fs-ro") ||
    al_equal(low, "fs-rw") ||
    al_equal(low, "fs") ||
    al_equal(low, "net") ||
    al_equal(low, "exec") ||
    al_equal(low, "actors") ||
    al_equal(low, "jit") ||
    al_equal(low, "try") ||
    al_equal(low, "dyn"));
}

/// Validate a single capability symbol such as !io, !fs-ro, or !dyn.
[[nodiscard]] bool xao_valid_cap_sym_p(auto sym) {
  return (al_truthy(xao_sym_bang_p(sym)) &&
    al_truthy([&]() -> AlVal {
      const auto raw = al_str(sym);
      const auto low = al_string_downcase(al_sub(raw, int64_t{1}, al_len(raw)));
      return xao_cap_name_valid_p(low);
    }()));
}

/// Validate a capability symbol or an in-scope effect variable !e declared in `epset`.
[[nodiscard]] bool xao_valid_cap_sym_with_p(auto sym, auto epset) {
  return (xao_valid_cap_sym_p(sym) ||
    (al_truthy(xao_eparam_sym_p(sym)) &&
      (!al_is_null(epset)) &&
      al_has(epset, al_string_downcase(al_str(sym)))));
}

/// Validate that every element in a parenthesized capability list is a valid builtin cap or in-scope effect variable.
[[nodiscard]] bool xao_valid_cap_list_with_p(auto xs, auto epset) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs) && xao_valid_cap_sym_with_p(al_head(xs), epset)) {
    return xao_valid_cap_list_with_p(al_tail(xs), epset);
  } else {
    return false;
  }
}

/// Validate that every element in a parenthesized capability list is a valid builtin capability symbol.
[[nodiscard]] bool xao_valid_cap_list_p(auto xs) {
  return al_truthy(xao_proper_list_all_p(xs, xao_valid_cap_sym_p));
}

/// Recognize a valid def-header capability spec (single cap/!e or non-empty list of caps/!e) under effect scope `epset`.
[[nodiscard]] bool xao_valid_cap_spec_with_p(auto c0, auto epset) {
  return (xao_valid_cap_sym_with_p(c0, epset) ||
    (al_is_pair(c0) && xao_valid_cap_list_with_p(c0, epset)));
}

/// Recognize a valid single capability symbol or list of capability symbols in a def header.
[[nodiscard]] AlVal xao_valid_cap_spec_p(auto c0) {
  return xao_valid_cap_spec_with_p(c0, nullptr);
}

/// Validate the 3rd-argument effect spec of (fn (A ...) R eff): (), !pure, !cap/!e, or (!c1 !e).
[[nodiscard]] bool xao_valid_fn_eff_spec_p(auto eff, auto epset) {
  if (al_is_null(eff)) {
    return true;
  } else if (al_is_sym(eff) && al_equal(al_string_downcase(al_str(eff)), "!pure")) {
    return true;
  } else if (xao_valid_cap_sym_with_p(eff, epset)) {
    return true;
  } else if (al_is_pair(eff) && xao_valid_cap_list_with_p(eff, epset)) {
    return true;
  } else {
    return false;
  }
}

/// Capability slot exactly as the compiler's xa-defun-split-cap reads it: any `!` symbol or a list headed by one
/// (invalid names are its error to report, never body expressions to optimize).
[[nodiscard]] bool xao_cap_slot_p(auto c0) {
  return (al_truthy(xao_sym_bang_p(c0)) ||
    (al_is_pair(c0) && al_truthy(xao_sym_bang_p(al_head(c0)))));
}

/// Return true if a parsed def header prefix includes a capability or effect-variable clause.
[[nodiscard]] bool xao_prefix_has_cap_p(auto prefix, auto epset) {
  const auto rem = [&]() -> AlVal {
    if (al_is_pair(prefix) &&
      al_is_sym(al_head(prefix)) &&
      al_equal(al_string_downcase(al_str(al_head(prefix))), "->") &&
      al_is_pair(al_tail(prefix))) {
      return al_tail(al_tail(prefix));
    } else {
      return prefix;
    }
  }();
  return (al_is_pair(rem) &&
    (xao_valid_cap_spec_with_p(al_head(rem), epset) || xao_cap_slot_p(al_head(rem))));
}

/// Split optional return type, capability spec, and contract clauses from a defun's executable body, mirroring the
/// compiler's xa-split-defun-sig + xa-split-defun-contracts.
[[nodiscard]] AlVal xao_split_def_parts(auto rest) {
  const auto has_ret = (al_is_pair(rest) &&
    al_is_sym(al_head(rest)) &&
    al_equal(al_string_downcase(al_str(al_head(rest))), "->") &&
    al_is_pair(al_tail(rest)) &&
    al_is_pair(al_tail(al_tail(rest))));
  const auto pre0 = al_if(al_truthy(has_ret), [&]() { return al_list(al_head(al_tail(rest)), al_head(rest)); }, [&]() { return nullptr; });
  const auto rem0 = al_if(al_truthy(has_ret), [&]() { return al_tail(al_tail(rest)); }, [&]() { return rest; });
  const auto has_cap = (al_is_pair(rem0) && al_is_pair(al_tail(rem0)) && xao_cap_slot_p(al_head(rem0)));
  const auto pre1 = al_if(al_truthy(has_cap), [&]() { return al_cons(al_head(rem0), pre0); }, [&]() { return pre0; });
  const auto rem1 = al_if(al_truthy(has_cap), [&]() { return al_tail(rem0); }, [&]() { return rem0; });
  return xao_split_contracts_loop(rem1, pre1);
}

/// Split optional return type, capability/effect spec, and contract clauses from a defun's body under `epset`.
[[nodiscard]] AlVal xao_split_def_parts_with(auto rest, [[maybe_unused]] auto _epset) {
  return xao_split_def_parts(rest);
}

/// Def-tail item some compiler pass may read as header syntax: `->`, a capability slot, or a contract form. The module
/// rewriter (xa-mod-rw-contracts-body) peels a leading contract even when no body form follows it.
[[nodiscard]] bool xao_hdr_like_p(auto x) {
  return ((al_is_sym(x) && al_equal(al_str(x), "->")) ||
    xao_cap_slot_p(x) ||
    (al_is_pair(x) &&
      al_is_sym(al_head(x)) &&
      al_truthy([&]() -> AlVal {
        const auto hn = al_string_downcase(al_str(al_head(x)));
        return (al_equal(hn, "requires") || al_equal(hn, "ensures") || al_equal(hn, "decreases"));
      }())));
}

/// Keep a rewritten def tail parsing as before: a first body form newly turned into header-like syntax gets the original
/// first form back, and if the compiler's header split still differs the whole original body is kept.
[[nodiscard]] AlVal xao_def_body_keep_header(auto prefix, auto body, auto obody) {
  const auto n0 = xao_proper_list_len(prefix);
  const auto ob1 = al_if((al_is_pair(obody) && xao_hdr_like_p(al_head(obody)) && (!xao_hdr_like_p(al_head(body)))), [&]() { return al_cons(al_head(body), al_tail(obody)); }, [&]() { return obody; });
  const auto [p1, _b1] = xao_split_def_parts(xao_append_fast(prefix, ob1));
  if (xao_proper_list_len(p1) == n0) {
    return ob1;
  } else {
    const auto ob2 = al_cons(al_head(body), al_tail(obody));
    const auto [p2, _b2] = xao_split_def_parts(xao_append_fast(prefix, ob2));
    if (xao_proper_list_len(p2) == n0) {
      return ob2;
    } else {
      return body;
    }
  }
}

/// Validate a type annotation appearing in a lambda param or bind/mv-let binder under effect scope `epset`, rejecting ! unique types.
[[nodiscard]] bool xao_binder_type_ok_with_p(auto ty, auto epset) {
  return al_truthy(xao_type_expr_loop_eff(al_list(al_cons(ty, true)), nullptr, epset, true));
}

/// Validate a type annotation appearing in a lambda param or bind/mv-let binder without effect params, rejecting ! unique types.
[[nodiscard]] bool xao_binder_type_ok_p(auto ty) {
  return xao_binder_type_ok_with_p(ty, nullptr);
}

/// Validate one bare or typed (sym T) binder for lambda or bind/mv-let under effect scope `epset` (rejecting ! unique types and `&rest`).
[[nodiscard]] bool xao_valid_typed_binder_with_p(auto b, auto epset) {
  if (al_is_null(b) || (al_is_sym(b) && (!xao_rest_kw_p(b)))) {
    return true;
  } else if (al_is_pair(b) &&
    al_truthy(xao_list_len_eq(b, int64_t{2})) &&
    (al_is_null(al_head(b)) || (al_is_sym(al_head(b)) && (!xao_rest_kw_p(al_head(b)))))) {
    return xao_binder_type_ok_with_p(al_head(al_tail(b)), epset);
  } else {
    return false;
  }
}

/// Validate one bare or typed (sym T) binder for lambda or bind/mv-let without effect params (rejecting ! unique types).
[[nodiscard]] bool xao_valid_typed_binder_p(auto b) {
  return xao_valid_typed_binder_with_p(b, nullptr);
}

/// Validate a proper list of mixed bare and typed (sym T) binders under effect scope `epset`.
[[nodiscard]] bool xao_valid_typed_binders_with_p(auto bs, auto epset) {
  if (al_is_null(bs)) {
    return true;
  } else if (al_is_pair(bs) && xao_valid_typed_binder_with_p(al_head(bs), epset)) {
    return xao_valid_typed_binders_with_p(al_tail(bs), epset);
  } else {
    return false;
  }
}

/// Validate a proper list of mixed bare and typed (sym T) binders for lambda or bind/mv-let without effect params.
[[nodiscard]] bool xao_valid_typed_binders_p(auto bs) {
  return xao_valid_typed_binders_with_p(bs, nullptr);
}

/// Validate a trailing `&rest` parameter spec (`xs`, `(xs (list T))`, `(xs list)`, aliased list types, or refined in def), rejecting `t`, `&rest`, non-list, or `!unique` types.
[[nodiscard]] bool xao_valid_rest_param_with_p(auto p, bool allow_ref, auto tpset, auto epset) {
  if (al_truthy(xao_non_nil_sym_p(p)) && (!(al_eq(p, true))) && (!xao_rest_kw_p(p))) {
    return true;
  } else if (al_is_pair(p) &&
    al_truthy(xao_proper_list_p(p)) &&
    al_truthy(xao_non_nil_sym_p(al_head(p))) &&
    (!(al_eq(al_head(p), true))) &&
    (!xao_rest_kw_p(al_head(p)))) {
    const auto n = xao_proper_list_len(p);
    return (((n == int64_t{2}) || (allow_ref && (n == int64_t{3}))) &&
      xao_expand_alias_for_list_p(al_head(al_tail(p)), xao_tctx_aliases(epset)) &&
      al_truthy(xao_type_expr_loop_eff(al_list(al_cons(al_head(al_tail(p)), true)), tpset, epset, true)));
  } else {
    return false;
  }
}

/// Validate one fixed def/defun parameter spec (bare, typed `(sym T)`, or refined `(sym T pred)`) under type/effect scopes.
[[nodiscard]] bool xao_valid_def_param_with_p(auto p, auto tpset, auto epset) {
  if (al_is_null(p) || (al_is_sym(p) && (!xao_rest_kw_p(p)))) {
    return true;
  } else if (al_is_pair(p) &&
    al_truthy(xao_proper_list_p(p)) &&
    (al_is_null(al_head(p)) || (al_is_sym(al_head(p)) && (!xao_rest_kw_p(al_head(p)))))) {
    const auto n = xao_proper_list_len(p);
    return (((n == int64_t{2}) || (n == int64_t{3})) &&
      (!(xao_inline_refine_type_p(al_head(al_tail(p)), tpset, epset))) &&
      al_truthy(xao_type_expr_p_with_eff(al_head(al_tail(p)), tpset, epset, true)));
  } else {
    return false;
  }
}

/// Check whether a parameter name duplicates a prior non-`_` parameter (case-insensitively) and extend `seen`.
[[nodiscard]] std::pair<bool, XaoStrSet> xao_param_seen_add(auto p, XaoStrSet seen) {
  const auto ps = xao_param_sym(p);
  if (al_is_null(ps)) {
    return std::pair<bool, XaoStrSet>{nullptr, seen};
  } else {
    const auto low = al_string_downcase(al_str(ps));
    if (al_equal(low, "_")) {
      return std::pair<bool, XaoStrSet>{true, seen};
    } else if (al_has(seen, low)) {
      return std::pair<bool, XaoStrSet>{nullptr, seen};
    } else {
      return std::pair<bool, XaoStrSet>{true, al_put(seen, low, true)};
    }
  }
}

/// Tail-recursive parser for fixed parameters plus an optional trailing `&rest <param>` entry, rejecting duplicate parameter names.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xao_parse_params_loop(auto rem, bool allow_ref, bool allow_uniq, auto tpset, auto epset, XaoStrSet seen, auto acc) {
  if (al_is_null(rem)) {
    return std::make_tuple(true, al_reverse(acc), nullptr);
  } else if (!al_is_pair(rem)) {
    return std::make_tuple(nullptr, nullptr, nullptr);
  } else {
    const auto p = al_head(rem);
    if (xao_rest_kw_p(p)) {
      if (al_is_pair(al_tail(rem)) &&
        al_is_null(al_tail(al_tail(rem))) &&
        xao_valid_rest_param_with_p(al_head(al_tail(rem)), allow_ref, tpset, epset) &&
        al_truthy(al_head(xao_param_seen_add(al_head(al_tail(rem)), seen)))) {
        return std::make_tuple(true, al_reverse(acc), al_head(al_tail(rem)));
      } else {
        return std::make_tuple(nullptr, nullptr, nullptr);
      }
    } else {
      const auto ok = (allow_uniq ? xao_valid_def_param_with_p(p, tpset, epset) : xao_valid_typed_binder_with_p(p, epset));
      if (al_is_null(ok)) {
        return std::make_tuple(nullptr, nullptr, nullptr);
      } else {
        const auto sr = xao_param_seen_add(p, seen);
        if (al_is_null(al_head(sr))) {
          return std::make_tuple(nullptr, nullptr, nullptr);
        } else {
          return xao_parse_params_loop(
            al_tail(rem),
            allow_ref,
            allow_uniq,
            tpset,
            epset,
            al_tail(sr),
            al_cons(p, acc)
          );
        }
      }
    }
  }
}

/// Parse and validate a function or lambda parameter list into `(values ok-p fixed-params rest-param)`, accepting trailing `&rest (xs (list T))`.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xao_parse_params_with(auto params, bool allow_ref, bool allow_uniq, auto tpset, auto epset) {
  if (!al_truthy(xao_proper_list_p(params))) {
    return std::make_tuple(nullptr, nullptr, nullptr);
  } else {
    return xao_parse_params_loop(params, allow_ref, allow_uniq, tpset, epset, AlMap{}, nullptr);
  }
}

/// Parse and validate a parameter list with def-style options (refinements and top-level `!unique` allowed, trailing `&rest (xs (list T))` supported).
[[nodiscard]] AlVal xao_parse_params(auto params) {
  return xao_parse_params_with(params, true, true, nullptr, nullptr);
}

/// Validate a lambda parameter list under effect scope `epset`, accepting typed binders and optional trailing `&rest (xs (list T))`.
[[nodiscard]] bool xao_valid_lambda_params_with_p(auto params, auto epset) {
  const auto [ok, _fps, _rp] = xao_parse_params_with(params, false, false, nullptr, epset);
  return al_truthy(ok);
}

/// Split a lambda form into (values valid-p params ret-prefix body) under effect scope `epset`, validating typed/rest params and optional -> RetType.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xao_split_lambda_parts_with(auto expr, auto epset) {
  if (!(al_is_pair(expr) &&
    al_truthy(xao_proper_list_p(expr)) &&
    (xao_proper_list_len(expr) >= int64_t{3}) &&
    al_truthy(xao_proper_list_p(al_head(al_tail(expr)))) &&
    xao_valid_lambda_params_with_p(al_head(al_tail(expr)), epset))) {
    return std::make_tuple(nullptr, nullptr, nullptr, nullptr);
  } else {
    const auto params = al_head(al_tail(expr));
    const auto rest = al_tail(al_tail(expr));
    if (al_is_pair(rest) &&
      al_is_sym(al_head(rest)) &&
      al_equal(al_string_downcase(al_str(al_head(rest))), "->")) {
      if (al_is_pair(al_tail(rest)) &&
        al_is_pair(al_tail(al_tail(rest))) &&
        xao_binder_type_ok_with_p(al_head(al_tail(rest)), epset)) {
        return std::make_tuple(true, params, al_list(al_head(rest), al_head(al_tail(rest))), al_tail(al_tail(rest)));
      } else {
        return std::make_tuple(nullptr, nullptr, nullptr, nullptr);
      }
    } else {
      return std::make_tuple(true, params, nullptr, rest);
    }
  }
}

/// Split a lambda form into (values valid-p params ret-prefix body) without enclosing effect params.
[[nodiscard]] AlVal xao_split_lambda_parts(auto expr) {
  return xao_split_lambda_parts_with(expr, nullptr);
}

/// Return true if a lambda form has valid (non-unique) typed/bare params and optional -> RetType under `epset`.
[[nodiscard]] bool xao_valid_lambda_form_with_p(auto expr, auto epset) {
  const auto [ok, _ps, _rp, _body] = xao_split_lambda_parts_with(expr, epset);
  return al_truthy(ok);
}

/// Return true if a lambda form has valid (non-unique) typed/bare params and a valid optional -> RetType before a non-empty body.
[[nodiscard]] bool xao_valid_lambda_form_p(auto expr) {
  return xao_valid_lambda_form_with_p(expr, nullptr);
}

/// Push let/par-let binding RHS expressions with their enclosing shadow map onto the purity worklist.
[[nodiscard]] AlVal xao_push_bind_vals_sh(auto binds, auto sh, auto stk) {
  if (al_is_null(binds)) {
    return stk;
  } else {
    const auto b = al_head(binds);
    if (al_is_pair(b) && al_is_pair(al_tail(b))) {
      return xao_push_bind_vals_sh(
        al_tail(binds),
        sh,
        al_cons(al_cons(al_head(al_tail(b)), sh), stk)
      );
    } else {
      return xao_push_bind_vals_sh(al_tail(binds), sh, stk);
    }
  }
}

/// Add all variable names bound by a let/par-let binding list to the shadow map.
[[nodiscard]] AlVal xao_extend_bind_shadow(auto binds, auto sh) {
  if (al_is_null(binds)) {
    return sh;
  } else {
    const auto vs = xao_bind_var_sym(al_head(binds));
    if (al_is_null(vs)) {
      return xao_extend_bind_shadow(al_tail(binds), sh);
    } else {
      return xao_extend_bind_shadow(al_tail(binds), al_put(sh, vs, true));
    }
  }
}

/// Push let* binding RHSes and body onto the purity worklist while incrementally updating shadowing.
[[nodiscard]] AlVal xao_push_letstar_sh(auto binds, auto sh, auto body, auto stk) {
  if (al_is_null(binds)) {
    return xao_push_exprs_sh(body, sh, stk);
  } else {
    const auto b = al_head(binds);
    const auto vs = xao_bind_var_sym(b);
    const auto stk1 = al_if((al_is_pair(b) && al_is_pair(al_tail(b))), [&]() { return al_cons(al_cons(al_head(al_tail(b)), sh), stk); }, [&]() { return stk; });
    const auto sh1 = al_if(al_is_null(vs), [&]() { return sh; }, [&]() { return al_put(sh, vs, true); });
    return xao_push_letstar_sh(al_tail(binds), sh1, body, stk1);
  }
}

/// Push a list of expressions paired with a shared shadow map onto the purity worklist.
template <typename A, typename B>
[[nodiscard]] std::vector<std::pair<A, B>> xao_push_exprs_sh(std::vector<A> exprs, B sh, std::vector<std::pair<A, B>> stk) {
  if (al_list_empty(exprs)) {
    return stk;
  } else {
    return xao_push_exprs_sh(al_tail(exprs), sh, al_cons(al_cons(al_head(exprs), sh), stk));
  }
}

/// Push all subexpressions of cond clauses onto the purity worklist.
[[nodiscard]] AlVal xao_push_cond_clauses_sh(auto clauses, auto sh, auto stk) {
  if (al_is_null(clauses)) {
    return stk;
  } else {
    const auto cl = al_head(clauses);
    if (al_is_pair(cl) && al_truthy(xao_proper_list_p(cl))) {
      return xao_push_cond_clauses_sh(al_tail(clauses), sh, xao_push_exprs_sh(cl, sh, stk));
    } else {
      return xao_push_cond_clauses_sh(al_tail(clauses), sh, stk);
    }
  }
}

/// Push case branch body expressions (skipping literal match keys) onto the purity worklist.
[[nodiscard]] AlVal xao_push_case_clauses_sh(auto clauses, auto sh, auto stk) {
  if (al_is_null(clauses)) {
    return stk;
  } else {
    const auto cl = al_head(clauses);
    if (al_is_pair(cl) && al_truthy(xao_proper_list_p(cl)) && al_is_pair(al_tail(cl))) {
      return xao_push_case_clauses_sh(al_tail(clauses), sh, xao_push_exprs_sh(al_tail(cl), sh, stk));
    } else {
      return xao_push_case_clauses_sh(al_tail(clauses), sh, stk);
    }
  }
}

/// Return true if an expression is a non-zero integer literal (making / and mod safe from division by zero).
[[nodiscard]] AlVal xao_nonzero_int_lit_p(auto x) {
  return (al_is_int(x) && (!al_is_f64(x)) && (!(x == int64_t{0})));
}

/// Validate one let/let*/par-let binding pair `(var rhs)` or `((var T) rhs)` under type/effect scopes (allowing top-level `!unique`, rejecting `&rest` and invalid types).
[[nodiscard]] bool xao_valid_let_bind_with_p(auto b, auto tpset, auto epset) {
  if (!(al_is_pair(b) && al_truthy(xao_list_len_eq(b, int64_t{2})))) {
    return false;
  } else {
    const auto lhs = al_head(b);
    if (al_is_null(lhs) || (al_is_sym(lhs) && (!xao_rest_kw_p(lhs)))) {
      return true;
    } else if (al_is_pair(lhs) &&
      al_truthy(xao_list_len_eq(lhs, int64_t{2})) &&
      (al_is_null(al_head(lhs)) || (al_is_sym(al_head(lhs)) && (!xao_rest_kw_p(al_head(lhs)))))) {
      return al_truthy(xao_type_expr_p_with_eff(al_head(al_tail(lhs)), tpset, epset, true));
    } else {
      return false;
    }
  }
}

/// Verify that a let/let*/par-let binding list has valid binder shapes and valid type annotations under `tpset`/`epset`.
[[nodiscard]] bool xao_valid_let_binds_with_p(auto binds, auto tpset, auto epset) {
  if (al_is_null(binds)) {
    return true;
  } else if (!al_is_pair(binds)) {
    return false;
  } else if (xao_valid_let_bind_with_p(al_head(binds), tpset, epset)) {
    return xao_valid_let_binds_with_p(al_tail(binds), tpset, epset);
  } else {
    return false;
  }
}

/// Verify that a let/let* binding list consists solely of well-formed 2-element (var rhs) or ((var T) rhs) entries.
[[nodiscard]] bool xao_valid_let_binds_p(auto binds) {
  return xao_valid_let_binds_with_p(binds, nullptr, nullptr);
}

/// Verify that every cond clause is a non-empty proper list.
[[nodiscard]] AlVal xao_valid_cond_clauses_p(auto clauses) {
  if (al_is_null(clauses)) {
    return true;
  } else if (!al_is_pair(clauses)) {
    return nullptr;
  } else {
    const auto cl = al_head(clauses);
    if (al_is_pair(cl) && al_truthy(xao_proper_list_p(cl))) {
      return xao_valid_cond_clauses_p(al_tail(clauses));
    } else {
      return nullptr;
    }
  }
}

/// Verify that every case clause is a proper list with at least a key and body expression.
[[nodiscard]] AlVal xao_valid_case_clauses_p(auto clauses) {
  if (al_is_null(clauses)) {
    return true;
  } else if (!al_is_pair(clauses)) {
    return nullptr;
  } else {
    const auto cl = al_head(clauses);
    if (al_is_pair(cl) && al_truthy(xao_proper_list_p(cl)) && al_is_pair(al_tail(cl))) {
      return xao_valid_case_clauses_p(al_tail(clauses));
    } else {
      return nullptr;
    }
  }
}

/// Split a match/recv-match clause into pattern, optional :when guard, and body expressions.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> xao_split_match_clause(auto cl) {
  const auto pat = al_head(cl);
  const auto crest = al_tail(cl);
  if (al_is_pair(crest) &&
    al_is_sym(al_head(crest)) &&
    al_equal(al_string_downcase(al_str(al_head(crest))), ":when") &&
    al_is_pair(al_tail(crest)) &&
    al_is_pair(al_tail(al_tail(crest)))) {
    return std::make_tuple(pat, true, al_head(al_tail(crest)), al_tail(al_tail(crest)), al_head(crest));
  } else {
    return std::make_tuple(pat, nullptr, nullptr, crest, nullptr);
  }
}

/// Verify that every match clause is well-formed, including any :when guard and body.
[[nodiscard]] AlVal xao_valid_match_clauses_p(auto clauses) {
  if (al_is_null(clauses)) {
    return true;
  } else if (!al_is_pair(clauses)) {
    return nullptr;
  } else {
    const auto cl = al_head(clauses);
    if (al_is_pair(cl) && al_truthy(xao_proper_list_p(cl)) && al_is_pair(al_tail(cl))) {
      const auto crest = al_tail(cl);
      if (al_is_pair(crest) &&
        al_is_sym(al_head(crest)) &&
        al_equal(al_string_downcase(al_str(al_head(crest))), ":when")) {
        if (al_is_pair(al_tail(crest)) && al_is_pair(al_tail(al_tail(crest)))) {
          return xao_valid_match_clauses_p(al_tail(clauses));
        } else {
          return nullptr;
        }
      } else {
        return xao_valid_match_clauses_p(al_tail(clauses));
      }
    } else {
      return nullptr;
    }
  }
}

/// Push match defaults (in outer scope), guards, and bodies onto the purity worklist with pattern-bound variables shadowed.
[[nodiscard]] AlVal xao_push_match_clauses_sh(auto clauses, auto sh, auto stk) {
  if (al_is_null(clauses)) {
    return stk;
  } else {
    const auto cl = al_head(clauses);
    const auto [pat, has_g, guard, body, _wkw] = xao_split_match_clause(cl);
    const auto pvars = xao_collect_match_pat_vars(pat, nullptr);
    const auto csh = xao_shadow_add_syms(pvars, al_narrow<XaoShadowSet>(sh));
    const auto stk0 = xao_t18_push_pat_dflts_sh(pat, sh, stk);
    const auto stk1 = xao_push_exprs_sh(body, csh, stk0);
    const auto stk2 = al_if(al_truthy(has_g), [&]() { return al_cons(al_cons(guard, csh), stk1); }, [&]() { return stk1; });
    return xao_push_match_clauses_sh(al_tail(clauses), sh, stk2);
  }
}

/// Iterative shadow-, impurity-, and type-context-aware classifier certifying expressions are non-effectful (totality is checked separately by xao-total-expr-ctx-p).
[[nodiscard]] AlVal xao_pure_expr_loop_ctx(auto stk, auto impure_fns, auto tctx) {
  if (al_is_null(stk)) {
    return true;
  } else {
    const auto item = al_head(stk);
    const auto expr = al_head(item);
    const auto sh = al_tail(item);
    const auto rem = al_tail(stk);
    if (!al_is_pair(expr)) {
      return xao_pure_expr_loop_ctx(rem, impure_fns, tctx);
    } else {
      const auto hd = al_head(expr);
      if (!al_is_sym(hd)) {
        return nullptr;
      } else if (al_eq(hd, al_sym("quote"))) {
        return xao_pure_expr_loop_ctx(rem, impure_fns, tctx);
      } else if (al_eq(hd, al_sym("lambda"))) {
        if (xao_valid_lambda_form_with_p(expr, tctx)) {
          return xao_pure_expr_loop_ctx(rem, impure_fns, tctx);
        } else {
          return nullptr;
        }
      } else if (al_eq(hd, al_sym("recv-match")) ||
        al_eq(hd, al_sym("module")) ||
        al_eq(hd, al_sym("import")) ||
        al_eq(hd, al_sym("future")) ||
        al_eq(hd, al_sym("->>"))) {
        return nullptr;
      } else if ((al_eq(hd, al_sym("let")) || al_eq(hd, al_sym("par-let"))) && al_is_pair(al_tail(expr))) {
        const auto binds = al_head(al_tail(expr));
        const auto body = al_tail(al_tail(expr));
        if (al_truthy(xao_proper_list_p(binds)) &&
          al_truthy(xao_proper_list_p(body)) &&
          xao_valid_let_binds_with_p(binds, nullptr, tctx)) {
          const auto bsh = xao_extend_bind_shadow(binds, sh);
          const auto stk1 = xao_push_exprs_sh(body, bsh, rem);
          const auto stk2 = xao_push_bind_vals_sh(binds, sh, stk1);
          return xao_pure_expr_loop_ctx(stk2, impure_fns, tctx);
        } else {
          return nullptr;
        }
      } else if (al_eq(hd, al_sym("let*")) && al_is_pair(al_tail(expr))) {
        const auto binds = al_head(al_tail(expr));
        const auto body = al_tail(al_tail(expr));
        if (al_truthy(xao_proper_list_p(binds)) &&
          al_truthy(xao_proper_list_p(body)) &&
          xao_valid_let_binds_with_p(binds, nullptr, tctx)) {
          return xao_pure_expr_loop_ctx(xao_push_letstar_sh(binds, sh, body, rem), impure_fns, tctx);
        } else {
          return nullptr;
        }
      } else if ((al_eq(hd, al_sym("mv-let")) || al_eq(hd, al_sym("bind"))) &&
        al_is_pair(al_tail(expr)) &&
        al_is_pair(al_tail(al_tail(expr)))) {
        const auto vars = al_head(al_tail(expr));
        const auto rhs = al_nth(int64_t{2}, expr);
        const auto body = al_tail(al_tail(al_tail(expr)));
        if (al_truthy(xao_proper_list_p(vars)) &&
          al_truthy(xao_proper_list_p(body)) &&
          al_is_pair(body) &&
          xao_valid_typed_binders_with_p(vars, tctx)) {
          const auto bsh = xao_shadow_add_params(vars, sh);
          const auto stk1 = xao_push_exprs_sh(body, bsh, rem);
          return xao_pure_expr_loop_ctx(al_cons(al_cons(rhs, sh), stk1), impure_fns, tctx);
        } else {
          return nullptr;
        }
      } else if (al_eq(hd, al_sym("cond"))) {
        if (al_truthy(xao_proper_list_p(al_tail(expr))) &&
          al_truthy(xao_valid_cond_clauses_p(al_tail(expr)))) {
          return xao_pure_expr_loop_ctx(
            xao_push_cond_clauses_sh(al_tail(expr), sh, rem),
            impure_fns,
            tctx
          );
        } else {
          return nullptr;
        }
      } else if (al_eq(hd, al_sym("case")) && al_is_pair(al_tail(expr))) {
        if (al_truthy(xao_proper_list_p(al_tail(al_tail(expr)))) &&
          al_truthy(xao_valid_case_clauses_p(al_tail(al_tail(expr))))) {
          const auto scrut = al_head(al_tail(expr));
          const auto stk1 = xao_push_case_clauses_sh(al_tail(al_tail(expr)), sh, rem);
          return xao_pure_expr_loop_ctx(al_cons(al_cons(scrut, sh), stk1), impure_fns, tctx);
        } else {
          return nullptr;
        }
      } else if (al_eq(hd, al_sym("match")) && al_is_pair(al_tail(expr))) {
        if (al_truthy(xao_proper_list_p(al_tail(al_tail(expr)))) &&
          al_truthy(xao_valid_match_clauses_p(al_tail(al_tail(expr))))) {
          const auto scrut = al_head(al_tail(expr));
          const auto stk1 = xao_push_match_clauses_sh(al_tail(al_tail(expr)), sh, rem);
          return xao_pure_expr_loop_ctx(al_cons(al_cons(scrut, sh), stk1), impure_fns, tctx);
        } else {
          return nullptr;
        }
      } else if (al_eq(hd, al_sym("if-some")) || al_eq(hd, al_sym("when-some"))) {
        const auto r = xao_t18_push_some_sh(expr, sh, rem, tctx);
        if (al_is_null(r)) {
          return nullptr;
        } else {
          return xao_pure_expr_loop_ctx(al_tail(r), impure_fns, tctx);
        }
      } else if (al_eq(hd, al_sym("if-match")) || al_eq(hd, al_sym("when-match"))) {
        const auto r = xao_t18_push_ifmatch_sh(expr, sh, rem);
        if (al_is_null(r)) {
          return nullptr;
        } else {
          return xao_pure_expr_loop_ctx(al_tail(r), impure_fns, tctx);
        }
      } else if (al_eq(hd, al_sym("if")) ||
        al_eq(hd, al_sym("and")) ||
        al_eq(hd, al_sym("or")) ||
        al_eq(hd, al_sym("progn")) ||
        al_eq(hd, al_sym("with-arena"))) {
        if (al_truthy(xao_proper_list_p(al_tail(expr)))) {
          return xao_pure_expr_loop_ctx(xao_push_exprs_sh(al_tail(expr), sh, rem), impure_fns, tctx);
        } else {
          return nullptr;
        }
      } else if (al_has(sh, hd) || ((!al_is_null(impure_fns)) && al_has(impure_fns, hd))) {
        return nullptr;
      } else if ((al_eq(hd, al_sym("/")) || al_eq(hd, al_sym("mod"))) &&
        al_truthy(xao_list_len_eq(al_tail(expr), int64_t{2})) &&
        al_truthy(xao_nonzero_int_lit_p(al_nth(int64_t{2}, expr)))) {
        return xao_pure_expr_loop_ctx(xao_push_exprs_sh(al_tail(expr), sh, rem), impure_fns, tctx);
      } else if (al_truthy(xao_pure_op_p(hd))) {
        if (al_truthy(xao_proper_list_p(al_tail(expr)))) {
          return xao_pure_expr_loop_ctx(xao_push_exprs_sh(al_tail(expr), sh, rem), impure_fns, tctx);
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }
  }
}

/// Iterative shadow- and impurity-aware classifier certifying expressions are non-effectful without extra effect/alias context.
[[nodiscard]] AlVal xao_pure_expr_loop(auto stk, auto impure_fns) {
  return xao_pure_expr_loop_ctx(stk, impure_fns, nullptr);
}

/// Check expression purity under a given lexical shadow map, impure-function set, and effect/alias context `tctx`.
[[nodiscard]] AlVal xao_pure_expr_sh_ctx_p(auto expr, auto sh, auto impure_fns, auto tctx) {
  return xao_pure_expr_loop_ctx(al_list(al_cons(expr, sh)), impure_fns, tctx);
}

/// Check expression purity under a given lexical shadow map and interprocedural impure-function set.
[[nodiscard]] AlVal xao_pure_expr_sh_p(auto expr, auto sh, auto impure_fns) {
  return xao_pure_expr_loop_ctx(al_list(al_cons(expr, sh)), impure_fns, nullptr);
}

/// Check expression purity with an empty shadow map and a given interprocedural impure-function set.
[[nodiscard]] AlVal xao_pure_expr_with_p(auto expr, auto impure_fns) {
  return xao_pure_expr_loop_ctx(al_list(al_cons(expr, AlMap{})), impure_fns, nullptr);
}

/// Check expression purity using only built-in pure operators and empty shadowing.
[[nodiscard]] AlVal xao_pure_expr_p(auto expr) {
  return xao_pure_expr_loop_ctx(al_list(al_cons(expr, AlMap{})), nullptr, nullptr);
}

/// Return the module qualifier prefix up to and including the last `'/'` of a type key, or `""` when unqualified.
// local
[[nodiscard]] std::string xao_key_mod_prefix(std::string k) {
  const auto idx = xao_last_slash(k, al_fx_sub(al_len(k), int64_t{1}));
  if (idx < int64_t{0}) {
    return "";
  } else {
    return al_sub(k, int64_t{0}, al_fx_add(idx, int64_t{1}));
  }
}

/// Map struct or ADT variant field specs to their declared type expressions, using `'any` for untyped fields.
// local
[[nodiscard]] std::vector<AlVal> xao_extract_field_types(std::vector<AlVal> fields, auto acc) {
  if (al_list_empty(fields)) {
    return al_reverse(acc);
  } else {
    const auto sp = al_head(fields);
    return xao_extract_field_types(
      al_tail(fields),
      al_cons(al_if((al_is_pair(sp) && al_truthy(xao_list_len_eq(sp, int64_t{2})) && al_is_sym(al_head(sp))), [&]() { return al_head(al_tail(sp)); }, [&]() { return al_sym("any"); }), acc)
    );
  }
}

/// Insert one constructor record into the constructor index, marking conflicting duplicate keys `'ambiguous` so callers fail closed.
// local
[[nodiscard]] AlVal xao_ctors_put(auto ctors, std::string key, auto info) {
  if (!(al_has(ctors, key))) {
    return al_put(ctors, key, info);
  } else {
    const auto prev = al_get(ctors, key);
    if ((!(al_eq(prev, al_sym("ambiguous")))) && al_equal(prev, info)) {
      return ctors;
    } else {
      return al_put(ctors, key, al_sym("ambiguous"));
    }
  }
}

/// Index every variant of a `(data ...)` declaration under `pfx` as `#(tname tparams field-types def-al nil)`.
// local
[[nodiscard]] AlVal xao_ctors_add_variants(std::vector<AlVal> vs, std::string pfx, std::string tname, auto tparams, auto def_al, auto ctors) {
  if (al_list_empty(vs)) {
    return ctors;
  } else {
    const auto v = al_head(vs);
    if (al_truthy(xao_non_nil_sym_p(v))) {
      const auto k = al_cat(pfx, al_string_downcase(al_str(v)));
      return xao_ctors_add_variants(
        al_tail(vs),
        pfx,
        tname,
        tparams,
        def_al,
        xao_ctors_put(ctors, k, std::vector<AlVal>{tname, tparams, nullptr, def_al, nullptr})
      );
    } else if (al_is_pair(v) &&
      al_truthy(xao_proper_list_p(v)) &&
      al_truthy(xao_non_nil_sym_p(al_head(v)))) {
      const auto k = al_cat(pfx, al_string_downcase(al_str(al_head(v))));
      const auto ftys = xao_extract_field_types(al_tail(v), nullptr);
      return xao_ctors_add_variants(
        al_tail(vs),
        pfx,
        tname,
        tparams,
        def_al,
        xao_ctors_put(ctors, k, std::vector<AlVal>{tname, tparams, ftys, def_al, nullptr})
      );
    } else {
      return xao_ctors_add_variants(al_tail(vs), pfx, tname, tparams, def_al, ctors);
    }
  }
}

/// Index one `'nominal` struct or ADT entry from `aliases` into the match constructor table.
// local
[[nodiscard]] AlVal xao_ctors_add_entry(std::string k, auto ent, auto aliases, auto ctors) {
  if (!(al_is_vec(ent) && (al_len(ent) >= int64_t{4}) && al_eq(al_at_c<0>(ent), al_sym("nominal")))) {
    return ctors;
  } else {
    const auto tparams = al_at_c<1>(ent);
    const auto raw = al_at_c<2>(ent);
    const auto kind = al_at_c<3>(ent);
    const auto def_al = al_if(((al_len(ent) > int64_t{4}) && (!al_is_null(al_at_c<4>(ent)))), [&]() { return al_at_c<4>(ent); }, [&]() { return aliases; });
    if (al_eq(kind, al_sym("newtype"))) {
      return ctors;
    } else if (al_eq(kind, al_sym("struct"))) {
      const auto psets = xao_split_param_sets_loop(tparams, AlMap{}, AlMap{});
      const auto fields = xao_extract_struct_fields_with_aliases(raw, al_head(psets), def_al);
      const auto ftys = xao_extract_field_types(fields, nullptr);
      return xao_ctors_put(ctors, k, std::vector<AlVal>{k, tparams, ftys, def_al, true});
    } else {
      return xao_ctors_add_variants(raw, xao_key_mod_prefix(k), k, tparams, def_al, ctors);
    }
  }
}

/// Fold over `aliases` keys to populate the ADT variant and struct constructor index for match-binder typing.
// local
[[nodiscard]] AlVal xao_build_ctors_loop(std::vector<AlVal> ks, auto aliases, auto ctors) {
  if (al_list_empty(ks)) {
    return ctors;
  } else {
    const auto k = al_head(ks);
    return xao_build_ctors_loop(
      al_tail(ks),
      aliases,
      al_if(al_is_str(k), [&]() { return xao_ctors_add_entry(k, al_get(aliases, k), aliases, ctors); }, [&]() { return ctors; })
    );
  }
}

/// Build the constructor index mapping lowercased variant/struct names (plain and module-qualified) to field-type records.
[[nodiscard]] AlVal xao_build_ctors_from_aliases(auto aliases) {
  if (al_is_null(aliases)) {
    return AlMap{};
  } else {
    return xao_build_ctors_loop(al_map_keys(aliases), aliases, AlMap{});
  }
}

/// Recognize the `#(tdecls aliases mod-tdecls taints [ctors])` type-declaration bundle.
// local
[[nodiscard]] bool xao_tdecls_bundle_p(auto env) {
  return (al_is_vec(env) && (al_len(env) >= int64_t{4}) && al_eq(al_at_c<0>(env), al_sym("tdecls")));
}

/// Unwrap the active type-declaration map from either a bare map or a type-declaration bundle.
// local
[[nodiscard]] AlVal xao_env_al(auto env) {
  if (xao_tdecls_bundle_p(env)) {
    return al_at_c<1>(env);
  } else {
    return env;
  }
}

/// Unwrap the module type-declaration table from a type-declaration bundle, or nil.
// local
[[nodiscard]] AlVal xao_env_mt(auto env) {
  if (xao_tdecls_bundle_p(env)) {
    return al_at_c<2>(env);
  } else {
    return nullptr;
  }
}

/// Unwrap the declared `int`/`num` taint map (callee return types and struct/ADT field types) from a
/// type-declaration bundle, or an empty map when the environment carries none.
// local
[[nodiscard]] AlVal xao_env_taints(auto env) {
  if (xao_tdecls_bundle_p(env)) {
    return al_at_c<3>(env);
  } else {
    return AlMap{};
  }
}

/// Unwrap the precomputed ADT/struct constructor index from a type-declaration bundle, or nil if absent.
// local
[[nodiscard]] AlVal xao_env_ctors(auto env) {
  if (xao_tdecls_bundle_p(env) && (al_len(env) >= int64_t{5})) {
    return al_at_c<4>(env);
  } else {
    return nullptr;
  }
}

/// Pack a type-declaration map, module type-declaration table, declared-taint map and constructor index into one opaque bundle.
// local
[[nodiscard]] AlVal xao_pack_tdecls(auto al, auto mt, auto taints) {
  return std::vector<AlVal>{al_sym("tdecls"), al, mt, taints, xao_build_ctors_from_aliases(al)};
}

/// Inter-procedural impurity fixpoint across top-level def/defun forms with `(type ...)` alias scope `aliases`.
[[nodiscard]] std::pair<bool, XaoSymSet> xao_scan_defuns_impure_pass_mod_a(std::vector<AlVal> forms, auto mod_pfx, XaoSymSet imp, bool chg, auto aliases) {
  if (al_list_empty(forms)) {
    return std::pair<bool, XaoSymSet>{chg, imp};
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_eq(al_head(f), al_sym("module")) &&
      (xao_proper_list_len(f) >= int64_t{2}) &&
      al_is_sym(al_head(al_tail(f)))) {
      const auto mpfx = al_string_downcase(al_str(al_head(al_tail(f))));
      const auto mar = xao_collect_and_validate_aliases_with(
        al_tail(al_tail(f)),
        xao_env_al(aliases),
        xao_env_mt(aliases)
      );
      const auto mal = al_if(al_truthy(al_at_c<0>(mar)), [&]() { return xao_pack_tdecls(al_at_c<1>(mar), al_at_c<2>(mar), xao_env_taints(aliases)); }, [&]() { return aliases; });
      const auto sub = xao_scan_defuns_impure_pass_mod_a(al_tail(al_tail(f)), mpfx, imp, chg, mal);
      return xao_scan_defuns_impure_pass_mod_a(
        al_tail(forms),
        mod_pfx,
        al_tail(sub),
        (chg || al_truthy(al_head(sub))),
        aliases
      );
    } else if (al_is_pair(f) &&
      al_truthy(xao_defun_head_p(al_head(f))) &&
      (xao_proper_list_len(f) >= int64_t{4}) &&
      al_truthy(xao_fn_hdr_valid_p(al_head(al_tail(f))))) {
      const auto fhdr = al_head(al_tail(f));
      const auto fname = xao_fn_hdr_name(fhdr);
      const auto eparams = xao_fn_hdr_eparams(fhdr);
      const auto epset = xao_eparams_set(eparams, AlMap{});
      const auto tpset = xao_tparams_set(xao_fn_hdr_tparams(fhdr), AlMap{});
      const auto tctx = xao_make_tctx_full(epset, xao_env_al(aliases), tpset);
      const auto qsym = al_if(al_is_null(mod_pfx), [&]() { return fname; }, [&]() { return al_sym(al_cat(mod_pfx, "/", al_string_downcase(al_str(fname)))); });
      const auto params = al_nth(int64_t{2}, f);
      if (al_has(imp, fname) && al_has(imp, qsym)) {
        return xao_scan_defuns_impure_pass_mod_a(al_tail(forms), mod_pfx, imp, chg, aliases);
      } else {
        const auto [pre, body] = xao_split_def_parts_with(al_tail(al_tail(al_tail(f))), epset);
        const auto pok = [&]() -> AlVal {
          const auto [ok, _fps, _rp] = xao_parse_params_with(params, true, true, tpset, tctx);
          return ok;
        }();
        const auto sh = al_if(al_truthy(pok), [&]() { return xao_shadow_add_params(params, AlMap{}); }, [&]() { return AlMap{}; });
        const auto has_eff = ((!al_is_null(eparams)) || xao_prefix_has_cap_p(pre, epset));
        if (al_truthy(pok) &&
          al_is_null(has_eff) &&
          al_truthy(xao_pure_expr_loop_ctx(xao_push_exprs_sh(body, sh, {}), imp, tctx))) {
          return xao_scan_defuns_impure_pass_mod_a(al_tail(forms), mod_pfx, imp, chg, aliases);
        } else {
          return xao_scan_defuns_impure_pass_mod_a(
            al_tail(forms),
            mod_pfx,
            al_put(al_put(imp, fname, true), qsym, true),
            true,
            aliases
          );
        }
      }
    } else {
      return xao_scan_defuns_impure_pass_mod_a(al_tail(forms), mod_pfx, imp, chg, aliases);
    }
  }
}

/// Inter-procedural impurity fixpoint across top-level def/defun forms without pre-collected aliases.
[[nodiscard]] std::pair<bool, XaoSymSet> xao_scan_defuns_impure_pass_mod(std::vector<AlVal> forms, auto mod_pfx, XaoSymSet imp, bool chg) {
  return xao_scan_defuns_impure_pass_mod_a(forms, mod_pfx, imp, chg, nullptr);
}

/// Run one top-level pass marking functions with impure bodies in the interprocedural impurity map.
[[nodiscard]] std::pair<bool, XaoSymSet> xao_scan_defuns_impure_pass_a(std::vector<AlVal> forms, XaoSymSet imp, bool chg, auto aliases) {
  return xao_scan_defuns_impure_pass_mod_a(forms, nullptr, imp, chg, aliases);
}

/// Run one top-level pass marking functions with impure bodies without alias context.
[[nodiscard]] std::pair<bool, XaoSymSet> xao_scan_defuns_impure_pass(std::vector<AlVal> forms, XaoSymSet imp, bool chg) {
  return xao_scan_defuns_impure_pass_mod_a(forms, nullptr, imp, chg, nullptr);
}

/// Iterate the interprocedural impurity scan until fixed point or pass cap with alias context `aliases`.
[[nodiscard]] XaoSymSet xao_find_impure_defuns_loop_a(std::vector<AlVal> forms, XaoSymSet imp, int64_t lim, auto aliases) {
  if (lim <= int64_t{0}) {
    return imp;
  } else {
    const auto res = xao_scan_defuns_impure_pass_a(forms, imp, false, aliases);
    if (al_is_null(al_head(res))) {
      return al_tail(res);
    } else {
      return xao_find_impure_defuns_loop_a(forms, al_tail(res), al_fx_sub(lim, int64_t{1}), aliases);
    }
  }
}

/// Compute the set of top-level and module-qualified functions that may have side effects under `aliases`.
[[nodiscard]] XaoSymSet xao_find_impure_defuns_with(std::vector<AlVal> forms, auto aliases) {
  return xao_find_impure_defuns_loop_a(forms, AlMap{}, int64_t{16}, aliases);
}

/// Compute the set of top-level and module-qualified functions that may have side effects (auto-collecting top-level aliases).
[[nodiscard]] XaoSymSet xao_find_impure_defuns(std::vector<AlVal> forms) {
  const auto ar = xao_collect_and_validate_aliases(forms, AlMap{});
  return xao_find_impure_defuns_loop_a(
    forms,
    AlMap{},
    int64_t{16},
    al_if(al_truthy(al_head(ar)), [&]() { return al_tail(ar); }, [&]() { return nullptr; })
  );
}

