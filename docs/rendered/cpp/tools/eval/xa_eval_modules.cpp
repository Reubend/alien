// [Alien pure view (cpp) | 214 fns, 0 structs | 0 effectful]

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
template <typename C, typename I, typename D> inline auto al_vec_get_or(const C& c, const I& idx, const D& d) {
  using DC = std::decay_t<C>;
  if constexpr (requires { c.size(); c[std::size_t{0}]; } && !std::is_same_v<DC, std::string>) {
    using E = typename DC::value_type;
    const int64_t n = static_cast<int64_t>(c.size()), raw = al_int(idx), k = raw < 0 ? raw + n : raw;
    return (k >= 0 && k < n) ? c[static_cast<std::size_t>(k)] : static_cast<E>(d);
  } else { (void)c; (void)idx; return AlVal(d); }
}
template <typename C> inline auto al_vec_from_list(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<D, std::string>) return xs;
  else { (void)xs; return std::vector<AlVal>{}; }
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
template <typename F> inline AlVal al_catch_return(F&& fn) { try { return fn(); } catch (const AlVal& v) { return v; } }
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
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

[[nodiscard]] AlVal xae_mfl_expr(auto e, auto fl, auto fv, auto acc);
[[nodiscard]] AlVal xae_mtp_hole_p(auto x);
[[nodiscard]] AlVal xae_mtp_rw_type(auto texpr, auto mlex, auto env);
[[nodiscard]] bool xae_mtp_pred_call_p(auto p0, auto typs, auto aliases, auto modmap, auto tpset);
[[nodiscard]] bool xae_mtp_or_type_p(auto p0, auto typs, auto aliases, auto modmap);
[[nodiscard]] bool xae_mtp_or_args_p(auto xs, auto typs, auto aliases, auto modmap);
[[nodiscard]] AlVal xae_mtp_expr(auto f, auto sc, auto mlex, auto env);
[[nodiscard]] AlVal xae_mod_rw_qq(auto form, auto depth, auto lex, auto env);
[[nodiscard]] AlVal xae_mod_rw_expr(auto expr, auto lex, auto env);
[[nodiscard]] AlVal xae_mod_rw_exprs(auto xs, auto lex, auto env);
[[nodiscard]] XaeStrIntMap xae_mod_all_types_map(std::vector<AlVal> env);
[[nodiscard]] XaeStrIntMap xae_mod_collect_typs_unqual(XaeStrList ks, std::unordered_map<std::string, XaeStrPair> unqual, std::unordered_map<std::string, std::vector<AlVal>> modmap, XaeStrIntMap acc);
[[nodiscard]] AlVal xae_mod_lookup_type_arity(auto hs, auto typs, auto aliases, auto modmap);
[[nodiscard]] AlVal xae_mod_type_expr_p(auto expr, auto typs, auto aliases, auto modmap, auto tpset);
[[nodiscard]] AlVal xae_mod_rw_ret_sig(auto rawret, auto lex, auto env);
[[nodiscard]] AlVal xae_rev_onto(auto acc, auto tail);
[[nodiscard]] AlVal xae_mod_rw_super_list(auto es, auto env, auto acc);
[[nodiscard]] XaeStrSet xae_mod_tp_set(auto ps, XaeStrSet acc);
[[nodiscard]] AlVal xae_mod_rw_impl_method(auto d, auto curmod, auto env, std::string tdisp);
[[nodiscard]] AlVal xae_mod_rw_impl_par_form(auto f, auto env);
[[nodiscard]] AlVal xae_mod_rw_impl_plain_form(auto f, auto env);
[[nodiscard]] AlVal xae_mod_rw_hdr_tcons(auto ps, auto env, auto acc);
[[nodiscard]] AlVal xae_mod_rw_def_hdr_cons(auto hdr, auto env);
[[nodiscard]] bool xae_mod_chk_mtop_members(std::string hn, auto f);
[[nodiscard]] std::vector<std::string> xae_mod_decl_names(std::string hn, auto f);
[[nodiscard]] std::vector<std::string> xae_mod_trait_members(auto ms, std::vector<std::string> acc);
[[nodiscard]] std::vector<std::string> xae_mod_impl_members(auto xs, std::vector<std::string> acc);
[[nodiscard]] bool xae_mod_chk_names_own(auto names, auto own);
[[nodiscard]] XaeStrIntMap xae_mod_ac_decl(auto f, XaeStrIntMap acc);
[[nodiscard]] std::vector<AlVal> xae_mod_gen_own_all(auto own, AlVal xs, std::vector<AlVal> rest);
[[nodiscard]] std::vector<AlVal> xae_mod_gen_own_rev(auto own, AlVal xs, std::vector<AlVal> acc);
[[nodiscard]] std::string xae_mod_gen_head(auto f);
[[nodiscard]] std::vector<AlVal> xae_mod_gen_units(std::vector<AlVal> stk, std::vector<AlVal> acc);
[[nodiscard]] bool xae_mod_gen_scan(std::vector<AlVal> rest, std::vector<AlVal> units, std::unordered_map<std::string, AlVal> seen, auto pins, auto decls);
[[nodiscard]] AlVal xae_mod_gen_note_all(auto names, auto own, auto form, std::vector<AlVal> units, std::unordered_map<std::string, AlVal> seen, auto pins, auto decls);
[[nodiscard]] AlVal xae_mod_gen_note(std::string nm, auto own, auto form, std::vector<AlVal> units, std::unordered_map<std::string, AlVal> seen, auto pins, auto decls);
[[nodiscard]] std::string xae_mod_gen_scope(auto own);
[[nodiscard]] std::vector<std::string> xae_mod_gen_decl_names(std::string hn, auto f, auto decls);
[[nodiscard]] AlVal xae_mod_gen_sfields(auto hdr, auto r2, auto decls);
[[nodiscard]] bool xae_mod_gen_sure_type_p(auto x, auto hdr, auto decls);
[[nodiscard]] bool xae_mod_gen_builtin_type_p(auto x, std::string s);
[[nodiscard]] std::unordered_map<std::string, AlVal> xae_mod_gen_decls(std::vector<AlVal> forms, std::unordered_map<std::string, AlVal> acc);
[[nodiscard]] bool xae_mod_chk_decl_members(std::string hn, auto f, auto decls);
[[nodiscard]] bool xae_mod_chk_variant_members(auto vars, std::string pfx);
[[nodiscard]] bool xae_mod_chk_no_slash_names(auto specs);
[[nodiscard]] AlVal xae_mod_gen_sure_fields(auto r2);
[[nodiscard]] bool xae_mod_gen_sym_in_p(std::string s, auto xs);
[[nodiscard]] std::vector<std::string> xae_mod_gen_variant_names(auto vars, std::vector<std::string> acc);
[[nodiscard]] bool xae_mod_gen_same_p(auto a, auto b, auto pins);
[[nodiscard]] int64_t xae_mod_gen_digits_end(std::string s, int64_t i, int64_t n);
[[nodiscard]] std::vector<AlVal> xae_mod_gen_canon(std::vector<AlVal> stk, std::vector<AlVal> acc, auto idmap, int64_t nid, auto pins);
[[nodiscard]] AlVal xae_mod_gen_pins(std::vector<AlVal> units, auto acc, auto decls);
[[nodiscard]] AlVal xae_mod_gen_pin_strs(auto strs, auto acc);
[[nodiscard]] AlVal xae_mod_gen_pin_walk(std::vector<AlVal> stk, auto acc);
[[nodiscard]] std::vector<AlVal> xae_mod_gen_pin_rec(auto its, auto d, std::vector<AlVal> rem);
[[nodiscard]] std::vector<AlVal> xae_mod_gen_pin_vec(auto v, int64_t i, int64_t n, std::vector<AlVal> rem);
[[nodiscard]] std::vector<AlVal> xae_mod_gen_pin_clauses(auto cls, auto d, std::vector<AlVal> rem);
[[nodiscard]] AlVal xae_mres_field_sym(auto spec);
[[nodiscard]] AlVal xae_mres_field_names(auto s, auto fields, auto acc);
[[nodiscard]] AlVal xae_mres_vfield_names(auto v, auto fields, auto acc);
[[nodiscard]] AlVal xae_mres_run(auto wk, auto vs, auto m, auto cands);

/// ---- flow analysis: which quasiquote nodes / quoted symbols of a module's macros (and of the helper functions
/// whose result reaches a macro result) can become part of an expansion ----
/// fl is t when the value of the expression may reach the macro result (the default for anything the analysis does
/// not positively know to be consumed as data). The only constructs that stop the flow are listed in
/// xae-mfl-consume-p (comparisons, predicates, arithmetic, string builders), conditions of if/cond, case keys and
/// the key/probe arguments of lookups (assoc/member/map-get/get). acc collects the nodes (pairs) that are
/// templates and, as strings, the names of variables and functions that were seen in a flowing position (fv, the
/// set of those names from the previous pass, makes let-bound variables and helper results flow: fixpoint).
/// Identifies data-consuming primitives (comparisons, predicates, math, string builders) that halt template flow.
[[nodiscard]] AlVal xae_mfl_consume_p(auto hn) {
  return (al_equal(hn, "equal") ||
    al_equal(hn, "eq") ||
    al_equal(hn, "null") ||
    al_equal(hn, "not") ||
    al_equal(hn, "pairp") ||
    al_equal(hn, "symbolp") ||
    al_equal(hn, "numberp") ||
    al_equal(hn, "stringp") ||
    al_equal(hn, "atom") ||
    al_equal(hn, "length") ||
    al_equal(hn, "len") ||
    al_equal(hn, "has") ||
    al_equal(hn, "map-has") ||
    al_equal(hn, "str") ||
    al_equal(hn, "cat") ||
    al_equal(hn, "format-sexp") ||
    al_equal(hn, "error") ||
    al_equal(hn, "=") ||
    al_equal(hn, "<") ||
    al_equal(hn, ">") ||
    al_equal(hn, "<=") ||
    al_equal(hn, ">=") ||
    al_equal(hn, "+") ||
    al_equal(hn, "-") ||
    al_equal(hn, "*") ||
    al_equal(hn, "/") ||
    al_equal(hn, "mod") ||
    al_equal(hn, "fx=") ||
    al_equal(hn, "fx<") ||
    al_equal(hn, "fx>") ||
    al_equal(hn, "fx<=") ||
    al_equal(hn, "fx>=") ||
    al_equal(hn, "fx+") ||
    al_equal(hn, "fx-"));
}

/// results are (parts of) their arguments: the arguments flow when the call's value does
[[nodiscard]] AlVal xae_mfl_derive_p(auto hn) {
  return (al_equal(hn, "car") ||
    al_equal(hn, "cdr") ||
    al_equal(hn, "cadr") ||
    al_equal(hn, "cddr") ||
    al_equal(hn, "caar") ||
    al_equal(hn, "nth") ||
    al_equal(hn, "first") ||
    al_equal(hn, "second") ||
    al_equal(hn, "third") ||
    al_equal(hn, "rest") ||
    al_equal(hn, "last"));
}

/// Recognizes lookup primitives (assoc, member, map-get, get) whose quoted probe keys are data, not templates.
[[nodiscard]] AlVal xae_mfl_lookup_p(auto hn) {
  return (al_equal(hn, "assoc") ||
    al_equal(hn, "member") ||
    al_equal(hn, "map-get") ||
    al_equal(hn, "get"));
}

/// Pointer-identity membership test used to recognize flow-tagged AST template nodes without structural equality.
template <typename A = AlVal>
[[nodiscard]] bool xae_mfl_memq(A x, std::vector<A> xs) {
  if (al_list_empty(xs)) {
    return false;
  } else if (al_eq(x, al_head(xs))) {
    return true;
  } else {
    return xae_mfl_memq(x, al_tail(xs));
  }
}

/// Checks whether a symbol's lowercase name is in the set of flowing variable/helper names.
[[nodiscard]] AlVal xae_mfl_name_in_p(auto v, auto fv) {
  return (al_is_sym(v) &&
    (!al_is_null(v)) &&
    (!(al_is_null(al_get(fv, al_string_downcase(al_str(v)))))));
}

/// Checks whether any variable in a bind/mv-let target list (bare or typed pair) is in the flowing-names set.
[[nodiscard]] AlVal xae_mfl_names_in_p(auto vs, auto fv) {
  if (al_is_null(al_is_pair(vs))) {
    return nullptr;
  } else if (al_truthy(xae_mfl_name_in_p(
    al_if(al_is_pair(al_head(vs)), [&]() { return al_head(al_head(vs)); }, [&]() { return al_head(vs); }),
    fv
  ))) {
    return true;
  } else {
    return xae_mfl_names_in_p(al_tail(vs), fv);
  }
}

/// Recognizes (quote ...) AST nodes during macro template flow analysis.
[[nodiscard]] AlVal xae_mfl_quote_form_p(auto x) {
  return (al_is_pair(x) &&
    al_is_sym(al_head(x)) &&
    al_equal(al_string_downcase(al_str(al_head(x))), "quote") &&
    al_is_pair(al_tail(x)));
}

/// Recognizes quoted def/defun/def-/defun-local/defmacro keywords so emitted definition names stay use-site local.
[[nodiscard]] AlVal xae_mfl_definer_quote_p(auto x) {
  return al_and(
    xae_mfl_quote_form_p(x),
    [&]() -> AlVal {
      return al_and(
        al_is_sym(al_nth(int64_t{1}, x)),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto s = al_string_downcase(al_str(al_nth(int64_t{1}, x)));
            return (al_equal(s, "def") ||
              al_equal(s, "defun") ||
              al_equal(s, "def-") ||
              al_equal(s, "defun-local") ||
              al_equal(s, "defmacro"));
          }();
        }
      );
    }
  );
}

/// Mutual-recursion helper dispatching sub-expression flow analysis to xae-mfl-expr.
[[nodiscard]] AlVal xae_mfl_sub(auto e, auto fl, auto fv, auto acc) {
  return xae_mfl_expr(e, fl, fv, acc);
}

/// Runs flow analysis across every expression in a list with a uniform flowing flag.
[[nodiscard]] AlVal xae_mfl_list(auto xs, auto fl, auto fv, auto acc) {
  if (al_is_pair(xs)) {
    return xae_mfl_list(al_tail(xs), fl, fv, xae_mfl_sub(al_head(xs), fl, fv, acc));
  } else {
    return acc;
  }
}

/// lookup arguments: quoted probes are only compared, the other arguments (the table) flow with the call
/// a table that is itself computed (a call) and probed with a quoted key is data: its quoted keys must keep matching the
/// plain probe, so it is not a template and the helpers building it keep their run-time values
/// Recognizes non-quote call expressions when detecting computed lookup tables probed by quoted keys.
[[nodiscard]] AlVal xae_mfl_call_form_p(auto x) {
  return (al_is_pair(x) && al_is_sym(al_head(x)) && (!al_truthy(xae_mfl_quote_form_p(x))));
}

/// Checks whether any argument to a lookup call is a quoted probe literal.
[[nodiscard]] AlVal xae_mfl_any_quote_p(auto xs) {
  if (!al_is_pair(xs)) {
    return nullptr;
  } else if (al_truthy(xae_mfl_quote_form_p(al_head(xs)))) {
    return true;
  } else {
    return xae_mfl_any_quote_p(al_tail(xs));
  }
}

/// Analyzes lookup arguments so quoted probes and computed tables probed by quoted keys do not flow as templates.
[[nodiscard]] AlVal xae_mfl_lookup_args_in(auto xs, auto fl, auto qp, auto fv, auto acc) {
  if (al_is_pair(xs)) {
    return xae_mfl_lookup_args_in(
      al_tail(xs),
      fl,
      qp,
      fv,
      xae_mfl_sub(
        al_head(xs),
        al_and(
          fl,
          [&]() -> AlVal {
            return ((!al_truthy(xae_mfl_quote_form_p(al_head(xs)))) &&
              (!(al_truthy(qp) && al_truthy(xae_mfl_call_form_p(al_head(xs))))));
          }
        ),
        fv,
        acc
      )
    );
  } else {
    return acc;
  }
}

/// Entry wrapper analyzing assoc/member/map-get/get arguments for data-vs-template flow.
[[nodiscard]] AlVal xae_mfl_lookup_args(auto xs, auto fl, auto fv, auto acc) {
  return xae_mfl_lookup_args_in(xs, fl, xae_mfl_any_quote_p(xs), fv, acc);
}

/// (list 'def 'name ...) builds a definition: the quoted name belongs to the use site
[[nodiscard]] AlVal xae_mfl_list_args(auto xs, auto fv, auto acc) {
  if (al_is_pair(xs) &&
    al_truthy(xae_mfl_definer_quote_p(al_head(xs))) &&
    al_is_pair(al_tail(xs))) {
    return xae_mfl_list(
      al_tail(al_tail(xs)),
      true,
      fv,
      xae_mfl_sub(
        al_nth(int64_t{1}, xs),
        (!(al_truthy(xae_mfl_quote_form_p(al_nth(int64_t{1}, xs))))),
        fv,
        acc
      )
    );
  } else {
    return xae_mfl_list(xs, true, fv, acc);
  }
}

/// Pushes elements of a quasiquoted vector onto the macro-hygiene flow worklist at the same nesting depth.
[[nodiscard]] AlVal xae_mfl_push_vec(auto v, auto i, auto depth, auto stk) {
  if (i < int64_t{0}) {
    return stk;
  } else {
    return xae_mfl_push_vec(
      v,
      al_fx_sub(i, int64_t{1}),
      depth,
      al_cons(al_cons(al_at(v, i), depth), stk)
    );
  }
}

/// Iterative quasiquote walker that propagates flow into depth-0 unquote holes except under quoted holes ',x.
[[nodiscard]] AlVal xae_mfl_qq_loop(auto stk, auto fl, auto fv, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto top = al_head(stk);
    const auto q = al_head(top);
    const auto depth = al_tail(top);
    const auto rem = al_tail(stk);
    if (al_is_vec(q)) {
      return xae_mfl_qq_loop(
        xae_mfl_push_vec(q, al_fx_sub(al_len(q), int64_t{1}), depth, rem),
        fl,
        fv,
        acc
      );
    } else if (al_is_null(al_is_pair(q))) {
      return xae_mfl_qq_loop(rem, fl, fv, acc);
    } else {
      const auto hd = al_head(q);
      const auto tl = al_tail(q);
      if (al_is_sym(hd) &&
        (al_equal(al_string_downcase(al_str(hd)), "unquote") ||
          al_equal(al_string_downcase(al_str(hd)), "unquote-splicing")) &&
        al_is_pair(tl) &&
        al_is_null(al_tail(tl))) {
        if (al_equal(depth, int64_t{0})) {
          return xae_mfl_qq_loop(rem, fl, fv, xae_mfl_sub(al_head(tl), fl, fv, acc));
        } else {
          return xae_mfl_qq_loop(al_cons(al_cons(al_head(tl), (depth - int64_t{1})), rem), fl, fv, acc);
        }
      } else if (al_is_sym(hd) &&
        al_equal(al_string_downcase(al_str(hd)), "quasiquote") &&
        al_is_pair(tl) &&
        al_is_null(al_tail(tl))) {
        return xae_mfl_qq_loop(al_cons(al_cons(al_head(tl), (depth + int64_t{1})), rem), fl, fv, acc);
      } else if (al_is_sym(hd) &&
        al_equal(al_string_downcase(al_str(hd)), "quote") &&
        al_equal(depth, int64_t{0}) &&
        al_is_pair(tl) &&
        al_is_null(al_tail(tl)) &&
        al_truthy(xae_mtp_hole_p(al_head(tl)))) {
        return xae_mfl_qq_loop(
          rem,
          fl,
          fv,
          xae_mfl_sub(al_nth(int64_t{1}, al_head(tl)), nullptr, fv, acc)
        );
      } else {
        return xae_mfl_qq_loop(
          al_cons(al_cons(hd, depth), al_cons(al_cons(tl, depth), rem)),
          fl,
          fv,
          acc
        );
      }
    }
  }
}

/// Analyzes cond clauses treating tests as non-flowing conditions and trailing bodies as flowing with the cond.
[[nodiscard]] AlVal xae_mfl_clauses(auto cls, auto fl, auto fv, auto acc) {
  if (al_is_null(al_is_pair(cls))) {
    return acc;
  } else {
    const auto cl = al_head(cls);
    return xae_mfl_clauses(
      al_tail(cls),
      fl,
      fv,
      [&]() -> AlVal {
        if (al_is_null(al_is_pair(cl))) {
          return acc;
        } else if (al_is_null(al_is_pair(al_tail(cl)))) {
          return xae_mfl_sub(al_head(cl), fl, fv, acc);
        } else {
          return xae_mfl_list(al_tail(cl), fl, fv, xae_mfl_sub(al_head(cl), nullptr, fv, acc));
        }
      }()
    );
  }
}

/// Analyzes case/match/recv-match arm bodies while ignoring pattern/key heads.
[[nodiscard]] AlVal xae_mfl_body_clauses(auto cls, auto fl, auto fv, auto acc) {
  if (al_is_null(al_is_pair(cls))) {
    return acc;
  } else {
    const auto cl = al_head(cls);
    return xae_mfl_body_clauses(
      al_tail(cls),
      fl,
      fv,
      al_if(al_is_pair(cl), [&]() { return xae_mfl_list(al_tail(cl), fl, fv, acc); }, [&]() { return acc; })
    );
  }
}

/// Propagates flow to a let binding's initializer only if the bound variable itself is in the flowing-names set.
[[nodiscard]] AlVal xae_mfl_let_bnds(auto bnds, auto fv, auto acc) {
  if (al_is_null(al_is_pair(bnds))) {
    return acc;
  } else {
    const auto b = al_head(bnds);
    return xae_mfl_let_bnds(
      al_tail(bnds),
      fv,
      [&]() -> AlVal {
        if (al_is_pair(b) && al_is_pair(al_tail(b))) {
          return xae_mfl_sub(
            al_nth(int64_t{1}, b),
            xae_mfl_name_in_p(
              al_if(al_is_pair(al_head(b)), [&]() { return al_head(al_head(b)); }, [&]() { return al_head(b); }),
              fv
            ),
            fv,
            acc
          );
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Records flowing call nodes/callee names and routes argument flow according to consume/derive/lookup/list rules.
[[nodiscard]] AlVal xae_mfl_call(auto e, auto hd, auto hn, auto tl, auto fl, auto fv, auto acc) {
  const auto acc1 = al_if((al_truthy(fl) && (!al_is_null(hd))), [&]() { return al_cons(e, al_cons(hn, acc)); }, [&]() { return acc; });
  if (al_truthy(xae_mfl_consume_p(hn))) {
    return xae_mfl_list(tl, nullptr, fv, acc1);
  } else if (al_truthy(xae_mfl_derive_p(hn))) {
    return xae_mfl_list(tl, fl, fv, acc1);
  } else if (al_truthy(xae_mfl_lookup_p(hn))) {
    return xae_mfl_lookup_args(tl, fl, fv, acc1);
  } else if (al_equal(hn, "map-get-or") || al_equal(hn, "get-or")) {
    if (al_is_pair(tl) && al_is_pair(al_tail(tl))) {
      const auto acc2 = xae_mfl_lookup_args(al_list(al_head(tl), al_head(al_tail(tl))), fl, fv, acc1);
      return xae_mfl_list(al_tail(al_tail(tl)), fl, fv, acc2);
    } else {
      return xae_mfl_list(tl, fl, fv, acc1);
    }
  } else if (al_equal(hn, "list")) {
    return xae_mfl_list_args(tl, fv, acc1);
  } else {
    return xae_mfl_list(tl, true, fv, acc1);
  }
}

/// Core flow-analysis visitor collecting quasiquote/quoted-symbol template nodes and flowing variable/helper names.
[[nodiscard]] AlVal xae_mfl_expr(auto e, auto fl, auto fv, auto acc) {
  if (al_is_sym(e)) {
    if (al_truthy(fl) && (!al_is_null(e))) {
      return al_cons(al_string_downcase(al_str(e)), acc);
    } else {
      return acc;
    }
  } else if (al_is_null(al_is_pair(e))) {
    return acc;
  } else {
    const auto hd = al_head(e);
    const auto tl = al_tail(e);
    if (al_is_null(al_is_sym(hd))) {
      return xae_mfl_list(e, true, fv, acc);
    } else {
      const auto hn = al_string_downcase(al_str(hd));
      if (al_equal(hn, "__xa_vec_lit")) {
        return acc;
      } else if (al_equal(hn, "quote")) {
        if (al_truthy(fl) && al_is_pair(tl) && al_is_sym(al_head(tl)) && (!al_is_null(al_head(tl)))) {
          return al_cons(e, acc);
        } else {
          return acc;
        }
      } else if (al_equal(hn, "quasiquote")) {
        if (al_is_pair(tl) && al_is_null(al_tail(tl))) {
          return xae_mfl_qq_loop(
            al_list(al_cons(al_head(tl), int64_t{0})),
            fl,
            fv,
            al_if(al_truthy(fl), [&]() { return al_cons(e, acc); }, [&]() { return acc; })
          );
        } else {
          return acc;
        }
      } else if (al_equal(hn, "if")) {
        if (al_is_pair(tl)) {
          return xae_mfl_list(al_tail(tl), fl, fv, xae_mfl_sub(al_head(tl), nullptr, fv, acc));
        } else {
          return acc;
        }
      } else if (al_equal(hn, "cond")) {
        return xae_mfl_clauses(tl, fl, fv, acc);
      } else if (al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) {
        if (al_is_pair(tl)) {
          return xae_mfl_list(al_tail(tl), fl, fv, xae_mfl_let_bnds(al_head(tl), fv, acc));
        } else {
          return acc;
        }
      } else if (al_equal(hn, "bind") || al_equal(hn, "mv-let")) {
        if (al_is_pair(tl) && al_is_pair(al_tail(tl))) {
          return xae_mfl_list(
            al_tail(al_tail(tl)),
            fl,
            fv,
            xae_mfl_sub(al_nth(int64_t{1}, tl), xae_mfl_names_in_p(al_head(tl), fv), fv, acc)
          );
        } else {
          return acc;
        }
      } else if (al_equal(hn, "lambda")) {
        if (al_is_pair(tl)) {
          const auto after = al_tail(tl);
          const auto body = [&]() -> AlVal {
            if (al_is_pair(after) &&
              al_is_sym(al_head(after)) &&
              al_equal(al_string_downcase(al_str(al_head(after))), "->") &&
              al_is_pair(al_tail(after))) {
              return al_tail(al_tail(after));
            } else {
              return after;
            }
          }();
          return xae_mfl_list(body, fl, fv, acc);
        } else {
          return acc;
        }
      } else if (al_equal(hn, "case")) {
        if (al_is_pair(tl)) {
          return xae_mfl_body_clauses(al_tail(tl), fl, fv, xae_mfl_sub(al_head(tl), nullptr, fv, acc));
        } else {
          return acc;
        }
      } else if (al_equal(hn, "match")) {
        if (al_is_pair(tl)) {
          return xae_mfl_body_clauses(al_tail(tl), fl, fv, xae_mfl_sub(al_head(tl), true, fv, acc));
        } else {
          return acc;
        }
      } else if (al_equal(hn, "recv-match")) {
        return xae_mfl_body_clauses(tl, fl, fv, acc);
      } else if (al_equal(hn, "and") ||
        al_equal(hn, "or") ||
        al_equal(hn, "progn") ||
        al_equal(hn, "values") ||
        al_equal(hn, "catch-return") ||
        al_equal(hn, "return-val") ||
        al_equal(hn, "with-arena") ||
        al_equal(hn, "future") ||
        al_equal(hn, "->>")) {
        return xae_mfl_list(tl, fl, fv, acc);
      } else {
        return xae_mfl_call(e, hd, hn, tl, fl, fv, acc);
      }
    }
  }
}

/// Analyzes a function/macro body so only the final tail expression flows into its return value.
[[nodiscard]] AlVal xae_mfl_body_loop(auto xs, auto fv, auto acc) {
  if (al_is_null(al_is_pair(xs))) {
    return acc;
  } else if (al_is_null(al_is_pair(al_tail(xs)))) {
    return xae_mfl_sub(al_head(xs), true, fv, acc);
  } else {
    return xae_mfl_body_loop(al_tail(xs), fv, xae_mfl_sub(al_head(xs), nullptr, fv, acc));
  }
}

/// body forms of a (def name params [-> ret] [!caps] body...) form
[[nodiscard]] AlVal xae_mfl_def_body(auto f) {
  const auto after = al_tail(al_tail(al_tail(f)));
  const auto hasret = (al_is_pair(after) &&
    al_is_sym(al_head(after)) &&
    al_equal(al_string_downcase(al_str(al_head(after))), "->"));
  const auto after1 = al_if(al_truthy(hasret), [&]() { return al_tail(al_tail(after)); }, [&]() { return after; });
  const auto hascap = al_and(
    al_is_pair(after1),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(al_tail(after1)),
        [&]() -> AlVal {
          return al_or(
            xae_sym_bang_p(al_head(after1)),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(al_head(after1)),
                [&]() -> AlVal {
                  return xae_sym_bang_p(al_head(al_head(after1)));
                }
              );
            }
          );
        }
      );
    }
  );
  if (al_truthy(hascap)) {
    return al_tail(after1);
  } else {
    return after1;
  }
}

/// the analysable functions of a module: (macro-p name body-forms); macros always return their body's value,
/// helper functions only when some flowing position names them (name in fv)
[[nodiscard]] AlVal xae_mfl_specs(auto forms, auto acc) {
  if (al_is_null(al_is_pair(forms))) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(forms);
    return xae_mfl_specs(
      al_tail(forms),
      [&]() -> AlVal {
        if (al_is_pair(f) &&
          al_is_sym(al_head(f)) &&
          al_is_pair(al_tail(f)) &&
          al_is_pair(al_tail(al_tail(f)))) {
          const auto hn = al_string_downcase(al_str(al_head(f)));
          if (al_equal(hn, "defmacro") && al_is_sym(al_nth(int64_t{1}, f))) {
            return al_cons(al_list(true, "", al_tail(al_tail(al_tail(f)))), acc);
          } else if ((al_equal(hn, "def") ||
              al_equal(hn, "defun") ||
              al_equal(hn, "def-") ||
              al_equal(hn, "defun-local")) &&
            (!(al_is_null(xae_def_hdr_name(al_nth(int64_t{1}, f)))))) {
            return al_cons(al_list(
              nullptr,
              al_string_downcase(al_str(xae_def_hdr_name(al_nth(int64_t{1}, f)))),
              xae_mfl_def_body(f)
            ), acc);
          } else {
            return acc;
          }
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Checks whether a module defines at least one defmacro so hygiene flow analysis can be skipped otherwise.
[[nodiscard]] AlVal xae_mfl_has_macro_p(auto specs) {
  if (al_is_null(specs)) {
    return nullptr;
  } else if (al_truthy(al_head(al_head(specs)))) {
    return true;
  } else {
    return xae_mfl_has_macro_p(al_tail(specs));
  }
}

/// Runs one flow-analysis pass over all module macros and any helper functions currently marked flowing.
[[nodiscard]] AlVal xae_mfl_pass(auto specs, auto fv, auto acc) {
  if (al_is_null(specs)) {
    return acc;
  } else {
    const auto sp = al_head(specs);
    return xae_mfl_pass(
      al_tail(specs),
      fv,
      al_if((al_truthy(al_nth(int64_t{0}, sp)) || (!(al_is_null(al_get(fv, al_nth(int64_t{1}, sp)))))), [&]() { return xae_mfl_body_loop(al_nth(int64_t{2}, sp), fv, acc); }, [&]() { return acc; })
    );
  }
}

/// Adds newly discovered flowing variable and helper names into the fixpoint set fv.
[[nodiscard]] AlVal xae_mfl_grow(auto acc, auto fv) {
  if (al_is_null(acc)) {
    return fv;
  } else if (al_is_str(al_head(acc)) && al_is_null(al_get(fv, al_head(acc)))) {
    return xae_mfl_grow(al_tail(acc), al_put(fv, al_head(acc), true));
  } else {
    return xae_mfl_grow(al_tail(acc), fv);
  }
}

/// Filters collected flow-analysis entries down to the pair AST nodes representing hygienic templates.
[[nodiscard]] AlVal xae_mfl_nodes(auto acc, auto out) {
  if (al_is_null(acc)) {
    return out;
  } else if (al_is_pair(al_head(acc))) {
    return xae_mfl_nodes(al_tail(acc), al_cons(al_head(acc), out));
  } else {
    return xae_mfl_nodes(al_tail(acc), out);
  }
}

/// Iterates flow-analysis passes until the flowing-names set reaches a fixpoint, returning (fv . template-nodes).
[[nodiscard]] AlVal xae_mfl_fix(auto specs, auto fv) {
  const auto acc = xae_mfl_pass(specs, fv, nullptr);
  const auto nf = xae_mfl_grow(acc, fv);
  if (al_eq(nf, fv)) {
    return al_cons(fv, xae_mfl_nodes(acc, nullptr));
  } else {
    return xae_mfl_fix(specs, nf);
  }
}

/// (flowing-names . template-nodes) of a module body (list of forms)
[[nodiscard]] AlVal xae_mfl_module(auto forms) {
  const auto specs = xae_mfl_specs(forms, nullptr);
  if (al_truthy(xae_mfl_has_macro_p(specs))) {
    return xae_mfl_fix(specs, AlMap{});
  } else {
    return al_cons(AlMap{}, nullptr);
  }
}

/// ---- scope-aware template walker ----
/// Recognizes unary (unquote ...) and (unquote-splicing ...) holes inside a quasiquote template.
[[nodiscard]] AlVal xae_mtp_hole_p(auto x) {
  return al_and(
    al_is_pair(x),
    [&]() -> AlVal {
      return al_and(
        al_is_sym(al_head(x)),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(al_tail(x)),
            [&]() -> AlVal {
              return al_and(
                al_is_null(al_tail(al_tail(x))),
                [&]() -> AlVal {
                  return [&]() -> AlVal {
                    const auto hn = al_string_downcase(al_str(al_head(x)));
                    return (al_equal(hn, "unquote") || al_equal(hn, "unquote-splicing"));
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

/// Rewrites the expression inside an unquote/unquote-splicing hole using the macro's own lexical scope.
[[nodiscard]] AlVal xae_mtp_hole(auto x, auto mlex, auto env) {
  return al_list(al_head(x), xae_mod_rw_expr(al_nth(int64_t{1}, x), mlex, env));
}

/// template data / unsupported shapes: nothing is renamed, only unquote holes are processed
[[nodiscard]] AlVal xae_mtp_opaque(auto f, auto mlex, auto env) {
  return xae_mod_rw_qq(f, int64_t{0}, mlex, env);
}

/// Qualifies a free template symbol in the defining module, leaving unknown-prefix slash symbols untouched.
[[nodiscard]] AlVal xae_mtp_sym(auto s, auto sc, auto env) {
  const auto nm = al_string_downcase(al_str(s));
  const auto sl = xae_mod_last_slash(nm, int64_t{0}, int64_t{-1});
  if ((sl >= int64_t{0}) &&
    ((sl <= int64_t{0}) || al_is_null(al_get(al_at_c<5>(env), al_sub(nm, int64_t{0}, sl))))) {
    return s;
  } else {
    return xae_mod_rw_sym(s, sc, nullptr, env);
  }
}

/// Records a template-introduced binder (skipping &rest and unquote holes) into the template lexical scope.
[[nodiscard]] AlVal xae_mtp_bind(auto x, auto sc) {
  const auto s = al_if((al_is_pair(x) && al_is_null(xae_mtp_hole_p(x))), [&]() { return al_head(x); }, [&]() { return x; });
  if (al_is_sym(s) && (!al_is_null(s)) && (!(al_equal(al_string_downcase(al_str(s)), "&rest")))) {
    return al_put(sc, al_string_downcase(al_str(s)), true);
  } else {
    return sc;
  }
}

/// Reverses accumulated template elements onto a possibly dotted tail without losing improper-list shape.
[[nodiscard]] AlVal xae_mtp_rev_onto(auto acc, auto tail) {
  if (al_is_null(acc)) {
    return tail;
  } else {
    return xae_mtp_rev_onto(al_tail(acc), al_cons(al_head(acc), tail));
  }
}

/// Mutual-recursion helper dispatching template sub-form rewriting to xae-mtp-expr.
[[nodiscard]] AlVal xae_mtp_sub(auto f, auto sc, auto mlex, auto env) {
  return xae_mtp_expr(f, sc, mlex, env);
}

/// Rewrites a sequence of template expressions while preserving dotted tails and tail unquote holes.
[[nodiscard]] AlVal xae_mtp_list_loop(auto xs, auto sc, auto mlex, auto env, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_null(al_is_pair(xs))) {
    return xae_mtp_rev_onto(acc, xs);
  } else if (al_truthy(xae_mtp_hole_p(xs))) {
    return xae_mtp_rev_onto(acc, xae_mtp_hole(xs, mlex, env));
  } else {
    return xae_mtp_list_loop(
      al_tail(xs),
      sc,
      mlex,
      env,
      al_cons(xae_mtp_sub(al_head(xs), sc, mlex, env), acc)
    );
  }
}

/// Rewrites a list of template sub-expressions under the current template and macro lexical scopes.
[[nodiscard]] AlVal xae_mtp_list(auto xs, auto sc, auto mlex, auto env) {
  return xae_mtp_list_loop(xs, sc, mlex, env, nullptr);
}

/// names a (proper) parameter / variable list binds; nil when the shape is not a plain list of symbols,
/// typed pairs (name type [default]) whose name may be an unquote hole, and unquote holes
[[nodiscard]] AlVal xae_mtp_params_ok(auto ps) {
  if (al_is_null(ps)) {
    return true;
  } else if (al_is_null(al_is_pair(ps))) {
    return nullptr;
  } else if (al_truthy(xae_mtp_hole_p(ps))) {
    return true;
  } else {
    const auto p = al_head(ps);
    if (al_is_sym(p) ||
      al_truthy(xae_mtp_hole_p(p)) ||
      (al_is_pair(p) &&
        (al_is_sym(al_head(p)) || al_truthy(xae_mtp_hole_p(al_head(p)))) &&
        al_is_pair(al_tail(p)) &&
        al_truthy(xae_proper_list_p(p)) &&
        (xae_proper_list_len_loop(p, int64_t{0}) <= int64_t{3}))) {
      return xae_mtp_params_ok(al_tail(ps));
    } else {
      return nullptr;
    }
  }
}

/// Maps xae-mtp-rw-type across compound type arguments inside a hygienic macro template.
[[nodiscard]] AlVal xae_mtp_rw_type_list(auto xs, auto mlex, auto env, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xae_mtp_rw_type_list(
      al_tail(xs),
      mlex,
      env,
      al_cons(xae_mtp_rw_type(al_head(xs), mlex, env), acc)
    );
  }
}

/// Rewrites a type expression inside a macro template, honoring unquote holes, active generic tparams, and fn effect clauses.
[[nodiscard]] AlVal xae_mtp_rw_type(auto texpr, auto mlex, auto env) {
  if (al_is_null(texpr)) {
    return nullptr;
  } else if (al_truthy(xae_mtp_hole_p(texpr))) {
    return xae_mtp_hole(texpr, mlex, env);
  } else if (al_is_sym(texpr)) {
    return xae_mod_rw_type(texpr, xae_mod_env_tpset(env), env);
  } else if (al_truthy(xae_t12_quote_type_p(texpr))) {
    return xae_mtp_opaque(texpr, mlex, env);
  } else if (al_truthy(xae_t12_refine_shape_p(texpr)) &&
    al_truthy(xae_t12_mod_refine_base_p(al_head(texpr), xae_mod_env_tpset(env), env))) {
    return al_cons(xae_mtp_rw_type(al_head(texpr), mlex, env), xae_mtp_opaque(al_tail(texpr), mlex, env));
  } else if (al_is_pair(texpr) && al_truthy(xae_proper_list_p(texpr))) {
    const auto hd = al_head(texpr);
    const auto args = al_tail(texpr);
    if (al_is_sym(hd) &&
      (!al_is_null(hd)) &&
      al_truthy([&]() -> AlVal {
        const auto hs = al_string_downcase(al_str(hd));
        return (al_equal(hs, "fn") || al_equal(hs, "function"));
      }()) &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args)) &&
      (al_is_null(al_tail(al_tail(args))) || al_is_null(al_tail(al_tail(al_tail(args)))))) {
      const auto ps = al_head(args);
      const auto rps = [&]() -> AlVal {
        if (al_truthy(xae_mtp_hole_p(ps))) {
          return xae_mtp_hole(ps, mlex, env);
        } else if (al_is_pair(ps) && al_truthy(xae_proper_list_p(ps))) {
          return xae_mtp_rw_type_list(ps, mlex, env, nullptr);
        } else {
          return xae_mtp_rw_type(ps, mlex, env);
        }
      }();
      const auto rret = xae_mtp_rw_type(al_head(al_tail(args)), mlex, env);
      if (al_is_null(al_tail(al_tail(args)))) {
        return al_list(hd, rps, rret);
      } else {
        return al_list(hd, rps, rret, xae_mtp_opaque(al_nth(int64_t{2}, args), mlex, env));
      }
    } else {
      return xae_mtp_rw_type_list(texpr, mlex, env, nullptr);
    }
  } else {
    return xae_mtp_opaque(texpr, mlex, env);
  }
}

/// Checks that every type parameter entry in a template generic def header is a non-nil symbol or unquote hole.
[[nodiscard]] AlVal xae_mtp_hdr_tps_ok(auto tps) {
  if (al_is_null(tps)) {
    return true;
  } else if (al_is_null(al_is_pair(tps))) {
    return nullptr;
  } else if ((al_is_sym(al_head(tps)) && (!al_is_null(al_head(tps)))) ||
    al_truthy(xae_mtp_hole_p(al_head(tps)))) {
    return xae_mtp_hdr_tps_ok(al_tail(tps));
  } else {
    return nullptr;
  }
}

/// Checks whether a template def header is a valid plain name, unquote hole, or generic (name tp1 ...) list.
[[nodiscard]] AlVal xae_mtp_hdr_ok(auto hdr) {
  return al_or(
    (al_is_sym(hdr) && (!al_is_null(hdr))),
    [&]() -> AlVal {
      return al_or(
        xae_mtp_hole_p(hdr),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(hdr),
            [&]() -> AlVal {
              return al_and(
                xae_proper_list_p(hdr),
                [&]() -> AlVal {
                  return al_and(
                    al_is_pair(al_tail(hdr)),
                    [&]() -> AlVal {
                      return al_and(
                        al_or(
                          (al_is_sym(al_head(hdr)) && (!al_is_null(al_head(hdr)))),
                          [&]() -> AlVal {
                            return xae_mtp_hole_p(al_head(hdr));
                          }
                        ),
                        [&]() -> AlVal {
                          return xae_mtp_hdr_tps_ok(al_tail(hdr));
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

/// Collects literal value type-parameter names (skipping ! effect params) from a template generic def header into a tpset map.
[[nodiscard]] XaeStrSet xae_mtp_hdr_tpset(auto tps, XaeStrSet acc) {
  if (al_is_null(al_is_pair(tps))) {
    return acc;
  } else if (al_is_sym(al_head(tps)) &&
    (!al_is_null(al_head(tps))) &&
    (!al_truthy(xae_sym_bang_p(al_head(tps))))) {
    return xae_mtp_hdr_tpset(
      al_tail(tps),
      al_put(acc, al_string_downcase(al_str(al_head(tps))), true)
    );
  } else {
    return xae_mtp_hdr_tpset(al_tail(tps), acc);
  }
}

/// Rewrites unquote holes inside a generic template def header while leaving literal name and tparams intact.
[[nodiscard]] AlVal xae_mtp_rw_hdr_list(auto xs, auto mlex, auto env, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto x = al_head(xs);
    return xae_mtp_rw_hdr_list(
      al_tail(xs),
      mlex,
      env,
      al_cons(al_if(al_truthy(xae_mtp_hole_p(x)), [&]() { return xae_mtp_hole(x, mlex, env); }, [&]() { return x; }), acc)
    );
  }
}

/// Rewrites a plain or generic template def header, processing only unquote holes.
[[nodiscard]] AlVal xae_mtp_rw_hdr(auto hdr, auto mlex, auto env) {
  if (al_truthy(xae_mtp_hole_p(hdr))) {
    return xae_mtp_hole(hdr, mlex, env);
  } else if (al_is_pair(hdr)) {
    return xae_mtp_rw_hdr_list(hdr, mlex, env, nullptr);
  } else {
    return hdr;
  }
}

/// Rewrites a template def's -> return type or (T pred) refinement hygienically under the def's tpset and scope. A
/// refinement spec, behind `(? ...)` / `(values ...)` or heading a two-element `(T pred)`, goes through
/// `xae-mtp-rw-rtype` with `result` in scope, as `xae-mod-rw-ret-sig` and the compiler's `xa-mtp-ret` read it: rewritten
/// as a plain type, its module helper stayed bare and called a top-level function of the same name at the use site. A
/// compound head is tested before an unquoted `pred`, so `-> ((i64 p (pos-p p)) ,pred)` qualifies `m/pos-p` too, and it
/// needs a predicate-shaped `pred` (a call form, a hole or `result` that no type parameter or 0-arity type hides, never a
/// quoted datum), as `xae-split-ret-refinement-tp` does. Every predicate sees `result` (`rsc`), also from a `lambda`,
/// whose scope lacks it: a module's `(def- result ...)` turned a lambda's `(Pos (< result 10))` into the private
/// `m/result`. Behind a hole head `(,ty p0)`, a call form `p0` is a predicate only as the compiler's
/// `xa-mtp-ret-refined-p` reads one (`xae-mtp-pred-call-p`), whether or not it mentions `result`, else a type argument
/// read with `xae-mtp-rw-rtype`: rewritten as code, `(Box i64)` met a parameter `Box`, `(list i64)` a private `i64`, and
/// `(Box Result)` or `(i64 result (pos-p result))` crashed. A record is no `(T pred)`. A container return that is no
/// `(T pred)`, including one whose element types reach a spec reading `result` (`xae-t12-mod-ctr-spec-p`), goes through
/// `xae-mtp-rw-rtype` too: read as a plain type, `-> (vec (i64 p (pos-p p)))` left the module helper bare.
[[nodiscard]] AlVal xae_mtp_rw_ret(auto rawret, auto sc, auto mlex, auto env) {
  if (al_truthy(xae_mtp_hole_p(rawret))) {
    return xae_mtp_hole(rawret, mlex, env);
  } else {
    const auto typs = xae_mod_all_types_map(al_narrow<std::vector<AlVal>>(env));
    const auto aliases = al_at_c<5>(env);
    const auto modmap = al_at_c<6>(env);
    const auto tpset = xae_mod_env_tpset(env);
    const auto rsc = al_put(sc, "result", true);
    if (al_is_pair(rawret) && (xae_proper_list_len_loop(rawret, int64_t{0}) == int64_t{2})) {
      const auto t0 = al_head(rawret);
      const auto p0 = al_head(al_tail(rawret));
      const auto res_tp = al_has(tpset, "result");
      const auto res_ty = [&]() -> AlVal {
        const auto ar = xae_mod_lookup_type_arity("result", typs, aliases, modmap);
        return ((!al_is_null(ar)) && (ar == int64_t{0}));
      }();
      const auto t0_non_atomic = al_and(
        al_is_sym(t0),
        [&]() -> AlVal {
          return al_and(
            (!al_is_null(t0)),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                const auto ts = al_string_downcase(al_str(t0));
                return al_or(
                  al_equal(ts, "values"),
                  [&]() -> AlVal {
                    return al_or(
                      al_equal(ts, "fn"),
                      [&]() -> AlVal {
                        return al_or(
                          al_equal(ts, "function"),
                          [&]() -> AlVal {
                            return al_or(
                              al_equal(ts, "struct"),
                              [&]() -> AlVal {
                                return al_or(
                                  al_equal(ts, "?"),
                                  [&]() -> AlVal {
                                    return al_or(al_equal(ts, "tuple"), [&]() -> AlVal { return xae_t15_record_head_p(ts); });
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
      const auto has_res = al_and((!al_truthy(res_tp)), [&]() -> AlVal { return xae_ret_mentions_result_p(p0); });
      if (al_is_pair(t0) &&
        (!al_truthy(xae_mtp_hole_p(t0))) &&
        ((al_is_pair(p0) && (!al_truthy(xae_t12_quote_type_p(p0)))) ||
          (al_eq(p0, al_sym("result")) && (!al_truthy(res_tp)) && (!al_truthy(res_ty))))) {
        return al_list(xae_mtp_rw_rtype(t0, mlex, env, rsc), xae_mtp_sub(p0, rsc, mlex, env));
      } else if (al_truthy(xae_mtp_hole_p(p0))) {
        return xae_mtp_rw_type(rawret, mlex, env);
      } else if ((!al_truthy(res_tp)) &&
        (!al_truthy(res_ty)) &&
        (!al_truthy(t0_non_atomic)) &&
        al_eq(p0, al_sym("result"))) {
        return al_list(xae_mtp_rw_type(t0, mlex, env), xae_mtp_sub(p0, rsc, mlex, env));
      } else if (!al_is_pair(p0)) {
        return xae_mtp_rw_type(rawret, mlex, env);
      } else if (al_truthy(xae_mtp_hole_p(t0))) {
        if (xae_mtp_pred_call_p(p0, typs, aliases, modmap, tpset)) {
          return al_list(xae_mtp_hole(t0, mlex, env), xae_mtp_sub(p0, rsc, mlex, env));
        } else {
          return xae_mtp_rw_rtype(rawret, mlex, env, rsc);
        }
      } else if (al_is_sym(t0) && (!al_is_null(t0))) {
        const auto ts = al_string_downcase(al_str(t0));
        if (al_equal(ts, "values") || al_equal(ts, "?") || al_truthy(xae_t15_record_head_p(ts))) {
          return xae_mtp_rw_rtype(rawret, mlex, env, rsc);
        } else if (al_equal(ts, "fn") ||
          al_equal(ts, "function") ||
          al_equal(ts, "struct") ||
          al_equal(ts, "tuple")) {
          return xae_mtp_rw_type(rawret, mlex, env);
        } else if (al_equal(ts, "list") ||
          al_equal(ts, "vec") ||
          al_equal(ts, "pvec") ||
          al_equal(ts, "!vec") ||
          al_equal(ts, "map") ||
          al_equal(ts, "!map") ||
          al_equal(ts, "pair") ||
          al_equal(ts, "future")) {
          if ((al_truthy(has_res) || al_truthy(xae_ret_pred_head_p(p0))) &&
            (!(al_truthy(xae_t12_mod_ctr_spec_p(rawret, tpset, env))))) {
            return al_list(xae_mtp_rw_type(t0, mlex, env), xae_mtp_sub(p0, rsc, mlex, env));
          } else {
            return xae_mtp_rw_rtype(rawret, mlex, env, rsc);
          }
        } else {
          const auto ar = xae_mod_lookup_type_arity(ts, typs, aliases, modmap);
          if ((!al_is_null(ar)) && (ar > int64_t{0})) {
            if ((ar == int64_t{1}) &&
              (!al_truthy(has_res)) &&
              al_truthy(xae_mod_type_expr_p(p0, typs, aliases, modmap, tpset))) {
              return xae_mtp_rw_type(rawret, mlex, env);
            } else if (al_truthy(has_res)) {
              return al_list(xae_mtp_rw_type(t0, mlex, env), xae_mtp_sub(p0, rsc, mlex, env));
            } else {
              return xae_mtp_rw_type(rawret, mlex, env);
            }
          } else if (al_truthy(xae_mod_type_expr_p(rawret, typs, aliases, modmap, tpset))) {
            return xae_mtp_rw_type(rawret, mlex, env);
          } else {
            return al_list(xae_mtp_rw_type(t0, mlex, env), xae_mtp_sub(p0, rsc, mlex, env));
          }
        }
      } else {
        return al_list(xae_mtp_rw_type(t0, mlex, env), xae_mtp_sub(p0, rsc, mlex, env));
      }
    } else {
      return xae_mtp_rw_rtype(rawret, mlex, env, rsc);
    }
  }
}

/// True when the call form `p0` behind a hole return head `(,ty p0)` is a predicate rather than a type argument, as the
/// compiler's `xa-mtp-ret-refined-p` reads it: a predicate-head call other than an `(or ...)` union of types
/// (`xae-mtp-or-type-p`), or a call whose head names no type (`xa-mtp-type-call-p`): it is a symbol, no builtin or `!`
/// type, no `record`, no keyword (a `(:k T)` field item), no `quote` / `opt`, no type parameter and no type the module
/// sees.
[[nodiscard]] bool xae_mtp_pred_call_p(auto p0, auto typs, auto aliases, auto modmap, auto tpset) {
  const auto h = al_head(p0);
  const auto s = al_if((al_is_sym(h) && (!al_is_null(h))), [&]() { return al_string_downcase(al_str(h)); }, [&]() { return ""; });
  if (al_truthy(xae_ret_pred_head_p(p0))) {
    return (!(xae_mtp_or_type_p(p0, typs, aliases, modmap)));
  } else if (al_equal(s, "")) {
    return false;
  } else {
    return (!(al_truthy(xae_sym_bang_p(h)) ||
      al_truthy(xae_known_type_sym_p(h)) ||
      al_truthy(xae_t15_record_head_p(s)) ||
      al_truthy(xae_t15_kw_sym_p(s)) ||
      al_equal(s, "quote") ||
      al_equal(s, "opt") ||
      al_equal(s, "or") ||
      al_has(tpset, s) ||
      (!(al_is_null(xae_mod_lookup_type_arity(s, typs, aliases, modmap))))));
  }
}

/// True for an `(or T1 T2 ...)` union of types: every member `nil`, a symbol, a quoted singleton, a nested union or an
/// application of a builtin or parameterized module type, never a predicate call. Mirrors `xa-ret-or-type-union-p`.
[[nodiscard]] bool xae_mtp_or_type_p(auto p0, auto typs, auto aliases, auto modmap) {
  return (al_truthy(xae_or_head_p(p0)) &&
    al_truthy(xae_proper_list_p(p0)) &&
    (xae_proper_list_len_loop(al_tail(p0), int64_t{0}) >= int64_t{2}) &&
    xae_mtp_or_args_p(al_tail(p0), typs, aliases, modmap));
}

/// Member loop of `xae-mtp-or-type-p`.
[[nodiscard]] bool xae_mtp_or_args_p(auto xs, auto typs, auto aliases, auto modmap) {
  if (!al_is_pair(xs)) {
    return true;
  } else {
    const auto a = al_head(xs);
    return ((al_is_null(a) ||
        al_is_sym(a) ||
        al_truthy(xae_t12_quote_type_p(a)) ||
        xae_mtp_or_type_p(a, typs, aliases, modmap) ||
        (al_is_pair(a) &&
          al_is_sym(al_head(a)) &&
          (!al_is_null(al_head(a))) &&
          (!al_truthy(xae_ret_pred_head_p(a))) &&
          (al_truthy(xae_known_type_sym_p(al_head(a))) ||
            al_truthy(xae_sym_bang_p(al_head(a))) ||
            al_truthy([&]() -> AlVal {
              const auto ar = xae_mod_lookup_type_arity(al_string_downcase(al_str(al_head(a))), typs, aliases, modmap);
              return ((!al_is_null(ar)) && (ar > int64_t{0}));
            }())))) &&
      xae_mtp_or_args_p(al_tail(xs), typs, aliases, modmap));
  }
}

/// Collects literal parameter names before rewriting refinements, leaving unquote holes opaque.
[[nodiscard]] AlVal xae_mtp_params_scope(auto ps, auto sc) {
  if (al_is_null(al_is_pair(ps)) || al_truthy(xae_mtp_hole_p(ps))) {
    return sc;
  } else {
    return xae_mtp_params_scope(al_tail(ps), xae_mtp_bind(al_head(ps), sc));
  }
}

/// Rewrites template parameter types, in-scope refinements, and unquote holes, an unquoted typed name `(,p T)`
/// included (in the macro's lexical environment, as the compiler's `xa-mtp-params-loop` does).
[[nodiscard]] AlVal xae_mtp_params_loop(auto ps, auto sc, auto mlex, auto env, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else if (al_is_null(al_is_pair(ps))) {
    return xae_mtp_rev_onto(acc, ps);
  } else if (al_truthy(xae_mtp_hole_p(ps))) {
    return xae_mtp_rev_onto(acc, xae_mtp_hole(ps, mlex, env));
  } else {
    const auto p = al_head(ps);
    return xae_mtp_params_loop(
      al_tail(ps),
      sc,
      mlex,
      env,
      al_cons([&]() -> AlVal {
        if (al_truthy(xae_mtp_hole_p(p))) {
          return xae_mtp_hole(p, mlex, env);
        } else if (al_is_pair(p)) {
          const auto pn = al_if(al_truthy(xae_mtp_hole_p(al_head(p))), [&]() { return xae_mtp_hole(al_head(p), mlex, env); }, [&]() { return al_head(p); });
          if (al_is_pair(al_tail(al_tail(p)))) {
            return al_list(
              pn,
              xae_mtp_rw_rtype(al_nth(int64_t{1}, p), mlex, env, sc),
              xae_mtp_sub(al_nth(int64_t{2}, p), sc, mlex, env)
            );
          } else {
            return al_list(pn, xae_mtp_rw_rtype(al_nth(int64_t{1}, p), mlex, env, sc));
          }
        } else {
          return p;
        }
      }(), acc)
    );
  }
}

/// Returns rewritten template parameters and their scope for the surrounding body and contracts.
[[nodiscard]] AlVal xae_mtp_params(auto ps, auto sc, auto mlex, auto env) {
  const auto psc = xae_mtp_params_scope(ps, sc);
  return al_cons(xae_mtp_params_loop(ps, psc, mlex, env, nullptr), psc);
}

/// Scope-aware template rewriter for (lambda params [-> RetType] body...), falling back to opaque on non-standard shapes.
[[nodiscard]] AlVal xae_mtp_lambda(auto f, auto sc, auto mlex, auto env) {
  if (al_is_pair(al_tail(f)) && al_truthy(xae_mtp_params_ok(al_nth(int64_t{1}, f)))) {
    const auto pr = xae_mtp_params(al_nth(int64_t{1}, f), sc, mlex, env);
    const auto after = al_tail(al_tail(f));
    const auto hasret = (al_is_pair(after) &&
      al_is_sym(al_head(after)) &&
      al_equal(al_string_downcase(al_str(al_head(after))), "->") &&
      al_is_pair(al_tail(after)) &&
      al_is_pair(al_tail(al_tail(after))));
    if (al_truthy(hasret)) {
      return al_cons(al_head(f), al_cons(al_head(pr), al_cons(al_head(after), al_cons(xae_mtp_rw_ret(al_head(al_tail(after)), al_tail(pr), mlex, env), xae_mtp_list(al_tail(al_tail(after)), al_tail(pr), mlex, env)))));
    } else {
      return al_cons(al_head(f), al_cons(al_head(pr), xae_mtp_list(after, al_tail(pr), mlex, env)));
    }
  } else {
    return xae_mtp_opaque(f, mlex, env);
  }
}

/// Rewrites leading requires/ensures/decreases clauses of a template def body, scoping result only inside ensures.
[[nodiscard]] AlVal xae_mtp_contracts_body(auto xs, auto sc, auto mlex, auto env, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_null(al_is_pair(xs))) {
    return xae_mtp_rev_onto(acc, xs);
  } else if (al_truthy(xae_mtp_hole_p(xs))) {
    return xae_mtp_rev_onto(acc, xae_mtp_hole(xs, mlex, env));
  } else {
    const auto f = al_head(xs);
    if (al_truthy(xae_mtp_hole_p(f))) {
      return xae_mtp_contracts_body(
        al_tail(xs),
        sc,
        mlex,
        env,
        al_cons(xae_mtp_hole(f, mlex, env), acc)
      );
    } else if ((!al_is_null(al_tail(xs))) && al_is_pair(f) && al_is_sym(al_head(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "ensures")) {
        return xae_mtp_contracts_body(
          al_tail(xs),
          sc,
          mlex,
          env,
          al_cons(al_cons(al_head(f), xae_mtp_list(al_tail(f), al_put(sc, "result", true), mlex, env)), acc)
        );
      } else if (al_equal(hn, "requires") || al_equal(hn, "decreases")) {
        return xae_mtp_contracts_body(
          al_tail(xs),
          sc,
          mlex,
          env,
          al_cons(al_cons(al_head(f), xae_mtp_list(al_tail(f), sc, mlex, env)), acc)
        );
      } else {
        return xae_mtp_list_loop(xs, sc, mlex, env, acc);
      }
    } else {
      return xae_mtp_list_loop(xs, sc, mlex, env, acc);
    }
  }
}

/// (def name|(name tp1 ...) params [-> ret] [!caps] body...) emitted by a template: name/tparams belong to use site; params scope contracts/body (`result` only in return refinements and `ensures`).
[[nodiscard]] AlVal xae_mtp_def(auto f, auto sc, auto mlex, auto env) {
  const auto hdr = al_if(al_is_pair(al_tail(f)), [&]() { return al_nth(int64_t{1}, f); }, [&]() { return nullptr; });
  const auto after = al_if((al_is_pair(al_tail(f)) && al_is_pair(al_tail(al_tail(f)))), [&]() { return al_tail(al_tail(al_tail(f))); }, [&]() { return nullptr; });
  const auto isdm = al_equal(al_string_downcase(al_str(al_head(f))), "defmacro");
  if (al_is_pair(al_tail(f)) &&
    al_is_pair(al_tail(al_tail(f))) &&
    al_truthy(xae_mtp_hdr_ok(hdr)) &&
    (al_is_sym(hdr) || al_truthy(xae_mtp_hole_p(hdr)) || (!al_truthy(isdm))) &&
    al_truthy(xae_mtp_params_ok(al_nth(int64_t{2}, f)))) {
    const auto hasret = ((!al_truthy(isdm)) &&
      al_is_pair(after) &&
      al_is_sym(al_head(after)) &&
      al_equal(al_string_downcase(al_str(al_head(after))), "->"));
    const auto retok = ((!al_truthy(hasret)) ||
      (al_is_pair(al_tail(after)) && al_is_pair(al_tail(al_tail(after)))));
    if (!al_truthy(retok)) {
      return xae_mtp_opaque(f, mlex, env);
    } else {
      const auto tpset = al_if((al_is_pair(hdr) && (!al_truthy(xae_mtp_hole_p(hdr)))), [&]() { return xae_mtp_hdr_tpset(al_tail(hdr), AlMap{}); }, [&]() { return AlMap{}; });
      const auto env1 = xae_mod_env_with_tpset(env, tpset);
      const auto pr = xae_mtp_params(al_nth(int64_t{2}, f), sc, mlex, env1);
      const auto bsc = al_tail(pr);
      const auto nhdr = xae_mtp_rw_hdr(hdr, mlex, env);
      const auto nret = al_if(al_truthy(hasret), [&]() { return xae_mtp_rw_ret(al_head(al_tail(after)), al_put(bsc, "result", true), mlex, env1); }, [&]() { return nullptr; });
      const auto after1 = al_if(al_truthy(hasret), [&]() { return al_tail(al_tail(after)); }, [&]() { return after; });
      const auto hascap = al_and(
        (!al_truthy(isdm)),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(after1),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(al_tail(after1)),
                [&]() -> AlVal {
                  return al_or(
                    xae_sym_bang_p(al_head(after1)),
                    [&]() -> AlVal {
                      return al_and(
                        al_is_pair(al_head(after1)),
                        [&]() -> AlVal {
                          return xae_sym_bang_p(al_head(al_head(after1)));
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
      const auto rem = al_if(al_truthy(hascap), [&]() { return al_tail(after1); }, [&]() { return after1; });
      const auto nbody = al_if(al_truthy(isdm), [&]() { return xae_mtp_list(rem, bsc, mlex, env1); }, [&]() { return xae_mtp_contracts_body(rem, bsc, mlex, env1, nullptr); });
      const auto wcap = al_if(al_truthy(hascap), [&]() { return al_cons(al_head(after1), nbody); }, [&]() { return nbody; });
      const auto nrest = al_if(al_truthy(hasret), [&]() { return al_cons(al_head(after), al_cons(nret, wcap)); }, [&]() { return wcap; });
      return al_cons(al_head(f), al_cons(nhdr, al_cons(al_head(pr), nrest)));
    }
  } else {
    return xae_mtp_opaque(f, mlex, env);
  }
}

/// Validates that a template let/let* binding list has standard symbol, hole, or (lhs init) entries.
[[nodiscard]] AlVal xae_mtp_bnds_ok(auto bnds) {
  if (al_is_null(bnds)) {
    return true;
  } else if (al_is_null(al_is_pair(bnds))) {
    return nullptr;
  } else {
    const auto b = al_head(bnds);
    if ((al_is_sym(b) && (!al_is_null(b))) ||
      al_truthy(xae_mtp_hole_p(b)) ||
      (al_is_pair(b) &&
        al_truthy(xae_proper_list_p(b)) &&
        al_is_pair(al_tail(b)) &&
        al_is_null(al_tail(al_tail(b))) &&
        (al_is_sym(al_head(b)) ||
          al_truthy(xae_mtp_hole_p(al_head(b))) ||
          (al_is_pair(al_head(b)) &&
            (al_is_sym(al_head(al_head(b))) || al_truthy(xae_mtp_hole_p(al_head(al_head(b))))) &&
            al_is_pair(al_tail(al_head(b))) &&
            al_is_null(al_tail(al_tail(al_head(b)))))))) {
      return xae_mtp_bnds_ok(al_tail(bnds));
    } else {
      return nullptr;
    }
  }
}

/// rewrite the inits of a let-style binding list; returns (rewritten-bindings . scope-for-body). A typed binder's spec
/// sees the binder itself as well (`xae-mod-rw-bnd-pair`).
[[nodiscard]] AlVal xae_mtp_bnds_loop(auto bnds, auto sc, auto isstar, auto nsc, auto mlex, auto env, auto acc) {
  if (al_is_null(al_is_pair(bnds))) {
    return al_cons(al_reverse(acc), nsc);
  } else {
    const auto b = al_head(bnds);
    if (al_truthy(xae_mtp_hole_p(b))) {
      return xae_mtp_bnds_loop(
        al_tail(bnds),
        sc,
        isstar,
        nsc,
        mlex,
        env,
        al_cons(xae_mtp_hole(b, mlex, env), acc)
      );
    } else if (al_is_pair(b)) {
      const auto lhs = al_head(b);
      const auto init = xae_mtp_sub(
        al_nth(int64_t{1}, b),
        al_if(al_truthy(isstar), [&]() { return nsc; }, [&]() { return sc; }),
        mlex,
        env
      );
      const auto nlhs = [&]() -> AlVal {
        if (al_truthy(xae_mtp_hole_p(lhs))) {
          return xae_mtp_hole(lhs, mlex, env);
        } else if (al_is_pair(lhs)) {
          return al_list(
            al_if(al_truthy(xae_mtp_hole_p(al_head(lhs))), [&]() { return xae_mtp_hole(al_head(lhs), mlex, env); }, [&]() { return al_head(lhs); }),
            xae_mtp_rw_rtype(
              al_nth(int64_t{1}, lhs),
              mlex,
              env,
              xae_mtp_bind(lhs, al_if(al_truthy(isstar), [&]() { return nsc; }, [&]() { return sc; }))
            )
          );
        } else {
          return lhs;
        }
      }();
      return xae_mtp_bnds_loop(
        al_tail(bnds),
        sc,
        isstar,
        xae_mtp_bind(lhs, nsc),
        mlex,
        env,
        al_cons(al_list(nlhs, init), acc)
      );
    } else {
      return xae_mtp_bnds_loop(
        al_tail(bnds),
        sc,
        isstar,
        xae_mtp_bind(b, nsc),
        mlex,
        env,
        al_cons(b, acc)
      );
    }
  }
}

/// Scope-aware template rewriter for let/let*/par-let, propagating sequential vs parallel binder scopes.
[[nodiscard]] AlVal xae_mtp_let(auto f, auto sc, auto mlex, auto env) {
  const auto bnds = al_nth(int64_t{1}, f);
  if (al_is_null(al_is_pair(al_tail(f)))) {
    return xae_mtp_opaque(f, mlex, env);
  } else if (al_truthy(xae_mtp_hole_p(bnds))) {
    return al_cons(al_head(f), al_cons(xae_mtp_hole(bnds, mlex, env), xae_mtp_list(al_tail(al_tail(f)), sc, mlex, env)));
  } else if (al_truthy(xae_mtp_bnds_ok(bnds))) {
    const auto isstar = al_equal(al_string_downcase(al_str(al_head(f))), "let*");
    const auto br = xae_mtp_bnds_loop(bnds, sc, isstar, sc, mlex, env, nullptr);
    return al_cons(al_head(f), al_cons(al_head(br), xae_mtp_list(al_tail(al_tail(f)), al_tail(br), mlex, env)));
  } else {
    return xae_mtp_opaque(f, mlex, env);
  }
}

/// Scope-aware template rewriter for (bind/mv-let vars producer body...), scoping vars only over body.
[[nodiscard]] AlVal xae_mtp_bind_form(auto f, auto sc, auto mlex, auto env) {
  if (al_is_pair(al_tail(f)) &&
    al_is_pair(al_tail(al_tail(f))) &&
    al_truthy(xae_mtp_params_ok(al_nth(int64_t{1}, f)))) {
    const auto pr = xae_mtp_params(al_nth(int64_t{1}, f), sc, mlex, env);
    return al_cons(al_head(f), al_cons(al_head(pr), al_cons(xae_mtp_sub(al_nth(int64_t{2}, f), sc, mlex, env), xae_mtp_list(al_tail(al_tail(al_tail(f))), al_tail(pr), mlex, env))));
  } else {
    return xae_mtp_opaque(f, mlex, env);
  }
}

/// Rewrites template cond clauses while preserving unquote holes and dotted tails.
[[nodiscard]] AlVal xae_mtp_cond_cls(auto cls, auto sc, auto mlex, auto env, auto acc) {
  if (al_is_null(cls)) {
    return al_reverse(acc);
  } else if (al_is_null(al_is_pair(cls))) {
    return xae_mtp_rev_onto(acc, cls);
  } else if (al_truthy(xae_mtp_hole_p(cls))) {
    return xae_mtp_rev_onto(acc, xae_mtp_hole(cls, mlex, env));
  } else {
    const auto cl = al_head(cls);
    return xae_mtp_cond_cls(
      al_tail(cls),
      sc,
      mlex,
      env,
      al_cons(al_if(al_truthy(xae_mtp_hole_p(cl)), [&]() { return xae_mtp_hole(cl, mlex, env); }, [&]() { return xae_mtp_list(cl, sc, mlex, env); }), acc)
    );
  }
}

/// Rewrites template case clauses keeping datum keys opaque (holes only) and rewriting arm bodies.
[[nodiscard]] AlVal xae_mtp_case_cls(auto cls, auto sc, auto mlex, auto env, auto acc) {
  if (al_is_null(cls)) {
    return al_reverse(acc);
  } else if (al_is_null(al_is_pair(cls))) {
    return xae_mtp_rev_onto(acc, cls);
  } else if (al_truthy(xae_mtp_hole_p(cls))) {
    return xae_mtp_rev_onto(acc, xae_mtp_hole(cls, mlex, env));
  } else {
    const auto cl = al_head(cls);
    return xae_mtp_case_cls(
      al_tail(cls),
      sc,
      mlex,
      env,
      al_cons([&]() -> AlVal {
        if (al_truthy(xae_mtp_hole_p(cl))) {
          return xae_mtp_hole(cl, mlex, env);
        } else if (al_is_pair(cl)) {
          return al_cons(xae_mtp_opaque(al_head(cl), mlex, env), xae_mtp_list(al_tail(cl), sc, mlex, env));
        } else {
          return cl;
        }
      }(), acc)
    );
  }
}

/// Iteratively detects whether a match pattern contains any unquote/unquote-splicing hole.
[[nodiscard]] AlVal xae_mtp_pat_has_hole(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else if (al_truthy(xae_mtp_hole_p(al_head(stk)))) {
    return true;
  } else if (al_is_pair(al_head(stk))) {
    return xae_mtp_pat_has_hole(al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))));
  } else {
    return xae_mtp_pat_has_hole(al_tail(stk));
  }
}

/// Variables an opaque (hole-carrying) pattern may bind: every binder symbol (including record pun `(:k)` and
/// `(: pat T)` / `(:k :opt pat [dflt])`) except list heads, quoted data, `_`, `t`, and `nil`.
[[nodiscard]] AlVal xae_mtp_pat_syms(auto stk, auto sc) {
  if (al_is_null(stk)) {
    return sc;
  } else if (al_is_sym(al_head(stk))) {
    const auto s = al_string_downcase(al_str(al_head(stk)));
    if (al_is_null(al_head(stk)) || al_equal(s, "_") || al_equal(s, "t")) {
      return xae_mtp_pat_syms(al_tail(stk), sc);
    } else {
      return xae_mtp_pat_syms(al_tail(stk), al_put(sc, s, true));
    }
  } else if (al_is_pair(al_head(stk))) {
    const auto p = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(al_head(p)) && (!al_is_null(al_head(p)))) {
      const auto hs = al_string_downcase(al_str(al_head(p)));
      if (al_equal(hs, "quote") || al_equal(hs, "__xa_vec_lit")) {
        return xae_mtp_pat_syms(rem, sc);
      } else if (al_equal(hs, ":") && al_is_pair(al_tail(p))) {
        return xae_mtp_pat_syms(al_cons(al_head(al_tail(p)), rem), sc);
      } else if ((al_len(hs) > int64_t{1}) && (al_at_c<0>(hs) == int64_t{58})) {
        if (al_is_null(al_tail(p))) {
          const auto pun = al_sub(hs, int64_t{1}, al_len(hs));
          if (al_equal(pun, "_") || al_equal(pun, "t") || al_equal(pun, "nil")) {
            return xae_mtp_pat_syms(rem, sc);
          } else {
            return xae_mtp_pat_syms(rem, al_put(sc, pun, true));
          }
        } else if (al_is_pair(al_tail(p)) &&
          al_is_sym(al_head(al_tail(p))) &&
          al_equal(al_string_downcase(al_str(al_head(al_tail(p)))), ":opt") &&
          al_is_pair(al_tail(al_tail(p)))) {
          return xae_mtp_pat_syms(al_cons(al_head(al_tail(al_tail(p))), rem), sc);
        } else {
          return xae_mtp_pat_syms(al_cons(al_tail(p), rem), sc);
        }
      } else {
        return xae_mtp_pat_syms(al_cons(al_tail(p), rem), sc);
      }
    } else {
      return xae_mtp_pat_syms(al_cons(al_head(p), al_cons(al_tail(p), rem)), sc);
    }
  } else {
    return xae_mtp_pat_syms(al_tail(stk), sc);
  }
}

/// Rewrites template match/recv-match clauses (including :after and hole-carrying patterns) with per-arm scopes.
[[nodiscard]] AlVal xae_mtp_match_cls(auto cls, auto isrecv, auto sc, auto mlex, auto env, auto acc) {
  if (al_is_null(cls)) {
    return al_reverse(acc);
  } else if (al_is_null(al_is_pair(cls))) {
    return xae_mtp_rev_onto(acc, cls);
  } else if (al_truthy(xae_mtp_hole_p(cls))) {
    return xae_mtp_rev_onto(acc, xae_mtp_hole(cls, mlex, env));
  } else {
    const auto cl = al_head(cls);
    return xae_mtp_match_cls(
      al_tail(cls),
      isrecv,
      sc,
      mlex,
      env,
      al_cons([&]() -> AlVal {
        if (al_truthy(xae_mtp_hole_p(cl))) {
          return xae_mtp_hole(cl, mlex, env);
        } else if (al_is_null(al_is_pair(cl))) {
          return cl;
        } else if (al_truthy(isrecv) &&
          al_is_pair(al_head(cl)) &&
          al_is_sym(al_head(al_head(cl))) &&
          al_equal(al_string_downcase(al_str(al_head(al_head(cl)))), ":after") &&
          al_is_pair(al_tail(al_head(cl)))) {
          return al_cons(al_list(
            al_head(al_head(cl)),
            xae_mtp_sub(al_nth(int64_t{1}, al_head(cl)), sc, mlex, env)
          ), xae_mtp_list(al_tail(cl), sc, mlex, env));
        } else if (al_truthy(xae_mtp_pat_has_hole(al_list(al_head(cl))))) {
          return al_cons(xae_mtp_opaque(al_head(cl), mlex, env), xae_mtp_list(al_tail(cl), xae_mtp_pat_syms(al_list(al_head(cl)), sc), mlex, env));
        } else {
          const auto pr = xae_mod_pat_eval(al_head(cl), nullptr, env, sc);
          return al_cons(al_head(pr), xae_mtp_list(al_tail(cl), al_tail(pr), mlex, env));
        }
      }(), acc)
    );
  }
}

/// Qualifies a macro-template call head, rewriting unshadowed control/effectful builtins to unshadowable __xa_b_* aliases.
[[nodiscard]] AlVal xae_mtp_call_head(auto s, auto sc, auto env) {
  const auto r = xae_mtp_sym(s, sc, env);
  if (al_is_sym(r) && al_eq(r, s) && (!al_is_null(s))) {
    const auto nm = al_string_downcase(al_str(s));
    if (al_is_null(al_has(sc, nm)) && al_truthy(xae_mtp_shielded_bi_p(nm))) {
      return al_sym(al_cat("__xa_b_", nm));
    } else {
      return r;
    }
  } else {
    return r;
  }
}

/// Scope-aware template rewriter for (if-some/when-some bnds body...), scoping binders over then/body only.
[[nodiscard]] AlVal xae_mtp_some_form(auto f, auto is_if, auto sc, auto mlex, auto env) {
  if (al_is_null(al_is_pair(al_tail(f)))) {
    return xae_mtp_opaque(f, mlex, env);
  } else {
    const auto spec = al_nth(int64_t{1}, f);
    const auto rest = al_tail(al_tail(f));
    if (al_truthy(xae_mtp_hole_p(spec))) {
      return al_cons(al_head(f), al_cons(xae_mtp_hole(spec, mlex, env), xae_mtp_list(rest, sc, mlex, env)));
    } else if (al_is_pair(spec) &&
      (al_is_sym(al_head(spec)) || al_truthy(xae_mtp_hole_p(al_head(spec)))) &&
      al_truthy(xae_proper_list_p(spec)) &&
      (xae_proper_list_len_loop(spec, int64_t{0}) == int64_t{2})) {
      const auto br = xae_mtp_bnds_loop(al_list(spec), sc, true, sc, mlex, env, nullptr);
      const auto nspec = al_head(al_head(br));
      const auto bsc = al_tail(br);
      if (al_truthy(is_if) && al_is_pair(rest)) {
        return al_cons(al_head(f), al_cons(nspec, al_cons(xae_mtp_sub(al_head(rest), bsc, mlex, env), xae_mtp_list(al_tail(rest), sc, mlex, env))));
      } else {
        return al_cons(al_head(f), al_cons(nspec, xae_mtp_list(rest, bsc, mlex, env)));
      }
    } else if (al_is_pair(spec) && al_truthy(xae_mtp_bnds_ok(spec))) {
      const auto br = xae_mtp_bnds_loop(spec, sc, true, sc, mlex, env, nullptr);
      const auto bsc = al_tail(br);
      if (al_truthy(is_if) && al_is_pair(rest)) {
        return al_cons(al_head(f), al_cons(al_head(br), al_cons(xae_mtp_sub(al_head(rest), bsc, mlex, env), xae_mtp_list(al_tail(rest), sc, mlex, env))));
      } else {
        return al_cons(al_head(f), al_cons(al_head(br), xae_mtp_list(rest, bsc, mlex, env)));
      }
    } else {
      return xae_mtp_opaque(f, mlex, env);
    }
  }
}

/// Scope-aware template rewriter for (if-match/when-match pat scrut body...), scoping pattern binders over then/body only.
[[nodiscard]] AlVal xae_mtp_ifmatch_form(auto f, auto is_if, auto sc, auto mlex, auto env) {
  if (al_is_null(al_is_pair(al_tail(f))) || al_is_null(al_is_pair(al_tail(al_tail(f))))) {
    return xae_mtp_opaque(f, mlex, env);
  } else {
    const auto pat = al_nth(int64_t{1}, f);
    const auto nscrut = xae_mtp_sub(al_nth(int64_t{2}, f), sc, mlex, env);
    const auto rest = al_tail(al_tail(al_tail(f)));
    const auto pr = al_if(al_truthy(xae_mtp_pat_has_hole(al_list(pat))), [&]() { return al_cons(xae_mtp_opaque(pat, mlex, env), xae_mtp_pat_syms(al_list(pat), sc)); }, [&]() { return xae_mod_pat_eval(pat, nullptr, env, sc); });
    const auto npat = al_head(pr);
    const auto psc = al_tail(pr);
    if (al_truthy(is_if) && al_is_pair(rest)) {
      return al_cons(al_head(f), al_cons(npat, al_cons(nscrut, al_cons(xae_mtp_sub(al_head(rest), psc, mlex, env), xae_mtp_list(al_tail(rest), sc, mlex, env)))));
    } else {
      return al_cons(al_head(f), al_cons(npat, al_cons(nscrut, xae_mtp_list(rest, psc, mlex, env))));
    }
  }
}

/// Main scope-aware quasiquote template rewriter qualifying free module symbols without capturing template binders.
[[nodiscard]] AlVal xae_mtp_expr(auto f, auto sc, auto mlex, auto env) {
  if (al_is_vec(f)) {
    return xae_mtp_opaque(f, mlex, env);
  } else if (al_is_null(al_is_pair(f))) {
    if (al_is_sym(f) && (!al_is_null(f))) {
      return xae_mtp_sym(f, sc, env);
    } else {
      return f;
    }
  } else if (al_truthy(xae_mtp_hole_p(f))) {
    return xae_mtp_hole(f, mlex, env);
  } else if (al_is_null(xae_proper_list_p(f))) {
    return xae_mtp_opaque(f, mlex, env);
  } else if (al_is_null(al_is_sym(al_head(f)))) {
    return xae_mtp_list(f, sc, mlex, env);
  } else {
    const auto hn = al_string_downcase(al_str(al_head(f)));
    if (al_equal(hn, "quote") ||
      al_equal(hn, "__xa_vec_lit") ||
      al_equal(hn, "quasiquote") ||
      al_equal(hn, "unquote") ||
      al_equal(hn, "unquote-splicing") ||
      al_equal(hn, "struct") ||
      al_equal(hn, "defstruct") ||
      al_equal(hn, "data") ||
      al_equal(hn, "type") ||
      al_equal(hn, "module") ||
      al_equal(hn, "import") ||
      al_equal(hn, "export")) {
      return xae_mtp_opaque(f, mlex, env);
    } else if (al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) {
      return xae_mtp_let(f, sc, mlex, env);
    } else if (al_equal(hn, "lambda")) {
      return xae_mtp_lambda(f, sc, mlex, env);
    } else if (al_equal(hn, "bind") || al_equal(hn, "mv-let")) {
      return xae_mtp_bind_form(f, sc, mlex, env);
    } else if (al_equal(hn, "if-some") || al_equal(hn, "when-some")) {
      return xae_mtp_some_form(f, al_equal(hn, "if-some"), sc, mlex, env);
    } else if (al_equal(hn, "if-match") || al_equal(hn, "when-match")) {
      return xae_mtp_ifmatch_form(f, al_equal(hn, "if-match"), sc, mlex, env);
    } else if (al_equal(hn, "def") ||
      al_equal(hn, "defun") ||
      al_equal(hn, "def-") ||
      al_equal(hn, "defun-local") ||
      al_equal(hn, "defmacro")) {
      return xae_mtp_def(f, sc, mlex, env);
    } else if (al_equal(hn, "cond")) {
      return al_cons(al_head(f), xae_mtp_cond_cls(al_tail(f), sc, mlex, env, nullptr));
    } else if (al_equal(hn, "case")) {
      if (al_is_pair(al_tail(f))) {
        return al_cons(al_head(f), al_cons(xae_mtp_sub(al_nth(int64_t{1}, f), sc, mlex, env), xae_mtp_case_cls(al_tail(al_tail(f)), sc, mlex, env, nullptr)));
      } else {
        return f;
      }
    } else if (al_equal(hn, "match")) {
      if (al_is_pair(al_tail(f))) {
        return al_cons(al_head(f), al_cons(xae_mtp_sub(al_nth(int64_t{1}, f), sc, mlex, env), xae_mtp_match_cls(al_tail(al_tail(f)), nullptr, sc, mlex, env, nullptr)));
      } else {
        return f;
      }
    } else if (al_equal(hn, "recv-match")) {
      return al_cons(al_head(f), xae_mtp_match_cls(al_tail(f), true, sc, mlex, env, nullptr));
    } else if (al_equal(hn, "if") ||
      al_equal(hn, "and") ||
      al_equal(hn, "or") ||
      al_equal(hn, "progn") ||
      al_equal(hn, "__xa_while") ||
      al_equal(hn, "catch-return") ||
      al_equal(hn, "return-val") ||
      al_equal(hn, "values") ||
      al_equal(hn, "with-arena") ||
      al_equal(hn, "future") ||
      al_equal(hn, "->>")) {
      return al_cons(al_head(f), xae_mtp_list(al_tail(f), sc, mlex, env));
    } else {
      return al_cons(xae_mtp_call_head(al_head(f), sc, env), xae_mtp_list(al_tail(f), sc, mlex, env));
    }
  }
}

/// names a template defines itself (def/defun/defmacro heads at any depth): they belong to the use site
[[nodiscard]] AlVal xae_mtp_def_names(auto stk, auto sc) {
  if (al_is_null(stk)) {
    return sc;
  } else if (al_is_null(al_is_pair(al_head(stk)))) {
    return xae_mtp_def_names(al_tail(stk), sc);
  } else {
    const auto x = al_head(stk);
    const auto hd = al_head(x);
    const auto hn = al_if(al_is_sym(hd), [&]() { return al_string_downcase(al_str(hd)); }, [&]() { return ""; });
    const auto dnm = [&]() -> AlVal {
      if ((al_equal(hn, "def") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun-local") ||
          al_equal(hn, "defmacro")) &&
        al_is_pair(al_tail(x))) {
        return xae_def_hdr_name(al_nth(int64_t{1}, x));
      } else {
        return nullptr;
      }
    }();
    const auto sc2 = al_if((!al_is_null(dnm)), [&]() { return al_put(sc, al_string_downcase(al_str(dnm)), true); }, [&]() { return sc; });
    return xae_mtp_def_names(al_cons(al_head(x), al_cons(al_tail(x), al_tail(stk))), sc2);
  }
}

/// Entry point for hygienic module template rewriting, pre-seeding scope with use-site def names in the template.
[[nodiscard]] AlVal xae_mod_tpl_root(auto form, auto mlex, auto env) {
  return xae_mtp_expr(form, xae_mtp_def_names(al_list(form), AlMap{}), mlex, env);
}

/// Rewrites expressions inside unquote holes within a quasiquoted vector literal.
[[nodiscard]] AlVal xae_mod_rw_qq_vec(auto v, auto i, auto n, auto depth, auto lex, auto env, auto acc) {
  if (i >= n) {
    return al_vec_from_list(al_reverse(acc));
  } else {
    return xae_mod_rw_qq_vec(
      v,
      al_fx_add(i, int64_t{1}),
      n,
      depth,
      lex,
      env,
      al_cons(xae_mod_rw_qq(al_at(v, i), depth, lex, env), acc)
    );
  }
}

/// Non-template quasiquote rewriter that leaves template data untouched and rewrites only depth-0 unquote holes.
[[nodiscard]] AlVal xae_mod_rw_qq(auto form, auto depth, auto lex, auto env) {
  if (al_is_vec(form)) {
    return xae_mod_rw_qq_vec(form, int64_t{0}, al_len(form), depth, lex, env, nullptr);
  } else if (!al_is_pair(form)) {
    return form;
  } else {
    const auto hd = al_head(form);
    const auto tl = al_tail(form);
    if (al_is_sym(hd) &&
      (al_equal(al_string_downcase(al_str(hd)), "unquote") ||
        al_equal(al_string_downcase(al_str(hd)), "unquote-splicing")) &&
      al_is_pair(tl) &&
      al_is_null(al_tail(tl))) {
      if (depth == int64_t{0}) {
        return al_list(hd, xae_mod_rw_expr(al_head(tl), lex, env));
      } else {
        return al_list(hd, xae_mod_rw_qq(al_head(tl), al_fx_sub(depth, int64_t{1}), lex, env));
      }
    } else if (al_is_sym(hd) &&
      al_equal(al_string_downcase(al_str(hd)), "quasiquote") &&
      al_is_pair(tl) &&
      al_is_null(al_tail(tl))) {
      return al_list(hd, xae_mod_rw_qq(al_head(tl), al_fx_add(depth, int64_t{1}), lex, env));
    } else {
      return al_cons(xae_mod_rw_qq(hd, depth, lex, env), xae_mod_rw_qq(tl, depth, lex, env));
    }
  }
}

/// macro-time code (a defmacro body, a macro-time helper copy) calls a flowing module helper through its
/// macro-time copy `<mod>/__xa_mh_<name>`; the helper's own run-time definition is never altered
[[nodiscard]] AlVal xae_mod_rw_csym(auto s, auto lex, auto env, auto callp) {
  const auto r = xae_mod_rw_sym(s, lex, nullptr, env);
  if (al_truthy(callp) &&
    (al_len(env) > int64_t{10}) &&
    (!al_is_null(al_at_c<7>(env))) &&
    (!al_is_null(al_at_c<0>(env))) &&
    al_is_sym(s) &&
    (!al_is_null(s))) {
    const auto nm = al_string_downcase(al_str(s));
    if ((!(al_has(lex, nm))) &&
      al_has(al_at_c<10>(env), nm) &&
      al_equal(al_string_downcase(al_str(r)), al_cat(al_at_c<0>(env), "/", nm))) {
      return al_sym(al_cat(al_at_c<0>(env), "/__xa_mh_", nm));
    } else {
      return r;
    }
  } else {
    return r;
  }
}

/// A let-shaped datum is rewritten as a binding form only if every entry is (lhs rhs).
[[nodiscard]] AlVal xae_mod_bnds_pair_list_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (!al_is_pair(xs)) {
    return nullptr;
  } else {
    const auto b = al_head(xs);
    return al_and(
      al_is_pair(b),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(al_tail(b)),
          [&]() -> AlVal {
            return al_and(
              al_is_null(al_tail(al_tail(b))),
              [&]() -> AlVal {
                return xae_mod_bnds_pair_list_p(al_tail(xs));
              }
            );
          }
        );
      }
    );
  }
}

/// Clause walkers require a proper list of nonempty proper clauses, not raw macro data.
[[nodiscard]] AlVal xae_mod_all_proper_pairs_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (!al_is_pair(xs)) {
    return nullptr;
  } else if (al_is_pair(al_head(xs)) && al_truthy(xae_proper_list_p(al_head(xs)))) {
    return xae_mod_all_proper_pairs_p(al_tail(xs));
  } else {
    return nullptr;
  }
}

/// Rewrites module expressions without applying special-form walkers to opaque macro arguments.
[[nodiscard]] AlVal xae_mod_rw_expr(auto expr, auto lex, auto env) {
  if (!al_is_pair(expr)) {
    if (al_is_sym(expr)) {
      return xae_mod_rw_csym(expr, lex, env, true);
    } else {
      return expr;
    }
  } else if (!al_truthy(xae_proper_list_p(al_tail(expr)))) {
    return expr;
  } else {
    const auto hd = al_head(expr);
    const auto args = al_tail(expr);
    if (!al_is_sym(hd)) {
      return xae_mod_rw_exprs(expr, lex, env);
    } else {
      const auto hn = al_string_downcase(al_str(hd));
      if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
        if (al_equal(hn, "quote") &&
          (al_len(env) > int64_t{7}) &&
          (!al_is_null(al_at_c<7>(env))) &&
          al_is_pair(args) &&
          xae_mfl_memq(expr, al_at_c<8>(env))) {
          return al_list(hd, xae_mtp_sym(al_head(args), AlMap{}, env));
        } else {
          return expr;
        }
      } else if (al_equal(hn, "quasiquote")) {
        if (!(al_is_pair(args) && al_is_null(al_tail(args)))) {
          return xae_raise("Malformed quasiquote: expects 1 argument");
        } else {
          return al_list(
            hd,
            [&]() -> AlVal {
              if ((al_len(env) > int64_t{7}) &&
                (!al_is_null(al_at_c<7>(env))) &&
                xae_mfl_memq(expr, al_at_c<8>(env))) {
                return xae_mod_tpl_root(al_head(args), lex, env);
              } else {
                return xae_mod_rw_qq(al_head(args), int64_t{0}, lex, env);
              }
            }()
          );
        }
      } else if (al_equal(hn, "module")) {
        return xae_raise("Module error: module must be at top level");
      } else if (al_equal(hn, "import")) {
        return xae_raise("Module error: (import ...) is only allowed at top level or inside (module ...)");
      } else if ((al_equal(hn, "let") || al_equal(hn, "par-let") || al_equal(hn, "let*")) &&
        al_is_pair(args) &&
        al_truthy(xae_mod_bnds_pair_list_p(al_head(args)))) {
        const auto br = xae_mod_rw_let_bnds(al_head(args), lex, lex, al_equal(hn, "let*"), env, nullptr);
        const auto rbnds = al_head(br);
        const auto blex = al_tail(br);
        return al_cons(hd, al_cons(rbnds, xae_mod_rw_exprs(al_tail(args), blex, env)));
      } else if ((al_equal(hn, "mv-let") || al_equal(hn, "bind")) &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args)) &&
        al_truthy(xae_proper_list_p(al_head(args)))) {
        const auto pr = xae_mod_rw_params(al_head(args), lex, env);
        const auto nbnds = al_head(pr);
        const auto nlex = al_tail(pr);
        return al_cons(hd, al_cons(nbnds, al_cons(xae_mod_rw_expr(al_head(al_tail(args)), lex, env), xae_mod_rw_exprs(al_tail(al_tail(args)), nlex, env))));
      } else if (al_equal(hn, "lambda") && al_is_pair(args) && al_truthy(xae_proper_list_p(al_head(args)))) {
        const auto pr = xae_mod_rw_params(al_head(args), lex, env);
        const auto nparams = al_head(pr);
        const auto nlex = al_tail(pr);
        const auto after = al_tail(args);
        const auto hasret = (al_is_pair(after) &&
          al_is_sym(al_head(after)) &&
          al_equal(al_string_downcase(al_str(al_head(after))), "->") &&
          al_is_pair(al_tail(after)));
        if (al_truthy(hasret)) {
          const auto nret = xae_mod_rw_ret_sig(al_head(al_tail(after)), nlex, env);
          return al_cons(hd, al_cons(nparams, al_cons(al_head(after), al_cons(nret, xae_mod_rw_exprs(al_tail(al_tail(after)), nlex, env)))));
        } else {
          return al_cons(hd, al_cons(nparams, xae_mod_rw_exprs(after, nlex, env)));
        }
      } else if (al_equal(hn, "case") &&
        al_is_pair(args) &&
        al_truthy(xae_mod_all_proper_pairs_p(al_tail(args)))) {
        return al_cons(hd, al_cons(xae_mod_rw_expr(al_head(args), lex, env), xae_mod_rw_case_cls(al_tail(args), lex, env, nullptr)));
      } else if (al_equal(hn, "cond") && al_truthy(xae_mod_all_proper_pairs_p(args))) {
        return al_cons(hd, xae_mod_rw_cond_cls(args, lex, env, nullptr));
      } else if (al_equal(hn, "match") &&
        al_is_pair(args) &&
        al_truthy(xae_mod_all_proper_pairs_p(al_tail(args)))) {
        return al_cons(hd, al_cons(xae_mod_rw_expr(al_head(args), lex, env), xae_mod_rw_match_cls(al_tail(args), nullptr, lex, env, nullptr)));
      } else if (al_equal(hn, "recv-match") && al_truthy(xae_mod_all_proper_pairs_p(args))) {
        return al_cons(hd, xae_mod_rw_match_cls(args, true, lex, env, nullptr));
      } else if ((al_equal(hn, "if-some") || al_equal(hn, "when-some")) &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args))) {
        return xae_t18_mod_rw_some(hd, hn, args, lex, env);
      } else if ((al_equal(hn, "if-match") || al_equal(hn, "when-match")) &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args)) &&
        al_is_pair(al_tail(al_tail(args)))) {
        return xae_t18_mod_rw_ifmatch(hd, hn, args, lex, env);
      } else if (al_equal(hn, "pack-dyn")) {
        return xae_t18b_mod_rw_pack_dyn(hd, args, lex, env);
      } else if (al_equal(hn, "if") ||
        al_equal(hn, "and") ||
        al_equal(hn, "or") ||
        al_equal(hn, "progn") ||
        al_equal(hn, "catch-return") ||
        al_equal(hn, "return-val") ||
        al_equal(hn, "values") ||
        al_equal(hn, "with-arena") ||
        al_equal(hn, "future") ||
        al_equal(hn, "->>") ||
        al_equal(hn, "let") ||
        al_equal(hn, "let*") ||
        al_equal(hn, "par-let") ||
        al_equal(hn, "mv-let") ||
        al_equal(hn, "bind") ||
        al_equal(hn, "lambda") ||
        al_equal(hn, "case") ||
        al_equal(hn, "cond") ||
        al_equal(hn, "match") ||
        al_equal(hn, "recv-match") ||
        al_equal(hn, "if-some") ||
        al_equal(hn, "when-some") ||
        al_equal(hn, "if-match") ||
        al_equal(hn, "when-match")) {
        return al_cons(hd, xae_mod_rw_exprs(args, lex, env));
      } else if (al_equal(hn, "setq") || al_equal(hn, "defvar") || al_equal(hn, "while")) {
        return xae_raise(al_cat("Pure error: Alien is strictly pure; ", hn, " is not supported"));
      } else {
        const auto nhd = xae_mod_rw_csym(hd, lex, env, xae_mfl_memq(expr, al_at_c<8>(env)));
        return al_cons(nhd, xae_mod_rw_exprs(args, lex, env));
      }
    }
  }
}

/// Tail-recursively applies xae-mod-rw-expr across a list of expressions.
[[nodiscard]] AlVal xae_mod_rw_exprs_loop(auto xs, auto lex, auto env, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xae_mod_rw_exprs_loop(
      al_tail(xs),
      lex,
      env,
      al_cons(xae_mod_rw_expr(al_head(xs), lex, env), acc)
    );
  }
}

/// Rewrites a list of module expressions under the current lexical shadowing map.
[[nodiscard]] AlVal xae_mod_rw_exprs(auto xs, auto lex, auto env) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    return xae_mod_rw_exprs_loop(xs, lex, env, nullptr);
  }
}

/// Merges local module type arities with exported types brought in via unqualified imports.
[[nodiscard]] XaeStrIntMap xae_mod_all_types_map(std::vector<AlVal> env) {
  const auto typmap = al_at_c<2>(env);
  const auto unqual = al_at_c<4>(env);
  const auto modmap = al_at_c<6>(env);
  return xae_mod_collect_typs_unqual(al_map_keys(unqual), unqual, modmap, typmap);
}

/// Populates a type-arity map with every unqualified-imported symbol that names an exported struct or data type.
[[nodiscard]] XaeStrIntMap xae_mod_collect_typs_unqual(XaeStrList ks, std::unordered_map<std::string, XaeStrPair> unqual, std::unordered_map<std::string, std::vector<AlVal>> modmap, XaeStrIntMap acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    const auto tmod = al_head(al_get(unqual, k));
    if (al_truthy(xae_mod_is_exported_type_p(tmod, k, modmap))) {
      const auto mrec = al_get(modmap, tmod);
      const auto ar0 = al_if(al_is_null(mrec), [&]() { return int64_t{0}; }, [&]() { return al_get(al_at_c<2>(mrec), k); });
      const auto ar = al_if(al_is_int(ar0), [&]() { return ar0; }, [&]() { return int64_t{0}; });
      return xae_mod_collect_typs_unqual(al_tail(ks), unqual, modmap, al_put(acc, k, ar));
    } else {
      return xae_mod_collect_typs_unqual(al_tail(ks), unqual, modmap, acc);
    }
  }
}

/// Resolves the generic parameter arity of a local or alias/module-qualified type name.
[[nodiscard]] AlVal xae_mod_lookup_type_arity(auto hs, auto typs, auto aliases, auto modmap) {
  const auto sl = xae_mod_last_slash(hs, int64_t{0}, int64_t{-1});
  if ((sl > int64_t{0}) && (al_fx_add(sl, int64_t{1}) < al_len(hs))) {
    const auto pfx = al_sub(hs, int64_t{0}, sl);
    const auto mem = al_sub(hs, al_fx_add(sl, int64_t{1}), al_len(hs));
    const auto ah = al_if(al_is_null(aliases), [&]() { return nullptr; }, [&]() { return al_get(aliases, pfx); });
    const auto tm = al_if(al_is_null(ah), [&]() { return pfx; }, [&]() { return al_at_c<0>(ah); });
    const auto mrec = al_if(al_is_null(modmap), [&]() { return nullptr; }, [&]() { return al_get(modmap, tm); });
    if (al_is_null(mrec)) {
      return nullptr;
    } else {
      return al_get(al_at_c<2>(mrec), mem);
    }
  } else {
    return al_get(typs, hs);
  }
}

/// Checks that every argument in a module-level compound type expression is a valid type expression.
[[nodiscard]] AlVal xae_mod_type_expr_list_p(auto xs, auto typs, auto aliases, auto modmap, auto tpset) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs) &&
    al_truthy(xae_mod_type_expr_p(al_head(xs), typs, aliases, modmap, tpset))) {
    return xae_mod_type_expr_list_p(al_tail(xs), typs, aliases, modmap, tpset);
  } else {
    return nullptr;
  }
}

/// Module-pass predicate distinguishing valid type expressions from return-type refinement pairs (T pred).
[[nodiscard]] AlVal xae_mod_type_expr_p(auto expr, auto typs, auto aliases, auto modmap, auto tpset) {
  if (al_is_sym(expr)) {
    const auto ls = al_if(al_truthy(xae_t21a_sym_amp_p(expr)), [&]() { return al_sub(al_string_downcase(al_str(expr)), int64_t{1}, al_len(al_str(expr))); }, [&]() { return xae_unbang_type_str(expr); });
    return al_or(
      xae_atomic_type_sym_p(expr),
      [&]() -> AlVal {
        return al_or(
          al_and(xae_sym_bang_p(expr), [&]() -> AlVal { return xae_type_fbip_base_p(ls); }),
          [&]() -> AlVal {
            return al_or(
              al_has(tpset, al_string_downcase(al_str(expr))),
              [&]() -> AlVal {
                return [&]() -> AlVal {
                  const auto ar = xae_mod_lookup_type_arity(ls, typs, aliases, modmap);
                  return ((!al_is_null(ar)) && (ar == int64_t{0}));
                }();
              }
            );
          }
        );
      }
    );
  } else if (al_truthy(xae_t12_quote_type_p(expr))) {
    return (!al_is_null(xae_t12_singleton_name(expr)));
  } else if (al_truthy(xae_t12_refine_shape_p(expr)) &&
    al_truthy(xae_t12_mod_refine_base_arity_p(al_head(expr), typs, aliases, modmap, tpset))) {
    return true;
  } else if (al_is_pair(expr) &&
    (xae_proper_list_len_loop(expr, int64_t{0}) >= int64_t{0}) &&
    al_is_sym(al_head(expr)) &&
    (!al_is_null(al_head(expr))) &&
    (!(al_eq(al_head(expr), true)))) {
    const auto hd = al_head(expr);
    const auto args = al_tail(expr);
    const auto raw_s = al_string_downcase(al_str(hd));
    const auto is_bang = xae_sym_bang_p(hd);
    const auto s = xae_unbang_type_str(hd);
    const auto n = xae_proper_list_len_loop(args, int64_t{0});
    if (al_truthy(xae_t15_record_head_p(s))) {
      return true;
    } else if (al_equal(s, "dyn")) {
      return (n == int64_t{1});
    } else if (al_truthy(is_bang) && al_equal(s, "vec")) {
      return al_and(
        al_or(
          (n == int64_t{1}),
          [&]() -> AlVal {
            return al_and(
              (n == int64_t{2}),
              [&]() -> AlVal {
                return xae_vec_len_ok_p(al_head(al_tail(args)));
              }
            );
          }
        ),
        [&]() -> AlVal {
          return xae_mod_type_expr_p(al_head(args), typs, aliases, modmap, tpset);
        }
      );
    } else if (al_truthy(is_bang) && al_equal(s, "map")) {
      return al_and(
        (n == int64_t{2}),
        [&]() -> AlVal {
          return xae_mod_type_expr_list_p(args, typs, aliases, modmap, tpset);
        }
      );
    } else if (al_truthy(is_bang) && al_truthy(xae_typed_vec_head_p(s))) {
      return al_and((n == int64_t{1}), [&]() -> AlVal { return xae_vec_len_ok_p(al_head(args)); });
    } else if ((al_truthy(is_bang) || al_truthy(xae_t21a_sym_amp_p(hd))) &&
      al_truthy([&]() -> AlVal {
        const auto ar = xae_mod_lookup_type_arity(
          al_sub(raw_s, int64_t{1}, al_len(raw_s)),
          typs,
          aliases,
          modmap
        );
        return ((!al_is_null(ar)) && (ar > int64_t{0}) && (n == ar));
      }())) {
      return xae_mod_type_expr_list_p(args, typs, aliases, modmap, tpset);
    } else if (al_truthy(is_bang)) {
      return nullptr;
    } else if (al_equal(s, "vec")) {
      return al_and(
        al_or(
          (n == int64_t{1}),
          [&]() -> AlVal {
            return al_and(
              (n == int64_t{2}),
              [&]() -> AlVal {
                return xae_vec_len_ok_p(al_head(al_tail(args)));
              }
            );
          }
        ),
        [&]() -> AlVal {
          return xae_mod_type_expr_p(al_head(args), typs, aliases, modmap, tpset);
        }
      );
    } else if (al_truthy(xae_typed_vec_head_p(s))) {
      return al_and((n == int64_t{1}), [&]() -> AlVal { return xae_vec_len_ok_p(al_head(args)); });
    } else if (al_equal(s, "list") || al_equal(s, "pvec") || al_equal(s, "?") || al_equal(s, "future")) {
      return al_and(
        (n == int64_t{1}),
        [&]() -> AlVal {
          return xae_mod_type_expr_p(al_head(args), typs, aliases, modmap, tpset);
        }
      );
    } else if (al_equal(s, "map") || al_equal(s, "pair")) {
      return al_and(
        (n == int64_t{2}),
        [&]() -> AlVal {
          return xae_mod_type_expr_list_p(args, typs, aliases, modmap, tpset);
        }
      );
    } else if (al_equal(s, "values") || al_equal(s, "tuple")) {
      return al_and(
        (n >= int64_t{1}),
        [&]() -> AlVal {
          return xae_mod_type_expr_list_p(args, typs, aliases, modmap, tpset);
        }
      );
    } else if (al_equal(s, "struct")) {
      return al_and(
        (n == int64_t{1}),
        [&]() -> AlVal {
          return xae_mod_type_expr_p(al_head(args), typs, aliases, modmap, tpset);
        }
      );
    } else if (al_equal(s, "fn") || al_equal(s, "function")) {
      return al_and(
        al_or(
          (n == int64_t{2}),
          [&]() -> AlVal {
            return al_and(
              (n == int64_t{3}),
              [&]() -> AlVal {
                return xae_fn_eff_shape_p(al_nth(int64_t{2}, args));
              }
            );
          }
        ),
        [&]() -> AlVal {
          return al_and(
            (xae_proper_list_len_loop(al_head(args), int64_t{0}) >= int64_t{0}),
            [&]() -> AlVal {
              return al_and(
                xae_mod_type_expr_list_p(al_head(args), typs, aliases, modmap, tpset),
                [&]() -> AlVal {
                  return xae_mod_type_expr_p(al_head(al_tail(args)), typs, aliases, modmap, tpset);
                }
              );
            }
          );
        }
      );
    } else {
      const auto ar = xae_mod_lookup_type_arity(raw_s, typs, aliases, modmap);
      return al_and(
        (!al_is_null(ar)),
        [&]() -> AlVal {
          return al_and(
            (ar > int64_t{0}),
            [&]() -> AlVal {
              return al_and(
                (n == ar),
                [&]() -> AlVal {
                  return xae_mod_type_expr_list_p(args, typs, aliases, modmap, tpset);
                }
              );
            }
          );
        }
      );
    }
  } else {
    return nullptr;
  }
}

/// Rewrites a function's -> return type and optional refinement predicate (binding result in scope). A compound head
/// (an inline spec, `(? spec)`) heads no type application, so `(T pred)` with one and a predicate-shaped `pred` (a call
/// form, never a quoted datum, or a `result` that no type parameter or 0-arity type hides) is a refinement whose head
/// keeps the parameters and `result` in scope too, as the compiler's `xa-mod-rw-ret-sig` reads it: qualified with an
/// empty scope, a parameter `lim` read by `-> ((i64 p (funcall lim p)) (< result 10))` became the module helper `m/lim`.
/// A record return keeps that scope for its field specs (`xae-mod-rw-type-lex`), and so does a container return, whose
/// element specs read `lim` in `-> (vec (i64 p (funcall lim p)))`; a container whose element types reach a spec
/// (`xae-t12-mod-ctr-spec-p`) is that type even when the spec reads `result`: as a predicate, `(i64 p (> p (len result)))`
/// had its binder `p` qualified like a module helper.
[[nodiscard]] AlVal xae_mod_rw_ret_sig(auto rawret, auto lex, auto env) {
  const auto typs = xae_mod_all_types_map(al_narrow<std::vector<AlVal>>(env));
  const auto aliases = al_at_c<5>(env);
  const auto modmap = al_at_c<6>(env);
  const auto tpset = xae_mod_env_tpset(env);
  if (al_is_pair(rawret) && (xae_proper_list_len_loop(rawret, int64_t{0}) == int64_t{2})) {
    const auto t0 = al_head(rawret);
    const auto p0 = al_head(al_tail(rawret));
    const auto res_tp = al_has(tpset, "result");
    const auto res_ty = [&]() -> AlVal {
      const auto ar = xae_mod_lookup_type_arity("result", typs, aliases, modmap);
      return ((!al_is_null(ar)) && (ar == int64_t{0}));
    }();
    const auto t0_non_atomic = al_and(
      al_is_sym(t0),
      [&]() -> AlVal {
        return al_and(
          (!al_is_null(t0)),
          [&]() -> AlVal {
            return [&]() -> AlVal {
              const auto ts = al_string_downcase(al_str(t0));
              return al_or(
                al_equal(ts, "values"),
                [&]() -> AlVal {
                  return al_or(
                    al_equal(ts, "fn"),
                    [&]() -> AlVal {
                      return al_or(
                        al_equal(ts, "function"),
                        [&]() -> AlVal {
                          return al_or(
                            al_equal(ts, "struct"),
                            [&]() -> AlVal {
                              return al_or(
                                al_equal(ts, "dyn"),
                                [&]() -> AlVal {
                                  return al_or(
                                    al_equal(ts, "?"),
                                    [&]() -> AlVal {
                                      return al_or(al_equal(ts, "tuple"), [&]() -> AlVal { return xae_t15_record_head_p(ts); });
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
    const auto has_res = al_and((!al_truthy(res_tp)), [&]() -> AlVal { return xae_ret_mentions_result_p(p0); });
    if (al_is_pair(t0) &&
      ((al_is_pair(p0) && (!al_truthy(xae_t12_quote_type_p(p0)))) ||
        (al_eq(p0, al_sym("result")) && (!al_truthy(res_tp)) && (!al_truthy(res_ty))))) {
      return al_list(
        xae_mod_rw_type_lex(t0, tpset, env, al_put(lex, "result", true)),
        xae_mod_rw_expr(p0, al_put(lex, "result", true), env)
      );
    } else if ((!al_truthy(res_tp)) &&
      (!al_truthy(res_ty)) &&
      (!al_truthy(t0_non_atomic)) &&
      al_eq(p0, al_sym("result"))) {
      return al_list(
        xae_mod_rw_type(t0, tpset, env),
        xae_mod_rw_expr(p0, al_put(lex, "result", true), env)
      );
    } else if (!al_is_pair(p0)) {
      return xae_mod_rw_type(rawret, tpset, env);
    } else if (al_is_sym(t0) && (!al_is_null(t0))) {
      const auto ts = al_string_downcase(al_str(t0));
      if (al_equal(ts, "values") || al_equal(ts, "?") || al_truthy(xae_t15_record_head_p(ts))) {
        return xae_mod_rw_type_lex(rawret, tpset, env, al_put(lex, "result", true));
      } else if (al_equal(ts, "fn") ||
        al_equal(ts, "function") ||
        al_equal(ts, "struct") ||
        al_equal(ts, "dyn") ||
        al_equal(ts, "tuple")) {
        return xae_mod_rw_type(rawret, tpset, env);
      } else if (al_equal(ts, "list") ||
        al_equal(ts, "vec") ||
        al_equal(ts, "pvec") ||
        al_equal(ts, "!vec") ||
        al_equal(ts, "map") ||
        al_equal(ts, "!map") ||
        al_equal(ts, "pair") ||
        al_equal(ts, "future")) {
        if ((al_truthy(has_res) || al_truthy(xae_ret_pred_head_p(p0))) &&
          (!(al_truthy(xae_t12_mod_ctr_spec_p(rawret, tpset, env))))) {
          return al_list(
            xae_mod_rw_type(t0, tpset, env),
            xae_mod_rw_expr(p0, al_put(lex, "result", true), env)
          );
        } else {
          return xae_mod_rw_type_lex(rawret, tpset, env, al_put(lex, "result", true));
        }
      } else {
        const auto ar = xae_mod_lookup_type_arity(ts, typs, aliases, modmap);
        if ((!al_is_null(ar)) && (ar > int64_t{0})) {
          if ((ar == int64_t{1}) &&
            (!al_truthy(has_res)) &&
            al_truthy(xae_mod_type_expr_p(p0, typs, aliases, modmap, tpset))) {
            return xae_mod_rw_type(rawret, tpset, env);
          } else if (al_truthy(has_res)) {
            return al_list(
              xae_mod_rw_type(t0, tpset, env),
              xae_mod_rw_expr(p0, al_put(lex, "result", true), env)
            );
          } else {
            return xae_mod_rw_type(rawret, tpset, env);
          }
        } else if (al_truthy(xae_mod_type_expr_p(rawret, typs, aliases, modmap, tpset))) {
          return xae_mod_rw_type(rawret, tpset, env);
        } else {
          return al_list(
            xae_mod_rw_type(t0, tpset, env),
            xae_mod_rw_expr(p0, al_put(lex, "result", true), env)
          );
        }
      }
    } else {
      return al_list(
        xae_mod_rw_type(t0, tpset, env),
        xae_mod_rw_expr(p0, al_put(lex, "result", true), env)
      );
    }
  } else {
    return xae_mod_rw_type_lex(rawret, tpset, env, al_put(lex, "result", true));
  }
}

/// Rewrites leading requires/decreases/ensures contract clauses (binding result in ensures) followed by body forms.
[[nodiscard]] AlVal xae_mod_rw_contracts_body(auto xs, auto lex, auto env, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(xs);
    if (al_is_pair(f) && al_is_sym(al_head(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "ensures")) {
        return xae_mod_rw_contracts_body(
          al_tail(xs),
          lex,
          env,
          al_cons(al_cons(al_head(f), xae_mod_rw_exprs(al_tail(f), al_put(lex, "result", true), env)), acc)
        );
      } else if (al_equal(hn, "requires") || al_equal(hn, "decreases")) {
        return xae_mod_rw_contracts_body(
          al_tail(xs),
          lex,
          env,
          al_cons(al_cons(al_head(f), xae_mod_rw_exprs(al_tail(f), lex, env)), acc)
        );
      } else {
        return al_append(al_reverse(acc), xae_mod_rw_exprs(xs, lex, env));
      }
    } else {
      return al_append(al_reverse(acc), xae_mod_rw_exprs(xs, lex, env));
    }
  }
}

/// the same environment in macro-time mode: templates are qualified and flowing helpers are called through their copies
[[nodiscard]] AlVal xae_mod_env_mt(auto env) {
  return std::vector<AlVal>{
    al_at_c<0>(env),
    al_at_c<1>(env),
    al_at_c<2>(env),
    al_at_c<3>(env),
    al_at_c<4>(env),
    al_at_c<5>(env),
    al_at_c<6>(env),
    true,
    al_at_c<8>(env),
    al_at_c<9>(env),
    al_at_c<10>(env),
    xae_mod_env_tpset(env),
    al_vec_get_or(env, int64_t{12}, AlMap{}),
  };
}

/// names of the module's function definitions that some flowing position names (they get a macro-time copy)
[[nodiscard]] AlVal xae_mfl_copyset(auto forms, auto fv, auto acc) {
  if (!al_is_pair(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    return xae_mfl_copyset(
      al_tail(forms),
      fv,
      [&]() -> AlVal {
        const auto dnm = [&]() -> AlVal {
          if (al_is_pair(f) &&
            al_is_sym(al_head(f)) &&
            al_is_pair(al_tail(f)) &&
            al_is_pair(al_tail(al_tail(f))) &&
            al_truthy([&]() -> AlVal {
              const auto hn = al_string_downcase(al_str(al_head(f)));
              return (al_equal(hn, "def") ||
                al_equal(hn, "defun") ||
                al_equal(hn, "def-") ||
                al_equal(hn, "defun-local"));
            }())) {
            return xae_def_hdr_name(al_head(al_tail(f)));
          } else {
            return nullptr;
          }
        }();
        if ((!al_is_null(dnm)) && al_has(fv, al_string_downcase(al_str(dnm)))) {
          return al_put(acc, al_string_downcase(al_str(dnm)), true);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Rewrites a def/defun/def-/defun-local definition, qualifying its name, params, return sig, contracts, and body.
[[nodiscard]] AlVal xae_mod_rw_def_form(auto f, auto env) {
  const auto curmod = al_at_c<0>(env);
  const auto hdr = al_head(al_tail(f));
  const auto hinfo = xae_parse_fn_hdr(hdr);
  const auto fnm = al_at_c<0>(hinfo);
  const auto tpset = al_at_c<2>(hinfo);
  const auto nfnm = al_if(al_is_null(curmod), [&]() { return fnm; }, [&]() { return al_sym(al_cat(curmod, "/", al_string_downcase(al_str(fnm)))); });
  const auto nhdr = al_if(al_is_pair(hdr), [&]() { return al_cons(nfnm, al_tail(xae_mod_rw_def_hdr_cons(hdr, env))); }, [&]() { return nfnm; });
  const auto env1 = xae_mod_env_with_tpset(env, tpset);
  const auto pr = xae_mod_rw_params(al_nth(int64_t{2}, f), AlMap{}, env1);
  const auto nparams = al_head(pr);
  const auto lex0 = al_tail(pr);
  const auto after = al_tail(al_tail(al_tail(f)));
  const auto hasret = (al_is_pair(after) &&
    al_is_sym(al_head(after)) &&
    al_equal(al_string_downcase(al_str(al_head(after))), "->"));
  const auto nret = al_if(al_truthy(hasret), [&]() { return xae_mod_rw_ret_sig(al_head(al_tail(after)), lex0, env1); }, [&]() { return nullptr; });
  const auto after1 = al_if(al_truthy(hasret), [&]() { return al_tail(al_tail(after)); }, [&]() { return after; });
  const auto hascap = al_and(
    al_is_pair(after1),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(al_tail(after1)),
        [&]() -> AlVal {
          return al_or(
            xae_sym_bang_p(al_head(after1)),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(al_head(after1)),
                [&]() -> AlVal {
                  return xae_sym_bang_p(al_head(al_head(after1)));
                }
              );
            }
          );
        }
      );
    }
  );
  const auto rawcap = al_if(al_truthy(hascap), [&]() { return al_head(after1); }, [&]() { return nullptr; });
  const auto rem = al_if(al_truthy(hascap), [&]() { return al_tail(after1); }, [&]() { return after1; });
  const auto nbody = xae_mod_rw_contracts_body(rem, lex0, env1, nullptr);
  const auto withcap = al_if(al_truthy(hascap), [&]() { return al_cons(rawcap, nbody); }, [&]() { return nbody; });
  const auto nrest = al_if(al_truthy(hasret), [&]() { return al_cons(al_sym("->"), al_cons(nret, withcap)); }, [&]() { return withcap; });
  return al_cons(al_head(f), al_cons(nhdr, al_cons(nparams, nrest)));
}

/// Rewrites field type annotations inside a module struct or ADT variant declaration, keeping extra spec elements and an
/// improper tail verbatim so the expanded declaration is still rejected exactly as it would be at top level.
[[nodiscard]] AlVal xae_mod_rw_struct_fields(auto fields, auto tpset, auto env, auto acc) {
  if (al_is_null(fields)) {
    return al_reverse(acc);
  } else if (!al_is_pair(fields)) {
    return xae_rev_onto(acc, fields);
  } else {
    const auto sp = al_head(fields);
    if (al_is_pair(sp) && al_is_pair(al_tail(sp))) {
      return xae_mod_rw_struct_fields(
        al_tail(fields),
        tpset,
        env,
        al_cons(al_cons(al_head(sp), al_cons(xae_mod_rw_type_lex(al_head(al_tail(sp)), tpset, env, xae_t12_field_lex(sp)), xae_t12_mod_rw_field_tail(sp, env))), acc)
      );
    } else {
      return xae_mod_rw_struct_fields(al_tail(fields), tpset, env, al_cons(sp, acc));
    }
  }
}

/// Prepends the reversed accumulator onto tail (restoring source order before an improper tail).
[[nodiscard]] AlVal xae_rev_onto(auto acc, auto tail) {
  if (al_is_pair(acc)) {
    return xae_rev_onto(al_tail(acc), al_cons(al_head(acc), tail));
  } else {
    return tail;
  }
}

/// Auto-promotes bare-symbol field specs naming a 0-arity module/imported/outer type, in-scope value generic
/// type parameter, or nullary builtin value type to `(<low> <Type>)` before module qualification, preserving
/// improper tails verbatim so malformed field lists stay rejected.
[[nodiscard]] AlVal xae_mod_promote_fields(auto fields, auto typs, auto tpset, auto acc) {
  if (al_is_null(fields)) {
    return al_reverse(acc);
  } else if (!al_is_pair(fields)) {
    return xae_rev_onto(acc, fields);
  } else {
    const auto sp = al_head(fields);
    const auto bare = (al_is_sym(sp) && (!al_is_null(sp)) && (!(al_eq(sp, true))));
    if (al_is_null(bare)) {
      return xae_mod_promote_fields(al_tail(fields), typs, tpset, al_cons(sp, acc));
    } else {
      const auto fnm = al_string_downcase(al_str(sp));
      const auto ar = al_get(typs, fnm);
      const auto prom = [&]() -> AlVal {
        if (al_is_int(ar)) {
          return (ar == int64_t{0});
        } else if (al_has(tpset, fnm) && (al_len(fnm) > int64_t{0}) && (!(al_at_c<0>(fnm) == int64_t{33}))) {
          return true;
        } else {
          return xae_promotable_builtin_p(sp);
        }
      }();
      return xae_mod_promote_fields(
        al_tail(fields),
        typs,
        tpset,
        al_cons(al_if(al_truthy(prom), [&]() { return al_list(al_sym(fnm), sp); }, [&]() { return sp; }), acc)
      );
    }
  }
}

/// Rewrites ADT variant constructors and field types, auto-promoting bare 0-arity type fields before qualifying
/// variant names and field types, and keeping malformed variants and improper tails verbatim.
[[nodiscard]] AlVal xae_mod_rw_data_vars(auto vars, auto curmod, auto typs, auto tpset, auto env, auto acc) {
  if (al_is_null(vars)) {
    return al_reverse(acc);
  } else if (!al_is_pair(vars)) {
    return xae_rev_onto(acc, vars);
  } else {
    const auto v = al_head(vars);
    if (al_is_sym(v)) {
      const auto vn = al_string_downcase(al_str(v));
      const auto nv = al_if(al_is_null(curmod), [&]() { return v; }, [&]() { return al_sym(al_cat(curmod, "/", vn)); });
      return xae_mod_rw_data_vars(al_tail(vars), curmod, typs, tpset, env, al_cons(nv, acc));
    } else if (al_is_pair(v)) {
      const auto vn = al_string_downcase(al_str(al_head(v)));
      const auto nv = al_if(al_is_null(curmod), [&]() { return al_head(v); }, [&]() { return al_sym(al_cat(curmod, "/", vn)); });
      const auto fspecs = xae_mod_promote_fields(al_tail(v), typs, tpset, nullptr);
      const auto rfs = xae_mod_rw_struct_fields(fspecs, tpset, env, nullptr);
      return xae_mod_rw_data_vars(
        al_tail(vars),
        curmod,
        typs,
        tpset,
        env,
        al_cons(al_cons(nv, rfs), acc)
      );
    } else {
      return xae_mod_rw_data_vars(al_tail(vars), curmod, typs, tpset, env, al_cons(v, acc));
    }
  }
}

/// Qualifies a bare or generic struct/data header type name with the enclosing module prefix.
[[nodiscard]] AlVal xae_mod_rw_top_hdr(auto hdr, auto curmod) {
  if (al_is_null(curmod)) {
    return hdr;
  } else if (al_is_sym(hdr)) {
    return al_sym(al_cat(curmod, "/", al_string_downcase(al_str(hdr))));
  } else {
    return al_cons(al_sym(al_cat(curmod, "/", al_string_downcase(al_str(al_head(hdr))))), al_tail(hdr));
  }
}

/// the macro-time copy of a flowing helper definition: same source, qualified templates, copy-calling, fresh name
[[nodiscard]] AlVal xae_mod_rw_def_copy(auto f, auto env) {
  const auto curmod = al_at_c<0>(env);
  const auto hdr = al_head(al_tail(f));
  const auto fnm = xae_def_hdr_name(hdr);
  const auto lowfn = al_if(al_is_null(fnm), [&]() { return ""; }, [&]() { return al_string_downcase(al_str(fnm)); });
  if ((!al_is_null(curmod)) &&
    (!al_is_null(fnm)) &&
    (al_len(env) > int64_t{10}) &&
    al_has(al_at_c<10>(env), lowfn)) {
    const auto mhsym = al_sym(al_cat("__xa_mh_", lowfn));
    const auto mhhdr = al_if(al_is_pair(hdr), [&]() { return al_cons(mhsym, al_tail(hdr)); }, [&]() { return mhsym; });
    const auto cf = xae_mod_rw_def_form(
      al_cons(al_head(f), al_cons(mhhdr, al_tail(al_tail(f)))),
      xae_mod_env_mt(env)
    );
    return al_cons(al_sym("defun-local"), al_tail(cf));
  } else {
    return nullptr;
  }
}

/// Qualifies a trait binder or a method of the named trait under the declaring module.
/// Rejects a source slash rather than letting a binder claim another module's name.
// local
[[nodiscard]] AlSym xae_mod_qualify_trait_binder(AlSym s, auto curmod, auto tdisp) {
  const auto nm = al_string_downcase(al_str(s));
  if (al_string_find(nm, "/", int64_t{0}) >= int64_t{0}) {
    return xae_raise(al_if(al_is_null(tdisp), [&]() { return al_cat("Trait error: invalid trait name ", nm); }, [&]() { return al_cat("Trait error: invalid method name ", nm, " in trait ", tdisp); }));
  } else if (al_is_null(curmod)) {
    return al_sym(nm);
  } else {
    return al_sym(al_cat(curmod, "/", nm));
  }
}

/// Qualifies the `requires` / `ensures` / `decreases` clauses of a trait method signature (no body follows them,
/// so unlike a function's contracts every remaining clause is one).
[[nodiscard]] AlVal xae_mod_rw_trait_ctrs(auto cs, auto lex, auto env, auto acc) {
  if (!al_is_pair(cs)) {
    return al_reverse(acc);
  } else {
    const auto c = al_head(cs);
    if (al_is_pair(c) && al_is_sym(al_head(c)) && al_truthy(xae_proper_list_p(c))) {
      const auto elex = al_if(al_equal(al_string_downcase(al_str(al_head(c))), "ensures"), [&]() { return al_put(lex, "result", true); }, [&]() { return lex; });
      return xae_mod_rw_trait_ctrs(
        al_tail(cs),
        lex,
        env,
        al_cons(al_cons(al_head(c), xae_mod_rw_exprs(al_tail(c), elex, env)), acc)
      );
    } else {
      return xae_mod_rw_trait_ctrs(al_tail(cs), lex, env, al_cons(c, acc));
    }
  }
}

/// Qualifies the `-> R [!eff] [contracts ...]` tail of one trait method signature, leaving a malformed tail for
/// the trait validator to report. The return goes through `xae-mod-rw-ret-sig`, as an impl method's does (`tpset` rides
/// on the env): read as a plain type, a `-> (i64 (pos-p result))` return left `pos-p` bare while the impl's became
/// `m/pos-p`, and every impl was rejected for returning a different type.
[[nodiscard]] AlVal xae_mod_rw_trait_msig(auto rest, auto lex, auto tpset, auto env) {
  if (!(al_is_pair(rest) &&
    al_is_sym(al_head(rest)) &&
    (!al_is_null(al_head(rest))) &&
    al_equal(al_string_downcase(al_str(al_head(rest))), "->") &&
    al_is_pair(al_tail(rest)))) {
    return rest;
  } else {
    const auto nret = xae_mod_rw_ret_sig(al_head(al_tail(rest)), lex, xae_mod_env_with_tpset(env, tpset));
    const auto tail = al_tail(al_tail(rest));
    const auto has = al_and(al_is_pair(tail), [&]() -> AlVal { return xae_trait_cap_form_p(al_head(tail)); });
    const auto ctrs = xae_mod_rw_trait_ctrs(
      al_if(al_truthy(has), [&]() { return al_tail(tail); }, [&]() { return tail; }),
      lex,
      env,
      nullptr
    );
    const auto wcap = al_if(al_truthy(has), [&]() { return al_cons(al_head(tail), ctrs); }, [&]() { return ctrs; });
    return al_cons(al_head(rest), al_cons(nret, wcap));
  }
}

/// Qualifies one `(m ((x a) ...) -> R ...)` trait method declaration: its name becomes a member of the enclosing
/// module and every type and contract expression is resolved in the module's scope. A default `(def m ...)` method
/// is qualified like an impl method, with the trait's type parameter kept unqualified.
[[nodiscard]] AlVal xae_mod_rw_trait_method(auto m, auto curmod, auto tpset, auto env, std::string tdisp) {
  if (al_truthy(xae_t15_assoc_form_p(m))) {
    return xae_t15_mod_rw_assoc_decl(m, curmod, env, tdisp);
  } else if (al_is_pair(m) && al_truthy(xae_impl_def_head_p(al_head(m)))) {
    return xae_mod_rw_impl_method(m, curmod, xae_mod_env_with_tpset(env, tpset), tdisp);
  } else if (!(al_is_pair(m) &&
    al_is_sym(al_head(m)) &&
    (!al_is_null(al_head(m))) &&
    al_truthy(xae_proper_list_p(m)) &&
    al_is_pair(al_tail(m)))) {
    return m;
  } else {
    const auto nm = xae_mod_qualify_trait_binder(al_head(m), curmod, tdisp);
    const auto env1 = xae_mod_env_with_tpset(env, tpset);
    const auto pr = xae_mod_rw_params(al_head(al_tail(m)), AlMap{}, env1);
    const auto nsig = xae_mod_rw_trait_msig(al_tail(al_tail(m)), al_tail(pr), tpset, env1);
    return al_cons(nm, al_cons(al_head(pr), nsig));
  }
}

/// Resolves the trait names of a `:super` spec (one `(Eq a)` entry or a list of them) in the module's scope.
[[nodiscard]] AlVal xae_mod_rw_super_spec(auto spec, auto env) {
  if (al_is_pair(spec) && al_is_sym(al_head(spec)) && (!al_is_null(al_head(spec)))) {
    return al_cons(xae_mod_rw_sym(al_head(spec), AlMap{}, nullptr, env), al_tail(spec));
  } else if (al_is_pair(spec) && al_truthy(xae_proper_list_p(spec))) {
    return xae_mod_rw_super_list(spec, env, nullptr);
  } else {
    return spec;
  }
}

/// Resolves each entry of a supertrait list.
[[nodiscard]] AlVal xae_mod_rw_super_list(auto es, auto env, auto acc) {
  if (!al_is_pair(es)) {
    return al_reverse(acc);
  } else {
    return xae_mod_rw_super_list(
      al_tail(es),
      env,
      al_cons([&]() -> AlVal {
        if (al_is_pair(al_head(es)) &&
          al_is_sym(al_head(al_head(es))) &&
          (!al_is_null(al_head(al_head(es))))) {
          return al_cons(xae_mod_rw_sym(al_head(al_head(es)), AlMap{}, nullptr, env), al_tail(al_head(es)));
        } else {
          return al_head(es);
        }
      }(), acc)
    );
  }
}

/// Qualifies every method declaration of one trait.
[[nodiscard]] AlVal xae_mod_rw_trait_methods(auto ms, auto curmod, auto tpset, auto env, std::string tdisp, auto acc) {
  if (!al_is_pair(ms)) {
    return al_reverse(acc);
  } else {
    return xae_mod_rw_trait_methods(
      al_tail(ms),
      curmod,
      tpset,
      env,
      tdisp,
      al_cons(xae_mod_rw_trait_method(al_head(ms), curmod, tpset, env, tdisp), acc)
    );
  }
}

/// Qualifies a `(trait (Name a) ...)` declaration written inside `(module m ...)`: the trait becomes `m/Name`
/// and each method `m/<method>`, the names an importer of `m` reaches them by, so a trait is exported, kept
/// private and aliased exactly as a struct or a function of the same module is.
[[nodiscard]] AlVal xae_mod_rw_trait_form(auto f, auto env) {
  const auto curmod = al_at_c<0>(env);
  const auto hdr = al_if(al_is_pair(al_tail(f)), [&]() { return al_head(al_tail(f)); }, [&]() { return nullptr; });
  if (!(al_truthy(xae_proper_list_p(f)) &&
    al_is_pair(hdr) &&
    al_truthy(xae_proper_list_p(hdr)) &&
    al_is_sym(al_head(hdr)) &&
    (!al_is_null(al_head(hdr))))) {
    return xae_raise("Trait error: expected (trait (Name a) (method ((x a) ...) -> T) ...)");
  } else {
    const auto tdisp = al_string_downcase(al_str(al_head(hdr)));
    const auto nname = xae_mod_qualify_trait_binder(al_head(hdr), curmod, nullptr);
    const auto tpset = xae_mod_tp_set(al_tail(hdr), AlMap{});
    const auto body = al_tail(al_tail(f));
    const auto sup = al_and(
      al_is_pair(body),
      [&]() -> AlVal {
        return al_and(xae_super_kw_p(al_head(body)), [&]() -> AlVal { return al_is_pair(al_tail(body)); });
      }
    );
    const auto nsup = al_if(al_truthy(sup), [&]() { return al_list(al_head(body), xae_mod_rw_super_spec(al_head(al_tail(body)), env)); }, [&]() { return nullptr; });
    const auto nms = xae_mod_rw_trait_methods(
      al_if(al_truthy(sup), [&]() { return al_tail(al_tail(body)); }, [&]() { return body; }),
      curmod,
      tpset,
      env,
      tdisp,
      nullptr
    );
    return al_cons(al_head(f), al_cons(al_cons(nname, al_tail(hdr)), al_append(nsup, nms)));
  }
}

/// Collects the type-parameter names of a `(Name a)` trait header, so the trait's own type parameter stays
/// unqualified in every method signature.
[[nodiscard]] XaeStrSet xae_mod_tp_set(auto ps, XaeStrSet acc) {
  if (!al_is_pair(ps)) {
    return acc;
  } else {
    return xae_mod_tp_set(
      al_tail(ps),
      al_if((al_is_sym(al_head(ps)) && (!al_is_null(al_head(ps)))), [&]() { return al_put(acc, al_string_downcase(al_str(al_head(ps))), true); }, [&]() { return acc; })
    );
  }
}

/// Qualifies one `(def method ((x T) ...) -> R body)` of an impl block: the method name is qualified by the
/// module writing the impl, and its signature, contracts and body are resolved in that module's scope.
[[nodiscard]] AlVal xae_mod_rw_impl_method(auto d, auto curmod, auto env, std::string tdisp) {
  if (al_truthy(xae_t15_assoc_form_p(d))) {
    return xae_t15_mod_rw_assoc_bind(d, env);
  } else if (!(al_is_pair(d) &&
    al_is_sym(al_head(d)) &&
    al_truthy(xae_proper_list_p(d)) &&
    al_truthy(xae_impl_def_head_p(al_head(d))) &&
    al_is_pair(al_tail(d)) &&
    al_is_sym(al_head(al_tail(d))) &&
    (!al_is_null(al_head(al_tail(d)))) &&
    al_is_pair(al_tail(al_tail(d))))) {
    return d;
  } else {
    const auto nm = xae_mod_qualify_trait_binder(al_head(al_tail(d)), curmod, tdisp);
    const auto pr = xae_mod_rw_params(al_nth(int64_t{2}, d), AlMap{}, env);
    const auto lex = al_tail(pr);
    const auto after = al_tail(al_tail(al_tail(d)));
    const auto hasret = (al_is_pair(after) &&
      al_is_sym(al_head(after)) &&
      (!al_is_null(al_head(after))) &&
      al_equal(al_string_downcase(al_str(al_head(after))), "->"));
    const auto nret = al_if(al_truthy(hasret), [&]() { return xae_mod_rw_ret_sig(al_head(al_tail(after)), lex, env); }, [&]() { return nullptr; });
    const auto after1 = al_if(al_truthy(hasret), [&]() { return al_tail(al_tail(after)); }, [&]() { return after; });
    const auto hascap = al_and(
      al_is_pair(after1),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(al_tail(after1)),
          [&]() -> AlVal {
            return xae_trait_cap_form_p(al_head(after1));
          }
        );
      }
    );
    const auto rawcap = al_if(al_truthy(hascap), [&]() { return al_head(after1); }, [&]() { return nullptr; });
    const auto rem = al_if(al_truthy(hascap), [&]() { return al_tail(after1); }, [&]() { return after1; });
    const auto nbody = xae_mod_rw_contracts_body(rem, lex, env, nullptr);
    const auto withcap = al_if(al_truthy(hascap), [&]() { return al_cons(rawcap, nbody); }, [&]() { return nbody; });
    const auto nrest = al_if(al_truthy(hasret), [&]() { return al_cons(al_sym("->"), al_cons(nret, withcap)); }, [&]() { return withcap; });
    return al_cons(al_head(d), al_cons(nm, al_cons(al_head(pr), nrest)));
  }
}

/// Qualifies every method of one impl block.
[[nodiscard]] AlVal xae_mod_rw_impl_methods(auto ds, auto curmod, auto env, std::string tdisp, auto acc) {
  if (!al_is_pair(ds)) {
    return al_reverse(acc);
  } else {
    return xae_mod_rw_impl_methods(
      al_tail(ds),
      curmod,
      env,
      tdisp,
      al_cons(xae_mod_rw_impl_method(al_head(ds), curmod, env, tdisp), acc)
    );
  }
}

/// Qualifies an `(impl (Trait Type) ...)` declaration: the trait name resolves through the module's own
/// declarations and imports to the one canonical identity `m/Trait` (rejecting a trait module `m` keeps
/// private), and the target type through the same type scope every signature uses, so one `(trait, type)` pair
/// names one impl across the whole program wherever either side was declared.
[[nodiscard]] AlVal xae_mod_rw_impl_form(auto f, auto env) {
  if (al_truthy(xae_impl_par_form_p(al_tail(f)))) {
    return xae_mod_rw_impl_par_form(f, env);
  } else {
    return xae_mod_rw_impl_plain_form(f, env);
  }
}

/// Type-parameter names of a parameterized impl's `(a (b Ord) ...)` list.
[[nodiscard]] XaeStrSet xae_mod_cs_tp_set(auto cs, XaeStrSet acc) {
  if (!al_is_pair(cs)) {
    return acc;
  } else if (al_is_sym(al_head(cs)) &&
    (!al_is_null(al_head(cs))) &&
    al_equal(al_string_downcase(al_str(al_head(cs))), ":where")) {
    return acc;
  } else {
    return xae_mod_cs_tp_set(
      al_tail(cs),
      [&]() -> AlVal {
        if (al_is_sym(al_head(cs)) && (!al_is_null(al_head(cs)))) {
          return al_put(acc, al_string_downcase(al_str(al_head(cs))), true);
        } else if (al_is_pair(al_head(cs)) &&
          al_is_sym(al_head(al_head(cs))) &&
          (!al_is_null(al_head(al_head(cs))))) {
          return al_put(acc, al_string_downcase(al_str(al_head(al_head(cs)))), true);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Qualifies a parameterized `(impl ((a Ord) ...) (Trait (Ctor a ...)) defs ...)`: constraint and trait names resolve
/// in the module's scope, the target and method signatures keep the impl's type parameters unqualified.
[[nodiscard]] AlVal xae_mod_rw_impl_par_form(auto f, auto env) {
  const auto curmod = al_at_c<0>(env);
  const auto cs = al_head(al_tail(f));
  const auto h = al_nth(int64_t{2}, f);
  const auto tdisp = al_string_downcase(al_str(al_head(h)));
  const auto tpset = xae_mod_cs_tp_set(cs, AlMap{});
  const auto env1 = xae_mod_env_with_tpset(env, tpset);
  const auto ncs = xae_mod_rw_hdr_tcons(cs, env, nullptr);
  const auto ntr = xae_mod_rw_sym(al_head(h), AlMap{}, nullptr, env);
  const auto ntys = xae_mod_rw_type_list(al_tail(h), tpset, env1, nullptr);
  const auto nds = xae_mod_rw_impl_methods(al_tail(al_tail(al_tail(f))), curmod, env1, tdisp, nullptr);
  return al_cons(al_head(f), al_cons(ncs, al_cons(al_cons(ntr, ntys), nds)));
}

/// Qualifies a plain `(impl (Trait Type ...) defs ...)` (see xae-mod-rw-impl-form).
[[nodiscard]] AlVal xae_mod_rw_impl_plain_form(auto f, auto env) {
  const auto curmod = al_at_c<0>(env);
  const auto hdr = al_if(al_is_pair(al_tail(f)), [&]() { return al_head(al_tail(f)); }, [&]() { return nullptr; });
  if (!(al_truthy(xae_proper_list_p(f)) &&
    al_is_pair(hdr) &&
    (xae_proper_list_len_loop(hdr, int64_t{0}) >= int64_t{2}) &&
    al_is_sym(al_head(hdr)) &&
    (!al_is_null(al_head(hdr))))) {
    return xae_raise("Impl error: expected (impl (Trait Type) (def method ((x Type) ...) -> R body ...) ...)");
  } else {
    const auto tdisp = al_string_downcase(al_str(al_head(hdr)));
    const auto ntr = xae_mod_rw_sym(al_head(hdr), AlMap{}, nullptr, env);
    const auto ntys = xae_mod_rw_type_list(al_tail(hdr), AlMap{}, env, nullptr);
    const auto nds = xae_mod_rw_impl_methods(al_tail(al_tail(f)), curmod, env, tdisp, nullptr);
    return al_cons(al_head(f), al_cons(al_cons(ntr, ntys), nds));
  }
}

/// Resolves the trait names of one `(a Ord ...)` constrained type parameter of a def header in the module's
/// scope, so a generic constrained by a module trait names the one canonical trait `m/Ord`.
[[nodiscard]] AlVal xae_mod_rw_hdr_tnames(auto ts, auto env, auto acc) {
  if (al_is_null(ts)) {
    return al_reverse(acc);
  } else if (!al_is_pair(ts)) {
    return xae_rev_onto(acc, ts);
  } else {
    return xae_mod_rw_hdr_tnames(
      al_tail(ts),
      env,
      al_cons(al_if((al_is_sym(al_head(ts)) && (!al_is_null(al_head(ts)))), [&]() { return xae_mod_rw_sym(al_head(ts), AlMap{}, nullptr, env); }, [&]() { return al_head(ts); }), acc)
    );
  }
}

/// Resolves the trait constraints of one header type parameter, leaving a plain or malformed one untouched.
[[nodiscard]] AlVal xae_mod_rw_hdr_tcon(auto p, auto env) {
  if (al_is_pair(p) &&
    al_truthy(xae_proper_list_p(p)) &&
    al_is_sym(al_head(p)) &&
    (!al_is_null(al_head(p))) &&
    al_is_pair(al_tail(p))) {
    return al_cons(al_head(p), xae_mod_rw_hdr_tnames(al_tail(p), env, nullptr));
  } else {
    return p;
  }
}

/// Resolves every trait constraint of a `(f (a Ord) !e)` generic header; a plain `f` header has none.
[[nodiscard]] AlVal xae_mod_rw_hdr_tcons(auto ps, auto env, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else if (!al_is_pair(ps)) {
    return xae_rev_onto(acc, ps);
  } else if (al_is_sym(al_head(ps)) &&
    (!al_is_null(al_head(ps))) &&
    al_equal(al_string_downcase(al_str(al_head(ps))), ":where")) {
    return al_append(al_reverse(acc), al_cons(al_head(ps), xae_t15_mod_rw_where_list(al_tail(ps), env, nullptr)));
  } else {
    return xae_mod_rw_hdr_tcons(
      al_tail(ps),
      env,
      al_cons(xae_mod_rw_hdr_tcon(al_head(ps), env), acc)
    );
  }
}

/// Resolves the trait constraints of a definition header before it is qualified.
[[nodiscard]] AlVal xae_mod_rw_def_hdr_cons(auto hdr, auto env) {
  if (al_is_pair(hdr) &&
    al_truthy(xae_proper_list_p(hdr)) &&
    al_is_sym(al_head(hdr)) &&
    (!al_is_null(al_head(hdr)))) {
    return al_cons(al_head(hdr), xae_mod_rw_hdr_tcons(al_tail(hdr), env, nullptr));
  } else {
    return hdr;
  }
}

/// Flattens modules and imports into top-level qualified forms, returning `(rewritten-forms . top-unqual)` so trait
/// checks can reject unqualified top-level imports colliding with trait methods (including macro-generated traits).
[[nodiscard]] AlVal xae_mod_rw_top_list_u(auto outer_types, auto forms, auto env, auto stk, auto acc) {
  if (al_is_null(forms)) {
    if (al_is_null(stk)) {
      return al_cons(al_reverse(acc), al_at_c<4>(env));
    } else {
      const auto top = al_head(stk);
      return xae_mod_rw_top_list_u(outer_types, al_tail(top), al_head(top), al_tail(stk), acc);
    }
  } else {
    const auto f = al_head(forms);
    const auto curmod = al_at_c<0>(env);
    if (al_is_pair(f) && al_is_sym(al_head(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "module")) {
        const auto mname = al_string_downcase(al_str(al_head(al_tail(f))));
        const auto mrec = al_get(al_at_c<6>(env), mname);
        const auto mfl = xae_mfl_module(al_tail(al_tail(f)));
        const auto menv = std::vector<AlVal>{
          mname,
          al_at_c<1>(mrec),
          al_at_c<2>(mrec),
          al_at_c<3>(mrec),
          AlMap{},
          AlMap{},
          al_at_c<6>(env),
          nullptr,
          al_tail(mfl),
          al_head(mfl),
          al_if((al_len(al_head(mfl)) == int64_t{0}), [&]() { return AlMap{}; }, [&]() { return xae_mfl_copyset(al_tail(al_tail(f)), al_head(mfl), AlMap{}); }),
          AlMap{},
          outer_types,
        };
        return xae_mod_rw_top_list_u(
          outer_types,
          al_tail(al_tail(f)),
          menv,
          al_cons(al_cons(env, al_tail(forms)), stk),
          acc
        );
      } else if (al_equal(hn, "import")) {
        const auto res = xae_mod_process_import(
          f,
          curmod,
          al_at_c<1>(env),
          al_at_c<4>(env),
          al_at_c<5>(env),
          al_at_c<6>(env)
        );
        const auto nenv = std::vector<AlVal>{
          curmod,
          al_at_c<1>(env),
          al_at_c<2>(env),
          al_at_c<3>(env),
          al_head(res),
          al_tail(res),
          al_at_c<6>(env),
          nullptr,
          al_at_c<8>(env),
          al_at_c<9>(env),
          al_at_c<10>(env),
          al_vec_get_or(env, int64_t{11}, AlMap{}),
          al_vec_get_or(env, int64_t{12}, AlMap{}),
        };
        return xae_mod_rw_top_list_u(outer_types, al_tail(forms), nenv, stk, acc);
      } else if (al_equal(hn, "export")) {
        if (al_is_null(curmod)) {
          return xae_mod_rw_top_list_u(outer_types, al_tail(forms), env, stk, al_cons(f, acc));
        } else {
          return xae_mod_rw_top_list_u(outer_types, al_tail(forms), env, stk, acc);
        }
      } else if (al_equal(hn, "def") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "defun") ||
        al_equal(hn, "defun-local")) {
        const auto cp = xae_mod_rw_def_copy(f, env);
        return xae_mod_rw_top_list_u(
          outer_types,
          al_tail(forms),
          env,
          stk,
          al_if(al_is_null(cp), [&]() { return al_cons(xae_mod_rw_def_form(f, env), acc); }, [&]() { return al_cons(cp, al_cons(xae_mod_rw_def_form(f, env), acc)); })
        );
      } else if (al_equal(hn, "defmacro")) {
        if ((!al_truthy(xae_proper_list_p(f))) ||
          (xae_proper_list_len_loop(f, int64_t{0}) < int64_t{4}) ||
          (!al_is_sym(al_head(al_tail(f))))) {
          return xae_raise("Malformed defmacro");
        } else {
          const auto fnm = al_head(al_tail(f));
          const auto nfnm = al_if(al_is_null(curmod), [&]() { return fnm; }, [&]() { return al_sym(al_cat(curmod, "/", al_string_downcase(al_str(fnm)))); });
          const auto ps = al_nth(int64_t{2}, f);
          const auto mlex = xae_mac_bind_ps(ps, AlMap{});
          const auto menv2 = [&]() -> AlVal {
            if (al_is_null(curmod) &&
              (al_len(al_at_c<4>(env)) == int64_t{0}) &&
              (al_len(al_at_c<5>(env)) == int64_t{0})) {
              return env;
            } else {
              return xae_mod_env_mt(env);
            }
          }();
          const auto nbody = xae_mod_rw_exprs(al_tail(al_tail(al_tail(f))), mlex, menv2);
          return xae_mod_rw_top_list_u(
            outer_types,
            al_tail(forms),
            env,
            stk,
            al_cons(al_cons(al_sym("defmacro"), al_cons(nfnm, al_cons(ps, nbody))), acc)
          );
        }
      } else if (al_equal(hn, "struct") || al_equal(hn, "defstruct")) {
        const auto hinfo = xae_parse_type_hdr(al_head(al_tail(f)), "Struct error");
        [[maybe_unused]] const auto _pchk = al_if(al_truthy(xae_proper_list_p(f)), [&]() { return true; }, [&]() { return xae_raise("Struct error: malformed struct form"); });
        const auto tpset = xae_tparam_set(al_at_c<2>(hinfo), AlMap{});
        const auto typs = map_merge(outer_types, xae_mod_all_types_map(al_narrow<std::vector<AlVal>>(env)));
        const auto fields0 = xae_mod_raw_struct_fields(al_tail(al_tail(f)), tpset, typs);
        const auto fields = xae_mod_promote_fields(fields0, typs, tpset, nullptr);
        const auto qname = al_if(al_is_null(curmod), [&]() { return al_at_c<0>(hinfo); }, [&]() { return al_cat(curmod, "/", al_at_c<0>(hinfo)); });
        [[maybe_unused]] const auto _fchk = xae_validate_fields(fields, "Struct error", qname, AlMap{});
        const auto nhdr = xae_mod_rw_top_hdr(al_head(al_tail(f)), curmod);
        const auto nfs = xae_mod_rw_struct_fields(fields, tpset, env, nullptr);
        return xae_mod_rw_top_list_u(
          outer_types,
          al_tail(forms),
          env,
          stk,
          al_cons(al_cons(al_head(f), al_cons(nhdr, nfs)), acc)
        );
      } else if (al_equal(hn, "data")) {
        const auto hinfo = xae_parse_type_hdr(al_head(al_tail(f)), "Data error");
        const auto tpset = xae_tparam_set(al_at_c<2>(hinfo), AlMap{});
        const auto typs = map_merge(outer_types, xae_mod_all_types_map(al_narrow<std::vector<AlVal>>(env)));
        const auto nhdr = xae_mod_rw_top_hdr(al_head(al_tail(f)), curmod);
        const auto nvs = xae_mod_rw_data_vars(al_tail(al_tail(f)), curmod, typs, tpset, env, nullptr);
        return xae_mod_rw_top_list_u(
          outer_types,
          al_tail(forms),
          env,
          stk,
          al_cons(al_cons(al_sym("data"), al_cons(nhdr, nvs)), acc)
        );
      } else if (al_equal(hn, "type")) {
        if (!(xae_proper_list_len_loop(f, int64_t{0}) == int64_t{3})) {
          return xae_raise("Type error: malformed type alias (expected (type Name Target) or (type (Name T ...) Target))");
        } else {
          const auto hinfo = xae_parse_type_alias_hdr(al_head(al_tail(f)));
          const auto tpset = xae_tparam_set(al_at_c<2>(hinfo), AlMap{});
          const auto nhdr = xae_mod_rw_top_hdr(al_head(al_tail(f)), curmod);
          const auto nrhs = xae_mod_rw_type(al_nth(int64_t{2}, f), tpset, env);
          return xae_mod_rw_top_list_u(
            outer_types,
            al_tail(forms),
            env,
            stk,
            al_cons(al_list(al_sym("type"), nhdr, nrhs), acc)
          );
        }
      } else if (al_equal(hn, "defvar")) {
        return xae_raise("Pure error: Alien is strictly pure; defvar is not supported");
      } else if (al_equal(hn, "trait")) {
        const auto rw = xae_mod_rw_trait_form(f, env);
        const auto outf = al_if(al_is_null(curmod), [&]() { return rw; }, [&]() { return al_list(al_sym("__xa_mod_top"), curmod, rw); });
        return xae_mod_rw_top_list_u(outer_types, al_tail(forms), env, stk, al_cons(outf, acc));
      } else if (al_equal(hn, "impl")) {
        const auto rw = xae_mod_rw_impl_form(f, env);
        const auto outf = al_if(al_is_null(curmod), [&]() { return rw; }, [&]() { return al_list(al_sym("__xa_mod_top"), curmod, rw); });
        return xae_mod_rw_top_list_u(outer_types, al_tail(forms), env, stk, al_cons(outf, acc));
      } else {
        const auto rw = xae_mod_rw_expr(f, AlMap{}, env);
        const auto outf = al_if(al_is_null(curmod), [&]() { return rw; }, [&]() { return al_list(al_sym("__xa_mod_top"), curmod, rw); });
        return xae_mod_rw_top_list_u(outer_types, al_tail(forms), env, stk, al_cons(outf, acc));
      }
    } else {
      const auto rw = xae_mod_rw_expr(f, AlMap{}, env);
      const auto outf = al_if(al_is_null(curmod), [&]() { return rw; }, [&]() { return al_list(al_sym("__xa_mod_top"), curmod, rw); });
      return xae_mod_rw_top_list_u(outer_types, al_tail(forms), env, stk, al_cons(outf, acc));
    }
  }
}

/// Increments an authorization count for one legitimate module-flattened qualified declaration.
[[nodiscard]] XaeStrIntMap xae_mod_ac_inc(std::string k, XaeStrIntMap acc) {
  return al_put(acc, k, al_fx_add(al_map_get_or(acc, k, int64_t{0}), int64_t{1}));
}

/// Consumes one authorization count for a qualified declaration, returning `(ok . updated-counts)`.
[[nodiscard]] AlVal xae_mod_ac_consume(std::string k, XaeStrIntMap acc) {
  const auto n = al_map_get_or(acc, k, int64_t{0});
  if (n > int64_t{0}) {
    return al_cons(true, al_put(acc, k, al_fx_sub(n, int64_t{1})));
  } else {
    return al_cons(nullptr, acc);
  }
}

/// Tallies legitimate module-qualified defs, macros, structs, ADTs, type aliases, traits (`trt:<name>`) and impls
/// (`imp:<module>`, one per impl block a module writes, which flattening wraps in `__xa_mod_top`) emitted by module
/// flattening so post-macro enforcement blocks forged `/` declarations.
[[nodiscard]] XaeStrIntMap xae_mod_build_authcounts(std::vector<AlVal> forms, XaeStrIntMap acc) {
  if (al_list_empty(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_is_sym(al_head(f)) && al_is_pair(al_tail(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "trait") || al_equal(hn, "impl") || al_equal(hn, "__xa_mod_top")) {
        return xae_mod_build_authcounts(al_tail(forms), xae_mod_ac_decl(xae_unwrap_mod_top(f), acc));
      } else if ((al_equal(hn, "def") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun-local")) &&
        (!al_truthy(xae_mh_copy_form_p(f))) &&
        (!al_is_null(xae_def_hdr_name(al_head(al_tail(f)))))) {
        const auto low = al_string_downcase(al_str(xae_def_hdr_name(al_head(al_tail(f)))));
        return xae_mod_build_authcounts(
          al_tail(forms),
          al_if((al_string_find(low, "/", int64_t{0}) >= int64_t{0}), [&]() { return xae_mod_ac_inc(al_cat("fn:", low), acc); }, [&]() { return acc; })
        );
      } else if (al_equal(hn, "defmacro") &&
        al_is_sym(al_head(al_tail(f))) &&
        (!al_is_null(al_head(al_tail(f))))) {
        const auto low = al_string_downcase(al_str(al_head(al_tail(f))));
        return xae_mod_build_authcounts(
          al_tail(forms),
          al_if((al_string_find(low, "/", int64_t{0}) >= int64_t{0}), [&]() { return xae_mod_ac_inc(al_cat("mac:", low), acc); }, [&]() { return acc; })
        );
      } else if ((al_equal(hn, "struct") ||
          al_equal(hn, "defstruct") ||
          al_equal(hn, "data") ||
          al_equal(hn, "type")) &&
        (!al_is_null(xae_def_hdr_name(al_head(al_tail(f)))))) {
        const auto low = al_string_downcase(al_str(xae_def_hdr_name(al_head(al_tail(f)))));
        return xae_mod_build_authcounts(
          al_tail(forms),
          al_if((al_string_find(low, "/", int64_t{0}) >= int64_t{0}), [&]() { return xae_mod_ac_inc(al_cat("typ:", low), acc); }, [&]() { return acc; })
        );
      } else {
        return xae_mod_build_authcounts(al_tail(forms), acc);
      }
    } else {
      return xae_mod_build_authcounts(al_tail(forms), acc);
    }
  }
}

/// Rejects definitions emitted inside `__xa_mod_top` whose names contain `/` (forged cross-module definitions): the
/// definition or type name, the variant and field names a declaration derives definitions from
/// (`xae-mod-chk-mtop-members`) and an `extern-c` binding. Module flattening wraps a module's own trait and impl
/// declarations, so those are authorized by `xae-mod-decl-auth` instead.
[[nodiscard]] bool xae_mod_chk_mtop_inner_def(auto inner) {
  if (al_is_pair(inner) && al_is_sym(al_head(inner)) && al_is_pair(al_tail(inner))) {
    const auto hn = al_string_downcase(al_str(al_head(inner)));
    if (al_equal(hn, "def") ||
      al_equal(hn, "defun") ||
      al_equal(hn, "def-") ||
      al_equal(hn, "defun-local") ||
      al_equal(hn, "defmacro") ||
      al_equal(hn, "struct") ||
      al_equal(hn, "defstruct") ||
      al_equal(hn, "data") ||
      al_equal(hn, "type")) {
      const auto nm0 = xae_def_hdr_name(al_head(al_tail(inner)));
      if ((!al_is_null(nm0)) &&
        (al_string_find(al_string_downcase(al_str(nm0)), "/", int64_t{0}) >= int64_t{0})) {
        return al_truthy(xae_raise(al_cat("Module error: identifier cannot contain '/': ", al_str(nm0))));
      } else {
        return xae_mod_chk_mtop_members(hn, inner);
      }
    } else if (al_equal(hn, "extern-c")) {
      return xae_mod_chk_names_own(xae_mod_decl_names(hn, inner), nullptr);
    } else {
      return true;
    }
  } else {
    return true;
  }
}

/// The `xae-mod-chk-decl-members` check of a macro-generated declaration `f` (head `hn`, unqualified type) over the
/// member names that are names under every struct reading (`xae-mod-gen-sure-fields`; xa-mod-chk-mtop-members).
[[nodiscard]] bool xae_mod_chk_mtop_members(std::string hn, auto f) {
  if (al_equal(hn, "data")) {
    return xae_mod_chk_variant_members(al_tail(al_tail(f)), "");
  } else if (al_equal(hn, "struct") || al_equal(hn, "defstruct")) {
    return xae_mod_chk_no_slash_names(xae_mod_gen_sure_fields(al_tail(al_tail(f))));
  } else {
    return true;
  }
}

/// The lowercase names declaration `f` (head `hn`) binds globally, in order (xa-mod-decl-names): a trait's name (`""`
/// when its header is malformed) and then its members, an impl's methods, or an `extern-c` binding.
[[nodiscard]] std::vector<std::string> xae_mod_decl_names(std::string hn, auto f) {
  const auto a1 = al_if(al_is_pair(al_tail(f)), [&]() { return al_head(al_tail(f)); }, [&]() { return nullptr; });
  if (al_equal(hn, "trait")) {
    return al_cons(al_if((al_is_pair(a1) && al_is_sym(al_head(a1)) && (!al_is_null(al_head(a1)))), [&]() { return al_string_downcase(al_str(al_head(a1))); }, [&]() { return ""; }), al_reverse(xae_mod_trait_members(
      al_if(al_is_pair(al_tail(f)), [&]() { return al_tail(al_tail(f)); }, [&]() { return nullptr; }),
      {}
    )));
  } else if (al_equal(hn, "impl")) {
    return al_reverse(xae_mod_impl_members(al_tail(f), {}));
  } else if (al_is_sym(a1) && (!al_is_null(a1))) {
    return std::vector<std::string>{al_string_downcase(al_str(a1))};
  } else {
    return {};
  }
}

/// The lowercase member names trait body `ms` binds, onto `acc` (reversed): each required method `(m ...)`, default
/// method (`xae-impl-def-head-p`, as module flattening reads it) and associated type `(:type Name ...)`; the `:super`
/// clause names other traits and is skipped (xa-mod-trait-members).
[[nodiscard]] std::vector<std::string> xae_mod_trait_members(auto ms, std::vector<std::string> acc) {
  if (!al_is_pair(ms)) {
    return acc;
  } else if (al_truthy(xae_super_kw_p(al_head(ms))) && al_is_pair(al_tail(ms))) {
    return xae_mod_trait_members(al_tail(al_tail(ms)), acc);
  } else {
    const auto m = al_head(ms);
    const auto s = [&]() -> AlVal {
      if (!al_is_pair(m)) {
        return nullptr;
      } else if (al_truthy(xae_t15_assoc_form_p(m)) || al_truthy(xae_impl_def_head_p(al_head(m)))) {
        if (al_is_pair(al_tail(m))) {
          return al_head(al_tail(m));
        } else {
          return nullptr;
        }
      } else {
        return al_head(m);
      }
    }();
    return xae_mod_trait_members(
      al_tail(ms),
      al_if((al_is_sym(s) && (!al_is_null(s))), [&]() { return al_cons(al_string_downcase(al_str(s)), acc); }, [&]() { return acc; })
    );
  }
}

/// The lowercase names of the method definitions among impl entries `xs`, onto `acc` (reversed); the first one's module
/// owns the impl (xa-mod-impl-members).
[[nodiscard]] std::vector<std::string> xae_mod_impl_members(auto xs, std::vector<std::string> acc) {
  if (!al_is_pair(xs)) {
    return acc;
  } else {
    const auto x = al_head(xs);
    return xae_mod_impl_members(
      al_tail(xs),
      [&]() -> AlVal {
        if (al_is_pair(x) &&
          al_truthy(xae_impl_def_head_p(al_head(x))) &&
          al_is_pair(al_tail(x)) &&
          al_is_sym(al_head(al_tail(x))) &&
          (!al_is_null(al_head(al_tail(x))))) {
          return al_cons(al_string_downcase(al_str(al_head(al_tail(x)))), acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Rejects the first of `names` (lowercase binder names) that is no member of module `own`: a name carrying `/` must be
/// `own/<member>`, so nil `own` admits `/`-free names only (xa-mod-chk-names-own).
[[nodiscard]] bool xae_mod_chk_names_own(auto names, auto own) {
  if (!al_is_pair(names)) {
    return true;
  } else if ((al_string_find(al_head(names), "/", int64_t{0}) >= int64_t{0}) &&
    (al_is_null(own) || (!(al_equal(xae_name_mod(al_head(names)), own))))) {
    return al_truthy(xae_raise(al_cat("Module error: identifier cannot contain '/': ", al_head(names))));
  } else {
    return xae_mod_chk_names_own(al_tail(names), own);
  }
}

/// Counts one module-flattened trait (`trt:<name>`) or impl (`imp:<module>`) form `f` into `acc`.
[[nodiscard]] XaeStrIntMap xae_mod_ac_decl(auto f, XaeStrIntMap acc) {
  const auto hn = xae_mod_gen_head(f);
  const auto names = al_if((al_equal(hn, "trait") || al_equal(hn, "impl")), [&]() { return xae_mod_decl_names(hn, f); }, [&]() { return nullptr; });
  const auto own = al_if(al_is_pair(names), [&]() { return xae_name_mod(al_head(names)); }, [&]() { return nullptr; });
  if (al_is_null(own)) {
    return acc;
  } else if (al_equal(hn, "trait")) {
    return xae_mod_ac_inc(al_cat("trt:", al_head(names)), acc);
  } else {
    return xae_mod_ac_inc(al_cat("imp:", own), acc);
  }
}

/// Authorizes trait, impl or `extern-c` form `f` (head `hn`) that module `wown` wraps (nil at top level), returning
/// `(ok . counts)`: its names must be members of its owner (the trait's module, or the module of the impl's first
/// method), and a module-owned one must sit in that module's own wrapper and consume the count flattening gave it; an
/// `extern-c` binding is never module-qualified (xa-mod-enforce-loop).
[[nodiscard]] AlVal xae_mod_decl_auth(std::string hn, auto f, auto wown, bool hasauth, XaeStrIntMap ac) {
  const auto names = xae_mod_decl_names(hn, f);
  const auto own = al_if(((!al_is_pair(names)) || al_equal(hn, "extern-c")), [&]() { return nullptr; }, [&]() { return xae_name_mod(al_head(names)); });
  [[maybe_unused]] const auto _m = xae_mod_chk_names_own(names, own);
  const auto cr = [&]() -> AlVal {
    if (al_is_null(own)) {
      return al_cons(true, ac);
    } else if (!(al_equal(own, wown))) {
      return al_cons(nullptr, ac);
    } else if (!hasauth) {
      return al_cons(true, ac);
    } else {
      return xae_mod_ac_consume(
        (al_equal(hn, "trait") ? al_str(al_cat("trt:", al_head(names))) : al_str(al_cat("imp:", own))),
        ac
      );
    }
  }();
  if (al_truthy(al_head(cr))) {
    return cr;
  } else {
    return xae_raise(al_cat("Module error: identifier cannot contain '/': ", al_head(names)));
  }
}

/// Records all non-exported module definitions as qualified private keys mapped to their owning module.
[[nodiscard]] XaeStrMap xae_mod_add_privs_for(std::string mname, XaeStrList ks, XaeStrSet expmap, XaeStrMap acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto d = al_head(ks);
    if (al_has(expmap, d)) {
      return xae_mod_add_privs_for(mname, al_tail(ks), expmap, acc);
    } else {
      return xae_mod_add_privs_for(
        mname,
        al_tail(ks),
        expmap,
        al_put(acc, al_cat(mname, "/", d), mname)
      );
    }
  }
}

/// Builds the global map of private qualified module symbols used to enforce encapsulation after macro expansion.
[[nodiscard]] XaeStrMap xae_mod_build_privmap_loop(XaeStrList mns, std::unordered_map<std::string, std::vector<AlVal>> modmap, XaeStrMap acc) {
  if (al_is_null(mns)) {
    return acc;
  } else {
    const auto mn = al_head(mns);
    const auto mrec = al_get(modmap, mn);
    const auto expmap = al_at_c<0>(mrec);
    const auto defmap = al_at_c<1>(mrec);
    return xae_mod_build_privmap_loop(
      al_tail(mns),
      modmap,
      xae_mod_add_privs_for(mn, al_map_keys(defmap), expmap, acc)
    );
  }
}

/// Iteratively scans an AST tree and raises a Module error if any private symbol is referenced outside its owning module.
/// Impl helpers and specializations are checked as the names they are as private as (`xae-mod-priv-hit`).
[[nodiscard]] bool xae_mod_chk_priv_stk(std::vector<AlVal> stk, XaeStrMap privmap, auto ownmod) {
  if ((al_len(privmap) == int64_t{0}) || al_list_empty(stk)) {
    return true;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(x)) {
      const auto hit = xae_mod_priv_hit(al_string_downcase(al_str(x)), privmap);
      if ((!al_is_null(hit)) && (al_is_null(ownmod) || (!(al_equal(al_tail(hit), ownmod))))) {
        const auto low = al_head(hit);
        const auto sl = xae_mod_last_slash(low, int64_t{0}, int64_t{-1});
        const auto mem = al_if((sl < int64_t{0}), [&]() { return low; }, [&]() { return al_sub(low, al_fx_add(sl, int64_t{1}), al_len(low)); });
        return al_truthy(xae_raise(al_cat("Module error: symbol ", mem, " is not exported by module ", al_tail(hit))));
      } else {
        return xae_mod_chk_priv_stk(rem, privmap, ownmod);
      }
    } else if (al_is_pair(x)) {
      return xae_mod_chk_priv_stk(al_cons(al_head(x), al_cons(al_tail(x), rem)), privmap, ownmod);
    } else if (al_is_vec(x)) {
      return xae_mod_chk_priv_stk(
        xae_push_vec_work(x, al_fx_sub(al_len(x), int64_t{1}), rem),
        privmap,
        ownmod
      );
    } else {
      return xae_mod_chk_priv_stk(rem, privmap, ownmod);
    }
  }
}

/// Generated-name collision guard (twin of the compiler's xa-mod-chk-gen-collisions). Macro output in a `__xa_mod_top`
/// wrapper defines global names, so a same-named definition with a different form from another scope (a module, or
/// top-level code) would silently rebind the first scope's calls; such a pair is rejected. Tracked: every `/`-free
/// `def`/`def-`/`defun`/`defun-local` name and every helper a `/`-free `struct`/`defstruct`/`data` declaration
/// generates. One scope may repeat a name (last wins) until a second scope binds it; from then on every definition of
/// it, from any scope, must be equivalent. Every declaration's member names are checked for a forged `/` too
/// (`xae-mod-chk-decl-members`).
[[nodiscard]] bool xae_mod_chk_gen_collisions(std::vector<AlVal> forms, std::unordered_map<std::string, AlVal> seen) {
  const auto units = xae_mod_gen_units(xae_mod_gen_own_all(nullptr, forms, {}), {});
  return xae_mod_gen_scan(units, units, seen, nullptr, xae_mod_gen_decls(forms, {}));
}

/// Prepends `(own . x)` for every form x of `xs` (in order) onto `rest`.
[[nodiscard]] std::vector<AlVal> xae_mod_gen_own_all(auto own, AlVal xs, std::vector<AlVal> rest) {
  return al_append(xae_mod_gen_own_rev(own, xs, {}), rest);
}

/// `(own . x)` for each form x of `xs`, preserving order.
[[nodiscard]] std::vector<AlVal> xae_mod_gen_own_rev(auto own, AlVal xs, std::vector<AlVal> acc) {
  if (al_is_pair(xs)) {
    return xae_mod_gen_own_rev(own, al_tail(xs), al_cons(al_cons(own, al_head(xs)), acc));
  } else {
    return al_reverse(acc);
  }
}

/// Lowercase head of a top-level form with at least one argument, or "".
[[nodiscard]] std::string xae_mod_gen_head(auto f) {
  if (al_is_pair(f) &&
    al_is_sym(al_head(f)) &&
    (!al_is_null(al_head(f))) &&
    al_is_pair(al_tail(f))) {
    return al_string_downcase(al_str(al_head(f)));
  } else {
    return "";
  }
}

/// Whether `hn` is a definition head (`def`, `def-`, `defun`, `defun-local`).
[[nodiscard]] bool xae_mod_gen_def_head_p(std::string hn) {
  return (al_equal(hn, "def") ||
    al_equal(hn, "def-") ||
    al_equal(hn, "defun") ||
    al_equal(hn, "defun-local"));
}

/// Whether `hn` is a struct/data declaration head (`struct`, `defstruct`, `data`).
[[nodiscard]] bool xae_mod_gen_decl_head_p(std::string hn) {
  return (al_equal(hn, "struct") || al_equal(hn, "defstruct") || al_equal(hn, "data"));
}

/// The `(own . form)` units of the work list `stk`, in order: a `progn` body is spliced under its owner and the form of
/// a `(__xa_mod_top mod form)` wrapper belongs to module `mod` (nil owns top-level code).
[[nodiscard]] std::vector<AlVal> xae_mod_gen_units(std::vector<AlVal> stk, std::vector<AlVal> acc) {
  if (al_list_empty(stk)) {
    return al_reverse(acc);
  } else {
    const auto u = al_head(stk);
    const auto f = al_tail(u);
    const auto hn = xae_mod_gen_head(f);
    if (al_equal(hn, "__xa_mod_top") && al_is_pair(al_tail(al_tail(f)))) {
      return xae_mod_gen_units(
        al_cons(al_cons(al_head(al_tail(f)), al_nth(int64_t{2}, f)), al_tail(stk)),
        acc
      );
    } else if (al_equal(hn, "progn") && al_truthy(xae_proper_list_p(f))) {
      return xae_mod_gen_units(xae_mod_gen_own_all(al_head(u), al_tail(f), al_tail(stk)), acc);
    } else {
      return xae_mod_gen_units(al_tail(stk), al_cons(u, acc));
    }
  }
}

/// Lowercase header name of a definition or type declaration `f`, or "" when it has none.
[[nodiscard]] std::string xae_mod_gen_hdr_str(auto f) {
  const auto nm0 = xae_def_hdr_name(al_head(al_tail(f)));
  if (al_is_null(nm0)) {
    return "";
  } else {
    return al_string_downcase(al_str(nm0));
  }
}

/// Folds the guard over `rest`, a suffix of `units`; `seen` and `pins` as in `xae-mod-gen-note`, `decls` the declared
/// types of `xae-mod-gen-decls`.
[[nodiscard]] bool xae_mod_gen_scan(std::vector<AlVal> rest, std::vector<AlVal> units, std::unordered_map<std::string, AlVal> seen, auto pins, auto decls) {
  if (al_list_empty(rest)) {
    return true;
  } else {
    const auto own = al_head(al_head(rest));
    const auto f = al_tail(al_head(rest));
    const auto hn = xae_mod_gen_head(f);
    const auto r = [&]() -> AlVal {
      if (xae_mod_gen_def_head_p(hn)) {
        const auto nm = xae_mod_gen_hdr_str(f);
        if (al_equal(nm, "") || (al_string_find(nm, "/", int64_t{0}) >= int64_t{0})) {
          return al_cons(seen, pins);
        } else {
          return xae_mod_gen_note(
            nm,
            own,
            al_cons(((al_equal(hn, "def") || al_equal(hn, "defun")) ? al_sym("def") : al_sym("def-")), al_tail(f)),
            units,
            seen,
            pins,
            decls
          );
        }
      } else if (xae_mod_gen_decl_head_p(hn)) {
        [[maybe_unused]] const auto _m = xae_mod_chk_decl_members(hn, f, decls);
        return xae_mod_gen_note_all(
          xae_mod_gen_decl_names(hn, f, decls),
          own,
          al_list(
            al_sym("__xa_gen_decl"),
            al_cons((al_equal(hn, "data") ? al_sym("data") : al_sym("struct")), al_tail(f))
          ),
          units,
          seen,
          pins,
          decls
        );
      } else {
        return al_cons(seen, pins);
      }
    }();
    return xae_mod_gen_scan(al_tail(rest), units, al_head(r), al_tail(r), decls);
  }
}

/// `xae-mod-gen-note` for each of `names` with one shared `form`; returns `(seen . pins)`.
[[nodiscard]] AlVal xae_mod_gen_note_all(auto names, auto own, auto form, std::vector<AlVal> units, std::unordered_map<std::string, AlVal> seen, auto pins, auto decls) {
  if (al_is_null(names)) {
    return al_cons(seen, pins);
  } else {
    const auto r = xae_mod_gen_note(al_head(names), own, form, units, seen, pins, decls);
    return xae_mod_gen_note_all(al_tail(names), own, form, units, al_head(r), al_tail(r), decls);
  }
}

/// Records definition `form` of global name `nm` from scope `own` (a module name, nil for top-level code); returns
/// `(seen . pins)`. `seen` maps a name to `(first-own shared other-own form)`: while one scope owns the name it may
/// redefine it (last wins); an equivalent definition from another scope makes the name shared, and from then on every
/// definition from any scope must stay equivalent. Anything else raises, naming a scope other than `own`. `pins` is nil
/// until a comparison first needs `(list (xae-mod-gen-pins units (map) decls))` (xa-mod-gen-note).
[[nodiscard]] AlVal xae_mod_gen_note(std::string nm, auto own, auto form, std::vector<AlVal> units, std::unordered_map<std::string, AlVal> seen, auto pins, auto decls) {
  if (!(al_has(seen, nm))) {
    return al_cons(al_put(seen, nm, al_list(own, nullptr, nullptr, form)), pins);
  } else if (al_is_null(al_nth(int64_t{1}, al_get(seen, nm))) &&
    al_equal(own, al_nth(int64_t{0}, al_get(seen, nm)))) {
    return al_cons(al_put(seen, nm, al_list(own, nullptr, nullptr, form)), pins);
  } else {
    const auto e = al_get(seen, nm);
    const auto pins1 = al_if(((!al_is_null(pins)) || al_equal(al_nth(int64_t{3}, e), form)), [&]() { return pins; }, [&]() { return al_list(xae_mod_gen_pins(units, AlMap{}, decls)); });
    if (xae_mod_gen_same_p(al_nth(int64_t{3}, e), form, al_head(pins1))) {
      return al_cons(al_if(al_truthy(al_nth(int64_t{1}, e)), [&]() { return seen; }, [&]() { return al_put(seen, nm, al_list(al_nth(int64_t{0}, e), true, own, al_nth(int64_t{3}, e))); }), pins1);
    } else {
      return xae_raise(al_cat("Module error: generated definition `", nm, "` in ", xae_mod_gen_scope(own), " conflicts with the one in ", xae_mod_gen_scope(al_if((al_truthy(al_nth(int64_t{1}, e)) && al_equal(own, al_nth(int64_t{0}, e))), [&]() { return al_nth(int64_t{2}, e); }, [&]() { return al_nth(int64_t{0}, e); })), " (macro-generated definition names are global; give each expansion a distinct name)"));
    }
  }
}

/// Diagnostic name of a definition scope: `module NAME`, or `top-level code` for nil.
[[nodiscard]] std::string xae_mod_gen_scope(auto own) {
  if (al_is_null(own)) {
    return "top-level code";
  } else {
    return al_cat("module ", al_str(own));
  }
}

/// The global helper names (lowercase) a `/`-free struct/defstruct (`hn`) or data declaration `f` generates; nil for a
/// qualified or unnamed one; `decls` as in `xae-mod-gen-sfields` (xa-mod-gen-decl-names).
[[nodiscard]] std::vector<std::string> xae_mod_gen_decl_names(std::string hn, auto f, auto decls) {
  const auto nm = xae_mod_gen_hdr_str(f);
  if (al_equal(nm, "") || (al_string_find(nm, "/", int64_t{0}) >= int64_t{0})) {
    return {};
  } else if (al_equal(hn, "data")) {
    return xae_mod_gen_variant_names(
      al_tail(al_tail(f)),
      std::vector<std::string>{al_cat(nm, "-p")}
    );
  } else {
    return xae_mres_field_names(
      nm,
      xae_mod_gen_sfields(al_head(al_tail(f)), al_tail(al_tail(f)), decls),
      al_list(al_cat("make-", nm), al_cat(nm, "-p"))
    );
  }
}

/// Field specs of struct specs `r2` (header `hdr`), read as `xae-defstruct-raw-fields` does: a lone list spec `(a X)`
/// is the typed field `a` when X is surely a type (`xae-mod-gen-sure-type-p`, with the declared types `decls`);
/// otherwise it may be the old-syntax field list `a X ...`, decided later against the type table, whose names include
/// the typed reading's, so its elements are returned (xa-mod-gen-sfields, which also takes an inline refinement).
[[nodiscard]] AlVal xae_mod_gen_sfields(auto hdr, auto r2, auto decls) {
  const auto f0 = al_if((al_is_pair(r2) && al_is_null(al_tail(r2))), [&]() { return al_head(r2); }, [&]() { return nullptr; });
  if (!al_is_pair(f0)) {
    return r2;
  } else if (al_is_sym(al_head(f0)) &&
    al_is_pair(al_tail(f0)) &&
    al_is_null(al_tail(al_tail(f0))) &&
    xae_mod_gen_sure_type_p(al_head(al_tail(f0)), hdr, decls)) {
    return r2;
  } else {
    return f0;
  }
}

/// Whether field type `x` is a type to the struct reader whatever else the program declares: a type application
/// `(C ...)`, a `/`-qualified name, a `!` name (a unique container), a builtin type both readers take bare
/// (`xae-mod-gen-builtin-type-p`), a declared type of `decls` or one of header `hdr`'s type parameters
/// (xa-mod-gen-sure-type-p).
[[nodiscard]] bool xae_mod_gen_sure_type_p(auto x, auto hdr, auto decls) {
  if (al_truthy(xae_t21a_ntbase_p(x))) {
    return true;
  } else if (al_is_pair(x)) {
    return (al_is_sym(al_head(x)) && (!al_is_null(al_head(x))) && al_truthy(xae_proper_list_p(x)));
  } else if (al_is_sym(x) && (!al_is_null(x))) {
    const auto s = al_string_downcase(al_str(x));
    return ((al_string_find(s, "/", int64_t{0}) >= int64_t{0}) ||
      ((al_len(s) > int64_t{1}) && (al_at_c<0>(s) == int64_t{33})) ||
      xae_mod_gen_builtin_type_p(x, s) ||
      al_has(decls, s) ||
      (al_is_pair(hdr) && xae_mod_gen_sym_in_p(s, al_tail(hdr))));
  } else {
    return false;
  }
}

/// Builtin type names (`s`, lowercase of symbol `x`) both struct readers take as a bare field type: the known type names
/// but the keywords and non-type spellings the compiler's reader refuses (xa-mod-gen-builtin-type-p).
[[nodiscard]] bool xae_mod_gen_builtin_type_p(auto x, std::string s) {
  return (al_truthy(xae_known_type_sym_p(x)) &&
    (!(al_equal(s, "values") ||
      al_equal(s, "struct") ||
      al_equal(s, "data") ||
      al_equal(s, "type") ||
      al_equal(s, "module") ||
      al_equal(s, "import") ||
      al_equal(s, "t") ||
      al_equal(s, "nil") ||
      al_equal(s, "_") ||
      al_equal(s, "?") ||
      al_equal(s, "tuple"))));
}

/// The lowercase names (a set) of the struct, defstruct, data and type declarations written directly at top level or as
/// the form of a `(__xa_mod_top mod form)` wrapper, all registered by the prescan before any struct is read; the
/// compiler's reader leaves a `progn` body's declarations unknown, so neither tool counts them (xa-mod-gen-decls).
[[nodiscard]] std::unordered_map<std::string, AlVal> xae_mod_gen_decls(std::vector<AlVal> forms, std::unordered_map<std::string, AlVal> acc) {
  if (!al_is_pair(forms)) {
    return acc;
  } else {
    const auto f0 = al_head(forms);
    const auto f = [&]() -> AlVal {
      if (al_equal(xae_mod_gen_head(f0), "__xa_mod_top") &&
        al_is_pair(al_tail(al_tail(f0))) &&
        al_is_null(al_tail(al_tail(al_tail(f0))))) {
        return al_nth(int64_t{2}, f0);
      } else {
        return f0;
      }
    }();
    const auto hn = xae_mod_gen_head(f);
    const auto hdr = al_if(al_equal(hn, ""), [&]() { return nullptr; }, [&]() { return al_head(al_tail(f)); });
    const auto ok = [&]() -> AlVal {
      if (al_equal(hn, "type")) {
        return (xae_proper_list_len_loop(f, int64_t{0}) == int64_t{3});
      } else if (xae_mod_gen_decl_head_p(hn)) {
        return (al_is_sym(hdr) ||
          (al_is_pair(hdr) && (xae_proper_list_len_loop(al_tail(hdr), int64_t{0}) > int64_t{0})));
      } else {
        return nullptr;
      }
    }();
    const auto nm = al_if(al_truthy(ok), [&]() { return xae_mod_gen_hdr_str(f); }, [&]() { return ""; });
    return xae_mod_gen_decls(
      al_tail(forms),
      al_if(al_equal(nm, ""), [&]() { return acc; }, [&]() { return al_put(acc, nm, true); })
    );
  }
}

/// Rejects a forged `/` in a member name of struct/defstruct/data declaration `f` (head `hn`): every struct field (read
/// with `decls`) and variant field must be `/`-free under any type name, and every variant too under an unqualified type;
/// a module's own flattened `(data m/T m/V ...)` keeps each variant under its type's prefix `m/` (xa-mod-chk-decl-members).
[[nodiscard]] bool xae_mod_chk_decl_members(std::string hn, auto f, auto decls) {
  const auto nm = xae_mod_gen_hdr_str(f);
  const auto sl = xae_mod_last_slash(nm, int64_t{0}, int64_t{-1});
  if (al_equal(hn, "data")) {
    return xae_mod_chk_variant_members(
      al_tail(al_tail(f)),
      ((sl < int64_t{0}) ? al_str("") : al_str(al_sub(nm, int64_t{0}, al_fx_add(sl, int64_t{1}))))
    );
  } else {
    return xae_mod_chk_no_slash_names(xae_mod_gen_sfields(al_head(al_tail(f)), al_tail(al_tail(f)), decls));
  }
}

/// Checks data variants `vars` for `xae-mod-chk-decl-members`: a variant name may carry `/` only inside the prefix `pfx`
/// of its qualified type (empty for an unqualified type), and a variant field never.
[[nodiscard]] bool xae_mod_chk_variant_members(auto vars, std::string pfx) {
  if (!al_is_pair(vars)) {
    return true;
  } else {
    const auto v = al_head(vars);
    const auto vs = al_if(al_is_pair(v), [&]() { return al_head(v); }, [&]() { return v; });
    const auto vn = al_if((al_is_sym(vs) && (!al_is_null(vs))), [&]() { return al_string_downcase(al_str(vs)); }, [&]() { return ""; });
    const auto own_p = ((al_len(pfx) > int64_t{0}) &&
      (al_len(vn) >= al_len(pfx)) &&
      al_equal(al_sub(vn, int64_t{0}, al_len(pfx)), pfx));
    [[maybe_unused]] const auto _vn = al_if((al_string_find(vn, "/", (al_truthy(own_p) ? al_len(pfx) : int64_t{0})) >= int64_t{0}), [&]() { return xae_raise(al_cat("Module error: identifier cannot contain '/': ", al_str(vs))); }, [&]() { return true; });
    [[maybe_unused]] const auto _vf = (al_is_pair(v) ? xae_mod_chk_no_slash_names(al_tail(v)) : true);
    return xae_mod_chk_variant_members(al_tail(vars), pfx);
  }
}

/// Rejects a `/` in the name of any field spec of `specs` (a bare name or `(name T ...)`).
[[nodiscard]] bool xae_mod_chk_no_slash_names(auto specs) {
  if (!al_is_pair(specs)) {
    return true;
  } else {
    const auto fs = xae_mres_field_sym(al_head(specs));
    [[maybe_unused]] const auto _ok = [&]() -> AlVal {
      if (al_is_sym(fs) &&
        (!al_is_null(fs)) &&
        (al_string_find(al_str(fs), "/", int64_t{0}) >= int64_t{0})) {
        return xae_raise(al_cat("Module error: identifier cannot contain '/': ", al_str(fs)));
      } else {
        return true;
      }
    }();
    return xae_mod_chk_no_slash_names(al_tail(specs));
  }
}

/// The field specs of struct specs `r2` that name a field however the reader takes a lone list spec: a lone `(a X)`
/// gives only `a` (X is a field only when it is no type, so then it carries no `/`); every other spec list is all
/// fields (xa-mod-gen-sure-fields).
[[nodiscard]] AlVal xae_mod_gen_sure_fields(auto r2) {
  const auto f0 = al_if((al_is_pair(r2) && al_is_null(al_tail(r2))), [&]() { return al_head(r2); }, [&]() { return nullptr; });
  if (!al_is_pair(f0)) {
    return r2;
  } else if (al_is_sym(al_head(f0)) && al_is_pair(al_tail(f0)) && al_is_null(al_tail(al_tail(f0)))) {
    return al_list(al_head(f0));
  } else {
    return f0;
  }
}

/// Whether some symbol of list `xs` has the lowercase name `s`.
[[nodiscard]] bool xae_mod_gen_sym_in_p(std::string s, auto xs) {
  if (!al_is_pair(xs)) {
    return false;
  } else if (al_is_sym(al_head(xs)) &&
    (!al_is_null(al_head(xs))) &&
    al_equal(al_string_downcase(al_str(al_head(xs))), s)) {
    return true;
  } else {
    return xae_mod_gen_sym_in_p(s, al_tail(xs));
  }
}

/// The `/`-free constructor, predicate and field accessor names of data variants `vars`, onto `acc`.
[[nodiscard]] std::vector<std::string> xae_mod_gen_variant_names(auto vars, std::vector<std::string> acc) {
  if (!al_is_pair(vars)) {
    return acc;
  } else {
    const auto v = al_head(vars);
    const auto vs = al_if(al_is_pair(v), [&]() { return al_head(v); }, [&]() { return v; });
    const auto vn = al_if((al_is_sym(vs) && (!al_is_null(vs))), [&]() { return al_string_downcase(al_str(vs)); }, [&]() { return ""; });
    return xae_mod_gen_variant_names(
      al_tail(vars),
      [&]() -> AlVal {
        if (al_equal(vn, "") || (al_string_find(vn, "/", int64_t{0}) >= int64_t{0})) {
          return acc;
        } else if (al_is_pair(v)) {
          return xae_mres_vfield_names(vn, al_tail(v), al_cons(vn, al_cons(al_cat(vn, "-p"), acc)));
        } else {
          return al_cons(vn, al_cons(al_cat(vn, "-p"), acc));
        }
      }()
    );
  }
}

/// True when generated definitions `a` and `b` are equal up to a consistent renaming of the gensym ids (`__mg_<id>_`) of
/// their local names; a gensym in `pins` (it names a global or is used as data) must match exactly (xa-mod-gen-same-p).
[[nodiscard]] bool xae_mod_gen_same_p(auto a, auto b, auto pins) {
  return (al_equal(a, b) ||
    al_equal(xae_mod_gen_canon(std::vector<AlVal>{a}, {}, AlMap{}, int64_t{0}, pins), xae_mod_gen_canon(std::vector<AlVal>{b}, {}, AlMap{}, int64_t{0}, pins)));
}

/// Gensym id span of a lowercase symbol name: `(start . end)` of `__mg_<digits>` (end at the `_` after the digits), or
/// nil when the name carries no gensym (the compiler's xa-mpm-mg-span).
[[nodiscard]] AlVal xae_mod_gen_mg_span(std::string s) {
  const auto i = al_string_find(s, "__mg_", int64_t{0});
  if (i < int64_t{0}) {
    return nullptr;
  } else {
    const auto j = xae_mod_gen_digits_end(s, al_fx_add(i, int64_t{5}), al_len(s));
    if ((j > al_fx_add(i, int64_t{5})) && (j < al_len(s)) && (al_at(s, j) == int64_t{95})) {
      return al_cons(i, j);
    } else {
      return nullptr;
    }
  }
}

/// Index of the first non-digit byte of `s` at or after `i`.
[[nodiscard]] int64_t xae_mod_gen_digits_end(std::string s, int64_t i, int64_t n) {
  if ((i < n) && (al_at(s, i) >= int64_t{48}) && (al_at(s, i) <= int64_t{57})) {
    return xae_mod_gen_digits_end(s, al_fx_add(i, int64_t{1}), n);
  } else {
    return i;
  }
}

/// Flattens a work list of forms into canonical tokens (reversed), renumbering gensym ids by first occurrence (tag "g")
/// except in the names of `pins`, which stay plain symbols (tag "s", exact case) like every other symbol.
[[nodiscard]] std::vector<AlVal> xae_mod_gen_canon(std::vector<AlVal> stk, std::vector<AlVal> acc, auto idmap, int64_t nid, auto pins) {
  if (al_list_empty(stk)) {
    return acc;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_null(x)) {
      return xae_mod_gen_canon(rem, al_cons(al_cons("n", nullptr), acc), idmap, nid, pins);
    } else if (al_is_sym(x)) {
      const auto s = al_str(x);
      const auto ls = al_string_downcase(s);
      const auto sp = al_if(((!al_is_null(pins)) && al_has(pins, ls)), [&]() { return nullptr; }, [&]() { return xae_mod_gen_mg_span(ls); });
      if (al_is_null(sp)) {
        return xae_mod_gen_canon(rem, al_cons(al_cons("s", s), acc), idmap, nid, pins);
      } else {
        const auto id = al_sub(s, al_fx_add(al_head(sp), int64_t{5}), al_tail(sp));
        const auto k = al_if(al_has(idmap, id), [&]() { return al_get(idmap, id); }, [&]() { return nid; });
        return xae_mod_gen_canon(
          rem,
          al_cons(al_cons("g", al_cat(al_sub(s, int64_t{0}, al_head(sp)), "__mg_c", al_str(k), al_sub(s, al_tail(sp), al_len(s)))), acc),
          al_if(al_has(idmap, id), [&]() { return idmap; }, [&]() { return al_put(idmap, id, k); }),
          al_if(al_has(idmap, id), [&]() { return nid; }, [&]() { return al_fx_add(nid, int64_t{1}); }),
          pins
        );
      }
    } else if (al_is_pair(x)) {
      return xae_mod_gen_canon(
        al_cons(al_head(x), al_cons(al_tail(x), rem)),
        al_cons(al_cons("p", nullptr), acc),
        idmap,
        nid,
        pins
      );
    } else if (al_is_vec(x)) {
      return xae_mod_gen_canon(
        xae_push_vec_work(x, al_fx_sub(al_len(x), int64_t{1}), rem),
        al_cons(al_cons("v", al_len(x)), acc),
        idmap,
        nid,
        pins
      );
    } else {
      return xae_mod_gen_canon(rem, al_cons(al_cons("a", x), acc), idmap, nid, pins);
    }
  }
}

/// The gensym-bearing (`__mg_`) names (lowercase set) that `xae-mod-gen-same-p` must compare exactly, over the top-level
/// `units`: global names (definition names, struct/data type and helper names, read with the declared types `decls`)
/// and every gensym used as data (`xae-mod-gen-pin-walk`); in any other top-level form, every gensym (xa-mod-gen-pins).
[[nodiscard]] AlVal xae_mod_gen_pins(std::vector<AlVal> units, auto acc, auto decls) {
  if (al_list_empty(units)) {
    return acc;
  } else {
    const auto f = al_tail(al_head(units));
    const auto hn = xae_mod_gen_head(f);
    return xae_mod_gen_pins(
      al_tail(units),
      [&]() -> AlVal {
        if (xae_mod_gen_def_head_p(hn)) {
          return xae_mod_gen_pin_walk(
            std::vector<AlVal>{al_cons(f, nullptr)},
            xae_mod_gen_pin_strs(al_list(xae_mod_gen_hdr_str(f)), acc)
          );
        } else if (xae_mod_gen_decl_head_p(hn)) {
          return xae_mod_gen_pin_walk(
            std::vector<AlVal>{al_cons(f, nullptr)},
            xae_mod_gen_pin_strs(
              al_cons(xae_mod_gen_hdr_str(f), xae_mod_gen_decl_names(hn, f, decls)),
              acc
            )
          );
        } else {
          return xae_mod_gen_pin_walk(std::vector<AlVal>{al_cons(f, true)}, acc);
        }
      }(),
      decls
    );
  }
}

/// Adds each gensym-bearing name of `strs` to the set `acc`.
[[nodiscard]] AlVal xae_mod_gen_pin_strs(auto strs, auto acc) {
  if (al_is_null(strs)) {
    return acc;
  } else if (al_string_find(al_head(strs), "__mg_", int64_t{0}) >= int64_t{0}) {
    return xae_mod_gen_pin_strs(al_tail(strs), al_put(acc, al_head(strs), true));
  } else {
    return xae_mod_gen_pin_strs(al_tail(strs), acc);
  }
}

/// Adds to the set `acc` the lowercase name of every gensym-bearing symbol of the work list `stk` of `(x . data)` items
/// that sits in a data position (`data` non-nil): under `quote`, in a vector literal (a raw vector or its `__xa_vec_lit`
/// form), among `case` keys, as the key of a `(record ...)` / `(!record ...)` field (a map key), or inside a `quasiquote`
/// template, whose depth `data` counts so an evaluated `,x` / `,@x` hole stays code (xa-mod-gen-pin-walk).
[[nodiscard]] AlVal xae_mod_gen_pin_walk(std::vector<AlVal> stk, auto acc) {
  if (al_list_empty(stk)) {
    return acc;
  } else {
    const auto x = al_head(al_head(stk));
    const auto d = al_tail(al_head(stk));
    const auto rem = al_tail(stk);
    const auto hn = al_if((al_is_pair(x) && al_is_sym(al_head(x)) && (!al_is_null(al_head(x)))), [&]() { return al_string_downcase(al_str(al_head(x))); }, [&]() { return ""; });
    if (al_is_sym(x) && (!al_is_null(x))) {
      return xae_mod_gen_pin_walk(
        rem,
        al_if(al_truthy(d), [&]() { return xae_mod_gen_pin_strs(al_list(al_string_downcase(al_str(x))), acc); }, [&]() { return acc; })
      );
    } else if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
      return xae_mod_gen_pin_walk(al_cons(al_cons(al_tail(x), true), rem), acc);
    } else if (al_equal(hn, "quasiquote")) {
      return xae_mod_gen_pin_walk(
        al_cons(al_cons(al_tail(x), [&]() -> AlVal {
          if (al_is_null(d)) {
            return int64_t{1};
          } else if (al_eq(d, true)) {
            return true;
          } else {
            return al_fx_add(d, int64_t{1});
          }
        }()), rem),
        acc
      );
    } else if ((al_equal(hn, "unquote") || al_equal(hn, "unquote-splicing")) && al_is_int(d)) {
      return xae_mod_gen_pin_walk(
        al_cons(al_cons(al_tail(x), al_if((d > int64_t{1}), [&]() { return al_fx_sub(d, int64_t{1}); }, [&]() { return nullptr; })), rem),
        acc
      );
    } else if (al_equal(hn, "case") && al_is_pair(al_tail(x))) {
      return xae_mod_gen_pin_walk(
        al_cons(al_cons(al_head(al_tail(x)), d), xae_mod_gen_pin_clauses(al_tail(al_tail(x)), d, rem)),
        acc
      );
    } else if (al_equal(hn, "record") || al_equal(hn, "!record")) {
      return xae_mod_gen_pin_walk(xae_mod_gen_pin_rec(al_tail(x), d, rem), acc);
    } else if (al_is_pair(x)) {
      return xae_mod_gen_pin_walk(
        al_cons(al_cons(al_head(x), d), al_cons(al_cons(al_tail(x), d), rem)),
        acc
      );
    } else if (al_is_vec(x)) {
      return xae_mod_gen_pin_walk(xae_mod_gen_pin_vec(x, int64_t{0}, al_len(x), rem), acc);
    } else {
      return xae_mod_gen_pin_walk(rem, acc);
    }
  }
}

/// Pushes the items `its` of a record type onto `rem` for `xae-mod-gen-pin-walk`: each field's key as data, the rest of
/// the field (`:opt` and its type) and every other item (`&open` and a row variable) as `d` (xa-mod-gen-pin-rec).
[[nodiscard]] std::vector<AlVal> xae_mod_gen_pin_rec(auto its, auto d, std::vector<AlVal> rem) {
  if (!al_is_pair(its)) {
    return al_cons(al_cons(its, d), rem);
  } else if (al_is_pair(al_head(its))) {
    return xae_mod_gen_pin_rec(
      al_tail(its),
      d,
      al_cons(al_cons(al_head(al_head(its)), true), al_cons(al_cons(al_tail(al_head(its)), d), rem))
    );
  } else {
    return xae_mod_gen_pin_rec(al_tail(its), d, al_cons(al_cons(al_head(its), d), rem));
  }
}

/// Pushes the elements of vector `v` from index `i` onto `rem` as data items.
[[nodiscard]] std::vector<AlVal> xae_mod_gen_pin_vec(auto v, int64_t i, int64_t n, std::vector<AlVal> rem) {
  if (i >= n) {
    return rem;
  } else {
    return xae_mod_gen_pin_vec(
      v,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(al_cons(al_at(v, i), true), rem)
    );
  }
}

/// Pushes the `case` clauses `cls` onto `rem` for `xae-mod-gen-pin-walk`: each clause's keys as data, its body as `d`.
[[nodiscard]] std::vector<AlVal> xae_mod_gen_pin_clauses(auto cls, auto d, std::vector<AlVal> rem) {
  if (!al_is_pair(cls)) {
    return al_cons(al_cons(cls, d), rem);
  } else if (al_is_pair(al_head(cls))) {
    return xae_mod_gen_pin_clauses(
      al_tail(cls),
      d,
      al_cons(al_cons(al_head(al_head(cls)), true), al_cons(al_cons(al_tail(al_head(cls)), d), rem))
    );
  } else {
    return xae_mod_gen_pin_clauses(al_tail(cls), d, al_cons(al_cons(al_head(cls), d), rem));
  }
}

/// Enforces module privacy and authorized qualified declarations across top-level forms, unwrapping `__xa_mod_top` markers
/// and splicing every proper `progn` body (wrapped bodies stay with their module), whose declarations the evaluator runs
/// as top-level ones.
[[nodiscard]] std::vector<AlVal> xae_mod_enforce_privs_loop(std::vector<AlVal> forms, XaeStrMap privmap, bool hasauth, XaeStrIntMap authcounts, std::vector<AlVal> acc) {
  if (al_list_empty(forms)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_is_sym(al_head(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "progn") && al_truthy(xae_proper_list_p(f))) {
        return xae_mod_enforce_privs_loop(
          al_append(al_tail(f), al_tail(forms)),
          privmap,
          hasauth,
          authcounts,
          acc
        );
      } else if (al_equal(hn, "__xa_mod_top") &&
        al_is_pair(al_tail(f)) &&
        al_is_pair(al_tail(al_tail(f))) &&
        al_is_null(al_tail(al_tail(al_tail(f)))) &&
        al_equal(xae_mod_gen_head(al_nth(int64_t{2}, f)), "progn") &&
        al_truthy(xae_proper_list_p(al_nth(int64_t{2}, f)))) {
        return xae_mod_enforce_privs_loop(
          al_append(al_reverse(xae_mac_wrap_mtop_onto(al_head(al_tail(f)), al_tail(al_nth(int64_t{2}, f)), nullptr)), al_tail(forms)),
          privmap,
          hasauth,
          authcounts,
          acc
        );
      } else if (al_equal(hn, "__xa_mod_top") &&
        al_is_pair(al_tail(f)) &&
        al_is_pair(al_tail(al_tail(f))) &&
        al_is_null(al_tail(al_tail(al_tail(f))))) {
        const auto own = al_head(al_tail(f));
        const auto inn = al_nth(int64_t{2}, f);
        const auto ihn = xae_mod_gen_head(inn);
        [[maybe_unused]] const auto _ns = xae_mod_chk_mtop_inner_def(inn);
        const auto cr = al_if((al_equal(ihn, "trait") || al_equal(ihn, "impl")), [&]() { return xae_mod_decl_auth(ihn, inn, own, hasauth, authcounts); }, [&]() { return al_cons(true, authcounts); });
        [[maybe_unused]] const auto _ok = xae_mod_chk_priv_stk(std::vector<AlVal>{inn}, privmap, own);
        return xae_mod_enforce_privs_loop(
          al_tail(forms),
          privmap,
          hasauth,
          al_tail(cr),
          al_cons(inn, acc)
        );
      } else if (al_equal(hn, "trait") || al_equal(hn, "impl") || al_equal(hn, "extern-c")) {
        const auto cr = xae_mod_decl_auth(hn, f, nullptr, hasauth, authcounts);
        [[maybe_unused]] const auto _ok = xae_mod_chk_priv_stk(std::vector<AlVal>{f}, privmap, nullptr);
        return xae_mod_enforce_privs_loop(
          al_tail(forms),
          privmap,
          hasauth,
          al_tail(cr),
          al_cons(f, acc)
        );
      } else if ((al_equal(hn, "def") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun-local")) &&
        al_is_pair(al_tail(f)) &&
        (!al_is_null(xae_def_hdr_name(al_head(al_tail(f)))))) {
        const auto fn0 = xae_def_hdr_name(al_head(al_tail(f)));
        const auto lowfn = al_string_downcase(al_str(fn0));
        const auto hassl = (al_string_find(lowfn, "/", int64_t{0}) >= int64_t{0});
        const auto cr = al_if((al_truthy(hassl) && hasauth), [&]() { return xae_mod_ac_consume(al_cat("fn:", lowfn), authcounts); }, [&]() { return al_cons(true, authcounts); });
        [[maybe_unused]] const auto _auth = al_if(al_truthy(al_head(cr)), [&]() { return true; }, [&]() { return xae_raise(al_cat("Module error: identifier cannot contain '/': ", al_str(fn0))); });
        const auto own = al_if(al_truthy(hassl), [&]() { return xae_mod_priv_of_fn(lowfn); }, [&]() { return nullptr; });
        const auto chk = al_if(al_is_pair(al_head(al_tail(f))), [&]() { return al_cons(al_tail(al_head(al_tail(f))), al_tail(al_tail(f))); }, [&]() { return al_tail(al_tail(f)); });
        [[maybe_unused]] const auto _ok = xae_mod_chk_priv_stk(std::vector<AlVal>{chk}, privmap, own);
        return xae_mod_enforce_privs_loop(
          al_tail(forms),
          privmap,
          hasauth,
          al_tail(cr),
          al_cons(f, acc)
        );
      } else if (al_equal(hn, "defmacro") &&
        al_is_pair(al_tail(f)) &&
        al_is_sym(al_head(al_tail(f))) &&
        (!al_is_null(al_head(al_tail(f))))) {
        const auto fn0 = al_head(al_tail(f));
        const auto lowfn = al_string_downcase(al_str(fn0));
        const auto hassl = (al_string_find(lowfn, "/", int64_t{0}) >= int64_t{0});
        const auto cr = al_if((al_truthy(hassl) && hasauth), [&]() { return xae_mod_ac_consume(al_cat("mac:", lowfn), authcounts); }, [&]() { return al_cons(true, authcounts); });
        [[maybe_unused]] const auto _auth = al_if(al_truthy(al_head(cr)), [&]() { return true; }, [&]() { return xae_raise(al_cat("Module error: identifier cannot contain '/': ", al_str(fn0))); });
        const auto own = al_if(al_truthy(hassl), [&]() { return xae_mod_priv_of_fn(lowfn); }, [&]() { return nullptr; });
        [[maybe_unused]] const auto _ok = xae_mod_chk_priv_stk(std::vector<AlVal>{al_tail(al_tail(f))}, privmap, own);
        return xae_mod_enforce_privs_loop(
          al_tail(forms),
          privmap,
          hasauth,
          al_tail(cr),
          al_cons(f, acc)
        );
      } else if ((al_equal(hn, "struct") ||
          al_equal(hn, "defstruct") ||
          al_equal(hn, "data") ||
          al_equal(hn, "type")) &&
        al_is_pair(al_tail(f)) &&
        (!al_is_null(xae_def_hdr_name(al_head(al_tail(f)))))) {
        const auto tn0 = xae_def_hdr_name(al_head(al_tail(f)));
        const auto lowt = al_string_downcase(al_str(tn0));
        const auto hassl = (al_string_find(lowt, "/", int64_t{0}) >= int64_t{0});
        const auto cr = al_if((al_truthy(hassl) && hasauth), [&]() { return xae_mod_ac_consume(al_cat("typ:", lowt), authcounts); }, [&]() { return al_cons(true, authcounts); });
        [[maybe_unused]] const auto _auth = al_if(al_truthy(al_head(cr)), [&]() { return true; }, [&]() { return xae_raise(al_cat("Module error: identifier cannot contain '/': ", lowt)); });
        const auto own = al_if(al_truthy(hassl), [&]() { return xae_mod_priv_of_fn(lowt); }, [&]() { return nullptr; });
        [[maybe_unused]] const auto _ok = xae_mod_chk_priv_stk(std::vector<AlVal>{al_tail(al_tail(f))}, privmap, own);
        return xae_mod_enforce_privs_loop(
          al_tail(forms),
          privmap,
          hasauth,
          al_tail(cr),
          al_cons(f, acc)
        );
      } else if (al_equal(hn, "export")) {
        [[maybe_unused]] const auto _ok = xae_mod_chk_export_priv(al_tail(f), privmap);
        return xae_mod_enforce_privs_loop(
          al_tail(forms),
          privmap,
          hasauth,
          authcounts,
          al_cons(f, acc)
        );
      } else {
        [[maybe_unused]] const auto _ok = xae_mod_chk_priv_stk(std::vector<AlVal>{f}, privmap, nullptr);
        return xae_mod_enforce_privs_loop(
          al_tail(forms),
          privmap,
          hasauth,
          authcounts,
          al_cons(f, acc)
        );
      }
    } else {
      [[maybe_unused]] const auto _ok = xae_mod_chk_priv_stk(std::vector<AlVal>{f}, privmap, nullptr);
      return xae_mod_enforce_privs_loop(
        al_tail(forms),
        privmap,
        hasauth,
        authcounts,
        al_cons(f, acc)
      );
    }
  }
}

/// True for an XAO prelude-mangled name `__xam_p<digit>...` (xa-mod-xam-mangled-p).
[[nodiscard]] AlVal xae_mres_xam_mangled_p(auto nm) {
  return al_and(
    (al_len(nm) >= int64_t{8}),
    [&]() -> AlVal {
      return al_and(
        al_equal(al_sub(nm, int64_t{0}, int64_t{7}), "__xam_p"),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto c = al_at_c<7>(nm);
            return ((c >= int64_t{48}) && (c <= int64_t{57}));
          }();
        }
      );
    }
  );
}

/// `(module . member)` of a lowercase `<mod>/<name>` definition name; nil for an unqualified name, a name with an empty
/// part or an XAO prelude mangling.
[[nodiscard]] AlVal xae_mres_split(auto nm) {
  const auto sl = xae_mod_last_slash(nm, int64_t{0}, int64_t{-1});
  if ((sl < int64_t{1}) ||
    (al_fx_add(sl, int64_t{1}) == al_len(nm)) ||
    al_truthy(xae_mres_xam_mangled_p(nm))) {
    return nullptr;
  } else {
    return al_cons(al_sub(nm, int64_t{0}, sl), al_sub(nm, al_fx_add(sl, int64_t{1}), al_len(nm)));
  }
}

/// Member part of a lowercase, possibly `<mod>/`-qualified, name.
[[nodiscard]] AlVal xae_mres_member(auto nm) {
  const auto sl = xae_mod_last_slash(nm, int64_t{0}, int64_t{-1});
  if (sl < int64_t{0}) {
    return nm;
  } else {
    return al_sub(nm, al_fx_add(sl, int64_t{1}), al_len(nm));
  }
}

/// Name symbol of a struct or variant field spec (a bare symbol or `(name type ...)`).
[[nodiscard]] AlVal xae_mres_field_sym(auto spec) {
  if (al_is_pair(spec)) {
    return al_head(spec);
  } else {
    return spec;
  }
}

/// The accessor and updater names `<s>-<field>` and `<s>-with-<field>` of a struct's fields, onto `acc`.
[[nodiscard]] AlVal xae_mres_field_names(auto s, auto fields, auto acc) {
  if (!al_is_pair(fields)) {
    return acc;
  } else {
    const auto fs = xae_mres_field_sym(al_head(fields));
    return xae_mres_field_names(
      s,
      al_tail(fields),
      [&]() -> AlVal {
        if (al_is_sym(fs) && (!al_is_null(fs))) {
          const auto fnm = al_string_downcase(al_str(fs));
          return al_cons(al_cat(s, "-", fnm), al_cons(al_cat(s, "-with-", fnm), acc));
        } else {
          return acc;
        }
      }()
    );
  }
}

/// The accessor names `<v>-<field>` of a data variant's fields, onto `acc`.
[[nodiscard]] AlVal xae_mres_vfield_names(auto v, auto fields, auto acc) {
  if (!al_is_pair(fields)) {
    return acc;
  } else {
    const auto fs = xae_mres_field_sym(al_head(fields));
    return xae_mres_vfield_names(
      v,
      al_tail(fields),
      al_if((al_is_sym(fs) && (!al_is_null(fs))), [&]() { return al_cons(al_cat(v, "-", al_string_downcase(al_str(fs))), acc); }, [&]() { return acc; })
    );
  }
}

/// The constructor, predicate and accessor names of data variants, onto `acc`.
[[nodiscard]] AlVal xae_mres_variant_names(auto vars, auto acc) {
  if (!al_is_pair(vars)) {
    return acc;
  } else {
    const auto v = al_head(vars);
    const auto vs = al_if(al_is_pair(v), [&]() { return al_head(v); }, [&]() { return v; });
    const auto vn = al_if((al_is_sym(vs) && (!al_is_null(vs))), [&]() { return xae_mres_member(al_string_downcase(al_str(vs))); }, [&]() { return nullptr; });
    return xae_mres_variant_names(
      al_tail(vars),
      [&]() -> AlVal {
        if (al_is_null(vn)) {
          return acc;
        } else if (al_is_pair(v)) {
          return xae_mres_vfield_names(vn, al_tail(v), al_cons(vn, al_cons(al_cat(vn, "-p"), acc)));
        } else {
          return al_cons(vn, al_cons(al_cat(vn, "-p"), acc));
        }
      }()
    );
  }
}

/// The function names a module definition form with head `hn` and member name `nm` binds: the name of a definition,
/// or the helpers a struct/defstruct or data declaration generates.
[[nodiscard]] AlVal xae_mres_form_names(auto hn, auto f, auto nm) {
  if (al_equal(hn, "struct") || al_equal(hn, "defstruct")) {
    return xae_mres_field_names(
      nm,
      al_tail(al_tail(f)),
      al_list(al_cat("make-", nm), al_cat(nm, "-p"))
    );
  } else if (al_equal(hn, "data")) {
    return xae_mres_variant_names(al_tail(al_tail(f)), al_list(al_cat(nm, "-p")));
  } else {
    return al_list(nm);
  }
}

/// Add each of `names` to the set `acc`, skipping macro-time helper copies (`__xa_mh_*`).
[[nodiscard]] AlVal xae_mres_put_all(auto names, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else if ((al_len(al_head(names)) >= int64_t{8}) &&
    al_equal(al_sub(al_head(names), int64_t{0}, int64_t{8}), "__xa_mh_")) {
    return xae_mres_put_all(al_tail(names), acc);
  } else {
    return xae_mres_put_all(al_tail(names), al_put(acc, al_head(names), true));
  }
}

/// Index the module function names of the top-level forms: each module maps to the names its own `<mod>/<name>`
/// definitions and struct/data declarations bind. Macro output in a `__xa_mod_top` wrapper defines global names and
/// belongs to no module (xa-mres-index).
[[nodiscard]] AlVal xae_mres_index(auto stk, auto mods) {
  if (al_is_null(stk)) {
    return mods;
  } else {
    const auto f = al_head(stk);
    const auto rem = al_tail(stk);
    const auto hn = [&]() -> AlVal {
      if (al_is_pair(f) &&
        al_is_sym(al_head(f)) &&
        (!al_is_null(al_head(f))) &&
        al_is_pair(al_tail(f))) {
        return al_string_downcase(al_str(al_head(f)));
      } else {
        return "";
      }
    }();
    const auto decl = (al_equal(hn, "def") ||
      al_equal(hn, "defun") ||
      al_equal(hn, "def-") ||
      al_equal(hn, "defun-local") ||
      al_equal(hn, "struct") ||
      al_equal(hn, "defstruct") ||
      al_equal(hn, "data"));
    const auto hd = al_if(al_truthy(decl), [&]() { return xae_def_hdr_name(al_head(al_tail(f))); }, [&]() { return nullptr; });
    const auto sp = al_if((al_is_sym(hd) && (!al_is_null(hd))), [&]() { return xae_mres_split(al_string_downcase(al_str(hd))); }, [&]() { return nullptr; });
    if (al_equal(hn, "progn") && al_truthy(xae_proper_list_p(f))) {
      return xae_mres_index(xae_mac_push_any(al_tail(f), rem), mods);
    } else if (al_is_null(sp)) {
      return xae_mres_index(rem, mods);
    } else {
      const auto m = al_head(sp);
      return xae_mres_index(
        rem,
        al_put(mods, m, xae_mres_put_all(
          xae_mres_form_names(hn, f, al_tail(sp)),
          al_map_get_or(mods, m, AlMap{})
        ))
      );
    }
  }
}

/// The candidate map of the program `forms` one macro wave expands: each module with at least one function name -> that
/// name set (xae-mres-index).
[[nodiscard]] AlVal xae_mres_cands(auto forms) {
  return xae_mres_index(forms, AlMap{});
}

/// Module context of a definition the top-level expander walks: `own` inside a module's top-level form, else the module
/// prefix of the definition's name; nil for a macro-time helper copy or an expander-internal name (__xam_def_ctx).
[[nodiscard]] AlVal xae_mres_def_mod(auto own, auto hdr) {
  if (!al_is_null(own)) {
    return own;
  } else {
    const auto s = al_if(al_is_pair(hdr), [&]() { return al_head(hdr); }, [&]() { return hdr; });
    if (al_is_null(s) || (!al_is_sym(s))) {
      return nullptr;
    } else {
      const auto nm = al_string_downcase(al_str(s));
      const auto n = al_len(nm);
      const auto i = xae_mod_last_slash(nm, int64_t{0}, int64_t{-1});
      const auto mb = al_if((i > int64_t{0}), [&]() { return al_sub(nm, al_fx_add(i, int64_t{1}), n); }, [&]() { return ""; });
      if ((i <= int64_t{0}) ||
        (al_fx_add(i, int64_t{1}) >= n) ||
        ((n >= int64_t{6}) && al_equal(al_sub(nm, int64_t{0}, int64_t{6}), "__xam_")) ||
        ((al_len(mb) >= int64_t{8}) && al_equal(al_sub(mb, int64_t{0}, int64_t{8}), "__xa_mh_"))) {
        return nullptr;
      } else {
        return al_sub(nm, int64_t{0}, i);
      }
    }
  }
}

/// Lexical seed of a top-level form expanded in module `m`: a map whose key 0 carries `(m . candidates)` when `m` has
/// resolvable names in `cmap` (the shadowing checks only read string keys), else an empty map.
[[nodiscard]] AlVal xae_mres_ctx(auto m, auto cmap) {
  if (al_is_str(m) && al_has(cmap, m)) {
    return al_put(AlMap{}, int64_t{0}, al_cons(m, al_get(cmap, m)));
  } else {
    return AlMap{};
  }
}

/// Output `ex` of the macro `mrec` expanded in lexical scope `lex`, resolved when the macro belongs to the module the
/// expansion site is in (__xam_mres_out).
[[nodiscard]] AlVal xae_mres_out(auto ex, auto mrec, auto lex) {
  const auto ctx = al_map_get_or(lex, int64_t{0}, nullptr);
  if (al_is_pair(ctx) && al_equal(al_head(ctx), al_vec_get_or(mrec, int64_t{6}, nullptr))) {
    return xae_mres_run(al_list(al_list(int64_t{0}, ex, lex)), nullptr, al_head(ctx), al_tail(ctx));
  } else {
    return ex;
  }
}

/// A free name naming a candidate of module `m` that scope `sc` does not bind becomes `m/<name>`.
[[nodiscard]] AlVal xae_mres_sym(auto s, auto sc, auto m, auto cands) {
  if (al_is_null(s)) {
    return s;
  } else {
    const auto nm = al_string_downcase(al_str(s));
    if ((!(al_has(sc, nm))) && al_has(cands, nm)) {
      return al_sym(al_cat(m, "/", nm));
    } else {
      return s;
    }
  }
}

/// Heads of quoted data, declarations and metadata records, kept as written with all their subforms.
[[nodiscard]] AlVal xae_mres_opq_p(auto hn) {
  return (al_equal(hn, "quote") ||
    al_equal(hn, "__xa_vec_lit") ||
    al_equal(hn, "unquote") ||
    al_equal(hn, "unquote-splicing") ||
    al_equal(hn, "struct") ||
    al_equal(hn, "defstruct") ||
    al_equal(hn, "data") ||
    al_equal(hn, "type") ||
    al_equal(hn, "trait") ||
    al_equal(hn, "impl") ||
    al_equal(hn, "defmacro") ||
    al_equal(hn, "module") ||
    al_equal(hn, "import") ||
    al_equal(hn, "export") ||
    al_equal(hn, "export-c") ||
    al_equal(hn, "extern-c") ||
    al_equal(hn, "law") ||
    al_equal(hn, "bidi-law") ||
    al_equal(hn, "verify-theorem") ||
    ((al_len(hn) > int64_t{5}) &&
      al_equal(al_sub(hn, int64_t{0}, int64_t{5}), "__xa_") &&
      (al_string_find(hn, "meta", int64_t{0}) >= int64_t{0})));
}

/// Special forms whose head stays as written (a module function may share the name) while every argument resolves.
[[nodiscard]] AlVal xae_mres_spf_p(auto hn) {
  return (al_equal(hn, "if") ||
    al_equal(hn, "and") ||
    al_equal(hn, "or") ||
    al_equal(hn, "progn") ||
    al_equal(hn, "values") ||
    al_equal(hn, "with-arena") ||
    al_equal(hn, "catch-return") ||
    al_equal(hn, "return-val") ||
    al_equal(hn, "future") ||
    al_equal(hn, "->>") ||
    al_equal(hn, "__xa_while") ||
    al_equal(hn, "__xa_setq"));
}

/// Contract clause heads recognized at the start of a definition body.
[[nodiscard]] AlVal xae_mres_ctr_p(auto hn) {
  return (al_equal(hn, "requires") || al_equal(hn, "ensures") || al_equal(hn, "decreases"));
}

/// Capability annotation: a `!name` symbol or a list headed by one (__xam_cap_p).
[[nodiscard]] AlVal xae_mres_cap_p(auto x) {
  const auto s = al_if(al_is_pair(x), [&]() { return al_head(x); }, [&]() { return x; });
  return (al_is_sym(s) &&
    (!al_is_null(s)) &&
    (al_len(al_str(s)) > int64_t{1}) &&
    (al_at_c<0>(al_str(s)) == int64_t{33}));
}

/// Proper-list length, or -1 for an improper list.
[[nodiscard]] AlVal xae_mres_len(auto x) {
  return xae_proper_list_len_loop(x, int64_t{0});
}

/// Reverse the work items of `racc` onto `tl`.
[[nodiscard]] AlVal xae_mres_revon(auto racc, auto tl) {
  if (al_is_null(racc)) {
    return tl;
  } else {
    return xae_mres_revon(al_tail(racc), al_cons(al_head(racc), tl));
  }
}

/// Push a resolve item for each of the reversed expressions `rxs` onto the work list.
[[nodiscard]] AlVal xae_mres_xr(auto rxs, auto sc, auto wk) {
  if (al_is_null(rxs)) {
    return wk;
  } else {
    return xae_mres_xr(al_tail(rxs), sc, al_cons(al_list(int64_t{0}, al_head(rxs), sc), wk));
  }
}

/// Work items resolving each expression of the proper list `xs` in order, on top of `wk`.
[[nodiscard]] AlVal xae_mres_xs(auto xs, auto sc, auto wk) {
  return xae_mres_xr(al_reverse(xs), sc, wk);
}

/// Pop `n` values into a list ending in `acc`, keeping their push order; returns the new value stack (list . rest).
[[nodiscard]] AlVal xae_mres_pop(auto n, auto vs, auto acc) {
  if (n <= int64_t{0}) {
    return al_cons(acc, vs);
  } else {
    return xae_mres_pop(al_fx_sub(n, int64_t{1}), al_tail(vs), al_cons(al_head(vs), acc));
  }
}

/// Work items building a parameter list (reversed in `rps`) whose refinement predicates `(x T pred ...)` resolve in the
/// parameter scope `psc`; every other parameter stays as written.
[[nodiscard]] AlVal xae_mres_pr(auto rps, auto psc, auto wk) {
  if (al_is_null(rps)) {
    return wk;
  } else {
    const auto p = al_head(rps);
    return xae_mres_pr(
      al_tail(rps),
      psc,
      al_if((al_is_pair(p) && al_is_pair(al_tail(p)) && al_is_pair(al_tail(al_tail(p)))), [&]() { return al_cons(al_list(int64_t{1}, al_head(p)), al_cons(al_list(int64_t{1}, al_head(al_tail(p))), al_cons(al_list(int64_t{0}, al_nth(int64_t{2}, p), psc), al_cons(al_list(int64_t{1}, al_tail(al_tail(al_tail(p)))), al_cons(al_list(int64_t{4}), al_cons(al_list(int64_t{4}), al_cons(al_list(int64_t{4}), wk))))))); }, [&]() { return al_cons(al_list(int64_t{1}, p), wk); })
    );
  }
}

/// Work items building one parameter list value (an improper list stays as written).
[[nodiscard]] AlVal xae_mres_ps(auto ps, auto psc, auto wk) {
  if (xae_mres_len(ps) < int64_t{0}) {
    return al_cons(al_list(int64_t{1}, ps), wk);
  } else {
    return xae_mres_pr(
      al_reverse(ps),
      psc,
      al_cons(al_list(int64_t{2}, xae_mres_len(ps), nullptr), wk)
    );
  }
}

/// Work items for a return type: a refinement `(T pred)` resolves `pred` with `result` in scope.
[[nodiscard]] AlVal xae_mres_rt(auto rt, auto psc, auto wk) {
  if (al_truthy(xae_mac_ret_refinement_p(rt))) {
    return al_cons(al_list(int64_t{1}, al_head(rt)), al_cons(al_list(int64_t{0}, al_head(al_tail(rt)), al_put(psc, "result", true)), al_cons(al_list(int64_t{2}, int64_t{2}, nullptr), wk)));
  } else {
    return al_cons(al_list(int64_t{1}, rt), wk);
  }
}

/// Work items for a definition body: leading `requires`/`ensures`/`decreases` clauses followed by more forms keep their
/// head (`result` in scope for `ensures` only), then every remaining form resolves in the parameter scope.
[[nodiscard]] AlVal xae_mres_cb(auto xs, auto psc, auto racc, auto wk) {
  if (al_is_pair(xs) &&
    al_is_pair(al_tail(xs)) &&
    al_is_pair(al_head(xs)) &&
    al_is_sym(al_head(al_head(xs))) &&
    (xae_mres_len(al_head(xs)) >= int64_t{1}) &&
    al_truthy(xae_mres_ctr_p(al_string_downcase(al_str(al_head(al_head(xs))))))) {
    return xae_mres_cb(
      al_tail(xs),
      psc,
      al_cons(al_list(
        int64_t{6},
        al_head(xs),
        al_if(al_equal(al_string_downcase(al_str(al_head(al_head(xs)))), "ensures"), [&]() { return al_put(psc, "result", true); }, [&]() { return psc; })
      ), racc),
      wk
    );
  } else {
    return xae_mres_revon(racc, xae_mres_xs(xs, psc, wk));
  }
}

/// Work items for a def-family form: its name, a `-> T` return type and capability annotations stay; parameter
/// refinements, a return refinement, contract clauses and the body resolve with the parameters in scope.
[[nodiscard]] AlVal xae_mres_def(auto x, auto sc, auto wk) {
  if (xae_mres_len(x) < int64_t{3}) {
    return al_cons(al_list(int64_t{1}, x), wk);
  } else {
    const auto ps = al_nth(int64_t{2}, x);
    const auto psc = xae_mac_bind_ps(ps, sc);
    const auto rest = al_tail(al_tail(al_tail(x)));
    const auto hasr = (al_is_pair(rest) &&
      al_is_sym(al_head(rest)) &&
      al_equal(al_str(al_head(rest)), "->") &&
      al_is_pair(al_tail(rest)) &&
      al_is_pair(al_tail(al_tail(rest))));
    const auto aft = al_if(al_truthy(hasr), [&]() { return al_tail(al_tail(rest)); }, [&]() { return rest; });
    const auto hasc = al_and(
      al_is_pair(aft),
      [&]() -> AlVal {
        return al_and(xae_mres_cap_p(al_head(aft)), [&]() -> AlVal { return al_is_pair(al_tail(aft)); });
      }
    );
    const auto tl = xae_mres_cb(
      al_if(al_truthy(hasc), [&]() { return al_tail(aft); }, [&]() { return aft; }),
      psc,
      nullptr,
      al_cons(al_list(int64_t{2}, xae_mres_len(x), nullptr), wk)
    );
    const auto tl2 = al_if(al_truthy(hasc), [&]() { return al_cons(al_list(int64_t{1}, al_head(aft)), tl); }, [&]() { return tl; });
    const auto tl3 = al_if(al_truthy(hasr), [&]() { return al_cons(al_list(int64_t{1}, al_head(rest)), xae_mres_rt(al_head(al_tail(rest)), psc, tl2)); }, [&]() { return tl2; });
    return al_cons(al_list(int64_t{1}, al_head(x)), al_cons(al_list(int64_t{1}, al_head(al_tail(x))), xae_mres_ps(ps, psc, tl3)));
  }
}

/// Work items for `(lambda params [-> T] body...)`: the parameters scope the refinements and the body.
[[nodiscard]] AlVal xae_mres_lam(auto x, auto sc, auto wk) {
  if (xae_mres_len(x) < int64_t{2}) {
    return al_cons(al_list(int64_t{1}, x), wk);
  } else {
    const auto ps = al_head(al_tail(x));
    const auto psc = xae_mac_bind_ps(ps, sc);
    const auto aft = al_tail(al_tail(x));
    const auto hasr = (al_is_pair(aft) &&
      al_is_sym(al_head(aft)) &&
      al_equal(al_str(al_head(aft)), "->") &&
      al_is_pair(al_tail(aft)));
    const auto tl = xae_mres_xs(
      al_if(al_truthy(hasr), [&]() { return al_tail(al_tail(aft)); }, [&]() { return aft; }),
      psc,
      al_cons(al_list(int64_t{2}, xae_mres_len(x), nullptr), wk)
    );
    const auto tl2 = al_if(al_truthy(hasr), [&]() { return al_cons(al_list(int64_t{1}, al_head(aft)), al_cons(al_list(int64_t{1}, al_head(al_tail(aft))), tl)); }, [&]() { return tl; });
    return al_cons(al_list(int64_t{1}, al_head(x)), xae_mres_ps(ps, psc, tl2));
  }
}

/// Let-binding loop: a `(name init)` binding resolves `init` in the outer scope `osc` (the growing scope `nsc` for
/// `let*`) and binds `name`; any other shape stays and binds its name. Then the body resolves in the scope of every binder.
[[nodiscard]] AlVal xae_mres_bn(auto bs, auto osc, auto isstar, auto nsc, auto racc, auto nb, auto x, auto wk) {
  if (al_is_null(bs)) {
    return xae_mres_revon(
      racc,
      al_cons(al_list(int64_t{2}, nb, nullptr), xae_mres_xs(
        al_tail(al_tail(x)),
        nsc,
        al_cons(al_list(int64_t{2}, xae_mres_len(x), nullptr), wk)
      ))
    );
  } else {
    const auto b = al_head(bs);
    if (al_is_pair(b) && (xae_mres_len(b) == int64_t{2})) {
      return xae_mres_bn(
        al_tail(bs),
        osc,
        isstar,
        xae_mac_bind_one(al_head(b), nsc),
        al_cons(al_list(int64_t{2}, int64_t{2}, nullptr), al_cons(al_list(
          int64_t{0},
          al_head(al_tail(b)),
          al_if(al_truthy(isstar), [&]() { return nsc; }, [&]() { return osc; })
        ), al_cons(al_list(int64_t{1}, al_head(b)), racc))),
        al_fx_add(nb, int64_t{1}),
        x,
        wk
      );
    } else {
      return xae_mres_bn(
        al_tail(bs),
        osc,
        isstar,
        xae_mac_bind_one(b, nsc),
        al_cons(al_list(int64_t{1}, b), racc),
        al_fx_add(nb, int64_t{1}),
        x,
        wk
      );
    }
  }
}

/// Work items for `let`/`let*`/`par-let` (a malformed form stays as written).
[[nodiscard]] AlVal xae_mres_let(auto x, auto isstar, auto sc, auto wk) {
  if ((xae_mres_len(x) < int64_t{2}) || (xae_mres_len(al_head(al_tail(x))) < int64_t{0})) {
    return al_cons(al_list(int64_t{1}, x), wk);
  } else {
    return xae_mres_bn(
      al_head(al_tail(x)),
      sc,
      isstar,
      sc,
      al_list(al_list(int64_t{1}, al_head(x))),
      int64_t{0},
      x,
      wk
    );
  }
}

/// True for a `recv-match` timeout pattern `(:after ms ...)`.
[[nodiscard]] AlVal xae_mres_aft_p(auto pat) {
  return (al_is_pair(pat) &&
    al_is_sym(al_head(pat)) &&
    (!al_is_null(al_head(pat))) &&
    al_equal(al_string_downcase(al_str(al_head(pat))), ":after") &&
    al_is_pair(al_tail(pat)));
}

/// Work items for one clause (mode 0 `cond`: every element; 1 `case`: keys stay; 2 `match` and 3 `recv-match`: the
/// pattern stays and its names scope the arm, a `(:after ms)` timeout resolves in the outer scope).
[[nodiscard]] AlVal xae_mres_cl(auto cl, auto sc, auto mode, auto wk) {
  if (xae_mres_len(cl) < int64_t{1}) {
    return al_cons(al_list(int64_t{1}, cl), wk);
  } else if (mode == int64_t{0}) {
    return al_cons(al_list(int64_t{5}, cl, sc), wk);
  } else if (mode == int64_t{1}) {
    return al_cons(al_list(int64_t{1}, al_head(cl)), xae_mres_xs(
      al_tail(cl),
      sc,
      al_cons(al_list(int64_t{2}, xae_mres_len(cl), nullptr), wk)
    ));
  } else if ((mode == int64_t{3}) && al_truthy(xae_mres_aft_p(al_head(cl)))) {
    return al_cons(al_list(int64_t{1}, al_head(al_head(cl))), al_cons(al_list(int64_t{0}, al_head(al_tail(al_head(cl))), sc), al_cons(al_list(int64_t{1}, al_tail(al_tail(al_head(cl)))), al_cons(al_list(int64_t{4}), al_cons(al_list(int64_t{4}), xae_mres_xs(
      al_tail(cl),
      sc,
      al_cons(al_list(int64_t{2}, xae_mres_len(cl), nullptr), wk)
    ))))));
  } else {
    return al_cons(al_list(int64_t{1}, al_head(cl)), xae_mres_xs(
      al_tail(cl),
      xae_mac_clause_pat_lex(al_head(cl), sc),
      al_cons(al_list(int64_t{2}, xae_mres_len(cl), nullptr), wk)
    ));
  }
}

/// Work items for the clauses (reversed in `rcls`), one value each, on top of `wk`.
[[nodiscard]] AlVal xae_mres_clr(auto rcls, auto sc, auto mode, auto wk) {
  if (al_is_null(rcls)) {
    return wk;
  } else {
    return xae_mres_clr(al_tail(rcls), sc, mode, xae_mres_cl(al_head(rcls), sc, mode, wk));
  }
}

/// Work items resolving a proper list headed by the symbol named `hn`.
[[nodiscard]] AlVal xae_mres_form(auto x, auto hn, auto sc, auto wk) {
  if (al_truthy(xae_mres_opq_p(hn))) {
    return al_cons(al_list(int64_t{1}, x), wk);
  } else if (al_equal(hn, "quasiquote")) {
    if (xae_mres_len(x) == int64_t{2}) {
      return al_cons(al_list(int64_t{1}, al_head(x)), al_cons(al_list(int64_t{3}, al_head(al_tail(x)), int64_t{0}, sc), al_cons(al_list(int64_t{2}, int64_t{2}, nullptr), wk)));
    } else {
      return al_cons(al_list(int64_t{1}, x), wk);
    }
  } else if (al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) {
    return xae_mres_let(x, al_equal(hn, "let*"), sc, wk);
  } else if (al_equal(hn, "lambda")) {
    return xae_mres_lam(x, sc, wk);
  } else if (al_equal(hn, "bind") || al_equal(hn, "mv-let")) {
    if (xae_mres_len(x) >= int64_t{3}) {
      return al_cons(al_list(int64_t{1}, al_head(x)), al_cons(al_list(int64_t{1}, al_head(al_tail(x))), al_cons(al_list(int64_t{0}, al_nth(int64_t{2}, x), sc), xae_mres_xs(
        al_tail(al_tail(al_tail(x))),
        xae_mac_bind_ps(al_head(al_tail(x)), sc),
        al_cons(al_list(int64_t{2}, xae_mres_len(x), nullptr), wk)
      ))));
    } else {
      return al_cons(al_list(int64_t{1}, x), wk);
    }
  } else if (al_equal(hn, "def") ||
    al_equal(hn, "defun") ||
    al_equal(hn, "def-") ||
    al_equal(hn, "defun-local")) {
    return xae_mres_def(x, sc, wk);
  } else if (al_equal(hn, "cond")) {
    return al_cons(al_list(int64_t{1}, al_head(x)), xae_mres_clr(
      al_reverse(al_tail(x)),
      sc,
      int64_t{0},
      al_cons(al_list(int64_t{2}, xae_mres_len(x), nullptr), wk)
    ));
  } else if (al_equal(hn, "case") || al_equal(hn, "match")) {
    if (xae_mres_len(x) >= int64_t{2}) {
      return al_cons(al_list(int64_t{1}, al_head(x)), al_cons(al_list(int64_t{0}, al_head(al_tail(x)), sc), xae_mres_clr(
        al_reverse(al_tail(al_tail(x))),
        sc,
        (al_equal(hn, "case") ? int64_t{1} : int64_t{2}),
        al_cons(al_list(int64_t{2}, xae_mres_len(x), nullptr), wk)
      )));
    } else {
      return al_cons(al_list(int64_t{1}, x), wk);
    }
  } else if (al_equal(hn, "recv-match")) {
    return al_cons(al_list(int64_t{1}, al_head(x)), xae_mres_clr(
      al_reverse(al_tail(x)),
      sc,
      int64_t{3},
      al_cons(al_list(int64_t{2}, xae_mres_len(x), nullptr), wk)
    ));
  } else if (al_truthy(xae_mres_spf_p(hn))) {
    return al_cons(al_list(int64_t{6}, x, sc), wk);
  } else {
    return al_cons(al_list(int64_t{5}, x, sc), wk);
  }
}

/// Work items resolving one expression `x` in scope `sc`.
[[nodiscard]] AlVal xae_mres_ex(auto x, auto sc, auto m, auto cands, auto wk) {
  if (al_is_sym(x)) {
    return al_cons(al_list(int64_t{1}, xae_mres_sym(x, sc, m, cands)), wk);
  } else if ((!al_is_pair(x)) || (xae_mres_len(x) < int64_t{0})) {
    return al_cons(al_list(int64_t{1}, x), wk);
  } else if (al_is_null(al_head(x)) || (!al_is_sym(al_head(x)))) {
    return al_cons(al_list(int64_t{5}, x, sc), wk);
  } else {
    return xae_mres_form(x, al_string_downcase(al_str(al_head(x))), sc, wk);
  }
}

/// Work items walking quasiquote template `q` at nesting depth `d`: only the expressions of depth-0 unquote holes resolve.
[[nodiscard]] AlVal xae_mres_qq(auto q, auto d, auto sc, auto wk) {
  if (!al_is_pair(q)) {
    return al_cons(al_list(int64_t{1}, q), wk);
  } else {
    const auto hd = al_head(q);
    const auto hn = al_if((al_is_sym(hd) && (!al_is_null(hd))), [&]() { return al_string_downcase(al_str(hd)); }, [&]() { return ""; });
    const auto one = (al_is_pair(al_tail(q)) && al_is_null(al_tail(al_tail(q))));
    if (al_truthy(one) && (al_equal(hn, "unquote") || al_equal(hn, "unquote-splicing"))) {
      return al_cons(al_list(int64_t{1}, hd), al_cons(al_if((d == int64_t{0}), [&]() { return al_list(int64_t{0}, al_head(al_tail(q)), sc); }, [&]() { return al_list(int64_t{3}, al_head(al_tail(q)), al_fx_sub(d, int64_t{1}), sc); }), al_cons(al_list(int64_t{2}, int64_t{2}, nullptr), wk)));
    } else if (al_truthy(one) && al_equal(hn, "quasiquote")) {
      return al_cons(al_list(int64_t{1}, hd), al_cons(al_list(int64_t{3}, al_head(al_tail(q)), al_fx_add(d, int64_t{1}), sc), al_cons(al_list(int64_t{2}, int64_t{2}, nullptr), wk)));
    } else {
      return al_cons(al_list(int64_t{3}, hd, d, sc), al_cons(al_list(int64_t{3}, al_tail(q), d, sc), al_cons(al_list(int64_t{4}), wk)));
    }
  }
}

/// Work-stack resolver (no native recursion over the output): item kinds 0 resolve an expression, 1 push a value,
/// 2 build a list from the top n values, 3 walk a quasiquote template, 4 cons the top two values, 5 resolve every
/// element of a list, 6 keep a list's head and resolve the rest. Returns the last value left.
[[nodiscard]] AlVal xae_mres_run(auto wk, auto vs, auto m, auto cands) {
  if (al_is_null(wk)) {
    return al_head(vs);
  } else {
    const auto it = al_head(wk);
    const auto rem = al_tail(wk);
    const auto k = al_head(it);
    if (k == int64_t{0}) {
      return xae_mres_run(
        xae_mres_ex(al_head(al_tail(it)), al_nth(int64_t{2}, it), m, cands, rem),
        vs,
        m,
        cands
      );
    } else if (k == int64_t{1}) {
      return xae_mres_run(rem, al_cons(al_head(al_tail(it)), vs), m, cands);
    } else if (k == int64_t{2}) {
      return xae_mres_run(
        rem,
        xae_mres_pop(al_head(al_tail(it)), vs, al_nth(int64_t{2}, it)),
        m,
        cands
      );
    } else if (k == int64_t{3}) {
      return xae_mres_run(
        xae_mres_qq(al_head(al_tail(it)), al_nth(int64_t{2}, it), al_nth(int64_t{3}, it), rem),
        vs,
        m,
        cands
      );
    } else if (k == int64_t{4}) {
      return xae_mres_run(
        rem,
        al_cons(al_cons(al_head(al_tail(vs)), al_head(vs)), al_tail(al_tail(vs))),
        m,
        cands
      );
    } else if (k == int64_t{5}) {
      return xae_mres_run(
        xae_mres_xs(
          al_head(al_tail(it)),
          al_nth(int64_t{2}, it),
          al_cons(al_list(int64_t{2}, xae_mres_len(al_head(al_tail(it))), nullptr), rem)
        ),
        vs,
        m,
        cands
      );
    } else {
      return xae_mres_run(
        al_cons(al_list(int64_t{1}, al_head(al_head(al_tail(it)))), xae_mres_xs(
          al_tail(al_head(al_tail(it))),
          al_nth(int64_t{2}, it),
          al_cons(al_list(int64_t{2}, xae_mres_len(al_head(al_tail(it))), nullptr), rem)
        )),
        vs,
        m,
        cands
      );
    }
  }
}

/// Collects lowercase symbol names from a top-level import's :only list without raising on malformed input.
[[nodiscard]] AlVal xae_mod_imp_only_set(auto syms, auto acc) {
  if (al_is_null(syms)) {
    return al_cons(true, acc);
  } else if (al_is_pair(syms) && al_is_sym(al_head(syms)) && (!al_is_null(al_head(syms)))) {
    return xae_mod_imp_only_set(
      al_tail(syms),
      al_put(acc, al_string_downcase(al_str(al_head(syms))), true)
    );
  } else {
    return nullptr;
  }
}

/// Parses top-level import options to detect unqualified imports (:as absent) and any :only filter without raising.
[[nodiscard]] AlVal xae_mod_imp_unqual_opts(auto opts, auto hasonly, auto onlyset) {
  if (al_is_null(opts)) {
    return std::vector<AlVal>{true, hasonly, onlyset};
  } else if (!al_is_sym(al_head(opts))) {
    return nullptr;
  } else {
    const auto ks = al_string_downcase(al_str(al_head(opts)));
    if (al_equal(ks, ":as")) {
      return nullptr;
    } else if (al_equal(ks, ":only")) {
      if (al_truthy(hasonly) ||
        (!al_is_pair(al_tail(opts))) ||
        (!al_truthy(xae_proper_list_p(al_head(al_tail(opts)))))) {
        return nullptr;
      } else {
        const auto os = xae_mod_imp_only_set(al_head(al_tail(opts)), AlMap{});
        if (al_is_null(os)) {
          return nullptr;
        } else {
          return xae_mod_imp_unqual_opts(al_tail(al_tail(opts)), true, al_tail(os));
        }
      }
    } else {
      return nullptr;
    }
  }
}

/// Adds unqualified-imported exported type arities from one module into the top-level type map for struct parsing.
[[nodiscard]] AlVal xae_mod_imp_add_types(auto ks, auto expmap, auto typmap, auto hasonly, auto onlyset, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    if (al_has(expmap, k) && (al_is_null(hasonly) || al_has(onlyset, k))) {
      const auto ar0 = al_get(typmap, k);
      const auto ar = al_if(al_is_int(ar0), [&]() { return ar0; }, [&]() { return int64_t{0}; });
      return xae_mod_imp_add_types(al_tail(ks), expmap, typmap, hasonly, onlyset, al_put(acc, k, ar));
    } else {
      return xae_mod_imp_add_types(al_tail(ks), expmap, typmap, hasonly, onlyset, acc);
    }
  }
}

/// Extends top-level type arities with exported types brought into scope by an unqualified top-level (import ...).
[[nodiscard]] AlVal xae_mod_imp_types_step(auto impform, auto modmap, auto typs) {
  if ((!al_truthy(xae_proper_list_p(impform))) ||
    (!al_is_pair(al_tail(impform))) ||
    (!al_is_sym(al_head(al_tail(impform))))) {
    return typs;
  } else {
    const auto mrec = al_get(modmap, al_string_downcase(al_str(al_head(al_tail(impform)))));
    if (al_is_null(mrec)) {
      return typs;
    } else {
      const auto opts = xae_mod_imp_unqual_opts(al_tail(al_tail(impform)), nullptr, AlMap{});
      if (al_is_null(opts)) {
        return typs;
      } else {
        const auto typmap = al_at_c<2>(mrec);
        return xae_mod_imp_add_types(
          al_map_keys(typmap),
          al_at_c<0>(mrec),
          typmap,
          al_at_c<1>(opts),
          al_at_c<2>(opts),
          typs
        );
      }
    }
  }
}

/// Adds the names a top-level struct/data/type/trait declaration defines (type or trait name, constructor, predicate,
/// accessors, updaters) to the top-level definition set, tracking unqualified imported types in source order so
/// single-field structs referencing imported types parse accurately before collision checks.
[[nodiscard]] AlVal xae_mod_top_decl_defs(auto forms, auto modmap, auto toptypes, auto defs) {
  if (al_is_null(forms)) {
    return defs;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_is_sym(al_head(f)) && al_is_pair(al_tail(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "import")) {
        return xae_mod_top_decl_defs(
          al_tail(forms),
          modmap,
          xae_mod_imp_types_step(f, modmap, toptypes),
          defs
        );
      } else if (al_equal(hn, "struct") || al_equal(hn, "defstruct")) {
        const auto hinfo = xae_parse_type_hdr(al_head(al_tail(f)), "Struct error");
        const auto sname = al_at_c<0>(hinfo);
        const auto d0 = al_put(al_put(al_put(defs, sname, true), al_cat("make-", sname), true), al_cat(sname, "-p"), true);
        const auto d1 = [&]() -> AlVal {
          if (al_truthy(xae_proper_list_p(f))) {
            const auto fields = xae_mod_raw_struct_fields(
              al_tail(al_tail(f)),
              xae_tparam_set(al_at_c<2>(hinfo), AlMap{}),
              toptypes
            );
            if (al_truthy(xae_proper_list_p(fields))) {
              return xae_mod_add_struct_defs(sname, fields, d0);
            } else {
              return d0;
            }
          } else {
            return d0;
          }
        }();
        return xae_mod_top_decl_defs(al_tail(forms), modmap, toptypes, d1);
      } else if (al_equal(hn, "data")) {
        const auto tname = al_at_c<0>(xae_parse_type_hdr(al_head(al_tail(f)), "Data error"));
        return xae_mod_top_decl_defs(
          al_tail(forms),
          modmap,
          toptypes,
          al_put(al_put(defs, tname, true), al_cat(tname, "-p"), true)
        );
      } else if (al_equal(hn, "type")) {
        const auto aname = al_at_c<0>(xae_parse_type_alias_hdr(al_head(al_tail(f))));
        return xae_mod_top_decl_defs(al_tail(forms), modmap, toptypes, al_put(defs, aname, true));
      } else if (al_equal(hn, "trait") &&
        al_is_pair(al_head(al_tail(f))) &&
        al_is_sym(al_head(al_head(al_tail(f)))) &&
        (!al_is_null(al_head(al_head(al_tail(f)))))) {
        return xae_mod_top_decl_defs(
          al_tail(forms),
          modmap,
          toptypes,
          al_put(defs, al_string_downcase(al_str(al_head(al_head(al_tail(f))))), true)
        );
      } else {
        return xae_mod_top_decl_defs(al_tail(forms), modmap, toptypes, defs);
      }
    } else {
      return xae_mod_top_decl_defs(al_tail(forms), modmap, toptypes, defs);
    }
  }
}

/// Runs module collection, rewriting, and privacy/auth map construction, returning
/// `#(rewritten-forms privmap top-unqual authcounts modmap)`.
[[nodiscard]] AlVal xae_expand_modules_with_privs_u(auto forms) {
  const auto outer_types = xae_mod_prescan_types(forms, AlMap{});
  const auto mod_exptyps = xae_mod_prescan_mod_exptyps(forms, AlMap{});
  const auto col = xae_mod_collect_loop(
    outer_types,
    mod_exptyps,
    forms,
    AlMap{},
    AlMap{},
    AlMap{},
    AlMap{}
  );
  const auto modmap = al_at_c<0>(col);
  const auto privmap = xae_mod_build_privmap_loop(al_map_keys(modmap), modmap, AlMap{});
  const auto topdefs = xae_mod_top_decl_defs(forms, modmap, al_at_c<2>(col), al_at_c<1>(col));
  const auto topmfl = al_if((al_len(modmap) == int64_t{0}), [&]() { return al_cons(AlMap{}, nullptr); }, [&]() { return xae_mfl_module(forms); });
  const auto env0 = std::vector<AlVal>{
    nullptr,
    topdefs,
    al_at_c<2>(col),
    al_at_c<3>(col),
    AlMap{},
    AlMap{},
    modmap,
    nullptr,
    al_tail(topmfl),
    al_head(topmfl),
    AlMap{},
    AlMap{},
    outer_types,
  };
  const auto rwp = xae_mod_rw_top_list_u(outer_types, forms, env0, nullptr, nullptr);
  const auto authcounts = al_if((al_len(modmap) == int64_t{0}), [&]() { return AlMap{}; }, [&]() { return xae_mod_build_authcounts(al_head(rwp), AlMap{}); });
  return std::vector<AlVal>{al_head(rwp), privmap, al_tail(rwp), authcounts, modmap};
}

/// Pass 1 of type prescanning: indexes struct, data, and type alias arities/bodies while rejecting alias name collisions.
[[nodiscard]] AlVal xae_prescan_collect_loop(auto forms, auto smap, auto sd_seen, auto al_seen, auto al_names) {
  if (al_is_null(forms)) {
    return al_cons(smap, al_reverse(al_names));
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_is_sym(al_head(f)) && al_is_pair(al_tail(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "progn") && al_truthy(xae_proper_list_p(f))) {
        return xae_prescan_collect_loop(
          al_append(al_tail(f), al_tail(forms)),
          smap,
          sd_seen,
          al_seen,
          al_names
        );
      } else if (al_equal(hn, "struct") || al_equal(hn, "defstruct") || al_equal(hn, "data")) {
        const auto hdr = al_head(al_tail(f));
        if (al_is_sym(hdr) && (!al_is_null(hdr))) {
          const auto nm = al_string_downcase(al_str(hdr));
          if (al_has(al_seen, nm)) {
            return xae_raise(al_cat("Type error: duplicate type definition ", nm));
          } else {
            return xae_prescan_collect_loop(
              al_tail(forms),
              xae_t21a_prescan_carrier(
                f,
                nm,
                nullptr,
                al_put(smap, al_sym(al_cat("__typ_decl:", nm)), int64_t{0})
              ),
              al_put(sd_seen, nm, true),
              al_seen,
              al_names
            );
          }
        } else if (al_is_pair(hdr) &&
          al_is_sym(al_head(hdr)) &&
          (!al_is_null(al_head(hdr))) &&
          (xae_proper_list_len_loop(al_tail(hdr), int64_t{0}) > int64_t{0})) {
          const auto nm = al_string_downcase(al_str(al_head(hdr)));
          const auto ar = xae_proper_list_len_loop(al_tail(hdr), int64_t{0});
          const auto tps = xae_collect_sym_strs(al_tail(hdr), nullptr);
          if (al_has(al_seen, nm)) {
            return xae_raise(al_cat("Type error: duplicate type definition ", nm));
          } else {
            return xae_prescan_collect_loop(
              al_tail(forms),
              xae_t21a_prescan_carrier(
                f,
                nm,
                al_reverse(tps),
                xae_smap_add_all_tparams(
                  al_put(al_put(smap, al_sym(al_cat("__typ_decl:", nm)), ar), al_sym(al_cat("__typ_params:", nm)), al_reverse(tps)),
                  tps
                )
              ),
              al_put(sd_seen, nm, true),
              al_seen,
              al_names
            );
          }
        } else {
          return xae_prescan_collect_loop(al_tail(forms), smap, sd_seen, al_seen, al_names);
        }
      } else if (al_equal(hn, "type")) {
        if (!(xae_proper_list_len_loop(f, int64_t{0}) == int64_t{3})) {
          return xae_raise("Type error: malformed type alias (expected (type Name Target) or (type (Name T ...) Target))");
        } else {
          const auto hinfo = xae_parse_type_alias_hdr(al_head(al_tail(f)));
          const auto nm = al_at_c<0>(hinfo);
          const auto ar = al_at_c<1>(hinfo);
          const auto tps = al_at_c<2>(hinfo);
          const auto rhs = al_nth(int64_t{2}, f);
          if (al_has(al_seen, nm)) {
            return xae_raise(al_cat("Type error: duplicate type alias ", nm));
          } else if (al_has(sd_seen, nm)) {
            return xae_raise(al_cat("Type error: duplicate type definition ", nm));
          } else {
            const auto sm1 = al_put(al_put(al_put(al_put(smap, al_sym("__xae_has_alias"), true), al_sym(al_cat("__typ_decl:", nm)), ar), al_sym(al_cat("__typ_params:", nm)), tps), al_sym(al_cat("__typ_alias:", nm)), std::vector<AlVal>{tps, rhs});
            return xae_prescan_collect_loop(
              al_tail(forms),
              sm1,
              sd_seen,
              al_put(al_seen, nm, true),
              al_cons(nm, al_names)
            );
          }
        }
      } else {
        return xae_prescan_collect_loop(al_tail(forms), smap, sd_seen, al_seen, al_names);
      }
    } else {
      return xae_prescan_collect_loop(al_tail(forms), smap, sd_seen, al_seen, al_names);
    }
  }
}

/// Pass 2 of type prescanning: validates every collected type alias RHS for boundness, arities, and expanded validity.
[[nodiscard]] AlVal xae_prescan_validate_aliases(auto al_names, auto smap) {
  if (al_is_null(al_names)) {
    return true;
  } else {
    const auto arec = xae_lookup_alias(al_head(al_names), smap);
    if (!al_is_null(arec)) {
      (void)(xae_validate_and_expand_ret_type(
        al_at_c<1>(arec),
        smap,
        xae_tparam_set(al_at_c<0>(arec), AlMap{}),
        xae_tparam_set(al_at_c<0>(arec), AlMap{})
      ));
    } else {
      (void)(true);
    }
    return xae_prescan_validate_aliases(al_tail(al_names), smap);
  }
}

/// Lenient type prescan for intermediate macro-expansion waves where macro-emitted types may not yet be expanded.
[[nodiscard]] AlVal xae_prescan_type_decls_soft(auto forms, auto smap) {
  const auto res = al_catch_return([&]() -> AlVal {
    return al_cons(xae_ok_sentinel, al_head(xae_prescan_collect_loop(forms, smap, AlMap{}, AlMap{}, nullptr)));
  });
  if (al_is_pair(res) && al_eq(al_head(res), xae_ok_sentinel)) {
    return al_tail(res);
  } else {
    return smap;
  }
}

/// Pre-populates struct, data, and type alias declarations into smap and verifies alias acyclicity and well-formedness.
[[nodiscard]] AlVal xae_prescan_type_decls_loop(auto forms, auto smap) {
  const auto res = xae_prescan_collect_loop(forms, smap, AlMap{}, AlMap{}, nullptr);
  const auto sm1 = al_head(res);
  const auto al_names = al_tail(res);
  if (!al_is_null(al_names)) {
    (void)(xae_alias_check_all(al_names, AlMap{}, sm1));
    (void)(xae_prescan_validate_aliases(al_names, sm1));
  } else {
    (void)(true);
  }
  return xae_t21a_finalize_prescan(
    al_reverse(al_map_get_or(sm1, al_sym("__nt_names"), nullptr)),
    sm1
  );
}

